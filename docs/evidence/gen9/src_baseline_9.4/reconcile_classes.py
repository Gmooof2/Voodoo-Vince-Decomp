"""Reconcile census.py's column-0 class/struct count (regex R_CLASSDEF, out/classdefs.csv) with classes.py's scope
tracker (every class/struct/union definition at namespace or class scope). Prints the split of the difference."""
import csv
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import classes  # noqa: E402
import common  # noqa: E402

common.need(common.OUT / "classdefs.csv", "census.py")
cen = {(r["file"], int(r["line"])) for r in csv.DictReader(open(common.OUT / "classdefs.csv", encoding="utf-8"))}
defs = []
for p in common.src_files():
    defs += classes.parse_file(p)
trk = {(d["file"], d["line"]): d for d in defs}
both = cen & set(trk)
only_c = cen - set(trk)
only_t = set(trk) - cen
why = Counter()
for k in only_t:
    d = trk[k]
    raw = (common.REPO / d["file"]).read_text(encoding="utf-8", errors="replace").splitlines()[d["line"] - 1]
    if not d["col0"]:
        why["indented (nested or in a namespace block)"] += 1
    elif raw.lstrip().startswith("template"):
        why["col0 template head"] += 1
    elif d["kw"] == "union":
        why["col0 union"] += 1
    elif "::" in d["name"]:
        why["col0 qualified A::B head"] += 1
    else:
        why["col0 other: " + raw.strip()[:50]] += 1
print(f"census col0 {len(cen)}; tracker {len(trk)} (col0 {sum(1 for d in defs if d['col0'])}); both {len(both)}; "
      f"census-only {len(only_c)}; tracker-only {len(only_t)}")
for k, v in why.most_common(12):
    print(f"  tracker-only: {v} {k}")
for k in sorted(only_c)[:8]:
    print(f"  census-only: {k}")
anch = sum(1 for (f, ln) in only_c if any((f, ln - k) in trk and trk[(f, ln - k)]["template"] for k in range(1, 4)))
print(f"  census-only anchored 1-3 lines below a tracker template head: {anch} of {len(only_c)}")
