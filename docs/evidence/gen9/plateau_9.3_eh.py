"""9.3 T9.c2 EH-table second opinion on the 7,942 denominator (one-time, read-only on retail): C++ EH FuncInfo
records, their `mov eax,FuncInfo; jmp ___CxxFrameHandler` stubs, the functions that own the stubs, and the unwind /
catch funclets the tables name, each checked against progress.py's population (docs/progress.md's 7,942).
The decompathon_xbox_9.2.1.md "one source for the function table" blind spot. A disagreement is reported, never acted on.

FuncInfo (cookbook C0072, C0030; x86 MSVC 7.1): u32-aligned magic 0x19930520..22 in any section (XBE section flags mark .rdata executable too), then
maxState, pUnwindMap, nTryBlocks, pTryBlockMap (+ IP map, 0 on x86). Kept when counts are sane (maxState and
nTryBlocks <= 4096) and every non-null pointer lies in the image. UnwindMapEntry {toState, action} 8 B;
TryBlockMapEntry {tryLow, tryHigh, catchHigh, nCatches, pHandlerArray} 20 B; HandlerType {adjectives, pType,
dispCatchObj, addressOfHandler} 16 B.
Stub: `B8 <FuncInfo VA> E9 <rel32>` in any section whose jmp target is ___CxxFrameHandler (symbols.txt);
a stub jumping elsewhere is counted apart.
Owner: the function holding a reference to the stub as `push imm32` (68) or `mov eax,imm32` (B8, the /O1
`call __EH_prolog` form). Its function = the population row whose [entry, entry+size) holds the site; the site is in
the prologue when it lies within PROLOGUE bytes of that entry. Not a function entry = site in no population row, or
past the prologue (a possible missing entry inside a counted row).
Funclet status: population entry (a funclet counted as a function), inside its owner's row, inside another row,
or in no row (Ghidra entry or not).
Known case: stub 0x00152BDC (symbols_pin.txt __ehhandler$ of _Uninit_fill_n<Vector3>, C0030) must be found with
owner 0x00044B6E at its prologue.
Prints VAs, names, counts only (D46). Exit 0 when it runs; the figure is the final RESULT line.
usage: plateau_9.3_eh.py
"""
import argparse
import bisect
import re
import struct
import sys
from collections import Counter
from pathlib import Path

REPO = next(d for d in Path(__file__).resolve().parents if (d / "tools" / "build.py").is_file())
sys.path.insert(0, str(REPO / "tools"))
import byte_compare  # noqa: E402
import call_align  # noqa: E402
import delink  # noqa: E402
import matched_set  # noqa: E402
import progress  # noqa: E402
import xbe_info  # noqa: E402

MAGIC = (0x19930520, 0x19930521, 0x19930522)
PROLOGUE = 16
KNOWN = (0x00152BDC, 0x00044B6E)
SANE = 4096


def main(argv):
    argparse.ArgumentParser(description=__doc__.splitlines()[0]).parse_args(argv)
    try:
        pin, _byname, _t, _xp, xb, x = byte_compare.setup(argparse.Namespace(symbols=None, xbe=None, config=None))
    except byte_compare.Refuse as e:
        sys.exit(f"byte_compare.setup: {e}")
    lo_img, hi_img = x["header"]["baseAddr"], x["header"]["baseAddr"] + x["header"]["sizeOfImage"]

    def u32(va):
        o = xbe_info.va_to_off(x, va)
        return None if o is None or xbe_info.va_to_off(x, va + 3) != o + 3 else struct.unpack_from("<I", xb, o)[0]

    def img(p):
        return lo_img <= p < hi_img

    inp = progress.load(progress.LAST)
    errs, _fig, _ = progress.compute(inp)
    if errs:
        sys.exit(f"progress.compute errors: {errs[:3]}")
    dom = {s["name"]: s["dominant"] for s in inp["summ"]["sections"]}
    pop = {int(r["entry"], 16): r["size"] for r in inp["recs"] if progress._counted(r["class"], dom.get(r["section"]))}
    pop.update({g["va"]: g["size"] for g in inp["gaps"]})
    done = {row["va"] for row in inp["last"].get("rows", []) if matched_set.is_done(row)}
    starts = sorted(pop)
    names, _rows = call_align.table()
    fj = REPO / "derived" / "ghidra" / f"retail-{pin[:8]}" / "applied" / "functions.jsonl"
    gfun = {int(f["entry"], 16): f for f in delink.load_jsonl(fj)}
    cxx = [va for va, ns in names.items() if "___CxxFrameHandler" in ns]
    if len(cxx) != 1:
        sys.exit(f"___CxxFrameHandler: {len(cxx)} rows in symbols.txt/symbols_pin.txt (need 1)")
    cxx = cxx[0]
    print(f"population {len(pop)} done {len(done)} ___CxxFrameHandler 0x{cxx:08X}", flush=True)

    def row_of(va):
        i = bisect.bisect_right(starts, va) - 1
        return starts[i] if i >= 0 and va < starts[i] + pop[starts[i]] else None

    def name(va):
        ns = sorted(names.get(va, ()))
        return ns[0] if ns else gfun.get(va, {}).get("name", "-")

    # FuncInfo records
    print("PROGRESS: stages 1/4", flush=True)
    fis, bad = {}, 0
    for s in x["sections"]:
        o0 = s["rawAddr"]
        n = min(s["rawSize"], s["virtualSize"])
        for k in range(0, n - 20, 4):
            m = struct.unpack_from("<I", xb, o0 + k)[0]
            if m not in MAGIC:
                continue
            va = s["virtualAddr"] + k
            ms, pu, nt, pt = struct.unpack_from("<4I", xb, o0 + k + 4)
            if ms > SANE or nt > SANE or (pu and not img(pu)) or (nt and not img(pt)) or (ms and not pu):
                bad += 1
                continue
            fis[va] = (m, ms, pu, nt, pt)
    print(f"FuncInfo records {len(fis)} (magic hits failing the shape check {bad}); by magic "
          + ", ".join(f"0x{k:08X} {v}" for k, v in sorted(Counter(f[0] for f in fis.values()).items())), flush=True)

    # stubs
    print("PROGRESS: stages 2/4", flush=True)
    exe = x["sections"]  # the shape (and the row check) decides, not the section flags
    stubs, stub_other = {}, 0
    for s in exe:
        o0, n = s["rawAddr"], min(s["rawSize"], s["virtualSize"])
        seg = xb[o0:o0 + n]
        for mm in re.finditer(rb"(?=\xB8(....)\xE9(....))", seg, re.S):
            fi = struct.unpack("<I", mm.group(1))[0]
            if fi not in fis:
                continue
            va = s["virtualAddr"] + mm.start()
            tgt = (va + 10 + struct.unpack("<i", mm.group(2))[0]) & 0xFFFFFFFF
            if tgt == cxx:
                stubs[va] = fi
            else:
                stub_other += 1
    fi_nostub = len(set(fis) - set(stubs.values()))

    # owners
    print("PROGRESS: stages 3/4", flush=True)
    refs = {}
    for s in exe:
        o0, n = s["rawAddr"], min(s["rawSize"], s["virtualSize"])
        seg = xb[o0:o0 + n]
        for mm in re.finditer(rb"(?=[\x68\xB8](....))", seg, re.S):
            v = struct.unpack("<I", mm.group(1))[0]
            if v in stubs:
                refs.setdefault(v, []).append(s["virtualAddr"] + mm.start())
    owners, odd, unowned, multi = {}, [], [], 0
    for st in sorted(stubs):
        sites = refs.get(st, [])
        if not sites:
            unowned.append(st)
            continue
        multi += len(sites) > 1
        for site in sites:
            r = row_of(site)
            if r is None:
                odd.append((st, site, None, "site in no population row"
                            + (f" (Ghidra function 0x{max(e for e in gfun if e <= site):08X})" if gfun else "")))
            elif site - r >= PROLOGUE:
                odd.append((st, site, r, f"site at +0x{site - r:X}, past the prologue"))
            owners.setdefault(r if r is not None else site, set()).add(st)

    # funclets
    print("PROGRESS: stages 4/4", flush=True)
    funclets = {}  # va -> (kind, owner row or None)
    stub_owner = {st: row_of(refs[st][0]) if refs.get(st) else None for st in stubs}
    for st, fi in stubs.items():
        _m, ms, pu, nt, pt = fis[fi]
        own = stub_owner[st]
        for i in range(ms):
            act = u32(pu + 8 * i + 4)
            if act:
                funclets.setdefault(act, ("unwind", own))
        for i in range(nt):
            nc, ph = u32(pt + 20 * i + 12), u32(pt + 20 * i + 16)
            if nc is None or nc > SANE or (nc and (ph is None or not img(ph))):
                continue
            for j in range(nc):
                h = u32(ph + 16 * j + 12)
                if h:
                    funclets.setdefault(h, ("catch", own))
    fstat = Counter()
    flist = []
    for va, (kind, own) in sorted(funclets.items()):
        r = row_of(va)
        if va in pop:
            st = "population entry" + (" (matched)" if va in done else "")
        elif r is not None and r == own:
            st = "inside its owner's row"
        elif r is not None:
            st = f"inside another row 0x{r:08X}"
        else:
            st = "in no row" + (" (Ghidra entry)" if va in gfun else "")
        fstat[(kind, st.split(" 0x")[0])] += 1
        if not st.startswith("inside its owner"):
            flist.append((va, kind, own, st))

    # known case
    ks, ko = KNOWN
    kowner = stub_owner.get(ks)
    known_ok = ks in stubs and kowner == ko and all(site - ko < PROLOGUE for site in refs.get(ks, []))
    kf = [(va, k) for va, (k, own) in funclets.items() if own == ko]
    print(f"known case: stub 0x{ks:08X} found {ks in stubs}, owner "
          f"{'0x%08X' % kowner if kowner is not None else None} {name(kowner) if kowner else ''}, funclets "
          f"{', '.join(f'{k} 0x{v:08X}' for v, k in sorted(kf)) or 'none'} -> {'PASS' if known_ok else 'FAIL'}")

    stubs_in_pop = sum(st in pop for st in stubs)
    print(f"stubs {len(stubs)} (stub-shaped with another jmp target {stub_other}; FuncInfo with no stub "
          f"{fi_nostub}); stubs that are population entries {stubs_in_pop}")
    for st in sorted(s for s in stubs if s in pop):
        print(f"- stub counted in population: 0x{st:08X} {name(st)}{' (matched)' if st in done else ''}")
    print(f"owners {len(owners)}; stubs with no push/mov reference {len(unowned)}; stubs referenced from >1 site "
          f"{multi}; owners matched {sum(o in done for o in owners)}")
    print(f"funclets {len(funclets)}: " + "; ".join(f"{k} {s} {n}" for (k, s), n in sorted(fstat.items())))
    print("owner sites not at a function entry: stub | site | row | why")
    for st, site, r, why in odd:
        print(f"- 0x{st:08X} | 0x{site:08X} | {'0x%08X' % r if r else '-'} {name(r) if r else ''} | {why}")
    for st in unowned:
        print(f"- 0x{st:08X} | - | - | no reference")
    print("funclets not inside their owner's row: VA | kind | owner | status")
    for va, kind, own, st in flist:
        print(f"- 0x{va:08X} | {kind} | {'0x%08X' % own if own else '-'} | {st}")
    print(f"RESULT: EH tables: FuncInfo {len(fis)}, stubs {len(stubs)}, owners {len(owners)} "
          f"(not at a function entry {len(odd)}, unreferenced stubs {len(unowned)}), funclets {len(funclets)} "
          f"(counted as population entries {sum(v for (k, s), v in fstat.items() if s.startswith('population'))}, "
          f"outside their owner's row {len(flist)}); stubs counted in population {stubs_in_pop}; known case "
          f"{'PASS' if known_ok else 'FAIL'}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
