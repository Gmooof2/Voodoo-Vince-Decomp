"""9.3 T9.c1 plateau classifier (read-only on every tracked input), from 8.4 T16.c1's plateau_8.4.py: every unmatched
retail function of progress.py's population counted once by what would settle it, in one of 8 categories.

Universe: progress.py's counted population (load + _counted + listed gaps) minus gate-done rows (matched_set.is_done).
Join per VA, first that applies: its lane rows (pool_buckets.assign, identical + near + named; 9.3: the named lane is
its own lane, candidates' `named` rows, a third assign call) by bucket; else its off-pool rows (offpool_census.census:
ambiguous residue / near outside the lane / absent); else no prototype row (accepted pin -> attempts, else none).
Need-key kinds: naming_levers build/needs_compute/census_compute (in memory). Wall classes: the note's last `cause:` /
T11 `class` clause, else docs/evidence/gen8/wall_classes_8.4.md, else unknown.
pool_buckets.main(--offpool) runs once with its --out in <scratch>/pb (deleted after); assign and census are wrapped
to capture their data; census' returned lines (in memory, never the .md) give the per-row verdicts.
A VA reached by 2+ rows takes the first category in ORDER. Rows no rule places: `unplaced/<why>` (still summed).
Split of the walls (permanent + codegen), 9.3: codegen-stuck = own name settled (accepted func pin, or an
identical/near lane row's prototype PDB name) in a delinked game unit AND no route / new-class / hand-pin need key
(naming_levers rkeys) AND no named-lane row in a NAMED_KEYED bucket; every other walled row is naming-bound.
Writes docs/evidence/gen9/plateau_9.3_rows.md (VAs, names, bytes, classes only, D46); prints the summary.
Exit 1: categories do not sum to the universe (rows, bytes), a row unplaced by category, the universe differs from
progress.md's remainder (difference printed by VA set, never forced), or a known answer missed.
usage: plateau_9.3.py [--scratch DIR]  (default <open phase run dir>/plateau)
"""
import argparse
import contextlib
import io
import re
import shutil
import sys
import tomllib
from collections import Counter, defaultdict
from pathlib import Path

REPO = next(d for d in Path(__file__).resolve().parents if (d / "tools" / "build.py").is_file())
sys.path.insert(0, str(REPO / "tools"))
import matched_set  # noqa: E402
import naming_levers as nl  # noqa: E402
import offpool_census as oc  # noqa: E402
import pool_buckets as pb  # noqa: E402
import progress  # noqa: E402

OUT_MD = REPO / "docs/evidence/gen9/plateau_9.3_rows.md"
WALL_MD = REPO / "docs/evidence/gen8/wall_classes_8.4.md"
MATCHED = REPO / "config/matched_set.toml"
ORDER = ["permanent", "codegen", "tool", "ruling", "newclass", "route", "attempts", "none"]
LANES = ["identical", "near", "named"]  # pool_buckets.main's assign calls, in call order (pool_buckets.py:726-728)
MEANING = {"attempts": "more attempts: no name missing, unclaimed or unfinished work",
           "route": "a name or unit release an existing ruled route would give",
           "newclass": "a name needing a new evidence class or a hand pin",
           "ruling": "declined (asked and declined/held) or never asked",
           "tool": "a tool, delink or relink change",
           "codegen": "a lever no thinker found (sub-class = wall class)",
           "permanent": "wall-d45 and asm-only bodies (C0084; D165 admits one helper only)",
           "none": "no evidence: no name, no route, no candidate class"}
BUCKET_CAT = {"wall-d45": "permanent",
              "wall-dir32": "tool", "bodymax": "tool", "cut-wall-attempted": "tool", "cut-body-merged": "tool",
              "refused-by-tool": "route",
              "held-d78-inline": "attempts", "unit-coupled": "attempts", "inline-only": "attempts",
              "pin-only-alias": "attempts", "large": "attempts", "ready": "attempts", "ready-opt-unknown": "attempts",
              "wall-data-name": "newclass", "folded-template-name": "newclass", "callee-unnamed": "newclass",
              "xdk-callee-unnamed": "newclass", "cut-nosym": "newclass", "cut-extent": "newclass",
              "wall-d78": "ruling", "held-d78": "ruling", "relink-refused": "ruling"}
CODEGEN_B = {"wall-thinker", "past-stop", "past-stop-thinker"}
KEYED_B = {"reloc-provisional", "reloc-code", "reloc-data", "stl", "stl-reloc"}
KIND_CAT = {"ruling": "ruling", "hand-pin": "newclass", "new-class": "newclass", "route": "route"}
# Named-lane keyed rows carry no naming_levers key (its census reads the identical/near pool only): placed by bucket,
# as BUCKET_CAT's callee-unnamed / wall-data-name (newclass) and C0557's reloc-provisional (route: promote the pin).
NAMED_KEYED = {"reloc-provisional": "route", "reloc-code": "newclass", "reloc-data": "newclass",
               "stl": "newclass", "stl-reloc": "newclass"}
NAMING_KINDS = {"route", "new-class", "hand-pin"}  # rkeys kinds that make a walled row naming-bound
CLASSES = ["x87 order", "register choice", "stack layout", "merged tail", "inlining", "rule wall",
           "schedule/block layout", "unknown"]  # as wall_classes_8.4.py CLASSES
DECLINED = re.compile(r"\bheld\b|declined|\bK\d+\b|V8\.\d+-R")
K38 = "docs/evidence/gen9/k38_9.3.md"
K39 = "docs/evidence/gen9/k39_9.3.md"
# va -> (category, sub-class, cited source). K38/K39 landed 9.3 T6 (D165, D166; tasks/T6.md:4-33); their matched rows
# (0x000B1D39, 0x00116013, 0x000DF1C5, 0x000DF2B5) left the universe; the rest carry their measured cause.
OVERRIDES = {0x001162EF: ("codegen", "x87 order", f"{K38}:25-27 (99.72, ApproxLength sum order x,z,y)"),
             0x0009DFC9: ("codegen", "stack layout", f"{K38}:28-29 (99.94, two stack slots swapped)"),
             0x0009E321: ("codegen", "x87 order", f"{K38}:30-32 (98.16, fadd m32 vs fld; faddp)"),
             0x000CBF57: ("codegen", "register choice", f"{K38}:33-35 (98.24, esi/edi for GetSurfaceLevel)"),
             0x000C28FB: ("permanent", "asm outside D165 (second SSE block)", f"{K38}:36-38"),
             0x0010FE2A: ("permanent", "asm outside D165 (core-B block)", f"{K38}:39-40"),
             0x000FFE20: ("tool", "relink co-referrer wall C0520 (pair 0x000FFE41 unmatched)", f"{K39}:11-14,35"),
             0x000FFE41: ("codegen", "schedule/block layout", f"{K39}:36-39 (99.40, x87 fmul placement; D78 name "
                                                              "0x000FFC5C)"),
             # K45's held rows are Read/Write (held.md:103-104); 8.4 keyed their callees 0x00037213/0x00037237,
             # which are not in the population, so that override never applied.
             **{v: ("ruling", "declined-K45", "docs/evidence/gen8/packet_8.4/held.md:103-104,184-186; "
                                              "packet_8.4.md:90,124 (K45 stays held)")
                for v in (0x000371D5, 0x000371F4)}}
KNOWN = [(0x00133F82, "codegen", "inlining"), (0x0011740E, "tool", None), (0x000DDE5B, "permanent", "wall-d45"),
         (0x0009E321, "codegen", "x87 order"), (0x000C28FB, "permanent", None), (0x000FFE20, "tool", None),
         (0x000371D5, "ruling", "declined-K45")]
GONE = [0x000B1D39, 0x00116013, 0x000DF1C5, 0x000DF2B5]  # matched at T6: must not be in the universe


def note_class(text):
    """Last `cause: <class>` or `T11: class <class>` clause of a note -> a CLASSES entry, or None."""
    best = (-1, None)
    for m in re.finditer(r"(?:cause:|T11: class)\s+", text or ""):
        for c in CLASSES:
            if text.startswith(c, m.end()) and m.start() > best[0]:
                best = (m.start(), c)
    return best[1]


def wall_md_classes():
    """wall_classes_8.4.md `## Rows` (11 fields) -> {va: class}, a build-failed row takes its prior; the T12 rule-wall
    list -> rule wall."""
    out, t12 = {}, False
    for ln in WALL_MD.read_text(encoding="utf-8").splitlines():
        if ln.startswith("## "):
            t12 = ln.startswith("## T12 rule-wall list")
        elif t12:
            out.update({int(v, 16): "rule wall" for v in re.findall(r"0x([0-9A-F]{8})", ln)})
        m = re.match(r"- 0x([0-9A-F]{8}) ", ln)
        f = [x.strip() for x in ln.split(" | ")]
        if m and len(f) == 11:
            cls = f[-4] if f[-4] in CLASSES else f[-3]
            out[int(m.group(1), 16)] = cls if cls in CLASSES else "unknown"
    return out


def capture(scratch):
    """pool_buckets.main(--offpool) once, its --out in scratch; -> (assign calls, census args, census lines)."""
    cap = {"assign": [], "census": None}
    a0, c0 = pb.assign, oc.census

    def assign(rows, *a, **k):
        r = a0(rows, *a, **k)
        cap["assign"].append((rows, r))
        return r

    def census(*a, **k):
        r = c0(*a, **k)
        cap["census"] = (a, r)
        return r
    pb.assign, oc.census = assign, census
    d = Path(scratch) / "pb"
    d.mkdir(parents=True, exist_ok=True)
    buf = io.StringIO()
    try:
        with contextlib.redirect_stdout(buf):
            rc = pb.main(["--offpool", "--out", str(d / "pool_buckets.md")])
    finally:
        pb.assign, oc.census = a0, c0
        shutil.rmtree(d, ignore_errors=True)
    if rc or len(cap["assign"]) != len(LANES) or cap["census"] is None:
        sys.exit(f"pool_buckets.main(--offpool) rc {rc}, assign calls {len(cap['assign'])} (want {len(LANES)}), "
                 f"census {cap['census'] is not None}: run `PY tools/pool_buckets.py --offpool` to see why\n"
                 + buf.getvalue()[-2000:])
    return cap["assign"], cap["census"][0], cap["census"][1]


def classify(scratch):
    """The classify step (9.3 T9.c3, imported by plateau_9.3_levers.py): -> dict of res {va: (cat, sub, src, name)},
    lane {va: [(lane, bucket, row)]}, U {va: bytes} (the universe), and the inputs and helpers main's summary reads."""
    # universe (progress.py population)
    print("PROGRESS: stages 1/4", flush=True)
    inp = progress.load(progress.LAST)
    errs, fig, _ = progress.compute(inp)
    if errs:
        sys.exit(f"progress.compute errors: {errs[:3]}")
    dom = {s["name"]: s["dominant"] for s in inp["summ"]["sections"]}
    pop = {int(r["entry"], 16): r["size"] for r in inp["recs"] if progress._counted(r["class"], dom.get(r["section"]))}
    pop.update({g["va"]: g["size"] for g in inp["gaps"]})
    done = {row["va"] for row in inp["last"].get("rows", []) if matched_set.is_done(row)}
    U = {va: sz for va, sz in pop.items() if va not in done}
    mset = {f["va"]: f["symbol"] for f in tomllib.loads(MATCHED.read_text(encoding="utf-8")).get("function", [])}

    # lane rows + off-pool rows (pool_buckets / offpool_census)
    print("PROGRESS: stages 2/4", flush=True)
    calls, cargs, clines = capture(scratch)
    lane = defaultdict(list)  # va -> [(lane, bucket, row)]
    lane_n = Counter()
    for lname, (rows, (_u, out, _e, _t)) in zip(LANES, calls):
        for b, rs in out.items():
            for r in rs:
                lane[r["va"]].append((lname, b, r))
                lane_n[lname] += 1
    fx, _res, why, _ab, K = cargs[:5]
    byva = {r["protoVA"]: r for r in fx}
    pubs, units = K["S"].pubs, [u for u in K["units"]]
    pix = oc._pin_index()
    acc_va = {}
    for n, hits in pix.items():
        for va, _tag, ok in hits:
            if ok:
                acc_va.setdefault(va, n)
    funcs = K["funcs"]

    def unit_at(va):
        for u in units:
            if u["text_start"] <= va < u["text_end"]:
                return u
        return None

    off = defaultdict(list)  # va -> [(pool, verdict, route, prereq, protoVA, name)]
    i = clines.index("## Rows")
    for ln in clines[i + 1:]:
        if ln.startswith("## "):
            break
        if not ln.startswith("- 0x"):
            continue
        head, _len, _sh, pv, route, pre = ln[2:].rsplit(" | ", 5)
        p, name = head.split(" ", 1)
        m = re.match(r"(.*) \((a|b|c)\)$", pv)
        pool, v = m.group(1), m.group(2)
        if v == "a" and pre == oc.LANDED:
            v = "a-landed"
            vas = {va for n in pubs.get(int(p, 16), ()) for va, _t, ok in pix.get(n, ()) if ok}
        else:
            v = "a-waits" if v == "a" else v
            r = byva[p]
            vas = {int(r["candidateVA"], 16)} if r.get("candidateVA") else {int(x, 16) for x in r.get("targetVAs") or ()}
        for va in vas:
            off[va].append((pool, v, route, pre, p, name))

    # need keys (naming_levers census, in memory)
    print("PROGRESS: stages 3/4", flush=True)
    with contextlib.redirect_stdout(io.StringIO()):
        ctx = nl.build()
        N = nl.needs_compute(ctx)
        C = nl.census_compute(ctx, N)
    rkeys, carriers = defaultdict(list), defaultdict(set)
    for r, nd in N["held"]:
        for k in nd:
            kind, sub = C["keys"][k][0], C["keys"][k][1]
            rkeys[r["va"]].append((k, kind, sub))
            if "note" in nd[k]["src"] and r.get("note"):
                carriers[k].add(r["note"]["bucket"])
    wmd = wall_md_classes()

    def note_of(r):
        return pb.NOTES.get(r["symbol"]) or pb.NOTES_VA.get(r["va"])

    def ruling_sub(text):
        return "declined" if DECLINED.search(text or "") else "never-asked"

    def codegen(va, text):
        c = note_class(text) or wmd.get(va) or "unknown"
        return ("ruling", f"{ruling_sub(text)} (rule wall)") if c == "rule wall" else ("codegen", c)

    def lane_cat(lname, b, r):
        n = note_of(r)
        text = n[1] if n else ""
        va = r["va"]
        if b in CODEGEN_B:
            return codegen(va, text)
        if b == "attempted-open":
            c = note_class(text)
            if c == "rule wall":
                return "ruling", ruling_sub(text) + " (rule wall)"
            if c and c != "unknown":
                return "codegen", c
            if re.search(r"byte", text) and re.search(r"relink|\.text\$x|interleave", text):
                return "tool", "byte-equal, relink/.text$x"
            return "attempts", "attempted-open"
        if b == "wall-vtable-relink":
            ks = rkeys.get(va, [])
            if any(s.startswith("note-accepted/") for _k, _kd, s in ks):
                return "tool", "relink overlap (accepted vtable pin)"
            if ks and all(s.startswith("note/") for _k, _kd, s in ks):  # only the note itself needs settling
                if re.search(r"relink|overlap", text):
                    return "tool", "relink overlap (note key only, no pin need)"
                return "newclass", "unplaced/vtable note key only, no relink text"
            return "newclass", "vtable unpinned" if ks else "unplaced/vtable row without census key"
        if b in KEYED_B:
            cats = []
            for k, kind, sub in rkeys.get(va, []):
                if kind == "wall":
                    for cb in sorted(carriers.get(k) or ()):
                        cats.append((BUCKET_CAT.get(cb) or ("codegen" if cb in CODEGEN_B else "newclass"),
                                     f"wall key via {cb}"))
                    if not carriers.get(k):
                        cats.append(("unplaced", "wall key without carrier"))
                elif kind in KIND_CAT:
                    cats.append((KIND_CAT[kind], f"{kind} {sub.split('/')[0]}"))
                else:
                    cats.append(("unplaced", f"census kind {kind}"))
            if not cats and lname == "named":
                return NAMED_KEYED[b], f"named lane {b} (no census key)"
            if not cats:
                return "unplaced", f"{b}: no need key"
            return min(cats, key=lambda x: (ORDER + ["unplaced"]).index(x[0]))
        if b in BUCKET_CAT:
            cat = BUCKET_CAT[b]
            if cat == "ruling" and b == "relink-refused":  # 8.3 T15 summary: the relink-refused rows are declined or held
                return cat, "declined (relink-refused, 8.3 close)"
            if cat == "ruling":
                return cat, ruling_sub(text)
            return cat, b
        return "unplaced", f"lane bucket {b}"

    def off_cat(pool, v, route, pre, p, va):
        if v == "a-landed":
            u = unit_at(va)
            if u and u.get("kind") == "game" and u.get("delink"):
                return "attempts", "named, no lane row" + (f" ({': '.join(x for x in why[p] if x)})" if p in why else "")
            if u and u.get("kind") == "game":
                return "route", "landed; unit release"
            return "tool", (f"unplaced/landed in a {u.get('kind')} unit" if u else
                            "landed; no unit holds it (unit edges or delink)")
        if v == "a-waits":
            if "released" in pre:
                return "route", "unit release"
            if "D137" in pre:
                return "route", "D137 rename"
            if "--near" in pre:
                return "route", "--near apply"
            if "abs-site" in route:
                return "route", "abs-site apply"
            return "unplaced", f"(a) waits: {pre[:40]}"
        if v == "b":
            return "newclass", route
        if route == "cut: no unit":
            return "tool", "cut: no unit holds it (unit edges or delink)"
        if pool == "near outside the lane" and p in why:
            k = why[p][0]
            if k in ("fold", "no name evidence"):
                return "newclass", f"outside lane: {k}"
            if k == "name not admitted":
                return "route", "outside lane: name not admitted"
        return "none", f"(c) {route}"

    # classify
    print("PROGRESS: stages 4/4", flush=True)
    rank = {c: i for i, c in enumerate(ORDER + ["unplaced"])}
    res = {}
    for va in sorted(U):
        cands = []
        if va in lane:
            for lname, b, r in lane[va]:
                cat, sub = lane_cat(lname, b, r)
                cands.append((cat, sub, f"lane {lname} {b}", r["names"][0] if r.get("names") else r["symbol"]))
        elif va in off:
            for pool, v, route, pre, p, name in off[va]:
                cat, sub = off_cat(pool, v, route, pre, p, va)
                cands.append((cat, sub, f"offpool {pool} ({v}) {p}", name))
        else:
            nm = (funcs.get(va) or {}).get("name") or acc_va.get(va) or mset.get(va) or "-"
            cands.append(("attempts", "pinned, no prototype row") if va in acc_va
                         else ("none", "no prototype row"))
            cands[0] = (*cands[0], "no prototype row", nm)
        cat, sub, src, name = min(cands, key=lambda x: rank[x[0]])
        if va in OVERRIDES:
            cat, sub, cite = OVERRIDES[va]
            src += f"; override {cite}"
        elif cat == "none" and va in acc_va:
            cat, sub = "attempts", "pinned; " + sub
        if cat == "attempts" and sub.startswith("pinned"):  # T16 expert: attempts only in a delinked game unit
            u = unit_at(va)
            if u and u.get("kind") == "game" and not u.get("delink"):
                cat, sub = "route", "pinned; unit release"
            elif not (u and u.get("kind") == "game"):
                cat, sub = "tool", f"pinned; no game unit holds it ({u.get('kind') if u else 'no unit'})"
        if va in mset:
            src += "; in matched_set.toml, not gate-done"
        if len(cands) > 1:
            src += f"; {len(cands)} rows"
        res[va] = (cat, sub, src, name)

    def lane_of(va):
        ls = {ln for ln, _b, _r in lane.get(va, ())}
        return next((ln for ln in LANES if ln in ls), "off-lane")

    def split_of(va):
        """Walled rows only (T9 expert restatement, see split_why): codegen-stuck = the row's own name is settled
        (an accepted func pin, or an identical/near lane row, whose name is its prototype PDB function's) in a
        delinked game unit, AND nothing names a missing name (no route/new-class/hand-pin key, no named-lane row in a
        NAMED_KEYED bucket); every other walled row is naming-bound."""
        u = unit_at(va)
        named = va in acc_va or any(ln in ("identical", "near") for ln, _b, _r in lane.get(va, ()))
        named = named and bool(u and u.get("kind") == "game" and u.get("delink"))
        naming = any(kd in NAMING_KINDS for _k, kd, _s in rkeys.get(va, ()))
        naming = naming or any(ln == "named" and b in NAMED_KEYED for ln, b, _r in lane.get(va, ()))
        return "codegen-stuck" if named and not naming else "naming-bound"

    syms_va = {va for hits in pix.values() for va, _t, ok in hits if not ok}  # symbols.txt / non-accepted func rows

    def split_why(va):
        """Why a walled row is naming-bound: a naming key, else no accepted pin (and whether symbols.txt names it)."""
        if any(kd in NAMING_KINDS for _k, kd, _s in rkeys.get(va, ())):
            return "naming key"
        if any(ln == "named" and b in NAMED_KEYED for ln, b, _r in lane.get(va, ())):
            return "named-lane reloc bucket (unnamed callee/data target)"
        if va in acc_va or any(ln in ("identical", "near") for ln, _b, _r in lane.get(va, ())):
            return "named outside a delinked game unit"
        return "no settled name; " + ("symbols.txt func row" if va in syms_va else "no func row")

    return {"res": res, "lane": lane, "U": U, "lane_n": lane_n, "pop": pop, "done": done, "fig": fig, "off": off,
            "rank": rank, "rkeys": rkeys, "lane_of": lane_of, "split_of": split_of, "split_why": split_why}


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--scratch", default=None, help="default: <open phase run dir>/plateau (M45)")
    a = ap.parse_args(argv)
    import byte_compare
    scratch = REPO / a.scratch if a.scratch else byte_compare._phase_run_dir() / "plateau"
    c = classify(scratch)
    res, lane, U, lane_n, pop, done, fig, off, rank = (c[k] for k in ("res", "lane", "U", "lane_n", "pop", "done",
                                                                       "fig", "off", "rank"))
    lane_of, split_of, split_why = c["lane_of"], c["split_of"], c["split_why"]

    fails = []
    rows_c, bytes_c, sub_c = Counter(), Counter(), Counter()
    lr, lb = Counter(), Counter()  # (cat, lane) -> rows, bytes
    for va, (cat, sub, _s, _n) in res.items():
        rows_c[cat] += 1
        bytes_c[cat] += U[va]
        sub_c[cat, sub] += 1
        lr[cat, lane_of(va)] += 1
        lb[cat, lane_of(va)] += U[va]
    ub = sum(U.values())
    rem_n, rem_b = fig["B"] - fig["a"], fig["D"] - fig["c"]
    print(f"universe: population {len(pop)} - gate-done {len(pop) - len(U)} = {len(U)} functions, {ub} bytes "
          f"(progress.md remainder: {rem_n} functions, {rem_b} bytes)")
    print(f"lane rows: identical {lane_n['identical']} + near {lane_n['near']} + named {lane_n['named']}; universe VAs "
          + ", ".join(f"{ln} {sum(1 for v in U if lane_of(v) == ln)}" for ln in LANES + ["off-lane"])
          + f"; off-lane with off-pool rows {sum(1 for v in U if v not in lane and v in off)}; "
          f"no prototype row {sum(1 for v in U if v not in lane and v not in off)}")
    for c in ORDER + ["unplaced"]:
        if rows_c[c] or c != "unplaced":
            print(f"{c}: {rows_c[c]} rows, {bytes_c[c]} B  ({MEANING.get(c, 'no rule placed these')}); by lane "
                  + ", ".join(f"{ln} {lr[c, ln]} ({lb[c, ln]} B)" for ln in LANES + ["off-lane"]))
            for (cc, sub), n in sorted(sub_c.items(), key=lambda x: (-x[1], x[0][1])):
                if cc == c:
                    print(f"  {sub}: {n}")
    sr, sb = sum(rows_c.values()), sum(bytes_c.values())
    ok = sr == len(U) and sb == ub
    print(f"sum: {sr} rows, {sb} B vs universe {len(U)}, {ub}: {'OK' if ok else 'FAIL'}")
    if not ok:
        fails.append("sums")
    if rows_c["unplaced"]:
        fails.append(f"unplaced by category: {rows_c['unplaced']}")
    up = [(c, s, n) for (c, s), n in sorted(sub_c.items()) if s.startswith("unplaced/")]
    print(f"unplaced sub-classes (placed by the nearest rule, flagged): {sum(n for *_x, n in up)} rows"
          + "".join(f"\n  {c}/{s}: {n}" for c, s, n in up))
    if len(U) != rem_n:  # name the difference by VA set; never force the two equal
        outside = sorted(done - set(pop))
        print(f"universe vs remainder: {len(U)} != {rem_n}; population {len(pop)} vs progress {fig['B']}; gate-done "
              f"in the population {len(pop) - len(U)} vs progress matched {fig['a']}; gate-done VAs outside the "
              f"population {len(outside)}: " + " ".join(f"0x{v:08X}" for v in outside[:40]))
        fails.append(f"universe {len(U)} != progress remainder {rem_n}")
    else:
        print(f"universe vs remainder: {len(U)} == {rem_n}: OK (bytes {ub} by function vs {rem_b} by section)")
    for va in GONE:
        if va in U:
            fails.append(f"0x{va:08X} matched at T6 but in the universe")
            print(f"gone 0x{va:08X}: FAIL (in the universe)")

    # walls split: codegen-stuck vs naming-bound
    walled = [va for va, (cat, *_r) in res.items() if cat in ("permanent", "codegen")]
    ws, wsb = Counter(), Counter()
    for va in walled:
        cat, sub = res[va][:2]
        key = (split_of(va), cat, sub if cat == "codegen" else "permanent")
        ws[key] += 1
        wsb[key] += U[va]
    print(f"walls split (rule: codegen-stuck = own name settled (accepted pin or identical/near prototype name) in a "
          f"delinked game unit, no {'/'.join(sorted(NAMING_KINDS))} need key, no named-lane reloc bucket; "
          f"else naming-bound): {len(walled)} rows")
    for sp in ("codegen-stuck", "naming-bound"):
        print(f"  {sp}: {sum(n for k, n in ws.items() if k[0] == sp)} rows, "
              f"{sum(n for k, n in wsb.items() if k[0] == sp)} B")
        for k in sorted((k for k in ws if k[0] == sp), key=lambda k: (-ws[k], k)):
            print(f"    {k[1]}/{k[2]}: {ws[k]} rows, {wsb[k]} B")
    why_c = Counter(split_why(va) for va in walled if split_of(va) == "naming-bound")
    print("  naming-bound walls by reason: " + ", ".join(f"{w} {n}" for w, n in sorted(why_c.items(),
                                                                                         key=lambda x: (-x[1], x[0]))))
    tally, tallyb = Counter(), Counter()
    for va, (cat, *_r) in res.items():
        g = (split_of(va) if cat in ("permanent", "codegen") else
             "naming-bound" if cat in ("newclass", "route", "none") else "other")
        tally[g] += 1
        tallyb[g] += U[va]
    print("remainder tally: " + ", ".join(f"{g} {tally[g]} ({tallyb[g]} B)"
                                          for g in ("codegen-stuck", "naming-bound", "other")))
    if sum(tally.values()) != len(U):
        fails.append("tally sum")

    # lane test (identical + near lane VAs, as 8.4)
    tr, tb = Counter(), Counter()
    for va, (cat, *_r) in res.items():
        if lane_of(va) in ("identical", "near"):
            tr[cat] += 1
            tb[cat] += U[va]
    print(f"lane test (VAs from identical/near lane rows: {sum(tr.values())}):")
    for c in ORDER:
        print(f"  {c}: {tr[c]} rows, {tb[c]} B")
    top_r, top_b = max(ORDER, key=lambda c: (tr[c], -rank[c])), max(ORDER, key=lambda c: (tb[c], -rank[c]))
    print(f"lane test: codegen largest by rows {'yes' if top_r == 'codegen' else 'no (' + top_r + ')'}, "
          f"by bytes {'yes' if top_b == 'codegen' else 'no (' + top_b + ')'}")

    # known answers
    for va, cat, sub in KNOWN:
        got = res.get(va)
        hit = got is not None and got[0] == cat and (sub is None or got[1] == sub)
        print(f"known 0x{va:08X} -> {cat}{'/' + sub if sub else ''}: {'PASS' if hit else 'FAIL'} "
              f"(got {got[0] + '/' + got[1] if got else 'not in universe'})")
        if not hit:
            fails.append(f"known 0x{va:08X}")

    lines = ["# Plateau: every unmatched retail function by what would settle it (9.3 T9)", "",
             "Generated by `PY docs/evidence/gen9/plateau_9.3.py` (9.3 T9.c1); do not hand-edit. VAs, names, "
             "bytes and classes only (D46).", "",
             f"Universe {len(U)} functions, {ub} bytes (progress.py population minus gate-done).", "",
             "## Categories", ""]
    lines += [f"- {c}: {rows_c[c]} rows, {bytes_c[c]} B: {MEANING.get(c, 'no rule placed these')}"
              for c in ORDER + (["unplaced"] if rows_c["unplaced"] else [])]
    lines += ["", "## Rows", "", "Line: VA name | bytes | category | sub-class | lane | wall split | source.", ""]
    for va in sorted(res, key=lambda v: (rank[res[v][0]], res[v][1], v)):
        cat, sub, src, name = res[va]
        sp = split_of(va) if cat in ("permanent", "codegen") else "-"
        sp += f" ({split_why(va)})" if sp == "naming-bound" else ""
        lines.append(f"- 0x{va:08X} {name[:80]} | {U[va]} | {cat} | {sub} | {lane_of(va)} | {sp} | {src}")
    if not fails:
        OUT_MD.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
        print(f"wrote {OUT_MD.relative_to(REPO).as_posix()}: {len(res)} rows")
    else:
        print("FAIL: " + "; ".join(fails) + " (rows page not written)")
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
