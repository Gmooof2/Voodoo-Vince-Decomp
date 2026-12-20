"""Shared helpers: repo paths, src file list, matched-set VAs, matched-function extents.

Output dir: every script importing this module accepts `--out-dir DIR` (taken out of sys.argv here, before the script
reads its own arguments); default `.run/<phase>/src_baseline/` of the open plan. Outputs go to <DIR>/out/, the PDB
cache to <DIR>/pdb/, the src copy to <DIR>/srccopy/. Nothing is written beside these scripts (filed 9.4 under
docs/evidence/gen9/src_baseline_9.4/; the committed out/ files sit flat beside them)."""
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
# the repo root: the first parent holding tools/run.sh and src/ (was HERE.parents[2] in .run/9.4/src_baseline/)
REPO = next(p for p in HERE.parents if (p / "tools" / "run.sh").is_file() and (p / "src").is_dir())
SRC = REPO / "src"
EXTS = {".c", ".cpp", ".h"}


def _phase_run_dir():
    """.run/<phase> for the open plan's `# Phase <id>` heading (as tools/delink._phase_run_dir), else None."""
    plan = REPO / "phase-ends" / "current" / "PHASE_PLAN.md"
    if plan.is_file():
        for line in plan.read_text(encoding="utf-8").splitlines():
            m = re.match(r"# Phase (\S+)", line)
            if m:
                return REPO / ".run" / m.group(1)
    return None


def _out_dir():
    """`--out-dir DIR` from sys.argv (removed there), else .run/<phase>/src_baseline/; stops without an open plan."""
    if "--out-dir" in sys.argv:
        i = sys.argv.index("--out-dir")
        if i + 1 >= len(sys.argv):
            sys.exit("--out-dir needs a directory")
        d = Path(sys.argv[i + 1]).resolve()
        del sys.argv[i:i + 2]
        return d
    if PHASE_RUN is None:
        sys.exit("no open phase plan (phase-ends/current/PHASE_PLAN.md `# Phase <id>`): pass --out-dir DIR")
    return PHASE_RUN / "src_baseline"


PHASE_RUN = _phase_run_dir()
BASE = _out_dir()
OUT = BASE / "out"  # was HERE / "out"


def need(path, cmd):
    """Stop when an input another script writes is missing, naming the command that rebuilds it."""
    if not Path(path).is_file():
        sys.exit(f"{path} missing: rebuild it with `PY {HERE.relative_to(REPO).as_posix()}/{cmd}`"
                 f" (same --out-dir)")

FUNC_RE = re.compile(r"^\s*FUNCTION:\s*USA\s+0x([0-9A-Fa-f]{8})\b")
VA_RE = re.compile(r"^va\s*=\s*0x([0-9A-Fa-f]+)\s*$")


def src_files(root=SRC):
    """Every .c/.cpp/.h under root, stable sort by posix relative path."""
    fs = [p for p in root.rglob("*") if p.is_file() and p.suffix.lower() in EXTS]
    return sorted(fs, key=lambda p: p.relative_to(root).as_posix())


def rel(p):
    return p.relative_to(REPO).as_posix()


def matched_vas(toml=REPO / "config" / "matched_set.toml"):
    """VAs of every [[function]] row (the project's matched set, config/matched_set.toml; [[emitter]] rows skipped)."""
    vas, sect = set(), None
    for line in toml.read_text(encoding="utf-8").splitlines():
        s = line.strip()
        if s.startswith("[["):
            sect = s
            continue
        if sect == "[[function]]":
            m = VA_RE.match(s)
            if m:
                vas.add(int(m.group(1), 16))
    if not vas:
        sys.exit("matched_set.toml: no [[function]] va rows read")
    return vas


def _code_events(lines, j):
    """Yield (line_index, char) for code chars from line index j on, preprocessor lines skipped."""
    for k in range(j, len(lines)):
        L = lines[k]
        if L.pp:
            continue
        for ch in L.code:
            yield k, ch


def func_extent(lines, i):
    """Extent (first, last) line indexes (0-based) of the function annotated by the FUNCTION line at index i:
    first = top of the contiguous own-line // run directly above (no blank line between), last = the line closing
    the first top-level { ... } after the annotation (or the ; ending a declaration, whichever comes first)."""
    first = i
    while first - 1 >= 0 and lines[first - 1].own:
        first -= 1
    paren, depth, opened = 0, 0, False
    last = len(lines) - 1
    for k, ch in _code_events(lines, i + 1):
        if not opened:
            if ch == "(":
                paren += 1
            elif ch == ")":
                paren -= 1
            elif ch == ";" and paren == 0:
                last = k
                break
            elif ch == "{" and paren == 0:
                opened, depth = True, 1
        else:
            if ch == "{":
                depth += 1
            elif ch == "}":
                depth -= 1
                if depth == 0:
                    last = k
                    break
    return first, last


def attached_mask(lines, vas):
    """-> (mask list[bool] per line index, n_matched_func_lines): True where the line is in or directly above a
    function whose FUNCTION line VA is a matched-set row and whose FUNCTION line is outside a draft region."""
    mask = [False] * len(lines)
    n = 0
    for i, L in enumerate(lines):
        if not L.own:
            continue
        m = FUNC_RE.match(L.ctext)
        if not m or L.nm or int(m.group(1), 16) not in vas:
            continue
        n += 1
        a, b = func_extent(lines, i)
        for k in range(a, b + 1):
            mask[k] = True
    return mask, n


def loc_of(L, mask, idx):
    if L.nm:
        return "nm"
    if mask[idx]:
        return "matched"
    return "other"
