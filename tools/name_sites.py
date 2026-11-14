"""Name unresolved reloc targets of pool rows by prototype site correspondence (T5, phase 3.1).

Usage: PY tools/name_sites.py [--unit U] [--apply] [--doc] [--rows P] [--control positive|planted] | --check-cut
       | --near [--apply] | --control near-positive|near-planted --unit U | --control near-callee-planted
       | --ambiguous bracket|fold-alias|fold-k1|k1|D115|D113|caller-xref|registerme|abs-site [--max N] [--apply]
       | --control bracket-positive|bracket-planted|bracket-ambiguous|fold-alias-planted|fold-k1-planted
       | --control bracket-own-dtor | --control disabled-apply
       | --control registerme-planted|abs-site-planted|push-start-planted
Rows: pool rows (derived/candidates/candidates.jsonl minus config/matched_set.toml), all or one unit.
Per row: identity re-verified (prototype default.exe bytes at protoVA vs retail XBE bytes at va, `size` bytes,
  proto_map.mask_proc each side: same (off, kind) mask list, equal unmasked bytes), else its sites -> proto-mismatch.
  A retail abs mask where the prototype has no mask and no .reloc entry and the raw dwords are equal is a constant
  (T6): the row stays identical, that site -> residue `constant`.
Per unresolved site: retail target (rel va+off+4+rel32 | abs dword, asserted == the jsonl target); proto target the same
  way at protoVA+off; name = the PDB public(s) at exactly the proto target. Kind: ??_7 vtable, ??_C@ string, __real@
  float, proto target in an exec section func, else data. Byte check per target -> evidence checked | site-only.
      Callee check (func, vtable slots): masked-equal plus named outgoing masks agree (callee-name-conflict) and a
      < 8 unmasked-byte callee needs one agreeing mask (callee-short); downgrades counted in the dry run.
  section-mismatch: proto and retail target section names differ (XBE flags every section EXECUTABLE; names map).
Residue (never pinned): no-public, multi-public (D44), va-two-names, name-two-vas, named-differently, inside-symbol,
  section-mismatch, proto-mismatch, constant; consistency reasons always over all pool rows.
Second pass (T6, always, all rows): each unnamed non-constant residue target blocking >= 3 pool rows gets (a) caller-xref
  (C0059) over proto_map identical + near-identical rows with the same length and mask list, (b) cut-sym (C0063),
  (c) count of ??_C@ targets in its retail body. One public at one proto target + the T5 gates and byte check -> pin,
  source proto-pdb-public+caller-xref[+check]; else the residue entries carry each route's result (`evidence`).
--doc writes docs/matching/naming_residue.md (no bytes; ??_C@ names and string labels masked, D46).
--check-cut: every pool site whose target is in symbols_pin.txt, resolved or not, has a cut relocation at its offset naming
  the pin (3.2 T4); every other unresolved site's target is in residue.jsonl or the site is in ACCEPTED_SITES (4.4 T18,
  counted by reason); a listed site that no longer fails prints STALE; exit 0 all hold, 1 FAIL/STALE lines.
Outputs (gitignored): derived/name_sites/{names.jsonl,residue.jsonl,pins.txt}; addresses, names, counts only (D46).
  residue.jsonl always holds every pool row's residue, --unit included (3.4 T1, C0139); names/pins follow --unit.
--apply appends pins.txt to config/retail/symbols_pin.txt. 5.5 T5 (C7): --pins FILE (a path under .run/ only, else
  refused 2) reads and writes FILE instead, for scratch runs; config/ is never written then. The env NAME_SITES_SYMS_PIN
  is no longer read: set, every run is refused (2).
  5.4 T1 (I65.2, C0372): --apply (also --near/--ambiguous --apply) first drops every line at a DISABLED VA (a commented
  `# 0x<hex> <kind> ...` line in the run right after a `# DISABLED:` line), printing `dropped DISABLED VA(s): ...`;
  --apply refuses (2, nothing written) while one remains at the write. --control disabled-apply (run alone):
  see name_sites_controls.run_disabled_control.
6.3 T5: every --control body lives in tools/name_sites_controls.py, loaded on --control only (CLI and text unchanged).
  Retired 6.3 T5: --provisional [--check], --control prov-drop|prov-false-unblocked, --control t4-replay,
  --recheck bracket (docs/ops/tools.md "## name_sites").
--control positive: derived name == the proto-pdb* name already at the retail target, for every site; planted: one
  row's protoVA moved +0x10 in memory must be refused proto-mismatch with nothing derived from it. No outputs written.
  5.5 T5 (S6): a target whose table has a `+real-bytes` __real@<hex> name of another name, its hex equal to the retail
  bytes there, is constant-differs (counted, printed), not DISAGREE. positive-planted: a wrong __real@ name planted in
  memory at a second (agreeing) __real@ VA; exit 1 when it is DISAGREE (named), else 0.
--promote-data skips ??_7 (vtable) pins (5.5 T5, I77: pin_rows refuses them, route-global:name-kind-vs-tag).
--promote-data [--unit U] [--apply] (3.3 T8): data byte route over every `data` pin of symbols_pin.txt with status site-corr
  (--unit: pins that are a site target of a pool row of U); first failing step gives the reason. a. the one PDB public
  named N (else proto-name). b. ??_C@/__real@: the 3.1 check (literal-differs/real-differs); ??_7: size = 3.1 vtable
  extent, every slot a pointer field (vtable-no-slots); else the unique pdb_types.tsize of the S_GDATA32/S_LDATA32 (_ST)
  record at the public's VA whose undecorated name is N (global stream, else module streams; no-type, type-size).
  c. proto bytes past raw: no-proto-bytes; retail: bss. d. pointer fields = proto .reloc offsets: pubs[proto dword] must
  meet the accepted names at the retail dword (symbols.txt units_seed.STATUSES, pins candidates.PIN_STATUSES, pins
  promoted this run; fixed point, VA order): pointer-unnamed, pointer-unchecked, pointer-differs. e. other bytes equal
  (bytes-differ). f. a non-zero non-pointer byte or an agreeing pointer (zero-bytes). Writes derived/name_sites/
  promote.jsonl; --apply rewrites passing lines in place (by VA + data + site-corr) to source
  proto-pdb-public+site-corr+data-bytes, status disasm-verified, plus one `# 3.3 T8` comment line.
--control planted-data: first passing pin's VA with a later passing pin's name whose bytes differ there must fail the
  route and rewrite 0 lines through the real --apply path (pins already promoted by the route count as candidates). --doc adds "Data pins kept site-corr (3.3 T8)".
--near [--apply] (3.4 T2): every proto_map near-identical row (candidateVA, similarity >= THRESHOLD) through near_check
  (1 one public N, proto exec func; 2 retail VA inside the row's LIS-anchor gap window, own anchor removed; 3 proto_map
  token similarity >= THRESHOLD, drift vs the row > 0.01 refused; 4 caller-xref C0059 over accepted, img.match()ed
  table callers: >= 1 agreeing site, no conflicting one), then fold, va-two-rows, already / named-differently,
  name-two-vas, inside-symbol, Ghidra extent (no-ghidra-function, ghidra-noncontiguous, extent-overlap). Writes
  derived/name_sites/{near.jsonl,near_pins.txt}; --apply appends near_pins.txt (status near-corr) to symbols_pin.txt
  and rewrites in place (`upgrade`) the one unsized site-corr func line of an admitted VA with the same name.
  A candidates row with lane "near" has no identity in derive() (sites -> proto-mismatch); callee() agreement ignores
  near-corr names. --control positive excludes callee-moved disagreements (proto site target an identical row whose
  one target differs from the retail target), printed and counted.
--control near-positive --unit U: identical candidates.jsonl rows of U (done included) through near_check: named (own
  symbol), no-caller (no-xref, abstain), wrong (else); exit 0 iff wrong 0 and named >= 10 (judgeable rows only); near-planted --unit U: swapped-name pair of U's first two passing near rows and the first decoy-window
  pair (proto_map DECOY_SHIFT gap, best_candidate >= THRESHOLD) must both fail.
--control near-callee-planted (4.2 T1): wrong names on called functions (look-alike, sibling, forged, moved), all near
  rows; see name_sites_controls.run_near_callee_planted. Writes nothing.
--promote-corr [--bss] [--apply] (4.2 T7, D113): the pin file's site-corr rows retagged in a copy under .run/<phase>/promote_corr/
  (data ??_7 -> +site-corr+slot-bytes corr-verified; __TI and other non-literal data with raw retail bytes ->
  +site-corr+site-bundle corr-verified; bss data only with --bss; ??_C@/__real@ never; func -> +site-corr+callee-bytes
  disasm-verified, size = PDB proc length; 4.2 T9, D115: a func whose proto VA passes near_check at its VA with a
  contiguous Ghidra extent, no table start inside -> +anchor-window+caller-xref near-corr, size = Ghidra size, route
  near), replanted once through pin_rows (the locked checker); a candidate passes
  when its row has no fails; every other row must equal the real file's state (else refusal). Writes
  derived/name_sites/corr.jsonl; --apply rewrites the passing lines in place plus one `# <phase> <T<n>>` comment line (4.3 T15: phase
  from the plan heading as .run/<phase>, task from the required --task T<n>; was the literal `# 4.2 T7`). --doc
  adds "Pins not promoted (4.2 T7, for T11)" when corr.jsonl exists. --control planted-corr: names swapped between
  two passing slots, bundle, func and near rows (where 2 exist), replanted: every planted row must be refused. Writes nothing.
--ambiguous CLS [--max N] [--apply] (5.3 T3, D128-D130): the recounted ambiguous rows (pool_buckets.ruled_state, C0366)
  settled by pool_buckets' bracket / fold_alias / fold_k1 predicate, in order unit of the body then VA; each pair through
  the writer's chain (fold-k1: at an already-named body; the publics not yet at the body; callee bytes, D114), then one
  pin_rows replant (a line whose row fails or moves an existing row at its VA is dropped: the disagreement count).
  Lines (bracket +unit-bracket+callee-bytes, fold-* +fold-alias+callee-bytes, one per public, C0130) to
  .run/<phase>/t3/ambiguous_<CLS>.txt; --apply appends them to the pin file. --control bracket-positive|bracket-planted|
  bracket-ambiguous|fold-alias-planted|fold-k1-planted: the writer's chain on one pair; planted exit 0 only when refused.
  T13.2, bracket only (check() unchanged): dtor-not-own (a ??_G/??_E public whose class has a table ??1<Class>@@ at X,
  no retail rel call/jmp out of the body reaching X), callee-down (a rel dest out of the body unnamed in the table whose
  proto dest at the same mask is unsized or not masked-equal). --ambiguous bracket also writes
  .run/<phase>/t3/ambiguous_bracket_siblings.txt (kept bodies with masked-identical proto rows of the same module).
  --control bracket-own-dtor: ??_GPropellerMain at 0x000A3EC9, its pin lines removed in memory; exit 0 when refused.
  T11.1.c1 (D133-D135): --ambiguous registerme (pool_buckets.cls_registerme: the one pushed literal equal to the
  prototype's and reading X; +literal+callee-bytes disasm-verified, pin_rows route registerme); --ambiguous abs-site
  (pool_buckets.cls_abs_site over the accepted callers of the pin file read at run time, so run it after the registerme
  lines are in the pin file; +site-corr+callee-bytes disasm-verified when check() passes, else +site-corr site-corr),
  plus D135 push starts: a pushed dest that is no Ghidra entry or gap, every site a `push imm32`, body masked-equal
  to the row (img.match), size the proto proc length; the kept ones listed with their push site VA in
  .run/<phase>/t3/ambiguous_abs-site_push_starts.txt (gap_scan input). --control registerme-planted (a body with
  another class's literal), abs-site-planted (wrong body, else wrong proto), push-start-planted (a pushed non-entry
  dest that is no masked hit): exit 0 only when refused class-<cls>.
Exit: 0 ok; 1 control or --check-cut failed; 2 refusal (missing input, retail sha mismatch, bad args, --apply VA already
  named, --promote-data with --control/--check-cut/--doc, --promote-data --apply without one data site-corr line per VA).
"""
import argparse
import bisect
import json
import os
import re
import struct
import subprocess
import sys
import tomllib
from collections import Counter, defaultdict
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))

import byte_compare  # noqa: E402
import pdb_info  # noqa: E402
import pe_info  # noqa: E402
import pin_rows  # noqa: E402  6.3 T5 (I77): Images base, target, safe
import proto_map  # noqa: E402
import vv_inputs  # noqa: E402

CAND = REPO / "derived" / "candidates" / "candidates.jsonl"
FUNCS = REPO / "derived" / "proto_map" / "retail-xbe" / "functions.jsonl"
MATCHED = REPO / "config" / "matched_set.toml"
SYMS = REPO / "config" / "retail" / "symbols.txt"
SYMS_PIN = REPO / "config" / "retail" / "symbols_pin.txt"  # 5.5 T5 (C7): --pins FILE (under .run/) replaces env NAME_SITES_SYMS_PIN
OUT = REPO / "derived" / "name_sites"
DOC = REPO / "docs" / "matching" / "naming_residue.md"
DUP_DOC = REPO / "docs" / "matching" / "dup_multi_public.md"  # 3.3 T9: D44 report on the multi-public residue
FOLDS = REPO / "derived" / "dup_report" / "retail_folds.jsonl"
MIN_ROWS = 3  # second pass: residue targets blocking at least this many distinct pool rows
REASONS = ("proto-mismatch", "constant", "no-public", "multi-public", "inside-symbol", "section-mismatch",
           "va-two-names", "name-two-vas", "named-differently")
KINDS = ("func", "vtable", "string", "float", "data")
SRC_CHECK = {"func": "callee-bytes", "vtable": "vtable-slots", "string": "literal-bytes", "float": "real-bytes"}
VT_CAP, STR_CAP = 64, 0x10000


class Refuse(Exception):
    pass


def load_jsonl(p):
    return [json.loads(ln) for ln in p.read_text(encoding="utf-8").splitlines() if ln.strip()]


def need(p):
    if not p.is_file() or p.stat().st_size == 0:
        raise Refuse(f"input missing or empty: {p}")
    return p


NEAR_CORR = set()  # 3.4 T2: (va, name) of table lines with status near-corr; callee() agreement ignores them


def load_table():
    """[(va, kind, size|None, name, source)] from symbols.txt then symbols_pin.txt (candidates.load_symbols split).
    Fills NEAR_CORR with the (va, name) of near-corr status lines (3.4 T2)."""
    out = []
    NEAR_CORR.clear()
    for tab in (SYMS, SYMS_PIN):
        for ln in need(tab).read_text(encoding="utf-8").splitlines():
            if not ln.strip() or ln.startswith("#"):
                continue
            f = ln.split()
            out.append((int(f[0], 16), f[1], None if f[2] == "-" else int(f[2], 16), " ".join(f[3:-2]), f[-2]))
            if f[-1] == "near-corr":
                NEAR_CORR.add((out[-1][0], out[-1][3]))
    return out


class Images(pin_rows.Images):
    """Prototype PE and retail XBE byte access, sections, exec flags, mask-equal primitive. 6.3 T5 (I77): __init__,
    psec, rsec, pexec, pbytes, rbytes are pin_rows.Images' (the same rules; was a copy here: proto_map._pe_extra,
    _rva_off, parse_reloc_blocks for plo/phi/prelocs); match/masked_equal stay name_sites' own (proto_map.mask_proc,
    constants list, need_bytes)."""

    def match(self, pva, rva, n, allow_const=True, need_bytes=True):
        """-> None, or (constant offsets, proto masks). A retail abs mask where the prototype has no mask and no
        .reloc entry and the raw dwords are equal is a constant (T6), dropped from the retail list when allow_const;
        then same (off, kind) mask list and (need_bytes) equal unmasked bytes."""
        pb, rb = self.pbytes(pva, n), self.rbytes(rva, n)
        if pb is None or rb is None or n <= 0:
            return None
        mp, ep = proto_map.mask_proc(pb, pva, self.plo, self.phi)
        mr, er = proto_map.mask_proc(rb, rva, self.rlo, self.rhi)
        po = {o for o, _n, _k in mp}
        consts = [o for o, _n, k in mr if allow_const and k == "abs" and o not in po and pva + o not in self.prelocs
                  and pb[o:o + 4] == rb[o:o + 4]]
        if ep != er or [(o, k) for o, _n, k in mp] != [(o, k) for o, _n, k in mr if o not in consts]:
            return None
        if need_bytes:
            pb, rb = bytearray(pb), bytearray(rb)
            for o, w, _k in mp:
                pb[o:o + w] = rb[o:o + w] = b"\0" * w
            if pb != rb:
                return None
        return consts, mp

    def masked_equal(self, pva, rva, n):
        return self.match(pva, rva, n, allow_const=False) is not None


target = pin_rows.target  # 6.3 T5 (I77): the same code (rel: va+off+4+rel32; abs: the dword); was a copy here


def load():
    try:
        pin, _b, _t, _xp, xb, x = byte_compare.setup(argparse.Namespace(symbols=None, xbe=None, config=None))
    except byte_compare.Refuse as e:
        raise Refuse(str(e))
    cfg = vv_inputs.load_config()
    records = vv_inputs.load_manifest()
    exe_p = vv_inputs.input_path("prototype_dir", "default.exe", cfg)
    pdb_p = vv_inputs.input_path("prototype_dir", "default.pdb", cfg)
    for p in (exe_p, pdb_p):
        need(p)
        proto_map._check_manifest(p, cfg, records)  # exits 2 on a manifest mismatch
    exe = exe_p.read_bytes()
    try:
        pe = pe_info.parse_pe(exe)
        pdb = pdb_info.parse_pdb(pdb_p.read_bytes())
    except (pe_info.NotPe, pdb_info.NotPdb, struct.error) as e:
        raise Refuse(f"default.exe/default.pdb unparseable: {e}")
    bad = pdb_info.validate(pdb, pe["rsds"])
    if bad:
        raise Refuse(f"default.pdb / default.exe pair invalid: {'; '.join(bad)}")
    img = Images(exe, pe, xb, x)
    img.pin = pin
    pubs = defaultdict(set)
    for p in pdb["publics"]:
        if 1 <= p["seg"] <= len(pe["sections"]):
            pubs[img.base + pe["sections"][p["seg"] - 1]["va"] + p["off"]].add(p["name"])
    procs = {}
    for r in load_jsonl(need(FUNCS)):
        v = int(r["protoVA"], 16)
        procs[v] = max(procs.get(v, 0), r["length"])
    return img, pubs, procs


def insiders(procs, table):
    """-> (inside_retail(t), inside_proto(pt)): strictly inside a sized table symbol / a prototype proc."""
    pstarts = sorted(procs)
    sized = sorted((va, va + sz) for va, _k, sz, _n, _s in table if sz)
    sstarts = [a for a, _b in sized]
    smax = [0] * len(sized)  # running max end, for "strictly inside any sized symbol"
    m = 0
    for i, (_a, b) in enumerate(sized):
        m = max(m, b)
        smax[i] = m

    def inside_retail(t):
        i = bisect.bisect_left(sstarts, t) - 1  # symbols starting strictly before t
        if i < 0 or smax[i] <= t:
            return False
        return any(a < t < b for a, b in sized[:i + 1] if b > t)

    def inside_proto(pt):
        i = bisect.bisect_left(pstarts, pt) - 1
        while i >= 0 and pt - pstarts[i] < 0x100000:
            if pstarts[i] < pt < pstarts[i] + procs[pstarts[i]]:
                return True
            i -= 1
        return False

    return inside_retail, inside_proto


def kind_of(img, n, pt):
    if n.startswith("??_7"):
        return "vtable"
    if n.startswith("??_C@"):
        return "string"
    if n.startswith("__real@"):
        return "float"
    return "func" if img.pexec(pt) else "data"


def derive(img, pubs, procs, table, rows, all_sites=False):
    """-> (cands [(t, name, kind, pt, row, site)], residue [dict], derived per site [(row, site, t, name|None)])."""
    pub_vas = sorted(pubs)
    inside_retail, inside_proto = insiders(procs, table)
    cands, residue, per_site = [], [], []

    def res(r, s, t, pt, reason, names=()):
        residue.append({"rowSymbol": r["symbol"], "rowVA": f"0x{r['va']:08X}", "unit": r["unit"], "off": s["off"],
                        "siteKind": s["kind"], "target": f"0x{t:08X}",
                        "protoTarget": None if pt is None else f"0x{pt:08X}", "reason": reason,
                        "names": sorted(names)})

    for r in rows:
        va, size, pva = r["va"], r["size"], int(r["protoVA"], 16)
        rb = img.rbytes(va, size)
        if rb is None:
            raise Refuse(f"row {r['symbol']} 0x{va:08X}: no retail bytes")
        sites = [s for s in r["sites"] if (s["resolved"] != "self" if all_sites else s["resolved"] is None)]
        for s in sites:
            if target(rb, va, s["off"], s["kind"]) != s["target"]:
                raise Refuse(f"row {r['symbol']} 0x{va:08X} +0x{s['off']:X}: retail target != candidates.jsonl "
                             f"target 0x{s['target']:08X} (stale; rerun candidates.py --write)")
        if not sites:
            continue
        m = None if r.get("lane") == "near" else img.match(pva, va, size)  # 3.4 T2: a near-lane row has no identity
        if m is None:
            for s in sites:
                res(r, s, s["target"], None, "proto-mismatch")
                per_site.append((r, s, s["target"], None))
            continue
        pb = img.pbytes(pva, size)
        for s in sites:
            if s["kind"] == "abs" and s["off"] in m[0]:
                res(r, s, s["target"], None, "constant")
                per_site.append((r, s, s["target"], None))
                continue
            t, pt = s["target"], target(pb, pva, s["off"], s["kind"])
            names = pubs.get(pt, set())
            per_site.append((r, s, t, next(iter(names)) if len(names) == 1 else None))
            if not names:
                res(r, s, t, pt, "no-public")
                continue
            if len(names) > 1:
                res(r, s, t, pt, "multi-public", names)
                continue
            n = next(iter(names))
            kind = kind_of(img, n, pt)
            if inside_retail(t) or inside_proto(pt):
                res(r, s, t, pt, "inside-symbol", names)
            elif img.rsec(t) is None or img.psec(pt)["name"] != img.rsec(t)["name"]:
                res(r, s, t, pt, "section-mismatch", names)
            else:
                cands.append((t, n, kind, pt, r, s))
    return cands, residue, per_site, pub_vas


DOWN = {"callee-name-conflict": set(), "callee-short": set()}  # retail callee VAs downgraded per rule (counted)


def callee(img, pubs, tab_va, pva, rva, n):
    """Masked-equal is necessary, not sufficient: every outgoing mask (rel dest outside the callee, abs value) whose
    retail dest is a table start must name-agree with the single PDB public at the proto dest; a callee with < 8
    unmasked bytes also needs one such agreement."""
    if not img.masked_equal(pva, rva, n):
        return False
    pb, rb = img.pbytes(pva, n), img.rbytes(rva, n)
    mp = proto_map.mask_proc(pb, pva, img.plo, img.phi)[0]
    agree = 0
    for o, _w, k in mp:  # masked_equal asserted the same (off, kind) list on both sides
        pd, rd = target(pb, pva, o, k), target(rb, rva, o, k)
        if k == "rel" and rva <= rd < rva + n:
            continue
        # 3.4 T2: near-corr names never agree. Unchanged by 4.2 T9 (D115): this is byte-route evidence for promotion
        # (mirrors locked pin_rows.py callee); near-corr is accepted at candidates.accepted, never promoted from here.
        rn = {x for x in tab_va.get(rd, ()) if (rd, x) not in NEAR_CORR}
        if not rn:
            continue
        ps = pubs.get(pd, ())
        if len(ps) != 1 or next(iter(ps)) not in rn:
            DOWN["callee-name-conflict"].add(rva)
            return False
        agree += 1
    if sum(b - a for a, b in proto_map.segments(n, mp)) < 8 and not agree:
        DOWN["callee-short"].add(rva)
        return False
    return True


def str_len(img, n, pt):
    """Prototype byte length of the ??_C@ literal at pt through its NUL (wide for ??_C@_1); None past raw bytes/cap."""
    step, nul = (2, b"\0\0") if n.startswith("??_C@_1") else (1, b"\0")
    k = 0
    while k < STR_CAP:
        c = img.pbytes(pt + k, step)
        if c is None:
            return None
        k += step
        if c == nul:
            return k
    return None


def vt_slots(img, pub_vas, pt, t):
    """Vtable extent (3.1): slots up to the next public (cap 64) while the proto slot points into an exec section;
    -> [(proto dword, retail dword)]."""
    i = bisect.bisect_right(pub_vas, pt)
    nslot = min((pub_vas[i] - pt) // 4 if i < len(pub_vas) else VT_CAP, VT_CAP)
    slots = []
    for k in range(nslot):
        pd, rd = img.pbytes(pt + 4 * k, 4), img.rbytes(t + 4 * k, 4)
        if pd is None or rd is None:
            break
        pv = struct.unpack("<I", pd)[0]
        if not img.pexec(pv):
            break
        slots.append((pv, struct.unpack("<I", rd)[0]))
    return slots


def check(img, procs, pubs, tab_va, pub_vas, t, n, kind, pt):
    """-> (checked bool, func size or None). Every compare reads retail bytes at the retail target."""
    if kind == "func":
        ln = procs.get(pt)
        ok = bool(ln) and callee(img, pubs, tab_va, pt, t, ln)
        return ok, ln if ok else None
    if kind == "vtable":
        slots = vt_slots(img, pub_vas, pt, t)
        return bool(slots) and all(pv in procs and callee(img, pubs, tab_va, pv, rv, procs[pv]) for pv, rv in slots), None
    if kind == "string":
        k = str_len(img, n, pt)
        if k is None:
            return False, None
        pb, rb = img.pbytes(pt, k), img.rbytes(t, k)
        return pb is not None and pb == rb, None
    if kind == "float":
        h = n[len("__real@"):]
        if len(h) not in (8, 16) or any(c not in "0123456789abcdefABCDEF" for c in h):
            return False, None
        return img.rbytes(t, len(h) // 2) == bytes.fromhex(h)[::-1], None
    return False, None


def resolve(img, procs, pubs, pub_vas, table, cands, residue):
    """Consistency over all candidates; -> {t: entry} for named VAs (pin or already-named)."""
    by_t, by_n = defaultdict(set), defaultdict(set)
    for t, n, *_ in cands:
        by_t[t].add(n)
        by_n[n].add(t)
    tab_va, tab_name = defaultdict(set), defaultdict(set)
    for va, _k, _sz, nm, _src in table:
        tab_va[va].add(nm)
        tab_name[nm].add(va)
    named = {}
    for t, n, kind, pt, r, s in cands:
        reason = None
        if len(by_t[t]) > 1:
            reason = "va-two-names"
        elif len(by_n[n] | tab_name[n]) > 1:
            reason = "name-two-vas"
        elif tab_va[t] and n not in tab_va[t]:
            reason = "named-differently"
        if reason:
            residue.append({"rowSymbol": r["symbol"], "rowVA": f"0x{r['va']:08X}", "unit": r["unit"],
                            "off": s["off"], "siteKind": s["kind"], "target": f"0x{t:08X}",
                            "protoTarget": f"0x{pt:08X}", "reason": reason, "names": sorted(by_t[t] | tab_va[t])})
            continue
        e = named.get(t)
        if e is None:
            ok, fsz = check(img, procs, pubs, tab_va, pub_vas, t, n, kind, pt) if kind != "data" else (False, None)
            e = named[t] = {"va": f"0x{t:08X}", "name": n, "kind": kind, "protoVA": f"0x{pt:08X}",
                            "evidence": "checked" if ok else "site-only", "size": fsz,
                            "already": n in tab_va[t], "sites": [], "units": set()}
        e["sites"].append(f"0x{r['va']:08X}+0x{s['off']:X}")
        e["units"].add(r["unit"])
    return named


def alias(img, procs, pubs, pub_vas, table, residue, named):
    """3.3 T9 (D44, T9.c1 probe): multi-public residue grouped by retail target t. One proto target, every public a
    func, the inside/section gates, no table name at t outside the publics, no public naming another VA, then check()
    once -> one fold-alias entry per public (the cut labels only the last pin; gate and relink resolve any table name).
    Checked t leave the residue; others stay multi-public. -> ({t: [entry]}, kept VA count)."""
    inside_retail, inside_proto = insiders(procs, table)
    tab_va, tab_name = defaultdict(set), defaultdict(set)
    for va, _k, _sz, nm, _src in table:
        tab_va[va].add(nm)
        tab_name[nm].add(va)
    other = defaultdict(set)  # name -> VAs named by the single-public route
    for t, e in named.items():
        other[e["name"]].add(t)
    by = defaultdict(list)
    for x in residue:
        if x["reason"] == "multi-public":
            by[int(x["target"], 16)].append(x)
    out, kept = {}, 0
    for t in sorted(by):
        xs = by[t]
        pts = {x["protoTarget"] for x in xs}
        ns = {n for x in xs for n in x["names"]}
        pt = int(next(iter(pts)), 16)
        ok = (len(pts) == 1 and t not in named and pubs.get(pt, set()) == ns
              and all(kind_of(img, n, pt) == "func" for n in ns)
              and not inside_retail(t) and not inside_proto(pt)
              and img.rsec(t) is not None and img.psec(pt)["name"] == img.rsec(t)["name"]
              and tab_va[t] <= ns and not any((tab_name[n] | other[n]) - {t} for n in ns))
        if ok:
            ok, fsz = check(img, procs, pubs, tab_va, pub_vas, t, sorted(ns)[0], "func", pt)
        if not ok:
            kept += 1
            continue
        sites = [f"{x['rowVA']}+0x{x['off']:X}" for x in xs]
        units = {x["unit"] for x in xs}
        out[t] = [{"va": f"0x{t:08X}", "name": n, "kind": "func", "protoVA": f"0x{pt:08X}", "evidence": "checked",
                   "size": fsz, "already": n in tab_va[t], "sites": sites, "units": units, "via": "fold-alias"}
                  for n in sorted(ns)]
    residue[:] = [x for x in residue if not (x["reason"] == "multi-public" and int(x["target"], 16) in out)]
    return out, kept


def pin_line(e):
    t = int(e["va"], 16)
    k = "func" if e["kind"] == "func" else "data"
    size = f"0x{e['size']:X}" if k == "func" and e["size"] else "-"
    via = e.get("via", "site-corr")
    if via == "caller-xref":  # 4.2 T10: pin_rows TAGS has no caller-xref tag; the name rests on a site correspondence
        via = "site-corr"     # (proto_map rows, C0059); --apply keeps it only checked and replant-passing (apply_replant)
    if e["evidence"] == "checked" and e["kind"] in SRC_CHECK:  # data has no byte check (3.2 T4): never disasm-verified
        src, st = f"proto-pdb-public+{via}+{SRC_CHECK[e['kind']]}", "disasm-verified"
    elif e["evidence"] == "near" and k == "func":  # T13.2.c3 --ambiguous D115: near_check pass (D115, pin_rows TAGS)
        src, st = NEAR_SRC, "near-corr"
    else:
        src, st = f"proto-pdb-public+{via}", "site-corr"
    return f"0x{t:08X} {k} {size} {e['name']} {src} {st}"


def cut_name(cut, objs, unit, symbol, off):
    """Symbol named by the cut object's relocation at row `symbol` +off (C0063); None: no obj/symbol/relocation."""
    f = cut / unit.replace("\\", "__").replace("/", "__")
    if f.name not in objs:
        try:
            objs[f.name] = byte_compare.load_obj(f)[1]
        except byte_compare.Refuse:
            objs[f.name] = None
    c = objs[f.name]
    fs = [y for y in c["symbols"].values() if byte_compare.is_func(y) and y["name"] == symbol] if c else []
    if not fs:
        return None
    sec, lo, _hi = byte_compare.extent(c, fs[0])
    return next((c["symbols"][r["symbol"]]["name"] for r in sec["relocs"] if r["offset"] == lo + off), None)


def second_pass(img, pubs, procs, pub_vas, table, cands, residue, named):
    """T6: each unnamed, non-constant residue target blocking >= MIN_ROWS distinct pool rows gets (a) caller-xref
    (C0059: identical + near-identical proto_map rows, same length and mask list, PDB publics at the proto targets),
    (b) cut-sym (C0063), (c) count of ??_C@ targets referenced from its retail body (Ghidra applied function).
    Exactly one public from (a) at one proto target, the T5 gates and byte check -> named[t] (via caller-xref);
    else every residue entry of t carries the evidence. -> (examined, pinned)."""
    tab_va, tab_name = defaultdict(set), defaultdict(set)
    for va, _k, _sz, nm, _src in table:
        tab_va[va].add(nm)
        tab_name[nm].add(va)
    blocked, by_res = defaultdict(set), defaultdict(list)
    for x in residue:
        if x["reason"] != "constant":
            blocked[int(x["target"], 16)].add((x["rowSymbol"], x["rowVA"]))
            by_res[int(x["target"], 16)].append(x)
    ts = {t for t, rs in blocked.items() if len(rs) >= MIN_ROWS and t not in named and not tab_va.get(t)}
    if not ts:
        return 0, 0
    hits = defaultdict(list)  # (a): retail target -> proto targets, one per xref site
    for fr in load_jsonl(need(FUNCS)):
        if fr["class"] == "identical" and fr["targetVAs"]:
            rva = int(fr["targetVAs"][0], 16)
        elif fr["class"] == "near-identical" and fr["candidateVA"]:
            rva = int(fr["candidateVA"], 16)
        else:
            continue
        pva, n = int(fr["protoVA"], 16), fr["length"]
        rb = img.rbytes(rva, n)
        if rb is None or n <= 0:
            continue
        if not any(target(rb, rva, o, k) in ts for o, _w, k in proto_map.mask_proc(rb, rva, img.rlo, img.rhi)[0]):
            continue
        m = img.match(pva, rva, n, need_bytes=False)
        if m is None:
            continue
        pb = img.pbytes(pva, n)
        for o, _w, k in m[1]:
            if target(rb, rva, o, k) in ts:
                hits[target(rb, rva, o, k)].append(target(pb, pva, o, k))
    by_t, by_n = defaultdict(set), defaultdict(set)
    for t, n, *_ in cands:
        by_t[t].add(n)
        by_n[n].add(t)
    inside_retail, inside_proto = insiders(procs, table)
    gf = {int(g["entry"], 16): g["size"] for g in load_jsonl(need(
        REPO / "derived" / "ghidra" / f"retail-{img.pin[:8]}" / "applied" / "functions.jsonl"))}
    cut, objs, evid, want = byte_compare.cut_dir(img.pin), {}, {}, {}
    for t in sorted(ts):
        pds = sorted(set(hits[t]))
        names = set().union(*(pubs.get(pd, set()) for pd in pds))
        if not pds:
            why = "no xref"
        elif len(pds) > 1:
            why = "several proto targets"
        elif len(names) != 1:
            why = "multi-public" if names else "no-public"
        else:
            n, pt = next(iter(names)), pds[0]
            if inside_retail(t) or inside_proto(pt):
                why = "inside-symbol"
            elif img.rsec(t) is None or img.psec(pt) is None or img.psec(pt)["name"] != img.rsec(t)["name"]:
                why = "section-mismatch"
            elif by_t[t] - {n} or (by_n[n] | tab_name[n]) - {t}:
                why = "name-two-vas" if (by_n[n] | tab_name[n]) - {t} else "va-two-names"
            else:
                why = None
                want[t] = (n, pt)
        sz = gf.get(t)
        if sz is None:
            strs = "no function at VA"
        else:
            rb = img.rbytes(t, sz) or b""
            ds = {target(rb, t, o, k) for o, _w, k in proto_map.mask_proc(rb, t, img.rlo, img.rhi)[0] if k == "abs"}
            strs = sum(any(nm.startswith("??_C@") for nm in tab_va.get(d, ())) for d in ds)
        evid[t] = {"rows": len(blocked[t]),
                   "xref": {"sites": len(hits[t]), "protoTargets": len(pds), "names": sorted(names), "result": why},
                   "cutSym": sorted({cut_name(cut, objs, x["unit"], x["rowSymbol"], x["off"]) or "none"
                                     for x in by_res[t]}),
                   "strings": strs}
    dup = Counter(n for n, _pt in want.values())
    for t, (n, pt) in sorted(want.items()):
        if dup[n] > 1:
            evid[t]["xref"]["result"] = "name-two-vas"
            continue
        kind = kind_of(img, n, pt)
        ok, fsz = check(img, procs, pubs, tab_va, pub_vas, t, n, kind, pt) if kind != "data" else (False, None)
        evid[t]["xref"]["result"] = "pinned " + ("checked" if ok else "site-only")
        named[t] = {"va": f"0x{t:08X}", "name": n, "kind": kind, "protoVA": f"0x{pt:08X}",
                    "evidence": "checked" if ok else "site-only", "size": fsz, "already": False, "via": "caller-xref",
                    "sites": sorted(f"{x['rowVA']}+0x{x['off']:X}" for x in by_res[t]),
                    "units": {x["unit"] for x in by_res[t]}, "second": evid[t]}
    residue[:] = [x for x in residue if int(x["target"], 16) not in named]
    for x in residue:
        if int(x["target"], 16) in evid:
            x["evidence"] = evid[int(x["target"], 16)]
    return len(ts), sum(1 for t in ts if t in named)


safe = pin_rows.mask  # 6.3 T5 (I77), the same code; D46: ??_C@ names and Ghidra string labels (s_/u_) masked in the doc


def names_txt(ns):
    ns = sorted(ns)
    if len(ns) <= 1:
        return safe(ns[0]) if ns else "-"
    return f"{len(ns)} names: " + ", ".join(safe(n) for n in ns[:2])


def write_doc(rows, residue, examined, pinned, kept=None):
    by = defaultdict(list)
    for x in residue:
        by[int(x["target"], 16)].append(x)
    rr = Counter(x["reason"] for x in residue)
    rv = defaultdict(set)
    for x in residue:
        rv[x["reason"]].add(x["target"])
    nrows = {t: len({(x["rowSymbol"], x["rowVA"]) for x in xs}) for t, xs in by.items()}
    out = ["# Naming residue (generated)", "",
           "Generated by `PY tools/name_sites.py --doc` (3.1 T6) from the pool rows, the prototype PDB and the cut;"
           " never hand-edited. Addresses, names and counts only (D46): `??_C@` names and Ghidra string labels are"
           " masked. Reasons and routes: docs/ops/tools.md `## name_sites`.", "",
           f"Pool rows {len(rows)}; residue sites {len(residue)} over {len(by)} target VAs. Second pass (targets"
           f" blocking >= {MIN_ROWS} rows): examined {examined}, pinned {pinned}, kept {examined - pinned}.", "",
           "## Counts by reason", ""]
    out += [f"- {r}: {rr[r]} sites, {len(rv[r])} VAs" for r in REASONS if rr[r]]
    out += ["", "## Residue targets", "",
            "Rows blocked desc, then VA. `VA · sites · rows blocked · reasons · names · evidence`.", ""]
    for t in sorted(by, key=lambda t: (-nrows[t], t)):
        xs = by[t]
        rc = Counter(x["reason"] for x in xs)
        reasons = ", ".join(f"{r} {rc[r]}" for r in REASONS if rc[r])
        names = names_txt({n for x in xs for n in x["names"]})
        ev = xs[0].get("evidence")
        if ev:
            xr = ev["xref"]
            evt = (f"xref: {xr['result'] or 'one public'} (sites {xr['sites']}, proto targets {xr['protoTargets']}, "
                   f"names {names_txt(xr['names'])}); cut-sym: {names_txt(ev['cutSym'])}; strings: {ev['strings']}")
        elif set(rc) == {"constant"}:
            evt = "not searched (constant, not an address)"
        else:
            evt = f"not searched (< {MIN_ROWS} rows)"
        out.append(f"- 0x{t:08X} · {len(xs)} · {nrows[t]} · {reasons} · {names} · {evt}")
    if kept is not None:
        kr = Counter(e["reason"] for e in kept)
        out += ["", "## Data pins kept site-corr (3.3 T8)", "",
                f"`--promote-data` route (docs/ops/tools.md `## name_sites`): {len(kept)} data pin(s) kept `site-corr`.",
                ""]
        out += [f"- {r}: {kr[r]}" for r in PROMO_REASONS if kr[r]]
        out += ["", "`VA · name · kind · reason`.", ""]
        out += [f"- {e['va']} · {safe(e['name'])} · {e['kind']} · {e['reason']}" for e in kept]
    if CORR.is_file():
        cs = load_jsonl(CORR)
        cf = [e for e in cs if e["verdict"] == "fail"]
        rv = Counter((e["route"], e["verdict"]) for e in cs)
        cr = Counter(e["reason"] for e in cf)
        out += ["", "## Pins not promoted (4.2 T7, for T11)", "",
                f"`--promote-corr` route (pin_rows corr-verified check, D113): {len(cs)} candidate(s), {len(cf)} not"
                " promoted.", ""]
        out += [f"- {r}: pass {rv[(r, 'pass')]}, fail {rv[(r, 'fail')]}" for r in CORR_ROUTES]
        out += [""] + [f"- {r}: {cr[r]}" for r in sorted(cr)]
        out += ["", "`VA · name · kind · route · reason`.", ""]
        out += [f"- {e['va']} · {safe(e['name'])} · {e['kind']} · {e['route']} · {e['reason']}" for e in cf]
    DOC.write_bytes(("\n".join(out) + "\n").encode("utf-8"))


def write_dup_doc(residue):
    """3.3 T9 (D44): each multi-public target VA with its prototype publics, retail fold status, sites, the pool rows
    it blocks and how many of them it alone blocks (no other residue site in the row)."""
    mp = defaultdict(list)
    for x in residue:
        if x["reason"] == "multi-public":
            mp[x["target"]].append(x)
    targets = defaultdict(set)  # row -> residue target VAs, all reasons
    for x in residue:
        targets[(x["rowSymbol"], x["rowVA"])].add(x["target"])
    folds = {}
    for e in load_jsonl(need(FOLDS)):
        if e["retailVA"] in mp:
            folds[e["retailVA"]] = e
    rows = {t: sorted({(x["rowVA"], x["rowSymbol"]) for x in xs}) for t, xs in mp.items()}
    sole = {t: {r for r in rs if targets[(r[1], r[0])] == {t}} for t, rs in rows.items()}
    fk = Counter(folds[t]["kind"] if t in folds else "absent" for t in mp)
    out = ["# Multi-public residue (generated)", "",
           "Generated by `PY tools/name_sites.py --doc` (3.3 T9, D44) from the residue (`derived/name_sites/"
           "residue.jsonl`, reason multi-public) and `derived/dup_report/retail_folds.jsonl`; never hand-edited. A"
           " multi-public VA is a retail call target whose prototype VA carries several publics (ICF/COMDAT folds)."
           " Fold status `absent`: the VA is outside the dup_report population (proto_map located no proto there)."
           " Sole: rows with no other residue site. Binding: docs/evidence/duplicates.md.", "",
           f"Multi-public VAs {len(mp)}; sites {sum(map(len, mp.values()))}; rows blocked"
           f" {len({r for rs in rows.values() for r in rs})}; rows blocked by one multi-public VA alone"
           f" {sum(map(len, sole.values()))}.", "",
           "Fold status: " + ", ".join(f"{k} {fk[k]}" for k in sorted(fk)) + ".", "",
           "## VAs", "", "Rows blocked desc, then VA. `VA · rows blocked · sole · sites · fold · publics`, then rows"
           " (`*` sole).", ""]
    for t in sorted(mp, key=lambda t: (-len(rows[t]), t)):
        f = folds.get(t)
        fs = f"{f['kind']} ({len(f['protos'])} protos, {f['retailGroup']})" if f else "absent"
        pubs = sorted({n for x in mp[t] for n in x["names"]})
        out.append(f"- {t} · {len(rows[t])} · {len(sole[t])} · {len(mp[t])} · {fs} · {len(pubs)} publics: "
                   + ", ".join(safe(n) for n in pubs))
        out += [f"  - {'*' if r in sole[t] else ''}{r[0]} {safe(r[1])}" for r in rows[t]]
    DUP_DOC.write_bytes(("\n".join(out) + "\n").encode("utf-8"))


# 4.4 T18: accepted `neither pinned nor residue` sites, keyed (row VA, site offset, target VA) -> reason key; reason ->
# (reason, commit, pointer, mark). A listed site that no longer fails that way is STALE (exit 1); any other site at a listed
# target fails. 5.1 T8 (O10): each pointer is checked (`_pointer_fails`): the commit is an ancestor of HEAD and the cited
# `path:line` still contains `mark` (the DISABLED note's prefix, or the validation.md phrase recording the site); else POINTER.
# 5.3 T17: in a public tree the commit check is skipped and an unexported cited path is skipped; shipped marks still checked.
# 5.5 T5 (C13): the pointer is the path only (line numbers moved with every pin-file edit): `mark` must be on some line of
# it, on exactly one line for symbols_pin.txt.
ACCEPTED_REASONS = {
    # puddle commit was 6bdf5e1c (the ScareHouse cut commit before it); b5437fdd1 added the DISABLED note (R70, R4.5-013)
    "puddle": ("Puddle _Tidy pin disabled (4.4 T6.1)", "b5437fdd1", "config/retail/symbols_pin.txt",
               "# DISABLED: Puddle _Tidy pin"),
    # 4.4 T7.1 B1 whammy and union (commit 22237cf8f) removed at 6.4 T6.c2: every site STALE after the 6.4 T6 re-cut
    # t64a (DISABLED notes stay in symbols_pin.txt)
    "font": ("FontManager nested-map insert pin disabled, name over Ghidra's 2000-char limit (4.4 T7.1 B3)", "53ba2d16a",
             "config/retail/symbols_pin.txt", "# DISABLED: FontManager nested-map insert pin"),
    "sethealth": ("?SetHealth@Critter@@QAEXH@Z second-pass site-only name dropped at the T7.1 B1 replant, not pinned"
                  " (site-only evidence is not a pin route)", "22237cf8f", "docs/ops/validation.md",
                  "`?SetHealth@Critter@@QAEXH@Z`, second-pass site-only name dropped at replant"),
    "indexdata": ("_D3D__IndexData caller-xref second-pass pin not applied (4.4 T7.1 B3)", "53ba2d16a",
                  "docs/ops/validation.md", "`_D3D__IndexData`, caller-xref second-pass pin not applied"),
    "bbl": ("??1BundleBackgroundLoader pin disabled (5.3 T4)", "63ce24c26", "config/retail/symbols_pin.txt",
            "# DISABLED: ??1BundleBackgroundLoader pin"),
    # 5.3 T13.2.c5: _Init@_Tree<ZoneNode> 0x000C2038+0x4 calls the DISABLED _Buynode fold pair 0x000C1C27 (T4 R8)
    "buynode": ("_Buynode fold pair pin disabled (5.3 T4)", "63ce24c26", "config/retail/symbols_pin.txt",
                "# DISABLED: _Buynode fold pair 0x000C1C27"),
    # 5.3 T13.2: vector<ResourceHandle<TextureResource>> copy ctor 0x000C7FA1 is pinned at the Ghidra size 0x6A (true
    # length 0x7C, candidates bodymax); its call at +0x6E to the pinned _Tidy fold 0x000C7B97 lies past the pin, so the
    # delinker emits no REL32 there (C0131). Accepted only while the cut has no relocation at the site (check_cut).
    "vecsize": ("site past the 0x6A pin of 0x000C7FA1 (Ghidra size; true length 0x7C), no relocation (5.3 T13.2)",
                "e1f8466f5", "config/retail/symbols_pin.txt", "0x000C7FA1 func 0x6A"),
    # 5.5 T26.c1: the T7.c7 pinpending targets pinned (re-cut t26). Sites still open after it: a pinned target defined
    # in the same delinked object with no relocation at the site in the cut (pinned-target branch), and a site the new
    # pins opened (proposal in derived/name_sites/pins.txt), pinned at a further re-cut.
    "t26samebody": ("pinned target defined in the same delinked object; the cut has no relocation at the site (5.5 T26)",
                    "f67588dd9", "config/retail/symbols_pin.txt", "# 5.5 T26.c1 pins for the 63 targets"),
    "t26pending": ("new site opened by the 5.5 T26 pins in a newly named body; pin proposal in"
                   " derived/name_sites/pins.txt, needs a further re-cut (5.5 T26)", "f67588dd9",
                   "config/retail/symbols_pin.txt", "# 5.5 T26.c1 pins for the 63 targets"),
    # 5.5 T27.c3 t27path (commit df4b03afb; 3 `??_C` literals holding an absolute d:\ source path) removed at
    # 6.4 T6.c2: every site STALE, the literals now pinned by the 6.4 T6 pin pass
    # 5.5 T27: the retag of 66 ctor pins to +callee-bytes put their bodies in the pool; their open sites need pins and
    # a re-cut T27 may not run (third re-cut was the last): listed for gen 6.
    "t27ctorbody": ("site in a ctor body accepted by the 5.5 T27 ctor-pin retag; target unpinned, needs a pin and a"
                    " re-cut (gen 6)", "641b39eba", "config/retail/symbols_pin.txt", "# 5.5 T27.c4"),
    # 6.4 T6.c3: sites opened by re-cut t64a in the bodies the T6.c1 pins and route cut (29 new units, 9 others); T6
    # allows no further re-cut but a corrective one, so they are listed, as t26pending was (pins.txt has each proposal).
    "t64pending": ("new site opened by the 6.4 T6 cut and pins in a newly cut or named body; pin proposal in"
                   " derived/name_sites/pins.txt, needs a further pin pass and re-cut (6.4 T6)", "ede2db546",
                   "config/retail/symbols_pin.txt", "# 6.4 T6.c1 pins from T2's list"),
    # 6.4 T14.c3: sites opened by re-cut t64b in the bodies the T14 pins named or sized; T14 runs one re-cut, so they
    # are listed, as t64pending was (pins.txt has each proposal).
    "t64bpending": ("new site opened by the 6.4 T14 pins in a newly named or sized body; pin proposal in"
                    " derived/name_sites/pins.txt, needs a further pin pass and re-cut (6.4 T14)", "74f8887de",
                    "config/retail/symbols_pin.txt", "# 6.4 T14.c1 pins for T8's creationFunc/RegisterMe"),
    # 5.2 T3 (R8) onion, hudui, music, signtrolley, critter (commit 320e85770) removed at 5.2 T6.c4: every site STALE,
    # its target now pinned by the T6 pin pass (DISABLED notes stay in symbols_pin.txt)
}


def _pointer_fails(key):
    """5.1 T8: [] when reason `key`'s commit is in HEAD's history and its cited path still carries its mark (5.5 T5:
    on some line; on exactly one line of symbols_pin.txt)."""
    _why, commit, path, mark = ACCEPTED_REASONS[key]
    out = []
    # 5.3 T17: a public tree (config/PUBLIC_TREE, no .claude/pa.json, as gate.py decides) is exported as a fresh history
    # without the private commits and without docs/ops/validation.md; there the ancestor check cannot hold and an absent
    # cited path is not exported, so both are skipped. A cited path present in the tree (symbols_pin.txt) is still checked.
    public = (REPO / "config" / "PUBLIC_TREE").is_file() and not (REPO / ".claude" / "pa.json").is_file()
    if not public:
        rc = subprocess.run(["git", "merge-base", "--is-ancestor", commit, "HEAD"], cwd=REPO,
                            capture_output=True).returncode
        if rc != 0:
            out.append(f"POINTER {key}: commit {commit} not in HEAD's history (git merge-base rc {rc})")
    if public and not (REPO / path).is_file():
        return out
    lines = (REPO / path).read_text(encoding="utf-8").splitlines() if (REPO / path).is_file() else []
    n = sum(mark in ln for ln in lines)
    if n == 0 or n != 1 and Path(path).name == "symbols_pin.txt":
        out.append(f"POINTER {key}: {path} carries {mark!r} on {n} line(s)")
    return out
ACCEPTED_SITES = {
    (0x0012BC8C, 0x7, 0x0012B64E): "puddle",
    (0x000D3ABA, 0x15, 0x001672D4): "indexdata",
    (0x000FF37C, 0xF0, 0x000FEF28): "font",
    (0x000DAC88, 0x4, 0x000DAA98): "bbl",
    (0x000C2038, 0x4, 0x000C1C27): "buynode",  # 5.3 T13.2.c5; was 22 accepted sites, now 23
    (0x000C7FA1, 0x6E, 0x000C7B97): "vecsize",  # 5.3 T13.2; was 23 accepted sites, now 24 (pinned-target branch)
    (0x000196CA, 0x156, 0x00018110): "sethealth",
    (0x000F151C, 0x19E, 0x00018110): "sethealth",
    (0x000F1933, 0x1A1, 0x00018110): "sethealth",
    (0x000F45BA, 0x204, 0x00018110): "sethealth",  # 5.5 T7.c6: pool rows grown by T7.c2-c5 pins
    (0x000F45BA, 0x3B5, 0x00018110): "sethealth",
    # 5.5 T26.c1: the 67 T7.c7 pinpending keys removed (targets pinned); was 94 accepted sites, now 31
    (0x0013EB42, 0x24, 0x0013E895): "t26samebody",
    (0x0013EB42, 0x36, 0x0013EAD3): "t26samebody",
    (0x0005DFB9, 0xDB, 0x0005DBE0): "t26samebody",
    (0x0013E895, 0xE, 0x0013E846): "t26pending",
    # 5.5 T27: sites the T27 ctor-pin retag opened (66 ctor rows site-corr -> +callee-bytes, commit 641b39eba, put
    # them in the pool); targets (base ctors, data) need pins and a re-cut: gen 6 (INBOX). was 52 accepted sites, now 150
    # 6.4 T6.c2: 20 t27ctorbody, 21 t27path, 15 whammy, 1 union sites removed (STALE after re-cut t64a, targets pinned
    # by the 6.4 T6 pin pass); was 149 accepted sites, now 92
    (0x000285BA, 0x1B, 0x001CC460): "t27ctorbody",
    (0x0002D00E, 0x1B, 0x001CD0E0): "t27ctorbody",
    (0x0002D061, 0x1B, 0x001CD150): "t27ctorbody",
    (0x0002D0B4, 0x1B, 0x001CD1C0): "t27ctorbody",
    (0x0002D5BE, 0x1B, 0x001CD2C0): "t27ctorbody",
    (0x0002D68E, 0x1B, 0x001CD358): "t27ctorbody",
    (0x00041F2C, 0x1B, 0x001D0768): "t27ctorbody",
    (0x00041F8E, 0x1B, 0x001D07E8): "t27ctorbody",
    (0x00041FF0, 0x1B, 0x001D0868): "t27ctorbody",
    (0x00042052, 0x1B, 0x001D08E8): "t27ctorbody",
    (0x000420B4, 0x1B, 0x001D0968): "t27ctorbody",
    (0x00044466, 0x8, 0x00044444): "t27ctorbody",
    (0x00044466, 0xE, 0x001D14D8): "t27ctorbody",
    (0x0004447E, 0x8, 0x00044444): "t27ctorbody",
    (0x0004447E, 0xE, 0x001D1560): "t27ctorbody",
    (0x00044496, 0x8, 0x00044444): "t27ctorbody",
    (0x00044496, 0xE, 0x001D15E8): "t27ctorbody",
    (0x000444AE, 0x8, 0x00044444): "t27ctorbody",
    (0x000444AE, 0xE, 0x001D1670): "t27ctorbody",
    (0x000444C6, 0x8, 0x00044444): "t27ctorbody",
    (0x000444C6, 0xE, 0x001D16F8): "t27ctorbody",
    (0x000444DE, 0x8, 0x00044444): "t27ctorbody",
    (0x000444DE, 0xE, 0x001D1780): "t27ctorbody",
    (0x0004DDD3, 0xE, 0x001D2E30): "t27ctorbody",
    (0x0004DDEB, 0xE, 0x001D2E98): "t27ctorbody",
    (0x0004DE03, 0xE, 0x001D2F00): "t27ctorbody",
    (0x0004DF0F, 0xE, 0x001D2FF8): "t27ctorbody",
    (0x0004E7E2, 0x1B, 0x001D3250): "t27ctorbody",
    (0x0004FE69, 0xE, 0x001D3BC0): "t27ctorbody",
    (0x0004FE81, 0xE, 0x001D3C30): "t27ctorbody",
    (0x0004FE99, 0xE, 0x001D3CA0): "t27ctorbody",
    (0x0004FEB1, 0xE, 0x001D3D10): "t27ctorbody",
    (0x0004FEC9, 0xE, 0x001D3D80): "t27ctorbody",
    (0x0005F9FD, 0xE, 0x001D83D0): "t27ctorbody",
    (0x0005FA15, 0xE, 0x001D8440): "t27ctorbody",
    (0x0005FA2D, 0xE, 0x001D84B0): "t27ctorbody",
    (0x0005FA45, 0xE, 0x001D8520): "t27ctorbody",
    (0x0005FA5D, 0xE, 0x001D8590): "t27ctorbody",
    (0x0005FB33, 0xE, 0x001D86F0): "t27ctorbody",
    (0x0005FB4B, 0xE, 0x001D8760): "t27ctorbody",
    (0x0007123A, 0xE, 0x001DB9E8): "t27ctorbody",
    (0x00071252, 0xE, 0x001DBA50): "t27ctorbody",
    (0x0007126A, 0xE, 0x001DBAB8): "t27ctorbody",
    (0x0007167B, 0xE, 0x001DBD08): "t27ctorbody",
    (0x000719F5, 0x13, 0x001DC088): "t27ctorbody",
    (0x00073BFC, 0xE, 0x001DC8F8): "t27ctorbody",
    (0x00073C14, 0xE, 0x001DC968): "t27ctorbody",
    (0x00073C2C, 0xE, 0x001DC9D8): "t27ctorbody",
    (0x00073C44, 0xE, 0x001DCA48): "t27ctorbody",
    (0x00073C5C, 0xE, 0x001DCAB8): "t27ctorbody",
    (0x000793AB, 0x14, 0x001DE238): "t27ctorbody",
    (0x0008F707, 0x1B, 0x001E3B78): "t27ctorbody",
    (0x000A010B, 0x1B, 0x001E7CA8): "t27ctorbody",
    (0x000A01FF, 0x1B, 0x001E7D48): "t27ctorbody",
    (0x000A02F3, 0x1B, 0x001E7DE8): "t27ctorbody",
    (0x000A09B3, 0x1B, 0x001E7FE8): "t27ctorbody",
    (0x000A3B8B, 0x8, 0x000A3B5F): "t27ctorbody",
    (0x000A3B8B, 0xE, 0x001E8A10): "t27ctorbody",
    (0x000A3BA3, 0x8, 0x000A3B5F): "t27ctorbody",
    (0x000A3BA3, 0xE, 0x001E8A80): "t27ctorbody",
    (0x000A3BBB, 0x8, 0x000A3B5F): "t27ctorbody",
    (0x000A3BBB, 0xE, 0x001E8AF0): "t27ctorbody",
    (0x000A3BD3, 0x8, 0x000A3B5F): "t27ctorbody",
    (0x000A3BD3, 0xE, 0x001E8B60): "t27ctorbody",
    (0x000A4155, 0x25, 0x001E8D20): "t27ctorbody",
    # (0x000A4155, 0x87, 0x000A3ADC) removed 5.5 T18: STALE at HEAD; the target is now a fold-alias multi-public
    # residue (SetState of ElevatorEWWMain/ElevatorPropellorRoomMain), no longer the unpinned-target failure.
    (0x000A83B8, 0x14, 0x001EA008): "t27ctorbody",
    (0x000A83B8, 0x19, 0x000A82C5): "t27ctorbody",
    (0x000AA499, 0x12, 0x001EA830): "t27ctorbody",
    (0x000AA499, 0x23, 0x000A9A43): "t27ctorbody",
    (0x000AA66E, 0xE, 0x001EA928): "t27ctorbody",
    (0x000AA686, 0xE, 0x001EA990): "t27ctorbody",
    (0x000E4114, 0x17, 0x001ECD70): "t27ctorbody",
    (0x000E41E9, 0x17, 0x001ECE00): "t27ctorbody",
    (0x00138E36, 0xE, 0x001FA840): "t27ctorbody",
    (0x00138E51, 0xE, 0x001FA8B8): "t27ctorbody",
    (0x00138E6D, 0xE, 0x001FA930): "t27ctorbody",
    (0x00138E85, 0xE, 0x001FA9A8): "t27ctorbody",
    # 6.4 T6.c3: 598 keys (600 check-cut sites; 0x0004FE2D has two pool rows) opened by re-cut t64a, 497 targets;
    # 562 in the 29 units T6.c1 cut, 36 in 9 others. was 92 accepted sites, now 690
    # 6.4 T14.c3: 153 t64pending keys removed (STALE after re-cut t64b, targets pinned by the T14 pin pass); was 598
    # keys, now 445; was 690 accepted sites, now 618 (81 t64bpending keys added at the end)
    (0x0001BAD9, 0x2D, 0x001C8B5C): "t64pending",
    (0x0001BAD9, 0x6B, 0x001C8B4C): "t64pending",
    (0x0001BAD9, 0x8B, 0x001C8B3C): "t64pending",
    (0x0001BAD9, 0xAE, 0x001C8B28): "t64pending",
    (0x0001BAD9, 0xEA, 0x001C8B18): "t64pending",
    (0x0001BAD9, 0x10D, 0x001C8AFC): "t64pending",
    (0x0001BF88, 0x2B, 0x001C8BB0): "t64pending",
    (0x0001C669, 0x18, 0x001C8DD8): "t64pending",
    (0x0001C669, 0x1D, 0x0001B16E): "t64pending",
    (0x00022358, 0x19, 0x001CAEF8): "t64pending",
    (0x0003E0FC, 0x1D, 0x001CF368): "t64pending",
    (0x0003E0FC, 0x46, 0x001CF358): "t64pending",
    (0x0003E1A5, 0x19, 0x001CF8F4): "t64pending",
    (0x0003E1A5, 0x22, 0x001CF890): "t64pending",
    (0x0003E1F9, 0x29, 0x001CF924): "t64pending",
    (0x0003E1F9, 0x51, 0x001CF914): "t64pending",
    (0x0003E1F9, 0x92, 0x001CF900): "t64pending",
    (0x0003E2CD, 0x30, 0x001CF914): "t64pending",
    (0x0003E2CD, 0x70, 0x001CF934): "t64pending",
    (0x0003E2CD, 0xAD, 0x001CF934): "t64pending",
    (0x0003E2CD, 0xED, 0x001CF914): "t64pending",
    (0x0003E400, 0x1B, 0x001CF940): "t64pending",
    (0x0003E400, 0x5F, 0x001CF940): "t64pending",
    (0x0003E400, 0xAF, 0x0010FC88): "t64pending",
    (0x0003E543, 0x38, 0x001CF94C): "t64pending",
    (0x0003E5EB, 0x19, 0x0010FC88): "t64pending",
    (0x0003E5EB, 0x21, 0x001CF960): "t64pending",
    (0x0003E5EB, 0x68, 0x0010FC88): "t64pending",
    (0x0003E65D, 0x3, 0x001CF970): "t64pending",
    (0x0003E681, 0x12, 0x001CFA14): "t64pending",
    (0x0003E681, 0x1B, 0x001CF9A0): "t64pending",
    (0x0003E681, 0x5C, 0x001CF984): "t64pending",
    (0x0003E6F3, 0x16, 0x001CFA48): "t64pending",
    (0x0003E6F3, 0x1B, 0x001CFA2C): "t64pending",
    (0x0003E75F, 0x12, 0x001CFB34): "t64pending",
    (0x0003E75F, 0x1B, 0x001CFAC0): "t64pending",
    (0x0003E7C1, 0x6, 0x001CF970): "t64pending",
    (0x0003E7EB, 0x6, 0x001CF970): "t64pending",
    (0x0003E815, 0x10, 0x001CFB50): "t64pending",
    (0x0003E82F, 0x6, 0x001CF970): "t64pending",
    (0x0003E859, 0x3, 0x001CF970): "t64pending",
    (0x0003EAAB, 0x6, 0x001CF970): "t64pending",
    (0x0003EAD5, 0x6, 0x001CF970): "t64pending",
    (0x0003F8EE, 0x12, 0x001CFF58): "t64pending",
    (0x0003F8EE, 0x2F, 0x0003F480): "t64pending",
    (0x0003F927, 0x3, 0x001CFFD0): "t64pending",
    (0x0004FE2D, 0x8, 0x0004FD96): "t64pending",
    (0x0004FE2D, 0xE, 0x001D3AE0): "t64pending",
    (0x00050007, 0x8, 0x0004FD96): "t64pending",
    (0x00050007, 0xD, 0x001D3E60): "t64pending",
    (0x00050007, 0x19, 0x001D3DF0): "t64pending",
    (0x0005002F, 0x8, 0x0004FD96): "t64pending",
    (0x0005002F, 0xD, 0x001D3EE0): "t64pending",
    (0x0005002F, 0x19, 0x001D3E70): "t64pending",
    (0x00050057, 0x8, 0x0004FD96): "t64pending",
    (0x00050057, 0xD, 0x001D3EE0): "t64pending",
    (0x00050057, 0x19, 0x001D3EF0): "t64pending",
    (0x0005007F, 0x8, 0x0004FD96): "t64pending",
    (0x0005007F, 0xD, 0x001D3EE0): "t64pending",
    (0x0005007F, 0x19, 0x001D3F60): "t64pending",
    (0x000500CF, 0x8, 0x0004FD96): "t64pending",
    (0x000500CF, 0xD, 0x001D40C0): "t64pending",
    (0x000500CF, 0x19, 0x001D4050): "t64pending",
    (0x000500F7, 0x8, 0x0004FD96): "t64pending",
    (0x000500F7, 0xD, 0x001D4140): "t64pending",
    (0x000500F7, 0x19, 0x001D40D0): "t64pending",
    (0x000514B5, 0x51, 0x001D4544): "t64pending",
    (0x000514B5, 0xAB, 0x001D452C): "t64pending",
    (0x000514B5, 0x11E, 0x001D4508): "t64pending",
    (0x00051621, 0x20, 0x001D4548): "t64pending",
    (0x0005171A, 0x2F, 0x001D45CC): "t64pending",
    (0x00051934, 0x10, 0x001C8978): "t64pending",
    (0x000519D8, 0x26, 0x001D4634): "t64pending",
    (0x000519D8, 0x46, 0x001D4624): "t64pending",
    (0x000519D8, 0x66, 0x001D4614): "t64pending",
    (0x000519D8, 0x89, 0x001D45FC): "t64pending",
    (0x000519D8, 0xCB, 0x001D45E4): "t64pending",
    (0x00051AF1, 0x6, 0x001D4644): "t64pending",
    (0x00051B18, 0x18, 0x001D4668): "t64pending",
    (0x00051B18, 0x1D, 0x00051812): "t64pending",
    (0x00051B3F, 0x6, 0x001D4644): "t64pending",
    (0x00051E68, 0x12, 0x001D46F8): "t64pending",
    (0x00051E68, 0x23, 0x00051B69): "t64pending",
    (0x00051EB1, 0x3, 0x001D4644): "t64pending",
    (0x00060615, 0x12, 0x001D8A18): "t64pending",
    (0x000606CB, 0x6, 0x001D8A7C): "t64pending",
    (0x0006088A, 0x3F, 0x001D8A9C): "t64pending",
    (0x00060918, 0x17, 0x001D8AA0): "t64pending",
    (0x00060957, 0x18, 0x001D8AA8): "t64pending",
    (0x00060C24, 0x58, 0x001D8AE4): "t64pending",
    (0x00060CD6, 0x20, 0x001D8B0C): "t64pending",
    (0x00060CD6, 0xB0, 0x001D8AF4): "t64pending",
    (0x00060E03, 0x56, 0x001D8AA0): "t64pending",
    (0x00061041, 0x46, 0x001D79AC): "t64pending",
    (0x00061041, 0x13D, 0x001D8B94): "t64pending",
    (0x00061041, 0x17C, 0x001D8B80): "t64pending",
    (0x00061041, 0x1E6, 0x001D8B7C): "t64pending",
    (0x00061041, 0x23E, 0x001D8B7C): "t64pending",
    (0x00061041, 0x2A3, 0x001D8B7C): "t64pending",
    (0x00061379, 0x2F, 0x001D8B80): "t64pending",
    (0x00061379, 0x8F, 0x001D8BA0): "t64pending",
    (0x00061379, 0x9F, 0x001D8B94): "t64pending",
    (0x000614F6, 0x88, 0x001D8BB4): "t64pending",
    (0x000615D3, 0x16, 0x001D8BF8): "t64pending",
    (0x000615D3, 0x64, 0x001D8BEC): "t64pending",
    (0x000615D3, 0x164, 0x001D8BDC): "t64pending",
    (0x000615D3, 0x1C3, 0x001D8BCC): "t64pending",
    (0x00061953, 0x14, 0x001D8C78): "t64pending",
    (0x00061953, 0x22, 0x001D8C68): "t64pending",
    (0x000619C5, 0x45, 0x001D8AA0): "t64pending",
    (0x000619C5, 0xA4, 0x001D8AA0): "t64pending",
    (0x00061AE6, 0x17, 0x001D8CF8): "t64pending",
    (0x00061AE6, 0x2A, 0x001D8CE8): "t64pending",
    (0x00061B65, 0x6, 0x001D8D68): "t64pending",
    (0x00061B8F, 0x6, 0x001D8D68): "t64pending",
    (0x00061BB9, 0x6, 0x001D8D68): "t64pending",
    (0x00061BE3, 0x1C, 0x001D8E48): "t64pending",
    (0x00061BE3, 0x62, 0x001D8E30): "t64pending",
    (0x00061BE3, 0x91, 0x001D8E18): "t64pending",
    (0x00061BE3, 0xC1, 0x001D8E00): "t64pending",
    (0x00061BE3, 0xF1, 0x001D8DE8): "t64pending",
    (0x00061BE3, 0x121, 0x001D8DD0): "t64pending",
    (0x00061BE3, 0x151, 0x001D8DB8): "t64pending",
    (0x00061BE3, 0x1C7, 0x001D8DAC): "t64pending",
    (0x0006203D, 0x3, 0x001D8D68): "t64pending",
    (0x00062170, 0xB5, 0x001D8B94): "t64pending",
    (0x00062170, 0xEB, 0x001D8EDC): "t64pending",
    (0x00062170, 0x131, 0x001D8ECC): "t64pending",
    (0x00062170, 0x138, 0x001D8EB8): "t64pending",
    (0x000622D3, 0xAF, 0x001D8F64): "t64pending",
    (0x0006256F, 0x3, 0x001D8D68): "t64pending",
    (0x00062596, 0x10, 0x001D8FF0): "t64pending",
    (0x000625B0, 0x3, 0x001D8D68): "t64pending",
    (0x0006C550, 0x12, 0x001DAE80): "t64pending",
    (0x0006C550, 0x1B, 0x001DAE10): "t64pending",
    (0x0006C5B2, 0x12, 0x001DAE80): "t64pending",
    (0x0006C5B2, 0x1B, 0x001DAE98): "t64pending",
    (0x00074151, 0x55, 0x001D8F64): "t64pending",
    (0x00075089, 0xE, 0x001DD180): "t64pending",
    (0x000750B4, 0x34, 0x001DD1E4): "t64pending",
    (0x0007511E, 0x3, 0x001DD1E8): "t64pending",
    (0x0007527C, 0x20, 0x001DD200): "t64pending",
    (0x000752B4, 0x54, 0x001DD228): "t64pending",
    (0x000752B4, 0xB2, 0x001DD21C): "t64pending",
    (0x000752B4, 0xD9, 0x001DD204): "t64pending",
    (0x000753BD, 0x1A, 0x001DD244): "t64pending",
    (0x0007540D, 0x20, 0x001DD27C): "t64pending",
    (0x0007548C, 0x18, 0x001DD2A8): "t64pending",
    (0x0007548C, 0x27, 0x001DD1E8): "t64pending",
    (0x0007548C, 0x4A, 0x001DD294): "t64pending",
    (0x000755D8, 0x3F, 0x001DD294): "t64pending",
    (0x0007575E, 0x6, 0x001DD1E8): "t64pending",
    (0x00075785, 0x1E, 0x001DD350): "t64pending",
    (0x00075785, 0x31, 0x001DD33C): "t64pending",
    (0x00075785, 0x81, 0x001DD328): "t64pending",
    (0x00075785, 0xA8, 0x001DD318): "t64pending",
    (0x00075785, 0xD3, 0x00236684): "t64pending",
    (0x0007586A, 0x3, 0x001DD3B8): "t64pending",
    (0x000759DC, 0x1F, 0x0023668C): "t64pending",
    (0x000759DC, 0x27, 0x001DD440): "t64pending",
    (0x000759DC, 0x74, 0x0023668C): "t64pending",
    (0x000759DC, 0x80, 0x00075945): "t64pending",
    (0x00075C79, 0x19, 0x001DD480): "t64pending",
    (0x00075F79, 0x1F, 0x00075F34): "t64pending",
    (0x00075FA0, 0x1F, 0x00075F53): "t64pending",
    (0x0007615F, 0x10, 0x001DD898): "t64pending",
    (0x000761CC, 0x68, 0x001DD8AC): "t64pending",
    (0x000763C0, 0x12, 0x001DD8F8): "t64pending",
    (0x000763C0, 0x35, 0x001DD8E0): "t64pending",
    (0x000773A4, 0x15, 0x001DDC14): "t64pending",
    (0x000773A4, 0x21, 0x001DDBB0): "t64pending",
    (0x000773A4, 0x71, 0x001D54EC): "t64pending",
    (0x0007742E, 0x18, 0x001DDC28): "t64pending",
    (0x000792C9, 0xA, 0x001DE190): "t64pending",
    (0x0007C814, 0xE, 0x001DEDA0): "t64pending",
    (0x0007D53E, 0x165, 0x001DEED0): "t64pending",
    (0x0007D53E, 0x16C, 0x001DEEC0): "t64pending",
    (0x0007D53E, 0x173, 0x001DEEB0): "t64pending",
    (0x0007DC26, 0x3, 0x001DF08C): "t64pending",
    (0x0007DE6D, 0x5E, 0x001DEE24): "t64pending",
    (0x0007DE6D, 0xDC, 0x001CD08C): "t64pending",
    (0x0007DFD0, 0xD, 0x001DF178): "t64pending",
    (0x0007E02E, 0x1D, 0x001DF18C): "t64pending",
    (0x00081F90, 0xE, 0x001DFFA8): "t64pending",
    (0x00081FCF, 0xE, 0x001E0040): "t64pending",
    (0x0008200E, 0x33, 0x001C8A70): "t64pending",
    (0x0008200E, 0x6D, 0x001E0170): "t64pending",
    (0x0008200E, 0xED, 0x001E0150): "t64pending",
    (0x0008200E, 0x151, 0x001E013C): "t64pending",
    (0x0008200E, 0x19B, 0x001E0130): "t64pending",
    (0x0008200E, 0x206, 0x001E0114): "t64pending",
    (0x0008200E, 0x24A, 0x001E0100): "t64pending",
    (0x0008200E, 0x2B0, 0x001E00EC): "t64pending",
    (0x0008200E, 0x2F1, 0x001E00D8): "t64pending",
    (0x0008200E, 0x33E, 0x001E00BC): "t64pending",
    (0x0008200E, 0x370, 0x001E00B0): "t64pending",
    (0x0008200E, 0x380, 0x001E00B0): "t64pending",
    (0x00082419, 0x4F, 0x001E00BC): "t64pending",
    (0x00082419, 0x79, 0x001E018C): "t64pending",
    (0x00082419, 0xF2, 0x001E0188): "t64pending",
    (0x00083C1F, 0x12, 0x001E0520): "t64pending",
    (0x00083C1F, 0x41, 0x00082FB7): "t64pending",
    (0x00083D5C, 0x1F, 0x00083CFA): "t64pending",
    (0x00083DBF, 0x2D, 0x001E06AC): "t64pending",
    (0x00083F38, 0xE, 0x001E0740): "t64pending",
    (0x00083F7A, 0x19, 0x001E0858): "t64pending",
    (0x0008431F, 0x29, 0x001E09F0): "t64pending",
    (0x00084388, 0xC, 0x001E09F4): "t64pending",
    (0x000843AB, 0xE, 0x001E0A08): "t64pending",
    (0x000843CB, 0x3, 0x001E0A78): "t64pending",
    (0x000843F2, 0xE3, 0x001E0A94): "t64pending",
    (0x000844FF, 0x4F, 0x001E0A98): "t64pending",
    (0x00084624, 0x28, 0x001E0B20): "t64pending",
    (0x00084624, 0x55, 0x001E0A78): "t64pending",
    (0x00084624, 0x8B, 0x001E0B10): "t64pending",
    (0x000846E1, 0xB, 0x001E0BA0): "t64pending",
    (0x000846E1, 0x48, 0x001E0B90): "t64pending",
    (0x00084769, 0xB, 0x001E0BA0): "t64pending",
    (0x00084769, 0x48, 0x001E0B90): "t64pending",
    (0x000847F1, 0x18, 0x001E0BF4): "t64pending",
    (0x000847F1, 0x5C, 0x001E0BE0): "t64pending",
    (0x000847F1, 0x9E, 0x001E0BD0): "t64pending",
    (0x000847F1, 0xE0, 0x001E0BC0): "t64pending",
    (0x000847F1, 0x122, 0x001E0BB0): "t64pending",
    (0x00084A92, 0x2C, 0x001E0C28): "t64pending",
    (0x00084B28, 0xA, 0x001E0C34): "t64pending",
    (0x00084BD6, 0xB9, 0x001E0C4C): "t64pending",
    (0x00084BD6, 0xD2, 0x001E0C40): "t64pending",
    (0x00084D05, 0x2B, 0x001E0C50): "t64pending",
    (0x000851E4, 0xA1, 0x001E0A94): "t64pending",
    (0x000854F9, 0x2D, 0x001E0CD8): "t64pending",
    (0x000854F9, 0x8E, 0x001D8B7C): "t64pending",
    (0x000857AD, 0x13, 0x001E0CE8): "t64pending",
    (0x0008580A, 0x12, 0x001E0DB4): "t64pending",
    (0x0008580A, 0x1B, 0x001E0D50): "t64pending",
    (0x00085869, 0x12, 0x001E0E34): "t64pending",
    (0x00085869, 0x1B, 0x001E0DD0): "t64pending",
    (0x000858DF, 0x53, 0x001E0E54): "t64pending",
    (0x000859BE, 0xB2, 0x001E0A98): "t64pending",
    (0x00085BC4, 0x12, 0x001E0EDC): "t64pending",
    (0x00085BC4, 0x1B, 0x001E0E68): "t64pending",
    (0x00085F61, 0x1A, 0x001E0FA8): "t64pending",
    (0x00086091, 0x14, 0x001E10E8): "t64pending",
    (0x00086091, 0x1D, 0x001E1078): "t64pending",
    (0x0008639E, 0x2B, 0x001E1158): "t64pending",
    (0x0008639E, 0x66, 0x001E1120): "t64pending",
    (0x0008639E, 0x94, 0x001E1144): "t64pending",
    (0x00086624, 0x14, 0x001E1144): "t64pending",
    (0x00086845, 0x3, 0x001E1244): "t64pending",
    (0x00086D97, 0x31, 0x001E1434): "t64pending",
    (0x00086D97, 0x61, 0x001E1410): "t64pending",
    (0x00086D97, 0xA0, 0x001E13FC): "t64pending",
    (0x00086D97, 0xCF, 0x001E13E4): "t64pending",
    (0x00086D97, 0x10E, 0x001E13D0): "t64pending",
    (0x00086D97, 0x13E, 0x001E13AC): "t64pending",
    (0x00086D97, 0x17D, 0x001E1398): "t64pending",
    (0x00086D97, 0x1A0, 0x001E1380): "t64pending",
    (0x00086D97, 0x1E2, 0x001D8F64): "t64pending",
    (0x00087244, 0x2C, 0x001E14D0): "t64pending",
    (0x00087244, 0x5D, 0x001E14B8): "t64pending",
    (0x00087244, 0xEA, 0x001E14A8): "t64pending",
    (0x00087244, 0x11B, 0x001E1484): "t64pending",
    (0x00087244, 0x15C, 0x001DC724): "t64pending",
    (0x00087244, 0x18D, 0x001E1474): "t64pending",
    (0x00087244, 0x1F3, 0x001E1458): "t64pending",
    (0x00087490, 0x18, 0x001E14E0): "t64pending",
    (0x00087490, 0x1D, 0x00086AE4): "t64pending",
    (0x0008774D, 0x190, 0x00236684): "t64pending",
    (0x00088DB1, 0x1B, 0x001DDA38): "t64pending",
    (0x00088DB1, 0xA9, 0x001E1860): "t64pending",
    (0x00088DB1, 0x18B, 0x001E184C): "t64pending",
    (0x00088DB1, 0x1C9, 0x001DD204): "t64pending",
    (0x00088DB1, 0x1F9, 0x001E1838): "t64pending",
    (0x00089EE2, 0x33, 0x001DDA58): "t64pending",
    (0x00089EE2, 0x58, 0x001E1820): "t64pending",
    (0x00089EE2, 0x81, 0x001E1AEC): "t64pending",
    (0x00089EE2, 0xE8, 0x001DDA7C): "t64pending",
    (0x00089EE2, 0x16F, 0x001E1ADC): "t64pending",
    (0x00089EE2, 0x1BA, 0x001E1A88): "t64pending",
    (0x00089EE2, 0x1C9, 0x001DDAA4): "t64pending",
    (0x00089EE2, 0x1EE, 0x001E1ACC): "t64pending",
    (0x00089EE2, 0x22F, 0x001E1AB4): "t64pending",
    (0x00089EE2, 0x278, 0x001DDACC): "t64pending",
    (0x00089EE2, 0x2F0, 0x001E1A90): "t64pending",
    (0x0008A8AD, 0x12, 0x001E1DEC): "t64pending",
    (0x0008A8AD, 0x1B, 0x001E1D78): "t64pending",
    (0x0008A90F, 0x3, 0x001E1D40): "t64pending",
    (0x0008AB28, 0x3, 0x001E1E74): "t64pending",
    (0x0008AB4C, 0x21, 0x001E1EA8): "t64pending",
    (0x0008AB4C, 0x2E, 0x001E1E9C): "t64pending",
    (0x0008AB4C, 0x55, 0x001E1E90): "t64pending",
    (0x0008AFFB, 0x39, 0x001E1F6C): "t64pending",
    (0x0008AFFB, 0x4F, 0x001E1F0C): "t64pending",
    (0x0008B0AE, 0x3, 0x001E1F88): "t64pending",
    (0x0008B20D, 0x10, 0x001E208C): "t64pending",
    (0x0008B20D, 0x157, 0x001E2080): "t64pending",
    (0x0008B20D, 0x164, 0x001E207C): "t64pending",
    (0x0008B3A8, 0x3, 0x001E209C): "t64pending",
    (0x0008C6A8, 0x1F, 0x0008C5D2): "t64pending",
    (0x0008FD62, 0x32, 0x001C73B8): "t64pending",
    (0x0008FF1D, 0x10, 0x001E3E18): "t64pending",
    (0x000948A6, 0x10, 0x001E4F98): "t64pending",
    (0x000948A6, 0x3B, 0x0023693C): "t64pending",
    (0x00094E79, 0x18, 0x0023693C): "t64pending",
    (0x00094E79, 0xAA, 0x001E506C): "t64pending",
    (0x00094E79, 0xE7, 0x001E50A8): "t64pending",
    (0x00094E79, 0x124, 0x001E5154): "t64pending",
    (0x00094E79, 0x1BB, 0x001E506C): "t64pending",
    (0x00094E79, 0x1F8, 0x001E50A8): "t64pending",
    (0x00094E79, 0x23E, 0x001E5154): "t64pending",
    (0x00094E79, 0x2D5, 0x001E506C): "t64pending",
    (0x00094E79, 0x312, 0x001E50A8): "t64pending",
    (0x00094E79, 0x34F, 0x001E5154): "t64pending",
    (0x00094E79, 0x3B2, 0x0023693C): "t64pending",
    (0x00094E79, 0x3B8, 0x0023693C): "t64pending",
    (0x00094E79, 0x3C4, 0x001E506C): "t64pending",
    (0x00094E79, 0x40A, 0x001E50A8): "t64pending",
    (0x00094E79, 0x450, 0x001E5154): "t64pending",
    (0x000955CC, 0x16, 0x001E513C): "t64pending",
    (0x000955CC, 0x5D, 0x001E5130): "t64pending",
    (0x000955CC, 0x117, 0x001E5340): "t64pending",
    (0x00095801, 0xB, 0x001E513C): "t64pending",
    (0x00095801, 0x5B, 0x001E5130): "t64pending",
    (0x0009589E, 0xB, 0x001E513C): "t64pending",
    (0x0009589E, 0x5B, 0x001E5130): "t64pending",
    (0x00095BA3, 0x10, 0x001E55F8): "t64pending",
    (0x0009BD7D, 0xB, 0x001E678C): "t64pending",
    (0x0009BF46, 0x8, 0x00236958): "t64pending",
    (0x0009C0BE, 0x19, 0x001E69AC): "t64pending",
    (0x0009C0BE, 0x22, 0x001E6938): "t64pending",
    (0x0009C0BE, 0x63, 0x001E6920): "t64pending",
    (0x0009C3EC, 0x14, 0x001E6B00): "t64pending",
    (0x0009C480, 0xE, 0x001E6BB0): "t64pending",
    (0x0009C9BE, 0x8, 0x001E6C78): "t64pending",
    (0x0009C9F7, 0xF, 0x001E6C84): "t64pending",
    (0x0009CA41, 0x1B, 0x001E6CA4): "t64pending",
    (0x0009CA41, 0x28, 0x001E6C78): "t64pending",
    (0x0009CA41, 0x77, 0x001E6CA0): "t64pending",
    (0x0009CA41, 0xAF, 0x001E6C90): "t64pending",
    (0x0009CB4A, 0x1B, 0x001E6C78): "t64pending",
    (0x0009CBA1, 0x2F, 0x00236958): "t64pending",
    (0x0009CBA1, 0x48, 0x001E6CC8): "t64pending",
    (0x0009CBA1, 0x9F, 0x001E6CB4): "t64pending",
    (0x0009CBA1, 0xD1, 0x001E6C78): "t64pending",
    (0x0009CDB0, 0x8, 0x00236958): "t64pending",
    (0x0009CDFF, 0x28, 0x001E6D58): "t64pending",
    (0x0009CF32, 0xBC, 0x00236958): "t64pending",
    (0x0009CF32, 0x148, 0x001E207C): "t64pending",
    (0x0009D461, 0x10, 0x001E6F68): "t64pending",
    (0x0009D47B, 0x3, 0x001E6FD0): "t64pending",
    (0x000AA656, 0xE, 0x001EA8C0): "t64pending",
    (0x000F2A01, 0x11, 0x001EDBF8): "t64pending",
    (0x000F2A21, 0x3, 0x001EDC5C): "t64pending",
    (0x000F2C67, 0x3, 0x001EDD2C): "t64pending",
    (0x000F2C8E, 0x3, 0x001EDD58): "t64pending",
    (0x000F2CB2, 0x3, 0x001EDD80): "t64pending",
    (0x000F2CD6, 0x3, 0x001EDDA4): "t64pending",
    (0x000F2CD6, 0x1C, 0x001286EF): "t64pending",
    (0x000F2CFA, 0x3, 0x001EDDCC): "t64pending",
    (0x000F2CFA, 0x1C, 0x00128802): "t64pending",
    (0x000F2D1E, 0x3, 0x001EDDF4): "t64pending",
    (0x000F2D42, 0x3, 0x001EDE1C): "t64pending",
    (0x000F2D42, 0x1C, 0x00128930): "t64pending",
    (0x000F2D66, 0x3, 0x001EDE44): "t64pending",
    (0x000F2D8D, 0x3, 0x001EDE6C): "t64pending",
    (0x000F2DB4, 0x3, 0x001EDE94): "t64pending",
    (0x000F2DDB, 0x3, 0x001EDEB8): "t64pending",
    (0x000F2E02, 0x3, 0x001EDEDC): "t64pending",
    (0x000F2E26, 0x3, 0x001EDF00): "t64pending",
    (0x000F2E4A, 0x3, 0x001EDF28): "t64pending",
    (0x000F2E6E, 0x3, 0x001EDF28): "t64pending",
    (0x000F2E92, 0x3, 0x001EDF50): "t64pending",
    (0x000F2EDD, 0x3, 0x001EDF9C): "t64pending",
    (0x000F2F04, 0x3, 0x001EDFC0): "t64pending",
    (0x000F2F04, 0x1F, 0x0012C0E8): "t64pending",
    (0x000F2FAC, 0x3, 0x001EE030): "t64pending",
    (0x000F2FD3, 0x3, 0x001EE030): "t64pending",
    (0x000F5735, 0xD, 0x001DA760): "t64pending",
    (0x000F5FD4, 0xC, 0x001EE6D4): "t64pending",
    (0x000F5FD4, 0x53, 0x001EE6C4): "t64pending",
    (0x000F5FD4, 0x95, 0x001EE6B8): "t64pending",
    (0x000F5FD4, 0xD7, 0x001EE6AC): "t64pending",
    (0x000F5FD4, 0x119, 0x001EE69C): "t64pending",
    (0x000F5FD4, 0x15B, 0x001EE68C): "t64pending",
    (0x000F5FD4, 0x19D, 0x001EE678): "t64pending",
    (0x000F5FD4, 0x1DF, 0x001EE664): "t64pending",
    (0x000F5FD4, 0x2A5, 0x001C9CA0): "t64pending",
    (0x000F5FD4, 0x2E7, 0x001EE63C): "t64pending",
    (0x000F5FD4, 0x329, 0x001EE620): "t64pending",
    (0x000F5FD4, 0x36B, 0x001EE60C): "t64pending",
    (0x000F5FD4, 0x3AD, 0x001EE5F4): "t64pending",
    (0x000F5FD4, 0x3EF, 0x001EE5E0): "t64pending",
    (0x000F5FD4, 0x431, 0x001EE5C4): "t64pending",
    (0x000F5FD4, 0x4B5, 0x001EE5AC): "t64pending",
    (0x000F64E9, 0x14, 0x001EE6EC): "t64pending",
    (0x000F64E9, 0x6B, 0x001EE6E4): "t64pending",
    (0x000F6913, 0xA, 0x001EE790): "t64pending",
    (0x000F6913, 0x4E, 0x001EE77C): "t64pending",
    (0x000F6A36, 0xB, 0x001EE7CC): "t64pending",
    (0x000F6A36, 0x33, 0x001EE7C4): "t64pending",
    (0x000F6A36, 0x58, 0x001EE7BC): "t64pending",
    (0x000F6A36, 0x7D, 0x001EE7B4): "t64pending",
    (0x000F7552, 0x17, 0x001EE800): "t64pending",
    (0x000F7552, 0x87, 0x001EE7EC): "t64pending",
    (0x000F7782, 0x39, 0x001EE818): "t64pending",
    (0x000F88BB, 0x16, 0x001EEA70): "t64pending",
    (0x00126052, 0x2, 0x00239B70): "t64pending",
    (0x00126052, 0x9, 0x000F0B6E): "t64pending",
    (0x00126052, 0xF, 0x001F7178): "t64pending",
    (0x0012608B, 0x2, 0x00239B6C): "t64pending",
    (0x0012608B, 0x9, 0x000F0B6E): "t64pending",
    (0x0012608B, 0xF, 0x001F71C0): "t64pending",
    (0x00132797, 0x31, 0x001F8CE0): "t64pending",
    (0x00132811, 0x19, 0x001F8D00): "t64pending",
    (0x00132811, 0x76, 0x001F8CEC): "t64pending",
    (0x001328C1, 0x2D, 0x001F8D28): "t64pending",
    (0x001328C1, 0x92, 0x001F8D18): "t64pending",
    (0x001328C1, 0xB9, 0x001F8D0C): "t64pending",
    (0x00132A5D, 0x26, 0x001F8D38): "t64pending",
    (0x00132A5D, 0x91, 0x001F8D38): "t64pending",
    (0x00132C94, 0x22, 0x001F8D6C): "t64pending",
    (0x001331EC, 0x174, 0x001F8E48): "t64pending",
    (0x001333B2, 0x15, 0x001F9018): "t64pending",
    (0x001333B2, 0x41, 0x001F9000): "t64pending",
    (0x001333B2, 0x7E, 0x001F8FF0): "t64pending",
    (0x001333B2, 0xA7, 0x001F8FD8): "t64pending",
    (0x001333B2, 0xD0, 0x001F8FD8): "t64pending",
    (0x001333B2, 0xF9, 0x001F8FC0): "t64pending",
    (0x001333B2, 0x122, 0x001F8FAC): "t64pending",
    (0x001333B2, 0x14B, 0x001F8F98): "t64pending",
    (0x001333B2, 0x174, 0x001F8F7C): "t64pending",
    (0x001333B2, 0x19D, 0x001F8F68): "t64pending",
    (0x001333B2, 0x1C6, 0x001F8F54): "t64pending",
    (0x001333B2, 0x1EF, 0x001F8F40): "t64pending",
    (0x001333B2, 0x218, 0x001F8F28): "t64pending",
    (0x001333B2, 0x241, 0x001F8F10): "t64pending",
    (0x001333B2, 0x284, 0x001F8EF4): "t64pending",
    (0x001333B2, 0x2AD, 0x001F8ED8): "t64pending",
    (0x001333B2, 0x2F0, 0x001F8EBC): "t64pending",
    (0x001333B2, 0x319, 0x001F8EA4): "t64pending",
    (0x001333B2, 0x35C, 0x001F8E8C): "t64pending",
    (0x001333B2, 0x385, 0x001F8E7C): "t64pending",
    (0x001333B2, 0x3B2, 0x001F8E6C): "t64pending",
    (0x001333B2, 0x3DB, 0x001F8E54): "t64pending",
    (0x00138E1E, 0xE, 0x001FA7C8): "t64pending",
    # 6.4 T14.c3: 81 keys opened by re-cut t64b (T14 pins, commit 74f8887de) in newly named or sized bodies, 64 targets,
    # each with a proposal in derived/name_sites/pins.txt; listed for a later pin pass (T14 runs one re-cut).
    (0x00043EDF, 0x12, 0x001D1144): "t64bpending",
    (0x00043EDF, 0x1B, 0x001D10D0): "t64bpending",
    (0x00075CCD, 0x12, 0x001DD504): "t64bpending",
    (0x00075CCD, 0x1B, 0x001DD490): "t64bpending",
    (0x00075D56, 0x12, 0x001DD5D4): "t64bpending",
    (0x00075D56, 0x1B, 0x001DD560): "t64bpending",
    (0x0007603F, 0x8, 0x00075F53): "t64bpending",
    (0x0007603F, 0xE, 0x001DD7F8): "t64bpending",
    (0x0007DD2B, 0xE, 0x001DF100): "t64bpending",
    (0x00083C6A, 0x12, 0x001E0598): "t64bpending",
    (0x00083C6A, 0x35, 0x000838AB): "t64bpending",
    (0x00083F50, 0xE, 0x001E07A8): "t64bpending",
    (0x00083F68, 0xA, 0x001E0810): "t64bpending",
    (0x000874B7, 0x18, 0x001E1558): "t64bpending",
    (0x000874B7, 0x1D, 0x00086FD1): "t64bpending",
    (0x000946C3, 0xE, 0x001E4EE8): "t64bpending",
    (0x00095317, 0x12, 0x001E51F8): "t64bpending",
    (0x00095317, 0x1B, 0x001E5188): "t64bpending",
    (0x00095317, 0x5C, 0x001E5174): "t64bpending",
    (0x00095317, 0xA0, 0x001E5164): "t64bpending",
    (0x00095401, 0x12, 0x001E5298): "t64bpending",
    (0x00095401, 0x1B, 0x001E5228): "t64bpending",
    (0x00095401, 0x5C, 0x001E5218): "t64bpending",
    (0x00095401, 0xA0, 0x001E5208): "t64bpending",
    (0x00095989, 0x8, 0x000954EB): "t64bpending",
    (0x00095989, 0xD, 0x001E53F8): "t64bpending",
    (0x00095989, 0x19, 0x001E5380): "t64bpending",
    (0x00095989, 0x23, 0x001E536C): "t64bpending",
    (0x00095989, 0x33, 0x001E535C): "t64bpending",
    (0x000959DB, 0x8, 0x000954EB): "t64bpending",
    (0x000959DB, 0xD, 0x001E54A0): "t64bpending",
    (0x000959DB, 0x19, 0x001E5428): "t64bpending",
    (0x000959DB, 0x23, 0x001E5418): "t64bpending",
    (0x000959DB, 0x33, 0x001E5408): "t64bpending",
    (0x00095A2D, 0x8, 0x000954EB): "t64bpending",
    (0x00095A2D, 0xD, 0x001E5548): "t64bpending",
    (0x00095A2D, 0x19, 0x001E54D0): "t64bpending",
    (0x00095A2D, 0x23, 0x001E54C0): "t64bpending",
    (0x00095A2D, 0x33, 0x001E54B0): "t64bpending",
    (0x00095AFD, 0x12, 0x001E55E4): "t64bpending",
    (0x00095AFD, 0x1B, 0x001E5570): "t64bpending",
    (0x00095AFD, 0x5C, 0x001E5558): "t64bpending",
    (0x0009BDEC, 0xE, 0x001E6790): "t64bpending",
    (0x0009C186, 0x10, 0x001E69C0): "t64bpending",
    (0x0009C3D4, 0xE, 0x001E6A98): "t64bpending",
    (0x0009D248, 0x10, 0x001E6E88): "t64bpending",
    (0x000F5F04, 0xD, 0x001EE588): "t64bpending",
    (0x000F5F04, 0x19, 0x001EE518): "t64bpending",
    (0x000F5F04, 0x23, 0x001EE500): "t64bpending",
    (0x00138658, 0x8, 0x00138628): "t64bpending",
    (0x00138658, 0xE, 0x001FA078): "t64bpending",
    (0x00138670, 0x8, 0x00138628): "t64bpending",
    (0x00138670, 0xE, 0x001FA0E0): "t64bpending",
    (0x00138688, 0x8, 0x00138628): "t64bpending",
    (0x00138688, 0xE, 0x001FA148): "t64bpending",
    (0x001386A0, 0x8, 0x00138628): "t64bpending",
    (0x001386A0, 0xE, 0x001FA1B0): "t64bpending",
    (0x001386B8, 0x8, 0x00138628): "t64bpending",
    (0x001386B8, 0xE, 0x001FA218): "t64bpending",
    (0x001386D0, 0x8, 0x00138628): "t64bpending",
    (0x001386D0, 0xE, 0x001FA280): "t64bpending",
    (0x001386E8, 0x8, 0x00138628): "t64bpending",
    (0x001386E8, 0xE, 0x001FA2E8): "t64bpending",
    (0x00138700, 0x8, 0x00138628): "t64bpending",
    (0x00138700, 0xE, 0x001FA350): "t64bpending",
    (0x00138718, 0x8, 0x00138628): "t64bpending",
    (0x00138718, 0xE, 0x001FA3B8): "t64bpending",
    (0x00138730, 0x8, 0x00138628): "t64bpending",
    (0x00138730, 0xE, 0x001FA420): "t64bpending",
    (0x00138748, 0x8, 0x00138628): "t64bpending",
    (0x00138748, 0xE, 0x001FA488): "t64bpending",
    (0x00138760, 0x8, 0x00138628): "t64bpending",
    (0x00138760, 0xE, 0x001FA4F0): "t64bpending",
    (0x00138778, 0x8, 0x00138628): "t64bpending",
    (0x00138778, 0xE, 0x001FA558): "t64bpending",
    (0x00138790, 0x8, 0x00138628): "t64bpending",
    (0x00138790, 0xE, 0x001FA5C0): "t64bpending",
    (0x001387A8, 0x8, 0x00138628): "t64bpending",
    (0x001387A8, 0xE, 0x001FA628): "t64bpending",
    (0x001387C0, 0x8, 0x00138628): "t64bpending",
    (0x001387C0, 0xE, 0x001FA690): "t64bpending",
}


def check_cut(rows):
    """Every pool site whose target is pinned in symbols_pin.txt, resolved or not (3.2 T4): the cut object has a relocation
    at the site naming one of the target's table names; every other unresolved site: residue, or ACCEPTED_SITES (4.4 T18)."""
    try:
        pin = byte_compare.setup(argparse.Namespace(symbols=None, xbe=None, config=None))[0]
    except byte_compare.Refuse as e:
        raise Refuse(str(e))
    pinned, names = set(), defaultdict(set)
    for va, _k, _sz, nm, src in load_table():
        names[va].add(nm)
    for ln in need(SYMS_PIN).read_text(encoding="utf-8").splitlines():
        if ln.strip() and not ln.startswith("#"):
            pinned.add(int(ln.split()[0], 16))
    res_t = {int(x["target"], 16) for x in load_jsonl(need(OUT / "residue.jsonl"))}
    cut, objs, fails, npin, nres = byte_compare.cut_dir(pin), {}, [], 0, 0
    acc = defaultdict(list)
    for r in rows:
        for s in r["sites"]:
            t, where = s["target"], f"{r['symbol']} 0x{r['va']:08X} +0x{s['off']:X} -> 0x{s['target']:08X}"
            if t in pinned:
                nm = cut_name(cut, objs, r["unit"], r["symbol"], s["off"])
                if nm in names[t] or nm and nm.rpartition("::")[2] in names[t]:  # Ghidra library namespace (XAPILIB::)
                    npin += 1
                elif nm is None and (r["va"], s["off"], t) in ACCEPTED_SITES:  # 5.3 T13.2: no relocation at a listed site
                    acc[ACCEPTED_SITES[(r["va"], s["off"], t)]].append((r["va"], s["off"], t))
                else:
                    fails.append(f"FAIL {where} {s['kind']}: pinned {sorted(names[t])}, cut relocation names {nm}")
            elif s["resolved"] is not None:
                continue
            elif t in res_t:
                nres += 1
            elif (r["va"], s["off"], t) in ACCEPTED_SITES:
                acc[ACCEPTED_SITES[(r["va"], s["off"], t)]].append((r["va"], s["off"], t))
            else:
                fails.append(f"FAIL {where}: neither pinned nor residue")
    seen = {k for ks in acc.values() for k in ks}
    for k in sorted(set(ACCEPTED_SITES) - seen):
        fails.append(f"STALE 0x{k[0]:08X} +0x{k[1]:X} -> 0x{k[2]:08X}: {ACCEPTED_REASONS[ACCEPTED_SITES[k]][0]}")
    for key in ACCEPTED_REASONS:  # 5.1 T8 (O10): pointers checked, not just printed
        fails += _pointer_fails(key)
    print(f"name_sites --check-cut: {len(rows)} pool rows; pinned sites cut-named {npin}, unresolved residue {nres}, "
          f"accepted {len(seen)}, FAIL {len(fails)}")
    for key in ACCEPTED_REASONS:
        if acc[key]:
            print(f"  accepted {len(acc[key])}: {ACCEPTED_REASONS[key][0]} (commit {ACCEPTED_REASONS[key][1]},"
                  f" {ACCEPTED_REASONS[key][2]})")
    for ln in fails[:200]:
        print(f"  {ln}")
    return 1 if fails else 0


def pool_rows(path):
    rows = load_jsonl(need(path))
    ms = tomllib.loads(need(MATCHED).read_text(encoding="utf-8"))
    matched = {(f["symbol"], f["va"] if isinstance(f["va"], int) else int(str(f["va"]), 16))
               for f in ms.get("function", [])}
    return [r for r in rows if (r["symbol"], r["va"]) not in matched]


DATA_RECS = {0x110D: False, 0x110C: False, 0x1008: True, 0x1007: True}  # S_GDATA32, S_LDATA32, _ST: pascal name
PROMO_SRC = "proto-pdb-public+site-corr+data-bytes"
PROMO_REASONS = ("proto-name", "literal-differs", "real-differs", "vtable-no-slots", "no-type", "type-size",
                 "no-proto-bytes", "bss", "pointer-unnamed", "pointer-unchecked", "pointer-differs", "bytes-differ",
                 "zero-bytes")
PROMO_KINDS = ("vtable", "global", "string", "float")


def data_records(img, cfg=None):
    """{"glob"|"mod": {proto VA: {record name: {typind}}}} of S_GDATA32/S_LDATA32 (and _ST) records: global symbol
    stream, module streams; also loads pdb_types' TPI. PDB re-read here: pdb_info.parse_pdb keeps publics only.
    cfg: local_paths.json path (default config/local_paths.json; candidates passes its --config, 3.4 T16)."""
    import pdb_types
    st = pdb_info.read_streams(vv_inputs.input_path("prototype_dir", "default.pdb", vv_inputs.load_config(cfg))
                               .read_bytes())["streams"]
    pdb_types.load_tpi(st)
    out = {"glob": defaultdict(lambda: defaultdict(set)), "mod": defaultdict(lambda: defaultdict(set))}

    def scan(b, key):
        for kind, p in pdb_info.iter_records(b):
            if kind in DATA_RECS and len(p) >= 10:
                ti, off, seg = struct.unpack_from("<IIH", p, 0)
                if 1 <= seg <= len(img.psecs):
                    out[key][img.base + img.psecs[seg - 1]["va"] + off][pdb_info._cstr(p, 10, DATA_RECS[kind])].add(ti)

    dbi = st[3]
    symrec, modi_sz = struct.unpack_from("<H", dbi, 20)[0], struct.unpack_from("<i", dbi, 24)[0]
    if symrec != 0xFFFF and st[symrec]:
        scan(st[symrec], "glob")
    o, end = 64, 64 + modi_sz  # module info walk as pdb_info.parse_pdb
    while o + 64 <= end:
        sn, symsz = struct.unpack_from("<HI", dbi, o + 34)
        o2 = dbi.index(b"\0", o + 64) + 1
        o = (dbi.index(b"\0", o2) + 1 + 3) & ~3
        if sn != 0xFFFF and sn < len(st) and st[sn]:
            scan(st[sn][4:symsz], "mod")
    return out


def promote_inputs(with_promoted=False):
    """-> (site-corr data pins [(va, name)] in VA order, accepted {va: {names}}) from symbols.txt (status in
    units_seed.STATUSES) and symbols_pin.txt (status in candidates.PIN_STATUSES). with_promoted (planted-data control):
    pins already promoted by this route (source PROMO_SRC) join the pin list, so the control runs after --apply."""
    import candidates
    import symbol_statuses
    pins, acc = [], defaultdict(set)
    for tab, ok in ((SYMS, symbol_statuses.STATUSES), (SYMS_PIN, candidates.PIN_STATUSES)):
        for ln in need(tab).read_text(encoding="utf-8").splitlines():
            if not ln.strip() or ln.startswith("#"):
                continue
            f = ln.split()
            va, nm = int(f[0], 16), " ".join(f[3:-2])
            if f[-1] in ok:
                acc[va].add(nm)
                if with_promoted and tab == SYMS_PIN and f[1] == "data" and f[-2] == PROMO_SRC:
                    pins.append((va, nm))
            elif tab == SYMS_PIN and f[1] == "data" and f[-1] == "site-corr":
                pins.append((va, nm))
    return sorted(pins), acc


def rec_size(drecs, P, N):
    """Route step b: the S_GDATA32/S_LDATA32 records at proto VA P named N (global stream first, then modules) ->
    their one pdb_types.tsize (int), else the reason "no-type" | "type-size". Also candidates' member extents (3.4 T16)."""
    import pdb_types
    # data records carry the undecorated name: rec named N = N itself, `_` + rec (C), or `?` + rec scope reversed `@@`
    q = lambda r: N in (r, "_" + r) or N.startswith("?" + "@".join(reversed(r.split("::"))) + "@@")
    tis = (set().union(*(t for r, t in drecs["glob"].get(P, {}).items() if q(r)))
           or set().union(*(t for r, t in drecs["mod"].get(P, {}).items() if q(r))))
    if not tis:
        return "no-type"
    try:
        sizes = set().union(*(pdb_types.tsize(t) for t in tis))
    except (pdb_types.TypeSizeError, KeyError):
        return "type-size"
    if len(sizes) != 1:
        return "type-size"
    return sizes.pop()


def route_one(img, pubs, byname, pub_vas, drecs, R, N, acc):
    """The 3.3 T8 data byte route for retail VA R named N; first failing step gives the one reason."""
    kind = ("vtable" if N.startswith("??_7") else "string" if N.startswith("??_C@")
            else "float" if N.startswith("__real@") else "global")
    e = {"va": f"0x{R:08X}", "name": N, "kind": kind, "protoVA": None, "size": None, "verdict": "fail",
         "reason": None, "pointers": []}

    def fail(r):
        e["reason"] = r
        return e

    ps = byname.get(N, ())
    if len(ps) != 1:
        return fail("proto-name")
    P = next(iter(ps))
    e["protoVA"] = f"0x{P:08X}"
    if kind in ("string", "float"):
        e["size"] = str_len(img, N, P) if kind == "string" else (len(N) - len("__real@")) // 2
        if not check(img, None, pubs, None, pub_vas, R, N, kind, P)[0]:
            return fail("literal-differs" if kind == "string" else "real-differs")
        e["verdict"] = "pass"
        return e
    slot_offs = set()
    if kind == "vtable":
        slots = vt_slots(img, pub_vas, P, R)
        if not slots:
            return fail("vtable-no-slots")
        S, slot_offs = 4 * len(slots), {4 * k for k in range(len(slots))}
    else:
        S = rec_size(drecs, P, N)
        if isinstance(S, str):
            return fail(S)
    e["size"] = S
    pb, rb = img.pbytes(P, S), img.rbytes(R, S)
    if pb is None:
        return fail("no-proto-bytes")
    if rb is None:
        return fail("bss")
    offs = sorted(slot_offs | {o for o in range(0, S - 3) if P + o in img.prelocs})
    first, agree = None, 0
    for o in offs:
        PT, RT = struct.unpack_from("<I", pb, o)[0], struct.unpack_from("<I", rb, o)[0]
        names, ok_n = pubs.get(PT, set()), acc.get(RT, set())
        ok = bool(names & ok_n)
        agree += ok
        e["pointers"].append({"off": o, "protoTarget": f"0x{PT:08X}", "retailTarget": f"0x{RT:08X}", "agree": ok})
        if not ok and first is None:
            first = "pointer-unnamed" if not names else "pointer-unchecked" if not ok_n else "pointer-differs"
    if first:
        return fail(first)
    mp, mr = bytearray(pb), bytearray(rb)
    for o in offs:
        mp[o:o + 4] = mr[o:o + 4] = b"\0\0\0\0"
    if mp != mr:
        return fail("bytes-differ")
    if not agree and not any(mp):
        return fail("zero-bytes")
    e["verdict"] = "pass"
    return e


def promote_route(img, pubs, pins, acc):
    """Route every pin; pins that pass join the accepted names; repeat to a fixed point (VA order). -> [entry]."""
    byname = defaultdict(set)
    for va, ns in pubs.items():
        for n in ns:
            byname[n].add(va)
    pub_vas, drecs = sorted(pubs), data_records(img)
    acc = defaultdict(set, {k: set(v) for k, v in acc.items()})
    res, passed = {}, set()
    while True:
        grew = False
        for va, nm in pins:
            if va in passed:
                continue
            e = res[va] = route_one(img, pubs, byname, pub_vas, drecs, va, nm, acc)
            if e["verdict"] == "pass":
                passed.add(va)
                acc[va].add(nm)
                grew = True
        if not grew:
            break
    return [res[va] for va, _n in pins], (byname, pub_vas, drecs)


def apply_promote(entries, unit):
    """Rewrite in place the passing pins' lines (VA + `data` + `site-corr`, not by name); -> lines rewritten.
    Refuse when a passing VA has not exactly one such line."""
    good = {int(e["va"], 16) for e in entries if e["verdict"] == "pass"}
    if not good:
        return 0
    lines = SYMS_PIN.read_bytes().decode("utf-8").split("\n")
    hits = defaultdict(list)
    for i, ln in enumerate(lines):
        f = ln.split()
        if ln.strip() and not ln.startswith("#") and f[1] == "data" and f[-1] == "site-corr" and int(f[0], 16) in good:
            hits[int(f[0], 16)].append(i)
    bad = sorted(va for va in good if len(hits[va]) != 1)
    if bad:
        raise Refuse(f"--apply: {len(bad)} passing VA(s) without exactly one data site-corr pin line, e.g. "
                     + ", ".join(f"0x{v:08X}" for v in bad[:4]))
    for va in good:
        i = hits[va][0]
        lines[i] = lines[i].rsplit(" ", 2)[0] + f" {PROMO_SRC} disasm-verified"
    text = "\n".join(lines)
    sep = "" if text.endswith("\n") else "\n"
    text += (sep + f"# 3.3 T8 name_sites --promote-data{' --unit ' + unit if unit else ''}: {len(good)} lines promoted "
             f"in place; evidence docs/evidence/correspondence.md \"## Data byte route (3.3 T8)\"\n")
    SYMS_PIN.write_bytes(text.encode("utf-8"))
    return len(good)


def run_promote(img, pubs, rows, unit, apply):
    pins, acc = promote_inputs()
    pins = [p for p in pins if not p[1].startswith("??_7")]  # 5.5 T5 (I77): pin_rows refuses ??_7 data (name-kind-vs-tag)
    if unit:
        ts = {s["target"] for r in rows if r["unit"] == unit for s in r["sites"]}
        pins = [p for p in pins if p[0] in ts]
    ents, _ = promote_route(img, pubs, pins, acc)
    OUT.mkdir(parents=True, exist_ok=True)
    with open(OUT / "promote.jsonl", "w", encoding="utf-8", newline="\n") as f:
        for e in ents:
            f.write(json.dumps(e, sort_keys=True) + "\n")
    vc = Counter(e["verdict"] for e in ents)
    rc = Counter(e["reason"] for e in ents if e["reason"])
    kc = Counter((e["kind"], e["verdict"]) for e in ents)
    print(f"name_sites --promote-data{' --unit ' + unit if unit else ''}: {len(ents)} site-corr data pin(s); "
          f"pass {vc['pass']}, fail {vc['fail']}")
    print("  kinds: " + ", ".join(f"{k} pass {kc[(k, 'pass')]} fail {kc[(k, 'fail')]}" for k in PROMO_KINDS))
    print("  reasons: " + ", ".join(f"{r} {rc[r]}" for r in PROMO_REASONS if rc[r]))
    print(f"  wrote {OUT.relative_to(REPO).as_posix()}/promote.jsonl")
    if apply:
        n = apply_promote(ents, unit)
        print(f"  promoted {n} line(s) in place in {SYMS_PIN}")
    return 0


CORR = OUT / "corr.jsonl"  # 4.2 T7 --promote-corr
CORR_TMP = byte_compare._phase_run_dir() / "promote_corr"  # was REPO / ".run" / "4.2" / "t7" (4.2 T13)
CORR_ROUTES = ("slots", "bundle", "func", "near")  # was ("slots", "bundle", "func"); 4.2 T9 adds near (D115)
CORR_SRC = {"slots": "proto-pdb-public+site-corr+slot-bytes corr-verified",  # D113 (pin_rows TAGS)
            "bundle": "proto-pdb-public+site-corr+site-bundle corr-verified",
            "func": "proto-pdb-public+site-corr+callee-bytes disasm-verified",
            "near": "proto-pdb-public+anchor-window+caller-xref near-corr"}  # D115 (= NEAR_SRC)


def corr_near(st):
    """4.2 T9 (D115): {va: size} of site-corr func rows where near_check(one of the row's proto VAs, va) passes and the
    Ghidra function at va is contiguous with no table start inside (as --near's extent gates); size = its Ghidra size."""
    table = load_table()
    img, pubs, procs = load()
    ctx = near_ctx(img, pubs, procs)
    gf = {int(g["entry"], 16): (g["size"], int(g["bodyMax"], 16)) for g in load_jsonl(need(
        REPO / "derived" / "ghidra" / f"retail-{img.pin[:8]}" / "applied" / "functions.jsonl"))}
    tstarts = sorted({va for va, *_ in table})
    out = {}
    for r in st.rows:
        if r.get("status") != "site-corr" or r.get("kind") != "func" or r.get("tag") != "proto-pdb-public+site-corr":
            continue
        va, g = r["va"], gf.get(r["va"])
        if not any(near_check(ctx, p, va)["verdict"] == "pass" for p in r.get("protos", ())) or g is None \
                or g[0] != g[1] - va + 1 or any(va < s < va + g[0] for s in tstarts):
            continue
        out[va] = g[0]
    return out


def corr_state():
    """4.2 T7: pin_rows' state over SYMS_PIN, its lines, and the site-corr candidates (bss included, kind "bss")."""
    import pin_rows
    try:
        st = pin_rows.state()
        if SYMS_PIN.resolve() != pin_rows.PIN.resolve():
            st = st.replant(SYMS_PIN)
    except pin_rows.Refuse as e:
        raise Refuse(f"pin_rows: {e}")
    lines = SYMS_PIN.read_bytes().decode("utf-8").split("\n")
    near = corr_near(st)  # 4.2 T9 (D115)
    cands = []
    for r in st.rows:
        if r["status"] != "site-corr" or r["tag"] != "proto-pdb-public+site-corr":
            continue
        n, va, size = r["name"], r["va"], None
        if r["kind"] == "func" and va in near:  # 4.2 T9: near_check evidence -> near-corr, pin_rows decides
            route, kind, size = "near", "func", near[va]
        elif r["kind"] == "func":
            route, kind = "func", "func"
            size = next((st.procs[p] for p in r["protos"] if st.procs.get(p)), None)
        elif n.startswith(("??_C@", "__real@")):
            continue
        else:
            route = "slots" if n.startswith("??_7") else "bundle"
            kind = ("bss" if st.img.rbytes(va, 1) is None else "vtable" if route == "slots"
                    else "typeinfo" if n.startswith("__TI") else "global")
        f = lines[r["line"] - 1].split()
        if not f or int(f[0], 16) != va or f[3] != n:
            raise Refuse(f"--promote-corr: pin line {r['line']} is not 0x{va:08X} {n}")
        cands.append({"va": va, "name": n, "kind": kind, "route": route, "line": r["line"], "rk": r["kind"],
                      "size": size})
    return st, lines, cands


def corr_text(c, name=None):
    sz = f"0x{c['size']:X}" if c["size"] else "-"
    return f"0x{c['va']:08X} {c['rk']} {sz} {name or c['name']} {CORR_SRC[c['route']]}"


def corr_key(r):
    return (r.get("va"), r.get("name"), r.get("kind"), r.get("status"), r.get("tag"), tuple(r["fails"]),
            tuple(r["notes"]), r.get("site"))


def corr_replant(st, lines, texts, tag, strict=True):
    """Copy of the pin file with {line: text} retagged, replanted through pin_rows -> {line: row}. Refuse when a row
    not in texts differs from the real file's state (strict; a planted name may legitimately move other rows' results:
    then the count is printed)."""
    import pin_rows
    out = list(lines)
    for i, t in texts.items():
        out[i - 1] = t
    CORR_TMP.mkdir(parents=True, exist_ok=True)
    p = CORR_TMP / f"{tag}.txt"
    p.write_bytes("\n".join(out).encode("utf-8"))
    try:
        s = st.replant(p)
    except pin_rows.Refuse as e:
        raise Refuse(f"pin_rows: {e}")
    finally:
        p.unlink()
        try:
            CORR_TMP.rmdir()
        except OSError:
            pass
    by = {r["line"]: r for r in s.rows}
    diff = [r["line"] for r in st.rows if r["line"] not in texts and (r["line"] not in by
                                                                      or corr_key(r) != corr_key(by[r["line"]]))]
    if not strict and len(by) == len(st.rows):
        print(f"  {len(diff)} non-candidate row(s) changed by the plants")
    elif diff or len(by) != len(st.rows):
        raise Refuse(f"--promote-corr: {len(diff)} non-candidate row(s) changed by the retag, e.g. lines "
                     + ", ".join(map(str, diff[:4])))
    return by


def apply_replant(pins, lines):
    """4.2 T10 (C0193, C0194): the new pin lines appended to a copy of the pin file, replanted through pin_rows (the
    locked checker decides). A line is kept when its row has no fails and, for a caller-xref pin, its byte check passed
    (site-only: no byte route, T10 brief); repeated until the kept set is stable. Refuse when any existing row's fails
    change. -> (kept lines, {line: why})."""
    import pin_rows
    try:
        st = pin_rows.state()
        if SYMS_PIN.resolve() != pin_rows.PIN.resolve():
            st = st.replant(SYMS_PIN)
    except pin_rows.Refuse as e:
        raise Refuse(f"pin_rows: {e}")
    base = SYMS_PIN.read_bytes().decode("utf-8")
    base += "" if not base or base.endswith("\n") else "\n"
    nb = len(base.split("\n")) - 1  # the appended lines start at nb + 1
    drop = {ln: "site-only (no byte check)" for e, ln in zip(pins, lines)
            if e.get("via") == "caller-xref" and e["evidence"] != "checked"}
    while True:
        keep = [ln for ln in lines if ln not in drop]
        if not keep:
            return [], drop
        CORR_TMP.mkdir(parents=True, exist_ok=True)
        p = CORR_TMP / "apply.txt"
        p.write_bytes((base + "".join(ln + "\n" for ln in keep)).encode("utf-8"))
        try:
            s = st.replant(p)
        except pin_rows.Refuse as e:
            raise Refuse(f"pin_rows: {e}")
        finally:
            p.unlink()
            try:
                CORR_TMP.rmdir()
            except OSError:
                pass
        by = {r["line"]: r for r in s.rows}
        moved = [r["line"] for r in st.rows if r["line"] not in by or r["fails"] != by[r["line"]]["fails"]]
        if moved:
            raise Refuse(f"--apply: {len(moved)} existing pin row(s) change result, e.g. lines "
                         + ", ".join(map(str, moved[:4])))
        bad = {}
        for i, ln in enumerate(keep, nb + 1):
            r = by.get(i)
            if r is None or r.get("va") != int(ln.split()[0], 16):
                raise Refuse(f"--apply: replanted line {i} is not {ln.split()[0]}")
            if r["fails"]:
                bad[ln] = ";".join(r["fails"])
        if not bad:
            return keep, drop
        drop.update(bad)


def run_promote_corr(bss, apply, task=None):
    st, lines, cands = corr_state()
    cands = [c for c in cands if bss or c["kind"] != "bss"]
    by = corr_replant(st, lines, {c["line"]: corr_text(c) for c in cands}, "promote")
    ents = []
    for c in cands:
        r = by[c["line"]]
        if r.get("va") != c["va"] or r.get("name") != c["name"]:
            raise Refuse(f"--promote-corr: replanted line {c['line']} is not 0x{c['va']:08X}")
        ents.append({"va": f"0x{c['va']:08X}", "name": c["name"], "kind": c["kind"], "route": c["route"],
                     "verdict": "fail" if r["fails"] else "pass", "reason": ";".join(r["fails"]) or None})
    OUT.mkdir(parents=True, exist_ok=True)
    with open(CORR, "w", encoding="utf-8", newline="\n") as f:
        for e in ents:
            f.write(json.dumps(e, sort_keys=True) + "\n")
    rv = Counter((e["route"], e["verdict"]) for e in ents)
    rc = Counter((e["route"], e["reason"]) for e in ents if e["reason"])
    print(f"name_sites --promote-corr{' --bss' if bss else ''}: {len(ents)} candidate(s); pass "
          f"{sum(rv[(r, 'pass')] for r in CORR_ROUTES)}, fail {sum(rv[(r, 'fail')] for r in CORR_ROUTES)}")
    print("  routes: " + ", ".join(f"{r} pass {rv[(r, 'pass')]} fail {rv[(r, 'fail')]}" for r in CORR_ROUTES))
    for (r, why), k in sorted(rc.items()):
        print(f"  reason {r}: {why} {k}")
    print(f"  wrote {CORR.relative_to(REPO).as_posix()}")
    if apply:
        good = [c for c, e in zip(cands, ents) if e["verdict"] == "pass"]
        if good:
            out = list(lines)
            for c in good:
                out[c["line"] - 1] = corr_text(c)
            text = "\n".join(out)
            sep = "" if text.endswith("\n") else "\n"
            run = f"{byte_compare._phase_run_dir().name} {task}"  # was the literal `# 4.2 T7` (4.3 T15): the run's phase, --task
            text += (sep + f"# {run} name_sites --promote-corr{' --bss' if bss else ''}: {len(good)} lines promoted in "
                     "place; checker tools/pin_rows.py corr-verified / callee route (D113), near route (D115, 4.2 T9)\n")
            SYMS_PIN.write_bytes(text.encode("utf-8"))
        print(f"  promoted {len(good)} line(s) in place in {SYMS_PIN}")
    return 0


NEAR_SRC ="proto-pdb-public+anchor-window+caller-xref"  # 3.4 T2 near-corr pin source
NEAR_REASONS = ("new", "upgrade", "already", "no-public", "multi-public", "not-func", "outside-window", "similarity-below",
                "similarity-drift", "no-xref", "xref-conflict", "fold", "va-two-rows", "named-differently",
                "name-two-vas", "inside-symbol", "no-ghidra-function", "ghidra-noncontiguous", "extent-overlap")
UNITS = REPO / "config" / "retail" / "units.toml"


def near_ctx(img, pubs, procs):
    """3.4 T2: indexes near_check reads, built once: proto_map identical LIS anchors (proto_map.lis_anchors over
    functions.jsonl identical rows), near rows by protoVA, retail exec section bounds, and the caller-xref index
    (C0059) over accepted table funcs (symbols.txt units_seed.STATUSES, symbols_pin.txt candidates.PIN_STATUSES;
    never site-corr, boundary, near-corr) whose unique proto public counterpart img.match()es: per rel mask with proto
    dest outside the caller, (pd, rd, caller VA)."""
    import candidates
    import symbol_statuses
    funcs = load_jsonl(need(FUNCS))
    anchors = proto_map.lis_anchors([(int(r["protoVA"], 16), int(r["targetVAs"][0], 16), r["length"])
                                     for r in funcs if r["class"] == "identical" and len(r["targetVAs"]) == 1])
    near = {int(r["protoVA"], 16): r for r in funcs if r["class"] == "near-identical" and r["candidateVA"]}
    secb = sorted((s["virtualAddr"], s["virtualAddr"] + s["rawSize"]) for s in img.x["sections"]
                  if s["flags"] & proto_map.SEC_EXEC)
    pubname = defaultdict(set)
    for v, ns in pubs.items():
        for n in ns:
            pubname[n].add(v)
    by_pd, by_rd = defaultdict(list), defaultdict(list)
    for tab, ok in ((SYMS, symbol_statuses.STATUSES), (SYMS_PIN, candidates.PIN_STATUSES)):
        for ln in need(tab).read_text(encoding="utf-8").splitlines():
            if not ln.strip() or ln.startswith("#"):
                continue
            f = ln.split()
            if f[1] != "func" or f[-1] not in ok or f[-1] in ("site-corr", "boundary", "near-corr"):
                continue
            cva, pv = int(f[0], 16), pubname.get(" ".join(f[3:-2]), set())
            if len(pv) != 1:
                continue
            cpva = next(iter(pv))
            ln_ = procs.get(cpva)
            m = img.match(cpva, cva, ln_) if ln_ else None
            if m is None:
                continue
            pb, rb = img.pbytes(cpva, ln_), img.rbytes(cva, ln_)
            for o, _w, k in m[1]:
                if k != "rel":
                    continue
                pd = target(pb, cpva, o, k)
                if cpva <= pd < cpva + ln_:
                    continue
                rd = target(rb, cva, o, k)
                by_pd[pd].append((rd, cva))
                by_rd[rd].append((pd, cva))
    return {"img": img, "pubs": pubs, "procs": procs, "anchors": anchors, "aprotos": [a[0] for a in anchors],
            "near": near, "secb": secb, "pubname": pubname, "by_pd": by_pd, "by_rd": by_rd}


def near_check(ctx, pva, rva):
    """3.4 T2: one verdict for a (protoVA, retailVA) pair; the first failing step is the reason.
    1 name: one PDB public N at pva (no-public, multi-public), pva a proto exec func (not-func). 2 window: rva in a
    proto_map gap range of pva's gap, anchors without pva's own pair (outside-window). 3 similarity: proto_map tokens
    and similarity >= THRESHOLD (similarity-below); a proto_map near row at its own candidateVA must reproduce its
    similarity within 0.01 (similarity-drift). 4 xref (C0059): agreeing caller sites (pd == pva, rd == rva) >= 1
    (no-xref), no conflicting ones (xref-conflict); callers at rva skipped."""
    img, procs = ctx["img"], ctx["procs"]
    out = {"verdict": "fail", "reason": None, "name": None, "sim": None, "window": None, "agree": 0, "conflicts": 0}
    ns = ctx["pubs"].get(pva, set())
    if len(ns) != 1:
        return dict(out, reason="multi-public" if ns else "no-public")
    out["name"] = next(iter(ns))
    ln = procs.get(pva)
    pb = img.pbytes(pva, ln) if ln else None
    if not img.pexec(pva) or pb is None:
        return dict(out, reason="not-func")
    anchors, aprotos = ctx["anchors"], ctx["aprotos"]
    if pva in aprotos:
        anchors = [a for a in anchors if a[0] != pva]
        aprotos = [a[0] for a in anchors]
    g = bisect.bisect_left(aprotos, pva)
    win = next(((a, b) for a, b in proto_map.gap_ranges(anchors, g, ctx["secb"]) if a <= rva < b), None)
    if win is None:
        return dict(out, reason="outside-window")
    out["window"] = f"0x{win[0]:08X}-0x{win[1]:08X}"
    ptok = proto_map.tokens(pb, pva, img.plo, img.phi)[0]
    rb = img.rbytes(rva, min(win[1], rva + 15 * len(ptok)) - rva) or b""
    ctok = proto_map.tokens(rb, rva, img.rlo, img.rhi)[0][:len(ptok)]
    sim = proto_map.similarity(ptok, ctok)
    out["sim"] = round(sim, 2)
    if sim < proto_map.THRESHOLD:
        return dict(out, reason="similarity-below")
    row = ctx["near"].get(pva)
    if row is not None and int(row["candidateVA"], 16) == rva and abs(sim - row["similarity"]) > 0.01:
        return dict(out, reason="similarity-drift")
    out["agree"] = sum(1 for rd, cva in ctx["by_pd"].get(pva, ()) if rd == rva and cva != rva)
    out["conflicts"] = (sum(1 for rd, cva in ctx["by_pd"].get(pva, ()) if rd != rva and cva != rva)
                        + sum(1 for pd, cva in ctx["by_rd"].get(rva, ()) if pd != pva and cva != rva))
    if not out["agree"]:
        return dict(out, reason="no-xref")
    if out["conflicts"]:
        return dict(out, reason="xref-conflict")
    return dict(out, verdict="pass", reason="pass")


def unit_of_va():
    """-> (va -> units.toml unit name | None, {name: unit dict}); text_start <= va < text_end (candidates.py rule)."""
    us = sorted((u for u in tomllib.loads(need(UNITS).read_text(encoding="utf-8"))["unit"] if "text_start" in u),
                key=lambda u: u["text_start"])
    st = [u["text_start"] for u in us]

    def f(va):
        i = bisect.bisect_right(st, va) - 1
        return us[i]["name"] if i >= 0 and va < us[i]["text_end"] else None
    return f, {u["name"]: u for u in us}


def near_rows(ctx):
    """proto_map near-identical rows with candidateVA and similarity >= THRESHOLD -> [(rva, pva, row)] in VA order."""
    return sorted((int(r["candidateVA"], 16), pva, r) for pva, r in ctx["near"].items()
                  if r["similarity"] is not None and r["similarity"] >= proto_map.THRESHOLD)


def size_bucket(n):
    lo, hi = next(((a, b) for a, b in BUCKETS if n is not None and n >= a and (b is None or n <= b)), (None, None))
    return "none" if lo is None else f"{lo}-{hi}" if hi else f">={lo}"


BUCKETS = ((1, 8), (9, 16), (17, 32), (33, 64), (65, 128), (129, None))  # = match_one.BUCKETS


def run_near(img, pubs, procs, table, apply):
    """3.4 T2 --near: every proto_map near row through near_check, then the production gates (fold, va-two-rows,
    already / named-differently, name-two-vas, inside-symbol, Ghidra extent). Writes near.jsonl, near_pins.txt."""
    ctx = near_ctx(img, pubs, procs)
    uof, _units = unit_of_va()
    folds = {int(e["retailVA"], 16) for e in load_jsonl(need(FOLDS))}
    gf = {int(g["entry"], 16): (g["size"], int(g["bodyMax"], 16)) for g in load_jsonl(need(
        REPO / "derived" / "ghidra" / f"retail-{img.pin[:8]}" / "applied" / "functions.jsonl"))}
    tab_va, tab_name = defaultdict(set), defaultdict(set)
    for va, _k, _sz, nm, _src in table:
        tab_va[va].add(nm)
        tab_name[nm].add(va)
    tstarts = sorted(tab_va)
    inside_retail, _ip = insiders(procs, table)
    rows = near_rows(ctx)
    nrva = Counter(rva for rva, _p, _r in rows)
    nline = Counter(va for va, *_ in table)
    upg = set()  # 3.4 T2 ruling: (va, name) of the one table line at va, a symbols_pin.txt unsized site-corr func
    for ln in need(SYMS_PIN).read_text(encoding="utf-8").splitlines():
        f = ln.split()
        if ln.strip() and not ln.startswith("#") and f[1] == "func" and f[2] == "-" and f[-1] == "site-corr" \
                and nline[int(f[0], 16)] == 1:
            upg.add((int(f[0], 16), " ".join(f[3:-2])))
    recs, lines, ups = [], [], {}
    for rva, pva, _r in rows:
        c = near_check(ctx, pva, rva)
        n = c["name"]
        size = gf[rva][0] if rva in gf else None
        reason = c["reason"]
        if c["verdict"] == "pass":
            if rva in folds:
                reason = "fold"
            elif nrva[rva] > 1:
                reason = "va-two-rows"
            elif tab_va[rva] and (rva, n) not in upg:
                reason = "already" if n in tab_va[rva] else "named-differently"
            elif tab_name[n] - {rva} or ctx["pubname"][n] - {pva}:
                reason = "name-two-vas"
            elif inside_retail(rva):
                reason = "inside-symbol"
            elif rva not in gf:
                reason = "no-ghidra-function"
            elif gf[rva][0] != gf[rva][1] - rva + 1:
                reason = "ghidra-noncontiguous"
            elif any(rva < s < rva + size for s in tstarts[bisect.bisect_right(tstarts, rva):
                                                              bisect.bisect_left(tstarts, rva + size)]):
                reason = "extent-overlap"
            elif (rva, n) in upg:  # 3.4 T2 ruling: the unsized site-corr line is rewritten in place, sized near-corr
                reason = "upgrade"
                ups[rva] = f"0x{rva:08X} func 0x{size:X} {n} {NEAR_SRC} near-corr"
            else:
                reason = "new"
                lines.append(f"0x{rva:08X} func 0x{size:X} {n} {NEAR_SRC} near-corr")
        recs.append({"protoVA": f"0x{pva:08X}", "va": f"0x{rva:08X}", "name": n, "unit": uof(rva), "size": size,
                     "sim": c["sim"], "verdict": "pass" if reason in ("new", "already", "upgrade") else "fail",
                     "reason": reason, "agree": c["agree"], "conflicts": c["conflicts"]})
    OUT.mkdir(parents=True, exist_ok=True)
    with open(OUT / "near.jsonl", "w", encoding="utf-8", newline="\n") as f:
        for x in recs:
            f.write(json.dumps(x, sort_keys=True) + "\n")
    (OUT / "near_pins.txt").write_bytes("".join(ln + "\n" for ln in lines).encode("utf-8"))
    rc = Counter(x["reason"] for x in recs)
    adm = [x for x in recs if x["verdict"] == "pass"]
    print(f"name_sites --near: {len(recs)} near row(s); admitted {len(adm)} (new {rc['new']}, upgrade "
          f"{rc['upgrade']}, already {rc['already']}); pins {len(lines)}, rewrites {len(ups)}")
    print("  by reason: " + ", ".join(f"{r} {rc[r]}" for r in NEAR_REASONS))
    bk = Counter(size_bucket(x["size"]) for x in adm)
    print("  admitted by size: " + ", ".join(f"{b} {bk[b]}" for b in [size_bucket(a) for a, _b in BUCKETS] + ["none"]))
    pu = Counter(x["unit"] or "(no unit)" for x in adm)
    print(f"  admitted per unit ({len(pu)} unit(s)): "
          + ", ".join(f"{u.replace(chr(92), '/').split('/')[-1]} {k}" for u, k in sorted(pu.items(), key=lambda t: (-t[1], t[0]))))
    print(f"  wrote {OUT.relative_to(REPO).as_posix()}/{{near.jsonl,near_pins.txt}}")
    lines = drop_disabled(lines)[0] if apply else lines  # 5.4 T1: no pin at a DISABLED VA (C0372)
    if apply and lines:
        have = {va for va, *_ in load_table()}
        dup = [ln.split()[0] for ln in lines if int(ln.split()[0], 16) in have]
        if dup:
            print(f"name_sites: REFUSED --apply: {len(dup)} VA(s) already named, e.g. {', '.join(dup[:4])}")
            return 2
        old = SYMS_PIN.read_bytes().decode("utf-8")
        hdr = (f"# 3.4 T2 name_sites --near: {len(lines)} lines; evidence docs/evidence/correspondence.md "
               f"\"## Near-identical naming (3.4 T2)\"")
        sep = "" if not old or old.endswith("\n") else "\n"
        SYMS_PIN.write_bytes((old + sep + hdr + "\n" + "".join(ln + "\n" for ln in lines)).encode("utf-8"))
        print(f"  applied {len(lines)} line(s) to {SYMS_PIN}")
    if apply and ups:  # 3.4 T2 ruling: one unsized site-corr func line per VA, rewritten in place
        done, out = set(), []
        for ln in SYMS_PIN.read_bytes().decode("utf-8").splitlines():
            f = ln.split()
            va = int(f[0], 16) if ln.strip() and not ln.startswith("#") else None
            if va in ups and f[1] == "func" and f[2] == "-" and f[-1] == "site-corr":
                if va in done:
                    print(f"name_sites: REFUSED --apply: two site-corr lines at 0x{va:08X}")
                    return 2
                done.add(va)
                ln = ups[va]
            out.append(ln)
        if done != set(ups):
            print(f"name_sites: REFUSED --apply: {len(set(ups) - done)} rewrite(s) without their line")
            return 2
        out.append(f"# 3.4 T2 name_sites --near: {len(ups)} site-corr func lines rewritten in place as sized near-corr")
        SYMS_PIN.write_bytes(("\n".join(out) + "\n").encode("utf-8"))
        print(f"  rewrote {len(ups)} line(s) in {SYMS_PIN}")
    return 0


AMB_CLS = ("bracket", "fold-alias", "fold-k1",  # 5.3 T3: the classes ruled at 5.3 T1 (D128, D129, D130)
           "k1", "D115", "D113", "caller-xref",  # T13.2.c3: the classes ruled at 5.1 T9
           "registerme", "abs-site")  # T11.1.c1: the classes ruled at 5.4 T10 (D133, D134 with D135 push starts)
AMB_VIA = {"bracket": "unit-bracket", "fold-alias": "fold-alias", "fold-k1": "fold-alias",  # pin_line tags (pin_rows TAGS)
           "k1": "site-corr", "caller-xref": "site-corr",  # T13.2.c3: +callee-bytes disasm-verified (check(), D114)
           "D115": "anchor-window+caller-xref",  # T13.2.c3: NEAR_SRC near-corr; D113 has no func tag (unwritable)
           "registerme": "literal",  # T11.1.c1: +callee-bytes disasm-verified (pin_rows route registerme, T23)
           "abs-site": "site-corr"}  # T11.1.c1: +callee-bytes disasm-verified when check() passes, else site-corr
AMB_NEW_CTL = ("k1-planted", "D115-planted", "D113-planted", "caller-xref-planted")  # T13.2.c3 --control
AMB_T11_CTL = ("registerme-planted", "abs-site-planted", "push-start-planted")  # T11.1.c1 --control (amb_t11_control)
AMB_T3 = ("bracket", "fold-alias", "fold-k1")  # --apply header `# 5.3 T3 ...`; others `# 5.3 T13.2 ...`
AMB_OUT = byte_compare._phase_run_dir() / "t3"


def amb_state(img, pubs, procs):
    """5.3 T3: (S, tab_va, tab_name, pub_vas, unit-of-VA) for the --ambiguous writer and its controls; S from
    pool_buckets.ruled_state (uncapped recount, C0366: bodies are recounted hits, not targetVAs)."""
    import pool_buckets
    S = pool_buckets.ruled_state(img, pubs, near_ctx(img, pubs, procs), SYMS_PIN)  # T11.1.c1: abs callers from SYMS_PIN
    S.pred = {"bracket": pool_buckets.bracket, "fold-alias": pool_buckets.fold_alias, "fold-k1": pool_buckets.fold_k1,
              "k1": pool_buckets.cls_k1, "D115": pool_buckets.cls_d115, "D113": pool_buckets.cls_d113,
              "caller-xref": pool_buckets.cls_caller_xref,  # T13.2.c3
              "registerme": pool_buckets.cls_registerme,  # T11.1.c1 (D133)
              "abs-site": lambda S_, P, t: pool_buckets.cls_abs_site(S_, P, t) or amb_push_start(S_, P, t)}  # D134, D135
    S.gf = {int(g["entry"], 16): (g["size"], int(g["bodyMax"], 16)) for g in load_jsonl(need(  # D115 size (run_near)
        REPO / "derived" / "ghidra" / f"retail-{img.pin[:8]}" / "applied" / "functions.jsonl"))}
    tab_va, tab_name = defaultdict(set), defaultdict(set)
    for va, _k, _sz, nm, _src in load_table():
        tab_va[va].add(nm)
        tab_name[nm].add(va)
    return S, tab_va, tab_name, sorted(pubs), unit_of_va()[0]


def amb_verdict(S, procs, tab_va, tab_name, pub_vas, cls, P, t):
    """5.3 T3: the writer's own chain for (P, t): class predicate (fold-k1: at an already-named body), the publics not
    yet at t (no other name at t for bracket/fold-alias, none named elsewhere), callee bytes (check(), D114).
    T13.2.c3: D113 ends no-func-slot-route; D115 skips check() (near-corr, Ghidra extent as size).
    -> (None, [entry]) or (reason, [])."""
    if not S.pred[cls](S, P, t) or cls == "fold-k1" and not tab_va.get(t):
        return f"class-{cls}", []
    ns = sorted(S.pubs.get(P, ()))
    new = [n for n in ns if n not in tab_va.get(t, ())]
    if cls != "fold-k1" and tab_va.get(t, set()) - set(ns):
        return "body-named-other", []
    if not new:
        return "already-named", []
    if any(tab_name[n] - {t} for n in new):
        return "name-elsewhere", []
    if cls == "D113":  # T13.2.c3: pin_rows TAGS has no func corr-verified slot route (slots/slotnames are data only)
        return "no-func-slot-route", []
    if cls == "D115":  # T13.2.c3: near_check passed (class step); no callee bytes (D115), size = Ghidra extent (run_near)
        g = S.gf.get(t)
        if g is None:
            return "no-ghidra-function", []
        if g[0] != g[1] - t + 1:
            return "ghidra-noncontiguous", []
        return None, [{"va": f"0x{t:08X}", "name": n, "kind": "func", "protoVA": f"0x{P:08X}", "evidence": "near",
                       "size": g[0], "already": False, "via": AMB_VIA[cls]} for n in new]
    ok, fsz = check(S.img, procs, S.pubs, tab_va, pub_vas, t, ns[0], "func", P)
    if not ok and cls != "abs-site":  # T11.1.c1: abs-site without callee bytes is site-corr (D134)
        return "callee-bytes", []
    if cls == "abs-site" and t not in S.eset.get(P, ()):  # D135 push start: size = the proto proc length
        fsz = procs.get(P)
    if cls == "bracket":
        r = amb_bracket_down(S, procs, tab_va, tab_name, P, t, fsz)
        if r:
            return r, []
    return None, [{"va": f"0x{t:08X}", "name": n, "kind": "func", "protoVA": f"0x{P:08X}",
                   "evidence": "checked" if ok else "site", "size": fsz, "already": False, "via": AMB_VIA[cls]}
                  for n in new]


def amb_push_site(S, P, t):
    """T11.1.c1 (D135): every accepted-caller abs site of P agrees on t (agree >= 1, conflicts 0, no other proto dest
    pushed to t), each one a `push imm32` (0x68 before the mask), t no Ghidra entry and no gap."""
    if t in S.entries or t in S.gaps or P not in S.rlen:
        return False
    sites = [(rd, c) for rd, c in S.abs_pd.get(P, ()) if c != t]
    return (any(rd == t for rd, _c in sites) and all(rd == t for rd, _c in sites)
            and all(pd == P for pd, c in S.abs_rd.get(t, ()) if c != t)
            and all(S.img.rbytes(c + S.abs_off[(P, t, c)] - 1, 1) == b"\x68" for _rd, c in sites))


def amb_push_start(S, P, t):
    """T11.1.c1 (D135): an abs-site dest that is no Ghidra entry, named only when its push sites hold (amb_push_site:
    accepted callers are named and masked-equal by construction) and the body at t is masked-equal to the row."""
    return amb_push_site(S, P, t) and S.img.match(P, t, S.rlen[P]) is not None


def amb_bracket_down(S, procs, tab_va, tab_name, P, t, n):
    """T13.2 (bracket only; check() unchanged): dtor-not-own when a ??_G/??_E public's class has a table ??1<Class>@@
    at X and no retail rel call/jmp out of the body reaches X; callee-down when a rel dest out of the body is unnamed
    in the table and the proto dest (same mask) is unsized or not masked-equal to it. -> reason or None."""
    img = S.img
    pb, rb = img.pbytes(P, n), img.rbytes(t, n)
    outs = [(target(pb, P, o, k), target(rb, t, o, k)) for o, _w, k in proto_map.mask_proc(pb, P, img.plo, img.phi)[0]
            if k == "rel" and not t <= target(rb, t, o, k) < t + n]
    for nm in sorted(S.pubs.get(P, ())):
        if nm.startswith(("??_G", "??_E")) and "@@" in nm:
            own = "??1" + nm[4:nm.index("@@") + 2]
            xs = {x for k, vs in tab_name.items() if k.startswith(own) for x in vs}
            if xs and not xs & {rd for _pd, rd in outs}:
                return "dtor-not-own"
    for pd, rd in outs:
        if {x for x in tab_va.get(rd, ()) if (rd, x) not in NEAR_CORR}:
            continue
        # T13.2 expert: a near-corr name is a name (D115); it must agree with the one proto public at pd, else refuse.
        # was: near-corr names counted as unnamed here (byte-compared), refusing matched 0x0002FBB8 (near-identical callee)
        nc = set(tab_va.get(rd, ()))
        if nc:
            ps = S.pubs.get(pd, ())
            if len(ps) == 1 and next(iter(ps)) in nc:
                continue
            return "callee-down"
        ln = procs.get(pd)
        if not ln or not img.masked_equal(pd, rd, ln):
            return "callee-down"
    return None


def amb_pairs(S, cls, uof):
    """Settled (P, t) pairs of one class over the recounted ambiguous rows, deterministic: unit of t, then t, then P.
    T11.1.c1: abs-site also tries each row's pushed dests (D135 non-entry)."""
    ps = {(P, t) for P, _r, es in S.A
          for t in set(es) | ({rd for rd, _c in S.abs_pd.get(P, ())} if cls == "abs-site" else set())  # T11.1.c1 D135
          if S.pred[cls](S, P, t)}
    return sorted(ps, key=lambda p: (uof(p[1]) or "~", p[1], p[0]))


def amb_replant(lines):
    """pin_rows' own route on the new lines: appended to a copy of the pin file, replanted (apply_replant's form). A
    line whose row fails, or whose VA carries an existing row whose result moves, is dropped; repeated to a fixed
    point. -> (kept lines, {line: why}); Refuse when an existing row moves at a VA with no new line."""
    import pin_rows
    try:
        st = pin_rows.state()
        if SYMS_PIN.resolve() != pin_rows.PIN.resolve():
            st = st.replant(SYMS_PIN)
    except pin_rows.Refuse as e:
        raise Refuse(f"pin_rows: {e}")
    base = SYMS_PIN.read_bytes().decode("utf-8")
    base += "" if not base or base.endswith("\n") else "\n"
    nb = len(base.split("\n")) - 1
    drop = {}
    while True:
        keep = [ln for ln in lines if ln not in drop]
        if not keep:
            return [], drop
        CORR_TMP.mkdir(parents=True, exist_ok=True)
        p = CORR_TMP / "ambiguous.txt"
        p.write_bytes((base + "".join(ln + "\n" for ln in keep)).encode("utf-8"))
        try:
            s = st.replant(p)
        except pin_rows.Refuse as e:
            raise Refuse(f"pin_rows: {e}")
        finally:
            p.unlink()
            try:
                CORR_TMP.rmdir()
            except OSError:
                pass
        by = {r["line"]: r for r in s.rows}
        moved = {r["va"] for r in st.rows if r["line"] not in by or r["fails"] != by[r["line"]]["fails"]}
        bad = {}
        for i, ln in enumerate(keep, nb + 1):
            r = by.get(i)
            if r is None or r.get("va") != int(ln.split()[0], 16):
                raise Refuse(f"--ambiguous: replanted line {i} is not {ln.split()[0]}")
            if r["fails"]:
                bad[ln] = ";".join(r["fails"])
            elif r["va"] in moved:
                bad[ln] = "moves-existing-row"
        if not bad:
            if moved - {int(ln.split()[0], 16) for ln in keep}:
                raise Refuse(f"--ambiguous: {len(moved)} existing pin row(s) change result")
            return keep, drop
        drop.update(bad)


def run_ambiguous(img, pubs, procs, cls, cap, apply):
    """5.3 T3 --ambiguous CLS [--max N] [--apply]: candidate bodies from pool_buckets' predicate, the writer's chain
    (amb_verdict), then pin_rows' route (amb_replant). Writes AMB_OUT/ambiguous_<cls>.txt; --apply appends the lines to
    the pin file. --max N: the first N bodies in order."""
    S, tab_va, tab_name, pub_vas, uof = amb_state(img, pubs, procs)
    pairs = amb_pairs(S, cls, uof)
    pset = set(pairs)
    pP = {P for P, _t in pairs if cls == "abs-site"}  # T11.1.c1: D135 dests are no row body
    rows = [P for P, _r, es in S.A if any((P, t) in pset for t in es) or P in pP]
    byt = defaultdict(set)
    for P, t in pairs:
        byt[t].add(P)
    why, pins = Counter(), []
    for P, t in pairs:
        if cls != "fold-k1" and len(byt[t]) > 1:  # two protos would name one body: D119 one name
            why["body-two-protos"] += 1
            continue
        r, es = amb_verdict(S, procs, tab_va, tab_name, pub_vas, cls, P, t)
        if r:
            why[r] += 1
            continue
        pins += es
    bvas = list(dict.fromkeys(e["va"] for e in pins))  # bodies in order
    if cap is not None:
        bvas = bvas[:cap]
        pins = [e for e in pins if e["va"] in set(bvas)]
    nb = len(bvas)
    seen, lines = set(), []
    for e in pins:
        ln = pin_line(e)
        if ln not in seen:
            seen.add(ln)
            lines.append(ln)
    kept, drop = amb_replant(lines) if lines else ([], {})
    AMB_OUT.mkdir(parents=True, exist_ok=True)
    out = AMB_OUT / f"ambiguous_{cls}.txt"
    out.write_bytes("".join(ln + "\n" for ln in kept).encode("utf-8"))
    print(f"name_sites --ambiguous {cls}{f' --max {cap}' if cap is not None else ''}: rows {len(rows)}, settled pairs "
          f"{len(pairs)}, bodies {len(byt)}; writer refused " + (", ".join(f"{k} {v}" for k, v in sorted(why.items()))
                                                                 or "0"))
    print(f"  candidate lines {len(lines)} (bodies {nb}); pin_rows agree {len(kept)}, disagree {len(drop)}"
          + (" (" + ", ".join(f"{k} {v}" for k, v in sorted(Counter(w for w in drop.values()).items())) + ")"
             if drop else ""))
    print(f"  wrote {len(kept)} line(s) to {out.relative_to(REPO).as_posix()}")
    if cls == "bracket":  # T13.2: kept bodies with masked-identical proto rows of the same module
        kva = {int(ln.split()[0], 16) for ln in kept}
        bp = list(dict.fromkeys((int(e["va"], 16), int(e["protoVA"], 16)) for e in pins if int(e["va"], 16) in kva))
        sib = amb_siblings(S, procs, bp)
        so = AMB_OUT / "ambiguous_bracket_siblings.txt"
        so.write_bytes("".join(f"0x{t:08X} {sorted(S.pubs.get(P, ('?',)))[0]} siblings: "
                               + " ".join(f"0x{q:08X} {n}" for q, n in sib[t]) + "\n"
                               for t, P in bp if t in sib).encode("utf-8"))
        print(f"  siblings flagged {len(sib)} of {len(bp)} kept bodies; wrote {so.relative_to(REPO).as_posix()}")
    if cls == "abs-site":  # T11.1.c1: entry / D135 non-entry pairs, callers, push sites of the kept non-entry bodies
        kva = {int(ln.split()[0], 16) for ln in kept}
        rmc = lambda c: any(n.startswith("??0RegisterMe@") for n in tab_va.get(c, ()))  # noqa: E731
        ne = [(P, t) for P, t in pairs if t not in S.eset.get(P, ())]
        cs = {c for P, t in pairs for rd, c in S.abs_pd.get(P, ()) if rd == t and c != t}
        so = AMB_OUT / "ambiguous_abs-site_push_starts.txt"
        so.write_bytes("".join(f"0x{t:08X} {sorted(S.pubs.get(P, ('?',)))[0]} push 0x{c + S.abs_off[(P, t, c)] - 1:08X}"
                               f" caller 0x{c:08X}\n" for P, t in ne if t in kva
                               for rd, c in S.abs_pd.get(P, ()) if rd == t and c != t).encode("utf-8"))
        print(f"  pairs entry {len(pairs) - len(ne)}, non-entry (D135) {len(ne)}; callers {len(cs)} (RegisterMe "
              f"{sum(map(rmc, cs))}, other accepted {sum(not rmc(c) for c in cs)}); kept non-entry bodies "
              f"{len({t for _P, t in ne} & kva)}, kept site-corr lines {sum(ln.endswith(' site-corr') for ln in kept)}; "
              f"wrote {so.relative_to(REPO).as_posix()}")
    kept = drop_disabled(kept)[0] if apply else kept  # 5.4 T1: no pin at a DISABLED VA (C0372)
    if apply and kept:
        old = SYMS_PIN.read_bytes().decode("utf-8")
        sep = "" if not old or old.endswith("\n") else "\n"
        hdr = (f"# 5.3 T3 name_sites --ambiguous {cls}: {len(kept)} lines; pin_rows replant kept (D128-D130)"
               if cls in AMB_T3 else  # T13.2.c3: the class in the header, the tag on each line
               f"# 5.4 T11.1 name_sites --ambiguous {cls}: {len(kept)} lines; pin_rows replant kept (D133-D135)"
               if cls in ("registerme", "abs-site") else
               f"# 5.3 T13.2 name_sites --ambiguous {cls}: {len(kept)} lines; pin_rows replant kept")
        SYMS_PIN.write_bytes((old + sep + hdr + "\n" + "".join(ln + "\n" for ln in kept)).encode("utf-8"))
        print(f"  applied {len(kept)} line(s) to {SYMS_PIN}")
    return 0


def amb_siblings(S, procs, bodies):
    """T13.2: {t: [(protoVA, name)]} for each kept body (t, P): the other proto_map rows sharing a module with P whose
    masked bytes (mask_proc + proto .reloc sites, as proto_map) equal P's."""
    import pool_buckets
    fx = pool_buckets.candidates.load_jsonl(pool_buckets.candidates.need(pool_buckets.candidates.FUNCS))
    img, prs = S.img, sorted(S.img.prelocs)
    by = defaultdict(list)  # (module, length) -> [row]
    for r in fx:
        for m in r.get("modules") or ():
            by[(m, r["length"])].append(r)

    def key(va, n):
        b = img.pbytes(va, n)
        if b is None or n <= 0:
            return None
        ms = {o for o, _w, _k in proto_map.mask_proc(b, va, img.plo, img.phi)[0]}
        ms |= {x - va for x in prs[bisect.bisect_left(prs, va):bisect.bisect_left(prs, va + n)]}
        b = bytearray(b)
        for o in ms:
            b[o:o + 4] = b"\0" * len(b[o:o + 4])
        return bytes(b)

    out, memo = {}, {}
    for t, P in bodies:
        rp = next((r for r in fx if int(r["protoVA"], 16) == P), None)
        if rp is None:
            continue
        kp = key(P, rp["length"])
        sib = set()
        for m in rp.get("modules") or ():
            for r in by[(m, rp["length"])]:
                q = int(r["protoVA"], 16)
                if q != P:
                    if q not in memo:
                        memo[q] = key(q, r["length"])
                    if kp is not None and memo[q] == kp:
                        sib.add((q, sorted(r["names"])[0] if r.get("names") else "?"))
        if sib:
            out[t] = sorted(sib)
    return out


def controls():
    """6.3 T5: name_sites_controls (the --control bodies), loaded on --control only. The running module registers as
    sys.modules["name_sites"] first, so the controls see its live SYMS_PIN (--pins) and drop_disabled."""
    sys.modules.setdefault("name_sites", sys.modules[__name__])
    import name_sites_controls
    return name_sites_controls


def main(argv):
    global MIN_ROWS, SYMS_PIN
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--unit", help="one units.toml unit name (exact, or the .obj basename)")
    ap.add_argument("--apply", action="store_true", help="append pins.txt lines to config/retail/symbols_pin.txt")
    ap.add_argument("--rows", default=str(CAND), help="candidates jsonl (default derived/candidates/candidates.jsonl)")
    ap.add_argument("--control", choices=("positive", "positive-planted", "planted", "planted-data", "near-positive",
                                                 "near-planted",
                                                 "near-callee-planted", "planted-corr", "bracket-positive",
                                                 "bracket-planted", "bracket-ambiguous", "fold-alias-planted",
                                                 "fold-k1-planted", "bracket-own-dtor", "disabled-apply") + AMB_NEW_CTL
                                                 + AMB_T11_CTL)
    ap.add_argument("--ambiguous", choices=AMB_CLS,
                    help="5.3 T3: dry writer over the ambiguous rows of one ruled class (D128-D130; T13.2.c3: k1, "
                         "D115, D113, caller-xref; T11.1.c1: registerme, abs-site); lines to "
                         ".run/<phase>/t3/ambiguous_<class>.txt; --apply appends them to the pin file")
    ap.add_argument("--max", type=int, metavar="N", help="with --ambiguous: the first N bodies (unit, then VA)")
    ap.add_argument("--near", action="store_true",
                    help="3.4 T2: name proto_map near-identical rows (near_check + gates); --apply appends near_pins.txt")
    ap.add_argument("--doc", action="store_true", help="also write docs/matching/naming_residue.md (all rows)")
    ap.add_argument("--check-cut", action="store_true",
                    help="every pinned pool site: cut relocation at its offset names the pin; other unresolved: residue or"
                         " ACCEPTED_SITES (STALE if a listed site no longer fails); exit 0/1")
    ap.add_argument("--promote-data", action="store_true",
                    help="3.3 T8 data byte route over site-corr data pins; --apply rewrites the passing lines in place")
    ap.add_argument("--promote-corr", action="store_true",
                    help="4.2 T7 site-corr pins through pin_rows' corr/callee routes; --apply rewrites passing lines")
    ap.add_argument("--task", help="T<n>, required with --promote-corr --apply: names the run in the pin file's comment line (4.3 T15)")
    ap.add_argument("--bss", action="store_true", help="--promote-corr, --control planted-corr: include bss data rows (off by default)")
    ap.add_argument("--min-rows", type=int, default=MIN_ROWS, metavar="N",
                    help=f"4.2 T10: second pass over residue targets blocking >= N pool rows (default {MIN_ROWS})")
    ap.add_argument("--pins", metavar="FILE",
                    help="5.5 T5: read (and with --apply write) FILE, a path under .run/, instead of symbols_pin.txt")
    if "NAME_SITES_SYMS_PIN" in os.environ:
        print("name_sites: REFUSED env NAME_SITES_SYMS_PIN is no longer read (5.5 T5); use --pins FILE under .run/")
        return 2
    try:
        a = ap.parse_args(argv)
    except SystemExit as e:
        return 0 if e.code == 0 else 2
    if a.pins:
        p = Path(a.pins).resolve()
        if (REPO / ".run").resolve() not in p.parents:
            print(f"name_sites: REFUSED --pins {a.pins}: not under .run/ (config/ is never written through --pins)")
            return 2
        SYMS_PIN = p
    if a.min_rows < 1:
        print("name_sites: REFUSED --min-rows takes N >= 1")
        return 2
    MIN_ROWS = a.min_rows
    C = controls() if a.control else None  # 6.3 T5: the control bodies live in name_sites_controls.py
    if a.control == "disabled-apply":
        if len([x for x in argv if x.startswith("--")]) != 1:
            print(f"name_sites: REFUSED --control {a.control} runs alone")
            return 2
        try:
            return C.run_disabled_control()
        except Refuse as e:
            print(f"name_sites: REFUSED {e}")
            return 2
    amb_ctl = a.control in ("bracket-positive", "bracket-planted", "bracket-ambiguous", "fold-alias-planted",
                            "fold-k1-planted", "bracket-own-dtor") + AMB_NEW_CTL + AMB_T11_CTL
    if a.max is not None and (not a.ambiguous or a.max < 1) or (a.ambiguous or amb_ctl) and (
            a.unit or a.doc or a.near or a.check_cut or a.promote_data or a.promote_corr or a.bss
            or a.ambiguous and a.control or amb_ctl and a.apply):
        print("name_sites: REFUSED --ambiguous takes only --max N (N >= 1) and --apply; --control bracket-*/fold-* "
              "run alone")
        return 2
    if a.ambiguous or amb_ctl:
        try:
            img, pubs, procs = load()
            return (run_ambiguous(img, pubs, procs, a.ambiguous, a.max, a.apply) if a.ambiguous
                    else C.run_amb_control(img, pubs, procs, a.control))
        except Refuse as e:
            print(f"name_sites: REFUSED {e}")
            return 2
    if a.promote_corr and (a.control or a.check_cut or a.unit or a.near or a.promote_data or a.doc):
        print("name_sites: REFUSED --promote-corr takes no --control/--check-cut/--unit/--near/--promote-data/--doc")
        return 2
    if a.promote_corr and a.apply and not re.fullmatch(r"T\d+(\.c\d+)?", a.task or "") or a.task and not (a.promote_corr and a.apply):
        print(f"name_sites: REFUSED --task T<n> goes with --promote-corr --apply, and that needs it (got {a.task!r})")
        return 2
    if a.bss and not (a.promote_corr or a.control == "planted-corr"):
        print("name_sites: REFUSED --bss goes with --promote-corr or --control planted-corr")
        return 2
    if a.promote_data and (a.control or a.check_cut or a.doc):
        print("name_sites: REFUSED --promote-data takes no --control/--check-cut/--doc")
        return 2
    near_ctl = a.control in ("near-positive", "near-planted")
    if a.near and (a.unit or a.control or a.doc or a.check_cut or a.promote_data):
        print("name_sites: REFUSED --near takes only --apply")
        return 2
    if near_ctl and (a.apply or not a.unit):
        print("name_sites: REFUSED --control near-positive/near-planted take --unit U and no --apply")
        return 2
    if a.control and not near_ctl and (a.apply or a.unit):
        print("name_sites: REFUSED --control takes no --unit/--apply")
        return 2
    if (a.doc or a.check_cut) and (a.unit or a.control) or a.check_cut and (a.apply or a.doc):
        print("name_sites: REFUSED --doc/--check-cut take no --unit/--control; --check-cut runs alone")
        return 2
    try:
        rows = pool_rows(Path(a.rows))
        unit = None
        if a.unit:
            us = sorted({r["unit"] for r in (load_jsonl(need(Path(a.rows))) if near_ctl else rows)})
            hit = [u for u in us if u == a.unit] or [u for u in us if u.replace("/", "\\").split("\\")[-1].lower()
                                                     in (a.unit.lower(), a.unit.lower() + ".obj")]
            if len(hit) != 1:
                raise Refuse(f"--unit {a.unit}: {len(hit)} pool unit(s) match")
            unit = hit[0]
        if a.check_cut:
            return check_cut(rows)
        if a.promote_corr:
            return run_promote_corr(a.bss, a.apply, a.task)
        if a.control == "planted-corr":
            return C.run_planted_corr(a.bss)
        table = load_table()
        img, pubs, procs = load()
        if a.control in ("positive", "positive-planted"):
            return C.run_positive(img, pubs, procs, table, rows, plant=a.control == "positive-planted")
        if a.control == "planted":
            return C.run_planted(img, pubs, procs, table, rows)
        if a.control == "planted-data":
            return C.run_planted_data(img, pubs)
        if a.control == "near-positive":
            return C.run_near_positive(img, pubs, procs, unit, Path(a.rows))
        if a.control == "near-planted":
            return C.run_near_planted(img, pubs, procs, unit)
        if a.control == "near-callee-planted":
            return C.run_near_callee_planted(img, pubs, procs)
        if a.near:
            return run_near(img, pubs, procs, table, a.apply)
        if a.promote_data:
            return run_promote(img, pubs, rows, unit, a.apply)
        cands, residue, _ps, pub_vas = derive(img, pubs, procs, table, rows)
        named = resolve(img, procs, pubs, pub_vas, table, cands, residue)
        examined, pinned2 = second_pass(img, pubs, procs, pub_vas, table, cands, residue, named)
        aliases, akept = alias(img, procs, pubs, pub_vas, table, residue, named)
        kept = None
        if a.doc:
            kept = [e for e in promote_route(img, pubs, *promote_inputs())[0] if e["verdict"] == "fail"]
    except Refuse as e:
        print(f"name_sites: REFUSED {e}")
        return 2
    residue_all = list(residue)  # 3.4 T1: residue.jsonl always holds every row's residue (--check-cut reads it, C0139)
    if unit:
        residue = [x for x in residue if x["unit"] == unit]
        named = {t: e for t, e in named.items() if unit in e["units"]}
        aliases = {t: es for t, es in aliases.items() if unit in es[0]["units"]}
    pins = [named[t] for t in sorted(named) if not named[t]["already"]]
    apins = [e for t in sorted(aliases) for e in aliases[t] if not e["already"]]
    pins += apins
    lines = [pin_line(e) for e in pins]
    OUT.mkdir(parents=True, exist_ok=True)
    with open(OUT / "names.jsonl", "w", encoding="utf-8", newline="\n") as f:
        for t in sorted(named):
            e = dict(named[t], units=sorted(named[t]["units"]))
            f.write(json.dumps(e, sort_keys=True) + "\n")
        for t in sorted(aliases):
            for e in aliases[t]:
                f.write(json.dumps(dict(e, units=sorted(e["units"])), sort_keys=True) + "\n")
    residue.sort(key=lambda x: (x["target"], x["rowVA"], x["off"]))
    residue_all.sort(key=lambda x: (x["target"], x["rowVA"], x["off"]))
    with open(OUT / "residue.jsonl", "w", encoding="utf-8", newline="\n") as f:
        for x in residue_all:
            f.write(json.dumps(x, sort_keys=True) + "\n")
    (OUT / "pins.txt").write_bytes("".join(ln + "\n" for ln in lines).encode("utf-8"))
    ke = Counter((e["kind"], e["evidence"]) for e in pins)
    rr = Counter(x["reason"] for x in residue)
    print(f"name_sites{' --unit ' + unit if unit else ''}: {len(rows)} pool rows; "
          f"{len(named)} named VA(s), {len(pins)} pin(s), {sum(e['already'] for e in named.values())} already-named")
    for k in KINDS:
        print(f"  pins {k:6}: checked {ke[(k, 'checked')]}, site-only {ke[(k, 'site-only')]}")
    print(f"  callees downgraded (all rows): callee-name-conflict {len(DOWN['callee-name-conflict'])}, "
          f"callee-short (<8 unmasked bytes, no name-agreeing mask) {len(DOWN['callee-short'])}")
    print(f"  residue sites {len(residue)} ({len({x['target'] for x in residue})} VAs): "
          + ", ".join(f"{r} {rr[r]}" for r in REASONS))
    print(f"  second pass (all rows, residue targets blocking >= {MIN_ROWS} rows): examined {examined}, "
          f"pinned {pinned2} (caller-xref), kept {examined - pinned2}")
    print(f"  fold-alias (multi-public VAs): checked {len(aliases)}, pins {len(apins)}, "
          f"already-named {sum(e['already'] for es in aliases.values() for e in es)}, kept {akept}")
    print(f"  wrote {OUT.relative_to(REPO).as_posix()}/{{names.jsonl,residue.jsonl,pins.txt}}")
    if a.doc:
        write_doc(rows, residue, examined, pinned2, kept)
        print(f"  wrote {DOC.relative_to(REPO).as_posix()}")
        write_dup_doc(residue)
        print(f"  wrote {DUP_DOC.relative_to(REPO).as_posix()}")
    if a.apply and lines:
        return apply_write(pins, lines, unit)
    return 0


def apply_write(pins, lines, unit, replant=True):
    """--apply's filter and write (5.4 T1 factored out of main for the controls): the dup gate, the pin_rows replant
    (replant=False: skipped, the disabled-apply control), the append to SYMS_PIN. 5.4 T1: proposals at a DISABLED VA are dropped
    first (drop_disabled), and the write refuses while one remains. -> exit code."""
    lines, pins = drop_disabled(lines, pins)
    have = {va for va, *_ in load_table()}
    dup = [e["va"] for e in pins if int(e["va"], 16) in have]
    if dup:
        print(f"name_sites: REFUSED --apply: {len(dup)} VA(s) already named, e.g. {', '.join(dup[:4])}")
        return 2
    if replant:
        try:  # 4.2 T10: pin_rows replant decides every new line (C0193)
            kept, dropped = apply_replant(pins, lines)
        except Refuse as e:
            print(f"name_sites: REFUSED {e}")
            return 2
        with open(OUT / "apply.jsonl", "w", encoding="utf-8", newline="\n") as f:
            for ln in lines:
                f.write(json.dumps({"line": ln, "kept": ln in kept, "why": dropped.get(ln)}, sort_keys=True) + "\n")
        print(f"  replant: kept {len(kept)} of {len(lines)}; dropped "
              + (", ".join(f"{w} {k}" for w, k in sorted(Counter(w.split(";")[0] for w in dropped.values()).items()))
                 or "0") + f" (wrote {OUT.relative_to(REPO).as_posix()}/apply.jsonl)")
        lines = kept
    if not lines:
        return 0
    left = sorted({int(ln.split()[0], 16) for ln in lines} & set(disabled_pins()))
    if left:  # 5.4 T1: the backstop when the drop is bypassed
        print("name_sites: REFUSED --apply: DISABLED VA(s) in the apply set: " + ", ".join(f"0x{v:08X}" for v in left))
        return 2
    old = SYMS_PIN.read_bytes().decode("utf-8")
    hdr = (f"# 3.1 T6 name_sites{' --unit ' + unit if unit else ''}: {len(lines)} lines; evidence "
           f"docs/evidence/correspondence.md \"## Site-correspondence naming (3.1 T5)\"; 4.2 T10: pin_rows replant "
           f"kept, --min-rows {MIN_ROWS}")
    sep = "" if not old or old.endswith("\n") else "\n"
    SYMS_PIN.write_bytes((old + sep + hdr + "\n" + "".join(ln + "\n" for ln in lines)).encode("utf-8"))
    print(f"  applied {len(lines)} line(s) to {SYMS_PIN}")
    return 0


DISABLED_PIN = re.compile(r"# (0x[0-9A-Fa-f]{8}) \S+ ")


def disabled_pins(path=None):
    """5.4 T1 (I65.2, C0372): {va: [pin line]} of the commented pin lines (`# 0x<hex> <kind> ...`) in the contiguous
    run right after each `# DISABLED:` line of the pin file (load_table drops them; recut_cmp reads them the same way)."""
    out, run = {}, False
    for ln in need(path or SYMS_PIN).read_text(encoding="utf-8").splitlines():
        if ln.startswith("# DISABLED:"):
            run = True
            continue
        m = DISABLED_PIN.match(ln) if run else None
        if m:
            out.setdefault(int(m.group(1), 16), []).append(ln[2:])
        else:
            run = False
    return out


def drop_disabled(lines, pins=None):
    """5.4 T1 (I65.2, C0372): drop every proposed line (and its pins entry) at a DISABLED VA of the pin file, printing
    the dropped VAs. -> (lines, pins)."""
    dis = disabled_pins()
    keep = [i for i, ln in enumerate(lines) if int(ln.split()[0], 16) not in dis]
    hit = sorted({int(ln.split()[0], 16) for ln in lines} & set(dis))
    if hit:
        print("  dropped DISABLED VA(s): " + ", ".join(f"0x{v:08X}" for v in hit))
    return [lines[i] for i in keep], None if pins is None else [pins[i] for i in keep]


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
