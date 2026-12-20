"""Controls for drafts.py on one draft (CarriedObject.cpp:339, ??0CarriedObjectMain, 0x0010F00C; mode A gave 100/PASS):
  K1 guarded source unchanged   -> must not score (match_one rc 2: symbol not defined; it still prints objdiff 0.0)
  K2 unguarded, body perturbed  -> must score below 100 or fail bytes (a statement added after the opening brace)
Uses drafts._one on SCRATCH/srccopy; restores the unit file after each control."""
import csv
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import drafts  # noqa: E402
import common  # noqa: E402

common.need(common.OUT / "drafts.csv", "drafts.py list")
rows = list(csv.DictReader(open(common.OUT / "drafts.csv", encoding="utf-8")))
r = [x for x in rows if x["file"].endswith("CarriedObject.cpp") and x["line"] == "339"][0]
f_rel = r["file"][len("src/"):]
unit = drafts.COPY / f_rel
orig = (common.SRC / f_rel).read_text(encoding="utf-8")
sym = r["symbols"]
try:
    unit.write_text(orig + "\n// control K1\n", encoding="utf-8", newline="")
    k1 = drafts._one(sym, f_rel, "ctrl_K1.txt")
    lines = orig.split("\n")
    k = int(r["opener_line"]) - 1
    lines[k] = "#if 1"
    # first line that is exactly "{" after the opener: the function body's opening brace
    j = next(i for i in range(k, len(lines)) if lines[i].strip() == "{")
    lines.insert(j + 1, "    static int s_ctrl_k2; ++s_ctrl_k2; // %d" % __import__("time").time_ns())
    unit.write_text("\n".join(lines), encoding="utf-8", newline="")
    k2 = drafts._one(sym, f_rel, "ctrl_K2.txt")
finally:
    unit.write_text(orig, encoding="utf-8", newline="")
print(f"K1 guarded: rc {k1[0]} objdiff {k1[2]!r} bytes {k1[3]!r} (want rc 2, refused)")
print(f"K2 perturbed: rc {k2[0]} objdiff {k2[2]!r} bytes {k2[3]!r} (want < 100 or FAIL)")
ok = k1[0] == 2 and k2[0] == 1 and (k2[2] != "100.0" or k2[3] != "PASS")
print("controls:", "PASS" if ok else "FAIL")
sys.exit(0 if ok else 1)
