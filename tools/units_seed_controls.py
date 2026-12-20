#!/usr/bin/env python3
"""units_seed.py --controls: the unit-edge route's teeth controls (5.2 T2), run in memory on one Route.
Moved from units_seed.py (6.3 T6); units_seed's main dispatches --controls here. Never writes a file."""
import sys

if __name__ == "__main__":  # 9.2.1 T7: run as a script it used to exit 0 silently, read as a pass
    print("not a CLI: PY tools/units_seed.py --controls")
    sys.exit(2)

import bisect  # noqa: E402
import copy  # noqa: E402
import tomllib  # noqa: E402
from pathlib import Path  # noqa: E402

sys.path.insert(0, str(Path(__file__).resolve().parent))
import pin_rows  # noqa: E402  (TAGS for near-pin-tag)
import units_seed  # noqa: E402


def _no_slots(rt):  # 9.3 T2.c1: a Route copy without ??_7 slot owners (Whammy's 0x001338E4 is its own by slot 5 of
    r2 = copy.copy(rt)  # five WhammyResult*Main tables, so the slot guard would fix the start before O11/exact-VA run)
    r2.vt_pins, r2._slots = {}, None
    return r2


def _ctl_o11_own(rt, seed):  # real data: Whammy#460's stray copy sits under its own start anchor -> KEEP
    r2 = _no_slots(rt)
    r2.explained = {}  # without its exact-VA entry (the ruling on the question) the O11 label must keep it
    dec = r2.decide(seed[460])
    return not dec["release"] and any("copy bracketed by own anchor on " in w for _i, _s, w in dec["kept"])


def _ctl_o11_same(rt, seed):  # HouseOfMirrors#260 stray 0x000A6021 with both bracket anchors given to one other unit
    u, v = seed[260], 0x000A6021
    lo, hi = rt.bracket(v)
    q = next(q for q in u["_main"]["procs"] if (r := rt.byva.get(q["va"])) is not None
             and r["class"] == "identical" and r["hits"] == 1 and int(r["targetVAs"][0], 16) == v)
    r2 = copy.copy(rt)
    r2.owner = dict(rt.owner)
    o = rt.owner[lo[2]]
    assert o != u["index"]
    r2.owner[hi[2]] = o
    u2 = dict(u, _main=dict(u["_main"]))
    u2["_main"]["procs"] = [dict(x, len=hi[0] - v + 1) if x["va"] == q["va"] else x for x in u["_main"]["procs"]]
    dec = r2.decide(u2)
    return not dec["release"] and any("overlapping its upper anchor" in w for _i, _s, w in dec["kept"])


def _ctl_d125_cut(rt, seed):  # HouseOfMirrors#260: one stray inside bakeryMain's cut range, one in a gap
    notes = rt.decide(seed[260])["notes"]
    a = [n for n in notes if n.startswith("stray (D125): ") and "-> 0x00070263:" in n]
    b = [n for n in notes if n.startswith("stray (D125): ") and "-> 0x000A6021:" in n]
    return len(a) == 1 and a[0].endswith("; containing cut: bakeryMain.obj#309") and len(b) == 1 \
        and b[0].endswith("; containing cut: none")


# 5.2 T5.c2: the pair as uncut before 5.2 T3 (949745aa9 units.toml); T3's cut makes BasicDoor's start `near-candidate`,
# so neighbour_fixed would fix LevelLoader's end and the form (b) checks never run
NEAR_PAIR_UNCUT = {442: {"text_end": 0x001077C2, "edge_end": "unpinned-near-identical", "delink": False},
                   422: {"text_start": 0x0010790D, "edge_start": "unpinned-near-identical", "delink": False}}


def _near_pair(rt, seed, ours=None, theirs=None, extra=None):
    """5.2 T2: LevelLoader#442 end / BasicDoor#422 start (real adjacent near-identical candidates); a Route copy whose
    units.toml state has the pair uncut (NEAR_PAIR_UNCUT, in memory), whose byva rows get candidateVA ours / theirs
    (fn(cv, cv2) -> int) and extra rows. -> (route copy, unit, cv, cv2)."""
    u, nb = seed[442], seed[422]
    q, q2 = rt._edge_proc(u, "end"), rt._edge_proc(nb, "start")
    cv, cv2 = int(rt.byva[q["va"]]["candidateVA"], 16), int(rt.byva[q2["va"]]["candidateVA"], 16)
    r2 = copy.copy(rt)
    r2.cur = {**rt.cur, **{i: {**rt.cur[i], **v} for i, v in NEAR_PAIR_UNCUT.items()}}
    r2.ranged = sorted((c for c in r2.cur.values() if "text_start" in c), key=lambda c: c["text_start"])
    r2.rstarts = [c["text_start"] for c in r2.ranged]
    r2.byva = dict(rt.byva)
    for pq, f in ((q, ours), (q2, theirs)):
        if f is not None:
            r2.byva[pq["va"]] = dict(rt.byva[pq["va"]], candidateVA=f"0x{f(cv, cv2):08X}")
    for k, row in (extra or {}).items():
        r2.byva[k] = row
    return r2, u, cv, cv2


def _ctl_near_positive(rt, seed):  # the real pair releases LevelLoader#442 with `near-candidate` on its end
    r2, u, _cv, _c2 = _near_pair(rt, seed)  # the same uncut fixture as the three KEEP controls (5.2 T5.c2)
    dec = r2.decide(u)
    return dec["release"] and dec["edges"][1] == "near-candidate"


def _near_kept(dec, verdict):  # end edge not fixed by form (b); its near-edge note carries the verdict
    return dec["edges"][1] != "near-candidate" and any(n.startswith("near-edge end: ") and f"form (b): {verdict}" in n
                                                      for n in dec["notes"])


def _ctl_near_noentry(rt, seed):  # our candidateVA moved 1 byte off the Ghidra entry -> KEEP, no Ghidra entry
    r2, u, cv, _c2 = _near_pair(rt, seed, ours=lambda a, b: a + 1)
    assert rt._entry(cv + 1) is None
    return _near_kept(r2.decide(u), "no Ghidra entry at ")


def _ctl_near_notadj(rt, seed):  # BasicDoor's candidateVA = the Ghidra entry after the real one -> KEEP, not adjacent
    nx = lambda a, b: rt.gfa[bisect.bisect_left(rt.gfa, b) + 1]
    r2, u, _cv, _c2 = _near_pair(rt, seed, theirs=nx)
    return _near_kept(r2.decide(u), "not adjacent to ")


def _ctl_near_claimed(rt, seed):  # a planted extra proto_map row claims our candidateVA -> KEEP, claimed by
    q = rt._edge_proc(seed[442], "end")
    row = dict(rt.byva[q["va"]], protoVA="0x00000001")
    r2, u, _cv, _c2 = _near_pair(rt, seed, extra={1: row})
    dec = r2.decide(u)
    return _near_kept(dec, "0x") and any("claimed by row proto 0x00000001" in n for n in dec["notes"])


def _ctl_near_pin_status(rt, seed):  # site-corr pin at ShrimpSub#210's start candidate (retail size) never fixes
    u = seed[210]
    q = rt._edge_proc(u, "start")
    cv = int(rt.byva[q["va"]]["candidateVA"], 16)
    lo, hi = rt.anchor_gap(u, "start")
    if lo is None or not (lo <= cv and cv + q["len"] <= hi):
        return False
    n = rt.pubs[q["va"]][0]
    r2 = copy.copy(rt)
    r2.pin_st, r2.pin_size = {**rt.pin_st, n: (cv, "site-corr")}, {**rt.pin_size, n: q["len"]}
    dec = r2.decide(u)
    return not dec["release"] and dec["edges"][0] != "near-pin" and any(
        x.startswith("near-edge start: ") and "status site-corr" in x for x in dec["notes"])


def _ctl_near_pin_tag(rt, seed):  # 5.5 T4.c3 (S8): a disasm-verified pin tagged hand route, not in pin_hand.txt
    u = seed[210]  # ShrimpSub#210's start candidate, as near-pin-status, the pin disasm-verified `+proto-map` (hand)
    q = rt._edge_proc(u, "start")
    cv = int(rt.byva[q["va"]]["candidateVA"], 16)
    n = rt.pubs[q["va"]][0]
    tag = "proto-pdb:default.pdb+proto-map"
    assert pin_rows.TAGS[("func", tag)][1] == "hand"
    r2 = copy.copy(rt)
    r2.pin_st, r2.pin_size = {**rt.pin_st, n: (cv, "disasm-verified")}, {**rt.pin_size, n: q["len"]}
    r2.pin_tag = {**getattr(rt, "pin_tag", {}), n: tag}
    dec = r2.decide(u)
    print(f"near-pin-tag: ShrimpSub#210 start pin {n[:60]} 0x{cv:08X} {tag}: release {dec['release']} "
          f"edge {dec['edges'][0]}")
    return not dec["release"] and dec["edges"][0] != "near-pin" and any(
        x.startswith("near-edge start: ") and "no byte route" in x for x in dec["notes"])


def _ctl_near_pin_strand(rt, seed):  # 9.1 T11: bakeryMain#309's near-pin start 0x6FEC3 strands retail-only InFlour
    dec = rt.decide(seed[309])  # ctor/creationFunc that its own RegisterMe/vtable reference -> neighbour-fixed 0x6FE84
    print(f"near-pin-strand: bakeryMain#309 start 0x{dec['range'][0]:08X} edge {dec['edges'][0]}")
    return dec["range"][0] == 0x0006FE84 and dec["edges"][0] != "near-pin" and any(
        n.startswith("start near-pin refused: stranded ") for n in dec["notes"])


def _ctl_near_pin_strand_pos(rt, seed):  # 9.1 T11: VinceWalkIn#496 strands nothing -> keeps its near-pin start
    dec = rt.decide(seed[496])
    return dec["range"][0] == 0x001365DB and dec["edges"][0] == "near-pin"


def _ctl_explained_exact(rt, seed):  # Whammy#460 releases only through its exact entry; same shape elsewhere stops
    u, rt = seed[460], _no_slots(rt)  # 9.3 T2.c1: was the shared Route (slot guard off, see _no_slots)
    dec = rt.decide(u)
    ok = dec["release"] and any(n.startswith("explained (exact VA): of Whammy.obj#460: ") and "-> 0x001338E4:" in n
                                for n in dec["notes"])
    for key in ((460, 0x001338E5), (505, 0x001338E4)):  # one byte off; another unit at the same VA
        r2 = copy.copy(rt)
        r2.explained = {key: units_seed.EXPLAINED_VA[(460, 0x001338E4)]}
        d2 = r2.decide(u)
        ok = ok and not d2["release"] and any("own anchor on " in w for _i, _s, w in d2["kept"])
    return ok


SLOT_PLANT = {"??_7DollGivesMissionCutscene@@6B@": 0x001E44B0,  # 9.3 T2.c1: pin_pass_9.2.2.md 7.1, slot 25 each
              "??_7DollThanksVinceCutscene@@6B@": 0x001E4528}


def _slot_route(rt, cls_units=None):  # a Route copy with SLOT_PLANT added to its ??_7 pins (and class units replaced)
    r2 = copy.copy(rt)
    r2.vt_pins = {**getattr(rt, "vt_pins", {}), **SLOT_PLANT}
    r2.cls_units = {**getattr(rt, "cls_units", {}), **(cls_units or {})}
    r2._slots = None
    return r2


def _stray(dec, v):
    return any(n.startswith("stray (D125): ") and f"-> 0x{v:08X}:" in n for n in dec["notes"])


def _ctl_slot_pos(rt, seed):  # 9.3 T2.c1: CaptainsRoomCutscenes#344 owns 0x00091448/0x00091456 by its classes' slot 25
    r2 = _slot_route(rt)
    d344, d301 = r2.decide(seed[344]), r2.decide(seed[301])
    print(f"slot-owner-positive: #344 start 0x{d344['range'][0]:08X} release {d344['release']}; "
          f"#301 stray 0x00091448 {_stray(d301, 0x00091448)}")
    return d344["release"] and d344["range"][0] == 0x00091448 and not _stray(d301, 0x00091448)


def _ctl_slot_noncontig(rt, seed):  # 9.3 T2.c1: the planted classes' unit is #301 (not adjacent): its stray stands
    r2 = _slot_route(rt, {"DollGivesMissionCutscene": {301}, "DollThanksVinceCutscene": {301}})
    so = getattr(r2, "slot_owners", None)
    seen = so is not None and any(301 in x[3] for x in so().get(0x00091448, ()))
    d344, d301 = r2.decide(seed[344]), r2.decide(seed[301])
    print(f"slot-owner-noncontig: owner #301 seen {seen}; #344 start 0x{d344['range'][0]:08X}; "
          f"#301 stray 0x00091448 {_stray(d301, 0x00091448)}")
    return seen and d344["range"][0] == 0x00091464 and _stray(d301, 0x00091448)


def _ctl_slot_bytes(rt, seed):  # 9.3 T2.1.c1: real BoltroidBattle#340 end 0x00095DE8 is ??_7TrainSwitchA/B/CMain slot 2,
    dec = rt.decide(seed[340])  # its proto proc 0x0048086C (class absent) not masked-equal there -> no owner, end stays
    own = rt.slot_owners().get(0x00095DE8, ())
    print(f"slot-owner-bytes: 0x00095DE8 owners {len(own)}; #340 end 0x{dec['range'][1]:08X}")
    return not own and dec["range"][1] == 0x00095DE8 and not any(
        n.startswith("end slot-owned: 0x00095DE8") for n in dec["notes"])


def _ctl_slot_module(rt, seed):  # 9.3 T2.1.c1: CaptainsRoom#343 planted as a Doll class unit; not in the procs' module
    r2 = _slot_route(rt, {"DollGivesMissionCutscene": {343, 344}, "DollThanksVinceCutscene": {343, 344}})
    seen = any(343 in x[3] for v in (0x00091448, 0x00091456) for x in r2.slot_owners().get(v, ()))
    d344 = r2.decide(seed[344])  # lists (CaptainsRoomCutscenes.obj is) -> #343 never an owner, #344 still extends
    print(f"slot-owner-module: #343 seen {seen}; #344 start 0x{d344['range'][0]:08X}")
    return not seen and d344["range"][0] == 0x00091448


def _ctl_slot_end(rt, seed):  # 9.3 T2.1.c1: #344 planted to end at 0x00091448: extends over both slot-25 procs; its twin
    r2 = _slot_route(rt)  # (proc 0x004620C1's row without CaptainsRoomCutscenes.obj in `modules`) stays at 0x00091448
    _s, e, notes = r2.slot_extend(seed[344], 0x00091400, 0x00091448)
    r3 = _slot_route(rt)
    row = rt.byva[0x004620C1]
    r3.byva = {**rt.byva, 0x004620C1: dict(row, modules=[m for m in row["modules"]
                                                         if not m.endswith("\\CaptainsRoomCutscenes.obj")])}
    _s3, e3, notes3 = r3.slot_extend(seed[344], 0x00091400, 0x00091448)
    print(f"slot-owner-end: positive end 0x{e:08X} ({len(notes)} notes); twin end 0x{e3:08X} ({len(notes3)} notes)")
    return e == 0x00091464 and len(notes) == 2 and all(n.startswith("end slot-owned: ") for n in notes) \
        and e3 == 0x00091448 and not notes3


def _ctl_slot_other_range(rt, seed):  # 9.3 T2.1.c1: BusyButler#336's units.toml end planted over 0x00091448-0x00091464
    r2 = _slot_route(rt)  # (#344 back at 0x00091464): #344's start never extends into #336's range
    r2.cur = {**rt.cur, 336: {**rt.cur[336], "text_end": 0x00091464}, 344: {**rt.cur[344], "text_start": 0x00091464}}
    r2.ranged = sorted((c for c in r2.cur.values() if "text_start" in c), key=lambda c: c["text_start"])
    r2.rstarts = [c["text_start"] for c in r2.ranged]
    d344 = r2.decide(seed[344])
    print(f"slot-owner-other-range: #344 start 0x{d344['range'][0]:08X}")
    return d344["range"][0] == 0x00091464 and not any(n.startswith("start slot-owned: ") for n in d344["notes"])


CONTROLS = [("o11-own-anchor", _ctl_o11_own), ("o11-same-other", _ctl_o11_same), ("explained-va-exact", _ctl_explained_exact),
            ("d125-containing-cut", _ctl_d125_cut),  # (name, fn(route, seed) -> True iff the expected failure shows)
            ("near-pin-status", _ctl_near_pin_status), ("near-pin-tag", _ctl_near_pin_tag),  # 5.5 T4.c3 (S8)
            ("near-pin-strand", _ctl_near_pin_strand),  # 9.1 T11
            ("near-pin-strand-positive", _ctl_near_pin_strand_pos),  # 9.1 T11; positive: True iff near-pin kept
            ("near-cand-noentry", _ctl_near_noentry),
            ("near-cand-notadjacent", _ctl_near_notadj), ("near-cand-claimed", _ctl_near_claimed),
            ("near-cand-positive", _ctl_near_positive),  # 5.2 T2 (M27); positive: True iff it releases
            ("slot-owner-positive", _ctl_slot_pos), ("slot-owner-noncontig", _ctl_slot_noncontig),  # 9.3 T2.c1
            ("slot-owner-bytes", _ctl_slot_bytes), ("slot-owner-module", _ctl_slot_module),  # 9.3 T2.1.c1
            ("slot-owner-end", _ctl_slot_end), ("slot-owner-other-range", _ctl_slot_other_range)]  # 9.3 T2.1.c1


def do_controls(cfg_path):
    """Run CONTROLS on one Route over in-memory copies; never writes a file. -> 0 iff every control fails as expected."""
    units_seed.ARGS_CFG = cfg_path  # Route.__init__ reads it
    d = units_seed.load(cfg_path)
    seed = {u["index"]: u for u in units_seed.build_units(d, {})}
    cur = tomllib.loads(units_seed.UNITS.read_text(encoding="utf-8"))["unit"]
    rt = units_seed.Route(d, seed, cur)
    rt.chain_pv()  # shared cache before any copy
    k = 0
    for name, fn in CONTROLS:
        ok = fn(rt, seed)
        k += ok
        print(f"{name}: {'failed as expected' if ok else 'DID NOT FAIL as expected'}")
    print(f"controls: {k} failed as expected of {len(CONTROLS)}")
    return 0 if k == len(CONTROLS) else 1
