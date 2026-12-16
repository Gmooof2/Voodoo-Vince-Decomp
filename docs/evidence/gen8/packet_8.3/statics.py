"""8.3 T2.c6 evidence (read-only; nothing applied: 8.3 rules these classes): what the emitted-name form `_N` frees for
the file-scope statics of census classes C2 (no-public/data-name) and C3 (no-public/static-func), and what resolving the
5 C6 keys (no-public/lib-data) as `_D3D__RenderState+<off>` frees. Figures land in statics.md beside this script.

Census in memory through census_8.2_demo.py's Ctx (as literals.py; its lever / effect / blocking reused by subclass).
Key split: name_form.py part C's rule (name_form.pdb_walk records at the key's protoTarget; one record, one protoTarget):
  U = C and C++ file-scope S_LDATA32 whose name sits at one proto VA (module records), plus C cdecl S_LPROC32 unique;
  S = the same file-scope S_LDATA32 set whose name sits at 2+ proto VAs. D78: no function-local or C++ proc names.
1 lists U and S (retail key VA, `_N`, unit).
2 U: naming_levers.lever over N["held"] (alone, with co-blockers); replant of every U key as `_N` on ONE scratch copy
  of symbols_pin.txt + pin_hand.txt + compiler_pin.md (pin_rows State copy repointed: evid = the scratch compiler_pin.md
  text, hand_path = the scratch pin_hand.txt; the 7.1 T7 hand route). Tags: func `retail-disasm` (the 7.1 precedent);
  data `retail-disasm+cl-listing` (TAGS hand route for data; data `retail-disasm` is the label route, `_s_<VA>` names
  only: a one-line control shows it). Round 1 fails per line; refused lines dropped until a fail-free copy;
  candidates.compute with SYMS_PIN = that copy vs the base copy (Lit.effect).
3 S: one shared name planted at every retail key VA it has, same route; pin_rows per line; byte_compare.unique_va /
  resolve on a name with those VAs (in memory).
4 U evidence: census sites per key, those whose E["res"] carries a protoTarget, distinct protoTargets and records there.
5 C6: scratch symbols.txt copies without the xbsymdb label rows inside [table, table + record size): minimal (rows up to
  the highest key) and all; candidates.member_extents + resolve_target on the 5 keys; candidates.compute (SYMS = copy)
  vs an unchanged copy: held rows freed, rows passing today that fail, rows (incl. matched) with a site at a label VA.
Copies live in .run/8.3/t2/c6/ and are deleted. Prints names, VAs and counts only (D46).
Usage: statics.py [--repo DIR]. Exit 0 when every block printed; 2 on a refused input.
"""
import argparse
import bisect
import copy
import importlib.util
import re
import shutil
import sys
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
WANT_U, WANT_S = (9, 36, 2), 43  # name_form.md:51-57: C unique, C++ unique, C cdecl procs; shared C++ file scope
C6 = (0x00167678, 0x0016767C, 0x001676B8, 0x0016771C, 0x0016773C)
TABLE = "_D3D__RenderState"
HEAD = "### Hand pins (8.3 T2.c6 trial)"
DTAG, FTAG = "retail-disasm+cl-listing", "retail-disasm"


def load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


lit = load("literals_83", HERE / "literals.py")
nf = load("name_form_83", HERE / "name_form.py")
demo = lit.load_demo()
hx, nb = lit.hx, lit.nb


class St(lit.Lit):
    """Lit with its own scratch (.run/8.3/t2/c6); lever / size / blocking / effect inherited."""

    def __init__(self, repo, scr):
        self.demo = demo
        made = [p for p in (repo / ".run" / "8.2", repo / ".run" / "8.2" / "t13", repo / ".run" / "8.2" / "t13" / "c3")
                if not p.exists()]
        self.cx = cx = demo.Ctx(repo)
        for p in reversed(made):
            if p.is_dir() and not any(p.iterdir()):
                p.rmdir()
        cx.scr = scr
        self.repo, self.nl, self.pr, self.cand = repo, cx.nl, cx.pr, cx.cand
        self.img, self.x, self.E = cx.img, cx.x, cx.E
        self.held = cx.N["held"]


def unit(m):
    return re.split(r"[\\/]", m)[-1]


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--repo")
    a = ap.parse_args()
    repo = demo.find_repo(a.repo)
    scr = repo / ".run" / "8.3" / "t2" / "c6" / "trial"
    scr.mkdir(parents=True, exist_ok=True)
    step, NSTEP = 0, 9

    def tick():
        nonlocal step
        step += 1
        demo.prog("steps", step, NSTEP)
    demo.prog("steps", 0, NSTEP)
    try:
        return run(repo, scr, tick)
    finally:
        shutil.rmtree(scr, ignore_errors=True)


def run(repo, scr, tick):
    S = St(repo, scr)
    cx, cand, pr, img = S.cx, S.cand, S.pr, S.img
    tick()

    # ---------------------------------------------------------------- 1. split (name_form part C's rule)
    drecs, procs = nf.pdb_walk(img)
    at_d, at_p, vas_d, vas_p = defaultdict(list), defaultdict(list), defaultdict(set), defaultdict(set)
    for r in drecs:
        at_d[r[0]].append(r)
        vas_d[r[1]].add(r[0])
    for r in procs:
        at_p[r[0]].append(r)
        vas_p[r[1]].add(r[0])
    U, SH = [], []  # (key, retail VA, record, kind label)
    nrec = {}  # key -> (record entries at protoTarget, distinct (address, name), distinct modules)
    for sub, at, vas, isproc in (("no-public/data-name", at_d, vas_d, False),
                                 ("no-public/static-func", at_p, vas_p, True)):
        for k in cx.subs[sub]:
            pts = cx.ptargets(k)
            recs = [r for pt in pts for r in at.get(pt, ())]
            if isproc:
                recs = [r for r in recs if r[0] in cx.x["procs"]]
            if not recs or len({r[1] for r in recs}) > 1 or len(pts) > 1:
                continue
            r = recs[0]
            nrec[k] = (len(recs), len({(x[0], x[1]) for x in recs}), len({x[3] for x in recs}))
            kinds = "/".join(sorted({x[2] for x in recs}))
            shared = len(vas[r[1]]) > 1
            if isproc:
                if r[4] == "c" and nf.proc_cc(r[6]) == "cdecl" and kinds == "S_LPROC32" and not shared:
                    U.append((k, k[1], r, "C proc"))
            elif r[5] is None and kinds == "S_LDATA32":
                (SH if shared else U).append((k, k[1], r, "C data" if r[4] == "c" else "C++ data"))
    cu = Counter(lab for *_x, lab in U)
    print("== 1. key sets")
    print(f"  split as name_form: U {len(U)}: C data {cu['C data']}, C++ data {cu['C++ data']}, C cdecl procs "
          f"{cu['C proc']} (name_form.md: {WANT_U[0]} + {WANT_U[1]} + {WANT_U[2]}); S {len(SH)} (name_form.md: {WANT_S})")
    bad = [r[1] for _k, _t, r, _l in U + SH if not re.fullmatch(r"[A-Za-z_]\w*", r[1])]
    print(f"  record names not a plain identifier: {len(bad)}")
    # expert correction: a `$`-name (`$S<n>`, a local-static init guard) emits a function-local decorated name: set G
    isg = lambda e: e[2][1].startswith("$")  # noqa: E731
    print(f"  `$`-names: U data {sum(1 for e in U if isg(e) and e[3] != 'C proc')} of "
          f"{sum(1 for e in U if e[3] != 'C proc')}; S {sum(1 for e in SH if isg(e))} of {len(SH)}")
    G = [e for e in U + SH if isg(e)]
    U, SH = [e for e in U if not isg(e)], [e for e in SH if not isg(e)]
    print(f"  after the move: U {len(U)}; S {len(SH)}; G {len(G)} (not plantable)")
    # one-record test: pdb_walk reads the DBI module symbol streams only (no global stream)
    du = [nrec[e[0]] for e in U]
    print(f"  dedupe (U): record entries at protoTarget 1 for {sum(1 for d in du if d[0] == 1)} keys, 2+ for "
          f"{sum(1 for d in du if d[0] > 1)}; distinct (address, name) 1 for {sum(1 for d in du if d[1] == 1)}; "
          f"distinct modules 1 for {sum(1 for d in du if d[2] == 1)}")
    for lab, L in (("U", U), ("S", SH), ("G", G)):
        for k, t, r, kl in sorted(L, key=lambda e: e[1]):
            print(f"  {lab} {hx(t)} _{r[1]} {unit(r[3])} ({kl}; proto {hx(r[0])})")
    tick()

    # ---------------------------------------------------------------- 2. U lever + replant
    print("== 2. U lever (naming_levers.lever over N[\"held\"])")
    for lab, L in (("U", U), ("U data", [e for e in U if e[3] != "C proc"]), ("U procs", [e for e in U if e[3] == "C proc"]),
                   ("S", SH)):
        lv, al, wi = S.lever([e[0] for e in L])
        print(f"  {lab} ({len(L)} keys): carriers {len(lv['carry'])}; alone {al[0]} rows {nb(al[1])} B; with co "
              f"{wi[0]} rows {nb(wi[1])} B")
    pin_base = cx.pin_base if cx.pin_base.endswith("\n") else cx.pin_base + "\n"
    hand_base = (repo / "config" / "pin_hand.txt").read_text(encoding="utf-8")
    hand_base = hand_base if hand_base.endswith("\n") else hand_base + "\n"
    evid_base = (repo / "docs" / "evidence" / "compiler_pin.md").read_text(encoding="utf-8")
    evid_base = evid_base if evid_base.endswith("\n") else evid_base + "\n"

    def pline(t, r, tag=None):
        if r[2] == "S_LPROC32":
            return f"{hx(t)} func 0x{cx.x['procs'][r[0]]:X} _{r[1]} {tag or FTAG} disasm-verified", "func", tag or FTAG
        return f"{hx(t)} data - _{r[1]} {tag or DTAG} disasm-verified", "data", tag or DTAG

    def plant(ents, label):
        """ents [(t, r, tag or None)] -> {first: {i: fails}, admitted: [i], rounds, rows (final copy), moved}."""
        ev = evid_base + "\n" + HEAD + "\n"
        n0 = len(ev.split("\n")) - 1  # lines before the first bullet
        bl = {}
        for i, (t, r, _tg) in enumerate(ents):
            bl[i] = n0 + i + 1
            ev += (f"- `_{r[1]}` {hx(t)} (8.3 T2.c6 trial: file-scope static `{r[1]}` {r[2]} in {unit(r[3])}; "
                   f"emitted name `_{r[1]}`, name_form.md section 1)\n")
        ep, hp, pp = scr / f"compiler_pin_{label}.md", scr / f"pin_hand_{label}.txt", scr / f"pin_{label}.txt"
        ep.write_bytes(ev.encode("utf-8"))
        lines = {i: pline(t, r, tg) for i, (t, r, tg) in enumerate(ents)}
        nbase = len(pin_base.split("\n"))
        cur, first, rounds = list(range(len(ents))), None, 0
        try:
            while True:
                rounds += 1
                hand = hand_base + "".join(
                    f"{hx(ents[i][0])}\t_{ents[i][1][1]}\t{lines[i][1]}\t{lines[i][2]}\tevidence-found\t"
                    f"compiler_pin.md:{bl[i]} {HEAD}\n" for i in cur)
                hp.write_bytes(hand.encode("utf-8"))
                pp.write_bytes((pin_base + "".join(lines[i][0] + "\n" for i in cur)).encode("utf-8"))
                s0 = copy.copy(cx.st)
                s0.evid, s0.hand_path = ev, hp
                try:
                    s2 = s0.replant(pp)
                except pr.Refuse as e:
                    return {"refused_file": str(e)}
                by = {r["line"]: r for r in s2.rows}
                res = {i: (by[nbase + j]["fails"] if nbase + j in by else ["no row"]) for j, i in enumerate(cur)}
                if first is None:
                    first = res
                if not any(res.values()) or not cur:
                    break
                cur = [i for i in cur if not res[i]]
            moved = sum(1 for r in cx.st.rows if r["line"] not in by or r["fails"] != by[r["line"]]["fails"])
            rows = cx.compute(pp) if label.startswith("U") else None
        finally:
            for p in (ep, hp, pp):
                p.unlink(missing_ok=True)
        return {"first": first, "admitted": cur, "rounds": rounds, "rows": rows, "moved": moved}

    bp = scr / "pin_base.txt"
    bp.write_bytes(pin_base.encode("utf-8"))
    try:
        base = cx.compute(bp)
    finally:
        bp.unlink(missing_ok=True)
    tick()
    # control: unchanged copies through the same plant path (no lines) reproduce today's fails
    ctl = plant([], "ctl")
    print(f"  control (no lines planted, scratch evid/hand): existing rows whose fails moved {ctl.get('moved')}")
    dctl = next(e for e in U if e[3] != "C proc")
    c2 = plant([(dctl[1], dctl[2], "retail-disasm")], "dctl")
    print(f"  control data tag `retail-disasm` ({hx(dctl[1])} _{dctl[2][1]}): pin_rows "
          f"{';'.join(c2['first'][0]) or 'admitted'}")
    P = plant([(t, r, None) for _k, t, r, _l in U], "U")
    tick()
    print(f"== 2. U replant: lines planted {len(U)}")
    if "refused_file" in P:
        print(f"  pin_rows REFUSED the copy: {P['refused_file']}")
        return 2
    fr = Counter(";".join(f) or "admitted" for f in P["first"].values())
    print("  round 1 pin_rows: " + ", ".join(f"{k} {v}" for k, v in sorted(fr.items(), key=lambda kv: (-kv[1], kv[0]))))
    for i, f in sorted(P["first"].items()):
        if f:
            print(f"    refused {hx(U[i][1])} _{U[i][2][1]}: {';'.join(f)}")
    print(f"  rounds to a fail-free copy {P['rounds']}; lines admitted {len(P['admitted'])}; existing rows whose fails "
          f"moved {P['moved']}")
    freed, partly, other = S.effect(base, P["rows"])
    print(f"  held rows freed (failing -> passing), measured: {len(freed)} rows {nb(sum(x['size'] for x in freed))} B")
    for x in freed:
        print(f"    freed {hx(x['va'])} {x['size']} B")
    print(f"  rows whose blocking targets dropped but still failing: {len(partly)} rows "
          f"{nb(sum(x['size'] for x in partly))} B")
    for x in partly:
        print(f"    partly {hx(x['va'])}: {cand.fails(x)}")
    print(f"  rows passing now that are not held rows: {other}")
    adm = [U[i] for i in P["admitted"]]
    lv, al, _wi = S.lever([e[0] for e in adm])
    la = {S.held[i][0]["va"] for i in lv["alone"]}
    fv = {x["va"] for x in freed}
    print(f"  vs lever alone over the admitted keys ({al[0]} rows): both {len(la & fv)}; lever only {len(la - fv)}; "
          f"replant only {len(fv - la)}")
    for va in sorted(la - fv):
        a2 = P["rows"].get(va)
        print(f"    lever-only {hx(va)}: {'not a lane row' if a2 is None else cand.fails(a2) or 'passes'}")
    for va in sorted(fv - la):
        print(f"    replant-only {hx(va)}: needs " + ", ".join(S.nl.key_str(k) for k in sorted(
            cx.held[va][1], key=S.nl.key_sort)))

    # ---------------------------------------------------------------- 3. S: one shared name
    print("== 3. S shared name")
    byn = defaultdict(list)
    for _k, t, r, _l in SH:
        byn[r[1]].append((t, r))
    multi = {n: v for n, v in byn.items() if len(v) > 1}
    print(f"  S names {len(byn)}; names with 2+ retail key VAs among S {len(multi)} (keys {sum(len(v) for v in multi.values())}); "
          f"names with one retail key VA {len(byn) - len(multi)}")
    gen = sorted({e[2][1] for e in G})
    print(f"  G names (`$`, moved out of S/U): {len(gen)} names, {len(G)} keys: " + ", ".join(gen))
    um = defaultdict(set)  # (module, name) -> proto VAs of file-scope S_LDATA32 module records
    for x in drecs:
        if x[5] is None and x[2] == "S_LDATA32":
            um[(x[3], x[1])].add(x[0])
    uq_keys = sum(1 for _k, _t, r, _l in SH if len(um[(r[3], r[1])]) == 1)
    uq_names = sum(1 for n, v in byn.items() if all(len(um[(r[3], r[1])]) == 1 for _t, r in v))
    print(f"  keyed by (unit, name): S keys unique {uq_keys} of {len(SH)}; S names with every key unique "
          f"{uq_names} of {len(byn)}")
    plain = sorted((len(v), n) for n, v in multi.items() if n not in gen)
    if plain:
        n = plain[0][1]  # the plain-identifier name with the fewest retail key VAs
        ents = sorted(multi[n])
        Q = plant([(t, r, None) for t, r in ents], "S")
        if "refused_file" in Q:
            print(f"  pin_rows REFUSED the copy: {Q['refused_file']}")
        else:
            print(f"  planted `_{n}` at " + ", ".join(hx(t) for t, _r in ents) + " (units "
                  + ", ".join(unit(r[3]) for _t, r in ents) + f"; proto VAs of the name {len(vas_d[n])})")
            for i, f in sorted(Q["first"].items()):
                print(f"    round 1 {hx(ents[i][0])}: {';'.join(f) or 'admitted'}")
            print(f"    rounds {Q['rounds']}; lines admitted in the final copy {len(Q['admitted'])}")
        nb2 = {f"_{n}": {t for t, _r in ents}}
        bc = nf.byte_compare
        print(f"  byte_compare.unique_va(`_{n}` at {len(ents)} VAs) -> {hx(bc.unique_va(nb2, '_' + n))}")
        sym = {"class": 3, "section": 9, "value": 0, "name": "_" + n}  # our static datum (class 3, a data section)
        Sx, _dyn = bc.resolve({"sections": []}, sym, {"section": 1, "value": 0}, 0, nb2)
        print(f"  byte_compare.resolve(static `_{n}`, table holding both VAs) -> {hx(Sx)} -> "
              f"{'resolved' if Sx is not None else 'masked'}")
        Sx1, _dyn = bc.resolve({"sections": []}, sym, {"section": 1, "value": 0}, 0, {"_" + n: {ents[0][0]}})
        print(f"  same with one VA only -> {hx(Sx1)} -> {'resolved' if Sx1 is not None else 'masked'}")
    tick()

    # ---------------------------------------------------------------- 4. U evidence strength
    print("== 4. U evidence (census sites per key)")
    from iced_x86 import Decoder, MemorySizeExt, OpKind
    import pdb_types
    pmod = defaultdict(set)  # proto proc VA -> PDB modules
    for x in procs:
        pmod[x[0]].add(x[3])
    dis, single, tot = 0, 0, [0, 0, 0]
    modc, extc = Counter(), Counter()
    for k, t, r, kl in sorted(U, key=lambda e: e[1]):
        sites = cx.sites_of(k)
        pts, rec, wpt = set(), set(), 0
        mods, widths = Counter(), []
        for rr, s in sites:
            y = cx.E["res"].get((f"0x{rr['va']:08X}", s["off"]))
            if y and y.get("protoTarget"):
                wpt += 1
                pt = int(y["protoTarget"], 16)
                pts.add(pt)
                rec |= {x[1] for x in (at_p if kl == "C proc" else at_d).get(pt, ())}
            # module check: the referring row's prototype twin (its symbol's proto proc) and that proc's PDB module
            tw = cx.x["byname"].get(rr.get("symbol") or (y or {}).get("rowSymbol"), ())
            tm = set().union(*(pmod.get(v, set()) for v in tw)) if tw else set()
            mods["same" if tm == {r[3]} else "other" if tm else "no twin"] += 1
            # access width at the site (data only): memory operand size; an imm/lea address carries none
            if kl != "C proc":
                rb = img.rbytes(rr["va"], rr["size"])
                w = None
                for ins in Decoder(32, bytes(rb or b""), ip=rr["va"]):
                    if ins.ip <= rr["va"] + s["off"] < ins.ip + ins.len:
                        mem = any(ins.op_kind(i) == OpKind.MEMORY for i in range(ins.op_count)) \
                            and (ins.memory_displacement & 0xFFFFFFFF) == s["target"]
                        w = MemorySizeExt.size(ins.memory_size) if mem else 0
                        break
                widths.append((w, s["target"] - t))
        mstate = "same" if mods["same"] == len(sites) else "other" if mods["other"] else "no twin"
        modc[mstate] += 1
        if kl == "C proc":
            est = "start at protoTarget (proc)" if pts == {r[0]} else "start differs"
            wtxt = "-"
        else:
            try:
                sz = pdb_types.tsize(r[6])
                sz = min(sz) if isinstance(sz, (set, frozenset)) else sz
            except (pdb_types.TypeSizeError, KeyError, ValueError):
                sz = None
            start = pts == {r[0]}
            ws = [w for w, _o in widths]
            if not start:
                est = "start differs"
            elif sz is None:
                est = "size unknown"
            elif any(w is None for w in ws):
                est = "access undecoded"
            elif all(o + w <= sz for w, o in widths):
                est = "fits"
            else:
                est = "access past the record"
            wtxt = f"size {sz}; widths " + "/".join(str(w) for w in sorted({w for w in ws if w is not None}))
        extc[est] += 1
        agree = len(pts) == 1 and len(rec) == 1
        dis += not agree
        single += len(sites) == 1
        print(f"  {hx(t)} _{r[1]}: sites {len(sites)}; with protoTarget {wpt}; protoTargets {len(pts)}; records "
              f"{len(rec)}; {'agree' if agree else 'DISAGREE'}; twin module {mstate}; {wtxt}; {est}")
        tot[0] += len(sites)
        tot[1] += wpt
        tot[2] += wpt < len(sites)
    print(f"  keys with a disagreement {dis}; keys with a single site {single}; of {len(U)}")
    print(f"  sites {tot[0]}; with protoTarget {tot[1]}; keys with a site lacking a protoTarget {tot[2]}")
    print("  record module == every referring row's proto twin module: "
          + ", ".join(f"{a} {v}" for a, v in sorted(modc.items())))
    print("  record start == protoTarget and access width within the record size: "
          + ", ".join(f"{a} {v}" for a, v in sorted(extc.items())))
    tick()

    # ---------------------------------------------------------------- 5. C6
    print("== 5. C6")
    import vv_inputs
    cfg = vv_inputs.load_config()
    exe = vv_inputs.input_path("prototype_dir", "default.exe", cfg).read_bytes()
    pdb_b = vv_inputs.input_path("prototype_dir", "default.pdb", cfg).read_bytes()
    tva = next(iter(cx.x["byname"].get(TABLE, ())), None)
    pins = [ln for ln in pin_base.split("\n") if ln.split()[3:4] == [TABLE]]
    g = int(pins[0].split()[0], 16) if len(pins) == 1 else None
    size = cx.ns.rec_size(cx.x["drecs"], tva, TABLE) if tva is not None else None
    if g is None or not isinstance(size, int):
        print(f"REFUSED {TABLE}: pin rows {len(pins)}, record size {size}")
        return 2
    print(f"  {TABLE} pinned {hx(g)}; record size 0x{size:X}; [{hx(g)}, {hx(g + size)})")
    syms_txt = cand.SYMS.read_text(encoding="utf-8")
    sl = syms_txt.split("\n")
    inside = [(i, ln) for i, ln in enumerate(sl) if ln.strip() and not ln.startswith("#")
              and g < int(ln.split()[0], 16) < g + size]
    print(f"  symbols.txt rows inside: {len(inside)} (sources "
          + ", ".join(f"{s} {v}" for s, v in sorted(Counter(ln.split()[-2] for _i, ln in inside).items())) + ")")
    labels = {int(ln.split()[0], 16): " ".join(ln.split()[3:-2]) for _i, ln in inside}

    def comp(syms):
        old = cand.SYMS
        cand.SYMS = syms
        try:
            res = cand.compute()
            funcs, data = cand.load_symbols()
        finally:
            cand.SYMS = old
        data = cand.member_extents(funcs, data, pdb_b, exe, img, None)
        ds = [d[0] for d in data]
        kres = [cand.resolve_target(k, 0, 0, funcs, ds, data) for k in C6]
        rows = {r["va"]: r for r in res["out"] + res["near"] + res["amb"]}
        return rows, kres

    variants = [("unchanged copy", set()),
                ("minimal", {i for i, ln in inside if int(ln.split()[0], 16) <= max(C6)}),
                ("all", {i for i, _ln in inside})]
    out = {}
    for lab, drop in variants:
        p = scr / f"symbols_{lab.split()[0]}.txt"
        p.write_bytes("\n".join(ln for i, ln in enumerate(sl) if i not in drop).encode("utf-8"))
        try:
            out[lab] = comp(p)
        finally:
            p.unlink(missing_ok=True)
        tick()
    b_all, b_k = out["unchanged copy"]
    live = {va: r for va, r in b_all.items() if not r.get("done")}
    ctl_same = set(live) == set(base) and all(base[va]["pass"] == r["pass"] for va, r in live.items())
    print(f"  control (unchanged copy): keys " + ", ".join(f"{hx(k)} {st}" for k, (st, _m) in zip(C6, b_k))
          + f"; pass states equal the base compute: {'yes' if ctl_same else 'no'}")
    lab_vas = set(labels)
    held = {r["va"] for r, _nd in S.held}
    for lab, drop in variants[1:]:
        rows, kres = out[lab]
        print(f"  {lab}: symbols.txt rows removed {len(drop)}: "
              + ", ".join(f"{sl[i].split()[0]} {' '.join(sl[i].split()[3:-2])}" for i in sorted(drop)))
        print("    keys: " + ", ".join(f"{hx(k)} {st}/{m}" for k, (st, m) in zip(C6, kres)))
        fr2, pt2, ot2 = S.effect(live, {va: r for va, r in rows.items() if not r.get("done")})
        print(f"    held rows freed (failing -> passing), measured: {len(fr2)} rows {nb(sum(x['size'] for x in fr2))} B: "
              + ", ".join(hx(x["va"]) for x in fr2))
        print(f"    rows whose blocking targets dropped but still failing: {len(pt2)}; passing now, not held: {ot2}")
        for x in pt2:
            print(f"      partly {hx(x['va'])}: {cand.fails(x)}")
        lost = [va for va, r in b_all.items() if r["pass"] and va in rows and not rows[va]["pass"]]
        print(f"    rows passing today that fail after: {len(lost)}" + (": " + ", ".join(hx(v) for v in lost) if lost else ""))
        dl = {int(sl[i].split()[0], 16) for i in drop}
        refs = [(va, r) for va, r in b_all.items() if any(s["target"] in dl for s in r["sites"])]
        rp = [va for va, r in refs if r["pass"] or r.get("done")]
        chg = [va for va in rp if va in rows and (not rows[va]["pass"] and b_all[va]["pass"])]
        print(f"    rows with a site at a removed label VA: {len(refs)} (passing or matched {len(rp)}; of them "
              f"failing after {len(chg)}; held {sum(1 for va, _r in refs if va in held)})")
        for va, r in refs:
            for s in r["sites"]:
                if s["target"] in dl:
                    a = next((x for x in rows[va]["sites"] if x["off"] == s["off"]), None) if va in rows else None
                    print(f"      {hx(va)}{' matched' if r.get('done') else ''} -> {hx(s['target'])} "
                          f"{labels[s['target']]}: resolved {s['resolved']} -> {a['resolved'] if a else '-'}")
    # by name: our source text and the T5 applied tables
    srcn = Counter()
    for f in (repo / "src").rglob("*"):
        if f.suffix.lower() in (".c", ".cpp", ".h", ".hpp", ".inl") and f.is_file():
            t = f.read_text(encoding="utf-8", errors="replace")
            for n in labels.values():
                c = len(re.findall(r"(?<![\w])" + re.escape(n) + r"(?![\w])", t))
                if c:
                    srcn[n] += c
    print(f"  label names in src/ text: {len(srcn)} names, {sum(srcn.values())} occurrences"
          + (": " + ", ".join(f"{n} {v}" for n, v in sorted(srcn.items())) if srcn else ""))
    print(f"  label VAs {len(lab_vas)}; names {len(set(labels.values()))}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
