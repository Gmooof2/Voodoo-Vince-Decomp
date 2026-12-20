"""Matched-set list (1.5 T3): add entries to a matched-set TOML list and check them against built objects + retail XBE.

CLI: matched_set.py add --list P --symbol S [S ...]
     matched_set.py add --list P --emitter S --unit U --reason TEXT
     matched_set.py remove --list P --emitter S [--src DIR (default src)]
     matched_set.py check --list P --src DIR --objs DIR [--config P]
remove (6.2 T9, D127): deletes S's one [[emitter]] row (+ the blank line before), every other byte kept; refuses no
[[emitter]] row of S, or S's plain name (`?<name>@...`) word-bounded in non-comment code of a src .c/.cpp/.h/.hpp.
List entries: `[[function]] symbol, unit, va (int), size (int), xbe_sha1, body_sha1` (body_sha1 = sha1 of the retail
XBE bytes va..va+size; xbe_sha1 = config/check.retail_xbe.sha pin) and `[[emitter]] symbol, unit, reason` (a
scaffold symbol with no retail counterpart that its unit's obj may define). Hashes only, never bytes (D46).
add: va+size from config/retail/symbols.txt (exact name, func, unique, size set); unit = the one units.toml unit with
text_start <= va < text_end (edge_start/edge_end refuse only when both are ints; today they are edge classes);
appends to the file text (header kept). Refuses an XBE whose sha1 differs from the pin, duplicates, missing file.
3.4 T6.1: a name with no symbols.txt row falls back (add and check, _func_row) to config/retail/symbols_pin.txt:
exactly one sized `func` pin line, status disasm-verified with another func name at its VA (a fold alias, C0130) or
whose pin row passes tools/pin_rows.py (D118, 4.2 T5), or near-corr, or (D137, 5.5 T27) corr-verified tagged
proto-pdb-public+registerme-twin whose pin row passes; else refused with the reason. add of a near-corr pin also needs
(D155, 7.3 T12, _near_row; was: a `"lane": "near"` row of the symbol at that VA) exactly one
derived/candidates/candidates.jsonl row at that VA (any lane), the symbol's, its unit the one units.toml unit covering
the VA, and no other func name at the VA in symbols.txt or symbols_pin.txt; each failed condition its own `<symbol>
near-corr pin` reason (add-time only; check never reads it). One row per retail VA.
check: per function `xbe_sha1`, `size`, `body_sha1`, `defined`, `asm`; global `"*objects*"` -> `extra` (rules
eh-funclet, local-label, inline-copy; 5.1 T2 D124, 5.5 T12.c4 G6/I32: an `[[emitter]]` row passes only when its
symbol is a code symbol of its unit's obj (else `is stale`) and exactly one definition of it (`{` before `;`, any brace
depth) is found in the unit's source or a quoted header, a marked scaffold (depth 0, `pin_emit_*` under `//` lines
with `!FAKE:` and `scaffold`); else `has a hand-written body at <file>:<line>`, `has no hand spelling`, `has no marked
scaffold definition ...` or `has N marked scaffold definitions`; was: only an unmarked depth-0 body in the source
failed). `*objects*` also carries `inline-copy`, a report never judged (5.5 T12.c4, R5.5-003 S6): the inline-copy
extras with one sized func table row byte-compared to the retail XBE, `equal E, provisional P, differ D, refused R,
no-VA N (of K)` then the provisional, differing and refused copies by symbol, unit and VA (6.3 T12; was: counts only). `asm`: one preprocess per unique (source, flags), sorted, on WORKERS
threads, results by key (5.1 T2 O18; was: serial). Every layer reported (D51). `built` reconstructed from --src + --objs with
build.unit_map/unit_path/flags_of (no rebuild; obj = objs/<objname basename>).
Exit (D26): 0 all pass and N >= 1; 1 any fail; 2 refusal (stderr `matched_set: REFUSED <why>`).
Library: load(list_path) -> entries (dicts with `kind` "function"|"emitter"); check(entries, built, src_root) ->
{symbol: {check: verdict}, "*objects*": {"extra": verdict, "inline-copy": report}}; REQUIRED; is_done(row); Refuse.
"""
import argparse
import concurrent.futures
import contextlib
import hashlib
import io
import json
import re
import shutil
import struct
import sys
import tempfile
import tomllib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build  # noqa: E402
import byte_compare  # noqa: E402  4.5 T16.2.c4: _phase_run_dir (no cycle: it imports neither)
import coff_info  # noqa: E402
import msvc71  # noqa: E402
import vv_inputs  # noqa: E402
import xbe_info  # noqa: E402

REPO = vv_inputs.REPO
SYMBOLS = REPO / "config" / "retail" / "symbols.txt"
PINS = REPO / "config" / "retail" / "symbols_pin.txt"
CANDIDATES = REPO / "derived" / "candidates" / "candidates.jsonl"
UNITS = build.UNITS
SCRATCH = byte_compare._phase_run_dir()  # 4.5 T16.2.c4 (G15); was: REPO / ".run" / "1.5"
REQUIRED = ("xbe_sha1", "size", "body_sha1", "defined", "asm")
OBJECTS = "*objects*"
SCN_CNT_CODE, SCN_LNK_COMDAT, SEL_ANY = 0x20, 0x1000, 2
FIELDS = {"function": {"symbol": str, "unit": str, "va": int, "size": int, "xbe_sha1": str, "body_sha1": str},
          "emitter": {"symbol": str, "unit": str, "reason": str}}
HEX40 = re.compile(r"^[0-9a-f]{40}$")
ASM = re.compile(r"(?<![A-Za-z0-9_])_?_asm(?![A-Za-z0-9_])")
# 9.3 T6.c2 (K38, V8.4-R1): the one admitted asm, the whole pinned core-A helper member (asm_sqrt.md §c/§f); every
# token fixed, whitespace runs only flexible. _asm_verdict blanks it before ASM; provenance_lint exempts its lines.
PINNED_HELPER = (
    "__forceinline float ApproxLength() const { float f = x * x + y * y + z * z; float r; __asm { rsqrtss xmm0, f "
    "fld f movss r, xmm0 fld r fmul st, st(1) fldz fxch st(2) fcomip st, st(2) fcmovbe st, st(1) ffree st(1) } }")
PINNED = re.compile(r"(?<![A-Za-z0-9_])" + r"\s+".join(re.escape(t) for t in PINNED_HELPER.split())
                    + r"(?![A-Za-z0-9_])")


# 9.4 T6.c1 (G2, D165): scope of an admitted occurrence. MASK: comments, string/char literals and `#` directive
# lines (with `\` continuations), blanked to spaces in a same-length copy; an opener's head is that copy's text after
# the previous `;`, `{` or `}`, whitespace collapsed.
MASK = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|^[ \t]*#(?:[^\n]*\\\n)*[^\n]*',
                  re.S | re.M)
VECTOR3_HEAD = re.compile(r"(?:struct|class) Vector3(?: ?:(?!:)[\w ,:<>]*)?")  # `: base` list; never `Vector3::`
NAMESPACE_HEAD = re.compile(r"namespace(?: [A-Za-z_]\w*)?")


def blank_pinned(text):
    """9.3 T6.c2 (K38): text with each admitted PINNED occurrence's non-newline chars replaced by spaces (line count
    kept). 9.4 T6.c1 (G2, D165): admitted = its innermost open `{` opens a `struct`/`class Vector3` body (optional
    `: base` list) and every outer open `{` opens a namespace (named or anonymous); any other occurrence is left, so
    ASM / FORCEINLINE hit it. Matched on the MASK copy, the same spans blanked in text. An unbalanced brace scan
    blanks nothing (fail closed). was: every PINNED occurrence, wherever it stood."""
    if "ApproxLength" not in text:
        return text
    masked = MASK.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), text)
    spans = [m.span() for m in PINNED.finditer(masked)]
    if not spans:
        return text
    stack, admitted, sep, k = [], [], 0, 0
    for m in re.finditer(r"[{};]", masked):
        while k < len(spans) and spans[k][0] < m.start():
            if stack and VECTOR3_HEAD.fullmatch(stack[-1]) and all(NAMESPACE_HEAD.fullmatch(h) for h in stack[:-1]):
                admitted.append(spans[k])
            k += 1
        c = m.group(0)
        if c == "{":
            stack.append(" ".join(masked[sep:m.start()].split()))
        elif c == "}":
            if not stack:
                return text
            stack.pop()
        sep = m.end()
    if stack:
        return text
    out = list(text)
    for a, b in admitted:
        out[a:b] = re.sub(r"[^\n]", " ", text[a:b])
    return "".join(out)
INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"')  # 5.5 T12.c4: as provenance_lint.INCLUDE
LITERAL = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'')
FUNCLET = re.compile(r"^(?:__ehhandler\$(.+)|__(?:unwindfunclet|catch|tryend)\$(.+)\$\d+)$")
LOCAL_LABEL = re.compile(r"^\$L\d+$")
WORKERS = 8  # 5.1 T2 (O18): asm preprocess threads; a fixed constant, never tuned per run
SCAFFOLD_PREFIX = "pin_emit_"  # 5.1 T2 (D124): a marked scaffold's name prefix
IDENT = re.compile(r"[A-Za-z_]\w*")


class Refuse(Exception):
    pass


def is_done(row):
    """D28: the single done function. True iff every REQUIRED check is present and every verdict is "pass"."""
    v = row.get("verdicts", {})
    return all(k in v for k in REQUIRED) and all(x == "pass" for x in v.values())


def _parse(list_path):
    p = Path(list_path)
    if not p.is_file():
        raise Refuse(f"missing list {p}")
    try:
        doc = tomllib.loads(p.read_text(encoding="utf-8"))
    except tomllib.TOMLDecodeError as e:
        raise Refuse(f"list {p} is not TOML: {e}")
    entries, syms, vas = [], set(), set()
    for kind, fields in FIELDS.items():
        for i, e in enumerate(doc.get(kind, [])):
            for f, t in fields.items():
                if f not in e:
                    raise Refuse(f"{kind} {i + 1}: missing field {f}")
                if not isinstance(e[f], t) or isinstance(e[f], bool):
                    raise Refuse(f"{kind} {i + 1}: field {f} is not {t.__name__}")
            if kind == "function" and not (HEX40.match(e["xbe_sha1"]) and HEX40.match(e["body_sha1"])):
                raise Refuse(f"function {e['symbol']}: xbe_sha1/body_sha1 not 40 lowercase hex")
            if e["symbol"] in syms:
                raise Refuse(f"duplicate symbol {e['symbol']}")
            syms.add(e["symbol"])
            if kind == "function":
                if e["va"] in vas:
                    raise Refuse(f"duplicate va 0x{e['va']:08X}")
                vas.add(e["va"])
            entries.append({"kind": kind, **{f: e[f] for f in fields}})
    return entries


def load(list_path):
    """-> entries (functions then emitters; each has `kind`). Refuse: missing file, zero functions, dup, bad field."""
    entries = _parse(list_path)
    if not any(e["kind"] == "function" for e in entries):
        raise Refuse(f"list {list_path} has no [[function]] entry")
    return entries


def _symbols():
    rows = {}
    for line in SYMBOLS.read_text(encoding="utf-8").splitlines():
        p = line.split()
        if not p or p[0].startswith("#") or len(p) < 6:
            continue
        rows.setdefault(" ".join(p[3:-2]), []).append({"va": int(p[0], 16), "kind": p[1],
                                                         "size": None if p[2] == "-" else int(p[2], 16)})
    return rows


def _pins():
    """-> {name: [{va, kind, size, tag, status}]} of symbols_pin.txt (format as symbols.txt; status = last field, tag
    the one before it: 5.5 T27, the twin route of _pin_row)."""
    rows = {}
    for line in PINS.read_text(encoding="utf-8").splitlines():
        p = line.split()
        if not p or p[0].startswith("#") or len(p) < 6:
            continue
        rows.setdefault(" ".join(p[3:-2]), []).append({"va": int(p[0], 16), "kind": p[1], "status": p[-1],
                                                         "size": None if p[2] in ("-", "0") else int(p[2], 16),
                                                         "tag": p[-2]})  # 5.5 T27
    return rows


TWIN_TAG = "proto-pdb-public+registerme-twin"  # D137 (5.5 T27): the one corr-verified tag _pin_row admits


def _pin_row(rows, pins, symbol, cfg=None):
    """3.4 T6.1: -> (va, size, status) of `symbol`'s one sized func pin line, status near-corr, or disasm-verified with
    another func name at the same VA in symbols.txt or the pins (a fold alias, C0130), or (D118, 4.2 T5) disasm-verified
    sole name whose pin row passes the pin-row check (pin_rows.row_ok is True, under cfg: the gate's config, 4.5
    T16.2.c4), or (D137, 5.5 T27) corr-verified with tag TWIN_TAG whose pin row passes the pin-row check; every other
    corr-verified pin stays refused; else a reason string."""
    fs = [r for r in pins.get(symbol, []) if r["kind"] == "func"]
    if not fs:
        return f"{symbol} not in symbols.txt or symbols_pin.txt"
    if len(fs) != 1:
        return f"{symbol} has {len(fs)} symbols_pin.txt func lines"
    r = fs[0]
    twin = r["status"] == "corr-verified" and r.get("tag") == TWIN_TAG  # D137 (5.5 T27)
    # was: if r["status"] not in ("disasm-verified", "near-corr"):
    if r["status"] not in ("disasm-verified", "near-corr") and not twin:
        return (f"{symbol} pin status {r['status']} (need disasm-verified fold alias, near-corr, or corr-verified "
                f"{TWIN_TAG})")
    if r["size"] is None:
        return f"{symbol} pin has no size in symbols_pin.txt"
    if twin:
        import pin_rows  # noqa: PLC0415  lazy, pin_rows imports this module
        ok = pin_rows.row_ok(symbol, cfg)
        if ok is not True:  # D137: the twin route is admitted only on a passing pin row
            return f"{symbol} pin corr-verified {TWIN_TAG}: pin-row check: {ok}"
    if r["status"] == "disasm-verified" and not any(
            n != symbol and any(x["kind"] == "func" and x["va"] == r["va"] for x in xs)
            for tab in (rows, pins) for n, xs in tab.items()):
        import pin_rows  # noqa: PLC0415  D118 (4.2 T5): lazy, pin_rows imports this module
        ok = pin_rows.row_ok(symbol, cfg)  # 4.5 T16.2.c4 (G15); was: row_ok(symbol), the default config
        if ok is not True:  # D118: the pin-row check (D119) guards the sole name; an unruled pin stays refused
            return (f"{symbol} pin disasm-verified with no other func name at 0x{r['va']:08X}: not a fold alias, "
                    f"pin-row check: {ok}")
    return r["va"], r["size"], r["status"]


def _func_row(rows, symbol, pins=None, cfg=None):
    """-> (va, size, status) of the unique func row of `symbol` (status "symbols.txt" for a symbols.txt row; else
    the symbols_pin.txt fallback, _pin_row), or a reason string."""
    rs = rows.get(symbol, [])
    fs = [r for r in rs if r["kind"] == "func"]
    if not rs:
        return _pin_row(rows, _pins() if pins is None else pins, symbol, cfg)
    if len(rs) != 1 or len(fs) != 1:
        return f"{symbol} has {len(rs)} symbols.txt rows ({len(fs)} func)"
    if fs[0]["size"] is None:
        return f"{symbol} has no size in symbols.txt"
    return fs[0]["va"], fs[0]["size"], "symbols.txt"


def _near_row(symbol, va, rows, pins, units):
    """D155 (7.3 T12), add-time only (never check/gate): None when the near-corr pin `symbol` at va may be added, else
    the reason. Admits only when candidates.jsonl holds exactly one row at va (any lane; was: a `"lane": "near"` row of
    symbol at va, _near_lane), that row is symbol's, its unit is the one units.toml unit whose text range covers va,
    and no other func name sits at va in symbols.txt (rows) or symbols_pin.txt (pins). Checked in that order."""
    cs = []
    if CANDIDATES.is_file():
        cs = [c for c in (json.loads(x) for x in CANDIDATES.read_text(encoding="utf-8").splitlines() if x.strip())
              if c.get("va") == va]
    mine = [c for c in cs if c.get("symbol") == symbol]
    if len(mine) != len(cs):
        return f"{symbol} near-corr pin: {CANDIDATES.name} has a row of another symbol at 0x{va:08X}"
    if len(mine) != 1:
        return f"{symbol} near-corr pin has {len(mine)} {CANDIDATES.name} rows of it at 0x{va:08X} (need 1)"
    us = [u.get("name") for u in units if isinstance(u.get("text_start"), int) and isinstance(u.get("text_end"), int)
          and u["text_start"] <= va < u["text_end"]]
    if len(us) != 1 or any(c.get("unit") != us[0] for c in mine):
        return f"{symbol} near-corr pin: {CANDIDATES.name} row unit is not the one units.toml unit covering 0x{va:08X}"
    if any(n != symbol and any(x["kind"] == "func" and x["va"] == va for x in xs)
           for tab in (rows, pins) for n, xs in tab.items()):
        return f"{symbol} near-corr pin: another func name at 0x{va:08X} in symbols.txt or symbols_pin.txt"
    return None


def _units():
    return tomllib.loads(UNITS.read_text(encoding="utf-8")).get("unit", [])


def _xbe(config=None):
    """-> (pin, xbe bytes, parsed xbe); Refuse when the XBE sha1 differs from the pin."""
    pin = coff_info.pinned_sha()
    if not pin:
        raise Refuse(f"no retail_xbe pin in {coff_info.PIN}")
    xp = vv_inputs.input_path("retail_xbe", cfg=vv_inputs.load_config(config))
    xb = xp.read_bytes()
    got = hashlib.sha1(xb).hexdigest()
    if got != pin:
        raise Refuse(f"XBE sha1 {got} != pinned {pin}")
    try:
        return pin, xb, xbe_info.parse_xbe(xb)
    except xbe_info.NotXbe as e:
        raise Refuse(f"XBE unparseable: {e}")


def _body_sha1(xb, x, va, size):
    off = xbe_info.va_to_off(x, va)
    if off is None or xbe_info.va_to_off(x, va + size - 1) != off + size - 1:
        return None
    return hashlib.sha1(xb[off:off + size]).hexdigest()


def _toml_str(s):
    return '"' + s.replace("\\", "\\\\").replace('"', '\\"') + '"'


def add_function(list_path, symbol, config=None):
    entries = _parse(list_path)
    if any(e["symbol"] == symbol for e in entries):
        raise Refuse(f"{symbol} already in {list_path}")
    r = _func_row(_symbols(), symbol)
    if isinstance(r, str):
        raise Refuse(r)
    va, size, status = r
    # was: if status == "near-corr" and not _near_lane(symbol, va): Refuse(... has no lane near row ...) (D155, 7.3 T12)
    if status == "near-corr" and (why := _near_row(symbol, va, _symbols(), _pins(), _units())):
        raise Refuse(why)
    if any(e.get("va") == va for e in entries):
        raise Refuse(f"va 0x{va:08X} already in {list_path}")
    us = [u for u in _units() if isinstance(u.get("text_start"), int) and isinstance(u.get("text_end"), int)
          and u["text_start"] <= va < u["text_end"]]
    if len(us) != 1:
        raise Refuse(f"va 0x{va:08X} lies in {len(us)} units (need 1)")
    u = us[0]
    es, ee = u.get("edge_start"), u.get("edge_end")
    if isinstance(es, int) and isinstance(ee, int) and es <= va < ee:
        raise Refuse(f"va 0x{va:08X} inside unit {u['name']} edge 0x{es:08X}..0x{ee:08X}")
    pin, xb, x = _xbe(config)
    body = _body_sha1(xb, x, va, size)
    if body is None:
        raise Refuse(f"va 0x{va:08X}+0x{size:X} not mapped in the XBE")
    _append(list_path, "function", [("symbol", _toml_str(symbol)), ("unit", _toml_str(u["name"])),
                                    ("va", f"0x{va:08X}"), ("size", f"0x{size:X}"),
                                    ("xbe_sha1", _toml_str(pin)), ("body_sha1", _toml_str(body))])
    return u["name"], va, size


def add_functions(list_path, symbols, config=None):
    """6.3 T12 (F1): add_function for each symbol in order, in one process (pin_rows' _STATE built once): the list's
    bytes and each refusal equal those of one call per symbol. -> [(symbol, (unit, va, size) | Refuse)]. 6.3 T21: the
    cached State (key None, _func_row's row_ok) reads the list once; after an append it is rebuilt before the next
    symbol whose pin row routes "bracket" (its anchors are matched functions, so a row added in the batch may anchor it;
    every other route reads no list entry)."""
    out = []
    dirty = False  # an append since pin_rows' cached State was built
    for s in symbols:
        st = sys.modules["pin_rows"]._STATE if "pin_rows" in sys.modules else {}
        if dirty and None in st:  # was: the State built once for the whole batch (stale anchors, T21)
            rs = st[None].by_row_name.get(s, [])
            if rs and rs[0].get("cls") and rs[0]["cls"][1] == "bracket":
                st.pop(None)
                dirty = False
        try:
            out.append((s, add_function(list_path, s, config)))
            pr = sys.modules.get("pin_rows")
            dirty = dirty or (pr is not None and None in pr._STATE)  # a State built later reads this append
        except Refuse as e:
            out.append((s, e))
    return out


def add_emitter(list_path, symbol, unit, reason):
    entries = _parse(list_path)
    if any(e["symbol"] == symbol for e in entries):
        raise Refuse(f"{symbol} already in {list_path}")
    if symbol in _symbols():
        raise Refuse(f"{symbol} is a retail symbol (symbols.txt), not an emitter")
    if not any(u.get("name") == unit for u in _units()):
        raise Refuse(f"unit {unit} not in {UNITS.name}")
    _append(list_path, "emitter", [("symbol", _toml_str(symbol)), ("unit", _toml_str(unit)),
                                   ("reason", _toml_str(reason))])


def remove_emitter(list_path, symbol, src_root="src"):
    """6.2 T9 (D127): delete `symbol`'s one [[emitter]] row (its lines + the blank line before), every other byte kept.
    Refuse: no [[emitter]] row of `symbol` (a [[function]] row included); its plain name (`?<name>@...`, else the
    symbol less a leading `_`) word-bounded in non-comment code of a src .c/.cpp/.h/.hpp (the scaffold still there)."""
    entries = _parse(list_path)
    if not any(e["kind"] == "emitter" and e["symbol"] == symbol for e in entries):
        raise Refuse(f"{symbol} has no [[emitter]] row in {list_path}")
    m = re.match(r"\?([A-Za-z_]\w*)@", symbol)
    name = m.group(1) if m else symbol[1:] if symbol.startswith("_") else symbol
    word = re.compile(rf"(?<![A-Za-z0-9_]){re.escape(name)}(?![A-Za-z0-9_])")
    src_root = Path(src_root)
    if not src_root.is_dir():
        raise Refuse(f"missing src root {src_root}")
    for s in sorted((p for p in src_root.rglob("*") if p.is_file() and p.suffix.lower() in (".c", ".cpp", ".h", ".hpp")),
                    key=lambda p: p.relative_to(src_root).as_posix()):
        lines = s.read_text(encoding="utf-8", errors="replace").splitlines()
        for i, (_d, code) in enumerate(_code_depths(lines)):
            if word.search(code):
                raise Refuse(f"scaffold still in src: {s.relative_to(src_root).as_posix()}:{i + 1}")
    p = Path(list_path)
    lines = p.read_text(encoding="utf-8").split("\n")
    hits = [i for i in range(len(lines) - 1)
            if lines[i] == "[[emitter]]" and lines[i + 1] == f"symbol = {_toml_str(symbol)}"]
    if len(hits) != 1:
        raise Refuse(f"{symbol}: {len(hits)} `[[emitter]]` + `symbol = ...` line pairs in {list_path} (need 1)")
    a = e = hits[0]
    while e + 1 < len(lines) and lines[e + 1].strip() and not lines[e + 1].startswith("["):
        e += 1
    if a > 0 and not lines[a - 1].strip():
        a -= 1
    p.write_text("\n".join(lines[:a] + lines[e + 1:]), encoding="utf-8", newline="\n")
    left = _parse(list_path)
    if len(left) != len(entries) - 1 or any(x["symbol"] == symbol for x in left):
        raise Refuse(f"{symbol}: removal left {len(left)} rows of {len(entries)} (list written; check it)")


def _append(list_path, kind, kv):
    p = Path(list_path)
    text = p.read_text(encoding="utf-8")
    if text and not text.endswith("\n"):
        text += "\n"
    text += f"\n[[{kind}]]\n" + "".join(f"{k} = {v}\n" for k, v in kv)
    p.write_text(text, encoding="utf-8", newline="\n")


def _obj_symbols(obj):
    """-> [(name, class, section, section chars, comdat selection or None)] of non-section symbols with section > 0.
    coff_info.parse skips aux records; the section-definition aux (format 5) is read here: Selection = aux byte 14."""
    d = Path(obj).read_bytes()
    c = coff_info.parse(d)
    symptr = struct.unpack_from("<I", d, 8)[0]
    secs = c["sections"]

    def is_secdef(y):
        return (y["aux"] and y["class"] == coff_info.SC_STATIC and y["value"] == 0 and y["section"] > 0
                and y["name"] == secs[y["section"] - 1]["name"])
    sel = {}
    for y in c["symbols"].values():
        if is_secdef(y):
            sel.setdefault(y["section"], d[symptr + 18 * (y["index"] + 1) + 14])
    out = []
    for y in c["symbols"].values():
        if y["section"] > 0 and not is_secdef(y):
            ch = secs[y["section"] - 1]["chars"]
            out.append((y["name"], y["class"], y["section"], ch, sel.get(y["section"]) if ch & SCN_LNK_COMDAT else None))
    return out


def _asm_verdict(src, flags, bindir, src_root):
    SCRATCH.mkdir(parents=True, exist_ok=True)
    tmp = Path(tempfile.mkdtemp(prefix="matched_set-", dir=SCRATCH))
    try:
        out = tmp / "pp.i"
        ok, codes, text = msvc71.preprocess(bindir, src, flags + build.src_include(src_root), out, scratch=tmp)  # 6.2 T8
        if not ok:
            return f"fail: preprocess failed {codes} {text[:200]}"
        body = LITERAL.sub('""', out.read_text(encoding="utf-8", errors="replace"))
        body = blank_pinned(body)  # 9.3 T6.c2 (K38, V8.4-R1): the pinned helper only; was: no strip
        hits = [i + 1 for i, l in enumerate(body.splitlines()) if ASM.search(l)]
        return f"fail: __asm/_asm in preprocessed source at line(s) {hits[:10]}" if hits else "pass"
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def _hand_spelling(symbol):
    """5.1 T2: -> (regex of a hand-written definition's name, function name) or None (no hand spelling).
    `_name` / `@name@N` -> name; `?name@B@A@@...` -> A::B::name (bare name when no scope); `??0X@` X::X, `??1X@`
    X::~X, `??4X@` X::operator=; any other `??` name, or a scope that is not a plain identifier -> None."""
    if symbol.startswith("??"):
        m = re.match(r"^\?\?([014])([A-Za-z_]\w*)@", symbol)
        if not m:
            return None
        x = re.escape(m.group(2))
        tail = {"0": x, "1": r"~\s*" + x, "4": r"operator\s*="}[m.group(1)]
        return r"(?<![\w:~])" + x + r"\s*::\s*" + tail + r"\s*\(", m.group(2)
    if symbol.startswith("?"):
        parts = symbol[1:].split("@@", 1)[0].split("@")
        if not all(IDENT.fullmatch(p) for p in parts):
            return None
        name = parts[0]
        return r"(?<![\w:~])" + r"\s*::\s*".join(map(re.escape, parts[:0:-1] + [name])) + r"\s*\(", name
    m = re.match(r"^[_@]([A-Za-z_]\w*?)(?:@\d+)?$", symbol)
    return (r"(?<![\w:~])" + re.escape(m.group(1)) + r"\s*\(", m.group(1)) if m else None


def _code_depths(lines):
    """-> [(brace depth before the line, its code with comments blanked and literals emptied)] per line (as
    provenance_lint.code_depths; local: provenance_lint imports this module)."""
    out, depth, inblock = [], 0, False
    for line in lines:
        start, buf, j = depth, [], 0
        while j < len(line):
            if inblock:
                e = line.find("*/", j)
                inblock, j = (True, len(line)) if e < 0 else (False, e + 2)
                continue
            ch = line[j]
            if ch in "\"'":
                k = j + 1
                while k < len(line) and line[k] != ch:
                    k += 2 if line[k] == "\\" else 1
                buf.append(ch + ch)
                j = k + 1
            elif line.startswith("//", j):
                break
            elif line.startswith("/*", j):
                inblock, j = True, j + 2
            else:
                depth += (ch == "{") - (ch == "}")
                buf.append(ch)
                j += 1
        out.append((start, "".join(buf)))
    return out


def _hand_defs(text, symbol):
    """5.5 T12.c4 (G6, I32; was _hand_body, 5.1 T2 D124: the first unmarked definition at depth 0, None when none or
    no spelling) -> None when symbol has no hand spelling, else [(1-based line, marked)] of every definition of it in
    text at ANY brace depth (`extern "C" {`, `namespace X {` included). A definition: a name hit on a non-`#` code line
    whose following code reaches `{` before `;`. marked: brace depth 0, name `pin_emit_*`, and the contiguous `//`
    lines directly above hold `!FAKE:` and `scaffold`."""
    sp = _hand_spelling(symbol)
    if sp is None:
        return None
    rx, name = re.compile(sp[0]), sp[1]
    lines = text.splitlines()
    code = _code_depths(lines)
    out = []
    for i, (depth, c) in enumerate(code):
        if c.lstrip().startswith("#"):
            continue
        for m in rx.finditer(c):
            # was: `continue` when the depth below was non-zero (a wrapped body was never seen)
            at = depth + c[:m.start()].count("{") - c[:m.start()].count("}")
            rest = [c[m.end():]] + [cc for _d, cc in code[i + 1:]]
            hit = next((ch for r in rest for ch in r if ch in "{;"), None)
            if hit != "{":
                continue
            j, above = i - 1, []
            while j >= 0 and lines[j].strip().startswith("//"):
                above.append(lines[j])
                j -= 1
            note = " ".join(above)
            out.append((i + 1, not at and name.startswith(SCAFFOLD_PREFIX) and "!FAKE:" in note and "scaffold" in note))
    return out


def _quoted_headers(path, src_root, seen=None):
    """5.5 T12.c4: files reachable from path through `#include "..."` (6.2 T8: build.resolve_include, beside the
    including file then src_root; was: beside the including file only), sorted (as provenance_lint.quoted_headers;
    local: provenance_lint imports this module)."""
    seen = set() if seen is None else seen
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        m = INCLUDE.match(line)
        if m:
            h = build.resolve_include(path, m.group(1), src_root)
            h = h.resolve() if h is not None else None
            if h is not None and h not in seen:
                seen.add(h)
                _quoted_headers(h, src_root, seen)
    return sorted(seen)


def _emitter_verdict(e, b, objsyms, src_root):
    """5.5 T12.c4 (G6, I32): None when the [[emitter]] row e passes on built row b, else its cause. Passes only when
    its symbol is a code symbol of b's obj (else stale) and exactly one definition of it is found in b's source or a
    quoted header, a marked scaffold (_hand_defs). was (5.1 T2): fail only on an unmarked depth-0 body in the source;
    no spelling, no definition, a header or a wrapped body passed."""
    s, o = e["symbol"], Path(b["obj"]).name
    head = f"[[emitter]] {s} ({o})"
    if not any(n == s and ch & SCN_CNT_CODE for n, _c, _s, ch, _sel in objsyms[str(b["obj"])]):
        return f"{head} is stale: not defined as code in {o}"
    root = Path(src_root).resolve()
    src = (root / b["source"]).resolve()
    defs = []
    for p in [src] + [h for h in _quoted_headers(src, root) if h != src]:
        d = _hand_defs(p.read_text(encoding="utf-8", errors="replace"), s)
        if d is None:
            return f"{head} has no hand spelling (no marked scaffold can be found)"
        rel = p.relative_to(root).as_posix() if p.is_relative_to(root) else p.as_posix()
        defs += [(f"{rel}:{ln}", mk) for ln, mk in d]
    hand = [at for at, mk in defs if not mk]
    if hand:
        return f"{head} has a hand-written body at {hand[0]}"
    if not defs:
        return f"{head} has no marked scaffold definition in its source or quoted headers"
    if len(defs) != 1:
        return f"{head} has {len(defs)} marked scaffold definitions (need 1): {', '.join(at for at, _m in defs)}"
    return None


def _inline_report(copies, rows, pins, xb, x):
    """5.5 T12.c4 (R5.5-003 S6), report only, never a verdict: copies [(obj, name, unit)] of `inline-copy` extras; one
    with exactly one sized func row (symbols.txt + symbols_pin.txt) is byte-compared (byte_compare.compare, the gate's
    SYMTABS names) against the retail XBE at that VA -> `equal E, provisional P, differ D, refused R, no-VA N (of K)`
    (provisional: equal outside masked unresolved-reloc fields; refused: byte_compare.Refuse, e.g. an extent != the
    listed size), then `; provisional: <symbol> <unit> 0x<va>, ...`, `; differ: ...` and `; refused: ... (<why>)`, each
    sorted by (unit, symbol, va), when any (6.3 T12, I90; was: counts only, provisional and refused in differ)."""
    eq = nva = 0
    pv, df, rf = [], [], []
    byname = None
    for obj, n, unit in copies:
        fs = {(r["va"], r["size"]) for r in rows.get(n, []) + pins.get(n, []) if r["kind"] == "func" and r["size"]}
        if len(fs) != 1:
            nva += 1
            continue
        if byname is None:
            byname, _c = coff_info.load_names([SYMBOLS, PINS])
        va, size = next(iter(fs))
        try:
            with contextlib.redirect_stdout(io.StringIO()):
                v, _m, _n = byte_compare.compare(obj, n, va, byname, xb, x, size)
        except byte_compare.Refuse as e:
            rf.append((unit, n, va, str(e).replace(f" of {n} ", " ")))
            continue
        if v == "match":
            eq += 1
        else:
            (pv if v == "provisional" else df).append((unit, n, va, v))
    out = (f"equal {eq}, provisional {len(pv)}, differ {len(df)}, refused {len(rf)}, no-VA {nva} "
           f"(of {len(copies)})")
    if pv:
        out += "; provisional: " + ", ".join(f"{n} {u} 0x{va:08X}" for u, n, va, _v in sorted(pv))
    if df:
        out += "; differ: " + ", ".join(f"{n} {u} 0x{va:08X}" for u, n, va, _v in sorted(df))
    if rf:
        out += "; refused: " + ", ".join(f"{n} {u} 0x{va:08X} ({why})" for u, n, va, why in sorted(rf))
    return out


def check(entries, built, src_root, config=None):
    """-> {symbol: {check: verdict}, "*objects*": {"extra": verdict, "inline-copy": report}}; verdict "pass" or
    "fail: <why>"; the inline-copy report is never a verdict (5.5 T12.c4)."""
    pin, xb, x = _xbe(config)
    rows, pins = _symbols(), _pins()
    bindir = Path(vv_inputs.load_config(config)["msvc71_dir"])
    byunit = {}
    for b in built:
        byunit.setdefault(b["unit"], []).append(b)
    objsyms = {str(b["obj"]): _obj_symbols(b["obj"]) for b in built}
    funcs = [e for e in entries if e["kind"] == "function"]
    emits = [e for e in entries if e["kind"] == "emitter"]
    res = {}  # was: asm_cache, res = {}, {}
    # 5.1 T2 (O18): every unique (source, flags) of a one-obj unit, sorted, preprocessed on WORKERS threads; each
    # verdict is read back by its key (a dict of futures by key), never by completion order; no cache across runs
    keys = sorted({(b["source"], b["flags"]) for e in funcs if len(byunit.get(e["unit"], [])) == 1
                   for b in byunit[e["unit"]]}, key=lambda k: (str(k[0]), k[1]))
    with concurrent.futures.ThreadPoolExecutor(WORKERS) as ex:
        futs = {k: ex.submit(_asm_verdict, Path(src_root) / k[0], k[1].split(), bindir, src_root) for k in keys}
    asm = {k: f.result() for k, f in futs.items()}
    for e in funcs:
        v, s = {}, e["symbol"]
        v["xbe_sha1"] = "pass" if e["xbe_sha1"] == pin else f"fail: xbe_sha1 {e['xbe_sha1']} != pin {pin}"
        r = _func_row(rows, s, pins, config)
        if isinstance(r, str):
            v["size"] = v["body_sha1"] = f"fail: {r}"
        else:
            va, size, _ = r
            v["size"] = ("pass" if (e["va"], e["size"]) == (va, size) else
                         f"fail: list va 0x{e['va']:08X} size 0x{e['size']:X} != symbols.txt 0x{va:08X} 0x{size:X}")
            body = _body_sha1(xb, x, va, size)
            v["body_sha1"] = "pass" if body == e["body_sha1"] else f"fail: body_sha1 {e['body_sha1']} != XBE {body}"
        bs = byunit.get(e["unit"], [])
        if len(bs) != 1:
            v["defined"] = v["asm"] = f"fail: unit {e['unit']} has {len(bs)} built objs (need 1)"
        else:
            b = bs[0]
            v["defined"] = ("pass" if any(n == s for n, *_ in objsyms[str(b["obj"])]) else
                            f"fail: {s} not defined in {Path(b['obj']).name}")
            v["asm"] = asm[(b["source"], b["flags"])]
            # was: key = (b["source"], b["flags"]); if key not in asm_cache: asm_cache[key] = _asm_verdict(
            #     Path(src_root) / b["source"], b["flags"].split(), bindir); v["asm"] = asm_cache[key]  (serial)
        res[s] = v
    listed = {(e["unit"], e["symbol"]) for e in funcs + emits}
    names = {e["symbol"] for e in funcs}
    offenders, copies = [], []
    for b in built:
        for n, cls, _sec, ch, sel in objsyms[str(b["obj"])]:
            if not ch & SCN_CNT_CODE or (b["unit"], n) in listed:
                continue
            m = FUNCLET.match(n)
            if cls == coff_info.SC_STATIC and m and (m.group(1) or m.group(2)) in names:
                continue  # eh-funclet
            if cls == coff_info.SC_STATIC and LOCAL_LABEL.match(n):
                continue  # local-label
            if sel == SEL_ANY:
                copies.append((b["obj"], n, b["unit"]))  # 6.3 T12: the unit too; was: (b["obj"], n)
                continue  # inline-copy
            offenders.append(f"{Path(b['obj']).name}:{n}")
    hand = []  # 5.1 T2 (D124): an [[emitter]] row is only compiler-emitted code or a marked scaffold
    for e in emits:
        bs = byunit.get(e["unit"], [])
        if not bs:  # 5.5 T12.c4: was: no built obj, no check (pass)
            hand.append(f"[[emitter]] {e['symbol']} is stale: unit {e['unit']} has no built obj")
        for b in bs:
            why = _emitter_verdict(e, b, objsyms, src_root)  # 5.5 T12.c4 (G6, I32); was: _hand_body, source only
            if why:
                hand.append(why)
    fails = ([f"unlisted code symbol(s) {', '.join(offenders)}"] if offenders else []) + hand
    res[OBJECTS] = {"extra": "pass" if not fails else "fail: " + "; ".join(fails),
                    "inline-copy": _inline_report(copies, rows, pins, xb, x)}  # 5.5 T12.c4 (S6): report, never judged
    # was: {"extra": "pass" if not offenders else f"fail: unlisted code symbol(s) {', '.join(offenders)}"}
    return res


def built_from(src_root, objs):
    """Reconstruct build.build() rows from a source tree + an obj dir (no rebuild); objs missing on disk are skipped."""
    src_root, objs = Path(src_root).resolve(), Path(objs).resolve()
    if not src_root.is_dir():
        raise Refuse(f"missing src root {src_root}")
    if not objs.is_dir():
        raise Refuse(f"missing objs dir {objs}")
    umap = build.unit_map(UNITS)
    out = []
    for s in sorted((p for p in src_root.rglob("*") if p.is_file() and p.suffix.lower() in (".c", ".cpp")),
                    key=lambda p: p.relative_to(src_root).as_posix()):
        rel = s.relative_to(src_root).as_posix()
        us = umap.get(rel.lower(), [])
        if len(us) != 1:
            raise Refuse(f"{rel} maps to {len(us)} units")
        obj = objs / (rel.rsplit(".", 1)[0] + ".obj")  # 5.1 T4.c2 (build's rule); was: objs / <objname basename>
        if obj.is_file():
            out.append({"unit": us[0]["name"], "source": rel, "obj": obj, "flags": " ".join(build.flags_of(us[0]))})
    return out


def main(argv):
    ap = argparse.ArgumentParser(prog="matched_set.py", description=__doc__.splitlines()[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    a = sub.add_parser("add", help="append a [[function]] (--symbol) or [[emitter]] (--emitter --unit --reason)")
    a.add_argument("--list", required=True)
    g = a.add_mutually_exclusive_group(required=True)
    g.add_argument("--symbol", nargs="+")  # 6.3 T12 (F1): one or more; was: one
    g.add_argument("--emitter")
    a.add_argument("--unit")
    a.add_argument("--reason")
    a.add_argument("--config")
    rm = sub.add_parser("remove", help="delete one [[emitter]] row (--emitter) whose scaffold is gone from --src")
    rm.add_argument("--list", required=True)
    rm.add_argument("--emitter", required=True)
    rm.add_argument("--src", default="src")
    c = sub.add_parser("check", help="check every listed function against built objs + the retail XBE")
    c.add_argument("--list", required=True)
    c.add_argument("--src", required=True)
    c.add_argument("--objs", required=True)
    c.add_argument("--config")
    args = ap.parse_args(argv)
    try:
        if args.cmd == "add":
            if args.symbol:  # 6.3 T12 (F1): each symbol in order; any refusal -> rc 2 after the rest are tried
                bad = 0
                for s, r in add_functions(args.list, args.symbol, args.config):
                    if isinstance(r, Refuse):
                        print(f"matched_set: REFUSED {r}", file=sys.stderr)
                        bad += 1
                    else:
                        print(f"added {s} unit {r[0]} va 0x{r[1]:08X} size 0x{r[2]:X}")
                return 2 if bad else 0
                # was: unit, va, size = add_function(args.list, args.symbol, args.config); print(added ...)
            else:
                if not args.unit or not args.reason:
                    raise Refuse("--emitter needs --unit and --reason")
                add_emitter(args.list, args.emitter, args.unit, args.reason)
                print(f"added emitter {args.emitter} unit {args.unit}")
            return 0
        if args.cmd == "remove":  # 6.2 T9
            remove_emitter(args.list, args.emitter, args.src)
            print(f"removed emitter {args.emitter}")
            return 0
        entries = load(args.list)
        res = check(entries, built_from(args.src, args.objs), args.src, args.config)
    except (Refuse, build.Refuse) as e:
        print(f"matched_set: REFUSED {e}", file=sys.stderr)
        return 2
    npass = nfail = 0
    for s, v in res.items():
        if s == OBJECTS:
            continue
        ok = is_done({"verdicts": v})
        npass, nfail = npass + ok, nfail + (not ok)
        print(f"{'PASS' if ok else 'FAIL'} {s}: " + "; ".join(f"{k} {v[k]}" for k in REQUIRED))
    gl = res[OBJECTS]
    for k, v in gl.items():
        print(f"REPORT {OBJECTS} {k} bytes (never a fail): {v}" if k == "inline-copy" else  # 5.5 T12.c4 (S6)
              f"{'PASS' if v == 'pass' else 'FAIL'} {OBJECTS} {k}: {v}")
    print(f"{npass} passed, {nfail} failed of {npass + nfail}")
    return 0 if nfail == 0 and npass >= 1 and gl.get("extra") == "pass" else 1  # was: all gl values pass


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
