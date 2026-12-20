"""Check the matched-set join used for `loc=matched`: matched VAs with/without a FUNCTION line outside drafts, VAs with
more than one such line (FOLDED or header copies), and FUNCTION lines inside drafts whose VA is matched."""
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common  # noqa: E402
from lex import lex  # noqa: E402

vas = common.matched_vas()
seen = defaultdict(list)
nm_matched = []
for p in common.src_files():
    for L in lex(p):
        if L.own:
            m = common.FUNC_RE.match(L.ctext)
            if m:
                va = int(m.group(1), 16)
                if va in vas:
                    (nm_matched if L.nm else seen[va]).append(f"{common.rel(p)}:{L.no}")
print(f"matched rows {len(vas)}; with a FUNCTION line outside drafts {len(seen)}; without {len(vas - set(seen))}")
multi = {va: v for va, v in seen.items() if len(v) > 1}
print(f"VAs with >1 FUNCTION line: {len(multi)} (lines {sum(len(v) for v in multi.values())})")
for va, v in sorted(multi.items())[:10]:
    print(f"  0x{va:08X} {v}")
print(f"FUNCTION lines inside drafts with a matched VA: {len(nm_matched)} {nm_matched[:5]}")
for va in sorted(vas - set(seen))[:10]:
    print(f"  missing 0x{va:08X}")
