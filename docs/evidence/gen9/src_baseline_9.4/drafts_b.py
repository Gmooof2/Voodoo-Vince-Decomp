"""Second pass for drafts.py: rows whose mode-A run did not build (`FAIL build:` line, rc 1, so drafts.py did not
try mode B) are run in mode B (`#define NON_MATCHING` prepended plus the draft's own guard opened). Merges into
out/drafts_results_final.csv (adds column build_A: 'fail' when mode A did not build). Prints PROGRESS lines."""
import csv
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import drafts  # noqa: E402
import common  # noqa: E402

OUT = common.OUT
common.need(OUT / "drafts_results.csv", "drafts.py run")
common.need(OUT / "drafts.csv", "drafts.py list")
res = list(csv.DictReader(open(OUT / "drafts_results.csv", encoding="utf-8")))
lst = {(r["file"], r["line"]): r for r in csv.DictReader(open(OUT / "drafts.csv", encoding="utf-8"))}
todo_idx = [i for i, r in enumerate(res) if r["mode"] == "A" and not r["objdiff_verdict"]]
n = len(todo_idx)
print(f"PROGRESS: rebuilds 0/{n}", flush=True)
for j, i in enumerate(todo_idx, 1):
    r = res[i]
    r["build_A"] = "fail"
    src_row = lst[(r["file"], r["line"])]
    f_rel = r["file"][len("src/"):]
    unit = drafts.COPY / f_rel
    orig = (common.SRC / f_rel).read_text(encoding="utf-8")
    lines = orig.split("\n")
    k = int(src_row["opener_line"]) - 1
    lines[k] = "#if 0" if re.match(r"^\s*#\s*ifndef", lines[k]) else "#if 1"
    try:
        unit.write_text("#define NON_MATCHING\n" + "\n".join(lines), encoding="utf-8", newline="")
        out = drafts._one(r["symbol"], f_rel, f"B2_{j:03d}.txt")
    finally:
        unit.write_text(orig, encoding="utf-8", newline="")
    rc, ov, pct, bv, btxt, dt = out
    r.update(mode="B" if ov else "A+B none", rc=rc, objdiff_verdict=ov, objdiff=pct, bytes_verdict=bv, bytes=btxt,
             seconds=dt)
    print(f"{j}/{n} {r['va']} mode {r['mode']} rc {rc} objdiff {pct} bytes {bv}", flush=True)
    print(f"PROGRESS: rebuilds {j}/{n}", flush=True)
cols = list(res[0].keys()) + (["build_A"] if "build_A" not in res[0] else [])
with open(OUT / "drafts_results_final.csv", "w", newline="", encoding="utf-8") as f:
    w = csv.DictWriter(f, fieldnames=cols)
    w.writeheader()
    for r in res:
        w.writerow({c: r.get(c, "") for c in cols})
print(f"done: {n} mode-B reruns -> drafts_results_final.csv", flush=True)
