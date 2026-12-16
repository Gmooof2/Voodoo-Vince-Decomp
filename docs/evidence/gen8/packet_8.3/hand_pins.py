"""8.3 T2.c3 (ruling packet; read-only, nothing applied, R1145): the census's 22 hand-pin keys
(docs/evidence/gen8/census_8.2_keys.md: 15 `note/callee-unnamed`, 2 `boundary-func`, 5 cut-symbol keys) and two
unnamed FUN_ targets of ?Message@GateMoleMain (0x0011FFDC, 0x0005FD07): per target the VA that needs a name, its size,
the evidence for a name, and either a proposed hand pin or why no name has evidence (D78).

Evidence, each re-derived here from the prototype PDB/EXE and the retail image (pin_rows.state(); 7.4 helpers
docs/evidence/gen7/naming_7.4/slots.py Look/triple/func_route and t16_pins.py check_k13/descend/tok_nd):
  named      an accepted fail-free name already at the VA (symbols.txt or a symbols_pin row of ACCEPTED_STATUS).
  slot       D140 (i)-(iv) (slots.triple) on the class's ??_7 table, plus C0387's callee-pop and better-fit
             hold-checks and the size rule of 7.4 T16 (t16_pins.check_k13).
  call       caller correspondence: the retail caller's direct calls in order against its prototype counterpart's;
             every retail call that already has an accepted name must name the proto public at that position;
             the unnamed retail target then takes the proto public at its position (one public there).
  fold       the proto slot target carries several publics (D140: a prototype fold stays held; K16 Hold).
  retail-only, no-public, merged: no proto public to name the VA (D78), or a pin cannot reach the cut.
Replant (C0095 scratch-copy check, C0511 pair): every proposed line together on scratch copies of
config/retail/symbols_pin.txt, config/pin_hand.txt and docs/evidence/compiler_pin.md under .run/8.3/t2/c3/
(a boundary_ row at the VA replaced in place, C0426; other rows appended under one comment; one new
`### Hand pins (8.3 T10)` section): pin_rows State.replant over the copies (hand_path, evid repointed) -> per line
admitted or refused (the row's fails plus new FAIL lines naming it); candidates.compute() with SYMS_PIN = the copy ->
each carrier row's pass before/after; the census keys each carrier still needs. Copies are deleted.
Usage: hand_pins.py [--write]. Without --write the generated text must equal hand_pins.md (exit 1 on a difference);
--write writes it. Exit 0 green; 1 hand_pins.md differs; 2 an evidence assertion failed (the message names it).
Prints names, VAs and counts only (D46).
"""
import argparse
import copy
import importlib.util
import re
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[3]
N74 = REPO / "docs" / "evidence" / "gen7" / "naming_7.4"
sys.path.insert(0, str(REPO / "tools"))
sys.path.insert(0, str(N74))
OUT = HERE / "hand_pins.md"
SCR = REPO / ".run" / "8.3" / "t2" / "c3"
HEADING = "### Hand pins (8.3 T10)"
HTAG = "proto-pdb-public+retail-disasm"
WANT_KEYS = 22


def load74(name):
    sp = importlib.util.spec_from_file_location(name, N74 / f"{name}.py")
    m = importlib.util.module_from_spec(sp)
    sp.loader.exec_module(m)
    return m


def hx(v):
    return f"0x{v:08X}" if v is not None else "-"


def die(msg):
    print(f"REFUSED {msg}")
    sys.exit(2)


# -- the targets. kind: named (callee VAs already named) | nopub | propose | fold | retail-only | merged | inherited
EH = {"0x001008B5": 0x0015323A, "0x0010094A": 0x00153244, "0x001009D2": 0x0015324E, "0x00100AE2": 0x00153262,
      "0x0010239A": 0x0015326C, "0x00103663": 0x00153294, "0x001036CD": 0x0015329E, "0x00103D55": 0x001532A8,
      "0x00103FC8": 0x001532B2}
MSG = "UAEXPAVSwampScript@@HPAX@Z"
ENTRIES = [
    dict(key=("va", 0x00071473), kind="fold", va=0x00071473, classes=[("VincePlayHorn", 0x18), ("VinceSwitch", 0x18)],
         why="proto slot target is a 2-public fold; D140 keeps a prototype fold held; 7.4 K16 Hold (developer "
             "2026-12-12) for this VA; 7.4 slots.md: fold-alias refused route-fold:callee-bytes-differ"),
    dict(key=("va", 0x0007BAF2), kind="propose", va=0x0007BAF2, name="?TestActivate@ScaleMain@@UBE_NXZ", ev="slot",
         cls="ScaleMain", off=0x04,
         wrong="slot 1 holding a retail-only replacement rather than the prototype's TestActivate; unlikely with 1 "
               "differing instruction in 14 and equal slot counts. Caught only by the gate's bytes once TestActivate "
               "is matched under its name (D123)"),
    dict(key=("va", 0x00107FBF), kind="inherited"),
    dict(key=("va", 0x001EF888), kind="inherited"),
    dict(key=("note", "0x000BD419"), kind="named", vas=[0x0001785A],
         extra="the note's second clause (dead cmp, no PDB inline) is not a name"),
    dict(key=("note", "0x000D9E55"), kind="named", vas=[0x0014A4D9]),
    dict(key=("note", "0x000E27C0"), kind="nopub", vas=[0x000E1053], data=0x0021EE68, caller=0x000E1053),
    dict(key=("note", "0x000F4CF0"), kind="named", vas=[0x00018696],
         want="??1?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@QAE@XZ"),
] + [dict(key=("note", k), kind="named", vas=[v] + ([0x00100BDC] if k == "0x00103141" else []))
     for k, v in sorted(EH.items()) if k < "0x00103141"] + [
    dict(key=("note", "0x00103141"), kind="named", vas=[0x0015328A, 0x00100BDC]),
] + [dict(key=("note", k), kind="named", vas=[v]) for k, v in sorted(EH.items()) if k > "0x00103141"] + [
    dict(key=("note", "0x00105D47"), kind="propose", va=0x001030F8, ev="call", caller=0x00105D47,
         pcaller="??0LevelLoader@@AAE@XZ",
         name="?_Buy@?$vector@USlot@LevelLoader@@V?$allocator@USlot@LevelLoader@@@std@@@std@@IAE_NI@Z",
         fold_other="?_Buy@?$vector@UMapInfo@TrolleyScreen@@V?$allocator@UMapInfo@TrolleyScreen@@@std@@@std@@IAE_NI@Z",
         wrong="the proto callee is a 2-public fold (Slot / TrolleyScreen MapInfo); the Slot public is chosen by the "
               "caller's own class, not by bytes. Wrong if retail LevelLoader called a MapInfo instance, which its "
               "types exclude; the proto fold body is masked-equal to retail 0x0012DFEB (unnamed), the likely "
               "MapInfo copy. Caught by: the LevelLoader unit's relink and the gate's bytes once _Buy is matched"),
    dict(key=("bucket", "cut-extent"), kind="bucket", rows=[
        dict(row=0x000759DC, kind="propose", va=0x00075A65, ev="slot", cls="TrainingFrogBMain", off=0x34,
             name=f"?Message@TrainingFrogBMain@@{MSG}",
             wrong="large body change (94 differing instructions, proto 110, retail 159) named by slot position only; "
                   "the extent crosses Ghidra entry FUN_00075a78 (a split of this body: reached only from it). "
                   "Wrong if the slot body were a retail-only function; a re-cut's check-cut and the row's match "
                   "would show a mis-sized symbol"),
        dict(row=0x000AAB96, kind="retail-only", va=0x000AAC14, refby=0x000AAD8E),
        dict(row=0x0001AF4C, kind="fold", va=0x0001B125, classes=[(c, 0x64) for c in (
            "GatekeeperNoOpenCutscene", "JimmyChallengeCutscene", "KosmoAppearsTumblerCutscene",
            "ReggiePrimoDieCutscene", "VinceBeatsDinoCutscene")],
             why="proto target is a 5-public fold; body equal but 14 bytes (a weak identity under 16 bytes; the "
                 "fold-alias route refuses it callee-short, as 7.4 slots.md did 0x00051F8C); the 5 tables are site-corr, so D140 (i) fails too; D140 keeps a "
                 "prototype fold held"),
        dict(row=0x000E34AC, kind="propose", va=0x000E383B, ev="slot", cls="HealthUIMain", off=0x34,
             name=f"?Message@HealthUIMain@@{MSG}",
             wrong="slot position plus 2 differing instructions in 233; wrong only if retail moved another body into "
                   "this slot; caught by the gate's bytes when Message is matched"),
    ]),
    dict(key=("bucket", "cut-nosym"), kind="bucket", rows=[
        dict(row=0x000E1418, kind="merged", va=0x000E1418, name="??1PropellerMain@@UAE@XZ")]),
    dict(key=("bucket", "cut-wall-attempted"), kind="bucket", rows=[
        dict(row=0x0002C027, kind="propose", va=0x0002C057, ev="slot", cls="DockSubMain", off=0x14,
             name="?TimerEvent@DockSubMain@@UAEXI@Z",
             wrong="slot position plus 1 differing instruction in 18; size by descent (pin_size refuses "
                   "unreached-bytes): a wrong end would show as a check-cut extent fail after the re-cut")]),
    dict(key=("fun", 0x0011FFDC), kind="propose", va=0x0011FFDC, ev="slot+call", cls="MondoMoleMain", off=0x34,
         caller=0x0005FD88, pcaller=f"?Message@GateMoleMain@@{MSG}", name=f"?Message@MondoMoleMain@@{MSG}",
         wrong="the caller ?Message@GateMoleMain is itself a hand pin (8.2 T8); the slot evidence stands alone "
               "((i)-(iv) hold, 2 differing instructions in 239). Caught by the gate's bytes when matched"),
    dict(key=("fun", 0x0005FD07), kind="propose", va=0x0005FD07, ev="call", caller=0x0005FD88,
         pcaller=f"?Message@GateMoleMain@@{MSG}", name="?QueuePopup@PopupManager@@QAEXPAVCritterMain@@@Z",
         wrong="rests on call order in a caller whose body differs (23 instructions) and is a hand pin; supported by "
               "equal length 0x81, 2 differing instructions in 46 and the same callee sequence; the other "
               "PopupManager members are pinned nearby. Caught by the gate's bytes when QueuePopup is matched"),
]


class P:
    def __init__(self):
        import candidates
        import naming_levers as nl
        import pin_rows
        self.nl, self.cand, self.pr = nl, candidates, pin_rows
        if candidates.ARGS is None:
            candidates.ARGS = argparse.Namespace(config=None)
        self.slots, self.t16 = load74("slots"), load74("t16_pins")
        a0 = self.t16.arg_bytes
        self.t16.arg_bytes = lambda n: self.arg_bytes(n, a0)
        ctx = nl.build()
        self.N = nl.needs_compute(ctx)
        self.C = nl.census_compute(ctx, self.N)
        self.st = pin_rows.state()
        self.lk = self.slots.Look(self.st)
        self.img = self.st.img
        self.held = {r["va"]: (r, nd) for r, nd in self.N["held"]}

    def arg_bytes(self, n, orig):
        """t16_pins.arg_bytes; its regex refuses a templated class scope (`?_Buy@?$vector@...`): then the tail after
        the last `@@` (access, cv, convention, return, args) is read with the same type sizer."""
        try:
            return orig(n)
        except ValueError:
            tail = n.rsplit("@@", 1)[1]
            m = re.match(r"([A-Z])([AB]?)([AEG])", tail)
            if not m:
                raise
            i, back = m.end(), []
            _r, i = self.t16._typ(tail, i, back)
            tot, back = 0, []
            while tail[i] not in "@Z":
                sz, i = self.t16._typ(tail, i, back)
                tot = None if sz is None or tot is None else tot + sz
            return (0 if m.group(3) == "A" else tot), m.group(3)

    # -- lookups
    def u32(self, va):
        b = self.img.rbytes(va, 4)
        return struct.unpack("<I", b)[0] if b else None

    def acc(self, va):
        return [(n, w) for n, w in self.lk.acc_names(va)]

    def calls(self, buf, va):
        from iced_x86 import Decoder
        return [(i.ip, i.near_branch_target) for i in Decoder(32, buf, ip=va) if i.is_call_near]

    def call_corr(self, rva, rsize, pname, target):
        """-> (proto public at the target's call position, agreeing named calls, calls per side, retail call VA)."""
        st = self.st
        pv = sorted(st.byname.get(pname, ()))
        if len(pv) != 1:
            die(f"caller public {pname[:40]} at {len(pv)} proto VAs")
        p = pv[0]
        rc = self.calls(self.img.rbytes(rva, rsize), rva)
        pc = self.calls(self.img.pbytes(p, st.procs[p]), p)
        if len(rc) != len(pc):
            die(f"caller {hx(rva)}: {len(rc)} retail calls vs {len(pc)} proto calls")
        agree, pos = 0, None
        for k, ((ra, rt), (_pa, pt)) in enumerate(zip(rc, pc)):
            pubs = st.pubs.get(pt, set())
            if rt == target:
                pos = (k, sorted(pubs), ra)
                continue
            names = {n for n, _w in self.acc(rt)}
            if names:
                if not names & pubs:
                    die(f"caller {hx(rva)} call {k}: retail {hx(rt)} named {sorted(names)[:1]} not the proto public")
                agree += 1
        if pos is None:
            die(f"caller {hx(rva)}: no call to {hx(target)}")
        return pos[1], agree, len(rc), pos[2], p, pos[0]

    # -- evidence per proposed line
    def slot_ev(self, e):
        T = self.lk.tab(e["cls"])
        r = self.slots.triple(self.lk, T, e["cls"], e["off"], e["va"])
        ok = r["c1"] and r["c2"] and r["c3"] and r["c4"] and r["pub"] == e["name"]
        if not ok:
            die(f"{hx(e['va'])} D140 (i)-(iv) {int(r['c1'])}{int(r['c2'])}{int(r['c3'])}{int(r['c4'])} pub {r['pub']}")
        stor = r["c1d"].split("own storers ", 1)[1]
        return (f"retail {T['n7']} {hx(T['tva'])} slot {e['off'] // 4} (+0x{e['off']:02X}); slot counts {r['c2d']}; "
                f"vptr store by {stor}; (iv) {'own public, holds' if r['c4d'] == 'own class' else r['c4d']}")

    def measure(self, e):
        """The size and hold-checks (t16_pins.check_k13) of one proposed line; the size rule: a boundary_ row's own
        size, else pin_size propose, else descent to the first next start where the reach ends exactly on a ret/jmp
        with no branch leaving (C0060)."""
        t16, st = self.t16, self.st
        fr = self.lk.func_route(e["name"], e["va"])
        t = dict(va=e["va"], name=e["name"], size=None, uneq="differ" in fr or "size-differs" in fr)
        psz = t16.pin_size([e["va"]])
        why0 = psz.get(e["va"], (None, "no answer"))[1]
        bnd = [r for r in st.by_row_va.get(e["va"], ()) if r["name"].startswith("boundary_")]
        own = None
        if not bnd and not psz.get(e["va"], (None,))[0]:
            starts = sorted({r["va"] for r in st.rows if r.get("va") is not None and r.get("kind") == "func"}
                            | {v for v, _n in st.sy_func} | set(self.lk.gsize))
            for n in [x for x in starts if x > e["va"]][:4]:
                rets, end, last, leave, unres = t16.descend(self.img.rbytes(e["va"], n - e["va"]), e["va"], n - e["va"])
                if end == n and last is not None and last.mnemonic in (t16.Mnemonic.RET, t16.Mnemonic.JMP) \
                        and not leave and not unres:
                    own = (n - e["va"], n)
                    break
            if own:
                t["size"] = own[0]
                psz = {}
        t16.check_k13(st, [t], psz)
        if own:
            t["szsrc"] = f"descent to next start {hx(own[1])}, ends on ret (pin_size {why0})"
        if not t["fsize"]:
            die(f"{hx(e['va'])} no size: {t['szsrc']}")
        pv = sorted(st.byname[e["name"]])[0]
        nd, pn, rn = t16.tok_nd(st, pv, st.procs[pv], e["va"], t["fsize"])  # over the proposed extent
        t["body"] = (f"body differs: {nd} differing instructions over the extent (proto {pn}, retail {rn})" if nd
                     else f"body equal over the extent ({pn} instructions)")
        return t, fr, bnd[0] if bnd else None

    def propose(self, e):
        st = self.st
        held = sorted(hx(v) for v in self.lk.name_vas(e["name"]) if v != e["va"])
        if held:
            die(f"{e['name'][:40]} already held at {held}")
        if self.acc(e["va"]):
            die(f"{hx(e['va'])} already named {self.acc(e['va'])}")
        t, fr, bnd = self.measure(e)
        parts, facts = [], []
        if "slot" in e["ev"]:
            parts.append(self.slot_ev(e))
            facts.append("D140 (i)-(iv) hold")
        if "call" in e["ev"]:
            rsz = (self.lk.gsize.get(e["caller"]) or next(r["size"] for r in st.by_row_va.get(e["caller"], ())
                                                         if r["size"]))
            pubs, agree, n, ra, pv, k = self.call_corr(e["caller"], rsz, e["pcaller"], e["va"])
            if e["name"] not in pubs or (len(pubs) != 1 and not e.get("fold_other")):
                die(f"{hx(e['va'])} call position publics {len(pubs)}, name present {e['name'] in pubs}")
            if e.get("fold_other") and set(pubs) != {e["name"], e["fold_other"]}:
                die(f"{hx(e['va'])} fold publics differ: {len(pubs)}")
            cn = sorted({n_ for n_, _w in self.acc(e["caller"])})[0]
            fold = (f"; that proto body is an identical-code fold of 2 publics (this one and {e['fold_other']}): "
                    f"the caller's own class names this one" if e.get("fold_other") else "; one proto public there")
            parts.append(f"caller correspondence: the retail call at {hx(ra)} in {cn} {hx(e['caller'])} is call "
                         f"{k + 1} of {n} in both bodies, the proto caller {hx(pv)} calling this public there; "
                         f"{agree} of the {n - 1} other calls carry an accepted name and agree, none disagrees{fold}")
            facts.append(f"caller correspondence (call {k + 1} of {n}; {agree} accepted-name calls agree, 0 disagree)")
            if e.get("fold_other"):
                eq = [hx(v) for v, s in sorted(self.lk.gsize.items())
                      if s == t["fsize"] and self.img.match(next(iter(st.byname[e["name"]])), v, s) is not None]
                parts.append(f"the proto fold body is masked-equal to retail {', '.join(eq) or 'none'}, not to "
                             f"{hx(e['va'])}")
                facts.append(f"proto fold body masked-equal at {', '.join(eq) or 'none'}")
        body = t["body"]
        if "slot" in e["ev"] and t.get("fit") not in (None, "-"):
            body += "; better-fit: " + t["fit"].split("); ", 1)[-1]
        elif t.get("fit") not in (None, "-"):
            m = re.search(r"better (\d+), equal (\d+)", t["fit"])
            if m and m.group(1) != "0":
                die(f"{hx(e['va'])} a byte rival fits better: {t['fit']}")
            if m and m.group(2) != "0":
                body += (f"; bytes do not pick the name: {m.group(2)} other publics of no named class differ as "
                         f"little (the call site picks it)")
        sz = t["fsize"]
        szw = ("boundary row" if bnd else "pin_size" if t["szsrc"] == "pin_size"
               else "descent, C0060 audit" if "pin_size" in t["szsrc"] else t["szsrc"])
        rep = f"; replaces {bnd['name']} (C0426)" if bnd else ""
        bullet = (f"- `{e['name']}` {hx(e['va'])} (size 0x{sz:X}, {szw}; "
                  f"{'D140' if 'slot' in e['ev'] else 'caller correspondence'}): " + "; ".join(parts) + rep
                  + f"; {body}; callee-pop {t.get('pop')}.")
        if t["hold"]:
            die(f"{hx(e['va'])} hold-check: {t['hold']}")
        return dict(e, size=sz, bullet=bullet, bnd=bnd, facts=facts, t=t, body=body)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--write", action="store_true")
    a = ap.parse_args()
    p = P()
    st, nl = p.st, p.nl
    keys = sorted((k for k, c in p.C["keys"].items() if c[0] == "hand-pin"), key=nl.key_sort)
    mine = [e["key"] for e in ENTRIES if e["key"][0] != "fun"]
    if len(keys) != WANT_KEYS or set(keys) != set(mine):
        die(f"census hand-pin keys {len(keys)} != {WANT_KEYS} or differ from this script's list (census only "
            f"{sorted(map(str, set(keys) - set(mine)))}, script only {sorted(map(str, set(mine) - set(keys)))}): "
            f"re-read census_8.2_keys.md (`PY tools/naming_levers.py --census`)")
    out, props, tally = [], [], {}
    for i, e in enumerate(ENTRIES, 1):
        print(f"PROGRESS: targets {i}/{len(ENTRIES)}", flush=True)
        k = e["key"]
        if k[0] in ("va", "note", "bucket"):
            c = p.C["keys"][k]
            lv = nl.lever(p.N["held"], {k})
            carriers = [p.N["held"][j][0]["va"] for j in lv["carry"]]
            e["census"] = f"{c[0]} / `{c[1]}`"
        else:
            carriers, e["census"] = [e["caller"]], "FUN_ target (no census key; carrier: its caller)"
        e["carriers"] = carriers
        subs = e["rows"] if e["kind"] == "bucket" else [e]
        for s in subs:
            s.setdefault("carriers", [s["row"]] if "row" in s else carriers)
            kd = s["kind"]
            if kd == "propose":
                s.update(p.propose(s))
                props.append(s)
            elif kd == "named":
                s["got"] = []
                for v in s["vas"]:
                    an = p.acc(v)
                    if not an or (s.get("want") and s["want"] not in {n for n, _w in an}):
                        die(f"{hx(v)} not named as expected: {an}")
                    s["got"].append((v, an))
            elif kd == "nopub":
                for v in s["vas"]:
                    if not p.acc(v):
                        die(f"{hx(v)} not named")
                r = p.held.get(0x000E27C0)
                pname = sorted(n for n, _w in p.acc(s["caller"]))[0]
                pv = sorted(st.byname.get(pname, ()))[0]
                rb, pb = p.img.rbytes(s["caller"], 47), p.img.pbytes(pv, st.procs[pv])
                mr, _ = p.pr.mask_proc(rb, s["caller"], p.img.rlo, p.img.rhi)
                mp = {o: kk for o, _w, kk in p.pr.mask_proc(pb, pv, p.img.plo, p.img.phi)[0]}
                hit = [(o, p.pr.target(pb, pv, o, mp[o])) for o, _w, kk in mr
                       if p.pr.target(rb, s["caller"], o, kk) == s["data"] and o in mp]
                if not hit or any(st.pubs.get(t_) for _o, t_ in hit):
                    die(f"{hx(s['data'])}: proto operand {hit} has a public or no site")
                s["ptarget"] = hit[0][1]
                s["row_ok"] = r is not None
            elif kd == "fold":
                for cls, off in s["classes"]:
                    T = p.lk.tab(cls)
                    r = p.slots.triple(p.lk, T, cls, off, s["va"])
                    if r["c3"] or "publics" not in r["c3d"]:
                        die(f"{hx(s['va'])} {cls}: not a fold slot ({r['c3d'][:60]})")
                s["npub"] = int(re.search(r"has (\d+) publics", r["c3d"]).group(1))
                s["tables"] = [(cls, p.lk.tab(cls)["tva"], p.lk.tab(cls)["acc"]) for cls, _o in s["classes"]]
            elif kd == "retail-only":
                b = p.img.rbytes(s["refby"], 60)
                ps = [int.from_bytes(b[j + 1:j + 5], "little") for j in range(len(b) - 4) if b[j] == 0x68]
                if s["va"] not in ps:
                    die(f"{hx(s['refby'])} does not push {hx(s['va'])}")
                strs = [x for x in ps if x != s["va"]]
                cls = None
                for x in strs:
                    raw = (p.img.rbytes(x, 64) or b"").split(b"\0", 1)[0]
                    if raw.isascii() and raw.replace(b"_", b"").isalnum() and len(raw) > 3:
                        cls = raw.decode()
                if cls is None or any(f"@{cls}@@" in n for n in st.byname):
                    die(f"{hx(s['va'])}: the class literal is missing or has proto publics")
                s["nlen"] = len(cls)
                cf = "?creationFunc@ThrottleUpAirplaneMain@@CAPAVSwampScript@@PAVSwampSceneNode@@@Z"
                s["route"] = p.lk.func_route(cf, s["va"])
                if p.lk.name_vas(cf) != {0x000AA78E}:
                    die(f"{cf[:40]} not held at 0x000AA78E alone")
            elif kd == "merged":
                an = {n for n, _w in p.acc(s["va"])}
                g = max(v for v in p.lk.gsize if v <= s["va"])
                if s["name"] not in an or not g < s["va"] < g + p.lk.gsize[g]:
                    die(f"{hx(s['va'])}: not named in symbols.txt or not inside a Ghidra body")
                s["gbody"] = (g, p.lk.gsize[g])
    # -- replant every proposed line together
    res = replant(p, props)
    md = render(p, res, props)
    text = "\n".join(md) + "\n"
    if a.write:
        OUT.write_text(text, encoding="utf-8", newline="\n")
        print(f"hand_pins: wrote {OUT.relative_to(REPO)}")
    elif not OUT.is_file() or OUT.read_text(encoding="utf-8") != text:
        print(f"hand_pins: {OUT.relative_to(REPO)} differs from this run (re-run with --write)")
        for ln in [x for x in md if x.startswith("- verdict")]:
            print(ln)
        sys.exit(1)
    for ln in md:
        if ln.startswith(("- verdict", "## Totals", "- lines", "- no name", "- rows")):
            print(ln)


def replant(p, props):
    """Scratch copies + pin_rows replant + candidates.compute before/after -> dict."""
    st, pr = p.st, p.pr
    SCR.mkdir(parents=True, exist_ok=True)
    pin_b = pr.PIN.read_text(encoding="utf-8")
    hand_b = pr.HAND.read_text(encoding="utf-8")
    ev_b = pr.EVID.read_text(encoding="utf-8")
    if not (pin_b.endswith("\n") and hand_b.endswith("\n") and ev_b.endswith("\n")):
        die("a pin file lacks a final newline")
    ev_l = ev_b.rstrip("\n").split("\n")
    ev_l += ["", HEADING, "Hand lines for 8.3 (T2.c3 ruling packet: D140 slots and caller correspondence; "
             "docs/evidence/gen8/packet_8.3/hand_pins.md). Addresses, names and counts only, no bytes (D46)."]
    pin_l = pin_b.rstrip("\n").split("\n")
    hand_l = hand_b.rstrip("\n").split("\n")
    rowtxt = lambda e: f"{hx(e['va'])} func 0x{e['size']:X} {e['name']} {HTAG} disasm-verified"  # noqa: E731
    pin_l.append(f"# 8.3 T10 hand rows (D140 slots, caller correspondence; pin_hand.txt; compiler_pin.md {HEADING})")
    for e in props:
        ev_l.append(e["bullet"])
        e["ev_line"] = len(ev_l)
        e["hand"] = "\t".join([hx(e["va"]), e["name"], "func", HTAG, "evidence-found",
                               f"compiler_pin.md:{e['ev_line']} {HEADING}"])
        hand_l.append(e["hand"])
        e["pinrow"] = rowtxt(e)
        if e["bnd"]:
            i = pin_l.index(next(x for x in pin_l if x.startswith(hx(e["va"]) + " ") and f" {e['bnd']['name']} " in x))
            pin_l[i] = e["pinrow"]
            e["pin_line"] = i + 1
            e["pos"] = f"replaces {e['bnd']['name']} in place (symbols_pin.txt:{i + 1}); the only row at the VA"
        else:
            pin_l.append(e["pinrow"])
            e["pin_line"] = len(pin_l)
            e["pos"] = "appended under the 8.3 T10 comment; the only row at the VA (the cut label, C0199)"
    pc, hc, ec = SCR / "symbols_pin.txt", SCR / "pin_hand.txt", SCR / "compiler_pin.md"
    pc.write_text("\n".join(pin_l) + "\n", encoding="utf-8", newline="\n")
    hc.write_text("\n".join(hand_l) + "\n", encoding="utf-8", newline="\n")
    ec.write_text("\n".join(ev_l) + "\n", encoding="utf-8", newline="\n")
    try:
        base_fail = set(st.row_fail_lines())
        s2 = copy.copy(st)
        s2.hand_path, s2.evid = hc, ec.read_text(encoding="utf-8")
        s2 = s2.replant(pc)
        new_fail = [x for x in s2.row_fail_lines() if x not in base_fail]
        by = {r["line"]: r for r in s2.rows}
        moved = sum(1 for r in st.rows if r["line"] not in by or (r["fails"] != by[r["line"]]["fails"]
                                                                 and r["line"] not in {e["pin_line"] for e in props}))
        for e in props:
            r = by.get(e["pin_line"])
            mine = sorted(set((r["fails"] if r else ["no row"])
                              + [x.split(": ", 1)[-1][:90] for x in new_fail if hx(e["va"]) in x]))
            e["verdict"] = "admitted" if not mine else "refused " + "; ".join(mine)
        other = [x for x in new_fail if not any(hx(e["va"]) in x for e in props)]
        print("PROGRESS: candidates 1/2", flush=True)
        before = rows_of(p, None)
        print("PROGRESS: candidates 2/2", flush=True)
        after = rows_of(p, pc)
    finally:
        for f in (pc, hc, ec):
            f.unlink(missing_ok=True)
    return dict(moved=moved, other=other, before=before, after=after, base=len(base_fail))


def rows_of(p, pin):
    c = p.cand
    old = c.SYMS_PIN
    if pin is not None:
        c.SYMS_PIN = pin
    try:
        res = c.compute()
    finally:
        c.SYMS_PIN = old
    return {r["va"]: r for r in res["out"] + res["near"] + res["amb"] if not r.get("done")}


def rstate(p, rows, va):
    r = rows.get(va)
    if r is None:
        return "not a lane row"
    return "pass" if r["pass"] else "held (" + p.cand.fails(r)[:80] + ")"


def render(p, res, props):
    nl = p.nl
    out = ["# 8.3 hand-pin packet (T2.c3): 22 census hand-pin keys + 2 FUN_ targets", "",
           "Generated by `PY docs/evidence/gen8/packet_8.3/hand_pins.py --write` (checks itself without --write). "
           "Nothing applied (R1145): every proposed line was replanted together on scratch copies of "
           "symbols_pin.txt, pin_hand.txt and compiler_pin.md (deleted after). Names, VAs and counts only (D46).",
           "Sources: census_8.2_keys.md (keys), config/pool_notes.toml (need text), prototype PDB/EXE and retail image "
           "through pin_rows.state(); D140 via 7.4 slots.py triple, hold-checks and sizes via 7.4 t16_pins.py "
           "check_k13 (C0387), replant per C0095/C0511.", "",
           f"Replant: baseline FAIL lines {res['base']}; existing rows whose fails moved {res['moved']}; new FAIL "
           f"lines naming no proposed VA {len(res['other'])}.", ""]
    n = 0
    cnt = dict(lines=0, admitted=0, refused=0, named=0, nolines=0, inherited=0)
    freed = []

    def carrier_lines(e):
        ls = []
        for c in e.get("carriers", ()):
            nd = p.held.get(c, (None, {}))[1]
            left = sorted(nl.key_str(k) for k in nd if not (k[0] == "va" and k[1] in {x["va"] for x in props
                                                                                    if x.get("verdict") == "admitted"}))
            b, a = rstate(p, res["before"], c), rstate(p, res["after"], c)
            ls.append(f"  - carrier {hx(c)}: candidates {b} -> {a}; census needs left: {', '.join(left) or 'none'}")
            if b != "pass" and a == "pass" and not left:
                freed.append(c)
        return ls

    for e in ENTRIES:
        subs = e["rows"] if e["kind"] == "bucket" else [e]
        k = e["key"]
        title = nl.key_str(k) if k[0] != "fun" else f"FUN_ {hx(k[1])}"
        out += [f"## {title}", f"- census: {e['census']}"]
        for s in subs:
            n += 1
            kd = s["kind"]
            pre = f"- row {hx(s['row'])}: " if "row" in s else "- "
            if kd == "inherited":
                cnt["inherited"] += 1
                out.append("- verdict: see inherited pins (ActivatorMain: another coder of this packet)")
                continue
            if kd == "propose":
                cnt["lines"] += 1
                cnt["admitted" if s["verdict"] == "admitted" else "refused"] += 1
                t = s["t"]
                out += [f"{pre}target {hx(s['va'])} size 0x{s['size']:X} ({'boundary row' if s['bnd'] else t['szsrc']})",
                        f"- evidence: {'; '.join(s['facts'])}; {s['body']}; callee-pop {t.get('pop')}",
                        f"- pin_hand line: `{s['hand']}`", f"- compiler_pin.md bullet (scratch line {s['ev_line']}):",
                        f"  {s['bullet']}", f"- symbols_pin row: `{s["pinrow"]}`; {s['pos']}",
                        f"- verdict: {hx(s['va'])} {s['verdict']}"]
                out += carrier_lines(s if "row" in s else e)
                out.append(f"- what would make it wrong: {s['wrong']}")
            elif kd == "named":
                cnt["named"] += 1
                got = []
                for v, an in s["got"]:
                    nm, w = next(((n_, w_) for n_, w_ in an if n_ == s.get("want")), an[0])
                    got.append(f"{hx(v)} {nm} ({w})" + (f", +{len(an) - 1} more names" if len(an) > 1 else ""))
                out += [f"- callee VA(s) from the note: {', '.join(hx(v) for v, _a in s['got'])}",
                        f"- verdict: no line needed: already named: {'; '.join(got)}"
                        + (f"; {s['extra']}" if s.get("extra") else "")
                        + "; the only census need left on the row is the note itself (a note retire, not a pin)"]
                out += carrier_lines(e)
            elif kd == "nopub":
                cnt["nolines"] += 1
                out += [f"- callee {hx(s['vas'][0])} already named ({p.acc(s['vas'][0])[0][0]}); still needed: "
                        f".data {hx(s['data'])} (the callee's operand)",
                        f"- verdict: no name: the corresponding proto operand {hx(s['ptarget'])} has no public "
                        f"(pool_notes 5.4 T6: an operand inside another data symbol), so no link name exists (D78)"]
                out += carrier_lines(e)
            elif kd == "fold":
                cnt["nolines"] += 1
                tabs = ", ".join(f"{c} {hx(v)} {'accepted' if a else 'not accepted'}" for c, v, a in s["tables"])
                out += [f"{pre}target {hx(s['va'])} size 0x{p.lk.gsize.get(s['va'], 0) or p.t16.pin_size([s['va']]).get(s['va'], (0,))[0] or 0:X}",
                        f"- evidence: slot +0x{s['classes'][0][1]:02X} of {len(s['tables'])} tables ({tabs}); proto "
                        f"slot target carries {s['npub']} publics",
                        f"- verdict: no name: {s['why']}"]
                out += carrier_lines(s if "row" in s else e)
            elif kd == "retail-only":
                cnt["nolines"] += 1
                out += [f"{pre}target {hx(s['va'])} (unsymboled code past the row)",
                        f"- evidence: pushed by unnamed {hx(s['refby'])} (a RegisterMe form); its class-name literal "
                        f"({s['nlen']} chars) has no proto public of that class; nearest proto creationFunc of the unit "
                        f"({s['route'].split(';')[0]}) is held at its own VA 0x000AA78E",
                        "- verdict: no name: a retail-only class's function; no proto public, PDB record or string "
                        "names it (D78)"]
                out += carrier_lines(s)
            elif kd == "merged":
                cnt["nolines"] += 1
                g, gs = s["gbody"]
                out += [f"{pre}target {hx(s['va'])} {s['name']} (symbols.txt; proto public masked-equal)",
                        f"- verdict: no line needed: the name exists; the cut lacks it because Ghidra body {hx(g)} "
                        f"(size {gs}) spans the row (bucket cut-body-merged's need: clip the body before the cut; a "
                        f"symbols pin cannot split it)"]
                out += carrier_lines(s)
        out.append("")
    nol = cnt["nolines"]
    out += ["## Totals",
            f"- lines proposed {cnt['lines']}: admitted {cnt['admitted']}, refused {cnt['refused']}",
            f"- no name / no line: already named (stale note) {cnt['named']}, no evidence or held {nol}, "
            f"see inherited pins {cnt['inherited']}",
            f"- rows freed (candidates held -> pass with no census need left) {len(freed)}"
            + (f": {', '.join(hx(v) for v in freed)}" if freed else ""),
            f"- entries {n} (22 census keys; bucket cut-extent counted per row: 4)"]
    return out


if __name__ == "__main__":
    main()
