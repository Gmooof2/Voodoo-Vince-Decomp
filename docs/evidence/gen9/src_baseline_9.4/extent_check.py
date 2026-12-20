"""Sanity of common.func_extent on the tree: matched extents' sizes, the largest ones, overlaps with drafts."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common  # noqa: E402
from lex import lex  # noqa: E402

vas = common.matched_vas()
ext = []
for p in common.src_files():
    lines = lex(p)
    for i, L in enumerate(lines):
        if L.own and not L.nm:
            m = common.FUNC_RE.match(L.ctext)
            if m and int(m.group(1), 16) in vas:
                a, b = common.func_extent(lines, i)
                nmin = sum(1 for k in range(a, b + 1) if lines[k].nm)
                ext.append((b - a + 1, common.rel(p), i + 1, a + 1, b + 1, nmin, lines[b].raw.strip()[:40]))
ext.sort(reverse=True)
print(f"extents {len(ext)}; total lines {sum(e[0] for e in ext)}; with draft lines inside {sum(1 for e in ext if e[5])}")
for e in ext[:12]:
    print(e)
print("last-line not '}' or ';' ends:", sum(1 for e in ext if not (e[6].endswith("}") or e[6].endswith(";") or "}" in e[6])))
for e in [e for e in ext if not ("}" in e[6] or e[6].endswith(";"))][:8]:
    print("  odd", e)
