"""Fourth pass (information only): claim rows that built in mode A but scored below their claim are also run in
mode B (NON_MATCHING defined for the unit, so sibling drafts such a best line may depend on are compiled too).
Writes out/drafts_lower_modeB.csv; drafts_results_final.csv is not changed. PROGRESS lines."""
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
res = list(csv.DictReader(open(OUT / "drafts_results_final.csv", encoding="utf-8")))
lst = {(r["file"], r["line"]): r for r in csv.DictReader(open(OUT / "drafts.csv", encoding="utf-8"))}


def met(r):
    return r["objdiff_verdict"] and not ((r["claims_obj100"] == "1" and r["objdiff"] != "100.0")
                                         or (r["claims_bytes"] == "1" and r["bytes_verdict"] != "PASS"))


todo = [r for r in res if r["mode"] == "A" and not met(r)]
rows = []
print(f"PROGRESS: lower 0/{len(todo)}", flush=True)
for j, r in enumerate(todo, 1):
    src_row = lst[(r["file"], r["line"])]
    f_rel = r["file"][len("src/"):]
    unit = drafts.COPY / f_rel
    orig = (common.SRC / f_rel).read_text(encoding="utf-8")
    lines = orig.split("\n")
    k = int(src_row["opener_line"]) - 1
    lines[k] = "#if 0" if re.match(r"^\s*#\s*ifndef", lines[k]) else "#if 1"
    try:
        unit.write_text("#define NON_MATCHING\n" + "\n".join(lines), encoding="utf-8", newline="")
        out = drafts._one(r["symbol"], f_rel, f"D_{j:02d}B.txt")
    finally:
        unit.write_text(orig, encoding="utf-8", newline="")
    rows.append([r["file"], r["line"], r["va"], r["objdiff"], r["bytes_verdict"], out[0], out[2], out[3], out[4][:80]])
    print(f"{j}/{len(todo)} {r['va']} A {r['objdiff']}/{r['bytes_verdict']} -> B rc {out[0]} {out[2]}/{out[3]}", flush=True)
    print(f"PROGRESS: lower {j}/{len(todo)}", flush=True)
with open(OUT / "drafts_lower_modeB.csv", "w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(["file", "line", "va", "A_objdiff", "A_bytes", "B_rc", "B_objdiff", "B_bytes", "B_bytes_text"])
    w.writerows(rows)
print("done", flush=True)
