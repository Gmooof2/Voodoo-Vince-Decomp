"""Bucket the unmatched candidate pool by verdict and by what each bucket needs (D29; T14, phase 2.5).

Usage: PY tools/pool_buckets.py [--out P]   (default docs/matching/pool_buckets.md)
       PY tools/pool_buckets.py --offpool [--flag-census DIR] [--out P]   (7.2 T3: only offpool_census.md beside P,
         tools/offpool_census.py; DIR: PY tools/flag_census.py --out DIR --flag /Ob1, the V7.1-O6 section)
Inputs: derived/candidates/candidates.jsonl (PY tools/candidates.py --write), docs/matching/attempts.jsonl (ledger),
config/matched_set.toml, config/retail/units.toml (opt), the delink cut derived/delink/retail-<pin8>/ (C0093 extent).
Each unmatched pool row lands in the first bucket whose test it meets (BUCKETS order). Exit 0 written; 1 the bucket
counts do not sum to pool minus matched; 2 refused (missing input, unit absent from units.toml or the cut).
3.4 T13 sections, each with a sum line checked against its proto_map class count (functions.jsonl):
- `## Near lane`: candidates rows with lane near, same bucket logic and BUCKETS, per-lane ranks.
- `## Named lane` (9.1 T3.c2): candidates rows with lane named, same bucket logic and BUCKETS, per-lane ranks; sum
  `named pool N = buckets + matched`.
- `## Near-identical outside the lane`: near-identical rows not in the lane, by the reason candidates.py excludes them
  (recomputed with its helpers; cross-checked against the lane row count). lane + outside == class count.
- `## Ambiguous`: class ambiguous by k = targetVAs that are Ghidra entries (applied/functions.jsonl): short-inline-copy,
  multiple-targets, other.
- `## Absent`: docs/evidence/qa_absent.md rows by QA result (QA evidence only, I5: no names derived).
- `## Lane sizing` (5.1 T9): ambiguous rows by settling class (k1, D115, D113, caller-xref, none) and near no-name rows
  by caller-site / vtable-slot reach; 8 in-memory plants (wrong body, wrong proto per class) must be refused. 5.4 T9:
  candidates registerme (RegisterMe ctor row and body push the same class-name literal) and abs-site with
  registerme-settled pairs as chain callers; creationFunc chain sum.
- `## Near sizing (5.4 T7)`: near lane unmatched by bucket x size bin and unit; name-not-admitted size `-` rows by
  sizing route (ghidra-extent, cut-extent, none); near reloc targets by naming route; `??_G` rows by their ctor's place;
  unit-not-delink rows by unit (settled-edge); fold rows (C0154 verdict); pilot ranking (top 8). Each a checked sum.
  6.3 T4: lane_sizing and near_sizing live in tools/pool_sizing.py; the NOTES / NOTES_VA / THINKER tables are loaded
  from config/pool_notes.toml at import.
Inputs added: derived/proto_map/retail-xbe/functions.jsonl, derived/dup_report/retail_folds.jsonl,
config/retail/symbols.txt + symbols_pin.txt, derived/ghidra/retail-<pin8>/applied/functions.jsonl, qa_absent.md.
A NOTES/NOTES_VA key no unmatched row uses fails (exit 1, `FAIL note key ...`): its row was matched, drop the key
(5.5 T6; was a WARN line). Refused (2) when candidates.fresh() reports candidates.jsonl stale against its inputs.
9.2.1 T7: `--offpool` without `--flag-census` is refused (2) when the offpool_census.md it would write has a filled
V7.1-O6 section (not the `not run:` stub; was: rewritten to the stub, cookbook/gen8/C0567, cookbook/gen8/C0572).
"""
EPILOG = """Exit 0 written; 1 a checked sum or note key fails (`pool_buckets: FAIL` lines); 2 refused: missing input,
  candidates.jsonl stale, cut check, unit absent from units.toml or the cut, --flag-census without --offpool,
  --offpool without --flag-census when the offpool_census.md it would write has a filled V7.1-O6 section.
Writes: a plain run rewrites tracked docs/matching/pool_buckets.md and ambiguous_residue.md (beside --out);
  --offpool writes only offpool_census.md beside --out (tracked docs/matching/offpool_census.md by default).
Full contract: the module docstring of tools/pool_buckets.py."""
import argparse
import bisect
import hashlib
import json
import re
import struct
import sys
import tomllib
from collections import Counter, defaultdict
from pathlib import Path
from types import SimpleNamespace

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO / "tools"))
if __name__ == "__main__":  # 6.3 T4: one instance; pool_sizing's `from pool_buckets import` takes this module
    sys.modules["pool_buckets"] = sys.modules[__name__]
import byte_compare  # noqa: E402
import candidates  # noqa: E402  near-lane exclusion helpers (3.4 T13)
import coff_info  # noqa: E402
import proto_map  # noqa: E402

CAND = REPO / "derived" / "candidates" / "candidates.jsonl"
import match_one  # noqa: E402  ledger files and order (4.4 T11)
LEDGER = match_one.LEDGER  # the frozen base; every reader takes match_one.ledger_paths() (4.4 T11)
MATCHED = REPO / "config" / "matched_set.toml"
UNITS = REPO / "config" / "retail" / "units.toml"
QA_ABSENT = REPO / "docs" / "evidence" / "qa_absent.md"
OUT = REPO / "docs" / "matching" / "pool_buckets.md"
STOP = 20  # START_HERE.md: stop at about 20 attempts without progress; an attempt = match_one.is_attempt (5.2 T7)

# Verdicts recorded only in task summaries (the ledger has no verdict field), kept in config/pool_notes.toml (6.3 T4):
# NOTES symbol -> (bucket, source); NOTES_VA VA -> (bucket, source) where one symbol names several folded rows;
# THINKER symbol -> M17 pa-thinker consultation.
with open(REPO / "config" / "pool_notes.toml", "rb") as _f:
    _PN = tomllib.load(_f)
NOTES = {k: tuple(v) for k, v in _PN["NOTES"].items()}
NOTES_VA = {int(k, 16): tuple(v) for k, v in _PN["NOTES_VA"].items()}
THINKER = dict(_PN["THINKER"])

# (key, verdict, needs); the order is the precedence.
BUCKETS = [
    ("wall-d45", "byte-matched only as `__asm` (rdtsc); D45 refuses an asm body",
     "nothing under the current rules: cl 13.10 has no `__rdtsc` intrinsic (C0084); permanent wall"),
    ("wall-dir32", "base-displacement DIR32 reloc the delink cut does not express; objdiff stays < 100 (C0155)",
     "a delink rule for base-disp DIR32 fields (C0155); source cannot fix it"),
    ("refused-by-tool", "the row's lane name is a pin only; matched_set / match_finish refused it until D118 (4.2 T5: "
     "a sized disasm-verified pin whose pin row passes pin_rows.py is added; 0x0010027B, 0x00125F98 pass add on a "
     "scratch list)",
     "match_finish on the row (D118 lifted the sole-name refusal); an unruled pin: its pin row passing pin_rows.py, or a symbols.txt func line "
     "(units_seed --write, never re-run on a hand-edited table; 4.2 T3)"),
    ("held-d78-inline", "match needed an inline helper absent from the PDB; held by the 3.4 T12 ruling (D78); "
     "D117 (4.2) frees them by a pointer local or hand forms, no helper",
     "match_finish with the D117 lever its note names (C0191); a row no allowed form matches goes to the developer"),
    ("wall-data-name", "a data target's only name is undecorated (PDB data records, C0129)",
     "a decorated data name for the target (T12)"),
    ("wall-vtable-relink", "ctor stores a vptr; the vtable target is unnamed, relink fails (C0123)",
     "vtable pins (C0129, 3.3 T4)"),
    ("xdk-callee-unnamed", "a callee in an XDK library unit has no symbol",
     "the XDK callee named (symbols pin)"),
    ("callee-unnamed", "a masked callee (CRT, EH funclet, template copy, XDK) has no usable decorated symbol (5.2 T12)",
     "the callee named by a sized symbols pin with its evidence (C0192, C0331)"),
    ("unit-coupled", "the row matches only together with unmatched code of its unit (a callee D127 bars, a dependent "
     "row, temp-label numbering) (5.2 T12)",
     "the coupled row matched first or in the same batch"),
    ("wall-d78", "no allowed source form found; the matching form needs a construct with no PDB record (D78) (5.2 T12)",
     "a ruling, or new evidence for the construct"),
    ("folded-template-name", "the callee is a folded template instance with no single name (T12)",
     "a fold-VA naming rule for the template instance (C0154)"),
    ("wall-thinker", f"attempted >= {STOP} times; pa-thinker consulted (M17), its round run, residuals unmoved: wall",
     "a new lever outside the consultation (the row's note names residuals and untried leads)"),
    ("held-d78", "objdiff 100 and bytes equal, held under NON_MATCHING by D78",
     "a source for the inlined callee's body (e.g. `Direct3D::Release`); the constant has no PDB/disasm/string origin"),
    ("inline-only", "header inline with no standalone emission from its own unit",
     "its unmatched caller matched first (MoviePlayer::IsActive: a caller in Intro.obj)"),
    ("cut-wall-attempted", "attempted; bytes equal but objdiff < 100; cut symbol runs past the row size (C0085)",
     "a function symbol at the unsymboled tail target in the delink cut; source cannot fix it"),
    ("cut-body-merged", "a pre-existing Ghidra body spans past the row into its neighbour's entry (ApplySymbols "
     "`inside`); a symbols pin cannot split it",
     "the merged body clipped at the neighbour's entry in ApplySymbols (rename path never clips), then a fresh cut"),
    ("relink-refused", "objdiff 100 and bytes equal, but the gate's relink refuses the unit (PE entry != pin entry: "
     "out-of-line COMDAT copy of a folded member, C0136); rows sharing the construct included",
     "a relink rule for out-of-line copies of folded COMDATs (tools/relink.py, verifier-locked: a plan decision)"),
    ("pin-only-alias", "self-alias folded VA named only by pins; since 3.4 T6.1 matched_set add passes (4.2 T3: all 8), so nothing refuses "
     "them (sole-name pins too since D118, 4.2 T5); was: match_finish refuses, no func line in symbols.txt (C0132)",
     "a draft under the alias name the source instantiates, then match_finish; no symbols.txt line (4.2 T3)"),
    ("past-stop-thinker", f"attempted >= {STOP} times without a match; pa-thinker consulted (M17)",
     "the consultation's lever tried, else filed as a wall"),
    ("past-stop", f"attempted >= {STOP} times (ledger or recorded scratch runs) without a match; thinker not yet consulted",
     "one pa-thinker consultation (M17) before any further attempt"),
    ("attempted-open", f"attempted < {STOP} times, no match, no recorded wall",
     "more attempts, from the ledger's best run (CK18)"),
    ("cut-nosym", "the cut has no function symbol with the row's name",
     "a function symbol for the row in the delink cut (delink/Ghidra naming)"),
    ("cut-extent", "never attempted; cut symbol extent > row size (C0093 tell)",
     "a function symbol at the unsymboled target past the row in the cut, else objdiff stays < 100"),
    ("bodymax", "Ghidra body ends before the row size (candidates `bodymax`)",
     "the Ghidra function boundary fixed, then a fresh cut"),
    ("stl-reloc", "library filter: a `std::` name (STL instantiation, or a fold with one) or an XDK module path; "
     "unresolved reloc targets",
     "both: the targets named (symbols pin or matched callee) and the STL route (explicit instantiation, C0096; T10.1)"),
    ("reloc-provisional", "reloc fails on provisional pins only (status outside STATUSES, e.g. site-corr, boundary)",
     "the pins verified (status promoted, e.g. disasm-verified) or the targets matched with a symbol"),
    ("reloc-code", "reloc gaps in the cut: >= 1 unresolved target, every unresolved target a call/jump (rel)",
     "the callees named: pinned in symbols or matched with a symbol (C0084, C0059)"),
    ("reloc-data", "reloc gaps in the cut: at least one unresolved absolute (abs) target",
     "the data or pointer targets named as symbols (globals, vtables, literals)"),
    ("stl", "library filter: a `std::` name (STL instantiation, or a fold with one) or an XDK module path; "
     "relocs clean",
     "the STL route: explicit instantiation from VC 7.1 headers (C0096; T10.1 `_Uninit_fill_n` matched this way)"),
    ("large", "passing, never attempted, larger than any matched function",
     "an untested size: expect more attempts per row (2.5 matched nothing this size)"),
    ("ready-opt-unknown", "passing, never attempted; unit `opt` is \"unknown\"",
     "the unit's opt decided by a one-flag control on its first claim (C0065), then a batch claim"),
    ("ready", "passing, never attempted; unit `opt` set",
     "a batch claim only (next batch input)"),
]


def refuse(msg):
    print(f"pool_buckets: REFUSED {msg}")
    sys.exit(2)


def sha8(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()[:12]


def as_int(v):
    return v if isinstance(v, int) else int(str(v), 16)


def assign(rows, matched, opt, pin, cut, led, maxsize, objs, used):
    """Bucket the unmatched rows of one lane (BUCKETS order); used collects the NOTES/NOTES_VA keys hit (3.4 T13)."""
    out, extra = defaultdict(list), Counter()
    targets = Counter()
    unmatched = [r for r in rows if (r["symbol"], r["va"]) not in matched]
    for r in unmatched:
        if r["unit"] not in opt:
            refuse(f"unit {r['unit']} not in units.toml")
        f = byte_compare.cut_dir(pin) / r["unit"].replace("\\", "__").replace("/", "__")
        if f.name not in objs:
            if not f.is_file():
                refuse(f"unit {r['unit']} absent from the cut {cut.relative_to(REPO)}")
            objs[f.name] = byte_compare.load_obj(f)[1]
        c = objs[f.name]
        fs = [y for y in c["symbols"].values() if byte_compare.is_func(y) and y["name"] == r["symbol"]]
        ext = None
        if fs:
            _s, lo, hi = byte_compare.extent(c, fs[0])
            ext = hi - lo
        runs = [x for x in {id(x): x for x in led[r["va"]] + led[r["symbol"]]}.values() if match_one.is_attempt(x)]
        tries = len(runs)  # 5.2 T7: match_one.is_attempt rows only (refusals and controls never count)
        ck = r["checks"]
        unres = [s for s in r["sites"] if s["resolved"] is None]
        note = NOTES.get(r["symbol"]) or NOTES_VA.get(r["va"])
        used.add(r["symbol"] if r["symbol"] in NOTES else r["va"] if note else None)
        if note:
            b = note[0]
            if b == "past-stop" and r["symbol"] in THINKER:
                b = "past-stop-thinker"
        elif runs and ext is not None and ext > r["size"]:
            b = "cut-wall-attempted"
        elif runs:
            b = ("past-stop-thinker" if r["symbol"] in THINKER else "past-stop") if tries >= STOP \
                else "attempted-open"
        elif ext is None:
            b = "cut-nosym"
        elif ext > r["size"]:
            b = "cut-extent"
        elif not ck["bodymax"]["pass"]:
            b = "bodymax"
        elif not ck["library"]["pass"] and not ck["reloc"]["pass"]:
            b = "stl-reloc"  # 8.3 T17 (K33b): every library-failing row; stdsig-reloc gone (std sig now passes)
        elif not ck["reloc"]["pass"]:
            b = ("reloc-data" if any(s["kind"] != "rel" for s in unres) else "reloc-code") if unres                 else "reloc-provisional"
            ut = {s["target"] for s in unres}
            if len(ut) == 1:
                extra[(b, "one")] += 1
                targets[next(iter(ut))] += 1
        elif not ck["library"]["pass"]:
            b = "stl"  # 8.3 T17 (K33b): every library-failing row; stdsig gone (std sig now passes)
        elif not r["pass"]:
            refuse(f"rank {r['rank']} fails a check no bucket covers: {[k for k, v in ck.items() if not v['pass']]}")
        elif r["size"] > maxsize:
            b = "large"
        elif opt[r["unit"]] == "unknown":
            b = "ready-opt-unknown"
        else:
            b = "ready"
        out[b].append(r)
    return unmatched, out, extra, targets


NEAR_NEEDS = {  # 3.4 T13: near-lane reloc gaps are callees the lane name's prototype calls but retail leaves unnamed
    "reloc-code": "the unnamed callee named: pinned in symbols or matched with a symbol (C0059, C0101)",
    "reloc-provisional": "the unnamed callee's provisional pin verified (status promoted) or the callee matched "
                         "with a symbol",
}
QA_CLASSES = ("identical", "near-identical", "excluded", "ambiguous", "absent")
QA_ROW = re.compile(r"^- (0x[0-9A-F]{8}) (.*?)(?:: (0x[0-9A-F]{8} .*))?$")


def render(L, out, extra, targets, h, needs_over):
    """Bucket subsections, single-target gaps and rows by bucket for one lane; h = heading prefix."""
    L += [f"{h} Buckets", ""]
    for k, verdict, needs in BUCKETS:
        rs = sorted(out.get(k, []), key=lambda r: r["rank"])
        ex = f"`{rs[0]['names'][0]}` (rank {rs[0]['rank']}, {rs[0]['size']} B, {rs[0]['unit'].split(chr(92))[-1]})" \
            if rs else "-"
        L.append(f"{h}# {k}: {len(rs)}")
        L.append(f"- verdict: {verdict}")
        L.append(f"- needs: {needs_over.get(k, needs)}")
        L.append(f"- example: {ex}")
        if rs:
            src = sorted({(NOTES.get(r["symbol"]) or NOTES_VA[r["va"]])[1] for r in rs
                          if r["symbol"] in NOTES or r["va"] in NOTES_VA})
            units = Counter(r["unit"] for r in rs)
            tags = Counter(t for r in rs for t, v in r["tags"].items() if v == "y")
            bands = Counter("<=32" if r["size"] <= 32 else "33-128" if r["size"] <= 128 else
                            "129-512" if r["size"] <= 512 else ">512" for r in rs)
            L.append("- size bytes: " + ", ".join(f"{b} {bands[b]}" for b in ("<=32", "33-128", "129-512", ">512")))
            L.append(f"- units {len(units)}; tags " + (", ".join(f"{t} {n}" for t, n in sorted(tags.items())) or "none")
                     + (f"; source {', '.join(src)}" if src else "")
                     + (f"; one unresolved target {extra[(k, 'one')]}" if (k, "one") in extra else ""))
        L.append("")
    L += [f"{h} Single-target reloc gaps", "",
          "Unresolved targets that alone block a reloc-code/reloc-data row (rows unblocked by naming that one target):", ""]
    for t, n in sorted(targets.items(), key=lambda kv: (-kv[1], kv[0]))[:15]:
        L.append(f"- 0x{t:06X}: {n}")
    L += ["", f"{h} Rows by bucket (ranks, ascending)", ""]
    for k, _v, _n in BUCKETS:
        rs = sorted(r["rank"] for r in out.get(k, []))
        L.append(f"- {k} ({len(rs)}): " + (", ".join(map(str, rs)) or "-"))
    L.append("")


def unit_at(units, ustarts, va):
    """The units.toml unit whose text range holds va (units sorted by text_start), else None."""
    i = bisect.bisect_right(ustarts, va) - 1
    return units[i] if i >= 0 and units[i]["text_start"] <= va < units[i]["text_end"] else None


def family(name):
    """5.3 T1 row family from names[0]: creationFunc, dtor, ctor (last two `::` parts equal, template args stripped),
    Message, FrameTick, other."""
    if "::creationFunc" in name:
        return "creationFunc"
    if "::~" in name:
        return "dtor"
    s = name
    while (s2 := re.sub(r"<[^<>]*>", "", s)) != s:
        s = s2
    p = s.split("::")
    if len(p) >= 2 and p[-1] == p[-2]:
        return "ctor"
    return "Message" if name.endswith("::Message") else "FrameTick" if name.endswith("::FrameTick") else "other"


def outside_lane(fx):
    """Near-identical rows outside the lane by candidates.py's exclusion (candidates.py:343-361, its helpers)."""
    try:
        folds = {int(r["retailVA"], 16) for r in candidates.load_jsonl(candidates.need(candidates.FOLDS))}
        units = sorted((u for u in tomllib.loads(candidates.need(UNITS).read_text(encoding="utf-8"))["unit"]
                        if "text_start" in u), key=lambda u: u["text_start"])
        funcs, _data = candidates.load_symbols()
    except candidates.Refuse as e:
        refuse(str(e))
    ustarts = [u["text_start"] for u in units]
    why, lane = {}, 0  # why: protoVA -> (reason, sub-reason)
    for r in fx:
        if r["class"] != "near-identical":
            continue
        if not r.get("candidateVA") or r.get("similarity") is None or r["similarity"] < proto_map.THRESHOLD:
            why[r["protoVA"]] = (f"no candidateVA/sim<{proto_map.THRESHOLD}", None)
            continue
        va = int(r["candidateVA"], 16)
        u = unit_at(units, ustarts, va)
        pv =int(r["protoVA"], 16) - candidates.PROTO_BASE
        f = funcs.get(va)
        if u is None:
            why[r["protoVA"]] = ("cut", "no unit")
        elif u["kind"] != "game":
            why[r["protoVA"]] = ("cut", "unit not game")
        elif not u["delink"]:
            why[r["protoVA"]] = ("cut", "unit not delink")
        elif candidates.TAIL[0] <= pv < candidates.TAIL[1]:
            why[r["protoVA"]] = ("cut", "tail")
        elif va in folds:
            why[r["protoVA"]] = ("fold", None)
        elif f is None:
            why[r["protoVA"]] = ("no name evidence", None)
        elif f["size"] is None:
            why[r["protoVA"]] = ("name not admitted", "size -")
        elif f["status"] not in candidates.NEAR_STATUSES:
            why[r["protoVA"]] = ("name not admitted", f"status {f['status']}")
        else:
            lane += 1
    return why, lane


def recount(img, fx, entries, gaps):
    """5.3 T1 recount (lifted 5.3 T3): proto_map's matcher (proto_map.py:444-445, :488-494) uncapped over the retail exec
    sections; bodies = hits that are Ghidra entries or gaps. -> (A [(P, row, sorted bodies)] by protoVA, H hits per row,
    pbs {P: proto bytes}, rlen {P: row length})."""
    secs = sorted((s["virtualAddr"], img.xb[s["rawAddr"]:s["rawAddr"] + s["rawSize"]])
                  for s in img.x["sections"] if s["flags"] & proto_map.SEC_EXEC)
    prs = sorted(img.prelocs)
    A, H, pbs, rlen = [], [], {}, {}  # A (P, row, sorted bodies) by protoVA; H the row's recounted hits
    for r in sorted((r for r in fx if r["class"] == "ambiguous"), key=lambda r: int(r["protoVA"], 16)):
        P, n = int(r["protoVA"], 16), r["length"]
        pb, hits = img.pbytes(P, n), []
        if pb is not None:
            ms = set(proto_map.mask_proc(pb, P, img.plo, img.phi)[0])
            ms |= {(x - P, 4, "abs") for x in prs[bisect.bisect_left(prs, P):bisect.bisect_left(prs, P + n)]}
            segs = proto_map.segments(n, sorted(ms))
            anc = proto_map.anchor(segs)
            hits = proto_map.find_matches(secs, pb, segs, anc, cap=None) if anc else []
            pbs.setdefault(P, pb)
            rlen.setdefault(P, n)
        A.append((P, r, sorted(set(hits) & (entries | gaps))))
        H.append(hits)
    return A, H, pbs, rlen


def amb_index(A, H):
    """5.3 T1 (lifted 5.3 T3): -> (claims {t: rows}, erow {P: [bodies]}, rowt {P: hits}, eset {P: bodies},
    tclaim {t: [bodies of each row claiming t]})."""
    claims = Counter(t for _P, _r, es in A for t in es)
    erow, rowt, eset, tclaim = defaultdict(list), defaultdict(set), defaultdict(set), defaultdict(list)
    for (P, r, es), h in zip(A, H):
        erow[P].append(es)
        rowt[P].update(h)
        eset[P].update(es)
        for t in es:
            tclaim[t].append(es)
    return claims, erow, rowt, eset, tclaim


def bracket_windows(fx, units, matched, A):
    """5.3 T1 (lifted 5.3 T3): bracket anchors = matched rows of the row's one unit (identical targetVAs[0],
    near-identical candidateVA) around P. -> {P: (lo retail end, hi retail start, text_start, text_end)}, first row at P."""
    ubyname = {u["name"]: u for u in units}
    banc = defaultdict(list)
    for r in fx:
        rv = (int(r["targetVAs"][0], 16) if r["class"] == "identical" and r["targetVAs"] else
              int(r["candidateVA"], 16) if r["class"] == "near-identical" and r["candidateVA"] else None)
        if rv is not None and rv in matched:
            for M in r["modules"]:
                if M in ubyname:
                    banc[M].append((int(r["protoVA"], 16), rv, r["length"]))
    brk = {}  # P -> (lo, hi, text_start, text_end), from the first row at P
    for P, r, _es in A:
        if P in brk or len(r["modules"]) != 1 or r["modules"][0] not in ubyname:
            continue
        an = sorted(banc[r["modules"][0]])
        lo = max((a for a in an if a[0] < P), default=None)
        hi = min((a for a in an if a[0] > P), default=None)
        if lo and hi:
            u = ubyname[r["modules"][0]]
            brk[P] = (lo[1] + lo[2], hi[1], u["text_start"], u["text_end"])
    return brk


def xref_ok(ctx, P, t):  # near_check :1491-1493: agree >= 1, conflicts 0
    bp = ctx["by_pd"].get(P, ())
    return (any(rd == t and cva != t for rd, cva in bp) and all(rd == t for rd, cva in bp if cva != t)
            and all(pd == P for pd, cva in ctx["by_rd"].get(t, ()) if cva != t))


# 5.3 T3: the three classes ruled at 5.3 T1 (D128 bracket, D129 fold-alias, D130 fold-k1) as module functions over a
# state S (SimpleNamespace: img, pubs, ctx, rlen, eset, erow, claims, tclaim, brk); lane_sizing and name_sites share them.
def bracket(S, P, t):  # the row's one unit, the only body between its matched neighbours' retail ends
    b = S.brk.get(P)
    return (b is not None and t in S.eset.get(P, ()) and b[0] <= t < b[1] and b[2] <= t < b[3]
            and sum(1 for x in S.eset[P] if b[0] <= x < b[1]) == 1)


def fold_alias(S, P, t):  # P has >= 2 publics, caller xref agree >= 1 and conflicts 0, img.match
    return (t in S.eset.get(P, ()) and len(S.pubs.get(P, ())) >= 2 and xref_ok(S.ctx, P, t)
            and P in S.rlen and S.img.match(P, t, S.rlen[P]) is not None)


def fold_k1(S, P, t):  # the row's one body, every row claiming it has only that body
    return (t in S.eset.get(P, ()) and [t] in S.erow.get(P, ()) and S.claims[t] >= 2
            and all(es == [t] for es in S.tclaim[t]))


# T13.2.c3: the four classes ruled at 5.1 T9 (k1, D115, D113, caller-xref) lifted the same way; S also carries nc/nok
# (near_check caches) and slots (vt_slot_pairs).
def near_chk(S, P, t):
    import name_sites
    if (P, t) not in S.nc:
        S.nc[(P, t)] = name_sites.near_check(S.ctx, P, t)
    return S.nc[(P, t)]


def near_name_ok(S, P):  # near_check step 1 alone: a fail there fails every body of P, so no per-body near_check
    if P not in S.nok:
        ln_ = S.ctx["procs"].get(P)
        S.nok[P] = len(S.pubs.get(P, ())) == 1 and S.img.pexec(P) and bool(ln_) and S.img.pbytes(P, ln_) is not None
    return S.nok[P]


def cls_k1(S, P, t):  # the row's one body, claimed by no other row
    return S.claims[t] == 1 and [t] in S.erow.get(P, ())


def cls_d115(S, P, t):  # name_sites.near_check pass
    return near_name_ok(S, P) and near_chk(S, P, t)["verdict"] == "pass"


def cls_d113(S, P, t):  # (P, t) a slot pair of an accepted vtable
    return (P, t) in S.slots


def cls_caller_xref(S, P, t):  # a caller site P -> t, no other proto dest at t
    return (any(rd == t for rd, _c in S.ctx["by_pd"].get(P, ()))
            and all(pd == P for pd, _c in S.ctx["by_rd"].get(t, ())))


# T11.1.c1: the two classes ruled at 5.4 T10 (D133 registerme, D134 abs-site) lifted from lane_sizing (5.4 T9) the
# same way; S also carries rm_ok (rm_scan) and abs_pd/abs_rd (abs_index).
RM_RE = re.compile(r"\?\?0RegisterMe@(\w+)@@QAE@XZ")


def rm_scan(img, pubs, rlen, eset):
    """5.4 T9 registerme (lifted T11.1.c1): a `??0RegisterMe@X@@QAE@XZ` row and body t push the same one string literal
    at the same mask offset (retail: an abs dest in .rdata/.data, NUL-terminated; proto: a ??_C@ public), its text == X,
    img.match. -> (rm_x {P: X}, rm_ok {(P, t)}, rm_row {P: S|D|M|N}, rm_d [(P, X, text)] first 10 D rows)."""
    import name_sites
    rm_x = {P: m.group(1) for P in rlen if len(pubs.get(P, ())) == 1
            and (m := RM_RE.fullmatch(next(iter(pubs[P]))))}
    dnames = [s for s in img.x["sections"] if s.get("name") in (".rdata", ".data")]

    def rlits(t, n):  # retail literals of body t over n bytes: [(mask offset, bytes through NUL)]
        rb = img.rbytes(t, n)
        if rb is None:
            return []
        out = []
        for o, _w, k in proto_map.mask_proc(rb, t, img.rlo, img.rhi)[0]:
            if k != "abs":
                continue
            d = name_sites.target(rb, t, o, k)
            s = next((s for s in dnames if s["virtualAddr"] <= d < s["virtualAddr"] + s["rawSize"]), None)
            if s is None:
                continue
            raw = img.xb[s["rawAddr"] + d - s["virtualAddr"]:s["rawAddr"] + s["rawSize"]]
            i = raw.find(b"\0", 0, name_sites.STR_CAP)
            if i >= 0:
                out.append((o, bytes(raw[:i + 1])))
        return out

    rlc, rm_ok, rm_row = {}, set(), {}  # rm_row: P -> "S" | "D" (equal bytes, text != X) | "M" (match refused) | "N"
    rm_d = []
    for P, X in sorted(rm_x.items()):
        pb = img.pbytes(P, rlen[P])
        plit = []
        for o, _w, k in (proto_map.mask_proc(pb, P, img.plo, img.phi)[0] if pb is not None else ()):
            if k != "abs":
                continue
            d = name_sites.target(pb, P, o, k)
            nm = next((n for n in sorted(pubs.get(d, ())) if n.startswith("??_C@")), None)
            ln_ = name_sites.str_len(img, nm, d) if nm else None
            if ln_:
                plit.append((o, bytes(img.pbytes(d, ln_))))
        st = set()
        for t in sorted(eset.get(P, ())):
            if (t, rlen[P]) not in rlc:
                rlc[(t, rlen[P])] = rlits(t, rlen[P])
            rl = rlc[(t, rlen[P])]
            if len(plit) != 1 or len(rl) != 1 or plit[0] != rl[0]:
                continue
            txt = rl[0][1][:-1].decode("latin-1")
            if txt != X:
                st.add("D")
                if len(rm_d) < 10 and (not rm_d or rm_d[-1][0] != P):
                    rm_d.append((P, X, txt))
            elif img.match(P, t, rlen[P]) is None:
                st.add("M")
            else:
                st.add("S")
                rm_ok.add((P, t))
        rm_row[P] = next((c for c in "SDM" if c in st), "N")
    return rm_x, rm_ok, rm_row, rm_d


def abs_index(img, ctx, pin, chain=(), rlen=None):
    """5.3 T1 c3 abs-site (lifted T11.1.c1): near_ctx's caller index (name_sites.py:1426-1450) over `abs` masks: the
    accepted callers of symbols.txt and pin (unique public, img.match), proto dest an exec VA outside the caller; then
    (5.4 T9) each chain pair (cpva, cva) not already an accepted caller, length rlen[cpva].
    -> (abs_pd {pd: [(rd, caller)]}, abs_rd {rd: [(pd, caller)]}, abs_src {(pd, rd, caller): accepted|chain},
    abs_all {rd: [(pd, caller)]} every accepted abs mask (data dests too), abs_off {(pd, rd, caller): mask offset})."""
    import name_sites
    import symbol_statuses
    procs = ctx["procs"]
    abs_pd, abs_rd = defaultdict(list), defaultdict(list)
    abs_src = {}  # 5.4 T9: (pd, rd, caller) -> "accepted" | "chain"
    abs_all = defaultdict(list)  # 5.4 T7: rd -> [(pd, caller)] over every abs mask (data dests too), for near_sizing (c)
    abs_off = {}  # T11.1.c1: (pd, rd, caller) -> mask offset in the caller (D135 push site)
    for tab, ok in ((candidates.SYMS, symbol_statuses.STATUSES), (pin, candidates.PIN_STATUSES)):
        for ln in candidates.need(tab).read_text(encoding="utf-8").splitlines():
            f = ln.split()
            if len(f) < 6 or ln.startswith("#") or f[1] != "func" or f[-1] not in ok \
                    or f[-1] in ("site-corr", "boundary", "near-corr"):
                continue
            cva, pv = int(f[0], 16), ctx["pubname"].get(" ".join(f[3:-2]), set())
            if len(pv) != 1:
                continue
            cpva = next(iter(pv))
            ln_ = procs.get(cpva)
            m = img.match(cpva, cva, ln_) if ln_ else None
            if m is None:
                continue
            pb, rb = img.pbytes(cpva, ln_), img.rbytes(cva, ln_)
            for o, _w, k in m[1]:
                if k != "abs":
                    continue
                pd = name_sites.target(pb, cpva, o, k)
                abs_all[name_sites.target(rb, cva, o, k)].append((pd, cva))
                if not img.pexec(pd) or cpva <= pd < cpva + ln_:
                    continue
                rd = name_sites.target(rb, cva, o, k)
                abs_pd[pd].append((rd, cva))
                abs_rd[rd].append((pd, cva))
                abs_src[(pd, rd, cva)] = "accepted"
                abs_off[(pd, rd, cva)] = o
    # 5.4 T9 chain: every registerme-settled (P, t) as a caller of the abs-site index (same abs-mask loop as above)
    acc_c = {c for v in abs_pd.values() for _rd, c in v}
    for cpva, cva in sorted(chain):
        if cva in acc_c:
            continue
        ln_ = rlen[cpva]
        m = img.match(cpva, cva, ln_)
        pb, rb = img.pbytes(cpva, ln_), img.rbytes(cva, ln_)
        for o, _w, k in m[1]:
            if k != "abs":
                continue
            pd = name_sites.target(pb, cpva, o, k)
            if not img.pexec(pd) or cpva <= pd < cpva + ln_:
                continue
            rd = name_sites.target(rb, cva, o, k)
            abs_pd[pd].append((rd, cva))
            abs_rd[rd].append((pd, cva))
            abs_src[(pd, rd, cva)] = "chain"
            abs_off[(pd, rd, cva)] = o
    return abs_pd, abs_rd, abs_src, abs_all, abs_off


def cls_registerme(S, P, t):  # D133: the row's pushed literal equals the body's byte for byte and reads X, img.match
    return (P, t) in S.rm_ok


def cls_abs_site(S, P, t):  # D134: an abs site P -> t in an accepted caller, agree >= 1, conflicts 0, t a body of P
    return (t in S.eset.get(P, ()) and any(rd == t and c != t for rd, c in S.abs_pd.get(P, ()))
            and all(rd == t for rd, c in S.abs_pd.get(P, ()) if c != t)
            and all(pd == P for pd, c in S.abs_rd.get(t, ()) if c != t))


def vt_slot_pairs(img, ctx, pub_vas):
    """5.1 T9 (lifted T13.2.c3): accepted vtables (name_sites' table rule), proto VA = the unique PDB public of the
    name -> ({(proto slot dword, retail slot dword)}, vtables)."""
    import pin_rows  # VT_CAP; vt_slots is pin_rows.State.vt_slots re-run on name_sites' img (no State build)
    import symbol_statuses

    def vt_slots(pt, t):
        i = bisect.bisect_right(pub_vas, pt)
        slots = []
        for k in range(min((pub_vas[i] - pt) // 4 if i < len(pub_vas) else pin_rows.VT_CAP, pin_rows.VT_CAP)):
            pd, rd = img.pbytes(pt + 4 * k, 4), img.rbytes(t + 4 * k, 4)
            if pd is None or rd is None:
                break
            pv = struct.unpack("<I", pd)[0]
            if not img.pexec(pv):
                break
            slots.append((pv, struct.unpack("<I", rd)[0]))
        return slots

    slots, nvt = set(), 0
    for tab, ok in ((candidates.SYMS, symbol_statuses.STATUSES), (candidates.SYMS_PIN, candidates.PIN_STATUSES)):
        for ln in candidates.need(tab).read_text(encoding="utf-8").splitlines():
            f = ln.split()
            if len(f) < 6 or ln.startswith("#") or f[1] != "data" or not f[3].startswith("??_7") or f[-1] not in ok \
                    or f[-1] in ("site-corr", "boundary", "near-corr"):
                continue
            pt = ctx["pubname"].get(" ".join(f[3:-2]), set())
            if len(pt) == 1:
                nvt += 1
                slots.update(vt_slots(next(iter(pt)), int(f[0], 16)))
    return slots, nvt


def ruled_state(img, pubs, ctx, pin_path=None):
    """5.3 T3: S for bracket/fold_alias/fold_k1 (T13.2.c3: and cls_k1/cls_d115/cls_d113/cls_caller_xref) from the
    inputs main reads (functions.jsonl, Ghidra entries, gaps, matched_set.toml VAs, units.toml), plus S.A, S.H (recount
    order). Refuses (exit 2) on a missing input. T11.1.c1: and cls_registerme (S.rm_ok) / cls_abs_site (S.abs_pd,
    S.abs_rd: accepted callers of symbols.txt and pin_path, default candidates.SYMS_PIN; no chain), S.entries, S.gaps."""
    try:
        fx = candidates.load_jsonl(candidates.need(candidates.FUNCS))
        units = sorted((u for u in tomllib.loads(candidates.need(UNITS).read_text(encoding="utf-8"))["unit"]
                        if "text_start" in u), key=lambda u: u["text_start"])
    except candidates.Refuse as e:
        refuse(str(e))
    pin = coff_info.pinned_sha() or ""
    gfj = REPO / "derived" / "ghidra" / f"retail-{pin[:8]}" / "applied" / "functions.jsonl"
    if not gfj.is_file():
        refuse(f"missing input {gfj.relative_to(REPO)}")
    entries = {int(f["entry"], 16) for f in candidates.load_jsonl(gfj)}
    gaps = {g["va"] for g in tomllib.loads((REPO / "config" / "gap_functions.toml").read_text(encoding="utf-8"))
            .get("gap", [])}
    matched = {as_int(f["va"]) for f in tomllib.loads(MATCHED.read_text(encoding="utf-8")).get("function", [])}
    A, H, _pbs, rlen = recount(img, fx, entries, gaps)
    claims, erow, rowt, eset, tclaim = amb_index(A, H)
    _x, rm_ok, _r, _d = rm_scan(img, pubs, rlen, eset)  # T11.1.c1
    abs_pd, abs_rd, _s, _a, abs_off = abs_index(img, ctx, pin_path or candidates.SYMS_PIN)
    return SimpleNamespace(img=img, pubs=pubs, ctx=ctx, rlen=rlen, eset=eset, erow=erow, rowt=rowt, claims=claims,
                           tclaim=tclaim, brk=bracket_windows(fx, units, matched, A), A=A, H=H, units=units,
                           nc={}, nok={}, slots=vt_slot_pairs(img, ctx, sorted(pubs))[0],  # T13.2.c3
                           rm_ok=rm_ok, abs_pd=abs_pd, abs_rd=abs_rd, abs_off=abs_off, entries=entries, gaps=gaps)


def qa_bucket(ln):
    """One qa_absent.md row line -> (protoVA, bucket, QA result classes); reads QA evidence only (I5)."""
    m = QA_ROW.match(ln)
    if not m:
        return None, None, []
    res = re.split(r"; (?=0x[0-9A-F]{8} )", m.group(3)) if m.group(3) else []
    cls = [next((t for t in reversed(x.split()) if t in QA_CLASSES), "?") for x in res]
    b = ("any identical hit" if "identical" in cls else "near-identical" if "near-identical" in cls else
         "excluded" if "excluded" in cls else "absent in QA too" if "absent" in cls else "no QA name")
    return m.group(1), b, cls


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0], epilog=EPILOG,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", default=str(OUT), help="default docs/matching/pool_buckets.md (tracked)")
    ap.add_argument("--offpool", action="store_true", help="7.2 T3: write only offpool_census.md (beside --out): one "
                    "verdict per off-pool row (tools/offpool_census.py); pool_buckets.md and ambiguous_residue.md "
                    "are not written")
    ap.add_argument("--flag-census", metavar="DIR", help="7.2 T3.c4, with --offpool: DIR/census.tsv (PY "
                    "tools/flag_census.py --out DIR --flag /Ob1) adds the V7.1-O6 section (va_dis-equal drafted rows "
                    "outside matched_set)")
    a = ap.parse_args(argv)
    if a.flag_census is not None:
        if not a.offpool:
            refuse("--flag-census needs --offpool")
        import offpool_census
        o6_tsv = offpool_census.o6_census_tsv(a.flag_census)  # stops naming flag_census when missing
    elif a.offpool:  # 9.2.1 T7: a plain --offpool run would drop the O6 section (cookbook/gen8/C0567, cookbook/gen8/C0572); was: dropped silently
        import offpool_census
        cp = Path(a.out).resolve().parent / offpool_census.OUT_NAME
        o6 = cp.read_text(encoding="utf-8").partition(offpool_census.O6_HEAD) if cp.is_file() else ("", "", "")
        if o6[1] and not o6[2].lstrip("\n").startswith("not run:"):  # a filled section; the `not run:` stub drops nothing
            refuse(f"would drop section V7.1-O6 of {cp}: pass --flag-census DIR (census.tsv from `PY "
                   "tools/flag_census.py --flag /Ob1 --out .run/<phase>/flag_census`, about 10 min under pa_guard), "
                   "or --out a scratch path to preview")
    for p in (CAND, LEDGER, MATCHED, UNITS):
        if not p.is_file():
            refuse(f"missing input {p.relative_to(REPO)}")
    stale = candidates.fresh()  # 5.5 T6 (C4)
    if stale:
        refuse("candidates.jsonl stale: " + "; ".join(stale) + " (run PY tools/candidates.py --write)")
    pin = coff_info.pinned_sha() or ""
    cut = byte_compare.cut_dir(pin)
    why = byte_compare.cut_check(cut)
    if why:
        refuse(why)
    rows = [json.loads(x) for x in CAND.read_text(encoding="utf-8").splitlines() if x.strip()]
    crows = rows  # 5.4 T7: every lane, the same row objects (near_sizing reads their buckets by id)
    nrows =[r for r in rows if r.get("lane") == "near"]  # 3.4 T13: near lane section
    mrows = [r for r in rows if r.get("lane") == "named"]  # 9.1 T3.c2: named lane section, same buckets
    rows = [r for r in rows if r.get("lane", "identical") == "identical"]  # 3.4 T2: near lane in next_candidates.md
    ledger = match_one.load_ledger()
    ms = tomllib.loads(MATCHED.read_text(encoding="utf-8"))
    matched = {(f["symbol"], as_int(f["va"])) for f in ms.get("function", [])}
    maxsize = max((f["size"] for f in ms.get("function", [])), default=0)
    opt = {u["name"]: u.get("opt", "unknown") for u in tomllib.loads(UNITS.read_text(encoding="utf-8"))["unit"]}
    led = defaultdict(list)  # keyed by VA and by symbol: refused runs log va null
    for x in ledger:
        if x.get("va") not in (None, "None"):
            led[as_int(x["va"])].append(x)
        led[x["symbol"]].append(x)

    pool = len(rows)
    objs, used = {}, set()
    unmatched, out, extra, targets = assign(rows, matched, opt, pin, cut, led, maxsize, objs, used)
    unm_n, out_n, extra_n, targets_n = assign(nrows, matched, opt, pin, cut, led, maxsize, objs, used)
    unm_m, out_m, extra_m, targets_m = assign(mrows, matched, opt, pin, cut, led, maxsize, objs, used)
    try:
        fx = candidates.load_jsonl(candidates.need(candidates.FUNCS))
    except candidates.Refuse as e:
        refuse(str(e))
    ncls = Counter(r["class"] for r in fx)
    why, lane = outside_lane(fx)
    gfj = REPO / "derived" / "ghidra" / f"retail-{pin[:8]}" / "applied" / "functions.jsonl"
    if not gfj.is_file() or not QA_ABSENT.is_file():
        refuse(f"missing input {gfj.relative_to(REPO)} or {QA_ABSENT.relative_to(REPO)}")
    entries = {int(f["entry"], 16) for f in candidates.load_jsonl(gfj)}
    qa = [x for x in QA_ABSENT.read_text(encoding="utf-8").splitlines() if x.startswith("- 0x")]

    fail = []
    total = sum(len(v) for v in out.values())
    npm = pool - len(unmatched)  # matched rows inside the pool; lane (near) matches sit outside it (3.4 T4)
    sums = [f"identical pool {pool} = buckets {total} + matched {npm}"]
    if total != pool - npm or total != len(unmatched):
        fail.append(sums[-1])
    tn = sum(len(v) for v in out_n.values())
    nm = len(nrows) - len(unm_n)
    sums.append(f"near-identical {ncls['near-identical']} = near lane {tn} + matched-near {nm} + outside {len(why)}")
    if tn + nm + len(why) != ncls["near-identical"] or tn != len(unm_n) or lane != len(nrows):
        fail.append(sums[-1] + f" (recomputed lane {lane}, candidates near rows {len(nrows)})")
    tm = sum(len(v) for v in out_m.values())
    mm = len(mrows) - len(unm_m)
    sums.append(f"named pool {len(mrows)} = buckets {tm} + matched {mm}")
    if tm + mm != len(mrows) or tm != len(unm_m):
        fail.append(sums[-1])

    amb, kc, hc = defaultdict(list), defaultdict(Counter), defaultdict(Counter)
    for r in fx:
        if r["class"] != "ambiguous":
            continue
        k = sum(1 for v in r["targetVAs"] if int(v, 16) in entries)
        b = "short-inline-copy" if r["length"] < 64 or k == 1 else "multiple-targets" if k >= 2 else "other"
        amb[b].append(r)
        kc[b]["0" if k == 0 else "1" if k == 1 else "2+"] += 1
        hc[b]["32 (cap)" if r["hits"] >= 32 else "2-3" if r["hits"] <= 3 else "4-31"] += 1
    ta = sum(len(v) for v in amb.values())
    AMB = (("short-inline-copy", "length < 64 or exactly one target is a Ghidra entry (an inline copy inside "
            "callers, or one standalone body)", "resolve by the entry hit / site evidence (C0010)"),
           ("multiple-targets", "k >= 2 targets are Ghidra entries (several standalone bodies, same bytes)",
            "resolve per target by caller/site correspondence (C0059, C0101)"),
           ("other", "length >= 64 and no target is a Ghidra entry", "a Ghidra function at a target first, then as above"))
    sums.append(f"ambiguous {ncls['ambiguous']} = " + " + ".join(f"{k} {len(amb[k])}" for k, _v, _n in AMB))
    if ta != ncls["ambiguous"]:
        fail.append(sums[-1])

    ab, abx = defaultdict(list), Counter()
    for ln in qa:
        pva, b, cls = qa_bucket(ln)
        ab[b].append(pva)
        abx[(b, len(cls) > 1)] += 1
    ABS = ("any identical hit", "near-identical", "excluded", "absent in QA too", "no QA name")
    tq = sum(len(v) for v in ab.values())
    sums.append(f"absent {ncls['absent']} = " + " + ".join(f"{k} {len(ab[k])}" for k in ABS)
                + f" (qa_absent.md rows {len(qa)})")
    if tq != ncls["absent"] or len(qa) != ncls["absent"] or None in ab:
        fail.append(sums[-1])
    residue = []  # 5.3 T1: ambiguous_residue.md row lines
    keep = {}
    import pool_sizing  # 6.3 T4: imported here, after this module has loaded (no cycle at load)
    sizing = pool_sizing.lane_sizing(fx, entries, why, sums, fail, {va for _s, va in matched},  # 5.1 T9; bracket anchors 5.3 T1
                                     unmatched, residue, keep)
    nsz = pool_sizing.near_sizing(fx, why, sums, fail, keep, crows, unm_n, out_n, out, matched, led, objs, pin, used) \
        if sizing is not None else []  # 5.4 T7
    if a.offpool:  # 7.2 T3: the census sums join the checked sums below
        if sizing is None:
            refuse("--offpool: lane sizing produced no state (no residue to classify)")
        import offpool_census
        o6res = None
        if a.flag_census is not None:  # 7.2 T3.c4: lane buckets from this run's assign output
            bk = {(ln, r["rank"]): k for ln, o in (("identical", out), ("near", out_n))
                  for k, rs in o.items() for r in rs}
            o6res = offpool_census.o6(o6_tsv, fx, crows, bk, residue, UNITS, MATCHED)
        census = offpool_census.census(
            fx, residue, why, ab, keep, (len(residue), len(why), ncls["absent"]), sums, fail,
            ", ".join(f"`{p.relative_to(REPO).as_posix()}` {sha8(p)}" for p in (
                candidates.FUNCS, UNITS, candidates.SYMS, candidates.SYMS_PIN, gfj, CAND, QA_ABSENT, MATCHED)), o6res)

    for r in crows:  # 9.1 T3.c2: unmatched rows of every lane count (ambiguous rows near_sizing does not list too)
        if (r["symbol"], r["va"]) not in matched and (r["symbol"] in NOTES or r["va"] in NOTES_VA):
            used.add(r["symbol"] if r["symbol"] in NOTES else r["va"])
    for key in sorted(set(NOTES) | set(NOTES_VA), key=str):  # 5.5 T6 (C4): fails; was a WARN line
        if key not in used:
            fail.append(f"note key {key if isinstance(key, str) else f'0x{key:08X}'} "
                        "is not an unmatched row of any lane (drop it)")
    for s in sums:
        print(f"{s}: {'FAIL' if any(f.startswith(s) for f in fail) else 'OK'}")
    if fail:
        for f in fail:
            print(f"pool_buckets: FAIL {f}")
        return 1
    if a.offpool:  # 7.2 T3
        cp = Path(a.out).resolve().parent / offpool_census.OUT_NAME
        cp.write_text("\n".join(census).rstrip("\n") + "\n", encoding="utf-8", newline="\n")
        print(f"pool_buckets: wrote {cp.relative_to(REPO).as_posix() if cp.is_relative_to(REPO) else cp}: "
              f"{sum(1 for x in census if x.startswith('- 0x'))} rows")
        return 0

    ins = [("derived/candidates/candidates.jsonl", CAND,
            f"{pool} identical + {len(nrows)} near + {len(mrows)} named rows, from `PY tools/candidates.py --write`"),
           *((p.relative_to(REPO).as_posix(), p, f"{len(ledger)} ledger lines, all files" if p == LEDGER else "ledger, "
             "appended after the base") for p in match_one.ledger_paths()),
           ("config/matched_set.toml", MATCHED, f"{len(matched)} matched, {npm} identical + {nm} near + {mm} named in the lanes"),
           ("config/retail/units.toml", UNITS, "opt, kind, delink"),
           ("derived/proto_map/retail-xbe/functions.jsonl", candidates.FUNCS, f"{len(fx)} rows, class counts"),
           ("derived/dup_report/retail_folds.jsonl", candidates.FOLDS, "fold VAs"),
           ("config/retail/symbols.txt", candidates.SYMS, "lane names"),
           ("config/retail/symbols_pin.txt", candidates.SYMS_PIN, "lane names"),
           (gfj.relative_to(REPO).as_posix(), gfj, f"{len(entries)} Ghidra entries"),
           ("docs/evidence/qa_absent.md", QA_ABSENT, f"{len(qa)} row lines")]
    L = ["# Pool buckets: every unmatched candidate row by verdict and need (D29)", "",
         "Generated by `PY tools/pool_buckets.py` (2.5 T14; 3.3 verdicts 3.3 T16; near lane, outside, ambiguous, "
         "absent 3.4 T13); do not hand-edit, re-run it. Inputs (sha256[:12]):", ""]
    L += [f"- `{n}` {sha8(p)} ({d})" for n, p, d in ins]
    L += [f"- delink cut `{cut.relative_to(REPO).as_posix()}` (function symbol extents, `byte_compare.extent`); wall "
          "verdicts kept only in task summaries are the `NOTES` / `NOTES_VA` tables in the tool.", "",
          "Sums (each checked; a mismatch exits 1):", ""] + [f"- {s}" for s in sums]
    L += ["", "## Identical lane", "",
          f"Pool {pool}, matched {npm}, unmatched {total} = sum of the buckets below. A row sits in the first "
          "bucket (in this order) whose test it meets. `attempted` = has ledger lines; attempts count `kind` attempt. "
          f"Largest matched function: {maxsize} bytes.", ""]
    render(L, out, extra, targets, "###", {})
    L += ["## Near lane", "",
          f"candidates.jsonl lane near: {len(nrows)} rows, matched {nm}, unmatched {tn} in the buckets below "
          "(same tests and order as the identical lane; ranks are per lane; reloc gaps are unnamed callees).", ""]
    render(L, out_n, extra_n, targets_n, "###", NEAR_NEEDS)
    L += ["## Named lane", "",
          f"candidates.jsonl lane named (a pinned function in a delinked game unit with no prototype-lane row): "
          f"{len(mrows)} rows, matched {mm}, unmatched {tm} in the buckets below (same tests and order as the "
          "identical lane; ranks are per lane).", ""]
    render(L, out_m, extra_m, targets_m, "###", {})
    L += ["## Near-identical outside the lane", "",
          f"functions.jsonl class near-identical rows not in the lane: {len(why)}, by the first reason "
          "`candidates.py` excludes them (recomputed with its helpers; recomputed lane "
          f"{lane} == candidates near rows {len(nrows)}).", ""]
    OUTS = (("cut", "candidateVA outside a delinked game unit (sub-counts by NEAR_EXCL reason)",
             "the unit delinked / classed game (units.toml), else outside the matching scope"),
            ("fold", "candidateVA is a fold VA (retail_folds.jsonl)", "a fold-VA naming rule (C0154)"),
            ("no name evidence", "no func line at candidateVA in symbols.txt / symbols_pin.txt",
             "a near-corr or disasm-verified func line (C0059, C0101)"),
            ("name not admitted", "func line has size `-` or a status outside NEAR_STATUSES (sub-counts by status)",
             "the line's size set and its status promoted to near-corr or disasm-verified"),
            (f"no candidateVA/sim<{proto_map.THRESHOLD}", "no candidateVA or similarity below the threshold",
             "nothing in this lane"))
    byva = {r["protoVA"]: r for r in fx}
    for k, verdict, needs in OUTS:
        ps = sorted(p for p, w in why.items() if w[0] == k)
        sub = Counter(w[1] for w in why.values() if w[0] == k and w[1])
        ex = f"`{byva[ps[0]]['names'][0]}` (protoVA {ps[0]})" if ps else "-"
        L += [f"### {k}: {len(ps)}", f"- verdict: {verdict}", f"- needs: {needs}", f"- example: {ex}"]
        if sub:
            L.append("- sub-counts: " + ", ".join(f"{s} {n}" for s, n in sorted(sub.items())))
        L.append("")
    L += ["## Ambiguous", "",
          f"functions.jsonl class ambiguous: {ta}. k = targetVAs that are Ghidra entries; hits in functions.jsonl are "
          f"capped at {proto_map.HIT_CAP}, the uncapped recount lives in `## Lane sizing`.", ""]
    for k, verdict, needs in AMB:
        rs = sorted(amb[k], key=lambda r: r["protoVA"])
        ex = f"`{rs[0]['names'][0]}` (protoVA {rs[0]['protoVA']}, {rs[0]['length']} B)" if rs else "-"
        L += [f"### {k}: {len(rs)}", f"- verdict: {verdict}", f"- needs: {needs}", f"- example: {ex}",
              "- by k: " + ", ".join(f"{s} {kc[k][s]}" for s in ("0", "1", "2+")),
              "- by hits: " + ", ".join(f"{s} {hc[k][s]}" for s in ("2-3", "4-31", "32 (cap)")), ""]
    L += ["## Absent", "",
          f"`docs/evidence/qa_absent.md` row lines: {len(qa)}, by QA result (first match in this order). QA evidence "
          "only (I5): no names derived from it.", ""]
    ABSN = {"any identical hit": "a QA name hit an identical row: the default name is likely an overload (T11)",
            "near-identical": "a QA name hit a near-identical row", "excluded": "a QA name hit an excluded row",
            "absent in QA too": "absent in the QA build as well", "no QA name": "no QA result on the row"}
    for k in ABS:
        ps = sorted(ab[k])
        L += [f"### {k}: {len(ps)}", f"- verdict: {ABSN[k]}", f"- rows with > 1 QA result: {abx[(k, True)]}",
              "- protoVAs: " + (", ".join(ps) if 0 < len(ps) <= 8 else f"{ps[0]} .. {ps[-1]}" if ps else "-"), ""]
    L += sizing + nsz
    out_path = Path(a.out).resolve()  # relative to the working directory, inside the repo or not (4.1 T10)
    out_path.write_text("\n".join(L).rstrip("\n") + "\n", encoding="utf-8", newline="\n")
    R = ["# Ambiguous residue: functions.jsonl ambiguous rows no ruled class settles (5.3 T1)", "",
         "Generated by `PY tools/pool_buckets.py` (5.3 T1) beside pool_buckets.md; do not hand-edit, re-run it. "
         "Inputs (sha256[:12]): " + ", ".join(f"`{p.relative_to(REPO).as_posix()}` {sha8(p)}" for p in (
             candidates.FUNCS, UNITS, candidates.SYMS, candidates.SYMS_PIN, gfj, CAND)) + f". Rows: {len(residue)}.",
         "", "Fields: k1 (k0 / k2+ / shared n = rows claiming the one body), D115 (near_check reasons over the bodies; "
         "the name-step reason once), D113, caller-xref (no-site / conflict), would (candidate classes settling it), "
         "R183 (k0 rows: hits with start evidence), edge (unit#index side of an M27 ambiguous edge).", "",
         "Ruled classes searched (a row is assigned when one settles a body; none did here): k1, D115, D113, "
         "caller-xref, bracket (D128), fold-alias (D129), fold-k1 (D130); fields for the last three are omitted.", "",
         f"Sum: residue rows {len(residue)} (ambiguous rows minus the assigned yield rows, checked in pool_buckets.md)",
         ""] + residue
    (out_path.parent / "ambiguous_residue.md").write_text("\n".join(R) + "\n", encoding="utf-8", newline="\n")
    for k, _v, _n in BUCKETS:
        print(f"{k} {len(out.get(k, []))} near {len(out_n.get(k, []))} named {len(out_m.get(k, []))}")
    print(f"pool_buckets: wrote {out_path.relative_to(REPO).as_posix() if out_path.is_relative_to(REPO) else out_path}: pool {pool}, matched {npm}, "
          f"unmatched {total} in {sum(1 for v in out.values() if v)} buckets; near {tn} in "
          f"{sum(1 for v in out_n.values() if v)} buckets; named {tm} in {sum(1 for v in out_m.values() if v)} buckets")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
