"""8.3 T2.c5: counts for routes.md (stdsig / stdsig-reloc rows by what trips the candidates `library` filter).

Read-only. Rows come from docs/matching/pool_buckets.md "Rows by bucket" (ranks per lane); each row's checks from
derived/candidates/candidates.jsonl, which must be the input pool_buckets.md was generated from (sha256[:12] asserted).
Trip classes follow tools/candidates.py:627-634: a `std::` demangled name, `@std@@` in the symbol, an XDK module path.
Prints names-free counts only (D46). Run: PY docs/evidence/gen8/packet_8.3/routes.py
"""
import hashlib
import json
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
PB = ROOT / "docs/matching/pool_buckets.md"
CAND = ROOT / "derived/candidates/candidates.jsonl"


def main():
    text = PB.read_text(encoding="utf-8")
    m = re.search(r"`derived/candidates/candidates\.jsonl` ([0-9a-f]{12})", text)
    have = hashlib.sha256(CAND.read_bytes()).hexdigest()[:12]
    if not m or m.group(1) != have:
        sys.exit(f"candidates.jsonl {have} is not pool_buckets.md's input ({m and m.group(1)}): "
                 "re-run PY tools/pool_buckets.py")
    lanes = {"identical": text.split("## Near lane")[0], "near": text.split("## Near lane")[1].split("## Near-identical")[0]}
    rows = {}
    for r in map(json.loads, CAND.read_text(encoding="utf-8").splitlines()):
        rows[(r["lane"], r["rank"])] = r
    for bucket in ("stdsig", "stdsig-reloc"):
        trip, tot_b, n = Counter(), 0, 0
        for lane, sec in lanes.items():
            mm = re.search(rf"^- {re.escape(bucket)} \((\d+)\): ([\d, ]+)$", sec.split("### Rows by bucket")[1], re.M)
            ranks = [int(x) for x in mm.group(2).split(",")]
            assert len(ranks) == int(mm.group(1))
            for k in ranks:
                r = rows[(lane, k)]
                lib = r["checks"]["library"]
                assert not lib["pass"], (lane, k)
                n += 1
                tot_b += r["size"]
                std_name = any(x.startswith("std::") for x in r["names"])
                std_sym = "@std@@" in r["symbol"]
                why = ("std-name+@std@@" if std_name and std_sym else "std-name only" if std_name
                       else "@std@@ only" if std_sym else "xdk-path")
                trip[f"{lane}/{why}"] += 1
                trip[f"reason:{lib['reason']}"] += 1
                trip[f"reloc-pass:{r['checks']['reloc']['pass']}"] += 1
        print(f"{bucket}: rows {n}, bytes {tot_b:,}")
        for k in sorted(trip):
            print(f"  {k}: {trip[k]}")
    print("routes: ok")


if __name__ == "__main__":
    main()
