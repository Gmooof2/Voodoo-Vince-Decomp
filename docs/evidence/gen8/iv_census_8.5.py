"""T5 scratch (read-only): D140 (iv) census over every hand line at HEAD. Prints counts and per-line verdicts.
No file is written. Run from the repo root: PY docs/evidence/gen8/iv_census_8.5.py ."""
import re
import sys
from pathlib import Path

ROOT = Path(sys.argv[1])
sys.path.insert(0, str(ROOT / "tools"))
import pin_rows  # noqa: E402

s = pin_rows.state(None)
ev = s.evid.splitlines()
matched = (ROOT / "config" / "matched_set.toml").read_text(encoding="utf-8")
ALT = re.compile(r"slot (\d+) of `?\?\?_7([A-Za-z_][\w@]*?)@@6B@`?\s*(?:\(?0x([0-9A-Fa-f]{8})\)?)?")
ANY7 = re.compile(r"(?<!proto )\?\?_7[A-Za-z_][\w@]*?@@6B@")
rows = [r for r in s.rows if r.get("cls") and r["cls"][1] in ("hand", "xref")
        and (r.get("va"), r.get("name")) in s.hand_ptr]
print(f"hand rows with a pointer: {len(rows)}; hand_ptr keys {len(s.hand_ptr)}")
tally = {}
skipped, heading, ranged, more, tmis = [], [], [], [], []
for r in rows:
    key = (va, n) = (r["va"], r["name"])
    ecls, ln, ln2 = s.hand_ptr[key]
    bul = s.ev_bullet(ev, ln)
    if ln2 != ln:
        bul = "\n".join(dict.fromkeys(s.ev_bullet(ev, k) for k in range(ln, ln2 + 1)))
        ranged.append((va, n, ln, ln2))
    if 1 <= ln <= len(ev) and ev[ln - 1].startswith("### "):
        heading.append((va, n, ln))
    iv, why = s.hand_iv(va, n, bul)
    tally[iv] = tally.get(iv, 0) + 1
    cites = list(pin_rows.HAND_IV_CITE.finditer(bul))
    if re.search(r"\(\+\d+ more\)", bul):
        more.append((va, n, ln, iv))
    for c in cites:
        if c.group(2):
            y, t = c.group(1), int(c.group(2), 16)
            acc = s.iv_acc.get(f"??_7{y}@@6B@", set())
            if t not in acc:
                tmis.append((va, n, y, t, sorted(acc)))
    if iv == "-" and "slot" in bul and ANY7.search(bul):
        skipped.append((va, n, ln, bul))
    if key in s.iv_uncomputable:
        print(f"WAIVED 0x{va:08X} {n} line verdict {iv} {why}; in matched_set: {f'0x{va:08X}' in matched}")
        for c in cites:
            print("   pair", c.group(0), "->", s.hand_iv(va, n, c.group(0)))
print("verdict tally:", tally)
print(f"heading-pointer rows {len(heading)}; range-pointer rows {len(ranged)}; '(+N more)' bullets {len(more)}")
for va, n, ln in heading:
    print(f"  heading 0x{va:08X} {n[:50]} :{ln} {ev[ln-1][:60]}")
for x in ranged:
    print("  range", hex(x[0]), x[1][:50], x[2], x[3])
for va, n, ln, iv in more:
    print(f"  more 0x{va:08X} {n[:50]} :{ln} line verdict {iv}")
print(f"cited T not an accepted table of Y: {len(tmis)}")
for va, n, y, t, acc in tmis:
    print(f"  0x{va:08X} {n[:50]} cites {y} 0x{t:08X}; accepted {[hex(a) for a in acc]}")
print(f"SKIPPED (bullet has a non-proto ??_7 and 'slot' but no parsed citation): {len(skipped)}")
for va, n, ln, bul in skipped:
    alt = ALT.findall(bul)
    inm = f"0x{va:08X}" in matched
    print(f"  0x{va:08X} {n[:60]} :{ln} matched={inm} alt-form cites {len(alt)} fails={r['fails'] if False else ''}")
    for k, y, t in alt:
        withT = s.hand_iv(va, n, f"??_7{y}@@6B@ 0x{t} slot {k}") if t else None
        noT = s.hand_iv(va, n, f"??_7{y}@@6B@ slot {k}")
        print(f"     slot {k} of {y} T={t or '-'}: with bullet T {withT}; with accepted table {noT}")
    if not alt:
        print("     text:", bul[:300].replace("\n", " | "))
