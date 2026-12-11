"""V+S settled together -> freed rows; lane counts per class. Appends to result_s.txt."""
import re
from collections import Counter
import common
s = common.state()
vas = {}
for k in ("v", "s"):
    t = (common.HERE / f"result_{k}.txt").read_text(encoding="utf-8")
    vas[k] = {int(m.group(1), 16) for m in re.finditer(r"^  (?:settled|unrowed) (0x\w+)", t, re.M)}
out = []
for k, sv in (("V", vas["v"]), ("S", vas["s"]), ("V+S", vas["v"] | vas["s"])):
    f, part = common.freed_rows(sv, set(s.matched))
    out.append(f"combined {k}: settled VAs {len(sv)} freed {len(f)} by lane {dict(Counter(l for _v, _s, l in f))}; partial {part}")
print("\n".join(out))
with open(common.HERE / "result_s.txt", "a", encoding="utf-8") as fh:
    fh.write("\n".join(out) + "\n")
