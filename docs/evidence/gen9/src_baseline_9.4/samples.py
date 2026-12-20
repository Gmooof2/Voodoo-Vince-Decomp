"""Item 4: sample lists for the thinker (reads out/comment_lines.csv from census.py; rerun census.py if absent).
  out/sample150_free.tsv  150 own-line free-text comment lines (kind == free: not FUNCTION/PROTOTYPE/NAME/NAMES/HEADER/
                          Partial/!FAKE/Stands in for/best/need/src/empty), drawn with random.Random(20261220).sample
                          from the population sorted by (file, line); rows in draw order
  out/swamp_decal_to_world_free.tsv  every own-line free-text comment line in src/Libs/Swamp/Xbox/Official_Release
                          files whose name sorts (case-sensitive) from Decal* to SwampWorld*, by (file, line)
Columns: file:line, loc (nm/matched/other), cont_of (the record line kind it continues, or empty), full line text."""
import csv
import random
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import common  # noqa: E402

SEED = 20261220
SW = "src/Libs/Swamp/Xbox/Official_Release/"


def main():
    src = common.OUT / "comment_lines.csv"
    if not src.is_file():
        sys.exit(f"{src} missing: run PY {HERE / 'census.py'} first")
    pop = []
    with open(src, encoding="utf-8") as f:
        for r in csv.DictReader(f):
            if r["pos"] == "own" and r["kind"] == "free":
                pop.append((r["file"], int(r["line"]), r["loc"], r["cont_of"]))
    pop.sort()
    cache = {}

    def text(fl, ln):
        if fl not in cache:
            cache[fl] = (common.REPO / fl).read_text(encoding="utf-8", errors="replace").splitlines()
        return cache[fl][ln - 1].strip()

    def write(name, rows):
        with open(common.OUT / name, "w", newline="", encoding="utf-8") as f:
            w = csv.writer(f, delimiter="\t")
            w.writerow(["where", "loc", "cont_of", "text"])
            for fl, ln, loc, cont in rows:
                w.writerow([f"{fl}:{ln}", loc, cont, text(fl, ln)])

    rng = random.Random(SEED)
    samp = rng.sample(pop, 150)
    write("sample150_free.tsv", samp)

    def in_range(fl):
        if not fl.startswith(SW) or "/" in fl[len(SW):]:
            return False
        b = fl[len(SW):]
        return "Decal" <= b and (b < "SwampWorld" or b.startswith("SwampWorld"))
    sw = [p for p in pop if in_range(p[0])]
    write("swamp_decal_to_world_free.tsv", sw)
    files = sorted({p[0] for p in sw})
    print(f"population {len(pop)}; sample 150 (seed {SEED}); Decal..SwampWorld: {len(sw)} lines in {len(files)} files")
    for loc in ("nm", "matched", "other"):
        print(f"  sample loc {loc}: {sum(1 for s in samp if s[2] == loc)}; swamp loc {loc}: {sum(1 for s in sw if s[2] == loc)}")
    print(f"  sample continuations: {sum(1 for s in samp if s[3])}; swamp continuations: {sum(1 for s in sw if s[3])}")


if __name__ == "__main__":
    main()
