"""View helper for out/class_contradictions.csv: counts by kind combination, and N rows of one kind.
Usage: PY contra_view.py [kind N]"""
import csv
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import common  # noqa: E402

common.need(common.OUT / "class_contradictions.csv", "classes.py")
rows = list(csv.DictReader(open(common.OUT / "class_contradictions.csv", encoding="utf-8")))
if len(sys.argv) > 2:
    k, n = sys.argv[1], int(sys.argv[2])
    sel = [r for r in rows if k in r["kinds"].split("|")]
    for r in sel[:n]:
        print(f'{r["where"]} {r["name"]} [{r["kinds"]}] {r["reasons"][:260]}')
    print(f"({len(sel)} rows)")
else:
    c = Counter(r["kinds"] for r in rows)
    for k, v in c.most_common():
        print(v, k)
    print("copies:", len(rows), "names:", len({r["name"] for r in rows}))
