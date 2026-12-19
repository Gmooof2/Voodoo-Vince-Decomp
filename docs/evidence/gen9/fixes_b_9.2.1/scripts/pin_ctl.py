"""T9.1.c4 scratch control: two stale pin_hand pairs (no row; a fold/func-route row) -> the hand-stale lines.
usage: pin_ctl.py <tools dir>"""
import copy
import sys
from pathlib import Path

HERE = Path.cwd()  # 9.2.1 T9.1.c7: scratch = the cwd (was this script's folder)
sys.path.insert(0, str(Path(sys.argv[1]).resolve()))
import pin_rows  # noqa: E402

base = pin_rows.state(None)
r0 = min((r for r in base.rows if not r["fails"] and r.get("cls") and r["cls"][1] == "fold"
          and (r["va"], r["name"]) not in base.hand), key=lambda r: r["va"])
L = pin_rows.HAND.read_text(encoding="utf-8").splitlines()
f = next(ln for ln in L if ln.strip() and not ln.startswith("#")).split("\t")
a = list(f)
a[0], a[1] = "0x00017884", "zz_selftest_no_row"
b = list(f)
b[0], b[1] = f"0x{r0['va']:08X}", r0["name"]
p = HERE / "pin_hand.txt"
p.write_text("\n".join(L + ["\t".join(a), "\t".join(b)]) + "\n", encoding="utf-8", newline="\n")
s = copy.copy(base)
s.hand_path, s.hand = p, pin_rows.State.load_hand(p)
print(f"planted: no-row 0x00017884; row 0x{r0['va']:08X} tag {r0['tag']}")
for ln in s.replant(pin_rows.PIN).row_fail_lines():
    if " hand-stale " in ln:
        print(ln)
p.unlink()
