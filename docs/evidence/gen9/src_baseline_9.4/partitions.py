"""Cross-check against the earlier src_audit_Q* reports: recompute their partitions (globs as each report states
them, case-sensitive) from out/per_file.csv and compare the comparable K counts. Writes out/partitions.csv and
prints one line per partition. Reported values are copied from each report's totals line (None = not reported or
not reliably mapped by that report)."""
import csv
import re
import sys
from fnmatch import fnmatchcase
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import common  # noqa: E402

CORE = "src/Apps/Vince/core/"
SC = "src/Apps/Vince/scripts/"
SW = "src/Libs/Swamp/Xbox/Official_Release/"


def direct(folder, *globs):
    return lambda f: f.startswith(folder) and "/" not in f[len(folder):] and any(
        fnmatchcase(f[len(folder):], g) for g in globs)


def under(*folders):
    return lambda f: any(f.startswith(d) for d in folders)


PARTS = [
    ("Q01", direct(CORE, "[A-Ga-g]*")),
    ("Q02", lambda f: direct(CORE, "*")(f) and not direct(CORE, "[A-Ga-g]*", "P[j-z]*", "[Q-Zq-z]*")(f)),
    ("Q03", direct(CORE, "P[j-z]*", "[Q-Zq-z]*")),
    ("Q04", under(SC + "Bayou/", SC + "ManorHouse/")),
    ("Q05", under(SC + "Carnival/")),
    ("Q06", under(SC + "Crypt_city/")),
    ("Q07", under(SC + "Sewers/", SC + "voodooShop/")),
    ("Q08", direct(SC + "french_quarter/", "[A-Ma-m]*")),
    ("Q09", direct(SC + "french_quarter/", "[N-Zn-z]*")),
    ("Q10", direct(SW, "[A-Ra-r]*", "Swamp[A-Ka-k]*", "Swamp.*")),
    ("Q11", direct(SW, "Swamp[L-Zl-z]*", "S[a-vx-z]*", "Sw[b-z]*", "[T-Zt-z]*")),
    ("Q12", under("src/Libs/BeepLib/Xbox/", "src/Libs/FireFlyLib/Xbox/")),
    ("Q13", under("src/Libs/SwampShared/")),
    ("Q14", under("src/include/", "src/Libs/LocString/", "src/Libs/Swamp/include/", "src/Libs/BeepLib/include/")),
    ("Q15", direct("src/Apps/Vince/", "init.cpp", "SwampD3D.cpp")),
    ("Q16", direct(SW, "swamp*")),
]
K = ["files", "lines", "K01", "K02", "K04", "K05", "K07", "K09", "K13"]
REP = {  # files, lines, K01, K02, K04, K05, K07, K09, K13 as each report states them
    "Q01": [30, 11159, 266, 22, 127, 74, 254, 24, 88],
    "Q02": [None] * 9,
    "Q03": [30, 14661, 479, 56, 285, 123, 362, 0, 187],
    "Q04": [24, 13011, 440, 34, 2, 109, 361, 21, 142],
    "Q05": [20, 11255, 374, 28, 208, 72, 259, 17, 89],
    "Q06": [17, 11544, 368, 20, 226, 94, 255, 21, 116],
    "Q07": [13, 9148, 335, 22, 179, 71, 211, 13, 80],
    "Q08": [20, 11693, 343, 23, 232, 91, 287, 16, 98],
    "Q09": [18, 8213, 249, 12, 144, 46, 222, 12, 73],
    "Q10": [19, 10643, 337, 21, 228, 161, 141, 22, 174],
    "Q11": [17, 14989, None, None, None, None, None, None, None],
    "Q12": [23, 8777, None, None, None, None, None, None, 89],
    "Q13": [14, 3699, 105, 22, 80, 51, 7, 4, 38],
    "Q14": [19, 646, 5, 0, 1, 0, 37, 0, 10],
    "Q15": [2, None, 48, 4, 13, 14, 9, 2, 15],
    "Q16": [3, 964, 11, 4, 25, 6, 16, 3, 9],
}
R_FIELD_ANY = re.compile(r"field_[0-9A-Fa-f]")


def main():
    rows = {}
    common.need(common.OUT / "per_file.csv", "census.py")
    with open(common.OUT / "per_file.csv", encoding="utf-8") as f:
        for r in csv.DictReader(f):
            rows[r["file"]] = {k: int(v) for k, v in r.items() if k != "file"}
    k07 = {}
    for p in common.src_files():
        k07[common.rel(p)] = sum(1 for ln in p.read_text(encoding="utf-8", errors="replace").splitlines()
                                 if R_FIELD_ANY.search(ln))
    out, covered = [], set()
    for q, sel in PARTS:
        fs = [f for f in rows if sel(f)]
        covered |= set(fs)
        g = lambda k: sum(rows[f].get(k, 0) for f in fs)  # noqa: E731
        mine = [len(fs), g("lines"), g("own_FUNCTION"), g("ifdef_nm"), g("fake_own") + g("fake_trail"),
                g("pat_any_id"), sum(k07[f] for f in fs), g("ns_std"), g("own_free")]
        rep = REP[q]
        diffs = [f"{k} {m} vs {r}" for k, m, r in zip(K, mine, rep) if r is not None and m != r]
        out.append([q] + mine + [";".join(diffs)])
        print(f"{q}: mine {dict(zip(K, mine))}")
        print(f"     diffs: {'; '.join(diffs) if diffs else 'none'}")
    rest = sorted(set(rows) - covered)
    print(f"files in no partition: {len(rest)} {rest[:12]}")
    with open(common.OUT / "partitions.csv", "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["part"] + K + ["diffs_vs_report"])
        w.writerows(out)


if __name__ == "__main__":
    main()
