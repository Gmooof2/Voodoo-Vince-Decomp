"""Item 1: pattern census over src/ (read-only). Usage: PY census.py [--root DIR] [--out DIR]

Writes <out>/per_file.csv (one row per file, stable sort by path), <out>/totals.json, <out>/comment_lines.csv
(every // comment line: file, line, own/trail, kind, loc, pattern flags, text), <out>/helpers.csv,
<out>/classdefs.csv. Regexes are the module constants below (REPORT.md quotes them).
loc: nm = inside a NON_MATCHING draft region (lex.py), matched = in or directly above a matched-set function
(common.attached_mask), other = everything else.
"""
import argparse
import csv
import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common  # noqa: E402
from lex import lex  # noqa: E402

# ---- comment-text patterns (applied to the text after //) ----
P = {
    "id_task": re.compile(r"\bT\d{1,2}(?:\.\d+)?(?:\.[cb]\d+)?\b"),
    "id_cookbook": re.compile(r"\bC\d{4}\b"),
    "id_rule": re.compile(r"\b(?:D|M|K|CK|X|G|H)\d{1,3}\b"),
    "id_research": re.compile(r"\bR\d+(?:\.\d+)*-\d{3}\b|\bR\d{3,4}\b"),
    "id_record": re.compile(r"\bV\d+(?:\.\d+)+-[A-Za-z0-9]+\b"),
    "hash": re.compile(r"(?<![0-9A-Za-z_.@])(?<!0x)(?=[0-9a-f]*[a-f])(?=[0-9a-f]*[0-9])[0-9a-f]{7,40}(?![0-9A-Za-z_])"),
    "model": re.compile(r"(?i)\b(?:fable|opus|sonnet|claude|gpt|astra|gemini)\b"),
    "count": re.compile(r"(?i)\b\d+\s*(?:probes?|runs?|attempts?|att|trials?|tries|reorderings?|variants?)\b"
                        r"|\b(?:probes?|attempts?|runs?|trials?)\s*[:=]?\s*\d+\b(?![.\d])"),
    "tool": re.compile(r"\b(?:match_one|objdiff)\b"),
}
ID_KEYS = ["id_task", "id_cookbook", "id_rule", "id_research", "id_record"]
PAT_KEYS = ID_KEYS + ["any_id", "hash", "model", "count", "tool"]

# ---- own-line comment kinds (first match wins, on the text after //) ----
KINDS = [
    ("FUNCTION", re.compile(r"^\s*FUNCTION:")),
    ("PROTOTYPE", re.compile(r"^\s*PROTOTYPE:")),
    ("NAMES", re.compile(r"^\s*NAMES:")),
    ("NAME", re.compile(r"^\s*NAME:")),
    ("HEADER", re.compile(r"^\s*HEADER:")),
    ("Partial", re.compile(r"^\s*Partial:")),
    ("fake", re.compile(r"!FAKE:")),
    ("stands", re.compile(r"^\s*Stands in for:")),
    ("best", re.compile(r"^\s*best:")),
    ("need", re.compile(r"^\s*need:")),
    ("src", re.compile(r"^\s*src\b")),
    ("empty", re.compile(r"^\s*$")),
]
RECORD_KINDS = {"fake", "stands", "best", "need"}
TRAIL_KINDS = [
    ("NAME", re.compile(r"^\s*NAME:")),
    ("fake", re.compile(r"!FAKE:")),
    ("offset", re.compile(r"^\s*0x[0-9A-Fa-f]+\b")),
    ("vtable", re.compile(r"^\s*vtable\s*\+")),
]

# ---- marker patterns ----
R_NOBA = re.compile(r"no before/after recorded")
R_HAND = re.compile(r"(?i)\bhand[ -]form\b|\bhand[ -]inlined?\b")
R_BEST100 = re.compile(r"objdiff\s+100(?:\.0+)?(?![\d.])|match_one\s+100(?:\.0+)?(?![\d.])")
R_BYTESOK = re.compile(r"bytes\s+(?:match|PASS)\b")
R_NAME_PDB = re.compile(r"\bNAME:\s*proto-pdb\b")
R_INC = re.compile(r'^\s*#\s*include\s*([<"])([^>"]+)[>"]')
R_PAD = re.compile(r"\b(?:_pad\w*|pad[0-9A-Fa-f_]+|unknown\w*|_unk\w*)\s*(?:\[|;|:)")
R_FIELD = re.compile(r"\bfield_[0-9A-Fa-f]+\s*(?:\[|;|:)")
R_NSSTD = re.compile(r"^\s*namespace\s+std\s*\{")
R_IF0 = re.compile(r"^\s*#\s*if\s+0\b")
# static/inline helper definition: a code line starting with one or two of the storage/inline keywords (optionally
# after `template <...>`), a declarator ending in an identifier and `(`, and the first `{` or `;` after the balanced
# parameter list (looked up to 6 lines on) is `{`.
R_HELPER = re.compile(r"^\s*(?:template\s*<[^<>]*>\s*)?(?:static|inline|__inline|__forceinline)\b"
                      r"(?:\s+(?:static|inline|__inline))?\s+[^;=(){}]*?([A-Za-z_~][\w]*)\s*\(")
R_CLASSDEF = re.compile(r"^(?:typedef\s+)?(class|struct)\s+([A-Za-z_]\w*)\b")


def kind_own(ctext):
    for k, r in KINDS:
        if r.search(ctext):
            return k
    return "free"


def kind_trail(ctext):
    for k, r in TRAIL_KINDS:
        if r.search(ctext):
            return k
    return "trail_free"


def _first_brace_or_semi(lines, i, col_from, look=6):
    """After the balanced (...) starting at or after col_from on line i: '{' or ';' whichever comes first, or ''."""
    depth, started = 0, False
    for k in range(i, min(len(lines), i + look)):
        code = lines[k].code if k > i else lines[k].code[col_from:]
        if lines[k].pp and k > i:
            continue
        for ch in code:
            if ch == "(":
                depth += 1
                started = True
            elif ch == ")":
                depth -= 1
            elif depth == 0 and started and ch in "{;=":
                return "{" if ch == "{" else ";"
            elif depth == 0 and not started and ch in "{;":
                return ch
    return ""


def _classdef(lines, i):
    """True when the column-0 class/struct head at line i opens a body ({ before ;) within 4 lines."""
    for k in range(i, min(len(lines), i + 4)):
        code = lines[k].code if k > i else lines[k].code
        for ch in code:
            if ch == "{":
                return True
            if ch == ";":
                return False
    return False


def scan_file(path, vas):
    lines = lex(path)
    mask, nfun = common.attached_mask(lines, vas)
    r = common.rel(path)
    c = Counter()
    crows, hrows, drows = [], [], []
    c["lines"] = len(lines)
    c["matched_funcs"] = nfun
    prev_rec = False  # previous line is an own-line record comment (fake/stands/best/need) or a continuation of one
    prev_kind = ""
    ns_std_depth = []
    for idx, L in enumerate(lines):
        loc = common.loc_of(L, mask, idx)
        code = L.code
        # preprocessor
        if L.pp == "ifdef" and re.match(r"^\s*#\s*ifdef\s+NON_MATCHING\b", code):
            c["ifdef_nm"] += 1
        if L.pp == "ifndef" and re.match(r"^\s*#\s*ifndef\s+NON_MATCHING\b", code):
            c["ifndef_nm"] += 1
        if L.else_in_nm and L.pp == "else":
            c["else_in_nm"] += 1
        if L.else_in_nm and L.pp == "elif":
            c["elif_in_nm"] += 1
        if R_IF0.match(code):
            c["if0"] += 1
        m = R_INC.match(L.raw) if L.pp == "include" else None
        if m:
            tgt = m.group(2)
            if m.group(1) == "<":
                c["inc_angle"] += 1
                base = tgt.strip()
                if base in ("string", "map", "list"):
                    c["inc_" + base] += 1
                    c["inc_real_slm"] += 1
            elif tgt.startswith("../") or tgt.startswith("./"):
                c["inc_relative"] += 1
            elif "/" in tgt:
                c["inc_srcroot"] += 1
            else:
                c["inc_bare"] += 1
        if not L.pp:
            if R_NSSTD.match(code):
                c["ns_std"] += 1
            c["pad_decl"] += len(R_PAD.findall(code)) and 1
            c["field_decl"] += len(R_FIELD.findall(code)) and 1
            mh = R_HELPER.match(code)
            if mh and _first_brace_or_semi(lines, idx, mh.start(1)) == "{":
                c["helper_def"] += 1
                col0 = not code[:1].isspace()
                c["helper_def_col0"] += col0
                hrows.append([r, L.no, mh.group(1), int(col0), loc, L.raw.strip()[:200]])
            mc = R_CLASSDEF.match(code)
            if mc and _classdef(lines, idx):
                c["classdef_col0"] += 1
                drows.append([r, L.no, mc.group(1), mc.group(2)])
        # comments
        if L.in_block:
            c["blockcomment_lines"] += 1
        if L.has_lc:
            ct = L.ctext
            if L.own:
                k = kind_own(ct)
                cont = ""
                if k == "free" and prev_rec:
                    cont = prev_kind
                c["own_" + k] += 1
                c[f"own_{k}_{loc}"] += 1
                c["own_comment"] += 1
                if k == "free":
                    if cont:
                        c["own_free_cont"] += 1
                if k in RECORD_KINDS:
                    prev_rec, prev_kind = True, k
                elif k == "free" and prev_rec:
                    pass
                else:
                    prev_rec, prev_kind = False, ""
            else:
                k = kind_trail(ct)
                cont = ""
                c["trail_comment"] += 1
                c["trail_" + k] += 1
                c[f"trail_{k}_{loc}"] += 1
                prev_rec, prev_kind = False, ""
            flags = {}
            for key in ID_KEYS:
                flags[key] = 1 if P[key].search(ct) else 0
            flags["any_id"] = 1 if any(flags[k2] for k2 in ID_KEYS) else 0
            for key in ("hash", "model", "count", "tool"):
                flags[key] = 1 if P[key].search(ct) else 0
            for key in PAT_KEYS:
                if flags[key]:
                    c[f"pat_{key}"] += 1
                    c[f"pat_{key}_{loc}"] += 1
            if "!FAKE:" in ct:
                c["fake_own" if L.own else "fake_trail"] += 1
                c["fake_" + loc] += 1
                if R_HAND.search(ct):
                    c["fake_handform"] += 1
                    c["fake_handform_" + loc] += 1
                    nxt = lines[idx + 1] if idx + 1 < len(lines) else None
                    if not (nxt and nxt.own and re.match(r"^\s*Stands in for:", nxt.ctext)):
                        c["fake_handform_no_stands"] += 1
            if R_NOBA.search(ct):
                c["no_before_after"] += 1
                c["no_before_after_" + loc] += 1
            if L.own and k == "stands":
                pv = lines[idx - 1] if idx else None
                if not (pv and "!FAKE:" in pv.ctext):
                    c["stands_not_after_fake"] += 1
            if L.own and k == "best":
                b100, bok = bool(R_BEST100.search(ct)), bool(R_BYTESOK.search(ct))
                c["best_obj100"] += b100
                c["best_bytesok"] += bok
                c["best_claim"] += (b100 or bok)
                c["best_claim_" + loc] += (b100 or bok)
            if R_NAME_PDB.search(ct):
                c["name_pdb_own" if L.own else "name_pdb_trail"] += 1
            if L.own and k == "NAMES":
                c["names_line"] += 1
            crows.append([r, L.no, "own" if L.own else "trail", k, cont, loc]
                         + [flags[k2] for k2 in PAT_KEYS] + [ct.strip()[:300]])
        elif not L.own:
            if code.strip():
                prev_rec, prev_kind = False, ""
            elif not L.raw.strip():
                prev_rec, prev_kind = False, ""
    c["names_file"] = 1 if c["names_line"] else 0
    return c, crows, hrows, drows


COLS = None


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--root", default=str(common.SRC))
    ap.add_argument("--out", default=str(common.OUT))
    a = ap.parse_args(argv)
    root, out = Path(a.root), Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    vas = common.matched_vas()
    files = common.src_files(root)
    per, allc = [], Counter()
    crows, hrows, drows = [], [], []
    for n, p in enumerate(files, 1):
        c, cr, hr, dr = scan_file(p, vas)
        per.append((common.rel(p), c))
        allc.update(c)
        crows += cr
        hrows += hr
        drows += dr
    keys = sorted(allc)
    with open(out / "per_file.csv", "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["file"] + keys)
        for r, c in per:
            w.writerow([r] + [c.get(k, 0) for k in keys])
    with open(out / "comment_lines.csv", "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["file", "line", "pos", "kind", "cont_of", "loc"] + PAT_KEYS + ["text"])
        w.writerows(crows)
    with open(out / "helpers.csv", "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["file", "line", "name", "col0", "loc", "text"])
        w.writerows(hrows)
    with open(out / "classdefs.csv", "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["file", "line", "kw", "name"])
        w.writerows(drows)
    names = defaultdict(set)
    for r, ln, kw, nm in drows:
        names[nm].add(r)
    copies = Counter(len(v) for v in names.values())
    tot = dict(sorted(allc.items()))
    tot["files"] = len(files)
    tot["classdef_distinct_names"] = len(names)
    tot["classdef_names_in_gt1_files"] = sum(1 for v in names.values() if len(v) > 1)
    tot["classdef_files_per_name_hist"] = {str(k): v for k, v in sorted(copies.items())}
    tot["classdef_top"] = [[nm, len(v)] for nm, v in sorted(names.items(), key=lambda kv: (-len(kv[1]), kv[0]))[:25]]
    (out / "totals.json").write_text(json.dumps(tot, indent=1), encoding="utf-8")
    print(f"census: {len(files)} files, {len(crows)} comment lines, {allc['classdef_col0']} class defs -> {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
