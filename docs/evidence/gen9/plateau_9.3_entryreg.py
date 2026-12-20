"""9.3 T9.c2 entry-register probe (one-time, read-only on retail): direct call targets that read eax/ebx/esi/edi
(any sub-register) in their first basic block before writing it. Evidence for non-standard entries (/GL-style
custom conventions); the decompathon_xbox_9.2.1.md borrow 4 probe.

Call sites: every `call rel32` decoded linearly over each Ghidra function (derived/ghidra/retail-<pin8>/applied
functions.jsonl, the table byte_compare.setup loads) whose entry lies in the retail `.text` section.
First block: from the target up to and including its first instruction whose flow is not NEXT (branch, call, ret,
int). A read is any used register with READ / COND_READ / READ_WRITE / READ_COND_WRITE access (iced_x86
InstructionInfoFactory, implicit uses included); the set-whole-register idioms `xor/sub/sbb r,r`, `or r,-1`,
`and r,0` are writes. Caveat: a sub-register write (`mov al,1`) ends the watch on the whole register. Save: a `push` of ebx/esi/edi in the first
block before any other use of that register is the prologue save, not a read. `push eax` is a read.
Columns: in the 7,942 table = progress.py population (load + _counted + gaps, as docs/evidence/gen8/plateau_8.4.py);
matched = matched_set.is_done rows of derived/gate/last.json; helper = the xdk report classes it xdk / xdk-label /
linker, or a C-linkage name (leading `_`, not `?`, not FUN_) - by name, the CRT/XDK runtime.
Known case: __chkstk / __alloca_probe 0x00141C10 (symbols_pin.txt) must be flagged reading eax.
Prints VAs, names, counts only (D46). Exit 0 when it runs; the figure is the final RESULT line.
usage: plateau_9.3_entryreg.py
"""
import argparse
import sys
from pathlib import Path

REPO = next(d for d in Path(__file__).resolve().parents if (d / "tools" / "build.py").is_file())
sys.path.insert(0, str(REPO / "tools"))
import byte_compare  # noqa: E402
import call_align  # noqa: E402
import delink  # noqa: E402
import matched_set  # noqa: E402
import progress  # noqa: E402
import xbe_info  # noqa: E402
from iced_x86 import Decoder, FlowControl, InstructionInfoFactory, Mnemonic, OpAccess, OpKind, Register, \
    RegisterExt  # noqa: E402

WATCH = {Register.EAX: "eax", Register.EBX: "ebx", Register.ESI: "esi", Register.EDI: "edi"}
SAVED = {Register.EBX, Register.ESI, Register.EDI}
READS = {OpAccess.READ, OpAccess.COND_READ, OpAccess.READ_WRITE, OpAccess.READ_COND_WRITE}
WRITES = {OpAccess.WRITE, OpAccess.READ_WRITE}  # a conditional write does not end the watch
KNOWN = (0x00141C10, "eax")
FIF = InstructionInfoFactory()


def idiom_write(ins):
    """Full register an idiom sets regardless of its old value (`or r,-1`, `and r,0`, `sub/sbb/xor r,r`), else None.
    sbb r,r reads only CF; iced reports these as READ_WRITE."""
    if ins.op0_kind != OpKind.REGISTER:
        return None
    r = ins.op0_register
    if ins.mnemonic in (Mnemonic.SUB, Mnemonic.SBB, Mnemonic.XOR) and ins.op1_kind == OpKind.REGISTER \
            and ins.op1_register == r:
        return RegisterExt.full_register32(r) if RegisterExt.size(r) == 4 else None
    if ins.mnemonic in (Mnemonic.OR, Mnemonic.AND) and ins.op_count == 2 and ins.op1_kind != OpKind.REGISTER \
            and ins.op1_kind != OpKind.MEMORY and RegisterExt.size(r) == 4:
        v = ins.immediate(1) & 0xFFFFFFFF
        if (ins.mnemonic == Mnemonic.OR and v == 0xFFFFFFFF) or (ins.mnemonic == Mnemonic.AND and v == 0):
            return r
    return None


def first_block_reads(xb, x, va, limit=256):
    """-> (set of WATCH names read before written, n insns) for the first basic block at va; None if unmapped."""
    off = xbe_info.va_to_off(x, va)
    if off is None:
        return None
    d = Decoder(32, xb[off:off + limit], ip=va)
    written, read, touched, n = set(), set(), set(), 0
    for ins in d:
        n += 1
        if ins.mnemonic == Mnemonic.PUSH and ins.op0_kind == OpKind.REGISTER and ins.op0_register in SAVED \
                and ins.op0_register not in touched:
            touched.add(ins.op0_register)  # prologue save
        elif idiom_write(ins) in WATCH:
            r = idiom_write(ins)
            touched.add(r)
            written.add(r)
        else:
            acc = {}
            for u in FIF.info(ins).used_registers():
                r = RegisterExt.full_register32(u.register)
                if r in WATCH:
                    acc.setdefault(r, set()).add(u.access)
            for r, a in acc.items():
                touched.add(r)
                if r not in written and a & READS:
                    read.add(WATCH[r])
                if a & WRITES:
                    written.add(r)
        if ins.flow_control != FlowControl.NEXT:
            break
    return read, n


def main(argv):
    argparse.ArgumentParser(description=__doc__.splitlines()[0]).parse_args(argv)
    try:
        pin, _byname, _t, _xp, xb, x = byte_compare.setup(argparse.Namespace(symbols=None, xbe=None, config=None))
    except byte_compare.Refuse as e:
        sys.exit(f"byte_compare.setup: {e}")
    text = [s for s in x["sections"] if s["name"] == ".text"]
    if len(text) != 1:
        sys.exit(f"{len(text)} .text sections")
    t0, t1 = text[0]["virtualAddr"], text[0]["virtualAddr"] + text[0]["virtualSize"]
    exe = [(s["virtualAddr"], s["virtualAddr"] + s["virtualSize"]) for s in x["sections"] if s["flags"] & 0x4]
    fj = REPO / "derived" / "ghidra" / f"retail-{pin[:8]}" / "applied" / "functions.jsonl"
    gfun = {int(f["entry"], 16): f for f in delink.load_jsonl(fj)}

    inp = progress.load(progress.LAST)
    errs, _fig, _ = progress.compute(inp)
    if errs:
        sys.exit(f"progress.compute errors: {errs[:3]}")
    dom = {s["name"]: s["dominant"] for s in inp["summ"]["sections"]}
    pop = {int(r["entry"], 16) for r in inp["recs"] if progress._counted(r["class"], dom.get(r["section"]))}
    pop |= {g["va"] for g in inp["gaps"]}
    done = {row["va"] for row in inp["last"].get("rows", []) if matched_set.is_done(row)}
    xcls = {int(r["entry"], 16): r["class"] for r in inp["recs"]}
    names, _rows = call_align.table()
    print(f"population {len(pop)} done {len(done)} ghidra functions {len(gfun)}", flush=True)

    def name(va):
        ns = sorted(names.get(va, ()))
        return ns[0] if ns else gfun.get(va, {}).get("name", "-")

    def helper(va):
        n = name(va)
        return xcls.get(va) in ("xdk", "xdk-label", "linker") or (
            n.startswith("_") and not n.startswith("?") and not n.startswith("FUN_"))

    # call sites
    targets, sites = {}, 0
    fns = sorted(va for va in gfun if t0 <= va < t1)
    for k, va in enumerate(fns):
        if k % 2000 == 0:
            print(f"PROGRESS: functions {k}/{len(fns)}", flush=True)
        off = xbe_info.va_to_off(x, va)
        if off is None:
            continue
        for _o, t in call_align.calls(xb[off:off + gfun[va]["size"]], va):
            sites += 1
            targets[t] = targets.get(t, 0) + 1
    print(f"PROGRESS: functions {len(fns)}/{len(fns)}", flush=True)
    flagged, skipped = [], 0
    for t in sorted(targets):
        if not any(lo <= t < hi for lo, hi in exe):
            skipped += 1
            continue
        r = first_block_reads(xb, x, t)
        if r is None:
            skipped += 1
            continue
        if r[0]:
            flagged.append((t, sorted(r[0])))

    # known case
    kr = first_block_reads(xb, x, KNOWN[0])
    known_ok = kr is not None and KNOWN[1] in kr[0] and KNOWN[0] in dict(flagged)
    print(f"known case: 0x{KNOWN[0]:08X} {name(KNOWN[0])}: reads {sorted(kr[0]) if kr else None}, "
          f"is a call target {KNOWN[0] in targets}, flagged {KNOWN[0] in dict(flagged)} -> "
          f"{'PASS' if known_ok else 'FAIL'}")

    print(f"call rel32 sites {sites}, distinct targets {len(targets)} (outside executable sections or unmapped: "
          f"{skipped})")
    print("flagged targets: VA | name | regs read | in table | matched | helper | function entry | callers")
    cnt = {"table": 0, "matched": 0, "helper": 0, "entry": 0, "other": 0}
    for t, regs in flagged:
        it, m, h, e = t in pop, t in done, helper(t), t in gfun or t in pop
        cnt["table"] += it
        cnt["matched"] += m
        cnt["helper"] += h
        cnt["entry"] += e
        cnt["other"] += not (it or h)
        print(f"- 0x{t:08X} | {name(t)} | {','.join(regs)} | {'y' if it else 'n'} | {'y' if m else 'n'} | "
              f"{'y' if h else 'n'} | {'y' if e else 'n'} | {targets[t]}")
    print(f"RESULT: entry-register flagged {len(flagged)} distinct call targets of {len(targets)}; in the 7,942 table "
          f"{cnt['table']}, matched {cnt['matched']}, CRT/XDK helper by name {cnt['helper']}, neither {cnt['other']}, "
          f"not a function entry {len(flagged) - cnt['entry']}; known case __chkstk "
          f"{'PASS' if known_ok else 'FAIL'}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
