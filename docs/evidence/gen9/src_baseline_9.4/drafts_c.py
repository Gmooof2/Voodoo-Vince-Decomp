"""Third pass for drafts.py: claim rows skipped because their VA has several symbols (identical-code folding). Tries
each symbol of the VA in order, mode A then mode B as drafts.py does, and keeps the first run that is not refused
(rc != 2). Updates out/drafts_results_final.csv in place (mode gets a `:<k>/<n>` symbol index). PROGRESS lines."""
import csv
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import drafts  # noqa: E402
import common  # noqa: E402

OUT = common.OUT
common.need(OUT / "drafts_results_final.csv", "drafts_b.py")
common.need(OUT / "drafts.csv", "drafts.py list")
fn = OUT / "drafts_results_final.csv"
res = list(csv.DictReader(open(fn, encoding="utf-8")))
lst = {(r["file"], r["line"]): r for r in csv.DictReader(open(OUT / "drafts.csv", encoding="utf-8"))}
todo = [r for r in res if r["mode"] == "skip"]
print(f"PROGRESS: folded 0/{len(todo)}", flush=True)
for j, r in enumerate(todo, 1):
    src_row = lst[(r["file"], r["line"])]
    syms = src_row["symbols"].split("|")
    f_rel = r["file"][len("src/"):]
    unit = drafts.COPY / f_rel
    orig = (common.SRC / f_rel).read_text(encoding="utf-8")
    lines = orig.split("\n")
    k = int(src_row["opener_line"]) - 1
    lines[k] = "#if 0" if re.match(r"^\s*#\s*ifndef", lines[k]) else "#if 1"
    a_text = "\n".join(lines)
    got = None
    try:
        for si, sym in enumerate(syms, 1):
            for mode, text in (("A", a_text), ("B", "#define NON_MATCHING\n" + a_text)):
                unit.write_text(text, encoding="utf-8", newline="")
                out = drafts._one(sym, f_rel, f"C_{j:02d}_{si:02d}{mode}.txt")
                if out[0] != 2 and out[1]:
                    got = (sym, f"{mode}:{si}/{len(syms)}", out)
                    break
            if got:
                break
    finally:
        unit.write_text(orig, encoding="utf-8", newline="")
    if got:
        sym, mode, (rc, ov, pct, bv, btxt, dt) = got
        r.update(symbol=sym, mode=mode, rc=rc, objdiff_verdict=ov, objdiff=pct, bytes_verdict=bv, bytes=btxt, seconds=dt)
    else:
        r.update(mode="A+B none", rc=2)
    print(f"{j}/{len(todo)} {r['va']} {r['mode']} rc {r['rc']} objdiff {r['objdiff']} bytes {r['bytes_verdict']}", flush=True)
    print(f"PROGRESS: folded {j}/{len(todo)}", flush=True)
cols = list(res[0].keys())
with open(fn, "w", newline="", encoding="utf-8") as f:
    w = csv.DictWriter(f, fieldnames=cols)
    w.writeheader()
    w.writerows(res)
print("done", flush=True)
