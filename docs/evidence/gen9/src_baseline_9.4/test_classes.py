"""Fixture checks for classes.py on fixtures/cls (known-good and known-bad copies). Exit 1 on any miss."""
import csv
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import classes  # noqa: E402
import common  # noqa: E402

OUT = common.BASE / "fixtures" / "cls_out"  # was HERE / "fixtures" / "cls_out"
classes.main(["--root", str(HERE / "fixtures" / "cls"), "--out", str(OUT)])
got = {}
with open(OUT / "class_copies.csv", encoding="utf-8") as f:
    for r in csv.DictReader(f):
        got[(r["name"], Path(r["file"]).name)] = r
EXPECT = {
    ("GatorNode", "a.cpp"): ("contradicts", "collapsed-to-ancestor-at-0", None),
    ("GatorNode", "b.cpp"): ("contradicts", "", "DECOMP_SIZE_ASSERT 0x204 vs PDB 0x200"),
    ("Vector3", "a.cpp"): ("agrees", "", None),
    ("Vector3", "b.cpp"): ("contradicts", "", "member z (L13) at 0xC vs PDB 0x8"),
    ("SwampSceneNode", "a.cpp"): ("partial", "", None),
    ("SwampSceneNode", "b.cpp"): ("partial", "", None),
    ("Holder", "a.cpp"): ("template", "", None),
    ("NotInPdbXyz", "b.cpp"): ("not_in_pdb", "", None),
}
bad = 0
for k, (cls, sub, frag) in EXPECT.items():
    r = got.get(k)
    if not r or r["class"] != cls or r["base_sub"] != sub or (frag and frag not in r["reasons"]):
        print(f"MISS {k}: {r and (r['class'], r['base_sub'], r['reasons'])}")
        bad += 1
r = got.get(("GatorNode", "b.cpp"))
for frag in ("end offset 0x204", "field_C2@0xC3"):
    if not r or (frag not in r["reasons"] and frag not in r["placeholder_selfmismatch"]):
        print(f"MISS GatorNode b.cpp {frag}")
        bad += 1
if "y (L12) at 0x8 vs PDB 0x4" not in got[("Vector3", "b.cpp")]["reasons"]:
    print("MISS Vector3 b.cpp offset")
    bad += 1
names = {k[0] for k in got}
if "Local" in names or "f::Local" in names or "std::NotStdThing" in names:
    print(f"MISS scope: {names}")
    bad += 1
s = json.loads((OUT / "class_summary.json").read_text())
if s["names_copies_disagree"].get("bases") != 1 or s["names_copies_disagree"].get("member_offset") != 1:
    print(f"MISS copy-vs-copy {s['names_copies_disagree']}")
    bad += 1
print(f"classes fixture: {'FAIL ' + str(bad) if bad else 'all checks pass'}")
sys.exit(1 if bad else 0)
