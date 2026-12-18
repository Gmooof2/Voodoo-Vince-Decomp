"""9.1 T6 pilot (PY docs/evidence/gen9/pilot_9.1_select.py; LIM=<n> rows per family, default 8): ordered candidate rows per family (the stated selection rule, before screens).
Rule: unmatched rows of the family in candidates.jsonl lane named; the ambiguous lane when no named row of the
family is in tier 0 or 1. Tier 0: every check passes (template family: only `library` fails, D163). Tier 1: reloc
fails only on provisional targets. Tier 2 (not taken): an unresolved reloc target. Rows in pool_buckets named
`cut-extent` are dropped (C0093). Order: tier, size, VA. Unit opt must be known; source path must map (src/README)."""
import json, re, sys, tomllib, collections, os
from pathlib import Path
REPO = Path(__file__).resolve().parents[3]  # docs/evidence/gen9/ -> repo
sys.path[:0] = [str(REPO / "tools")]
import importlib.util
_spec = importlib.util.spec_from_file_location("named_lane_9_1", Path(__file__).parent / "named_lane_9.1.py")
nl = importlib.util.module_from_spec(_spec); _spec.loader.exec_module(nl)
import build
units = {u["name"]: u for u in tomllib.loads((REPO / "config/retail/units.toml").read_text(encoding="utf-8"))["unit"]}
bucket, sec = {}, None
for ln in (REPO / "docs/matching/pool_buckets.md").read_text(encoding="utf-8").splitlines():
    if ln.startswith("## "): sec = ln
    m = re.match(r"- ([\w-]+) \(\d+\): (.*)", ln)
    if sec == "## Named lane" and m and m.group(2) != "-":
        for k in m.group(2).split(", "): bucket[int(k)] = m.group(1)
srcs = {p.relative_to(REPO / "src").as_posix().lower() for p in (REPO / "src").rglob("*.c*")}
fam = collections.defaultdict(lambda: collections.defaultdict(list))
for l in open(REPO / "derived/candidates/candidates.jsonl"):
    r = json.loads(l)
    if r["lane"] not in ("named", "ambiguous") or r["done"]: continue
    k = nl.kind_of(r["symbol"], r["unit"])
    fails = {c: v["reason"] for c, v in r["checks"].items() if not v["pass"]}
    if k == "template copy": fails.pop("library", None)
    if not fails: tier = 0
    elif set(fails) == {"reloc"} and fails["reloc"].startswith("provisional"): tier = 1
    else: tier = 2
    b = bucket.get(r["rank"], "-") if r["lane"] == "named" else r.get("amb_class", "-")
    u = units.get(r["unit"], {})
    sp = build.unit_path(u) if u else None
    ok = tier < 2 and b != "cut-extent" and u.get("opt", "unknown") != "unknown" and sp in srcs
    fam[k][r["lane"]].append((tier, r["size"], r["va"], r["symbol"], r["unit"], u.get("opt"), b, ok, "; ".join(f"{a}: {v}" for a, v in fails.items())))
N = int(os.environ.get("LIM", "8"))
for k in sorted(fam):
    lanes = fam[k]
    use = "named" if any(x[7] for x in lanes.get("named", [])) else "ambiguous"
    L = sorted(x for x in lanes.get(use, []) if x[7])
    tot = {ln: (len(v), sum(x[1] for x in v)) for ln, v in lanes.items()}
    print(f"## {k}: lane used {use}; unmatched rows,bytes {tot}; eligible {len(L)}")
    for x in L[:N]:
        print(f"- 0x{x[2]:08X} {x[3]} | {x[1]} B | tier {x[0]} | {x[4]} | opt {x[5]} | {x[6]} | {x[8] or '-'}")
