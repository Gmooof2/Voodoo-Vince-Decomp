"""8.4 T16.c1 plateau classifier (read-only on every tracked input): every unmatched retail function of
progress.py's population counted once by what would settle it, in one of 8 categories.

Universe: progress.py's counted population (load + _counted + listed gaps) minus gate-done rows (matched_set.is_done).
Join per VA, first that applies: its lane rows (pool_buckets.assign, identical + near) by bucket; else its off-pool
rows (offpool_census.census: ambiguous residue / near outside the lane / absent); else no prototype row (accepted pin
-> attempts, else none). Need-key kinds: naming_levers build/needs_compute/census_compute (in memory). Wall classes:
the note's last `cause:` / T11 `class` clause, else docs/evidence/gen8/wall_classes_8.4.md, else unknown.
pool_buckets.main(--offpool) runs once with its --out in <scratch>/pb (deleted after); assign and census are wrapped
to capture their data; census' returned lines (in memory, never the .md) give the per-row verdicts.
A VA reached by 2+ rows takes the first category in ORDER. Rows no rule places: `unplaced/<why>` (still summed).
Writes docs/evidence/gen8/plateau_8.4_rows.md (VAs, names, bytes, classes only, D46); prints the summary.
Exit 1: categories do not sum to the universe (rows, bytes), a row unplaced by category, or a known answer missed.
usage: plateau_8.4.py [--scratch DIR]  (default <open phase run dir>/plateau)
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

OUT_MD = REPO / "docs/evidence/gen8/plateau_8.4_rows.md"
WALL_MD = REPO / "docs/evidence/gen8/wall_classes_8.4.md"
MATCHED = REPO / "config/matched_set.toml"
ORDER = ["permanent", "codegen", "tool", "ruling", "newclass", "route", "attempts", "none"]
MEANING = {"attempts": "more attempts: no name missing, unclaimed or unfinished work",
           "route": "a name or unit release an existing ruled route would give",
           "newclass": "a name needing a new evidence class or a hand pin",
           "ruling": "declined (asked and declined/held) or never asked",
           "tool": "a tool, delink or relink change",
           "codegen": "a lever no thinker found (sub-class = wall class)",
           "permanent": "wall-d45 and asm-only bodies (C0084)",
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
CLASSES = ["x87 order", "register choice", "stack layout", "merged tail", "inlining", "rule wall",
           "schedule/block layout", "unknown"]  # as wall_classes_8.4.py CLASSES
DECLINED = re.compile(r"\bheld\b|declined|\bK\d+\b|V8\.\d+-R")
OVERRIDES = {**{v: ("ruling", "declined-K38") for v in (0x000CBF57, 0x000C28FB, 0x00116013, 0x001162EF, 0x0010FE2A,
                                                         0x0009DFC9, 0x0009E321, 0x000B1D39)},
             **{v: ("ruling", "declined-K39") for v in (0x000DF1C5, 0x000FFE20, 0x000DF2B5)},
             **{v: ("ruling", "declined-K45") for v in (0x00037213, 0x00037237)},
             **{v: ("newclass", "pin-pass-waiting") for v in (0x00127519, 0x00107F5C, 0x00107FBF)}}
KNOWN = [(0x00133F82, "codegen", "inlining"), (0x0011740E, "tool", None), (0x000DF2B5, "ruling", None),
         (0x0009E321, "ruling", "declined-K38"), (0x000DDE5B, "permanent", "wall-d45")]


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
    if rc or len(cap["assign"]) != 2 or cap["census"] is None:
        sys.exit(f"pool_buckets.main(--offpool) rc {rc}, assign calls {len(cap['assign'])}, census "
                 f"{cap['census'] is not None}: run `PY tools/pool_buckets.py --offpool` to see why\n"
                 + buf.getvalue()[-2000:])
    return cap["assign"], cap["census"][0], cap["census"][1]


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--scratch", default=None, help="default: <open phase run dir>/plateau (M45)")
    a = ap.parse_args(argv)
    import byte_compare
    scratch = REPO / a.scratch if a.scratch else byte_compare._phase_run_dir() / "plateau"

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
    for rows, (_u, out, _e, _t) in calls:
        for b, rs in out.items():
            for r in rs:
                lane[r["va"]].append((r["lane"], b, r))
                lane_n[r["lane"]] += 1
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
            cat, sub = OVERRIDES[va]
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

    fails = []
    rows_c, bytes_c, sub_c = Counter(), Counter(), Counter()
    for va, (cat, sub, _s, _n) in res.items():
        rows_c[cat] += 1
        bytes_c[cat] += U[va]
        sub_c[cat, sub] += 1
    ub = sum(U.values())
    print(f"universe: population {len(pop)} - gate-done {len(pop) - len(U)} = {len(U)} functions, {ub} bytes "
          f"(progress.md remainder: {fig['B'] - fig['a']} functions, {fig['D'] - fig['c']} bytes)")
    print(f"lane rows: identical {lane_n['identical']} + near {lane_n['near']}; VAs with a lane row in the universe "
          f"{sum(1 for v in U if v in lane)}; off-pool only {sum(1 for v in U if v not in lane and v in off)}; "
          f"no prototype row {sum(1 for v in U if v not in lane and v not in off)}")
    for c in ORDER + ["unplaced"]:
        if rows_c[c] or c != "unplaced":
            print(f"{c}: {rows_c[c]} rows, {bytes_c[c]} B  ({MEANING.get(c, 'no rule placed these')})")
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
    if len(U) != fig["B"] - fig["a"]:
        fails.append(f"universe {len(U)} != progress remainder {fig['B'] - fig['a']}")

    # lane test
    lr, lb = Counter(), Counter()
    for va, (cat, *_r) in res.items():
        if va in lane:
            lr[cat] += 1
            lb[cat] += U[va]
    print(f"lane test (VAs from lane rows: {sum(lr.values())}):")
    for c in ORDER:
        print(f"  {c}: {lr[c]} rows, {lb[c]} B")
    top_r, top_b = max(ORDER, key=lambda c: (lr[c], -rank[c])), max(ORDER, key=lambda c: (lb[c], -rank[c]))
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

    lines = ["# Plateau: every unmatched retail function by what would settle it (8.4 T16)", "",
             "Generated by `PY docs/evidence/gen8/plateau_8.4.py` (8.4 T16.c1); do not hand-edit. VAs, names, "
             "bytes and classes only (D46).", "",
             f"Universe {len(U)} functions, {ub} bytes (progress.py population minus gate-done).", "",
             "## Categories", ""]
    lines += [f"- {c}: {rows_c[c]} rows, {bytes_c[c]} B: {MEANING.get(c, 'no rule placed these')}"
              for c in ORDER + (["unplaced"] if rows_c["unplaced"] else [])]
    lines += ["", "## Rows", "", "Line: VA name | bytes | category | sub-class | source.", ""]
    for va in sorted(res, key=lambda v: (rank[res[v][0]], res[v][1], v)):
        cat, sub, src, name = res[va]
        lines.append(f"- 0x{va:08X} {name[:80]} | {U[va]} | {cat} | {sub} | {src}")
    if not fails:
        OUT_MD.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
        print(f"wrote {OUT_MD.relative_to(REPO).as_posix()}: {len(res)} rows")
    else:
        print("FAIL: " + "; ".join(fails) + " (rows page not written)")
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
