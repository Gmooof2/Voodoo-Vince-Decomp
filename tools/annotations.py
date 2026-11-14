"""annotations (2.2 T2): check the D77 annotation lines in src against config/matched_set.toml.

CLI: annotations.py --check [--src DIR (default src)]
Grammar (docs/matching/CONVENTIONS.md §1): `// FUNCTION: USA 0x%08X` (optional trailing ` FOLDED`), then optional
`// PROTOTYPE: PREVIEW 0x%08X identical|near-identical|ambiguous`, then `// NAME: <source>`.
Checks: every matched_set [[function]] row has one FUNCTION line with its va in its unit's source, or more than one if
every such line is FOLDED (4.1 T4, CONVENTIONS.md:34-38; was: exactly one)
(build.unit_path, matched case-insensitively under DIR); every `// FUNCTION:` line in a .c/.cpp/.h/.hpp under DIR has
the form above and is followed by the optional PROTOTYPE line and the NAME line; a VA with more than one FUNCTION line
in a file, row or no row, passes only if every line is FOLDED (4.1 T4). Each failure is printed `FAIL <file>:<line>:
<why>`. VA order is advisory (4.1 T4; was: a failure): a line whose VA does not ascend (equal is ascending only when
both lines are FOLDED) prints `ORDER <file>:<line>: FUNCTION 0x.. not ascending after 0x..`, counted on the summary
line, never affecting the exit.
NAMES (6.2 T6, readability_standard.md §1.2): a file-head `// NAMES: <source>` line (line 1, or line 2 under a line-1
`// HEADER:`) lifts the NAME-line requirement for every FUNCTION line in the file (a NAME line under it still passes);
a second NAMES line, or one not at the head or malformed, fails `FAIL <file>:<line>: NAMES line ...`.
Header lines (6.2 T6, §1.6; was: a .h/.hpp FUNCTION line never counted for a row): a FUNCTION line in a .h/.hpp counts
for the row with its VA when the row's unit source includes the header (transitive quoted `#include "..."`, each
resolved against the including file's dir, then the src root); it fails when no row has its VA or no such unit
includes it.
Library: check(src, list_path) -> (fails, nrows, nfiles, orders); fails and orders are lists of those lines.
Exit: 0 no failure (order lines allowed); 1 any failure; 2 refusal (missing src dir, unreadable matched set, row whose unit is not in units.toml).
"""
import argparse
import posixpath  # 6.2 T6
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build  # noqa: E402
import matched_set  # noqa: E402

REPO = Path(__file__).resolve().parent.parent
MATCHED = REPO / "config" / "matched_set.toml"
EXTS = (".c", ".cpp", ".h", ".hpp")
FUNC = re.compile(r"^\s*// FUNCTION: USA 0x([0-9A-F]{8})( FOLDED)?\s*$")
PROTO = re.compile(r"^\s*// PROTOTYPE: PREVIEW 0x[0-9A-F]{8} (identical|near-identical|ambiguous)\s*$")
NAME = re.compile(r"^\s*// NAME: \S")
NAMES = re.compile(r"^// NAMES: \S+\s*$")  # 6.2 T6
NAMES_ANY = re.compile(r"^\s*// NAMES:")  # 6.2 T6: any NAMES line, well-formed or not
INCLUDE = re.compile(r'^\s*#\s*include\s+"([^"]+)"')  # 6.2 T6
HDR_EXTS = (".h", ".hpp")  # 6.2 T6


def scan(path, rel, fails, orders):
    """-> [(va, line no, folded)] of the file's FUNCTION lines; grammar failures appended to `fails`, order lines to
    `orders` (4.1 T4: order is advisory; was: order failures in `fails`)."""
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    got, prev = [], None
    head = 1 if lines and lines[0].startswith("// HEADER:") else 0  # 6.2 T6: the NAMES line's place
    names = False  # 6.2 T6
    for i, line in enumerate(lines):  # 6.2 T6: NAMES lines
        if not NAMES_ANY.match(line):
            continue
        if names:
            fails.append(f"FAIL {rel}:{i + 1}: NAMES line duplicate (one per file)")
        elif i != head:
            fails.append(f"FAIL {rel}:{i + 1}: NAMES line not at the file head (line 1, or 2 under `// HEADER:`)")
        elif not NAMES.match(line):
            fails.append(f"FAIL {rel}:{i + 1}: NAMES line malformed (need `// NAMES: <source>`)")
        else:
            names = True
    for i, line in enumerate(lines):
        if "// FUNCTION:" not in line:
            continue
        m = FUNC.match(line)
        if not m:
            fails.append(f"FAIL {rel}:{i + 1}: malformed FUNCTION line")
            continue
        va, folded = int(m.group(1), 16), bool(m.group(2))
        j = i + 1
        if j < len(lines) and PROTO.match(lines[j]):
            j += 1
        if not names and not (j < len(lines) and NAME.match(lines[j])):  # 6.2 T6: NAMES lifts it; was: always
            fails.append(f"FAIL {rel}:{j + 1}: FUNCTION 0x{va:08X} not followed by [PROTOTYPE line then] NAME line")
        if prev is not None and (va < prev[0] or (va == prev[0] and not (folded and prev[1]))):
            orders.append(f"ORDER {rel}:{i + 1}: FUNCTION 0x{va:08X} not ascending after 0x{prev[0]:08X}")
        prev = (va, folded)
        got.append((va, i + 1, folded))
    return got


def includes(src, rel):
    """6.2 T6: lowercased posix rel paths (under src) of the transitive quoted includes of src/rel; each `#include "x"`
    resolved against the including file's dir first, then against src."""
    seen, todo = set(), [rel]
    while todo:
        cur = todo.pop()
        try:
            text = (src / cur).read_text(encoding="utf-8", errors="replace")
        except OSError:
            continue
        for line in text.splitlines():
            m = INCLUDE.match(line)
            if not m:
                continue
            inc = m.group(1).replace("\\", "/")
            for cand in (posixpath.normpath(posixpath.join(posixpath.dirname(cur), inc)), posixpath.normpath(inc)):
                if not cand.startswith("../") and (src / cand).is_file():
                    if cand.lower() not in seen:
                        seen.add(cand.lower())
                        todo.append(cand)
                    break
    return seen


def check(src, list_path=MATCHED):  # 4.1 T4: list_path for a scratch list; was: always MATCHED
    src = Path(src).resolve()
    if not src.is_dir():
        raise matched_set.Refuse(f"missing src dir {src}")
    rows = [e for e in matched_set.load(list_path) if e["kind"] == "function"]
    units = {u.get("name"): u for u in matched_set._units()}
    files = sorted((p for p in src.rglob("*") if p.is_file() and p.suffix.lower() in EXTS),
                   key=lambda p: p.relative_to(src).as_posix())
    fails, orders, found, rowed = [], [], {}, set()
    for p in files:
        rel = p.relative_to(src).as_posix()
        found[rel.lower()] = (rel, scan(p, rel, fails, orders))
    hdr = {}  # 6.2 T6: va -> [(header key, line no, folded)] of .h/.hpp FUNCTION lines
    for key, (name, vas) in found.items():
        if key.endswith(HDR_EXTS):
            for va, ln, folded in vas:
                hdr.setdefault(va, []).append((key, ln, folded))
    inc_of, hdr_ok, row_vas = {}, set(), set()  # 6.2 T6: unit -> includes; (header key, va) counted; VAs with a row
    for r in rows:
        u = units.get(r["unit"])
        if u is None:
            raise matched_set.Refuse(f"{r['symbol']}: unit {r['unit']} not in {build.UNITS}")
        rel = build.unit_path(u)
        if rel is None or rel not in found:
            fails.append(f"FAIL {r['symbol']}: no source {rel} for unit {r['unit']} under {src}")
            continue
        name, vas = found[rel]
        rowed.add((rel, r["va"]))
        row_vas.add(r["va"])  # 6.2 T6
        at = [folded for va, _ln, folded in vas if va == r["va"]]
        if r["va"] in hdr:  # 6.2 T6: header lines the unit includes count too; was: the unit's lines only
            if rel not in inc_of:
                inc_of[rel] = includes(src, name)
            for key, _ln, folded in hdr[r["va"]]:
                if key in inc_of[rel]:
                    at.append(folded)
                    hdr_ok.add((key, r["va"]))
                    rowed.add((key, r["va"]))
        n = len(at)
        if n != 1 and not (n > 1 and all(at)):  # 4.1 T4: all FOLDED is legal; was: n != 1
            fails.append(f"FAIL {name}: {n} `// FUNCTION: USA 0x{r['va']:08X}` lines for {r['symbol']} (need 1, or every"
                         f" line FOLDED)")
    for va, at in sorted(hdr.items()):  # 6.2 T6: a header line must count for a row
        for key, ln, _folded in at:
            if va not in row_vas:
                fails.append(f"FAIL {found[key][0]}:{ln}: header FUNCTION 0x{va:08X} has no matched row")
            elif (key, va) not in hdr_ok:
                fails.append(f"FAIL {found[key][0]}:{ln}: header FUNCTION 0x{va:08X}: its row's unit source does not"
                             f" include this header")
    for rel, (name, vas) in found.items():  # 4.1 T4: a duplicate with no row here; was: seen only by the order rule
        dup = {}
        for va, ln, folded in vas:
            dup.setdefault(va, []).append((ln, folded))
        for va, at in dup.items():
            if len(at) > 1 and (rel, va) not in rowed and not all(f for _ln, f in at):
                fails.append(f"FAIL {name}:{at[1][0]}: {len(at)} `// FUNCTION: USA 0x{va:08X}` lines, no row here (need 1,"
                             f" or every line FOLDED)")
    return fails, len(rows), len(files), orders  # 4.1 T4: orders; was: order lines inside fails


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--check", action="store_true", required=True)
    ap.add_argument("--src", default=str(REPO / "src"))
    a = ap.parse_args(argv)
    try:
        fails, nrows, nfiles, orders = check(a.src)
    except matched_set.Refuse as e:
        print(f"annotations: REFUSED {e}", file=sys.stderr)
        return 2
    for f in orders + fails:
        print(f)
    print(f"annotations: {'FAIL' if fails else 'PASS'} {len(fails)} failure(s); {len(orders)} order line(s); "
          f"{nrows} matched row(s), {nfiles} source file(s)")
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
