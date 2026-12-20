"""9.3 T9.c3 named-lane yield by family (9.1-9.3) and the plateau test (read-only on every tracked input); prints.

Part A rows: derived/candidates/candidates.jsonl lane `named` at HEAD. candidates.named_lane keeps a matched row in the
lane with `done` set, so the lane's matched rows are its `done` rows (named_lane_9.1.py's definition, :126, unchanged).
Family: named_lane_9.1.py kind_of(row symbol, row unit). Tried: a ledger record (any kind) of phase 9.1, 9.2.1, 9.2.2 or
9.3 at the row's VA or symbol (match_one.load_ledger). Matched: gate-done now (classify's universe excludes it) and tried.
Bucketed: tried, unmatched, with a config/pool_notes.toml bucket (pool_buckets NOTES by symbol, NOTES_VA by VA).
Part B (readability_split_gen10.md:13-16, :79): floor = ceil(1% of 7,942 - 4,253); gain = gate now - 4,253; class table
(plateau_9.3.classify); per lever: supply (VAs in the universe; a lane lever's supply is its category-attempts rows,
the rest wait on another lever), untried = supply rows with no ledger record ever (VA or
symbol), rate = matches per attempted row (match_one.is_attempt) over the lever's last two phases with attempted rows
in its comparable set, a row's match counted in the last phase that attempted it; expected = untried x rate; live if
expected >= floor or a pilot reached it. A lever with no comparable set: "no rate", live only by pilot.
Exit 1: a family sum (tried >= matched + bucketed) fails, or a supply is not a subset of the universe.
usage: plateau_9.3_levers.py [--scratch DIR]  (as plateau_9.3.py)
"""
import argparse
import importlib.util
import json
import math
import re
import sys
from collections import Counter, defaultdict
from fractions import Fraction
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = next(d for d in HERE.parents if (d / "tools" / "build.py").is_file())
sys.path.insert(0, str(REPO / "tools"))
import match_one  # noqa: E402
import pool_buckets as pb  # noqa: E402


def _load(name, file):
    spec = importlib.util.spec_from_file_location(name, HERE / file)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


p93 = _load("plateau_9_3", "plateau_9.3.py")
nl91 = _load("named_lane_9_1", "named_lane_9.1.py")

CAND = REPO / "derived/candidates/candidates.jsonl"
ROWS84 = REPO / "docs/evidence/gen8/plateau_8.4_rows.md"
OPEN = 4253  # gate at 9.3's open (tasks/T2.1.md:4, gate 4253/4253)
PHASES = ("9.1", "9.2.1", "9.2.2", "9.3")
LANES = ("identical", "near", "named", "ambiguous")
# Pilot / cited figures (never computed here): (matched, attempted, source)
T3 = (0, 8, "tasks/T3.md:4 (49 variants on 8 codegen-walled rows, none at bytes)")
K38 = (2, 6, "k38_9.3.md:20-42 (8 rows, 6 drafted, 2 matched; tasks/T6.md:51)")
K38_REACH = (31, "k38_9.3.md:77-78 (38 core-A-only containers = 7 of the 8 + 31 others; at most 37)")
RECUT = (5, "tasks/T7.md:4,20 (5 pin-clear rows held: 4 cut-name wall + 1 cut extent, all need a re-cut)")
T8 = (1, 6, 102, "tasks/T8.md:4 (102 rule-freed rows listed, 6 worth a try, 1 matched; every freed row settled)")


def ph_key(p):
    return tuple(int(x) for x in str(p).split("."))


def va_of(r):
    v = r.get("va")
    if v in (None, "None"):
        return None
    return v if isinstance(v, int) else int(v, 16)


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--scratch", default=None, help="as plateau_9.3.py --scratch")
    a = ap.parse_args(argv)
    import byte_compare
    scratch = REPO / a.scratch if a.scratch else byte_compare._phase_run_dir() / "plateau"
    c = p93.classify(scratch)
    res, U, fig, lane_of, split_of = c["res"], c["U"], c["fig"], c["lane_of"], c["split_of"]
    print("PROGRESS: parts 1/2", flush=True)
    fails = []

    cand = [json.loads(ln) for ln in CAND.read_text(encoding="utf-8").splitlines() if ln.strip()]
    clanes = defaultdict(set)
    for r in cand:
        clanes[r["va"]].add(r["lane"])

    def clane(va):  # candidates lane of any VA, matched or not, first in LANES
        return next((ln for ln in LANES if ln in clanes.get(va, ())), "none")

    led = match_one.load_ledger()
    rec_va, rec_sym = set(), set()  # any ledger record ever
    ph_va, ph_sym = defaultdict(set), defaultdict(set)  # phase -> records (any kind)
    att = defaultdict(set)  # phase -> attempted VAs (match_one.is_attempt)
    last_att = {}  # va -> last phase with an attempt
    for r in led:
        v, s, p = va_of(r), r.get("symbol"), str(r.get("phase"))
        if v is not None:
            rec_va.add(v)
            ph_va[p].add(v)
        if s:
            rec_sym.add(s)
            ph_sym[p].add(s)
        if v is not None and match_one.is_attempt(r) and re.fullmatch(r"\d+(\.\d+)*", p):
            att[p].add(v)
            if v not in last_att or ph_key(p) >= ph_key(last_att[v]):
                last_att[v] = p
    print("ledger records by phase: " + ", ".join(f"{p} {sum(1 for r in led if str(r.get('phase')) == p)}"
                                                  for p in PHASES)
          + f"; attempts-9.2.1.jsonl {'present' if (REPO / 'docs/matching/attempts-9.2.1.jsonl').is_file() else 'absent'}")

    def gone(va):  # gate-done now (out of the universe)
        return va not in U

    # Part A: named lane yield by family
    named = [r for r in cand if r["lane"] == "named"]
    fam = defaultdict(Counter)
    for r in named:
        va, sym = r["va"], r["symbol"]
        k = nl91.kind_of(sym, r.get("unit"))
        tried = any(va in ph_va[p] or sym in ph_sym[p] for p in PHASES)
        f = fam[k]
        f["rows"] += 1
        f["done"] += bool(r.get("done"))
        f["tried"] += tried
        f["matched"] += tried and gone(va)
        f["bucketed"] += tried and not gone(va) and bool(pb.NOTES.get(sym) or pb.NOTES_VA.get(va))
        if bool(r.get("done")) != gone(va):
            fails.append(f"named 0x{va:08X} candidates done {r.get('done')} vs gate-done {gone(va)}")
    print(f"## Part A: named lane at HEAD {len(named)} rows ({sum(1 for r in named if r.get('done'))} done, "
          f"{sum(1 for r in named if not r.get('done'))} open)")
    print("family | rows | done now | tried 9.1-9.3 | matched | bucketed | tried, open, no bucket")
    tot = Counter()
    for k in nl91.KINDS:
        f = fam.get(k)
        if not f:
            continue
        tot.update(f)
        print(f"{k} | {f['rows']} | {f['done']} | {f['tried']} | {f['matched']} | {f['bucketed']} | "
              f"{f['tried'] - f['matched'] - f['bucketed']}")
        if f["tried"] < f["matched"] + f["bucketed"]:
            fails.append(f"family {k}: tried < matched + bucketed")
    print(f"total | {tot['rows']} | {tot['done']} | {tot['tried']} | {tot['matched']} | {tot['bucketed']} | "
          f"{tot['tried'] - tot['matched'] - tot['bucketed']}")
    nmva = {r["va"] for r in named}
    off = Counter(clane(v) for p in PHASES for v in att.get(p, ()) if gone(v) and v not in nmva)
    print("matched rows attempted 9.1-9.3 outside the named lane, by candidates lane (distinct per phase): "
          + ", ".join(f"{k} {n}" for k, n in sorted(off.items())))

    # Part B
    print("PROGRESS: parts 2/2", flush=True)
    now, total = fig["a"], fig["B"]
    floor = math.ceil((total - OPEN) / 100)
    print(f"## Part B\n(1) floor = ceil(1% x ({total} - {OPEN} = {total - OPEN})) = {floor}")
    print(f"(2) 9.3 gain = {now} - {OPEN} = {now - OPEN} ({'>=' if now - OPEN >= floor else '<'} floor {floor})")
    rc, bc = Counter(), Counter()
    for va, (cat, *_r) in res.items():
        rc[cat] += 1
        bc[cat] += U[va]
    print("(3) class table: " + ", ".join(f"{k} {rc[k]} ({bc[k]} B)" for k in p93.ORDER)
          + f"; total {sum(rc.values())} ({sum(bc.values())} B)")

    def untried(sup):
        return {v for v in sup if v not in rec_va and (res[v][3] not in rec_sym)}

    def rate(test):  # last two phases with attempted rows passing test
        ps = sorted((p for p in att if any(test(v) for v in att[p])), key=ph_key)[-2:]
        n = sum(1 for p in ps for v in att[p] if test(v))
        m = sum(1 for p in ps for v in att[p] if test(v) and gone(v) and last_att[v] == p)
        per = ", ".join(f"{p} {sum(1 for v in att[p] if test(v) and gone(v) and last_att[v] == p)}/"
                        f"{sum(1 for v in att[p] if test(v))}" for p in ps)
        return m, n, f"ledger phases {per}"

    unm_amb = {r["va"] for r in cand if r["lane"] == "ambiguous" and not r.get("done")}
    amb_pass = {r["va"] for r in cand if r["lane"] == "ambiguous" and not r.get("done") and r.get("pass")}
    rows84 = {}
    for ln in ROWS84.read_text(encoding="utf-8").splitlines():
        m = nl91.ROW_RE.match(ln)
        if m:
            rows84[int(m.group(1), 16)] = m.group(4)
    r84 = {v for v, k in rows84.items() if k == "route"}
    levers = []  # (name, supply rule, supply set or None, untried n, (m, n, src) or None, pilot note)
    # A lane lever's supply is its rows in category attempts (nothing missing but the work): a row in another
    # category waits on another lever (route, new class, tool, ruling, wall) and is that lever's supply.
    for ln in ("identical", "near", "named"):
        whole = {v for v in U if lane_of(v) == ln}
        sup = {v for v in whole if res[v][0] == "attempts"}
        levers.append((f"{ln} lane", f"category attempts, first lane row {ln} (plateau lane map)", sup,
                       None, rate(lambda v, ln=ln: clane(v) == ln),
                       f"whole lane {len(whole)} rows, {len(untried(whole))} untried"))
    whole = {v for v in U if lane_of(v) == "off-lane" and v in unm_amb}
    amb = {v for v in whole if res[v][0] == "attempts"}
    raw = len(unm_amb - set(U))
    levers.append(("ambiguous lane", f"category attempts, off-lane, an open ambiguous candidates row ({raw} open "
                   "ambiguous VAs outside the universe)", amb, None, rate(lambda v: clane(v) == "ambiguous"),
                   f"whole lane {len(whole)} rows, {len(untried(whole))} untried; untried with an open ambiguous row "
                   f"passing every candidates check now {sum(1 for v in untried(amb) if v in amb_pass)}"))
    sup = {v for v in U if res[v][0] == "attempts" and lane_of(v) == "off-lane" and v not in amb}
    levers.append(("off-lane more attempts", "category attempts, off the lanes, not in the ambiguous lever", sup, None,
                   rate(lambda v: clane(v) in ("ambiguous", "none")), "rate set: candidates lane ambiguous or none"))
    sup = {v for v in U if res[v][0] == "route"}
    m = sum(1 for v in r84 if gone(v))
    levers.append(("route rows (pin pass)", "category route", sup, None,
                   (m, len(r84), "8.4 route rows gate-done now / 8.4 route rows (plateau_8.4_rows.md; 9.1-9.3, "
                    "the pass is the attempt)"), ""))
    sup = {v for v in U if res[v][0] in ("permanent", "codegen") and split_of(v) == "codegen-stuck"}
    levers.append(("codegen-stuck walls", "walled, split codegen-stuck", sup, None, T3[:2] + (T3[2],),
                   "pilot T3 0 of 8"))
    levers.append(("K38 asm-helper containers", "containers using only the D165 helper text (by count; not by VA)",
                   None, K38_REACH[0], K38[:2] + (K38[2],), f"untried <= {K38_REACH[0]} ({K38_REACH[1]})"))
    levers.append(("re-cut (T7 held rows)", "T7's 5 rows needing a re-cut (by count)", None, RECUT[0], None,
                   f"supply {RECUT[0]} < floor ({RECUT[1]})"))
    levers.append(("second pass (rule-freed)", "rows whose blocker changed (T8 rule)", None, 0, (T8[0], T8[1], T8[3]),
                   "every freed row settled at T8: untried 0"))
    for cat, why in (("tool", "a tool/delink/relink change, no lane"), ("ruling", "a developer ruling"),
                     ("newclass", "a new evidence class or hand pin"), ("none", "no evidence")):
        sup = {v for v in U if res[v][0] == cat}
        levers.append((f"{cat} rows", f"category {cat} ({why})", sup, None, None, "no comparable lane"))
    print("(4)-(6) lever | supply | untried | rate (matched/attempted, source) | expected | live")
    live = []
    for name, rule, sup, un, rt, note in levers:
        if sup is not None:
            if not sup <= set(U):
                fails.append(f"{name}: supply not a subset of the universe")
            un = len(untried(sup))
        if rt is None:
            exp, ok, rs = None, False, "no rate"
        else:
            mm, nn, src = rt
            exp = Fraction(un * mm, nn) if nn else None
            ok = exp is not None and exp >= floor
            rs = f"{mm}/{nn} ({src})"
        if ok:
            live.append(name)
        e = "-" if exp is None else f"{float(exp):.1f}"
        print(f"{name} | {len(sup) if sup is not None else '-'} ({rule}) | {un} | {rs} | {e} | "
              f"{'live' if ok else 'dead'}{'; ' + note if note else ''}")
    print("reading: " + ("plateau (no live lever)" if not live else "live: " + ", ".join(live)))

    # the design page's 9.2.2 lane hit rate (59/622), re-derived
    a22 = att["9.2.2"]
    m22 = {v for v in a22 if gone(v) and last_att[v] == "9.2.2"}
    att84 = {v for v, k in rows84.items() if k == "attempts"}
    print(f"9.2.2 re-derived: per attempted row {len(m22)}/{len(a22)} (matched with 9.2.2 the last attempt phase); "
          f"8.4 attempts rows gate-done now with a 9.2.2 last attempt {sum(1 for v in att84 if v in m22)}/{len(att84)};"
          f" 8.4 attempts rows gate-done now {sum(1 for v in att84 if gone(v))}/{len(att84)}")
    n84 = sum(1 for v in att84 if v in m22)
    ua = len(untried(amb))
    print(f"sensitivity, ambiguous lever at the design page's per-supply form: {ua} untried x {n84}/{len(att84)} = "
          f"{ua * n84 / len(att84):.1f} ({'>=' if ua * n84 >= floor * len(att84) else '<'} floor {floor})")
    if fails:
        print("FAIL: " + "; ".join(fails))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
