"""Seed and check the retail unit config and symbol file (T10, phase 1.3).

CLI: units_seed.py --write [--force] | --check | --route --class C [--apply] [--unit N] | --controls   [--config P]
  --write: one unit per default.pdb module (689). Ownership from proto exec section contributions (runs of
    consecutive same-module records); main run = run with most own-proc bytes; edges pinned by LIS anchors over
    proto_map identical hits==1 rows and by anchor-window resolved ambiguous run-edge procs (anchor | neighbour |
    window | neighbour-window | unpinned-<class>); range, delink, delink_reason by the T10 rules
    (docs/retired/tools_history.md "## units_seed"). Writes config/retail/units.toml and config/retail/symbols.txt
    (body-sha1 headers), prints counts, then --checks them. Refused (2) when either carries hand or --route --apply
    edits (header sha != body), which a re-seed discards; --force (only on a ruling) re-seeds from config anyway.
  --check: validates both files (headers vs pin, unit keys/ranges/indices, symbol grammar/order/uniqueness/lint).
  --route --class C [--apply] (3.2 T8): T1's unit-edge route (docs/evidence/units.md "Unit-edge route") over the
    game units whose last seed item is in class C (ROUTE_CLASSES order); edges by `pin` (disasm-verified pin of the
    edge proc's PDB public), `chain`, `chain-neighbour`, `neighbour-fixed` (4.4 T8: the adjacent run's unit, proto
    link order, has its facing edge fixed in units.toml and that VA lies in our own anchor gap), `near-pin` /
    `near-candidate` (5.2 T2, M27: near-identical edge proc by a disasm-verified pin at retail size, or by its
    candidateVA as the Ghidra entry next to the neighbour's; class `near-edge`); outside procs explained as `moved`
    (between LIS anchors of one other unit's main run) or as another unit's chain proc; gap scans uncapped.
    Dry run prints the verdicts; KEEP `(reason text changes with --apply)`: the stored delink_reason differs.
    --apply edits units.toml per unit block (released: range, edges, delink = true; kept: delink_reason
    "<item>; searched: <evidence>; fails: <why>"; old reason kept as a `# was:` line), never re-renders the file.
  --controls: the route's teeth controls in memory (tools/units_seed_controls.py); writes nothing.
Files and prints: names, addresses, counts, hashes, never bytes (D46). Exit: 0 ok; 1 validation or sum check failed or
  a control did not fail; 2 refusal (input missing or != pin, hand-edited target without --force, --route no --class).
"""
import argparse
import bisect
import copy
import hashlib
import json
import re
import struct  # 9.1 T11: stranded() dword reads
import sys
import tomllib
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import coff_info  # noqa: E402
import pdb_info  # noqa: E402
import pe_info  # noqa: E402
import pin_rows  # noqa: E402  (5.5 T4.c3: TAGS and pin_hand.txt for near_pin)
import proto_map  # noqa: E402
from symbol_statuses import STATUSES  # noqa: E402  (6.3 T6: moved; units_seed.STATUSES still resolves)
import vv_inputs  # noqa: E402
import xbe_info  # noqa: E402

REPO = Path(__file__).resolve().parent.parent
PROTO = REPO / "derived" / "proto_map" / "retail-xbe"
UNITS = REPO / "config" / "retail" / "units.toml"
SYMBOLS = REPO / "config" / "retail" / "symbols.txt"
NMOD = 689
CNT_CODE = 0x20000000
XBE_EXEC = 0x4
KINDS = ("game", "xdk", "linker", "unknown")
D120_WHY = ("copy in a gap between unit ranges", "copy bracketed by anchors of two different units")
# 5.2 T2 (coordinator ruling on the O11 question): outside copies explained by one exact (unit index, retail VA) entry
# each, with its evidence; never a widening of the bracket rule (control explained-va-exact: the same shape at any other
# VA or unit still stops). Whammy#460's copy is kept out of its range (4.4 cut stands, name-only), never its own.
EXPLAINED_VA = {
    (460, 0x001338E4): "WhammyResultFlattenMain::TimerEvent 15 B at Roach.obj#505's chain end (units.md:117), directly "
                       "against Whammy's first anchor 0x001338F3: not a stray between two other units; Whammy's 4.4 "
                       "cut stands unchanged, the copy is not Whammy's own (5.2 T2)",
}
EDGE_OK = ("anchor", "neighbour", "window", "neighbour-window", "chain", "chain-neighbour", "pin", "neighbour-fixed",
           "near-pin", "near-candidate")
# was ("anchor", "neighbour", "window", "neighbour-window", "chain", "chain-neighbour"); 3.2 T8 adds `pin` (route);
# 4.4 T8 adds `neighbour-fixed` (route: the adjacent run's unit has its facing edge fixed in units.toml);
# 5.2 T2 (M27) adds `near-pin` (form a) and `near-candidate` (form b) for near-identical edge procs
ROUTE_CLASSES = ("inconsistent", "end-ambiguous", "start-ambiguous", "near-identical", "identical", "excluded",
                 "no-range", "near-edge")
# was (... "identical", "excluded"); 3.2 T9 adds `no-range` (game units with no anchor in the main run; pin anchors);
# 5.2 T2 adds `near-edge` (every gate item routable, one of class 1-3: an ambiguous or near-identical edge; M27)
PINS = REPO / "config" / "retail" / "symbols_pin.txt"
NEAR_PIN_ROUTES = ("func", "fold", "bracket", "registerme")  # 5.5 T4.c3 (S8): pin_rows.TAGS byte routes near_pin takes
SOURCES = ("proto-pdb:default.pdb", "proto-exe", "xbsymdb", "ghidra")
GEN = "# generated by tools/units_seed.py"
UNITS_GEN = GEN + "; hand-edited after seeding (rules: docs/evidence/units.md)"
SCOPE = "# scope: a symbol enters only the file of the binary it lives in (BFM 2026-07-14; D53)"
GRAMMAR = "# <va 0x%08X> <func|data> <size 0x...|-> <name> <source> <status>"
PLACEHOLDER = re.compile(r"^(FUN|DAT|LAB|sub|func)_([0-9A-Fa-f]+)$")
REQ = ("name", "index", "lib", "objname", "source", "kind", "procs", "procs_identical", "procs_tail", "delink", "language",
       "machine", "security_checks", "fltcg", "opt")


def _refuse(msg):
    print(f"units_seed: refused: {msg}", file=sys.stderr)
    sys.exit(2)


def _jsonl(path):
    if not path.is_file():
        _refuse(f"input missing: {path}")
    with open(path, encoding="utf-8") as f:
        return [json.loads(line) for line in f if line.strip()]


def _hx(v):
    return f"0x{v:08X}"


def _tally(c):
    return ", ".join(f"{k} {v}" for k, v in sorted(c.items(), key=lambda kv: (-kv[1], str(kv[0])))) or "-"


# ---------------------------------------------------------------- inputs (pattern of xdk_report.py:105-139)
def load(cfg_path):
    cfg = vv_inputs.load_config(cfg_path)
    pin = coff_info.pinned_sha()
    if not pin:
        _refuse("no retail_xbe pin in config/check.retail_xbe.sha")
    xbe_b = vv_inputs.input_path("retail_xbe", cfg=cfg).read_bytes()
    if hashlib.sha1(xbe_b).hexdigest() != pin:
        _refuse("retail_xbe sha1 != pin")
    sha256 = hashlib.sha256(xbe_b).hexdigest()
    exe_b = vv_inputs.input_path("prototype_dir", "default.exe", cfg).read_bytes()
    pdb_b = vv_inputs.input_path("prototype_dir", "default.pdb", cfg).read_bytes()
    t5 = REPO / "derived" / "ghidra" / f"retail-{pin[:8]}"
    if not (PROTO / "summary.json").is_file() or not (t5 / "summary.json").is_file():
        _refuse(f"input missing: {PROTO / 'summary.json'} or {t5 / 'summary.json'}")
    psum = json.loads((PROTO / "summary.json").read_text(encoding="utf-8"))
    rows = _jsonl(PROTO / "functions.jsonl")
    if psum.get("targetSha1") != pin or any(r["targetSha1"] != pin for r in rows):
        _refuse("proto_map targetSha1 != pin")
    tsum = json.loads((t5 / "summary.json").read_text(encoding="utf-8"))
    if (tsum.get("executableSHA256") or "").lower() != sha256:
        _refuse("T5 summary executableSHA256 != sha256 of the pinned retail XBE")
    funcs = _jsonl(t5 / "functions.jsonl")
    syms = _jsonl(t5 / "symbols.jsonl")
    modrows = _jsonl(REPO / "derived" / "xdk" / f"retail-{pin[:8]}" / "modules.jsonl")
    if len(modrows) != NMOD:
        _refuse(f"xdk modules.jsonl has {len(modrows)} rows, want {NMOD}")
    try:
        x = xbe_info.parse_xbe(xbe_b)
        pe = pe_info.parse_pe(exe_b)
        pdb = pdb_info.parse_pdb(pdb_b)
    except (xbe_info.NotXbe, pe_info.NotPe, pdb_info.NotPdb) as e:
        _refuse(f"unparseable input: {e}")
    bad = pdb_info.validate(pdb, pe["rsds"])
    if bad:
        _refuse(f"default.pdb / default.exe pair invalid: {'; '.join(bad)}")
    if not pdb["contributions"]:
        _refuse("default.pdb has no section contributions")
    return {"pin": pin, "x": x, "pe": pe, "pdb": pdb, "rows": rows, "psum": psum, "funcs": funcs, "syms": syms,
            "modrows": modrows}


# ---------------------------------------------------------------- units (R2-R7)
def build_units(d, st, resolve=True):
    pe, pdb, rows = d["pe"], d["pdb"], d["rows"]
    base, secs = pe["imageBase"], pe["sections"]

    def pva(seg, off):
        return base + secs[seg - 1]["va"] + off if 1 <= seg <= len(secs) else None
    kind_of = {r["index"]: r["class"] for r in d["modrows"]}
    byva = {int(r["protoVA"], 16): r for r in rows}
    ident = [r for r in rows if r["class"] == "identical" and r["hits"] == 1]
    anc = proto_map.lis_anchors([(int(r["protoVA"], 16), int(r["targetVAs"][0], 16), r["length"]) for r in ident])
    if len(anc) != d["psum"].get("anchors"):
        print(f"units_seed: anchors {len(anc)} != proto_map summary anchors {d['psum'].get('anchors')}")
        sys.exit(1)
    anchor = {p: (t, n) for p, t, n in anc}
    st["anchors"] = len(anchor)

    # runs: exec contributions per section, sorted by offset, consecutive same-module records collapsed
    recs = [c for c in d["pdb"]["contributions"]["records"] if c["characteristics"] & CNT_CODE and c["size"] > 0]
    bysec = defaultdict(list)
    for c in recs:
        bysec[c["section"]].append(c)
    runs, rec_run, modruns = [], {}, defaultdict(list)
    for sec in sorted(bysec):
        prev = None
        for c in sorted(bysec[sec], key=lambda c: (c["offset"], c["module"])):
            if prev is not None and prev["module"] == c["module"]:
                prev["end"] = max(prev["end"], c["offset"] + c["size"])
            else:
                run = {"sec": sec, "start": c["offset"], "end": c["offset"] + c["size"], "module": c["module"],
                       "procs": [], "prev": prev, "next": None}
                if prev is not None:
                    prev["next"] = run
                runs.append(run)
                modruns[c["module"]].append(run)
                prev = run
            rec_run[id(c)] = prev
    modrecs = defaultdict(list)
    for c in recs:
        modrecs[(c["module"], c["section"])].append(c)

    # ownership
    own_c = folded_c = nosec_c = dup_c = 0
    modown = {}
    for m in pdb["modules"]:
        seen = {}
        for p in sorted(m["procs"], key=lambda p: (p["seg"], p["off"], p["name"])):
            va = pva(p["seg"], p["off"])
            if va is None:
                nosec_c += 1
                continue
            hit = next((c for c in modrecs.get((m["index"], p["seg"]), ())
                        if c["offset"] <= p["off"] and p["off"] + p["length"] <= c["offset"] + c["size"]), None)
            if hit is None:
                folded_c += 1
                continue
            own_c += 1
            if va in seen:
                dup_c += 1
                continue
            q = {"name": p["name"], "off": p["off"], "len": p["length"], "va": va, "run": rec_run[id(hit)]}
            seen[va] = q
            q["run"]["procs"].append(q)
        modown[m["index"]] = list(seen.values())
    for run in runs:
        run["procs"].sort(key=lambda q: (q["off"], q["name"]))
    st.update(own=own_c, folded=folded_c, nosec=nosec_c, dedup=dup_c,
              total=sum(len(m["procs"]) for m in pdb["modules"]))

    # anchor-window resolution of ambiguous run-edge procs (T10.c3): window = nearest LIS anchors in proto VA order,
    # same proto section; resolved iff uncapped, exactly one targetVA in the gap, at a proto-offset position
    res, rtally, apv = {}, Counter(), sorted(anchor)
    for run in runs if resolve else ():
        sb = base + secs[run["sec"] - 1]["va"]
        se = sb + secs[run["sec"] - 1]["vsize"]
        for q in {id(x): x for x in run["procs"][:1] + run["procs"][-1:]}.values():
            r = byva.get(q["va"])
            if r is None or r["class"] != "ambiguous":
                continue
            rtally["considered"] += 1
            k = bisect.bisect_left(apv, q["va"])
            pp = apv[k - 1] if k > 0 and sb <= apv[k - 1] < se else None
            nq = apv[k] if k < len(apv) and sb <= apv[k] < se else None
            tv = [int(v, 16) for v in r["targetVAs"]]
            if r["hits"] != len(tv):
                why = "capped"
            elif pp is None or nq is None:
                why = "no anchor on a side"
            else:
                (pt, pn), nt = anchor[pp], anchor[nq][0]
                ing = [v for v in tv if pt + pn <= v < nt]
                if not ing:
                    why = "no hit in gap"
                elif len(ing) > 1:
                    why = "several hits in gap"
                elif ing[0] not in (pt + (q["va"] - pp), nt - (nq - q["va"])):
                    why = "hit not at proto-offset position"
                else:
                    res[q["va"]] = ing[0]
                    rtally["resolved"] += 1
                    continue
            rtally["unresolved: " + why] += 1
    st["resolution"] = rtally

    def cls(q):
        r = byva.get(q["va"])
        return r["class"] if r else "no-row"

    def rva(q):
        return anchor[q["va"]][0]

    def rend(q):
        t, n = anchor[q["va"]]
        return t + n
    xsecs = [s for s in d["x"]["sections"] if s["flags"] & XBE_EXEC]
    units, split_mods, stray = [], Counter(), [0, 0]
    tail_mods, d24 = Counter(), []
    # main run per module first; tail of a section = runs starting at/after every main run's end there (cookbook/C0603)
    mains = {}
    for m in pdb["modules"]:
        mr, own = modruns.get(m["index"], []), modown[m["index"]]
        if mr and own:
            mains[m["index"]] = max(mr, key=lambda r: (sum(q["len"] for q in r["procs"]), -r["sec"], -r["start"]))
    tail_start = {}
    for r in mains.values():
        tail_start[r["sec"]] = max(tail_start.get(r["sec"], 0), r["end"])
    st["tail_start"] = tail_start
    for m in pdb["modules"]:
        i = m["index"]
        kind = kind_of.get(i, "unknown")
        mr = modruns.get(i, [])
        u = {"name": m["name"], "index": i, "lib": m["obj"] or "", "objname": m["objname"] or "",
             "source": "proto-pdb:default.pdb", "kind": kind, "_range": None, "_edges": None, "_split": 0,
             "_incons": None, "procs_tail": 0}
        own = modown[i]
        main = None
        if not mr:
            u["range_reason"] = "no exec contribution"
        elif not own:
            u["range_reason"] = "no own procs"
        else:
            main = mains[i]
            nmain = sum(1 for q in own if q["run"] is main)
            u["procs_tail"] = sum(1 for q in own if q["run"] is not main
                                  and q["run"]["start"] >= tail_start[q["run"]["sec"]])
            u["_split"] = len(own) - nmain - u["procs_tail"]
            if nmain + u["procs_tail"] + u["_split"] != len(own) or u["_split"] != sum(
                    1 for q in own if q["run"] is not main and q["run"]["start"] < tail_start[q["run"]["sec"]]):
                d24.append(f"{m['name']}#{i}")
        if u["procs_tail"]:
            tail_mods[kind] += 1
        if kind == "game":
            for r in mr:
                if r is not main and not r["procs"]:
                    stray[0] += 1
                    stray[1] += r["end"] - r["start"]
        if u["_split"]:
            split_mods[kind] += 1
        if main is not None:
            pl = main["procs"]
            anch = [q for q in pl if q["va"] in anchor]
            if not anch:
                u["range_reason"] = "no anchor in main run"
                u["_main0"] = main  # route `no-range` only (pin anchors); `_main` stays unset (Route.owner reads it)
            else:
                pf, pz = pl[0], pl[-1]
                if pf["va"] in anchor and pf["off"] == main["start"]:
                    s, es = rva(pf), "anchor"
                elif pf["va"] in res and pf["off"] == main["start"]:
                    s, es = res[pf["va"]], "window"
                else:
                    pr = main["prev"]
                    q = next((q for q in reversed(pr["procs"]) if q["off"] + q["len"] == pr["end"]), None) \
                        if pr else None
                    if q is not None and q["va"] in anchor:
                        s, es = rend(q), "neighbour"
                    elif q is not None and q["va"] in res:
                        s, es = res[q["va"]] + q["len"], "neighbour-window"
                    else:
                        s = rva(anch[0])
                        es = "unpinned-" + ("noproc" if main["start"] < pf["off"] else cls(pf))
                if pz["va"] in anchor and pz["off"] + pz["len"] == main["end"]:
                    e, ee = rend(pz), "anchor"
                elif pz["va"] in res and pz["off"] + pz["len"] == main["end"]:
                    e, ee = res[pz["va"]] + pz["len"], "window"
                else:
                    nx = main["next"]
                    q = next((q for q in nx["procs"] if q["off"] == nx["start"]), None) if nx else None
                    if q is not None and q["va"] in anchor:
                        e, ee = rva(q), "neighbour"
                    elif q is not None and q["va"] in res:
                        e, ee = res[q["va"]], "neighbour-window"
                    else:
                        e = rend(anch[-1])
                        ee = "unpinned-" + ("noproc" if main["end"] > pz["off"] + pz["len"] else cls(pz))
                u["_edges"] = (es, ee)
                lo, hi = min([s] + [rva(q) for q in anch]), max([e] + [rend(q) for q in anch])
                if s < e and any(x["virtualAddr"] <= lo and hi <= x["virtualAddr"] + x["virtualSize"]
                                 for x in xsecs):
                    u["_range"] = (s, e)
                    u["_main"], u["_outs"] = main, []  # read by diagnostics only; never rendered
                    out = 0
                    for q in pl:
                        r = byva.get(q["va"])
                        if r is None:
                            continue
                        if r["class"] == "near-identical" and r["candidateVA"]:
                            v = int(r["candidateVA"], 16)
                        elif r["class"] == "identical" and r["hits"] == 1 and q["va"] not in anchor:
                            v = int(r["targetVAs"][0], 16)
                        else:
                            continue
                        out += not (s <= v < e)
                        if not (s <= v < e):
                            u["_outs"].append((q, r["class"], v))
                    u["_incons"] = out
                else:
                    u["range_reason"] = "spans retail sections"
                    st["nonpositive"] = st.get("nonpositive", 0) + (s >= e)
        u["procs"] = len(m["procs"])
        u["procs_identical"] = sum(1 for p in m["procs"] if (r := byva.get(pva(p["seg"], p["off"]))) is not None
                                   and r["class"] == "identical")
        c = m["compile"]
        u["_compile"] = c
        units.append(u)
    # overlaps: any two ranges that overlap drop both
    ranged = sorted((u for u in units if u["_range"]), key=lambda u: (u["_range"][0], u["index"]))
    over = defaultdict(list)
    for a_i, a in enumerate(ranged):
        for b in ranged[a_i + 1:]:
            if b["_range"][0] >= a["_range"][1]:
                break
            over[a["index"]].append(b)
            over[b["index"]].append(a)
    for u in ranged:
        if over[u["index"]]:
            o = over[u["index"]][0]
            u["range_reason"] = f"overlaps {o['name']}#{o['index']}"
    for u in ranged:
        if over[u["index"]]:
            u["_range"], u["_incons"] = None, None
    st["split_mods"], st["stray"], st["tail_mods"], st["d24"] = split_mods, stray, tail_mods, d24

    # delink (R6)
    for u in units:
        items = []
        if u["kind"] != "game":
            items.append(f"kind {u['kind']}")
        if not u["_range"]:
            items.append(f"no range: {u['range_reason']}")
        if u["_edges"]:
            for side, ek in zip(("start", "end"), u["_edges"]):
                if ek not in EDGE_OK:
                    items.append(f"edge {side} {ek}")
        if u["_split"]:
            items.append(f"split: {u['_split']} procs outside main run")
        if u["_incons"]:
            items.append(f"inconsistent: {u['_incons']} procs outside range")
        u["delink"] = not items
        if items:
            u["delink_reason"] = "; ".join(items)
    return units


def _tq(s):
    out = []
    for ch in s:
        o = ord(ch)
        if ch == "\\":
            out.append("\\\\")
        elif ch == '"':
            out.append('\\"')
        elif o < 0x20 or o == 0x7F:
            out.append(f"\\u{o:04X}")
        else:
            out.append(ch)
    return '"' + "".join(out) + '"'


def _tv(v):
    if isinstance(v, bool):
        return "true" if v else "false"
    if isinstance(v, int):
        return str(v)
    return _tq(v)


def render_units(units, pin):
    ranged = sorted((u for u in units if u["_range"]), key=lambda u: (u["_range"][0], u["index"]))
    rest = sorted((u for u in units if not u["_range"]), key=lambda u: u["index"])
    blocks = []
    for u in ranged + rest:
        kv = [(k, _tv(u[k])) for k in ("name", "index", "lib", "objname", "source", "kind")]
        if u["_range"]:
            kv += [("text_start", _hx(u["_range"][0])), ("text_end", _hx(u["_range"][1])),
                   ("edge_start", _tq(u["_edges"][0])), ("edge_end", _tq(u["_edges"][1]))]
        else:
            kv.append(("range_reason", _tq(u["range_reason"])))
        kv += [("procs", _tv(u["procs"])), ("procs_identical", _tv(u["procs_identical"])),
               ("procs_tail", _tv(u["procs_tail"])), ("delink", _tv(u["delink"]))]
        if not u["delink"]:
            kv.append(("delink_reason", _tq(u["delink_reason"])))
        c = u["_compile"]
        if c == "missing":
            kv += [("language", _tq("missing")), ("machine", _tq("missing")), ("security_checks", _tq("missing")),
                   ("fltcg", _tq("missing"))]
        else:
            kv += [("language", _tq(c["language"])), ("machine", _tq(c["machine"])),
                   ("security_checks", _tv("securityChecks" in c["flagNames"])), ("fltcg", _tv(c["fLTCG"]))]
        kv.append(("opt", _tq("unknown")))
        blocks.append("[[unit]]\n" + "".join(f"{k} = {v}\n" for k, v in kv))
    body = "\n".join(blocks)
    return "\n".join([UNITS_GEN, f"# retail default.xbe sha1 {pin}", f"# body-sha1 {_sha(body)}"]) + "\n" + body


# ---------------------------------------------------------------- symbols (R9)
def build_symbols(d, drops):
    pe, rows = d["pe"], d["rows"]
    base, secs = pe["imageBase"], pe["sections"]
    mapcnt = Counter()
    for r in rows:
        if r["class"] in ("identical", "ambiguous"):
            for t in r["targetVAs"]:
                mapcnt[int(t, 16)] += 1
        elif r["class"] == "near-identical" and r["candidateVA"]:
            mapcnt[int(r["candidateVA"], 16)] += 1
    pubs = defaultdict(list)
    for p in d["pdb"]["publics"]:
        if 1 <= p["seg"] <= len(secs):
            pubs[base + secs[p["seg"] - 1]["va"] + p["off"]].append(p["name"])
    cands = []  # (va, prio, notprimary, name, kind, size, source)
    for r in rows:
        if r["class"] != "identical" or r["hits"] != 1:
            continue
        t = int(r["targetVAs"][0], 16)
        if mapcnt[t] > 1:
            drops["proto-pdb: retail VA mapped by another proto proc"] += 1
            continue
        names = pubs.get(int(r["protoVA"], 16), [])
        if len(names) != 1:
            drops[f"proto-pdb: S_PUB32 names at protoVA {'0' if not names else '>1'}"] += 1
            continue
        cands.append((t, 0, 0, names[0], "func", f"0x{r['length']:X}", "proto-pdb:default.pdb"))
    fsize = {int(f["entry"], 16): f["size"] for f in d["funcs"]}
    xs = [(s["virtualAddr"], s["virtualAddr"] + s["virtualSize"]) for s in d["x"]["sections"]]
    for s in d["syms"]:
        if not (s["xbsymdb"] or s["xtlid"]):
            continue
        if s["kernel"]:
            drops["label: kernel"] += 1
            continue
        va = int(s["va"], 16)
        if not any(a <= va < b for a, b in xs):
            drops["label: outside retail sections"] += 1
            continue
        src, prio = ("xbsymdb", 1) if s["xbsymdb"] else ("ghidra", 2)
        if va in fsize:
            cands.append((va, prio, 0 if s["primary"] else 1, s["name"], "func", f"0x{fsize[va]:X}", src))
        else:
            cands.append((va, prio, 0 if s["primary"] else 1, s["name"], "data", "-", src))
    keep = []
    for c in cands:
        if not c[3] or any(ch.isspace() for ch in c[3]):
            drops["name contains whitespace"] += 1
        else:
            keep.append(c)
    keep.sort()
    byva, names, out = set(), set(), []
    for c in keep:
        if c[0] in byva:
            drops["VA already named (precedence)"] += 1
            continue
        byva.add(c[0])
        out.append(c)
    final = []
    for c in sorted(out, key=lambda c: (c[0], c[3])):
        if c[3] in names:
            drops["name already used at lower VA"] += 1
            continue
        names.add(c[3])
        final.append(c)
    return [f"{_hx(c[0])} {c[4]} {c[5]} {c[3]} {c[6]} unverified" for c in final]


def render_symbols(lines, pin):
    body = "".join(line + "\n" for line in lines)
    return "\n".join([f"# retail default.xbe sha1 {pin}", SCOPE, GRAMMAR, GEN,
                      f"# body-sha1 {_sha(body)}"]) + "\n" + body


# ---------------------------------------------------------------- files, headers, check (R10, R11)
def _sha(body):
    return hashlib.sha1(body.encode("utf-8")).hexdigest()


def split_header(text):
    """(header lines, body text): header = leading '#' lines."""
    lines = text.split("\n")
    n = 0
    while n < len(lines) and lines[n].startswith("#"):
        n += 1
    return lines[:n], "\n".join(lines[n:])


def header_state(text):
    """(pin from header or None, recorded body sha1 or None, actual body sha1)."""
    head, body = split_header(text)
    pin = next((h.split()[-1] for h in head if h.startswith("# retail default.xbe sha1 ")), None)
    rec = next((h.split()[-1] for h in head if h.startswith("# body-sha1 ")), None)
    return pin, rec, _sha(body)


def gate_items(reason):
    return [s for s in reason.split("; ") if s]


def is_gate(u):  # game unit failing only on unpinned-ambiguous edges
    items = gate_items(u.get("delink_reason", "")) if u.get("kind") == "game" and u.get("delink") is False else []
    return bool(items) and all(s.startswith("edge ") and s.endswith(" unpinned-ambiguous") for s in items)


def print_tallies(units, sym_lines):
    kinds = Counter(u.get("kind") for u in units)
    print("units by kind: " + ", ".join(f"{k} {kinds[k]}" for k in KINDS))
    sel = [u for u in units if u.get("delink") is True]
    print(f"selected (delink=true): {len(sel)} units, {sum(u['text_end'] - u['text_start'] for u in sel)} bytes")
    win = [u for u in sel if "window" in (u.get("edge_start"), u.get("edge_end"))
           or "neighbour-window" in (u.get("edge_start"), u.get("edge_end"))]
    print(f"selected with a window edge: {len(win)} units, {sum(u['text_end'] - u['text_start'] for u in win)} bytes")
    gate, per = 0, Counter()
    for u in units:
        if u.get("kind") != "game" or u.get("delink") is not False:
            continue
        items = gate_items(u.get("delink_reason", ""))
        if items and all(s.startswith("edge ") for s in items):
            gate += is_gate(u)
            for c in sorted({s.split(" ", 2)[2] for s in items}):
                per[c] += 1
    print(f"gate count (game units failing only on unpinned-ambiguous edges): {gate}")
    print("game units failing only on edges, per edge class: " + _tally(per))
    ek = Counter()
    for u in units:
        for side in ("start", "end"):
            if f"edge_{side}" in u:
                ek[f"{side} {u[f'edge_{side}']}"] += 1
    print("edge kinds: " + _tally(ek))
    print("range_reason: " + _tally(Counter("overlaps <unit>" if u["range_reason"].startswith("overlaps ")
                                            else u["range_reason"] for u in units if "range_reason" in u)))
    print("delink_reason first item: " + _tally(Counter(re.sub(r"\d+", "<n>", gate_items(u["delink_reason"])[0])
                                                       for u in units if u.get("delink_reason"))))
    pt = [u for u in units if isinstance(u.get("procs_tail"), int) and u["procs_tail"] > 0]
    print(f"procs_tail: {sum(u['procs_tail'] for u in pt)} procs in {len(pt)} units ("
          + _tally(Counter(u.get("kind") for u in pt)) + ")")
    sp = Counter()
    for u in units:
        for s in gate_items(u.get("delink_reason", "")):
            if (mm := re.fullmatch(r"split: (\d+) procs outside main run", s)):
                sp[u.get("kind")] += 1
                sp["_procs"] += int(mm.group(1))
    print(f"split: {sp.pop('_procs', 0)} procs in {sum(sp.values())} units (" + _tally(sp) + ")")
    print("symbols by source: " + _tally(Counter(line.split(" ")[4] for line in sym_lines
                                                 if len(line.split(" ")) == 6)))


def check_text(utext, stext, pin):
    """Validate both files; prints notes and tallies; returns list of failures."""
    fails = []
    for label, text in (("units.toml", utext), ("symbols.txt", stext)):
        hp, rec, act = header_state(text)
        if hp != pin:
            fails.append(f"{label}: header sha1 {hp} != pin {pin}")
        if rec != act:
            print(f"note: {label} hand-edited (body-sha1 {rec} != {act})")
        else:
            print(f"{label}: body-sha1 {act} matches")
    try:
        units = tomllib.loads(utext).get("unit", [])
    except tomllib.TOMLDecodeError as e:
        return fails + [f"units.toml: TOML parse error: {e}"]
    if len(units) != NMOD:
        fails.append(f"units: {len(units)} != {NMOD}")
    if sorted(u.get("index") for u in units if isinstance(u.get("index"), int)) != list(range(NMOD)):
        fails.append("units: index set != 0..688")
    prev = None
    for u in units:
        tag = f"unit {u.get('name')}#{u.get('index')}"
        miss = [k for k in REQ if k not in u]
        if miss:
            fails.append(f"{tag}: missing keys {','.join(miss)}")
        if not (isinstance(u.get("procs_tail"), int) and not isinstance(u.get("procs_tail"), bool)
                and u["procs_tail"] >= 0):
            fails.append(f"{tag}: procs_tail not int >= 0")
        if u.get("kind") not in KINDS:
            fails.append(f"{tag}: kind {u.get('kind')!r}")
        has = "text_start" in u or "text_end" in u
        if has:
            if not (isinstance(u.get("text_start"), int) and isinstance(u.get("text_end"), int)):
                fails.append(f"{tag}: text_start/text_end not both ints")
                continue
            if u["text_start"] >= u["text_end"]:
                fails.append(f"{tag}: text_start >= text_end")
            if prev is not None:
                if u["text_start"] < prev["text_start"]:
                    fails.append(f"{tag}: ranged units not sorted by text_start")
                if u["text_start"] < prev["text_end"]:
                    fails.append(f"{tag}: range overlaps {prev.get('name')}#{prev.get('index')}")
            prev = u
        if ("edge_start" in u) != has or ("edge_end" in u) != has:
            fails.append(f"{tag}: edges present iff range violated")
        if has == ("range_reason" in u):
            fails.append(f"{tag}: range_reason iff no range violated")
        if u.get("delink") is True:
            if u.get("kind") != "game" or not has or u.get("edge_start") not in EDGE_OK \
                    or u.get("edge_end") not in EDGE_OK:
                fails.append(f"{tag}: delink=true without game kind, range and pinned edges")
        elif u.get("delink") is False:
            if not u.get("delink_reason"):
                fails.append(f"{tag}: delink=false with empty delink_reason")
        else:
            fails.append(f"{tag}: delink not bool")
    _, sbody = split_header(stext)
    lines = [line for line in sbody.split("\n") if line.strip()]
    last, vas, names = None, set(), set()
    for n, line in enumerate(lines, 1):
        f = line.split(" ")
        if len(f) != 6:
            fails.append(f"symbols line {n}: {len(f)} fields")
            continue
        va_s, kind, size, name, src, status = f
        if not re.fullmatch(r"0x[0-9A-F]{8}", va_s) or kind not in ("func", "data") \
                or not (size == "-" or re.fullmatch(r"0x[0-9A-Fa-f]+", size)):
            fails.append(f"symbols line {n}: grammar")
            continue
        va = int(va_s, 16)
        if last is not None and va < last:
            fails.append(f"symbols line {n}: not sorted by VA")
        last = va
        if va in vas:
            fails.append(f"symbols line {n}: duplicate VA {va_s}")
        if name in names:
            fails.append(f"symbols line {n}: duplicate name")
        vas.add(va)
        names.add(name)
        if src not in SOURCES:
            fails.append(f"symbols line {n}: source {src}")
        if status not in STATUSES:
            fails.append(f"symbols line {n}: status {status}")
        pm = PLACEHOLDER.match(name)
        if pm and int(pm.group(2), 16) != va:
            fails.append(f"symbols line {n}: placeholder {name} != VA {va_s}")
    print_tallies(units, lines)
    print(f"symbols: {len(lines)} lines; drops by reason: printed by --write only (not recorded in the files)")
    return fails


def do_check(pin):
    for p in (UNITS, SYMBOLS):
        if not p.is_file():
            _refuse(f"input missing: {p}")
    fails = check_text(UNITS.read_text(encoding="utf-8"), SYMBOLS.read_text(encoding="utf-8"), pin)
    for f in fails[:40]:
        print(f"FAIL {f}")
    print(f"check: {'ok' if not fails else f'{len(fails)} failures'}")
    return 1 if fails else 0


def do_write(cfg_path, force):
    for p in (UNITS, SYMBOLS):
        if p.is_file():
            _, rec, act = header_state(p.read_text(encoding="utf-8"))
            if rec != act and not force:
                _refuse(f"{p.relative_to(REPO).as_posix()} carries hand or `--route --apply` edits (body-sha1 {rec} != "
                        f"{act}) that a re-seed discards: route with `--route --class C [--apply]`, validate with "
                        f"--check; --force only on a ruling")  # 9.2.1 T7: was "use --force"
    d = load(cfg_path)
    pin = d["pin"]
    st, drops = {}, Counter()
    units0 = build_units(d, {}, resolve=False)
    units = build_units(d, st)
    sym_lines = build_symbols(d, drops)
    fails = []

    def chk(label, got, want):
        ok = got == want
        fails.extend([] if ok else [label])
        print(f"  sum check {label}: {got} == {want} {'ok' if ok else 'FAIL'}")
    kinds = Counter(u["kind"] for u in units)
    chk("units == modules", len(units), len(d["pdb"]["modules"]))
    chk("modules == 689", len(d["pdb"]["modules"]), NMOD)
    chk("kinds sum", sum(kinds.values()), len(units))
    chk("own + folded + no-section == procs", st["own"] + st["folded"] + st["nosec"], st["total"])
    print(f"procs: total {st['total']} own {st['own']} (dup VA {st['dedup']}) folded {st['folded']} "
          f"no-section {st['nosec']}; split {sum(u['_split'] for u in units)} in "
          f"{sum(st['split_mods'].values())} units ({_tally(st['split_mods'])})")
    print("tail start per section: " + ", ".join(f"sec {k} +{_hx(v)}" for k, v in sorted(st["tail_start"].items())))
    print(f"procs_tail {sum(u['procs_tail'] for u in units)} in {sum(st['tail_mods'].values())} units "
          f"({_tally(st['tail_mods'])})")
    chk("own == main + tail + split (D24) mismatched units", len(st["d24"]), 0)
    print(f"stray runs (game modules): {st['stray'][0]} runs, {st['stray'][1]} bytes")
    print(f"units with range: {sum(1 for u in units if u['_range'])}; anchors {st['anchors']}"
          + (f"; non-positive ranges {st['nonpositive']}" if st.get("nonpositive") else ""))
    print("symbol drops: " + _tally(drops))
    gate0 = {u["index"] for u in units0 if is_gate(u)}
    rel = [u for u in units if u["index"] in gate0 and u["delink"]]
    other = sum(1 for a, b in zip(units0, units) if a["index"] not in gate0 and a["delink"] != b["delink"])
    print(f"window resolution: gate before {len(gate0)}; released {len(rel)} units, "
          f"{sum(u['_range'][1] - u['_range'][0] for u in rel)} bytes; still gated "
          f"{sum(1 for u in units if u['index'] in gate0 and not u['delink'])}; other delink changes {other}")
    print("resolution tally: " + _tally(st["resolution"]))
    if fails:
        print("units_seed: sum check failed; nothing written")
        return 1
    UNITS.parent.mkdir(parents=True, exist_ok=True)
    for p, text in ((UNITS, render_units(units, pin)), (SYMBOLS, render_symbols(sym_lines, pin))):
        old = p.read_text(encoding="utf-8") if p.is_file() else None
        _, _, act = header_state(text)
        print(f"{p.relative_to(REPO).as_posix()}: body-sha1 {act} {'unchanged' if old == text else 'written'}")
        if old != text:
            with open(p, "w", encoding="utf-8", newline="\n") as f:
                f.write(text)
    print("-- check of written files")
    return do_check(pin)


# ---------------------------------------------------------------- route (3.2 T8; docs/evidence/units.md "Unit-edge route")
def item_class(item):  # -> ROUTE_CLASSES index, or None (never routed: kind, no range, split, other edge kinds)
    if item.startswith("inconsistent: "):
        return 0
    if item == "edge end unpinned-ambiguous":
        return 1
    if item == "edge start unpinned-ambiguous":
        return 2
    for k, sfx in ((3, "unpinned-near-identical"), (4, "unpinned-identical"), (5, "unpinned-excluded"),
                   (5, "unpinned-absent")):
        if item.startswith("edge ") and item.endswith(" " + sfx):
            return k
    if item == "no range: no anchor in main run":
        return 6
    return None


def _short(u):
    return f"{u['name'].split(chr(92))[-1]}#{u['index']}"


class Route:
    """Retail evidence for the route: LIS anchors, main-run owners, disasm-verified pins, masked compare."""

    def __init__(self, d, seed, cur):
        import name_sites  # local: only the route needs the byte images
        cfg = vv_inputs.load_config(ARGS_CFG)
        exe = vv_inputs.input_path("prototype_dir", "default.exe", cfg).read_bytes()
        xb = vv_inputs.input_path("retail_xbe", cfg=cfg).read_bytes()
        self.im = name_sites.Images(exe, d["pe"], xb, d["x"])
        self.seed = seed
        self.byva = {int(r["protoVA"], 16): r for r in d["rows"]}
        ident = [r for r in d["rows"] if r["class"] == "identical" and r["hits"] == 1]
        anc = proto_map.lis_anchors([(int(r["protoVA"], 16), int(r["targetVAs"][0], 16), r["length"]) for r in ident])
        self.anchor = {p: (t, n) for p, t, n in anc}
        self.ancr = sorted((t, n, p) for p, t, n in anc)
        self.ancv = [a[0] for a in self.ancr]
        self.anc_at = {t: p for p, t, _n in anc}
        self.anc_end = {t + n: p for p, t, n in anc}
        self.ident_t = {int(r["targetVAs"][0], 16): int(r["protoVA"], 16) for r in ident}
        self.owner, self.proc = {}, {}
        for u in seed.values():
            for q in (u.get("_main") or {}).get("procs", ()):
                self.owner[q["va"]] = u["index"]
                self.proc[q["va"]] = q
        pe = d["pe"]
        base, secs = pe["imageBase"], pe["sections"]
        self.pubs = defaultdict(list)
        for p in d["pdb"]["publics"]:
            if 1 <= p["seg"] <= len(secs):
                self.pubs[base + secs[p["seg"] - 1]["va"] + p["off"]].append(p["name"])
        self.pins = {}  # name -> va, disasm-verified func pins only (D78: site-corr/unverified/boundary never fix)
        self.pin_st, self.pin_size = {}, {}  # 5.2 T2: every func pin name -> (va, status); size field (None for -)
        self.pin_tag = {}  # 5.5 T4.c3 (S8): the pin_st row's tag (f[4])
        self.pin_hand = pin_rows.State.load_hand()  # 5.5 T4.c3: {(VA, name)} of config/pin_hand.txt
        self.vt_pins = {}  # 9.3 T2.c1: ??_7<Class>@@6B@ data pin name -> retail table VA
        for line in PINS.read_text(encoding="utf-8").splitlines():
            f = line.split(" ")
            if not line.startswith("#") and len(f) == 6 and f[1] == "func" and f[5] == "disasm-verified":
                self.pins.setdefault(f[3], int(f[0], 16))
            if not line.startswith("#") and len(f) == 6 and f[1] == "func" and (
                    f[3] not in self.pin_st or f[5] == "disasm-verified" != self.pin_st[f[3]][1]):
                self.pin_st[f[3]] = (int(f[0], 16), f[5])
                self.pin_size[f[3]] = None if f[2] == "-" else int(f[2], 16)
                self.pin_tag[f[3]] = f[4]
            if not line.startswith("#") and len(f) == 6 and f[1] == "data" and f[3].startswith("??_7") \
                    and f[3].endswith("@@6B@"):  # 9.3 T2.c1: ??_7 pins, any status (DISABLED lines are comments)
                self.vt_pins.setdefault(f[3], int(f[0], 16))
        self.pin_at = {v: n for n, v in self.pins.items()}
        self.cls_units = defaultdict(set)  # 9.3 T2.c1: class -> units (PDB modules) with a proc scoped in it
        for m in d["pdb"]["modules"]:
            for p in m["procs"]:
                for c in _scopes(p["name"]):
                    self.cls_units[c].add(m["index"])
        self.cls_units = dict(self.cls_units)
        self.mod_units = defaultdict(set)  # 9.3 T2.1.c1: PDB module name (proto_map row `modules` entry) -> units
        for m in d["pdb"]["modules"]:
            self.mod_units[m["name"]].add(m["index"])
        self.mod_units = dict(self.mod_units)
        self.pub_vas = sorted(self.pubs)  # name_sites.vt_slots extent
        self._slots = None
        self.pub_va = {n: v for v, ns in self.pubs.items() for n in ns}
        self.gf = sorted((int(r["entry"], 16), r["size"]) for r in d["funcs"])
        self.gfa = [g[0] for g in self.gf]
        self.ranged = sorted((u for u in cur if "text_start" in u), key=lambda u: u["text_start"])
        self.rstarts = [u["text_start"] for u in self.ranged]
        self.cur = {u["index"]: u for u in cur}  # 4.4 T8: units.toml state, read by neighbour_fixed
        self.xsecs = [s for s in d["x"]["sections"] if s["flags"] & XBE_EXEC]
        self._chains, self._cpv = {}, None
        self.explained = EXPLAINED_VA  # 5.2 T2: exact-VA explained entries (controls replace the dict)

    def unit_at(self, v):
        k = bisect.bisect_right(self.rstarts, v) - 1
        return self.ranged[k] if k >= 0 and v < self.ranged[k]["text_end"] else None

    def containing_cut(self, v):  # D125 record: the units.toml unit whose range holds v, if it is cut (delink true)
        r = self.unit_at(v)
        if r is None:
            return "none"
        return _short(r) if self.cur[r["index"]].get("delink") is True else f"none (in range of {_short(r)}, uncut)"

    def slot_owners(self):  # 9.3 T2.c1 (cookbook C0478): retail VA -> [(??_7 name, table VA, slot, units, size)]
        if self._slots is None:  # size: the proto slot proc's length (proto_map row); was None without a row, now no entry (9.3 T2.1.c1)
            import name_sites
            so = defaultdict(list)
            for n, t in sorted(self.vt_pins.items(), key=lambda x: (x[1], x[0])):
                pt, us = self.pub_va.get(n), frozenset(self.cls_units.get(n[4:-5].split("@")[0], ()))
                if pt is None or not us:
                    continue
                for k, (pv, rv) in enumerate(name_sites.vt_slots(self.im, self.pub_vas, pt, t)):
                    row = self.byva.get(pv) or {}  # 9.3 T2.1.c1: an owner only when (a) retail rv is masked-equal
                    n_ = row.get("length")  # to proto pv over its row length (no row/length = no owner) and (b)
                    if not n_ or not self.im.masked_equal(pv, rv, n_):  # the unit is one pv's own module list names
                        continue
                    ul = us & frozenset(i for m in row.get("modules") or () for i in self.mod_units.get(m, ()))
                    if ul:
                        so[rv].append((n, t, k, ul, n_))
            self._slots = dict(so)
        return self._slots

    def _slot_size(self, v, i):  # the one size of slot target v among unit i's tables, else None
        sz = {o[4] for o in self.slot_owners().get(v, ()) if i in o[3]}
        return sz.pop() if len(sz) == 1 and None not in sz else None

    def _slot_run(self, x, y, i):  # True iff [x, y) is back-to-back slot targets of unit i (sizes as slot_owners)
        while x < y:
            sz, w = self._slot_size(x, i), self.unit_at(x)
            if sz is None or (w is not None and w["index"] != i):  # never through another units.toml range
                return False
            x += sz
        return x == y

    def slot_owner(self, v, mine):  # -> (unit, [(name, table, slot)]) iff exactly one owner unit of slot target v has
        own = self.slot_owners().get(v)  # a range contiguous with v (mine = (index, s, e) of the unit being decided)
        if not own:
            return None
        hit, w = [], self.unit_at(v)
        for i in sorted(set().union(*(o[3] for o in own))):
            if w is not None and w["index"] != i:  # inside another unit's units.toml range: that unit's
                continue
            c = self.cur.get(i, {})
            r = (mine[1], mine[2]) if i == mine[0] else (c["text_start"], c["text_end"]) if "text_start" in c \
                else self.seed[i]["_range"] if i in self.seed else None
            sz = self._slot_size(v, i)
            if r is not None and (r[0] <= v < r[1] or (v < r[0] and self._slot_run(v, r[0], i))
                                  or (v >= r[1] and sz is not None and self._slot_run(r[1], v + sz, i))):
                hit.append(i)
        return (hit[0], [o[:3] for o in own if hit[0] in o[3]]) if len(hit) == 1 else None

    def slot_extend(self, u, s, e):  # 9.3 T2.c1: s (e) extends over contiguous procs u owns by slot -> (s, e, notes)
        notes, mine = [], u["index"]
        while True:
            vs = [v for v in self.slot_owners() if s - 0x10000 < v < s and (z := self._slot_size(v, mine)) and v + z == s]
            o = self.slot_owner(vs[0], (mine, s, e)) if len(vs) == 1 else None
            if o is None or o[0] != mine:
                break
            s = vs[0]
            notes.append(f"start slot-owned: 0x{s:08X} by " + ", ".join(f"{n} 0x{t:08X} slot {j}" for n, t, j in o[1]))
        while True:
            o = self.slot_owner(e, (mine, s, e))
            if o is None or o[0] != mine:
                break
            notes.append(f"end slot-owned: 0x{e:08X} by " + ", ".join(f"{n} 0x{t:08X} slot {j}" for n, t, j in o[1]))
            e += self._slot_size(e, mine)
        return s, e, notes

    def bracket(self, v):  # nearest LIS anchors (retail VA order) at/below and above v
        k = bisect.bisect_right(self.ancv, v) - 1
        return (self.ancr[k] if k >= 0 else None), (self.ancr[k + 1] if k + 1 < len(self.ancr) else None)

    def ghidra_body(self, v):  # decoy hint: v inside (not at) a Ghidra function body
        k = bisect.bisect_right(self.gfa, v) - 1
        return self.gf[k][0] if k >= 0 and self.gf[k][0] < v < self.gf[k][0] + self.gf[k][1] else None

    def unique_in_gap(self, q, pv, lo, hi):
        """Uncapped scan of [lo, hi): count retail positions masked-equal to proc q; True iff the only one is pv."""
        pb = self.im.pbytes(q["va"], q["len"])
        rb = self.im.rbytes(lo, hi - lo)
        if pb is None or rb is None:
            return False
        mp, _e = proto_map.mask_proc(pb, q["va"], self.im.plo, self.im.phi)
        masked = set()
        for o, w, _k in mp:
            masked.update(range(o, o + w))
        segs, a = [], None
        for i in range(q["len"] + 1):
            if i < q["len"] and i not in masked:
                a = i if a is None else a
            elif a is not None:
                segs.append((a, i))
                a = None
        hits = []
        for v in range(lo, hi - q["len"] + 1):
            o = v - lo
            if all(rb[o + x:o + y] == pb[x:y] for x, y in segs) and self.im.masked_equal(q["va"], v, q["len"]):
                hits.append(v)
                if len(hits) > 1:
                    break
        return hits == [pv]

    def chain(self, u, side):
        """-> (edge VA, kind, [(q, pv)], evidence) or (None, None, [], why). T1 `chain`/`chain-neighbour`."""
        key = (u["index"], side)
        if key in self._chains:
            return self._chains[key]
        self._chains[key] = r = self._chain(u, side)
        return r

    def _chain(self, u, side, pin=None):
        """pin: (proc index in main run, retail VA, label) replaces the LIS anchor (class `no-range`)."""
        main = u.get("_main") if pin is None else u.get("_main0")
        if not main:
            return None, None, [], "no main run with a range"
        pl = main["procs"]
        idx = [i for i, q in enumerate(pl) if q["va"] in self.anchor] if pin is None else [pin[0]]
        if side == "end":
            k = idx[-1]
            seq = pl[k + 1:]
            if pl[-1]["off"] + pl[-1]["len"] != main["end"]:
                return None, None, [], "run end is no proc end"
        else:
            k = idx[0]
            seq = pl[:k]
            if pl[0]["off"] != main["start"]:
                return None, None, [], "run start is no proc start"
        if not seq:
            return None, None, [], "edge proc is the anchor"
        a = pl[k]
        av = self.anchor[a["va"]][0] if pin is None else pin[1]
        base_r = av - a["va"]
        out = [(q, q["va"] + base_r) for q in seq]
        ev = f"{'anchor' if pin is None else pin[2]} {a['name'][:40]} 0x{av:08X}, {len(seq)} procs"
        for q, pv in out:
            if not self.im.masked_equal(q["va"], pv, q["len"]):
                return None, None, [], f"{ev}, {q['name'][:40]} not masked-equal at 0x{pv:08X}"
        gaps = defaultdict(list)
        for q, pv in out:
            lo_a, hi_a = self.bracket(pv)
            sec = next((s for s in self.xsecs if s["virtualAddr"] <= pv < s["virtualAddr"] + s["virtualSize"]), None)
            if sec is None:
                return None, None, [], f"{ev}, 0x{pv:08X} outside retail exec sections"
            lo = max(lo_a[0] + lo_a[1], sec["virtualAddr"]) if lo_a else sec["virtualAddr"]
            hi = min(hi_a[0], sec["virtualAddr"] + sec["virtualSize"]) if hi_a else \
                sec["virtualAddr"] + sec["virtualSize"]
            gaps[(lo, hi)].append((q, pv))
        for (lo, hi), qs in gaps.items():
            qs.sort(key=lambda t: t[1])
            filled = qs[0][1] == lo and qs[-1][1] + qs[-1][0]["len"] == hi and all(
                p[1] + p[0]["len"] == n[1] for p, n in zip(qs, qs[1:]))
            if filled:
                ev += f", gap 0x{lo:08X}-0x{hi:08X} exactly filled"
                continue
            for q, pv in qs:
                if not self.unique_in_gap(q, pv, lo, hi):
                    return None, None, [], f"{ev}, {q['name'][:40]} at 0x{pv:08X} not the only masked copy in gap " \
                                           f"0x{lo:08X}-0x{hi:08X} (uncapped scan)"
            ev += f", gap 0x{lo:08X}-0x{hi:08X} scanned, unique"
        if side == "end":
            e = out[-1][1] + out[-1][0]["len"]
            p = self.anc_at.get(e)
            nb = self.owner.get(p) if p is not None else self._pin_owner(e, None)
        else:
            e = out[0][1]
            p = self.anc_end.get(e)
            nb = self.owner.get(p) if p is not None else self._pin_owner(None, e)
        kind = "chain-neighbour" if nb is not None and nb != u["index"] else "chain"
        return e, kind, out, ev + (f", closes on {_short(self.seed[nb])}" if kind == "chain-neighbour" else "")

    def _pin_owner(self, start, end):  # disasm-verified pin of an adjacent unit's proc starting (ending) at the cut
        for n, v in self.pins.items():
            pva = self.pub_va.get(n)
            q = self.proc.get(pva) if pva is not None else None
            if q is None:
                continue
            if (start is not None and v == start) or (end is not None and v + q["len"] == end):
                return self.owner[pva]
        return None

    def edge_pin(self, u, side):  # disasm-verified pin named as the edge proc's PDB public: fixes it as an anchor
        main = u["_main"]
        pl = main["procs"]
        q = pl[-1] if side == "end" else pl[0]
        if side == "end" and q["off"] + q["len"] != main["end"] or side == "start" and q["off"] != main["start"]:
            return None
        r = self.byva.get(q["va"])
        if r is not None and r["class"] == "near-identical":  # 5.2 T2: near_pin sizes it (retail size, not proto len)
            return None
        lo, hi = self.anchor_gap(u, side)
        for n in self.pubs.get(q["va"], ()):
            if n in self.pins:
                v = self.pins[n]
                if lo is None or not (lo <= v and v + q["len"] <= hi):  # C0257: a folded pin elsewhere is no edge
                    continue
                return (v + q["len"] if side == "end" else v), f"pin {n[:60]} 0x{v:08X} in own anchor gap"
        return None

    def neighbour_fixed(self, u, side):
        """4.4 T8 `neighbour-fixed`: the adjacent run in proto link order (main["prev"] for a start, main["next"] for
        an end) is another unit's main run whose facing edge is fixed in units.toml (edge class in EDGE_OK, not
        itself `neighbour-fixed`); that VA lies in our own anchor gap (no other unit's LIS anchor between). The seed's
        `neighbour` class with the neighbour's fixed edge in place of its LIS anchor. -> (VA, evidence) or (None, why)."""
        main = u["_main"]
        run = main["prev"] if side == "start" else main["next"]
        far = "end" if side == "start" else "start"
        if run is None:
            return None, f"no {'previous' if side == 'start' else 'next'} run in the section"
        nb = self.seed.get(run["module"])
        if nb is None or nb["index"] == u["index"]:
            return None, f"adjacent run of module {run['module']} has no unit"
        if nb.get("_main") is not run:
            return None, f"adjacent run of {_short(nb)} is not its main run"
        c = self.cur.get(nb["index"])
        if c is None or "text_start" not in c:
            return None, f"neighbour {_short(nb)} has no range"
        ek = c[f"edge_{far}"]
        v = c[f"text_{far}"]
        if ek not in EDGE_OK or ek == "neighbour-fixed":
            return None, f"neighbour {_short(nb)} {far} {ek}"
        lo, hi = self.anchor_gap(u, side)
        if lo is None or not (lo <= v <= hi):
            gap = f"0x{lo:08X}-0x{hi:08X}" if lo is not None else "none"
            return None, f"neighbour {_short(nb)} {far} {ek} 0x{v:08X} outside own anchor gap {gap}"
        return v, f"neighbour {_short(nb)} {far} {ek} 0x{v:08X} (units.toml) in own anchor gap 0x{lo:08X}-0x{hi:08X}"

    def _edge_proc(self, u, side):  # the main run's first (start) / last (end) proc, None when the run edge is no proc's
        main = u["_main"]
        q = main["procs"][-1 if side == "end" else 0]
        if side == "end" and q["off"] + q["len"] != main["end"] or side == "start" and q["off"] != main["start"]:
            return None
        return q

    def _entry(self, v):  # -> Ghidra function size when v is a Ghidra entry, else None
        k = bisect.bisect_left(self.gfa, v)
        return self.gf[k][1] if k < len(self.gfa) and self.gfa[k] == v else None

    def near_pin(self, u, side):
        """5.2 T2 `near-pin` (M27 form a): the near-identical edge proc's PDB public has a disasm-verified func pin in
        own anchor gap, its tag a byte route (NEAR_PIN_ROUTES) or its (VA, name) in pin_hand.txt (5.5 T4.c3, S8);
        size = the pin line's size field, else the Ghidra function size at the pin VA, else refuse
        (never the proto length). Edge = pin VA (start) / pin VA + size (end). -> (VA, evidence) or (None, why)."""
        q = self._edge_proc(u, side)
        if q is None:
            return None, f"run {side} is no proc {side}"
        r = self.byva.get(q["va"])
        if r is None or r["class"] != "near-identical":
            return None, f"edge proc class {r['class'] if r else 'none'}"
        lo, hi = self.anchor_gap(u, side)
        why = []
        for n in self.pubs.get(q["va"], ()):
            if n not in self.pin_st:
                continue
            v, st = self.pin_st[n]
            if st != "disasm-verified":  # D78: site-corr/unverified/boundary pins never fix an edge
                why.append(f"pin {n[:60]} 0x{v:08X} status {st}")
                continue
            tag = self.pin_tag.get(n)
            if (pin_rows.TAGS.get(("func", tag), (None, None))[1] not in NEAR_PIN_ROUTES
                    and (v, n) not in self.pin_hand):  # 5.5 T4.c3 (S8): a byte route, or listed in pin_hand.txt
                why.append(f"pin {n[:60]} 0x{v:08X} tag {tag} no byte route, not in pin_hand.txt")
                continue
            sz = self.pin_size.get(n)
            sz = self._entry(v) if sz is None else sz
            if sz is None:
                why.append(f"pin {n[:60]} 0x{v:08X} has no size field and is no Ghidra entry")
                continue
            if lo is None or not (lo <= v and v + sz <= hi):  # C0257: a folded pin elsewhere is no edge
                why.append(f"pin {n[:60]} 0x{v:08X}+0x{sz:X} outside own anchor gap")
                continue
            st = self.stranded(u, lo, v) if side == "start" else None  # 9.1 T11: start side only
            if st:
                return None, f"stranded {', '.join(st)} below pin {n[:60]} 0x{v:08X}"
            return (v + sz if side == "end" else v), \
                f"pin {n[:60]} 0x{v:08X}+0x{sz:X} (retail size) in own anchor gap 0x{lo:08X}-0x{hi:08X}"
        return None, "; ".join(why)

    def stranded(self, u, lo, v):
        """9.1 T11: Ghidra entries f in [w, v) (w = max(anchor-gap lo, text_end of the ranged units.toml unit below v))
        that are retail-only (no proto_map row's candidateVA / hits-1 targetVA, no func pin at f) and referenced from
        the unit's bytes [v, unit end): (a) the dword f in them (RegisterMe-style), or (b) f's body holds a dword D in
        the XBE section named .rdata or .data (by name, not the exec flag) from which up to 64 consecutive dword slots
        pointing into f's own section reach [v, unit end) (vtable). -> ['0x<f> (a|b)']."""
        below = [r["text_end"] for r in self.ranged if r["index"] != u["index"] and r["text_start"] < v]
        w = max([lo] + below[-1:])
        e = u["_range"][1]
        rb = self.im.rbytes(v, e - v) if e > v else None
        if rb is None:
            return []
        known = {int(r["candidateVA"], 16) for r in self.byva.values() if r.get("candidateVA")} | {
            int(r["targetVAs"][0], 16) for r in self.byva.values() if r.get("hits") == 1 and r.get("targetVAs")} | {
            va for va, _st in self.pin_st.values()}
        own = set(struct.unpack_from("<I", rb, o)[0] for o in range(len(rb) - 3))
        # the XBE exec flag (0x4) is set on .rdata too (flags 0x6): non-exec = .rdata/.data by name (pin_rows registerme)
        sec = lambda a: (s := self.im.rsec(a)) and s.get("name")
        out = []
        for k in range(bisect.bisect_left(self.gfa, w), bisect.bisect_left(self.gfa, v)):
            f, sz = self.gf[k]
            if f in known:
                continue
            if f in own:
                out.append(f"0x{f:08X} (a)")
                continue
            fb, fs = self.im.rbytes(f, sz) or b"", sec(f)
            for o in range(len(fb) - 3):
                d = struct.unpack_from("<I", fb, o)[0]
                if sec(d) not in (".rdata", ".data"):
                    continue
                for i in range(64):  # consecutive pointer slots into f's own code section
                    t = self.im.rbytes(d + 4 * i, 4)
                    t = struct.unpack_from("<I", t)[0] if t else None
                    if t is None or sec(t) != fs:
                        break
                    if v <= t < e:
                        out.append(f"0x{f:08X} (b)")
                        break
                if out and out[-1].startswith(f"0x{f:08X}"):
                    break
        return out

    def _claimed(self, x, own, q):  # another proto_map row's candidateVA / hits-1 targetVA at x, or another's pin
        for r in self.byva.values():
            if r is own:
                continue
            if (r["candidateVA"] and int(r["candidateVA"], 16) == x) or \
                    (r["hits"] == 1 and r["targetVAs"] and int(r["targetVAs"][0], 16) == x):
                p = int(r["protoVA"], 16)
                return f"{self.proc[p]['name'][:40] if p in self.proc else 'row'} proto 0x{p:08X} ({r['class']})"
        mine = set(self.pubs.get(q["va"], ()))
        for n, v in self.pins.items():
            if v == x and n not in mine:
                return f"pin {n[:60]}"
        return None

    def near_candidate(self, u, side):
        """5.2 T2 `near-candidate` (M27 form b): our near-identical edge proc's candidateVA cv is a Ghidra entry (size
        n); the adjacent run in proto link order is another unit's main run whose facing edge proc is near-identical
        with candidateVA cv2, and cv2 is the Ghidra entry next to cv (end: cv + n == cv2; start: cv2 + size == cv),
        no entry between; neither VA is claimed by another row or pin; both procs lie in their own unit's anchor gap.
        Never relies on masked-equal bytes. Edge = cv2 (end) / cv (start). -> (VA, evidence) or (None, verdict)."""
        q = self._edge_proc(u, side)
        if q is None:
            return None, f"run {side} is no proc {side}"
        r = self.byva.get(q["va"])
        if r is None or r["class"] != "near-identical" or not r["candidateVA"]:
            c = r["class"] if r else "none"
            return None, f"class {c}, candidateVA null: no form (b)" if c == "ambiguous" else f"edge proc class {c}"
        cv = int(r["candidateVA"], 16)
        n = self._entry(cv)
        if n is None:
            return None, f"no Ghidra entry at 0x{cv:08X}"
        main = u["_main"]
        run = main["next"] if side == "end" else main["prev"]
        far = "start" if side == "end" else "end"
        nb = self.seed.get(run["module"]) if run is not None else None
        if nb is None or nb["index"] == u["index"] or nb.get("_main") is not run:
            return None, "no near-identical neighbour edge (adjacent run is no other unit's main run)"
        q2 = self._edge_proc(nb, far)
        r2 = self.byva.get(q2["va"]) if q2 is not None else None
        if r2 is None or r2["class"] != "near-identical" or not r2["candidateVA"]:
            return None, f"no near-identical neighbour edge ({_short(nb)} {far}: " \
                         f"{r2['class'] if r2 else 'no proc edge'})"
        cv2 = int(r2["candidateVA"], 16)
        n2 = self._entry(cv2)
        nm2 = f"{_short(nb)} {q2['name'][:40]} 0x{cv2:08X}"
        if n2 is None:
            return None, f"not adjacent to {nm2} (neighbour candidate no Ghidra entry)"
        k = bisect.bisect_left(self.gfa, cv)
        k2 = bisect.bisect_left(self.gfa, cv2)
        gap, nxt = (cv2 - (cv + n), k2 == k + 1) if side == "end" else (cv - (cv2 + n2), k2 == k - 1)
        if gap != 0 or not nxt:
            return None, f"not adjacent to {nm2} (gap {gap})"
        for x, rr, qq in ((cv, r, q), (cv2, r2, q2)):
            c = self._claimed(x, rr, qq)
            if c is not None:
                return None, f"0x{x:08X} claimed by {c}"
        for uu, sd, a, sz in ((u, side, cv, n), (nb, far, cv2, n2)):
            lo, hi = self.anchor_gap(uu, sd)
            if lo is None or not (lo <= a and a + sz <= hi):
                gs = f"0x{lo:08X}-0x{hi:08X}" if lo is not None else "none"
                return None, f"0x{a:08X}+0x{sz:X} outside {_short(uu)} {sd} anchor gap {gs}"
        return (cv2 if side == "end" else cv), \
            f"candidate {q['name'][:40]} 0x{cv:08X}+0x{n:X} (Ghidra entry) next to {nm2}, no entry between, both in " \
            f"own anchor gaps"

    def m27_text(self, u, side, nn):  # 5.2 T5: the M27 search of a kept edge, one reason item (no "; " inside)
        if nn:
            return "M27 " + nn[len("near-edge "):].replace("; ", ", ")
        q = self._edge_proc(u, side)
        if q is None:
            return f"M27 {side}: run edge is no proc's, no form"
        r = self.byva.get(q["va"])
        return f"M27 {side}: {q['name'][:48]} proto 0x{q['va']:08X} " + \
            (f"class {r['class']}, not ambiguous or near-identical, no form" if r else "not in proto_map, no form")

    def near_note(self, u, side, why_a, why_b):  # kept edge: what form (a)/(b) would need; None unless amb./near-id.
        q = self._edge_proc(u, side)
        r = self.byva.get(q["va"]) if q is not None else None
        if r is None or r["class"] not in ("ambiguous", "near-identical"):
            return None
        cand = r["candidateVA"]
        pubs = self.pubs.get(q["va"], ())
        a = f"needs disasm-verified pin {(pubs[0] if pubs else q['name'])[:60]}" + \
            (f" at 0x{int(cand, 16):08X}" if cand else "")
        st = [f"pin {n[:60]} 0x{self.pin_st[n][0]:08X} status {self.pin_st[n][1]}" for n in pubs
              if n in self.pin_st and self.pin_st[n][1] != "disasm-verified"]
        if r["class"] == "near-identical":  # near_pin's refusals name present pins (status, size, gap)
            a += f"; present {why_a}" if why_a else ""
        else:
            a += "".join(f"; present {x}" for x in st)
        return f"near-edge {side}: {q['name'][:48]} proto 0x{q['va']:08X} class {r['class']} candidateVA " \
               f"{('0x%08X' % int(cand, 16)) if cand else 'null'}; form (a): {a}; form (b): {why_b}"

    def anchor_gap(self, u, side):  # retail gap after the unit's last LIS anchor (end) / before its first (start)
        own = [q for q in u["_main"]["procs"] if q["va"] in self.anchor]
        if not own:
            return None, None
        t, n = self.anchor[own[-1 if side == "end" else 0]["va"]]
        sec = next((s for s in self.xsecs if s["virtualAddr"] <= t < s["virtualAddr"] + s["virtualSize"]), None)
        if sec is None:
            return None, None
        slo, shi = sec["virtualAddr"], sec["virtualAddr"] + sec["virtualSize"]
        k = bisect.bisect_left(self.ancv, t)
        if side == "end":
            nx = self.ancr[k + 1][0] if k + 1 < len(self.ancr) else shi
            return t + n, min(nx, shi)
        pv = self.ancr[k - 1] if k > 0 else None
        return max(pv[0] + pv[1], slo) if pv else slo, t

    def chain_pv(self):  # retail VA -> (unit, proc) of every proc on a valid chain of any unit's unpinned edge
        if self._cpv is None:
            self._cpv = {}
            for u in self.seed.values():
                if not u.get("_main") or not u.get("_edges"):
                    continue
                for side, ek in zip(("start", "end"), u["_edges"]):
                    if ek not in EDGE_OK:
                        e, _k, out, _ev = self.chain(u, side)
                        for q, pv in out if e is not None else ():
                            self._cpv[pv] = (u, q)
        return self._cpv

    def explain(self, u, q, c, v):
        """Outside proc q of u, copy at v (class c). -> (None, evidence) explained, or (why, evidence)."""
        nm = f"{q['name'][:48]} proto 0x{q['va']:08X} -> 0x{v:08X}"
        if c != "identical":
            return "near-identical candidate, no single masked copy", nm
        lo, hi = self.bracket(v)
        ol = self.owner.get(lo[2]) if lo else None
        oh = self.owner.get(hi[2]) if hi else None
        if ol is not None and ol == oh and ol != u["index"] and v + q["len"] <= hi[0]:
            return None, f"{nm} moved into {_short(self.seed[ol])}"
        cp = self.chain_pv().get(v)
        if cp is not None and cp[0]["index"] != u["index"]:
            return None, f"{nm} chain proc of {_short(cp[0])}"
        if (u["index"], v) in self.explained:  # 5.2 T2: one exact (unit, VA) entry, EXPLAINED_VA
            return None, f"explained (exact VA): of {_short(u)}: {nm}: {self.explained[(u['index'], v)]}"
        f = lambda a, o: f"0x{a[0]:08X} {_short(self.seed[o]) if o is not None else 'no main run'}" if a else "-"
        ev = f"{nm}: single masked copy (proto_map hits 1), LIS bracket {f(lo, ol)} .. {f(hi, oh)}"
        ru = self.unit_at(v)
        ev += f", in {_short(ru)}" if ru else ", in no unit range"
        gb = self.ghidra_body(v)
        ev += f", inside Ghidra body 0x{gb:08X} (decoy hint)" if gb is not None else ""
        if (ol == u["index"]) != (oh == u["index"]):  # 5.2 T2 (O11): not D120 stray; start = lower bracket anchor
            why = f"copy bracketed by own anchor on {'start' if ol == u['index'] else 'end'} side"
        elif ol is not None and ol == oh != u["index"]:  # the moved test above failed: copy runs past hi
            why = f"copy bracketed by two anchors of {_short(self.seed[ol])}, overlapping its upper anchor"
        elif ru is None:
            why = "copy in a gap between unit ranges"
        elif ol is None or oh is None:
            why = "bracket anchor in no unit's main run"
        elif ol == oh == u["index"]:
            why = "copy bracketed by own anchors"
        else:
            why = "copy bracketed by anchors of two different units"
        return why, ev

    def decide_norange(self, u):
        """Class `no-range`: pin anchors = main-run procs whose PDB public has a disasm-verified pin, masked-equal.
        Edge = the pin when the edge proc is pinned, else _chain from the first (start) / last (end) pin anchor.
        Every fail folds into one kept tuple under the original item, so a rerun still classes the unit `no-range`."""
        main = u["_main0"]
        pl = main["procs"]
        item = "no range: no anchor in main run"
        k1 = [q for q in pl if (r := self.byva.get(q["va"])) is not None and r["class"] == "identical"
              and r["hits"] == 1]
        dl = Counter(int(self.byva[q["va"]]["targetVAs"][0], 16) - q["va"] for q in k1)
        sx = lambda x: f"{'-' if x < 0 else '+'}0x{abs(x):X}"  # delta = retail VA - proto VA
        kd = " ".join(f"delta {sx(x)} x{n}" for x, n in sorted(dl.items(), key=lambda t: (-t[1], t[0])))
        pins, bad = [], []
        for i, q in enumerate(pl):
            n = next((n for n in self.pubs.get(q["va"], ()) if n in self.pins), None)
            if n is None:
                continue
            v = self.pins[n]
            (pins if self.im.masked_equal(q["va"], v, q["len"]) else bad).append((i, q, v, n))
        searched = f"LIS anchors 0, disasm-verified pins of {len(pl)} main-run procs {len(pins) + len(bad)}, " \
                   f"identical hits-1 copies {len(k1)}" + (f" ({kd})" if kd else "")
        fails = []  # (evidence, why)
        deltas = sorted({v - q["va"] for _i, q, v, _n in pins})
        if bad:
            fails += [(f"pin {n[:40]} 0x{v:08X}", "pin not masked-equal") for _i, _q, v, n in bad]
        elif not pins:
            fails.append((None, "no pin anchor"))
        elif len(deltas) > 1:
            fails.append((None, "pins disagree on delta " + " ".join(sx(x) for x in deltas)))
        else:
            searched += f", pin delta {sx(deltas[0])}"
        edges, se, notes, outs = [], [], [], []
        if not fails:
            for side in ("start", "end"):
                i, q, v, n = pins[0] if side == "start" else pins[-1]
                at = q["off"] == main["start"] if side == "start" else q["off"] + q["len"] == main["end"]
                if (i == 0 if side == "start" else i == len(pl) - 1) and at:
                    x, kind, ev = (v if side == "start" else v + q["len"]), "pin", f"pin {n[:60]} 0x{v:08X}"
                else:
                    x, kind, _out, ev = self._chain(u, side, (i, v, f"pin {n[:40]}"))
                    if x is None:
                        fails.append((f"{side}: {ev}", "pin chain fails"))
                        continue
                edges.append(kind)
                se.append(x)
                notes.append(f"{side} {kind}: {ev}")
        rng = tuple(se) if len(se) == 2 else None
        if rng is not None:
            s, e = rng
            rs = f"range 0x{s:08X}-0x{e:08X}"
            if not (s < e and any(x["virtualAddr"] <= s and e <= x["virtualAddr"] + x["virtualSize"]
                                  for x in self.xsecs)):
                fails.append((rs, "range empty or spans retail sections"))
            for t, p in sorted(self.ident_t.items()):
                if s <= t < e and self.owner.get(p) != u["index"]:
                    o = self.owner.get(p)
                    fails.append((rs, f"covers 0x{t:08X} of {_short(self.seed[o]) if o is not None else 'no main run'}"))
            for r in self.ranged:
                if r["index"] != u["index"] and r["text_start"] < e and s < r["text_end"]:
                    fails.append((rs, f"overlaps {_short(r)}"))
            for q in pl:
                r = self.byva.get(q["va"])
                if r is None:
                    continue
                if r["class"] == "near-identical" and r["candidateVA"]:
                    v = int(r["candidateVA"], 16)
                elif r["class"] == "identical" and r["hits"] == 1:
                    v = int(r["targetVAs"][0], 16)
                else:
                    continue
                if not (s <= v < e):
                    why, ev = self.explain(u, q, r["class"], v)
                    outs.append((why, ev))
                    if why is not None:
                        fails.append((ev, f"inconsistent: {why}"))
            notes += [ev for why, ev in outs if why is None]
        kept = []
        if fails:
            ev = [x for x, _w in fails if x is not None]
            kept = [(item, " | ".join([searched] + list(dict.fromkeys(ev))),
                     " | ".join(dict.fromkeys(w for _x, w in fails)))]
        return {"release": not kept, "range": rng, "edges": tuple(edges), "kept": kept, "notes": notes, "outs": outs}

    def decide(self, u):
        """-> dict(release, range, edges, kept [(item, searched, why)], notes)."""
        if u["_range"] is None:
            return self.decide_norange(u)
        s, e = u["_range"]
        edges = list(u["_edges"])
        kept, notes = [], []
        for i, side in enumerate(("start", "end")):
            if edges[i] in EDGE_OK:
                continue
            item = f"edge {side} {edges[i]}"
            pn = self.edge_pin(u, side)
            av, aev = self.near_pin(u, side) if pn is None else (None, "")  # 5.2 T2 (M27 form a)
            if av is None and aev.startswith("stranded "):  # 9.1 T11: the strand guard's refusal stays visible
                notes.append(f"{side} near-pin refused: {aev}")
            if pn is not None:
                v, ev = pn
                edges[i] = "pin"
            elif av is not None:
                v, ev = av, aev
                edges[i] = "near-pin"
            else:
                v, kind, _out, ev = self.chain(u, side)
                if v is None:
                    bv, bev = self.near_candidate(u, side)  # 5.2 T2 (M27 form b)
                    nv, nev = self.neighbour_fixed(u, side) if bv is None else (None, "")  # 4.4 T8
                    if bv is not None:
                        v, kind, ev = bv, "near-candidate", f"{bev}; chain: {ev}"
                    elif nv is None:
                        nn = self.near_note(u, side, aev, bev)
                        notes += [nn] if nn else []
                        kept.append((item, f"{ev}; {nev}; {self.m27_text(u, side, nn)}",
                                     "no pin, chain fails, neighbour edge not fixed, no M27 form"))  # 5.2 T5
                        continue
                    else:
                        v, kind, ev = nv, "neighbour-fixed", f"{nev}; chain: {ev}"
                edges[i] = kind
            notes.append(f"{side} {edges[i]}: {ev}")
            if side == "start":
                s = v
            else:
                e = v
        if not kept:  # 9.3 T2.c1 (C0478): own small COMDATs by ??_7 slot just outside the edges
            s, e, sn = self.slot_extend(u, s, e)
            notes += sn
        rng = (s, e)
        if not kept:
            s0, e0 = u["_range"]
            for a, b in ((s, s0), (e0, e)):  # cookbook/C0603: newly covered bytes hold only own procs
                for t, p in self.ident_t.items():
                    if a <= t < b and self.owner.get(p) != u["index"]:
                        so = self.slot_owner(t, (u["index"], s, e))  # 9.3 T2.c1: ours by ??_7 slot, contiguous
                        if so is not None and so[0] == u["index"]:
                            continue
                        o = self.owner.get(p)
                        kept.append((f"range 0x{s:08X}-0x{e:08X}", f"widened part 0x{a:08X}-0x{b:08X}",
                                     f"covers 0x{t:08X} of {_short(self.seed[o]) if o is not None else 'no main run'}"))
            for r in self.ranged:
                if r["index"] != u["index"] and r["text_start"] < e and s < r["text_end"]:
                    kept.append((f"range 0x{s:08X}-0x{e:08X}", "units.toml ranges", f"overlaps {_short(r)}"))
        outs, unexpl = [], []
        if not kept or all(k[0].startswith("range ") for k in kept):
            for q in u["_main"]["procs"]:
                r = self.byva.get(q["va"])
                if r is None:
                    continue
                if r["class"] == "near-identical" and r["candidateVA"]:
                    v = int(r["candidateVA"], 16)
                elif r["class"] == "identical" and r["hits"] == 1 and q["va"] not in self.anchor:
                    v = int(r["targetVAs"][0], 16)
                else:
                    continue
                if not (s <= v < e):
                    so = self.slot_owner(v, (u["index"], s, e))  # 9.3 T2.c1: another unit's by ??_7 slot -> no stray
                    if so is not None and so[0] != u["index"]:
                        outs.append((None, f"slot-owned: of {_short(u)}: proto 0x{q['va']:08X} -> 0x{v:08X}: "
                                     f"{_short(self.seed[so[0]])} by "
                                     + ", ".join(f"{n} 0x{t:08X} slot {j}" for n, t, j in so[1])))
                        continue
                    why, ev = self.explain(u, q, r["class"], v)
                    outs.append((why, ev))
                    if why is not None:
                        unexpl.append((why, ev, v))
            notes += [ev for why, ev in outs if why is None]
            if not kept and unexpl and all(w in D120_WHY for w, _e, _v in unexpl):  # D120/D125: stray stays uncut
                notes += [f"stray (D125): of {_short(u)}: {ev}; reason: {w}; containing cut: {self.containing_cut(v)}"
                          for w, ev, v in unexpl]
                unexpl = []
            if unexpl:
                item = f"inconsistent: {len(outs)} procs outside range, {len(outs) - len(unexpl)} explained"
                kept.append((item, " | ".join(ev for _w, ev, _v in unexpl), " | ".join(w for w, _e, _v in unexpl)))
        elif u["_incons"]:
            kept.append((f"inconsistent: {u['_incons']} procs outside range", "not searched", "edges not fixed"))
        return {"release": not kept, "range": rng, "edges": tuple(edges), "kept": kept, "notes": notes, "outs": outs}


def _scopes(n):  # 9.3 T2.c1: classes a PDB module proc name is scoped in (`A::B::f` -> A, B)
    return n.split("::")[:-1]


def _reason(kept):
    return "; ".join(f"{i}; searched: {s}; fails: {w}" for i, s, w in kept)


def _edit_block(lines, u, dec):
    """Edit the unit's [[unit]] block in place (lines list). -> True if changed."""
    st = None
    for n, ln in enumerate(lines):
        if ln == "[[unit]]":
            st = n
        elif st is not None and ln == f"index = {u['index']}" and lines[n - 1] == f"name = {_tq(u['name'])}":
            break
    else:
        raise SystemExit(f"units_seed: block {_short(u)} not found")
    end = next((n for n in range(st + 1, len(lines)) if lines[n] == "[[unit]]"), len(lines))
    blk = lines[st:end]
    old = list(blk)

    def setk(k, val):
        i = next((i for i, x in enumerate(blk) if x.startswith(f"{k} = ")), None)
        if i is None:
            raise SystemExit(f"units_seed: {_short(u)} has no {k} line")
        blk[i] = f"{k} = {val}"
    ri = next((i for i, x in enumerate(blk) if x.startswith("delink_reason = ")), None)
    was = ri is not None and ri > 0 and blk[ri - 1].startswith("# was: delink_reason = ")
    if dec["release"] and not any(x.startswith("text_start = ") for x in blk):  # `no-range` release: add range lines
        ki = next((i for i, x in enumerate(blk) if x.startswith("kind = ")), None)
        rr = next((i for i, x in enumerate(blk) if x.startswith("range_reason = ")), None)
        if ki is None or rr is None:
            raise SystemExit(f"units_seed: {_short(u)} has no kind/range_reason line")
        blk[rr] = "# was: " + blk[rr]
        blk[ki + 1:ki + 1] = ["text_start = 0", "text_end = 0", "edge_start = 0", "edge_end = 0"]
        ri = next((i for i, x in enumerate(blk) if x.startswith("delink_reason = ")), None)
        was = ri is not None and ri > 0 and blk[ri - 1].startswith("# was: delink_reason = ")
    if dec["release"]:
        setk("text_start", _hx(dec["range"][0]))
        setk("text_end", _hx(dec["range"][1]))
        setk("edge_start", _tq(dec["edges"][0]))
        setk("edge_end", _tq(dec["edges"][1]))
        setk("delink", "true")
        if ri is not None:
            blk[ri] = "# was: " + blk[ri]  # 4.4 T6.1: the last reason is kept too (was: dropped when a `# was:` stood)
            ev = [f"# route: range {_hx(dec['range'][0])}-{_hx(dec['range'][1])} edges {'/'.join(dec['edges'])}"]
            ev += [f"# route: {n}" for n in dec["notes"]]
            if not any(x.startswith("# route: ") for x in blk):
                blk[ri + 1:ri + 1] = ev
        for n in dec["notes"]:  # 5.2 T2 (D125): stray record replaces the D120 line of its VA, also in cut blocks
            m = re.search(r" proto 0x[0-9A-F]{8} -> (0x[0-9A-F]{8}):", n)
            if not n.startswith(("stray (D125): ", "explained (exact VA): ", "slot-owned: ")) or m is None \
                    or f"# route: {n}" in blk:  # 9.3 T2.c1: a slot-owned note replaces its VA's stray line too
                continue
            at = next((i for i, x in enumerate(blk) if x.startswith(("# route: stray stays uncut (D120): ",
                                                                      "# route: stray (D125): ",
                                                                      "# route: slot-owned: "))
                       and f" -> {m.group(1)}:" in x), None)
            if at is None:
                at = max((i for i, x in enumerate(blk) if x.startswith("# route: ")), default=None)
                if at is None:
                    at = next(i for i, x in enumerate(blk) if x.startswith("delink = "))
                blk.insert(at + 1, f"# route: {n}")
            else:
                blk[at] = f"# route: {n}"
    else:
        new = f"delink_reason = {_tq(_reason(dec['kept']))}"
        if ri is None:
            raise SystemExit(f"units_seed: {_short(u)} kept but has no delink_reason line")
        if blk[ri] != new:
            blk.insert(ri, "# was: " + blk[ri])  # 4.4 T8: every superseded reason stays (was: only when none stood)
            blk[ri + 1] = new
    lines[st:end] = blk
    if dec["release"] and old[0] == "[[unit]]" and not any(x.startswith("text_start = ") for x in old):
        # `no-range` release: move the block into the ranged section (ranged by text_start first, as --write renders)
        del lines[st:st + len(blk)]
        to = None
        for n, ln in enumerate(lines):
            if ln == "[[unit]]":
                ts = next((x for x in lines[n + 1:n + 12] if x.startswith("text_start = ") or x == "[[unit]]"), None)
                if ts is None or ts == "[[unit]]" or int(ts.split(" = ")[1], 16) > dec["range"][0]:
                    to = n
                    break
        if to is None:
            raise SystemExit(f"units_seed: {_short(u)} no insertion point")
        lines[to:to] = blk
    return blk != old


def do_route(cfg_path, cls, apply, only=None):
    global ARGS_CFG
    ARGS_CFG = cfg_path
    d = load(cfg_path)
    pin = d["pin"]
    seed = {u["index"]: u for u in build_units(d, {})}
    utext = UNITS.read_text(encoding="utf-8")
    cur = tomllib.loads(utext)["unit"]
    curi = {u["index"]: u for u in cur}
    ci = ROUTE_CLASSES.index(cls)
    sel = []
    for u in seed.values():
        if u["kind"] != "game" or u["delink"]:
            continue
        cl = [item_class(x) for x in gate_items(u["delink_reason"])]
        hit = any(c in (1, 2, 3) for c in cl) if cls == "near-edge" else None not in cl and max(cl) == ci  # 5.2 T2
        if None not in cl and hit and (only is None or u["index"] == only):
            sel.append(u)
    sel.sort(key=lambda u: (u["_range"][0] if u["_range"] else 0, u["index"]))  # `no-range`: no seed range
    rt = Route(d, seed, cur)
    lines = utext.split("\n")
    before = sum(1 for u in sel if curi[u["index"]]["delink"] is True)
    rel, why_t, changed = [], Counter(), 0
    for u in sel:
        dec = rt.decide(u)
        c = curi[u["index"]]
        if dec["release"]:
            rel.append(u)
            same = c["delink"] is True and (c["text_start"], c["text_end"]) == dec["range"] \
                and (c["edge_start"], c["edge_end"]) == dec["edges"]
            print(f"RELEASE {_short(u)} 0x{dec['range'][0]:08X}-0x{dec['range'][1]:08X} {'/'.join(dec['edges'])}"
                  f"{' (units.toml already)' if same else ''}")
        else:
            for _i, _s, w in dec["kept"]:
                for x in w.split(" | "):
                    why_t[x] += 1
            stale = c.get("delink_reason") != _reason(dec["kept"])  # 9.2.1 T7 (C0570): as RELEASE's `(units.toml already)`
            print(f"KEEP {_short(u)}: {_reason(dec['kept'])}{' (reason text changes with --apply)' if stale else ''}")
        for n in dec["notes"]:
            print(f"  {n}")
        if apply:
            changed += _edit_block(lines, u, dec)
    print(f"class {cls}: {len(sel)} units; delink=true before {before}, route releases {len(rel)}, keeps "
          f"{len(sel) - len(rel)}")
    print("kept by why: " + _tally(why_t))
    if not apply:
        return 0
    new = "\n".join(lines)
    fails = check_text(new, SYMBOLS.read_text(encoding="utf-8"), pin)
    if fails:
        for f in fails[:40]:
            print(f"FAIL {f}")
        print("units_seed: route result fails --check; units.toml not written")
        return 1
    if new != utext:
        with open(UNITS, "w", encoding="utf-8", newline="\n") as f:
            f.write(new)
    print(f"{UNITS.relative_to(REPO).as_posix()}: {changed} unit blocks changed")
    return 0


ARGS_CFG = None


def main(argv):
    ap = argparse.ArgumentParser(prog="units_seed.py", description=__doc__,  # 9.2.1 T7: H (was the first line)
                                 formatter_class=lambda prog: argparse.RawDescriptionHelpFormatter(prog, width=120))
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--write", action="store_true", help="seed both files, then check them")
    g.add_argument("--check", action="store_true", help="validate both files")
    g.add_argument("--route", action="store_true", help="T1 unit-edge route over one class (dry run unless --apply)")
    g.add_argument("--controls", action="store_true", help="run the route's teeth controls in memory (5.2 T2)")
    ap.add_argument("--class", dest="cls", choices=ROUTE_CLASSES, metavar="C",
                    help="route class (with --route): " + ", ".join(ROUTE_CLASSES))
    ap.add_argument("--apply", action="store_true", help="--route: edit units.toml per unit block")
    ap.add_argument("--unit", type=int, help="--route: only the unit with this index (4.4 T6.1)")
    ap.add_argument("--force", action="store_true", help="--write over hand or --route --apply edits, discarding them "
                                                         "(re-seed from config; only on a ruling)")
    ap.add_argument("--config", help="config path (default config/local_paths.json)")
    args = ap.parse_args(argv)
    if args.route:
        if not args.cls:
            _refuse("--route needs --class")
        return do_route(args.config, args.cls, args.apply, args.unit)
    if args.controls:
        import units_seed_controls  # 6.3 T6: the controls live there
        return units_seed_controls.do_controls(args.config)
    if args.write:
        return do_write(args.config, args.force)
    pin = coff_info.pinned_sha()
    if not pin:
        _refuse("no retail_xbe pin in config/check.retail_xbe.sha")
    return do_check(pin)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
