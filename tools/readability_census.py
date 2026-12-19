"""does: lists every free-text comment with citation status and counts `!FAKE` by label class, raw casts by form and placeholders
existing: provenance_lint `--casts` covers only PDB-typed casts and resolves `// src` only
delta: the list, the counts, and the classes

readability_census (3.6 T5). CLI: readability_census.py [--src DIR | --rev REV] [--label NAME] [--out P] [--self-test]
Library: census(src, pdb, xbe, matched) -> dict (raises provenance_lint.Refuse); form_counts(src) -> dict (no PDB, no
compile; progress.py imports it); extract_src(rev, dst) -> files written; lever_counts(src, matched) -> dict (6.5 T18:
the V6.5-F4 kind test; matched functions holding a lever, lever lines, scaffold lines; progress.py, public_walk.py).
6.2 T5: the ruled forms (docs/matching/readability_standard.md §1.1, §1.2, §1.5, §3, §6): NAMES/HEADER/Partial lines and
`Stands in for:` are annotations; class `params` (signature parameter names vs the PDB proc's); unit-file forms, `!FAKE`
levers and `field_` placeholders (form_counts). --rev REV: census of REV's src as committed blob bytes (cookbook/gen3/C0165), extracted
under .run/<phase>/ and removed after; config/ is read from the working tree. A run holds the shared gate marker (D139).
--label NAME --out P writes P: one section per label, delimited by `<!-- readability:NAME -->` /
`<!-- /readability:NAME -->`; a run replaces only its own section. P is `.run/<phase>/<file>` (a by-close census,
docs/evidence/gen8/readability_by_close.md) or docs/evidence/readability.md (tracked). No --label: counts on stdout,
nothing written. Refused (2): --label without --out, --out without --label (9.2.1 T7; --out was defaulted to the
tracked doc). A dirty `src` refuses a --label run unless --src is elsewhere.
Free text: a comment line (all annotations.EXTS files, trailing comments included) that holds a letter or digit and is
not wholly one annotation (ANNOTATION). Status: `cited`, `unresolved` or `uncited`, by the block of consecutive
comment-only lines. Raw casts: lint CAST with the lint's filters, on code with comments and strings masked.
--self-test copies src to .run/<phase>/readability_selftest/, plants, compares, prints `controls: N failed as expected of N`,
deletes the scratch; docs untouched.
D46, M20: prints and writes file:line, counts and our identifiers only; retail text is compared, never output; comment
text is never output.
Exit: 0 ok; 1 a control did not fail as expected; 2 refusal (unpinned input, matched set, dirty src, git, compile).
"""
import argparse
import hashlib
import os
import posixpath
import re
import shutil
import subprocess
import sys
import time
import tomllib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build  # noqa: E402
import provenance_lint as pl  # noqa: E402
import timing  # noqa: E402
import vv_inputs  # noqa: E402

REPO = Path(__file__).resolve().parent.parent
DOC = REPO / "docs" / "evidence" / "readability.md"
CAST_CENSUS = REPO / "docs" / "matching" / "cast_census.md"
RUN = REPO / ".run" / (build.phase_id() or "nophase")  # 6.2 T5: was the fixed 3.6 scratch folder
SCRATCH = RUN / "readability_selftest"
REV_SCRATCH = RUN / "readability_rev"
pl.LOCALS_SCRATCH = RUN / "readability_locals"  # the lint's compile scratch, under this phase

# Public zlib 1.1.x sources under src (each file's header states it). BeepZlib.cpp (Beep's own zcalloc/zcfree) and
# SwampLoader.cpp (a z_stream_s member) also hit a `zlib` grep and are first-party.
THIRD_PARTY = frozenset("Libs/BeepLib/Xbox/Official_Release/" + n for n in
                        ("adler32.c", "infblock.c", "infcodes.c", "inflate.c", "infutil.c"))

HEX = r"0[xX][0-9A-Fa-f]+"
UNIT_FORM = r"UNIT:\s+src/\S+\s+OBJ:\s+\S+\s+OPT:\s+[/-]\S*(?:\s+[/-]\S*)*"
NAME_SOURCES = r"(?:proto-pdb(?::default\.pdb)?|retail|xbsymdb|ghidra|proto-exe:default\.exe)"  # standard §1.2
# Whole comment. A prefix followed by prose is free text; `best:`, `!FAKE:` and `Stands in for:` are record lines whose
# text is their form; HEADER and Partial file lines carry text by design (standard §6). 6.2 T5: + NAMES, the sources,
# HEADER, Partial, Stands in for; the UNIT form stays (both forms counted, §5).
ANNOTATION = re.compile(rf"//\s*(?:{UNIT_FORM}"
                        rf"|FUNCTION:\s+\w+\s+{HEX}"
                        rf"|NAMES?:\s*{NAME_SOURCES}"
                        r"|HEADER:\s.*|Partial:\s.*"
                        rf"|PROTOTYPE:\s+PREVIEW\s+{HEX}(?:\s+(?:identical|near-identical|excluded))?"
                        r"|!FAKE:.*|best:.*|Stands in for:.*"
                        rf"|vtable\+{HEX}|{HEX})")
UNIT_LINE = re.compile(r"\s*//\s*UNIT:")  # match: any UNIT line, `OPT: unknown` included (3 at 6.2-BEFORE)
NAMES_LINE = re.compile(rf"\s*//\s*NAMES:\s*{NAME_SOURCES}\s*")  # fullmatch
INCLUDE_Q = re.compile(r'\s*#\s*include\s*"([^"]+)"')
FORM_KEYS = ("unit_files", "unit_line", "names_line", "ruled", "levers", "field")
NOT_LEVERS = ("retail-string-literal", "scaffold")  # standard §6: levers are the other label classes
PARAM_STATUSES = ("pdb", "neutral", "other", "unnamed", "noproc")
TYPE_WORDS = frozenset("void char short int long float double bool signed unsigned wchar_t __int8 __int16 __int32 "
                       "__int64 const volatile".split())
QUALIFIERS = frozenset("const volatile struct class enum union typename register".split())
FNPTR = re.compile(r"\(\s*(?:__\w+\s+)?[*&]+\s*([A-Za-z_]\w*)\s*\)")
SRC_ANY = re.compile(r"//\s*src(?:\s|$)")
TEXT = re.compile(r"[A-Za-z0-9]")
LABEL = re.compile(r"\s*//\s*!FAKE:\s*(.*)", re.S)
LABEL_CLASSES = (  # first match wins, on the label text after `!FAKE:`
    ("retail-string-literal", re.compile(r"^retail string literal\b")),
    ("scaffold", re.compile(r"^c1xx front end; scaffold (?:call|delete|address-of)\b")),
    ("explicit-instantiation", re.compile(r"^c1xx front end; explicit (?:member )?instantiations?\b")),
    ("forceinline", re.compile(r"^__forceinline\b")),
    ("register-local", re.compile(r"^(?:c2 register allocation; )?local;")),
    ("volatile-local", re.compile(r"^c1xx front end; volatile local\b")),
    ("pragma", re.compile(r"^c1xx front end; [^;]*\bpragma\b")),
    ("copy-ctor", re.compile(r"^front end \(implicit member emission\); user-declared copy ctor\b")),
    ("other", re.compile(r"")),
)
CAST_FORMS = ("deref-offset", "ptr-offset", "byte-index", "byte-ptr", "pdb-typed", "other-ptr", "int-offset")
OFFSET_END = re.compile(rf"\+\s*(?:{HEX}|\d+)\s*$")
INT_OFFSET = re.compile(rf"\(\s*(?:int|DWORD|unsigned(?:\s+(?:int|long|short|char))?)\s*\)\s*[A-Za-z_]\w*\s*\+\s*"
                        rf"(?:{HEX}|\d+)\b")
PLACE_PREFIXES = ("function", "global", "struct", "field")
D66_KINDS = (("pragma-optimize", re.compile(r"#\s*pragma\s+optimize\b"), re.compile(r"\boptimize\b")),
             ("volatile", re.compile(r"\bvolatile\b"), re.compile(r"\bvolatile\b")))


def mask(lines):
    """-> (code lines with comments and string/char literal interiors blanked, columns kept; {comment-only line index}).
    Same state machine as provenance_lint.comment_spans; a line inside a block comment counts as comment-only even when
    blank, so a block comment is one block."""
    out, only, inblock = [], set(), False
    for i, line in enumerate(lines):
        chars, j, touched = list(line), 0, inblock
        while j < len(line):
            if inblock:
                e = line.find("*/", j)
                stop = len(line) if e < 0 else e + 2
                chars[j:stop] = " " * (stop - j)
                inblock, j = e < 0, stop
                continue
            ch = line[j]
            if ch in "\"'":
                k = j + 1
                while k < len(line) and line[k] != ch:
                    k += 2 if line[k] == "\\" else 1
                stop = min(k, len(line))
                chars[j + 1:stop] = " " * (stop - j - 1)
                j = k + 1
            elif line.startswith("//", j):
                chars[j:] = " " * (len(line) - j)
                touched = True
                break
            elif line.startswith("/*", j):
                chars[j:j + 2] = "  "
                inblock, j, touched = True, j + 2, True
            else:
                j += 1
        masked = "".join(chars)
        out.append(masked)
        if touched and not masked.strip():
            only.add(i)
    return out, only


def src_resolves(text, pdb, xbe):
    """-> None (no `// src` in the comment), True (every one resolves) or False."""
    hits = list(SRC_ANY.finditer(text))
    if not hits:
        return None
    for h in hits:
        m = pl.SRC_PDB.match(text, h.start())
        r = pl.SRC_RETAIL.match(text, h.start())
        if r:  # decoded as provenance_lint.py:513-515; compared only
            try:
                want = r.group(2).encode("latin-1", "replace").decode("unicode_escape").encode("latin-1", "replace")
                ok = xbe.cstr_at(int(r.group(1), 16)) == want
            except UnicodeDecodeError:
                ok = False
        else:
            ok = bool(m) and pdb.resolves(m.group(1))
        if not ok:
            return False
    return True


def comment_statuses(lines, only, pdb, xbe):
    """-> ({line index: status} of free-text and `// src` lines, annotation-form lines, text-free lines)."""
    comments = pl.comment_spans(lines)
    state = {i: src_resolves(t, pdb, xbe) for i, t in comments.items()}
    block_of, blocks = {}, []
    for i in sorted(only):
        if not blocks or blocks[-1][-1] != i - 1:
            blocks.append([])
        blocks[-1].append(i)
        block_of[i] = blocks[-1]
    out, nann, nblank = {}, 0, 0
    for i, t in comments.items():
        if state[i] is not None:
            out[i] = "cited" if state[i] else "unresolved"
            continue
        if ANNOTATION.fullmatch(t.strip()):
            nann += 1
        elif not TEXT.search(t):
            nblank += 1
        else:
            near = [state.get(k) for k in block_of.get(i, ())]
            out[i] = "cited" if True in near else "unresolved" if False in near else "uncited"
    return out, nann, nblank


def label_class(text):
    return next(name for name, r in LABEL_CLASSES if r.search(text))


def paren_group(s):
    """Text inside the parenthesis s opens (after leading spaces), or None if it does not open or close on the line."""
    t = s.lstrip()
    if not t.startswith("("):
        return None
    depth = 0
    for k, ch in enumerate(t):
        depth += {"(": 1, ")": -1}.get(ch, 0)
        if depth == 0:
            return t[1:k]
    return None


def indexed_after_close(s):
    """s continues inside an open parenthesis: is its close followed by `[`?"""
    depth = 1
    for k, ch in enumerate(s):
        depth += {"(": 1, ")": -1}.get(ch, 0)
        if depth == 0:
            return s[k + 1:].lstrip().startswith("[")
    return False


def pdb_typed_names(pdb):
    """The lint's census test (provenance_lint.py:690) as one set."""
    return (pdb.full & {pl.strip_templates(k) for k in pdb.members}) | pdb.typedefs


def cast_forms(code, typed):
    """(form, cast type) of the raw casts on one masked code line, each cast in exactly one form."""
    out = []
    for m in pl.CAST.finditer(code):
        before = code[:m.start()].rstrip()
        if before and (before[-1].isalnum() or before[-1] == "_") and not before.endswith("return"):
            continue
        rest = code[m.end():]
        if pl.NOT_CAST_NEXT.match(rest):
            continue
        t, inner = m.group(1), paren_group(rest)
        prev = before[:-1].rstrip()[-1:] if before.endswith("*") else None
        deref = before.endswith("*") and not (prev and (prev.isalnum() or prev in "_)]"))
        if inner is not None and OFFSET_END.search(inner):
            out.append(("deref-offset" if deref else "ptr-offset", t))
        elif t in ("char", "BYTE") and before.endswith("(") and indexed_after_close(rest):
            out.append(("byte-index", t))
        elif t in ("char", "void", "BYTE"):
            out.append(("byte-ptr", t))
        else:
            out.append(("pdb-typed" if t in typed else "other-ptr", t))
    out += [("int-offset", None)] * len(INT_OFFSET.findall(code))
    return out


def label_text(ls, i):
    """Text of the `// !FAKE:` has_fake finds for line i: on the line, or from the heading line above down to i."""
    if "// !FAKE:" in ls[i]:
        return ls[i][ls[i].index("// !FAKE:"):]
    j = i - 1
    while not ls[j].strip().startswith("// !FAKE:"):
        j -= 1
    return " ".join(ls[j:i])


def d66_rows(rel, ls, masked):
    rows = []
    for i, code in enumerate(masked):
        for kind, find, names in D66_KINDS:
            if find.search(code):
                status = ("no-label" if not pl.has_fake(ls, i) else
                          "labelled" if names.search(label_text(ls, i)) else "label-other")
                rows.append((rel, i + 1, kind, status))
    return rows


def split_top(s, sep):
    """[(offset, part)] of s split at sep outside (), <> and []."""
    out, depth, k = [], 0, 0
    for j, ch in enumerate(s):
        depth += (ch in "(<[") - (ch in ")>]")
        if ch == sep and depth == 0:
            out.append((k, s[k:j]))
            k = j + 1
    return out + [(k, s[k:])]


def param_name(p):
    """-> (name, offset in p) of one parameter declaration, or (None, None) when it names none (`int`, `Foo *`)."""
    q = split_top(p, "=")[0][1]
    m = FNPTR.search(q)
    if m:
        return m.group(1), m.start(1)
    q = re.sub(r"(?:\s*\[[^\]]*\])+\s*$", "", q)
    m = re.search(r"([A-Za-z_]\w*)\s*$", q)
    before = q[:m.start()].rstrip() if m else ""
    if (not m or m.group(1) in TYPE_WORDS or not before or before.endswith("::")
            or ((before[-1].isalnum() or before[-1] == "_")
                and set(re.findall(r"[A-Za-z_]\w*", before)) <= QUALIFIERS)):
        return None, None
    return m.group(1), m.start(1)


def signature(masked, s, e):
    """-> ([(parameter name or None, line index)], body end line index exclusive) of the function after the FUNCTION
    line s, from masked code lines (preprocessor lines skipped); None when a `;` or `{` comes before a parameter list.
    K&R definitions (lone identifiers, declarations before the `{`) name each identifier."""
    lines = ["" if masked[i].lstrip().startswith("#") else masked[i] for i in range(s, e)]
    t = "\n".join(lines)
    starts, pos = [], 0
    for x in lines:
        starts.append(pos)
        pos += len(x) + 1

    def at(x):
        return s + max(k for k, v in enumerate(starts) if v <= x)

    def close(j):
        o, c = t[j], ")" if t[j] == "(" else "}"
        d = 0
        for k in range(j, len(t)):
            d += (t[k] == o) - (t[k] == c)
            if d == 0:
                return k
        return None

    j = 0
    while True:
        m = re.compile(r"[(;{]").search(t, j)
        if not m or m.group(0) != "(":
            return None
        k = close(m.start())
        if k is None:
            return None
        w = re.search(r"([A-Za-z_]\w*)\s*$", t[:m.start()])
        if not (w and w.group(1) in ("operator", "__declspec")):
            break
        j = k + 1
    b = t.find("{", k)
    end = e if b < 0 or close(b) is None else at(close(b)) + 1
    parts = [(off, p) for off, p in split_top(t[m.start() + 1:k], ",")]
    knr = (b >= 0 and ";" in t[k + 1:b] and all(re.fullmatch(r"\s*[A-Za-z_]\w*\s*", p) for _o, p in parts))
    if not knr and (b < 0 or ";" in t[k + 1:b]):
        return None  # a declaration (an explicit instantiation): no definition here to name parameters in
    if len(parts) == 1 and parts[0][1].strip() in ("", "void"):
        return [], end
    out = []
    for off, p in parts:
        if p.strip() == "...":
            continue
        if knr:
            name, o = p.strip(), len(p) - len(p.lstrip())
        else:
            name, o = param_name(p)
        out.append((name, at(m.start() + 1 + off + (o if o is not None else len(p) - len(p.lstrip())))))
    return out, end


def pdb_has_proc(pdb, ls, s, e, proc_name):
    """Does the PDB hold the proc pl.pdb_local_names reads (the PROTOTYPE VA's, else procs named proc_name)?"""
    m = next((m for i in range(s + 1, min(s + 3, e)) if (m := pl.PROTO_VA.match(ls[i]))), None)
    if m:
        return any((r["seg"], r["off"]) == (seg, off) for name, seg, off in pdb.proc_at.get(int(m.group(1), 16), ())
                   for r in pdb.locals_of(name))
    return proc_name is not None and bool(pdb.locals_of(proc_name))


def param_rows(rel, ls, masked, s, e, pdb, proc_name):
    """-> [(rel, line, name, status)] of one matched body's parameters; status in PARAM_STATUSES (standard §3)."""
    sig = signature(masked, s, e)
    if sig is None:
        return []
    has = pdb_has_proc(pdb, ls, s, e, proc_name)
    allowed = pl.pdb_local_names(pdb, ls, s, e, proc_name) if has else set()
    return [(rel, i + 1, name or "", "noproc" if not has else "unnamed" if name is None else "pdb" if name in allowed
             else "neutral" if pl.NEUTRAL.match(name) else "other") for name, i in sig[0]]


def form_counts(src):
    """-> {unit_files, unit_line, names_line, ruled, levers, field} of the tree src; no PDB, no compile (progress.py
    imports it). Unit files: .c/.cpp mapped by build.unit_map. Ruled form (standard §1.1-§1.3): no UNIT line, line 1 a
    NAMES line, every `#include "X"` an existing file src/X inside src (angle includes ignored). levers: `!FAKE` labels
    whose class is not retail-string-literal or scaffold (§6). field: `field_` placeholders, comments included."""
    src = Path(src).resolve()
    try:
        umap = build.unit_map(build.UNITS)
    except build.Refuse as e:
        raise pl.Refuse(f"units: {e}")
    out = dict.fromkeys(FORM_KEYS, 0)
    for p in sorted(src.rglob("*"), key=lambda p: p.relative_to(src).as_posix()):
        if not p.is_file() or p.suffix.lower() not in pl.EXTS:
            continue
        ls = pl.lines_of(p)
        for t in pl.comment_spans(ls).values():
            m = LABEL.match(t)
            out["levers"] += bool(m) and label_class(m.group(1)) not in NOT_LEVERS
        out["field"] += sum(m.group(1) is None for line in ls for m in pl.PLACE.finditer(line))
        if p.suffix.lower() not in (".c", ".cpp") or not umap.get(p.relative_to(src).as_posix().lower()):
            continue
        unit = any(UNIT_LINE.match(x) for x in ls)
        names = any(NAMES_LINE.fullmatch(x) for x in ls)
        rooted = all((q := (src / m.group(1)).resolve()).is_file() and q.is_relative_to(src)
                     for x in ls if (m := INCLUDE_Q.match(x)))
        out["unit_files"] += 1
        out["unit_line"] += unit
        out["names_line"] += names
        out["ruled"] += not unit and bool(ls) and NAMES_LINE.fullmatch(ls[0]) is not None and rooted
    return out


# 6.5 T18 (V6.5-F3, F4, K1): the fake-lever kind test, ported from 6.5 T4's scratch census (fakes/census.py, not kept);
# first match wins, on field 2 (else the whole label text), field 1 and the code line the label heads.
NOT_LEVER_KINDS = ("retail-string-literal", "scaffold")
FUNC_VA = re.compile(r"^\s*//\s*FUNCTION:\s+\w+\s+(0x[0-9A-Fa-f]+)")
K_SCAF = re.compile(r"pin_emit_|^scaffold\b|\bscaffold (call|delete|address-of|copy)", re.I)
K_CREF = re.compile(r"ref-bound|reference (local|alias|to the)|const[- ]ref|\balias|C0359|component reference", re.I)
K_SPEC = re.compile(r"copy ctor|copy constructor|explicit (member )?instantiation|type instantiation|specializations?\b|"
                    r"decl(aration)?-only|declared only|ctors? dropped|-declared \w+\(\) omitted|"
                    r"dummy (member|definition|function|declaration|out-of-line|use)|implicit member|"
                    r"compiler-generated|odr-use|user-declared|out-of-line definition", re.I)
K_NORET = re.compile(r"noreturn|__assume", re.I)
K_ATTR = re.compile(r"\binline keyword|__forceinline|__inline\b|^inline\b|\binline specifier|\bnoinline|declspec|"
                    r"\bmutable\b|pragma|\bvolatile\b|\bfriend\b|`inline`|out-of-class inline", re.I)
K_HAND = re.compile(r"hand[- ]form|hand[- ]inlin|inline copy|inlines? .* here|hand copy|hand expansion|expanded by hand|"
                    r"hand-written|written out|open-coded|spelled out|manual(ly)? inlin|retail inlines|long-hand|"
                    r"struct-copy|verbatim .* body|direct member read", re.I)
K_LOCAL = re.compile(r"\blocals?\b|\bneutral\b|loop (index|counter|variable)|stand-in|dummy|\bhome\b|\bv\d+\b", re.I)
K_EVAL = re.compile(r"evaluation order|order of evaluation|evaluated", re.I)
K_ORDER = re.compile(r"block[- ]scope|inner block|scope block|block-scoped|nested block|extra braces|\bscoped? block|"
                     r"own block|braces|\b(else|bare|one) block\b|sibling|evaluation order|order of evaluation|evaluated|"
                     r"declared (before|after)", re.I)
K_REORDER = re.compile(r"reorder|\border\b|swapped|split expression|split (statement|condition|assignment)|"
                       r"statement|argument|terms?\b|operand", re.I)
K_CAST = re.compile(r"\bcast|temporar", re.I)


def label_kind(f1, f2, text, code):
    """-> the V6.5-F4 kind of one label: text is the whole label text after `!FAKE:`, f1/f2 its first two `;` fields,
    code the line it heads."""
    ins = f2 if f2 else text
    if re.match(r"retail string literal\b", f1):
        return "retail-string-literal"
    if K_SCAF.search(ins) or "pin_emit_" in text or "pin_emit_" in code:
        return "scaffold"
    if K_CREF.search(ins):
        return "const-ref-alias"
    if K_SPEC.search(ins):
        return "special-member"
    if K_NORET.search(ins) or K_NORET.search(f1) or K_ATTR.search(ins):
        return "attribute"
    if K_HAND.search(ins) or ((re.match(r"inliner\b", f1) or re.match(r"hand form", text)) and K_HAND.search(text)):
        return "hand-inline"
    if re.match(r"provenance\b", f1):
        return "provenance"
    if re.match(r"opaque tail\b", f1) or re.search(r"size from the retail", text, re.I):
        return "retail-size"
    if K_ORDER.search(ins) or K_EVAL.search(f1):
        return "ordering"
    if K_LOCAL.search(ins):
        return "stand-in-local"
    if K_REORDER.search(ins) or re.match(r"c2 block layout\b", f1):
        return "ordering"
    if K_CAST.search(ins):
        return "cast-temporary"
    return "other"


def func_ranges(ls):
    """-> [(annotation index, end index, va)]: a FUNCTION annotation's function runs from the annotation to the `}`
    that brings the brace depth of its first body `{` back to 0 (masked code); a `;` at paren depth 0 before any `{`
    ends a bodiless declaration there."""
    masked, _only = mask(ls)
    out = []
    for a, line in enumerate(ls):
        m = FUNC_VA.match(line)
        if not m:
            continue
        end, depth, paren, opened = None, 0, 0, False
        for j in range(a + 1, len(ls)):
            for ch in masked[j]:
                if ch == "(":
                    paren += 1
                elif ch == ")":
                    paren -= 1
                elif ch == ";" and not opened and paren == 0:
                    end = j
                    break
                elif ch == "{":
                    depth, opened = depth + 1, True
                elif ch == "}" and opened:
                    depth -= 1
                    if depth == 0:
                        end = j
                        break
            if end is not None:
                break
        out.append((a, len(ls) - 1 if end is None else end, int(m.group(1), 16)))
    return out


def lever_counts(src, matched):
    """-> {lever_functions, lever_lines, scaffold_lines} of the tree src (V6.5-K1): lever = a `!FAKE` label of any kind
    but retail-string-literal and scaffold; lever_functions = VAs in matched (a VA set) whose `// FUNCTION:` body holds
    one (nearest annotation above the label) or whose annotation the label's comment block runs down to (T7's 443 counts
    both: 441 in bodies + 2 heading); lines count labels anywhere in src."""
    src = Path(src).resolve()
    out, fns = {"lever_lines": 0, "scaffold_lines": 0}, set()
    for p in sorted(src.rglob("*"), key=lambda p: p.relative_to(src).as_posix()):
        if not p.is_file() or p.suffix.lower() not in pl.EXTS:
            continue
        ls = pl.lines_of(p)
        if not any("!FAKE" in x for x in ls):
            continue
        ranges = None
        for i, t in sorted(pl.comment_spans(ls).items()):
            m = LABEL.match(t) if "!FAKE" in ls[i] else None
            if not m:
                continue
            text = m.group(1).strip()
            f1, f2 = ([x.strip() for x in text.split(";", 2)] + [""])[:2]
            head = ls[i].split("//")[0]
            j = i + 1
            while not head.strip() and j < len(ls) and (not ls[j].strip() or ls[j].strip().startswith("//")):
                j += 1
            code = head.strip() or (ls[j].split("//")[0].strip() if j < len(ls) else "")
            kind = label_kind(f1, f2, text, code)
            if kind == "scaffold":
                out["scaffold_lines"] += 1
            if kind in NOT_LEVER_KINDS:
                continue
            out["lever_lines"] += 1
            ranges = func_ranges(ls) if ranges is None else ranges
            inside = [(a, va) for a, e, va in ranges if a <= i <= e]
            va = max(inside)[1] if inside else None
            j = i + 1
            while va is None and j < len(ls) and ls[j].strip().startswith("//"):
                va = int(m2.group(1), 16) if (m2 := FUNC_VA.match(ls[j])) else None
                j += 1
            if va in matched:
                fns.add(va)
    out["lever_functions"] = len(fns)
    return out


def extract_src(rev, dst):
    """Write REV's src tree under dst (dst = the src root) as its committed blob bytes: `git ls-tree` + `git cat-file
    --batch`, no autocrlf or attribute filter (cookbook/gen3/C0165); -> files written."""
    dst = Path(dst)
    r = subprocess.run(["git", "-C", str(REPO), "ls-tree", "-r", "-z", rev, "--", "src"], capture_output=True)
    if r.returncode:
        raise pl.Refuse(f"extract: git ls-tree {rev}: rc {r.returncode}")
    ents = []
    for rec in r.stdout.split(b"\0"):
        if rec:
            meta, path = rec.split(b"\t", 1)
            mode, typ, sha = meta.split()
            if typ != b"blob" or mode == b"120000":
                raise pl.Refuse(f"extract: {path.decode('utf-8', 'replace')} is {typ.decode()} {mode.decode()}")
            ents.append((sha.decode(), path.decode("utf-8")))
    if not ents:
        raise pl.Refuse(f"extract: no src at {rev}")
    b = subprocess.run(["git", "-C", str(REPO), "cat-file", "--batch"], capture_output=True,
                       input=b"".join(sha.encode() + b"\n" for sha, _p in ents))
    if b.returncode:
        raise pl.Refuse(f"extract: git cat-file --batch: rc {b.returncode}")
    out, pos = b.stdout, 0
    for sha, path in ents:
        nl = out.index(b"\n", pos)
        h = out[pos:nl].split()
        if h[0].decode() != sha or h[1] != b"blob":
            raise pl.Refuse(f"extract: cat-file header for {path}")
        n = int(h[2])
        p = dst / path[len("src/"):]
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_bytes(out[nl + 1:nl + 1 + n])
        pos = nl + 1 + n + 1
    return len(ents)


def coverage(src, files):
    try:
        umap = build.unit_map(build.UNITS)
        rows = len(tomllib.loads(Path(build.UNITS).read_text(encoding="utf-8")).get("unit", []))
    except build.Refuse as e:
        raise pl.Refuse(f"units: {e}")
    cov = {"files": 0, "zero": [], "one": 0, "many": [], "rows": rows, "unknown_opt": 0}
    mapped = 0
    for p in files:
        if p.suffix.lower() not in (".c", ".cpp"):
            continue
        rel = p.relative_to(src).as_posix()
        us = umap.get(rel.lower(), [])
        cov["files"] += 1
        mapped += len(us)
        if not us:
            cov["zero"].append("src/" + rel)
        elif len(us) == 1:
            cov["one"] += 1
        else:
            cov["many"].append((f"src/{rel}", len(us)))
        cov["unknown_opt"] += any(u.get("opt") == "unknown" for u in us)
    cov["unmapped_rows"] = rows - mapped
    return cov, umap


def neutral_locals(src, scoped, pdb, matched, umap):
    """-> (candidates [(rel, line, name)], reach, sites [(rel, body start, body end)] whose PDB list is non-empty,
    params [(rel, line, name, status)] of every matched body (6.2 T5; proc name from the OBJ, None when absent))."""
    bindir = vv_inputs.load_config(None).get("msvc71_dir")
    if bindir is None or not (Path(bindir) / "cl.exe").is_file():
        raise pl.Refuse(f"locals: msvc71_dir unset or has no cl.exe: {bindir}")
    rows, sites, params = set(), [], []
    reach = {"bodies": 0, "noproc": 0, "no_locals": 0, "with_locals": 0, "empty_allowed": 0}
    unit_src = {u.get("name"): r for r, us in umap.items() for u in us}  # 6.2 T10.1: unit name -> its source rel

    def procs_of(urel, path):
        try:
            flags = build.flags_of(umap[urel][0])
        except build.Refuse as e:
            raise pl.Refuse(f"locals: {e}")
        return pl.obj_procs(pl.locals_obj(path, flags, Path(bindir), src))  # 6.2 T8: + the src include root
    try:
        for p, ls in scoped:
            rel = p.relative_to(src).as_posix()
            # 6.2 T10.1 (as provenance_lint 6.2 T7.c2): a header's matched bodies compile through their row's unit
            # source, which must include the header; was: every scoped file needed one unit (a header: Refuse)
            header = p.suffix.lower() in (".h", ".hpp")
            if not header:
                us = umap.get(rel.lower(), [])
                if len(us) != 1:
                    raise pl.Refuse(f"locals: {rel} maps to {len(us)} units")
                procs = procs_of(rel.lower(), p)
            masked = mask(ls)[0]
            for va, s, e in pl.bodies(ls):
                if va not in matched:
                    continue
                reach["bodies"] += 1
                if header:
                    urel = unit_src.get(matched[va]["unit"])
                    if urel is None or len(umap[urel]) != 1 or rel.lower() not in pl.annotations.includes(src, urel):
                        params += param_rows(f"src/{rel}", ls, masked, s, e, pdb, None)
                        reach["noproc"] += 1  # no unit source of its row includes it: its locals unread
                        continue
                    procs = procs_of(urel, src / urel)
                pr = procs.get(matched[va]["symbol"])
                params += param_rows(f"src/{rel}", ls, masked, s, e, pdb, pr[0] if pr else None)
                if pr is None:
                    reach["noproc"] += 1
                    continue
                if not pr[1]:
                    reach["no_locals"] += 1
                    continue
                reach["with_locals"] += 1
                allowed = pl.pdb_local_names(pdb, ls, s, e, pr[0])
                if not allowed:
                    reach["empty_allowed"] += 1
                    continue
                sites.append((rel, s, e))
                for x in pr[1]:
                    if pl.NEUTRAL.match(x["name"]) and x["name"] not in allowed:
                        rows.add((f"src/{rel}", pl.use_line(ls, s, e, x["name"]) + 1, x["name"]))
    finally:
        shutil.rmtree(pl.LOCALS_SCRATCH, ignore_errors=True)
    return sorted(rows), reach, sites, sorted(params)


def census(src, pdb, xbe, matched):
    """-> {comments [(rel, line, status)], labels [(rel, line, class)], casts [(rel, line, form)], places [(rel, line,
    prefix, in code)], d66, neutral, reach, sites, params [(rel, line, name, status)], forms (form_counts), coverage,
    counters}; rel = `src/<posix>`, all sorted."""
    src = Path(src).resolve()
    files, scoped = pl.scoped_files(src, matched)
    typed = pdb_typed_names(pdb)
    c = {"comments": [], "labels": [], "casts": [], "places": [], "d66": [], "raw_fake": 0, "annotation": 0,
         "textfree": 0, "comment_lines": 0, "nfiles": len(files), "nscoped": len(scoped), "lint_test_casts": 0}
    scope = {p for p, _ls in scoped}
    for p in files:
        rel = "src/" + p.relative_to(src).as_posix()
        ls = pl.lines_of(p)
        masked, only = mask(ls)
        comments = pl.comment_spans(ls)
        st, nann, nblank = comment_statuses(ls, only, pdb, xbe)
        c["comment_lines"] += len(comments)
        c["annotation"] += nann
        c["textfree"] += nblank
        c["comments"] += [(rel, i + 1, s) for i, s in sorted(st.items())]
        c["raw_fake"] += sum("// !FAKE:" in x for x in ls)
        for i, t in sorted(comments.items()):
            m = LABEL.match(t)
            if m:
                c["labels"].append((rel, i + 1, label_class(m.group(1))))
        for i, line in enumerate(ls):
            for f, t in cast_forms(masked[i], typed):
                c["casts"].append((rel, i + 1, f))
                c["lint_test_casts"] += p in scope and t in typed
            for m in pl.PLACE.finditer(line):
                c["places"].append((rel, i + 1, m.group(1) or "field", masked[i][m.start():m.end()] == m.group(0)))
        c["d66"] += d66_rows(rel, ls, masked)
    c["coverage"], umap = coverage(src, files)
    c["neutral"], c["reach"], c["sites"], c["params"] = neutral_locals(src, scoped, pdb, matched, umap)
    c["forms"] = form_counts(src)
    c["lever_kinds"] = lever_counts(src, matched)  # 6.5 T18 (V6.5-K1)
    for k in ("comments", "labels", "casts", "places", "d66"):
        c[k].sort()
    if sum(sum(r[2] == n for r in c["labels"]) for n, _r in LABEL_CLASSES) != len(c["labels"]):
        raise pl.Refuse("label classes do not sum to the labels")
    if (c["forms"]["levers"] != sum(r[2] not in NOT_LEVERS for r in c["labels"])
            or c["forms"]["field"] != sum(r[2] == "field" for r in c["places"])):
        raise pl.Refuse("form_counts' levers or field_ count differs from the census rows")
    return c


def is_third(rel):
    return rel[len("src/"):] in THIRD_PARTY


def columns(rows, key):
    """-> {key: (first-party hits, third-party hits, files)} for rows (rel, line, ...)."""
    out = {}
    for r in rows:
        out.setdefault(key(r), []).append(r)
    return {k: (sum(not is_third(r[0]) for r in v), sum(is_third(r[0]) for r in v), len({r[0] for r in v}))
            for k, v in out.items()}


def table(title, order, rows, key):
    cols = columns(rows, key)
    out = [f"### {title}", "", "| | first-party | third-party | files |", "|---|---:|---:|---:|"]
    for k in order:
        a, b, n = cols.get(k, (0, 0, 0))
        out.append(f"| {k} | {a} | {b} | {n} |")
    a, b = sum(not is_third(r[0]) for r in rows), sum(is_third(r[0]) for r in rows)
    out += [f"| total | {a} | {b} | {len({r[0] for r in rows})} |", ""]
    return out


def top_files(rows, n=6):
    cnt = {}
    for r in rows:
        cnt[r[0]] = cnt.get(r[0], 0) + 1
    return ", ".join(f"{p} {k}" for p, k in sorted(cnt.items(), key=lambda kv: (-kv[1], kv[0]))[:n])


def lint_cast_figure():
    m = re.search(r"^(\d+) cast\(s\)", CAST_CENSUS.read_text(encoding="utf-8"), re.M)
    if not m:
        raise pl.Refuse(f"no cast count in {CAST_CENSUS.name}")
    return int(m.group(1))


def git(*args):
    r = subprocess.run(["git", "-C", str(REPO), *args], capture_output=True, text=True)
    if r.returncode:
        raise pl.Refuse(f"git {' '.join(args)}: rc {r.returncode}")
    return r.stdout.strip()


def section(c, label, head, tree, clean, ref="HEAD", tool_head=None):
    """ref: `HEAD`, or `REV` for a --rev run (tool_head = the HEAD the census ran at)."""
    out = [f"<!-- readability:{label} -->", f"## {label}", "", f"- {ref}: `{head}`", f"- {ref}:src: `{tree}`"]
    out += [f"- census run at HEAD: `{tool_head}`; config/ read from the working tree"] if tool_head else []
    out += [f"- `git status --porcelain -- src` empty: {clean}", f"- source files: {c['nfiles']}", ""]
    fm = c["forms"]
    out += ["### Unit file forms (standard §1.1-§1.3, §6)", "",
            f"Unit files (.c/.cpp mapped by units.toml): {fm['unit_files']}; with a UNIT line {fm['unit_line']}; with a "
            f"NAMES line {fm['names_line']}; in the ruled form (no UNIT line, line 1 a NAMES line, every quoted include "
            f"src-rooted) {fm['ruled']}. `!FAKE` levers (labels neither retail-string-literal nor scaffold): "
            f"{fm['levers']}. `field_` placeholders: {fm['field']}.", ""]
    out += table("`!FAKE` labels by class", [n for n, _r in LABEL_CLASSES], c["labels"], lambda r: r[2])
    nonlabel = c["raw_fake"] - len(c["labels"])
    out += [f"Labels: {len(c['labels'])}; raw lines holding `// !FAKE:`: {c['raw_fake']}. A label is a comment whose text "
            f"starts `// !FAKE:`; the {nonlabel} other line(s) mention it inside a longer comment (prose or commented-out "
            "code) and are free text.", f"By file: {len({r[0] for r in c['labels']})} files; top: "
            f"{top_files(c['labels'])}.", ""]
    out += table("Raw casts by form (code only, all of src)", CAST_FORMS, c["casts"], lambda r: r[2])
    out += [f"These counts cover all of src and every pointer cast form. `provenance_lint --casts` covers matched-scope "
            f"files ({c['nscoped']} of {c['nfiles']}) and PDB-typed casts only, whatever their form. Its committed "
            f"docs/matching/cast_census.md states {lint_cast_figure()}; the same test over this source gives "
            f"{c['lint_test_casts']}, so where they differ that file predates this source (not regenerated here).", ""]
    for f in CAST_FORMS:
        hits = [r for r in c["casts"] if r[2] == f]
        if len(hits) > 40:
            out += [f"`{f}`: {len(hits)} hits; top files: {top_files(hits)}.", ""]
        elif hits:
            out += [f"`{f}`:", ""] + [f"- {r[0]}:{r[1]}" for r in hits] + [""]
    out += table("Placeholders by prefix (whole lines)", PLACE_PREFIXES, c["places"], lambda r: r[2])
    nc = sum(r[3] for r in c["places"])
    out += [f"In code: {nc}; in a comment or string only: {len(c['places']) - nc}.", ""]
    cov = c["coverage"]
    out += ["### Unit-to-file coverage", "", f"`.c/.cpp` files: {cov['files']}: 0 rows {len(cov['zero'])}, 1 row "
            f"{cov['one']}, >1 rows {len(cov['many'])}. units.toml rows: {cov['rows']}; rows mapped to no src file: "
            f"{cov['unmapped_rows']}; mapped files with `opt` unknown: {cov['unknown_opt']}. Header files are outside "
            "the mapping.", ""]
    if cov["zero"]:
        out += ["0 rows:", ""] + [f"- {p}" for p in cov["zero"]] + [""]
    if cov["many"]:
        out += [">1 rows:", ""] + [f"- {p} {n}" for p, n in cov["many"]] + [""]
    out += table("D66 candidates by status (`volatile`, `#pragma optimize`; code only, all of src)",
                 ("no-label", "label-other", "labelled"), c["d66"], lambda r: r[3])
    listed = [r for r in c["d66"] if r[3] != "labelled"]
    if listed:
        out += [f"- {r[0]}:{r[1]} {r[2]} {r[3]}" for r in listed] + [""]
    rc = c["reach"]
    out += ["### Neutral-named locals absent from a non-empty PDB list", "",
            f"Matched bodies: {rc['bodies']}: no obj proc {rc['noproc']}, no obj locals {rc['no_locals']}, with obj "
            f"locals {rc['with_locals']}, of which empty PDB list (not checkable) {rc['empty_allowed']}. Candidates: "
            f"{len(c['neutral'])}.", ""]
    if c["neutral"]:
        out += [f"- {r[0]}:{r[1]} {r[2]}" for r in c["neutral"]] + [""]
    out += table("Parameter names by status (matched bodies; vs the PDB proc's names, standard §3)", PARAM_STATUSES,
                 c["params"], lambda r: r[3])
    for st in ("other", "unnamed", "noproc"):
        hits = [r for r in c["params"] if r[3] == st]
        if len(hits) > 40:
            out += [f"`{st}`: {len(hits)} hits; top files: {top_files(hits)}.", ""]
        elif hits:
            out += [f"`{st}`:", ""] + [f"- {r[0]}:{r[1]} {r[2]}".rstrip() for r in hits] + [""]
    out += table("Free-text comment lines by status", ("cited", "unresolved", "uncited"), c["comments"], lambda r: r[2])
    out += [f"Comment lines: {c['comment_lines']}; annotation form {c['annotation']}; with no letter or digit "
            f"{c['textfree']} (neither listed).", "", "### List", ""]
    out += [f"{r[0]}:{r[1]} {r[2]}" for r in c["comments"]]
    out += ["", f"<!-- /readability:{label} -->"]
    return "\n".join(out) + "\n"


def merge_section(text, label, body):
    """text with label's section replaced by body (appended if absent), the header refreshed, other sections kept."""
    parts = re.findall(r"<!-- readability:([^ ]+) -->\n.*?<!-- /readability:\1 -->\n", text, re.S)
    sections = {n: re.search(rf"<!-- readability:{re.escape(n)} -->\n.*?<!-- /readability:{re.escape(n)} -->\n", text,
                             re.S).group(0) for n in parts}
    sections[label] = body
    head = ("# Readability census (generated)\n\nGenerated by `PY tools/readability_census.py --label NAME --out "
            "docs/evidence/readability.md`; never hand-edited. One section per label; a run replaces only its own. No comment text, no retail bytes.\n\n"
            f"Third-party (public zlib, listed and columned, never dropped): {', '.join(sorted(THIRD_PARTY))}.\n\n")
    return head + "\n".join(sections.values())


def print_counts(c):
    def line(title, order, rows, key):
        cols = columns(rows, key)
        print(f"{title} {len(rows)}: " + ", ".join(f"{k} {sum(cols.get(k, (0, 0, 0))[:2])}" for k in order))

    line("labels", [n for n, _r in LABEL_CLASSES], c["labels"], lambda r: r[2])
    line("casts", CAST_FORMS, c["casts"], lambda r: r[2])
    line("placeholders", PLACE_PREFIXES, c["places"], lambda r: r[2])
    line("comments", ("cited", "unresolved", "uncited"), c["comments"], lambda r: r[2])
    line("d66", ("no-label", "label-other", "labelled"), c["d66"], lambda r: r[3])
    cov, rc = c["coverage"], c["reach"]
    print(f"coverage: {cov['files']} files, 0 rows {len(cov['zero'])}, 1 row {cov['one']}, >1 rows {len(cov['many'])}; "
          f"{cov['rows']} unit rows, {cov['unmapped_rows']} to no file, {cov['unknown_opt']} files opt unknown")
    print(f"neutral-local {len(c['neutral'])}; bodies {rc['bodies']}, noproc {rc['noproc']}, no locals {rc['no_locals']}, "
          f"with locals {rc['with_locals']}, empty PDB list {rc['empty_allowed']}")
    line("params", PARAM_STATUSES, c["params"], lambda r: r[3])
    fm = c["forms"]
    print(f"forms: unit files {fm['unit_files']}, UNIT line {fm['unit_line']}, NAMES line {fm['names_line']}, ruled form "
          f"{fm['ruled']}; levers {fm['levers']}; field_ placeholders {fm['field']}")
    lk = c["lever_kinds"]
    print(f"lever kinds: matched functions holding a lever {lk['lever_functions']}, lever lines {lk['lever_lines']}, "
          f"scaffold lines {lk['scaffold_lines']}")


def retail_string(xbe):
    """(va, text) of the first data symbol holding a plain printable string."""
    for va in sorted(pl.symbol_starts()[1]):
        s = xbe.cstr_at(va)
        if s and len(s) >= 4 and re.fullmatch(rb"[\x20-\x21\x23-\x5b\x5d-\x7e]+", s):
            return va, s.decode("latin-1")
    raise pl.Refuse("no printable retail string at a data symbol")


def plant_local(dst, c):
    """Plant `volatile int v99 = 0;` as the first statement of a matched body with a PDB list; -> (rel, line)."""
    for rel, s, e in c["sites"]:
        p = dst / rel
        ls = pl.lines_of(p)
        masked, _only = mask(ls)
        k = next((i for i in range(s, e) if "{" in masked[i]), None)
        if k is not None and ls[k].strip() == "{" and masked[k - 1].rstrip().endswith(")"):
            ls.insert(k + 1, "    volatile int v99 = 0;")
            p.write_text("\n".join(ls) + "\n", encoding="utf-8", newline="\n")
            return f"src/{rel}", k + 2
    raise pl.Refuse("no matched body to plant a local in")


def plant_params(dst, c, avoid):
    """In files other than avoid: rename one `pdb` parameter of a matched body to zzOther1 through its body (status
    other), and point another body's PROTOTYPE line at 0x00000001 (its parameters: noproc). -> (other row, noproc rows)."""
    pdb_rows = {(r[0], r[1], r[2]) for r in c["params"] if r[3] == "pdb"}
    live = {(r[0], r[1], r[2]) for r in c["params"] if r[3] != "noproc"}
    other = noproc = None
    for rel in sorted({r[0] for r in c["params"]} - {avoid}):
        p = dst / rel[len("src/"):]
        ls = pl.lines_of(p)
        masked = mask(ls)[0]
        for va, s, e in pl.bodies(ls):
            sig = signature(masked, s, e)
            if not sig or not sig[0]:
                continue
            ps, end = sig
            if other is None and noproc is None:
                for name, i in ps:
                    w = rf"(?<![\w$.:])(?<!->){re.escape(name or '')}(?![\w$])"
                    if (rel, i + 1, name) in pdb_rows and not any(re.search(w + r"\s*\(", masked[k]) for k in range(s, end)):
                        ls[s:end] = [re.sub(w, "zzOther1", x) for x in ls[s:end]]
                        p.write_text("\n".join(ls) + "\n", encoding="utf-8", newline="\n")
                        other = (rel, i + 1, "zzOther1", "other")
                        break
                if other is not None:
                    break
            elif (noproc is None and any(n for n, _i in ps) and all((rel, i + 1, n) in live for n, i in ps if n)
                  and not any(r[0] == rel and s < r[1] <= end for r in c["neutral"])):  # keeps the v99 control's count
                k = next((k for k in range(s + 1, min(s + 3, e)) if pl.PROTO_VA.match(ls[k])), None)
                if k is not None:
                    ls[k] = re.sub(r"0x[0-9A-Fa-f]{8}", "0x00000001", ls[k], count=1)
                    p.write_text("\n".join(ls) + "\n", encoding="utf-8", newline="\n")
                    noproc = [(rel, i + 1, n or "", "noproc") for n, i in ps]
                    break
        if other is not None and noproc is not None:
            return other, noproc
    raise pl.Refuse("no matched body to plant a parameter in")


def forms_tree(root):
    """Plant unit files at five units.toml paths (and a header, an outside file, a non-unit file) under root/src;
    -> (src, the form_counts it must give)."""
    rels = sorted(k for k in build.unit_map(build.UNITS) if k.endswith((".c", ".cpp")))[:5]
    src = root / "src"
    names = "// NAMES: proto-pdb:default.pdb"
    files = {rels[0]: [names, '#include "zz/zz_inc.h"', "#include <zz_angle.h>", "int zz0;"],  # ruled
             rels[1]: [f"// UNIT: src/{rels[1]} OBJ: zz.obj OPT: unknown", names, "int zz1;"],
             rels[2]: ["// NAMES: ghidra", '#include "../zz/zz_inc.h"', "int zz2;"],  # resolves, but outside src
             rels[3]: ["int zz3;", "// !FAKE: retail string literal; zz", "// !FAKE: c1xx front end; scaffold call; zz",
                       "// !FAKE: c2 register allocation; local; zz", "// !FAKE: zz other", "int field_10; // field_20",
                       "int global_00000001;"],
             rels[4]: ["// zz", "// NAMES: retail", "int zz4;"],
             "zz/zz_inc.h": ["// HEADER: zz", names],
             "zz_notunit.cpp": [names, "int zz5;"]}
    for rel, ls in files.items():
        (src / rel).parent.mkdir(parents=True, exist_ok=True)
        (src / rel).write_text("\n".join(ls) + "\n", encoding="utf-8", newline="\n")
    (root / "zz").mkdir(parents=True, exist_ok=True)
    (root / "zz" / "zz_inc.h").write_text("int zz6;\n", encoding="utf-8", newline="\n")
    return src, {"unit_files": 5, "unit_line": 1, "names_line": 4, "ruled": 1, "levers": 2, "field": 2}


def self_test(src, pdb, xbe, matched):
    doc_before = DOC.read_bytes() if DOC.is_file() else None
    shutil.rmtree(SCRATCH, ignore_errors=True)
    dst = SCRATCH / "src"
    shutil.copytree(src, dst)
    try:
        base = census(dst, pdb, xbe, matched)
        va, text = retail_string(xbe)
        name = next(n for n in sorted(pdb.full) if re.fullmatch(r"[A-Za-z_]\w*", n) and pdb.resolves(n))
        typed = next(n for n in sorted(pdb_typed_names(pdb)) if re.fullmatch(r"[A-Za-z_]\w*", n))
        plants = [("uncited", "// zz planted note"),
                  ("src-pdb-bad", "// src proto-pdb:default.pdb ZzNotInPdb"),
                  ("src-retail-bad", f'// src retail 0x{va:08X} "zz_not_retail"'),
                  ("src-other", "// src somewhere else"),
                  ("src-pdb-good", f"// src proto-pdb:default.pdb {name}"),
                  ("src-retail-good", f'// src retail 0x{va:08X} "{text}"'),
                  ("prose-offset", "// 0x1C the widget count"),
                  ("unit-form", "// UNIT: src/zz_selftest_plant.cpp OBJ: zz\\zz.obj OPT: /O2 -G6"),
                  ("unit-prose", "// UNIT: zz planted prose"),
                  ("names-pdb", "// NAMES: proto-pdb:default.pdb"),
                  ("names-xbsymdb", "// NAMES: xbsymdb"),
                  ("name-ghidra", "// NAME: ghidra"),
                  ("name-proto-exe", "// NAME: proto-exe:default.exe"),
                  ("header", "// HEADER: zz planted header line"),
                  ("partial", "// Partial: zz planted partial line"),
                  ("stands-in", "// Stands in for: zz_planted(zz);"),
                  ("names-prose", "// NAMES: zz planted prose"),
                  ("deref-offset", "int zz1 = *(int *)(zzp + 4);"),
                  ("ptr-offset", "int *zz2 = (int *)(zzp + 4);"),
                  ("byte-index", "char zz3 = ((char *)zzp)[1];"),
                  ("byte-ptr", "char *zz4 = (char *)zzp;"),
                  ("pdb-typed", f"{typed} *zz5 = ({typed} *)zzp;"),
                  ("other-ptr", "ZzNotAType *zz6 = (ZzNotAType *)zzp;"),
                  ("int-offset", "int zz7 = (int)zzp + 4;"),
                  ("placeholder", "int function_00000001; int global_00000001; int struct_00000001; int field_10;"),
                  ("pragma", '#pragma optimize("", off)'),
                  ("volatile", "volatile int zz8;"),
                  ("trailing", "int zz9; // zz planted trailing")]
        ls, at = [], {}
        for k, line in plants:
            at[k] = len(ls) + 1
            ls += [line, ""]
        for k, group in (("under-good", [f"// src proto-pdb:default.pdb {name}", "// zz planted under a resolving src"]),
                         ("under-bad", ["// src proto-pdb:default.pdb ZzNotInPdb", "// zz planted under a failing src"]),
                         ("fake", ["// !FAKE: c2 register allocation; local; planted", "int zz10;"]),
                         ("label-other", ["// !FAKE: retail string literal; planted", "volatile int zz11;"]),
                         ("labelled", ["// !FAKE: c1xx front end; volatile local; planted", "volatile int zz12;"])):
            at[k] = len(ls) + 1
            ls += group + [""]
        plant = dst / "zz_selftest_plant.cpp"  # no FUNCTION line: never scoped, never compiled
        plant.write_text("\n".join(ls) + "\n", encoding="utf-8", newline="\n")
        lrel, lline = plant_local(dst, base)
        why = {}

        def ok(key, fn):  # 6.2 T5: a new control whose census lacks a key or a function is DID NOT FAIL, not a crash
            try:
                results[key] = bool(fn())
            except pl.Refuse:
                raise
            except Exception as e:
                results[key], why[key] = False, type(e).__name__

        results = {}
        pp = {}
        ok("(plant parameters)", lambda: pp.setdefault("v", plant_params(dst, base, lrel)))
        del results["(plant parameters)"]
        got = census(dst, pdb, xbe, matched)
        rel = "src/zz_selftest_plant.cpp"

        def status(key, want, off=0):
            return (rel, at[key] + off, want) in got["comments"]

        def form(key):
            return (((rel, at[key], key) in got["casts"])
                    and sum(r[2] == key for r in got["casts"]) > sum(r[2] == key for r in base["casts"]))

        def d66(key, kind, want):
            return (rel, at[key] + 1 if key in ("label-other", "labelled") else at[key], kind, want) in got["d66"]

        def nstatus(want):
            return sum(r[2] == want for r in got["comments"]) > sum(r[2] == want for r in base["comments"])

        def nfake(cl):
            return (sum(r[2] == cl for r in got["labels"]) > sum(r[2] == cl for r in base["labels"])
                    and len(got["labels"]) > len(base["labels"]))

        results["uncited listed at the planted line"] = status("uncited", "uncited") and nstatus("uncited")
        results["src pdb, not in PDB: unresolved"] = status("src-pdb-bad", "unresolved") and nstatus("unresolved")
        results["src retail, wrong text: unresolved"] = status("src-retail-bad", "unresolved")
        results["src, other grammar: unresolved"] = status("src-other", "unresolved")
        results["src pdb, real name: cited"] = status("src-pdb-good", "cited") and nstatus("cited")
        results["src retail, real text: cited"] = status("src-retail-good", "cited")
        results["block under a resolving src: cited"] = status("under-good", "cited", 1)
        results["block under a failing src: unresolved"] = status("under-bad", "unresolved", 1)
        results["offset with prose: free text"] = status("prose-offset", "uncited")
        results["trailing comment: free text"] = status("trailing", "uncited")
        results["UNIT form whole: annotation; UNIT with prose: free text"] = status("unit-prose", "uncited") and not any(
            r[:2] == (rel, at["unit-form"]) for r in got["comments"])
        for f in CAST_FORMS:
            results[f"cast {f}"] = form(f)
        results["!FAKE raises its class and total"] = nfake("register-local") and not any(
            r[:2] == (rel, at["fake"]) for r in got["comments"])
        results["#pragma optimize no-label"] = d66("pragma", "pragma-optimize", "no-label")
        results["volatile no-label"] = d66("volatile", "volatile", "no-label")
        results["volatile under an unrelated label: label-other"] = d66("label-other", "volatile", "label-other")
        results["volatile under its label: labelled"] = d66("labelled", "volatile", "labelled")
        results["placeholder per prefix"] = all(
            sum(r[2] == k for r in got["places"]) > sum(r[2] == k for r in base["places"]) for k in PLACE_PREFIXES)
        results["neutral-local v99"] = ((lrel, lline, "v99") in got["neutral"]
                                        and len(got["neutral"]) > len(base["neutral"]))
        two = merge_section(merge_section("", "AA", "<!-- readability:AA -->\nA\n<!-- /readability:AA -->\n"), "BB",
                            "<!-- readability:BB -->\nB\n<!-- /readability:BB -->\n")
        new = merge_section(two, "AA", "<!-- readability:AA -->\nA2\n<!-- /readability:AA -->\n")
        results["a label replaces only its own section"] = "\nA2\n" in new and "\nB\n" in new and "\nA\n" not in new
        # 6.2 T5 controls
        ruled = ("names-pdb", "names-xbsymdb", "name-ghidra", "name-proto-exe", "header", "partial", "stands-in")
        ok("NAMES, NAME sources, HEADER, Partial, Stands in for: annotation; NAMES with prose: free text",
           lambda: status("names-prose", "uncited") and not any(r[:2] == (rel, at[k]) for k in ruled
                                                                for r in got["comments"]))
        ok("params: renamed PDB parameter: other", lambda: pp["v"][0] in got["params"] and (
            sum(r[3] == "other" for r in got["params"]) > sum(r[3] == "other" for r in base["params"])))
        ok("params: PROTOTYPE VA with no PDB proc: noproc", lambda: all(r in got["params"] for r in pp["v"][1]) and (
            sum(r[3] == "noproc" for r in got["params"]) > sum(r[3] == "noproc" for r in base["params"])))
        ok("params parser: unnamed, named, function pointer, array, K&R; an instantiation has none", lambda: (
            [n for n, _i in signature(mask(["// FUNCTION: USA 0x00000001",
                                            "int Zz::f(int, Foo *, const Bar &b, void (*cb)(int), unsigned u, "
                                            "char a[4], int d = 0) {", "}"])[0], 0, 3)[0]]
            == [None, None, "b", "cb", "u", "a", "d"]
            and [n for n, _i in signature(["", "int g(a, n)", "int a; char *n;", "{", "}"], 0, 5)[0]] == ["a", "n"]
            and signature(["", "template void f<int>(int *, int *);", "int h(int x) {", "}"], 0, 4) is None))
        fdir = SCRATCH / "forms"
        ok("form_counts on planted unit files (UNIT, NAMES, rooted and ../ includes, levers, field_)",
           lambda: (lambda t: form_counts(t[0]) == t[1])(forms_tree(fdir)))
        ok("census holds form_counts and params; section records them and REV", lambda: (
            got["forms"] == form_counts(dst) and all(
                x in section(got, "ZZ", "h" * 40, "t" * 40, "n/a", "REV", "k" * 40)
                for x in ("- REV: `" + "h" * 40, "- REV:src: `" + "t" * 40, "### Unit file forms",
                          "### Parameter names by status"))))
        rdir = SCRATCH / "rev"

        def same_blobs():
            n = extract_src("HEAD", rdir)
            want = git("ls-tree", "-r", "--name-only", "HEAD", "--", "src").splitlines()
            have = sorted("src/" + p.relative_to(rdir).as_posix() for p in rdir.rglob("*") if p.is_file())
            return n == len(want) and have == sorted(want) and all(
                (rdir / w[len("src/"):]).read_bytes() == subprocess.run(
                    ["git", "-C", str(REPO), "cat-file", "blob", f"HEAD:{w}"], capture_output=True, check=True).stdout
                for w in want)
        ok("extract_src equals git cat-file blob bytes", same_blobs)

        def marker():
            h = os.environ.get("TIMING_MARKER_HOLDER", "")
            return bool(h) and (not h.startswith(f"{os.getpid()}|") or any(
                timing.marker_dir().glob(f"{timing.project()}-{os.getpid()}.json")))
        ok("the run holds the shared gate marker", marker)

        def header_body():  # 6.2 T10.1: a matched body moved into a header its unit source includes is reached
            touched = {lrel, pp["v"][0][0], pp["v"][1][0][0]}
            for srel, s, e in base["sites"]:
                cpp = dst / srel
                if "src/" + srel in touched or cpp.suffix.lower() not in (".c", ".cpp"):
                    continue
                ls = pl.lines_of(cpp)
                hrel = posixpath.join(posixpath.dirname(srel), "zz_selftest_fn.h")
                (dst / hrel).write_text("\n".join(ls[s:e]) + "\n", encoding="utf-8", newline="\n")
                cpp.write_text("\n".join(ls[:s] + ['#include "zz_selftest_fn.h"'] + ls[e:]) + "\n", encoding="utf-8",
                               newline="\n")
                try:
                    _n, reach, sites, _p = neutral_locals(dst, [(dst / hrel, pl.lines_of(dst / hrel))], pdb, matched,
                                                          build.unit_map(build.UNITS))
                except pl.Refuse as x:
                    why["a header FUNCTION line: reached through its row's unit source"] = str(x)[:60]
                    return False
                return reach["bodies"] >= 1 and reach["noproc"] == 0 and any(r[0] == hrel for r in sites)
            raise pl.Refuse("no matched body to move into a header")
        ok("a header FUNCTION line: reached through its row's unit source", header_body)
        for k, lab, o in (("--label without --out refused", "zz", None), ("--out without --label refused", None, str(DOC))):
            ns = argparse.Namespace(src=None, rev=None, label=lab, out=o, self_test=False)
            results[k] = run(ns) == 2 and (DOC.read_bytes() if DOC.is_file() else None) == doc_before
        results["doc untouched"] = (DOC.read_bytes() if DOC.is_file() else None) == doc_before
    except StopIteration:
        raise pl.Refuse("no PDB name to plant")
    finally:
        shutil.rmtree(SCRATCH, ignore_errors=True)
    if SCRATCH.exists():
        raise pl.Refuse(f"scratch not deleted: {SCRATCH}")
    for k, good in results.items():
        print(f"control {k}: {'failed as expected' if good else 'DID NOT FAIL'}"
              + (f" ({why[k]})" if k in why else ""))
    n = sum(results.values())
    print(f"controls: {n} failed as expected of {len(results)}")
    return 0 if n == len(results) else 1


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--src", metavar="DIR", help="source root (default: src)")
    ap.add_argument("--rev", metavar="REV", help="census REV's committed src blobs, extracted under .run/<phase>/")
    ap.add_argument("--label", metavar="NAME", help="write this run's section (needs --out)")
    ap.add_argument("--out", metavar="P", help="file the --label section goes to (needs --label)")  # was default=DOC
    ap.add_argument("--self-test", action="store_true", help="planted controls on a scratch src copy; no doc written")
    a = ap.parse_args(argv)
    # 6.2 T5 (D139): the run holds the shared gate marker, as relink.py cut does
    with timing.step("readability_census", label=build.phase_id(),
                     marker="readability_census.py " + " ".join(argv)) as rec:
        rec.rc = run(a)
    return rec.rc


def out_refusal(a):  # 9.2.1 T7: --label and --out come together; the tracked doc is written only when named
    if a.label is not None and a.out is None:
        raise pl.Refuse("--label needs --out: --out .run/<phase>/<file> (by-close census, "
                        "docs/evidence/gen8/readability_by_close.md) or --out docs/evidence/readability.md")
    if a.out is not None and a.label is None:
        raise pl.Refuse("--out writes only a --label section; add --label NAME")


def run(a):  # was: main's body (6.2 T5)
    t0 = time.time()
    src = REV_SCRATCH / "src" if a.rev is not None else Path(a.src or REPO / "src").resolve()
    try:
        out_refusal(a)
        if a.rev is not None and (a.src is not None or a.self_test):
            raise pl.Refuse("--rev takes neither --src nor --self-test")
        ref, rev_head, tool_head = "HEAD", None, None
        if a.rev is not None:
            rev_head = git("rev-parse", "--verify", a.rev + "^{commit}")
            ref, tool_head = "REV", git("rev-parse", "HEAD")
            shutil.rmtree(REV_SCRATCH, ignore_errors=True)
            print(f"readability_census: {extract_src(rev_head, src)} files of {rev_head[:12]}:src -> "
                  f"{src.relative_to(REPO).as_posix()}")
        if not src.is_dir():
            raise pl.Refuse(f"missing src dir {src}")
        if a.label is not None and not re.fullmatch(r"[A-Za-z0-9_.-]+", a.label):
            raise pl.Refuse(f"label {a.label!r}: letters, digits, `_.-` only")
        ours = src == (REPO / "src").resolve()
        clean = "n/a (--rev: committed blobs)" if a.rev is not None else "n/a (--src elsewhere)"
        if a.label is not None and ours and not a.self_test:
            if git("status", "--porcelain", "--", "src"):
                raise pl.Refuse("src is dirty; commit it first or pass --src elsewhere")
            clean = "yes"
        matched = pl.matched_vas()
        pdb, xbe = pl.inputs()
        if a.self_test:
            return self_test(src, pdb, xbe, matched)
        c = census(src, pdb, xbe, matched)
        print_counts(c)
        if a.label is not None:
            out = Path(a.out)
            out.parent.mkdir(parents=True, exist_ok=True)
            old = out.read_text(encoding="utf-8") if out.is_file() else ""
            head = rev_head or git("rev-parse", "HEAD")
            body = section(c, a.label, head, git("rev-parse", head + ":src"), clean, ref, tool_head)
            out.write_text(merge_section(old, a.label, body), encoding="utf-8", newline="\n")
            print(f"readability_census: section {a.label} -> {out.as_posix()} "
                  f"(sha256 {hashlib.sha256(out.read_bytes()).hexdigest()[:12]})")
    except pl.Refuse as e:
        print(f"readability_census: REFUSED {e}", file=sys.stderr)
        return 2
    finally:
        if a.rev is not None:
            shutil.rmtree(REV_SCRATCH, ignore_errors=True)
    print(f"readability_census: ok, {time.time() - t0:.1f}s")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
