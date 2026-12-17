"""T5 scratch (read-only): pin-hand-iv-uncomputable's teeth on a State copy; waiver-pair detail; own-class bullet-T lines."""
import copy
import re
import sys
import time
from pathlib import Path

ROOT = Path(sys.argv[1])
sys.path.insert(0, str(ROOT / "tools"))
import pin_rows  # noqa: E402

t0 = time.monotonic()
base = pin_rows.state(None)
print(f"state build {time.monotonic() - t0:.1f}s")
b0 = set(base.row_fail_lines())
print("base fail lines:", len(b0))
KEYS = list(pin_rows.IV_UNCOMPUTABLE)


def new_lines(s):
    return [x for x in s.replant(pin_rows.PIN).row_fail_lines() if x not in b0]


for k in KEYS:
    s = copy.copy(base)
    s.iv_uncomputable = {q: w for q, w in base.iv_uncomputable.items() if q != k}
    nl = new_lines(s)
    print(f"drop 0x{k[0]:08X}: {len(nl)} new fail line(s)")
    for x in nl:
        f = x.split()
        print("   ", " ".join(f[:4])[:60], "...", x[x.find(": hand-va"):][:90])
s = copy.copy(base)
s.iv_uncomputable = dict(base.iv_uncomputable)
print("no drop (plant absent):", len(new_lines(s)), "new fail lines")
s = copy.copy(base)
s.iv_uncomputable = {}
s.hand_iv = lambda va, n, text: ("holds", None)  # mutation: the uncomputable verdict never reaches :1198
print("both dropped, hand_iv forced to holds (mutant):", len(new_lines(s)), "new fail lines")
# stale-key probe: a waiver on a line that holds changes nothing (no unused-key check)
s = copy.copy(base)
s.iv_uncomputable = dict(base.iv_uncomputable)
s.iv_uncomputable[(0x000F77EC, "?AnimationTrigger@VinceMain@@UAEXABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@MMI@Z")] = "stale"
print("extra waiver on a holding line:", len(new_lines(s)), "new fail lines")
acc = base.iv_acc
for c in ("BasicDoorMain", "GateSmallMain", "CrawdadTrapMain", "DockSubMain", "TrailerFrogsMain", "EvilVinceMirrorMain",
          "TeslaCoilPartMain", "MrsGCollapsedMain", "ZipFileHandler", "MemoryFileHandler", "PitFrogMain", "KillerDilloMain"):
    n7 = f"??_7{c}@@6B@"
    print(f"  {c}: proto tables {len(base.byname.get(n7, ()))}, accepted retail {[hex(v) for v in sorted(acc.get(n7, ()))]}")
ev = base.evid.splitlines()
print("own-class citations whose bullet T is not an accepted table:")
for r in base.rows:
    key = (r.get("va"), r.get("name"))
    if not (r.get("cls") and r["cls"][1] in ("hand", "xref") and key in base.hand_ptr):
        continue
    va, n = key
    ecls, ln, ln2 = base.hand_ptr[key]
    bul = base.ev_bullet(ev, ln)
    m = pin_rows.HAND_MEMBER.match(n)
    for c in pin_rows.HAND_IV_CITE.finditer(bul):
        if c.group(2) and m and c.group(1) == m.group(1) and int(c.group(2), 16) not in acc.get(f"??_7{c.group(1)}@@6B@", set()):
            slotform = bool(re.search(r"retail " + re.escape(f"??_7{m.group(1)}@@6B@") + r" \(?0x[0-9A-Fa-f]{8}\)? slot \d+", bul))
            print(f"  0x{va:08X} {n[:44]} T 0x{c.group(2)} slot-form check runs: {slotform}; row fails {r['fails']}; matched {f'0x{va:08X}' in (ROOT / 'config' / 'matched_set.toml').read_text(encoding='utf-8')}")
