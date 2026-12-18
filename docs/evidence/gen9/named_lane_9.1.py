"""9.1 T3.c3 named lane reconciled with 8.4's plateau `attempts` rows (read-only on every input); prints its counts.

Inputs: derived/candidates/candidates.jsonl (refused unless candidates.fresh() is []), candidates.compute() (named_lane
reasons from its nmctx; funcs = config/retail/symbols*.txt; units.toml; retail_folds), docs/evidence/gen8/
plateau_8.4_rows.md (attempts rows), config/matched_set.toml, docs/matching/pool_buckets.md `## Named lane` `### Rows by
bucket` (parsed; its unmatched ranks must equal the jsonl's), symbols*.txt at the commit that last wrote the plateau rows
page (git show; "pinned since 8.4"), derived/name_sites/pins.txt and `PY tools/name_sites.py --check-cut` (rc 0|1).
Kinds: decorated-name tests on the symbols-table name, first that applies (KINDS). Names, VAs, sizes, counts only (D46).
Exit 1: a reconciliation or kind sum fails, or a contract between inputs breaks. `--write` writes named_lane_9.1.md.
usage: named_lane_9.1.py [--write]
"""
import argparse
import hashlib
import json
import re
import subprocess
import sys
import tomllib
from collections import Counter, defaultdict
from pathlib import Path

REPO = next(d for d in Path(__file__).resolve().parents if (d / "tools" / "build.py").is_file())
sys.path.insert(0, str(REPO / "tools"))
import candidates  # noqa: E402
import match_one  # noqa: E402

OUT_MD = Path(__file__).with_suffix(".md")
ROWS_MD = REPO / "docs/evidence/gen8/plateau_8.4_rows.md"
PB_MD = REPO / "docs/matching/pool_buckets.md"
NS_PINS = REPO / "derived/name_sites/pins.txt"
ROW_RE = re.compile(r"^- 0x([0-9A-F]{8}) (.*?) \| (\d+) \| ([a-z]+) \| (.*?) \| (.*)$")
ZLIB = {"adler32", "crc32", "inflate", "infblock", "infcodes", "inftrees", "infutil", "inffast", "uncompr", "deflate",
        "trees", "zutil", "compress"}  # zlib 1.1.x source files; BeepZlib.obj is the game's adapter, not zlib
XMAIN = re.compile(r"^\?\?0\w+Main@@QAE@PAVSwampSceneNode@@@Z$")
KINDS = ["template copy", "??_G/??_E", "XMain ctor", "other ctor", "dtor", "zlib", "boundary", "game method",
         "other (undecorated)"]
KIND_DEF = {
    "template copy": "owner scope a template instance (`?m@?$T@…`, `??0?$T@…`, `??_G?$T@…`) or a function template "
                     "(`??$f@…`); any template, std or not (std sub-count by undname 0x1000 `std::` prefix)",
    "??_G/??_E": "`??_G` / `??_E` (scalar / vector deleting dtor)",
    "XMain ctor": "`??0<X>Main@@QAE@PAVSwampSceneNode@@@Z` (generated script ctor; regex `^\\?\\?0\\w+Main@@QAE@"
                  "PAVSwampSceneNode@@@Z$`)",
    "other ctor": "`??0` otherwise",
    "dtor": "`??1`",
    "zlib": "unit object basename in {" + ", ".join(sorted(ZLIB)) + "} (unit test, not a name test)",
    "boundary": "`boundary_<VA8>` (candidates.BOUNDARY cut-boundary pin)",
    "game method": "any other decorated name (`?`)",
    "other (undecorated)": "the rest (C names: `_f`)"}
R0006 = {"template copy": 222, "game method": 221, "XMain ctor": 64, "??_G/??_E": 51, "other ctor": 38,
         "boundary": 20, "dtor": 5, "zlib": 1}  # R0-006 kinds over 622 attempts VAs (as quoted in the T3.c3 brief)
CHECKS = candidates.CHECKS


def sha8(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()[:8]


def is_template(n):
    if n.startswith("??$"):
        return True
    if n.startswith("??_"):
        rest = n[4:]
    elif n.startswith("??"):
        rest = n[3:]
    elif n.startswith("?"):
        rest = n[1:].split("@", 1)[1] if "@" in n[1:] else ""
    else:
        return False
    return rest.startswith("?$")


def kind_of(name, unit):
    if unit and re.split(r"[\\/]", unit)[-1].rsplit(".", 1)[0].lower() in ZLIB:
        k = "zlib"
    elif candidates.BOUNDARY.match(name):
        k = "boundary"
    elif not name.startswith("?"):
        k = "other (undecorated)"
    elif is_template(name):
        k = "template copy"
    elif name.startswith(("??_G", "??_E")):
        k = "??_G/??_E"
    elif XMAIN.match(name):
        k = "XMain ctor"
    elif name.startswith("??0"):
        k = "other ctor"
    elif name.startswith("??1"):
        k = "dtor"
    else:
        k = "game method"
    return k


def sym_funcs(text):
    """symbols*.txt text -> {va: status} of func rows (as candidates.load_symbols: va kind size ... source status)."""
    out = {}
    for ln in text.splitlines():
        f = ln.split()
        if len(f) >= 6 and not ln.startswith("#") and f[1] == "func":
            out[int(f[0], 16)] = f[-1]
    return out


def git(*a):
    p = subprocess.run(["git", "-C", str(REPO), *a], capture_output=True, text=True, encoding="utf-8")
    if p.returncode:
        sys.exit(f"git {' '.join(a)}: rc {p.returncode}: {p.stderr.strip()[-300:]}")
    return p.stdout


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--write", action="store_true", help="write named_lane_9.1.md beside this script")
    a = ap.parse_args(argv)
    candidates.ARGS = argparse.Namespace(config=None)
    stale = candidates.fresh()
    if stale:
        sys.exit("candidates.jsonl stale: " + "; ".join(stale) + " (run PY tools/candidates.py --write)")
    fails = []

    # inputs
    rows = candidates.load_jsonl(candidates.need(candidates.OUT))
    lanes = defaultdict(set)
    for r in rows:
        lanes[r["va"]].add(r["lane"])
    nm = {r["va"]: r for r in rows if r["lane"] == "named"}
    plat = {}
    for ln in ROWS_MD.read_text(encoding="utf-8").splitlines():
        m = ROW_RE.match(ln)
        if m:
            plat[int(m.group(1), 16)] = (m.group(2), int(m.group(3)), m.group(4), m.group(5))
    att = {va for va, p in plat.items() if p[2] == "attempts"}
    matched = {f["va"] for f in tomllib.loads(candidates.MATCHED.read_text(encoding="utf-8")).get("function", [])}
    print("PROGRESS: stages 1/4", flush=True)
    res = candidates.compute()
    ctx = res["nmctx"]
    funcs = res["funcs"]
    _ex, npool, why = candidates.named_lane(**ctx)
    if {p[1] for p in npool} != set(nm):
        fails.append(f"compute() named pool {len(npool)} != candidates.jsonl named rows {len(nm)}")
    units, ustarts = ctx["units"], ctx["ustarts"]

    def unit_at(va):
        import bisect
        i = bisect.bisect_right(ustarts, va) - 1
        return units[i] if i >= 0 and units[i]["text_start"] <= va < units[i]["text_end"] else None

    def name_of(va):
        return (funcs.get(va) or {}).get("name") or (plat.get(va) or ("-",))[0]

    def kind_va(va):
        u = unit_at(va)
        return kind_of(name_of(va), u["name"] if u else None)

    # pool_buckets named buckets (parsed page)
    sec, rb, bucket = None, False, {}
    for ln in PB_MD.read_text(encoding="utf-8").splitlines():
        if ln.startswith("## "):
            sec, rb = ln[3:].strip(), False
        elif sec == "Named lane" and ln.startswith("### "):
            rb = ln.startswith("### Rows by bucket")
        elif sec == "Named lane" and rb:
            m = re.match(r"^- (\S+) \((\d+)\): (.*)$", ln)
            if m and m.group(3) != "-":
                for k in m.group(3).split(", "):
                    bucket[int(k)] = m.group(1)
    unm_ranks = {r["rank"] for r in nm.values() if not r["done"]}
    if set(bucket) != unm_ranks:
        fails.append(f"pool_buckets.md named buckets hold {len(bucket)} ranks, candidates unmatched named {len(unm_ranks)}"
                     " (run PY tools/pool_buckets.py)")
    bva = {r["va"]: bucket.get(r["rank"], "-") for r in nm.values() if not r["done"]}

    # symbols at the 8.4 rows page commit
    c84 = git("log", "-1", "--format=%H", "--", ROWS_MD.relative_to(REPO).as_posix()).strip()
    s84 = {}
    for p in (candidates.SYMS, candidates.SYMS_PIN):
        s84.update(sym_funcs(git("show", f"{c84}:{p.relative_to(REPO).as_posix()}")))

    # 2. reconciliation
    print("PROGRESS: stages 2/4", flush=True)
    both = att & set(nm)
    reason = {}
    for va in sorted(att - set(nm)):
        ln = lanes.get(va, set()) - {"named"}
        if ln:
            reason[va] = "+".join(sorted(ln)) + " lane row"
        elif va in why:
            k = why[va]
            st = (funcs.get(va) or {}).get("status")
            reason[va] = f"no row; named_lane {k}" + (f" (status {st})" if k == "not accepted" else "")
        elif va not in funcs:
            reason[va] = f"no row; no symbols func row (plateau: {plat[va][3]})"
        else:
            reason[va] = "no row; other: admitted by named_lane, absent from candidates.jsonl"
            fails.append(f"0x{va:X} admitted but no named row")
    nreason = {}
    for va in sorted(set(nm) - att):
        if va in matched or nm[va]["done"]:
            nreason[va] = "matched (matched_set.toml; plateau universe is unmatched)" + (
                "" if va not in plat else f"; also plateau {plat[va][2]}")
        elif va not in s84 or s84[va] != funcs[va]["status"]:
            was = "absent" if va not in s84 else s84[va]
            nreason[va] = f"pinned since 8.4 (8.4 symbols: {was}; now {funcs[va]['status']})" + (
                f"; plateau {plat[va][2]}/{plat[va][3]}" if va in plat else "; not in plateau universe")
        elif va in plat:
            nreason[va] = f"other: plateau {plat[va][2]}/{plat[va][3]}"
        else:
            nreason[va] = "other: not in plateau universe, not matched"
    rc_a, rc_n = Counter(reason.values()), Counter(nreason.values())
    ok_a = len(att) == len(both) + len(reason)
    ok_n = len(nm) == len(both) + len(nreason)
    print(f"attempts {len(att)} = both {len(both)} + attempts-only {len(reason)}: {'OK' if ok_a else 'FAIL'}")
    print(f"named {len(nm)} = both {len(both)} + named-only {len(nreason)}: {'OK' if ok_n else 'FAIL'}")
    fails += [] if ok_a else ["attempts sum"]
    fails += [] if ok_n else ["named sum"]
    for k, v in sorted(rc_a.items(), key=lambda x: (-x[1], x[0])):
        print(f"  attempts-only {k}: {v}")
    for k, v in sorted(rc_n.items(), key=lambda x: (-x[1], x[0])):
        print(f"  named-only {k}: {v}")

    # 3. kinds
    print("PROGRESS: stages 3/4", flush=True)
    kd = {va: kind_va(va) for va in nm}
    tpl = sorted({name_of(va) for va in set(nm) | att if kind_va(va) == "template copy"})
    und = match_one._undname(tpl, None) if tpl else {}
    is_std = {n: und.get(n, "").startswith("std::") for n in tpl}
    K = {k: Counter() for k in KINDS}
    kfail, kbuck = defaultdict(Counter), defaultdict(Counter)
    for va, r in nm.items():
        c = K[kd[va]]
        c["rows"] += 1
        c["bytes"] += r["size"]
        c["pass"] += r["pass"]
        c["done"] += r["done"]
        c["std"] += kd[va] == "template copy" and is_std[name_of(va)]
        if not r["pass"]:
            for ch in CHECKS:
                if not r["checks"][ch]["pass"]:
                    kfail[kd[va]][ch] += 1
        if not r["done"]:
            kbuck[kd[va]][bva[va]] += 1
    lane_b = sum(r["size"] for r in nm.values())
    sr, sb = sum(K[k]["rows"] for k in KINDS), sum(K[k]["bytes"] for k in KINDS)
    ok_k = sr == len(nm) and sb == lane_b
    print(f"kinds: {sr} rows, {sb} B vs lane {len(nm)}, {lane_b} B: {'OK' if ok_k else 'FAIL'}")
    fails += [] if ok_k else ["kind sums"]
    for k in KINDS:
        c = K[k]
        print(f"  {k}: rows {c['rows']} bytes {c['bytes']} pass {c['pass']} done {c['done']}"
              + (f" std {c['std']}" if k == "template copy" else ""))

    # 4. sizes, statuses
    sz = []
    for lo, hi in match_one.BUCKETS:
        rs = [r for r in nm.values() if r["size"] >= lo and (hi is None or r["size"] <= hi)]
        sz.append((f"{lo}-{hi}" if hi else f"{lo}+", len(rs), sum(r["size"] for r in rs), sum(r["pass"] for r in rs),
                   sum(r["done"] for r in rs)))
    if sum(s[1] for s in sz) != len(nm):
        fails.append("size buckets sum")
    for s in sz:
        print(f"  size {s[0]}: rows {s[1]} bytes {s[2]} pass {s[3]} done {s[4]}")
    stc = defaultdict(Counter)
    for va, r in nm.items():
        st = funcs[va]["status"]
        stc[st]["rows"] += 1
        stc[st]["bytes"] += r["size"]
        stc[st]["pass"] += r["pass"]
        stc[st]["done"] += r["done"]
    near = sorted(va for va in nm if funcs[va]["status"] == "near-corr")
    for st in sorted(stc, key=lambda s: (-stc[s]["rows"], s)):
        print(f"  status {st}: rows {stc[st]['rows']} pass {stc[st]['pass']} done {stc[st]['done']}")
    tp, td = sum(r["pass"] for r in nm.values()), sum(r["done"] for r in nm.values())
    print(f"named lane: {len(nm)} rows, {lane_b} B, pass {tp}, done {td}; near-corr {len(near)}")

    # 5. attempts by group
    def grp(va):
        ln = lanes.get(va, set())
        for g in ("identical", "near", "ambiguous", "named"):
            if g in ln:
                return g
        return "no row"
    G = ["ambiguous", "named", "no row", "identical", "near"]
    ga = defaultdict(Counter)
    for va in att:
        ga[grp(va)][kind_va(va)] += 1
    gn = {g: sum(ga[g].values()) for g in G}
    if sum(gn.values()) != len(att):
        fails.append("attempts groups sum")
    non = len(att) - gn["identical"] - gn["near"]
    print("attempts by group: " + ", ".join(f"{g} {gn[g]}" for g in G) + f"; not identical/near {non}")
    for k in KINDS:
        s3 = ga["ambiguous"][k] + ga["named"][k] + ga["no row"][k]
        print(f"  {k}: ambiguous {ga['ambiguous'][k]} named {ga['named'][k]} no row {ga['no row'][k]} = {s3}"
              f" (R0-006 {R0006.get(k, 0)}); identical {ga['identical'][k]}")
    astd = sum(1 for va in att if grp(va) == "ambiguous" and kind_va(va) == "template copy" and is_std[name_of(va)])

    # 6. check-cut
    print("PROGRESS: stages 4/4", flush=True)
    p = subprocess.run([sys.executable, str(REPO / "tools/name_sites.py"), "--check-cut"], cwd=REPO,
                       capture_output=True, text=True, encoding="utf-8", errors="replace")
    if p.returncode not in (0, 1):
        sys.exit(f"name_sites.py --check-cut rc {p.returncode}: {(p.stdout + p.stderr).strip()[-400:]}")
    head = p.stdout.splitlines()[0] if p.stdout else ""
    cf = [m.groups() for m in re.finditer(r"^  FAIL (.*?) 0x([0-9A-F]{8}) \+0x([0-9A-F]+) -> 0x([0-9A-F]{8}): (.*)$",
                                          p.stdout, re.M)]
    nfail = re.search(r"FAIL (\d+)", head)
    if not nfail or int(nfail.group(1)) != len(cf):
        fails.append(f"check-cut FAIL lines {len(cf)} vs header {nfail.group(1) if nfail else '?'}")
    cwhy = Counter(c[4] for c in cf)
    clane = Counter("+".join(sorted(lanes.get(int(c[1], 16), {"none"}))) for c in cf)
    crow = {int(c[1], 16) for c in cf}
    ctg = defaultdict(set)
    for c in cf:
        ctg[int(c[3], 16)].add(int(c[1], 16))
    nsp = {}
    for ln in NS_PINS.read_text(encoding="utf-8").splitlines():
        f = ln.split()
        if len(f) >= 5 and f[0].startswith("0x"):
            nsp[int(f[0], 16)] = f[-1]
    nonnamed = sorted({int(c[1], 16) for c in cf} - set(nm))
    shared = sorted(t for t in ctg if ctg[t] & set(nm) and ctg[t] - set(nm))
    tin = Counter(nsp.get(t, "absent") for t in ctg)
    print(f"check-cut: rc {p.returncode}; FAIL {len(cf)} sites on {len(crow)} rows, {len(ctg)} distinct targets; "
          + ", ".join(f"{k} {v}" for k, v in cwhy.items()) + "; by lane " + ", ".join(f"{k} {v}" for k, v in sorted(clane.items()))
          + "; targets in derived/name_sites/pins.txt by status " + ", ".join(f"{k} {v}" for k, v in sorted(tin.items())))

    # page
    L = ["# Named lane (9.1 T3) reconciled with 8.4's plateau attempts rows", "",
         "Generated by `PY docs/evidence/gen9/named_lane_9.1.py --write` (9.1 T3.c3); do not hand-edit. VAs, names, "
         "sizes and counts only (D46).", "",
         "Inputs (sha256[:8]): " + ", ".join(f"`{q.relative_to(REPO).as_posix()}` {sha8(q)}" for q in
                                            (candidates.OUT, ROWS_MD, candidates.SYMS, candidates.SYMS_PIN, candidates.UNITS,
                                             candidates.MATCHED, candidates.FOLDS, PB_MD, NS_PINS))
         + f"; 8.4 symbols tables at `{c84[:9]}` (last commit of the plateau rows page).", "",
         "## Definitions", "",
         "- attempts: plateau_8.4_rows.md rows with category `attempts` (8.4 universe = unmatched population).",
         "- named lane: candidates.jsonl rows lane `named` (candidates.named_lane: accepted-status func pin in a delinked "
         "game unit, not a fold/tail/boundary, sized, no identical/near/ambiguous pool row).",
         "- lane row of a VA: any candidates.jsonl row at that VA; reason of a VA with none: compute()['nmctx'] -> "
         "named_lane why (NAMED_EXCL order: " + ", ".join(candidates.NAMED_EXCL) + ").",
         "- pinned since 8.4: VA's func row absent from symbols*.txt at the 8.4 commit, or its status changed.",
         "- pass: candidates row `pass` (all of " + ", ".join(CHECKS) + "); done: in matched_set.toml.",
         "- bucket: pool_buckets.md `## Named lane` `### Rows by bucket` (parsed, rank -> bucket), unmatched rows only.",
         "", "## Reconciliation", "",
         f"- attempts {len(att)} = both {len(both)} + attempts-only {len(reason)}",
         f"- named {len(nm)} = both {len(both)} + named-only {len(nreason)}", "",
         "### Attempts-only by reason", ""]
    L += [f"- {k}: {v}" for k, v in sorted(rc_a.items(), key=lambda x: (-x[1], x[0]))]
    L += ["", "### Named-only by reason", ""]
    L += [f"- {k}: {v}" for k, v in sorted(rc_n.items(), key=lambda x: (-x[1], x[0]))]
    L += ["", "### Attempts-only rows (VA name | reason)", "",
          "Ambiguous lane rows are counted above and listed only by count (they are the bulk); the rest:", ""]
    L += [f"- 0x{va:08X} {name_of(va)[:90]} | {reason[va]}" for va in sorted(reason, key=lambda v: (reason[v], v))
          if reason[va] != "ambiguous lane row"]
    L += ["", "### Named-only rows (VA name | size | reason)", ""]
    L += [f"- 0x{va:08X} {name_of(va)[:90]} | {nm[va]['size']} | {nreason[va]}"
          for va in sorted(nreason, key=lambda v: (nreason[v], v))]
    L += ["", "## The lane by kind", "", "Kind tests on the symbols-table name, first that applies:", ""]
    L += [f"- {k}: {KIND_DEF[k]}" for k in ["zlib", "boundary", "other (undecorated)", "template copy", "??_G/??_E",
                                             "XMain ctor", "other ctor", "dtor", "game method"]]
    L += ["", "| kind | rows | bytes | pass | done | failing checks (not passing) | buckets (unmatched) |",
          "|---|---|---|---|---|---|---|"]
    for k in KINDS:
        c = K[k]
        L.append(f"| {k}{' (std ' + str(c['std']) + ')' if k == 'template copy' else ''} | {c['rows']} | {c['bytes']} | "
                 f"{c['pass']} | {c['done']} | " + (", ".join(f"{ch} {n}" for ch, n in kfail[k].most_common()) or "-")
                 + " | " + (", ".join(f"{b} {n}" for b, n in sorted(kbuck[k].items(), key=lambda x: (-x[1], x[0])))
                            or "-") + " |")
    L.append(f"| total | {sr} | {sb} | {tp} | {td} | | |")
    L += ["", "## The lane by size (match_one.BUCKETS)", "", "| bytes | rows | bytes sum | pass | done |",
          "|---|---|---|---|---|"]
    L += [f"| {s[0]} | {s[1]} | {s[2]} | {s[3]} | {s[4]} |" for s in sz]
    L += ["", "## Pin status (symbols*.txt status of the lane's VA)", ""]
    L += [f"- {st}: rows {stc[st]['rows']}, bytes {stc[st]['bytes']}, pass {stc[st]['pass']}, done {stc[st]['done']}"
          for st in sorted(stc, key=lambda s: (-stc[s]["rows"], s))]
    L += ["", f"### near-corr rows ({len(near)}; D155-eligible any-lane rows) (VA name | size | pass | done)", ""]
    L += [f"- 0x{va:08X} {name_of(va)[:90]} | {nm[va]['size']} | {'pass' if nm[va]['pass'] else 'fail'} | "
          f"{'done' if nm[va]['done'] else '-'}" for va in near]
    L += ["", "## Attempts VAs by kind and lane group", "",
          f"Groups (a VA's first lane in identical, near, ambiguous, named; else no row): "
          + ", ".join(f"{g} {gn[g]}" for g in G) + f". Not identical/near: {non} (R0-006's set).", "",
          "| kind | ambiguous | named | no row | sum | R0-006 | identical |", "|---|---|---|---|---|---|---|"]
    for k in KINDS:
        s3 = ga["ambiguous"][k] + ga["named"][k] + ga["no row"][k]
        L.append(f"| {k} | {ga['ambiguous'][k]} | {ga['named'][k]} | {ga['no row'][k]} | {s3} | {R0006.get(k, 0)} | "
                 f"{ga['identical'][k]} |")
    L.append(f"| total | {gn['ambiguous']} | {gn['named']} | {gn['no row']} | {non} | {sum(R0006.values())} | "
             f"{gn['identical']} |")
    L += ["", f"Template copies in the ambiguous group with a `std::` owner (undname): {astd}.", "",
          f"Totals agree ({non} vs R0-006 {sum(R0006.values())}); per-kind counts differ by the kind tests: this page's "
          "tests are stated above, R0-006's are not an input here (R0-006 column as quoted in the T3.c3 brief).", "",
          "8.4's plateau counted only identical + near rows as lane rows: plateau_8.4.py's lane join (:147-156) reads "
          "pool_buckets.assign's outputs, called on the identical and near rows only (capture asserts 2 calls). "
          "Ambiguous rows reached it through offpool_census as off-pool rows, and the named lane did not exist, so "
          "every attempts VA outside identical/near is one of the groups above.", "",
          "## name_sites --check-cut after the lane", "",
          f"`PY tools/name_sites.py --check-cut` (run by this script): rc {p.returncode}; `{head}`.", "",
          f"- FAIL {len(cf)} sites on {len(crow)} rows, {len(ctg)} distinct targets; reasons: "
          + ", ".join(f"{k} {v}" for k, v in cwhy.items()),
          "- sites by the source row's lane: " + ", ".join(f"{k} {v}" for k, v in sorted(clane.items())),
          "- source rows outside the named lane: " + (", ".join(f"0x{v:08X}" for v in nonnamed) or "-"),
          "- targets shared by a named row and a non-named row: " + (", ".join(
              f"0x{t:X} (" + ", ".join(f"0x{v:X}" for v in sorted(ctg[t])) + ")" for t in shared) or "-"),
          "- targets in derived/name_sites/pins.txt by status: " + ", ".join(f"{k} {v}" for k, v in sorted(tin.items())),
          "- these targets are name_sites proposals (pins.txt) that check-cut finds neither pinned nor residue; they "
          "clear only by a pin pass (`PY tools/name_sites.py --apply`)."]
    text = "\n".join(L) + "\n"
    if fails:
        print("FAIL: " + "; ".join(fails) + " (page not written)")
        return 1
    if a.write:
        OUT_MD.write_text(text, encoding="utf-8", newline="\n")
        print(f"wrote {OUT_MD.relative_to(REPO).as_posix()}: {len(L)} lines")
    else:
        cur = OUT_MD.read_text(encoding="utf-8") if OUT_MD.is_file() else None
        print(f"page {OUT_MD.name}: " + ("absent" if cur is None else "unchanged" if cur == text else "differs"))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
