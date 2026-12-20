"""Spot-check helper: print the distinct matched tokens of one census pattern with counts, or N sample lines.
Usage: PY spot.py <pattern-key> [--lines N]"""
import csv
import random
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import census  # noqa: E402
import common  # noqa: E402

key = sys.argv[1]
nlines = int(sys.argv[3]) if len(sys.argv) > 3 and sys.argv[2] == "--lines" else 0
rx = census.P[key]
cnt = Counter()
hits = []
common.need(common.OUT / "comment_lines.csv", "census.py")
with open(common.OUT / "comment_lines.csv", encoding="utf-8") as f:
    for row in csv.DictReader(f):
        ms = [m.group(0) for m in rx.finditer(row["text"])]
        if ms:
            cnt.update(ms)
            hits.append(f'{row["file"]}:{row["line"]} {row["text"][:150]}')
if nlines:
    random.seed(1)
    for h in random.sample(hits, min(nlines, len(hits))):
        print(h)
else:
    print(f"{key}: {len(cnt)} distinct tokens, {sum(cnt.values())} hits")
    print(" ".join(f"{t}:{n}" for t, n in cnt.most_common(80)))
