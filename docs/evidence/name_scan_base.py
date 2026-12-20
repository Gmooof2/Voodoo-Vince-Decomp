"""Writes docs/evidence/name_scan_base.txt from `PY tools/name_scan.py --rows FILE` output (each matching close).
Path column dropped (D46: names and counts only), byte-sorted as `LC_ALL=C sort`. From 9.3 T11.c2's scratch script,
kept by 9.3 T12 so the close needs no shell pipeline (R1551). Procedure: docs/ops/public_route.md "Name-scan base".
Usage: python docs/evidence/name_scan_base.py <rows.txt> docs/evidence/name_scan_base.txt --label "phase 9.3 T11"
"""
import argparse
import sys

ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
ap.add_argument("rows", help="name_scan --rows output")
ap.add_argument("base", help="the base file to write")
ap.add_argument("--label", required=True, help='who wrote it, e.g. "phase 9.3 T11"')
a = ap.parse_args()

HEADER = [
    f"# name_scan base, {a.label}: `PY tools/name_scan.py --rows` over the working allowlist tree, path column dropped (D46: names and counts only).",
    "# columns: token kind class count files; sorted; the next matching phase diffs its own rows (cut -f1-5 | sort) against this file, then replaces it.",
]
with open(a.rows, encoding="utf-8", newline="") as f:
    lines = ["\t".join(l.rstrip("\r\n").split("\t")[:5]) for l in f if l.strip()]
bad = [l for l in lines if len(l.split("\t")) != 5]
if bad:
    sys.exit(f"name_scan_base: {len(bad)} row(s) without 5 columns, e.g. {bad[0]!r}")
lines.sort(key=lambda s: s.encode("utf-8"))  # byte order, as `LC_ALL=C sort`
with open(a.base, "w", encoding="utf-8", newline="\n") as f:
    f.write("\n".join(HEADER + lines) + "\n")
print(f"name_scan_base: rows {len(lines)} -> {a.base}")
