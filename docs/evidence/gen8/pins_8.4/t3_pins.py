"""8.4 T3.c1 pin pass before the T3 re-cut: D140 slot hand lines for ??_7VinceCarryHeavy@@6B@ (4 slots) and
??_7ActivatorMain@@6B@ (+0x60), one D103/C0130 fold-alias hand line at 0x00051F8C, and D162's U screen on the three
PipeGas .data VAs (0x002390EC/F0/F4). Method and helpers from docs/evidence/gen8/packet_8.3/hand_pins.py (class P:
slot_ev, measure, propose; rows_of, rstate), modelled replant (C0095/C0511 scratch copies) with two differences:
the alias row is inserted before the RidesCannonMain row at 0x00051F8C (C0199: the last row there stays the cut name),
and the run can be repeated after --write (this script's own lines are first stripped from the real files; the
stripped texts are the base the evidence and the replant run on).
Per slot line: slots.triple D140 (i)-(iv) and the slot's single proto public is the name; then P.propose (hold-checks,
size rule, callee-pop). A line failing either is not entered and is listed for T12.
Alias: the name is a proto PDB public at the fold body that already carries the 4 7.4 T16 alias names, its proto proc
length equals the retail size and the proto body is masked-equal to retail 0x00051F8C (pin_rows Img.match).
PipeGas: name_form.pdb_walk records at the proto counterpart (proto ?gSettings + the retail offset); D162 admits only
one S_LDATA32 record, same unit, exact start, width fits. A refusal enters nothing.
Replant: every line on ONE set of scratch copies (symbols_pin.txt, pin_hand.txt, compiler_pin.md) under
.run/8.4/t3/c1/replant/, pin_rows State.replant (hand_path, evid repointed); a refused line is dropped and the rest
replanted until fail-free; candidates.compute with SYMS_PIN = base copy / final copy for the carriers.
Usage: t3_pins.py [--write]. Without --write the generated text must equal t3_pins.md (exit 1 on a difference) and,
once written, the real pin files must equal the generated ones; --write writes t3_pins.md and applies the lines to
config/retail/symbols_pin.txt, config/pin_hand.txt and docs/evidence/compiler_pin.md. Exit 0 green; 1 differs;
2 an evidence assertion failed. Prints names, VAs and counts only (D46); scratch copies are deleted.
"""
import argparse
import contextlib
import copy
import importlib.util
import io
import re
import shutil
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[3]
P83 = REPO / "docs" / "evidence" / "gen8" / "packet_8.3"
OUT = HERE / "t3_pins.md"
SCR = REPO / ".run" / "8.4" / "t3" / "c1" / "replant"
HEADING = "### Hand pins (8.4 T3)"
HTAG = "proto-pdb-public+retail-disasm"
COMMENT = f"# 8.4 T3 hand rows (D140 slots; pin_hand.txt; compiler_pin.md {HEADING})"
INTRO = ("Hand lines for 8.4 T3 (D140 slots by position; D103/C0130 fold alias; "
         "docs/evidence/gen8/pins_8.4/t3_pins.md). Addresses, names and counts only, no bytes (D46).")


def load(name, path):
    sp = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(sp)
    sp.loader.exec_module(m)
    return m


hp = load("hand_pins", P83 / "hand_pins.py")  # puts tools/ and naming_7.4/ on sys.path
hx = hp.hx


class Refused(Exception):
    pass


def _refuse(msg):
    raise Refused(msg)


hp.die = _refuse  # P's checks refuse one line, not the run


def die(msg):
    print(f"REFUSED {msg}")
    sys.exit(2)


# (class, ??_7 VA, slot offset, retail slot VA)
SLOTS = [("VinceCarryHeavy", 0x001F7548, 0x00, 0x001276EA), ("VinceCarryHeavy", 0x001F7548, 0x10, 0x001270C4),
         ("VinceCarryHeavy", 0x001F7548, 0x2C, 0x00127088), ("VinceCarryHeavy", 0x001F7548, 0x60, 0x001274C8),
         ("ActivatorMain", 0x001EF888, 0x60, 0x00108002)]
ALIAS = dict(va=0x00051F8C, name="?TestActivate@PotionOfKnowledgeMain@@UBE_NXZ", cls="PotionOfKnowledgeMain",
             last="?TestActivate@RidesCannonMain@@UBE_NXZ",
             sibs=[f"?TestActivate@{c}@@UBE_NXZ" for c in ("CaptainBrusqueMain", "DollyMain", "GeneratorMain",
                                                           "RidesCannonMain")])
GSET = "?gSettings@@3VGlobals@@A"
PIPEGAS = [0x002390EC, 0x002390F0, 0x002390F4]
CARRIERS = [0x00127519, 0x00107F5C, 0x00123308, 0x000C8A93]
# Step 1 (T3.c1, recorded from the coder's dry runs; logs .run/8.4/logs/t3c1_ns_*.log, scratch pin copy only)
DRY = ["`name_sites.py` (default dry): 5 pins (0x000DAA98, 0x000FEF28, 0x001672D4, 0x000C1C27 x2); none of the 6 VAs; "
       "none is a residue target",
       "`--near`: 9 new pins, none of the 6 VAs; 0x00108002, 0x001270C4, 0x00127088, 0x001274C8 are near rows with "
       "verdict fail, reason no-xref (same names as the slot publics below)",
       "`--ambiguous fold-alias`: 2 candidate lines (0x000C1C27), none of the 6 VAs",
       "`--literal-content --pins <scratch copy>`: data keys only, none of the 6 VAs",
       "`--promote-corr --pins <scratch copy>`, `--promote-class --pins <scratch copy>`: retag existing rows only "
       "(would retag 0); none of the 6 VAs has a row; scratch copy unchanged",
       "result: no route proposes a name at 0x001276EA, 0x001270C4, 0x00127088, 0x001274C8, 0x00108002, 0x00051F8C; "
       "every line below is a hand line"]


class Q(hp.P):
    """hand_pins.P without the census build (this pass has no census keys); `use` re-points it at another State."""

    def __init__(self, st):
        import candidates
        import pin_rows
        self.cand, self.pr = candidates, pin_rows
        if candidates.ARGS is None:
            candidates.ARGS = argparse.Namespace(config=None)
        self.slots, self.t16 = hp.load74("slots"), hp.load74("t16_pins")
        a0 = self.t16.arg_bytes
        self.t16.arg_bytes = lambda n: self.arg_bytes(n, a0)
        self.use(st)

    def use(self, st):
        self.st, self.img = st, st.img
        self.lk = self.slots.Look(st)


def slot_names(p):
    out = {}
    for cls, _tva, off, va in SLOTS:
        r = p.slots.triple(p.lk, p.lk.tab(cls), cls, off, va)
        if r["pub"]:
            out[va] = r["pub"]
    return out


def strip(pr, mine):
    """The real pin texts without this script's own lines (present after --write) -> (pin, hand, ev) texts."""
    pin_b, hand_b, ev_b = (f.read_text(encoding="utf-8") for f in (pr.PIN, pr.HAND, pr.EVID))
    if not (pin_b.endswith("\n") and hand_b.endswith("\n") and ev_b.endswith("\n")):
        die("a pin file lacks a final newline")
    keep = []
    for ln in pin_b.rstrip("\n").split("\n"):
        f = ln.split()
        if ln == COMMENT or (len(f) >= 6 and re.fullmatch(r"0x[0-9A-F]{8}", f[0])
                             and (int(f[0], 16), " ".join(f[3:-2])) in mine and f[-2] == HTAG):
            continue
        keep.append(ln)
    hand = [x for x in hand_b.rstrip("\n").split("\n") if not x.endswith(" " + HEADING)]
    ev = ev_b.rstrip("\n").split("\n")
    if HEADING in ev:
        i = ev.index(HEADING)
        j = next((k for k in range(i + 1, len(ev)) if ev[k].startswith("### ")), len(ev))
        ev = ev[:i - 1 if i and not ev[i - 1] else i] + ev[j:]
    return ["\n".join(x) + "\n" for x in (keep, hand, ev)], (pin_b, hand_b, ev_b)


def alias_ev(p):
    st, a, va = p.st, ALIAS, ALIAS["va"]
    pv = sorted(st.byname.get(a["name"], ()))
    if len(pv) != 1:
        die(f"{a['name']} at {len(pv)} proto VAs")
    pv = pv[0]
    pubs = st.pubs.get(pv, set())
    ln = st.procs.get(pv)
    held = sorted(v for v in p.lk.name_vas(a["name"]) if v != va)
    names = [n for n, _w in p.acc(va)]
    rows = [r for r in st.by_row_va.get(va, ()) if r.get("kind") == "func"]
    if held or a["name"] in names:
        die(f"{a['name']} already held at {[hx(v) for v in held]} or at {hx(va)}")
    if not all(n in names and n in pubs for n in a["sibs"]):
        die(f"{hx(va)}: the 7.4 T16 alias names are not all accepted there and publics of proto {hx(pv)}")
    if a["name"] not in pubs or not ln:
        die(f"{a['name']}: not a public of the fold body or no proc length")
    if p.img.match(pv, va, ln) is None:
        die(f"{hx(va)}: proto {hx(pv)} body not masked-equal over 0x{ln:X}")
    if not rows or rows[-1]["name"] != a["last"]:
        die(f"{hx(va)}: last row is not {a['last']}")
    T = p.lk.tab(a["cls"])
    k = T["rslots"].index(va) if va in T["rslots"] else None
    tab = (f"retail {T['n7']} {hx(T['tva'])} slot {k} (+0x{4 * k:02X})" if k is not None
           else f"no retail {T['n7']} slot holds it")
    bullet = (f"- `{a['name']}` {hx(va)} (size 0x{ln:X}; D103 fold alias, C0130): {tab}; proto PDB public at proto "
              f"{hx(pv)} ({len(pubs)} publics incl. this one, proc length 0x{ln:X}), that proto body masked-equal to "
              f"retail {hx(va)}; the same fold as the 4 alias lines of ### Hand pins (7.4 T16); no name_sites route "
              f"proposes it (8.4 T3.c1 dry runs); row inserted before {a['last']} so that name stays the cut label "
              f"(C0199); D103/C0130.")
    return dict(va=va, name=a["name"], size=ln, bullet=bullet, alias=True, pv=pv, npub=len(pubs), tab=tab,
                facts=f"proto public {hx(pv)} ({len(pubs)} publics), proc length 0x{ln:X}, masked-equal; {tab}")


def pipegas(p, nf, pdb_types):
    st = p.st
    gr = sorted(p.lk.name_vas(GSET))
    gp = sorted(st.byname.get(GSET, ()))
    if len(gr) != 1 or len(gp) != 1:
        die(f"{GSET}: retail VAs {len(gr)}, proto VAs {len(gp)}")
    gr, gp = gr[0], gp[0]
    drecs, _procs = nf.pdb_walk(p.img)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        if not pdb_types.cmd_class("Globals", False):
            die("class Globals not in the TPI")
    txt = buf.getvalue()
    gsize = int(re.match(r"Globals size (0x[0-9a-f]+)", txt).group(1), 16)
    mem = {int(m.group(1), 16): (m.group(2), m.group(3).strip()) for m in
           re.finditer(r"^\s+member (0x[0-9a-f]+) (\w+): (.*)$", txt, re.M)}
    at_g = [r for r in drecs if r[0] == gp]
    out = []
    for v in PIPEGAS:
        off = v - gr
        pt = gp + off
        at = [r for r in drecs if r[0] == pt]
        ld = [r for r in at if r[2] == "S_LDATA32"]
        mn = mem.get(off)
        if not 0 <= off < gsize or mn is None:
            die(f"{hx(v)}: not a Globals member offset (+0x{off:X})")
        ok = len(ld) == 1
        out.append(dict(va=v, off=off, pt=pt, nrec=len(at), nld=len(ld), member=mn, ok=ok))
    gk = "/".join(sorted({f"{r[2]} {r[3].rsplit(chr(92), 1)[-1]}" for r in at_g})) or "no module record"
    return dict(gr=gr, gp=gp, gsize=gsize, gk=gk, rows=out)


def plant(p, st, base, props, alias):
    """All lines on one set of scratch copies; -> (texts, per-line verdicts, new FAIL lines naming no line, moved)."""
    pin_b, hand_b, ev_b = base
    ev_l = ev_b.rstrip("\n").split("\n") + ["", HEADING, INTRO]
    pin_l = pin_b.rstrip("\n").split("\n")
    hand_l = hand_b.rstrip("\n").split("\n")
    lines = props + ([alias] if alias else [])
    for e in lines:
        ev_l.append(e["bullet"])
        e["ev_line"] = len(ev_l)
        e["hand"] = "\t".join([hx(e["va"]), e["name"], "func", HTAG, "evidence-found",
                               f"compiler_pin.md:{e['ev_line']} {HEADING}"])
        hand_l.append(e["hand"])
        e["pinrow"] = f"{hx(e['va'])} func 0x{e['size']:X} {e['name']} {HTAG} disasm-verified"
    if alias:
        i = next(k for k, x in enumerate(pin_l) if x.startswith(hx(alias["va"]) + " ") and f" {ALIAS['last']} " in x)
        pin_l.insert(i, alias["pinrow"])
        alias["pin_line"] = i + 1
        alias["pos"] = f"inserted before {ALIAS['last']} (symbols_pin.txt:{i + 2} after insertion), which stays last"
    if props:
        pin_l.append(COMMENT)
    for e in props:
        pin_l.append(e["pinrow"])
        e["pin_line"] = len(pin_l)
        e["pos"] = "appended under the 8.4 T3 comment; the only row at the VA (the cut label, C0199)"
    texts = ["\n".join(x) + "\n" for x in (pin_l, hand_l, ev_l)]
    pc, hc, ec = SCR / "symbols_pin.txt", SCR / "pin_hand.txt", SCR / "compiler_pin.md"
    for f, t in zip((pc, hc, ec), texts):
        f.write_text(t, encoding="utf-8", newline="\n")
    base_fail = set(st.row_fail_lines())
    s2 = copy.copy(st)
    s2.hand_path, s2.evid = hc, texts[2]
    s2 = s2.replant(pc)
    new_fail = [x for x in s2.row_fail_lines() if x not in base_fail]
    by = {r["line"]: r for r in s2.rows}
    key = lambda r: (r.get("va"), r["name"])  # noqa: E731
    old = {key(r): r["fails"] for r in st.rows}
    mine = {(e["va"], e["name"]) for e in lines}
    moved = sum(1 for r in s2.rows if key(r) not in mine and old.get(key(r), r["fails"]) != r["fails"])
    for e in lines:
        r = by.get(e["pin_line"])
        if r is None or r["name"] != e["name"]:
            die(f"{hx(e['va'])}: planted row not found at symbols_pin.txt:{e['pin_line']}")
        f = sorted(set(r["fails"] + [x.split(": ", 1)[-1][:90] for x in new_fail if hx(e["va"]) in x]))
        e["verdict"] = "admitted" if not f else "refused " + "; ".join(f)
    other = [x for x in new_fail if not any(hx(e["va"]) in x for e in lines)]
    return texts, other, moved, len(base_fail), pc


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--write", action="store_true")
    a = ap.parse_args()
    import pdb_types
    import pin_rows as pr
    nf = load("name_form", P83 / "name_form.py")
    print("PROGRESS: steps 1/6", flush=True)
    st0 = pr.state()
    p = Q(st0)
    mine = {(va, n) for va, n in slot_names(p).items()} | {(ALIAS["va"], ALIAS["name"])}
    base, real = strip(pr, mine)
    written = tuple(base) != tuple(real)
    SCR.mkdir(parents=True, exist_ok=True)
    bpc = None
    try:
        st = st0
        if written:  # re-run after --write: the evidence runs on the real files without this script's lines
            bpc, bhc = SCR / "base_symbols_pin.txt", SCR / "base_pin_hand.txt"
            bpc.write_text(base[0], encoding="utf-8", newline="\n")
            bhc.write_text(base[1], encoding="utf-8", newline="\n")
            s = copy.copy(st0)
            s.hand_path, s.evid = bhc, base[2]
            st = s.replant(bpc)
            p.use(st)
        print("PROGRESS: steps 2/6", flush=True)
        props, held = [], []
        for cls, tva, off, va in SLOTS:
            e = dict(cls=cls, tva=tva, off=off, va=va, ev="slot")
            T = p.lk.tab(cls)
            r = p.slots.triple(p.lk, T, cls, off, va)
            e["c"] = "".join(str(int(r[k])) for k in ("c1", "c2", "c3", "c4"))
            if T["tva"] != tva:
                e["refused"] = f"{T['n7']} retail VA {hx(T['tva'])}, not {hx(tva)}"
            elif e["c"] != "1111" or not r["pub"]:
                e["refused"] = (f"D140 (i)-(iv) {e['c']}: (i) {r['c1d'][:100]}; (ii) {r['c2d']}; (iii) {r['c3d'][:100]}"
                                + (f"; (iv) {r['c4d'][:100]}" if r["c4d"] else ""))
            else:
                e["name"] = r["pub"]
                try:
                    e.update(p.propose(e))
                except Refused as x:
                    e["refused"] = str(x)
            (held if "refused" in e else props).append(e)
        print("PROGRESS: steps 3/6", flush=True)
        alias = alias_ev(p)
        print("PROGRESS: steps 4/6", flush=True)
        pg = pipegas(p, nf, pdb_types)
        print("PROGRESS: steps 5/6", flush=True)
        rounds = 0
        while True:
            rounds += 1
            texts, other, moved, nbase, pc = plant(p, st, base, props, alias)
            bad = [e for e in props if e["verdict"] != "admitted"]
            if alias and alias["verdict"] != "admitted":
                bad.append(alias)
            if not bad:
                break
            for e in bad:
                e["refused"] = "replant " + e["verdict"]
                held.append(e)
                if e is alias:
                    alias = None
                else:
                    props.remove(e)
        print("PROGRESS: steps 6/6", flush=True)
        before = hp.rows_of(p, bpc)
        after = hp.rows_of(p, pc)
        md = render(p, props, alias, held, pg, rounds, other, moved, nbase, before, after)
        text = "\n".join(md) + "\n"
        if a.write:
            for f, t in zip((pr.PIN, pr.HAND, pr.EVID), texts):
                f.write_text(t, encoding="utf-8", newline="\n")
            OUT.write_text(text, encoding="utf-8", newline="\n")
            print(f"t3_pins: wrote {OUT.relative_to(REPO)} and the 3 pin files")
        else:
            if not OUT.is_file() or OUT.read_text(encoding="utf-8") != text:
                print(f"t3_pins: {OUT.relative_to(REPO)} differs from this run (re-run with --write)")
                for ln in md:
                    if ln.startswith(("- verdict", "- carrier", "- PipeGas", "Replant", "- lines", "- Vince",
                                      "- Activator", "- name")):
                        print(ln)
                sys.exit(1)
            if written and tuple(texts) != tuple(real):
                print("t3_pins: the real pin files differ from this run's lines (re-run with --write)")
                sys.exit(1)
    finally:
        shutil.rmtree(SCR, ignore_errors=True)
    for ln in md:
        if ln.startswith(("- verdict", "- lines", "- PipeGas", "Replant")):
            print(ln)


def render(p, props, alias, held, pg, rounds, other, moved, nbase, before, after):
    out = ["# 8.4 T3 pin pass (T3.c1): D140 slot lines, one fold-alias line, PipeGas U screen", "",
           "Generated by `PY docs/evidence/gen8/pins_8.4/t3_pins.py --write` (checks itself without --write). The "
           "lines were replanted together on scratch copies of symbols_pin.txt, pin_hand.txt and compiler_pin.md "
           "(deleted after), then written to the real files for the T3 re-cut. Names, VAs and counts only (D46).", "",
           "## Dry routes first (C0095, C0478, C0511)"] + [f"- {x}" for x in DRY] + [""]
    out += [f"Replant: rounds {rounds}; baseline FAIL lines {nbase}; existing rows whose fails moved {moved}; new FAIL "
            f"lines naming no planted VA {len(other)}.", ""]
    out.append("## D140 slot lines")
    for e in props:
        t = e["t"]
        out += [f"### {e['cls']} +0x{e['off']:02X} {hx(e['va'])}",
                f"- name: `{e['name']}` (the slot's single proto public, slots.triple)",
                f"- size 0x{e['size']:X} ({'boundary row' if e['bnd'] else t['szsrc']}); D140 (i)-(iv) hold; "
                f"{e['body']}; callee-pop {t.get('pop')}",
                f"- pin_hand line: `{e['hand']}`", f"- compiler_pin.md:{e['ev_line']}:", f"  {e['bullet']}",
                f"- symbols_pin row: `{e['pinrow']}`; {e['pos']}",
                f"- verdict: {hx(e['va'])} {e['verdict']}", ""]
    out.append("## Lines not entered (listed for T12)")
    for e in held:
        nm = f" `{e['name']}`" if e.get("name") else ""
        out.append(f"- {e.get('cls', '')} +0x{e.get('off', 0):02X} {hx(e['va'])}{nm}: {e['refused']}")
    if not held:
        out.append("- none")
    out += ["", "## Fold-alias line (D103, C0130)"]
    if alias:
        out += [f"- name: `{alias['name']}` {hx(alias['va'])}; {alias['facts']}",
                f"- pin_hand line: `{alias['hand']}`", f"- compiler_pin.md:{alias['ev_line']}:", f"  {alias['bullet']}",
                f"- symbols_pin row: `{alias['pinrow']}`; {alias['pos']}",
                f"- verdict: {hx(alias['va'])} {alias['verdict']}"]
    else:
        out.append("- not entered (see above)")
    out += ["", "## PipeGas .data VAs (D162 U screen)",
            f"- `{GSET}`: retail {hx(pg['gr'])} (symbols_pin row), proto {hx(pg['gp'])} ({pg['gk']}); class Globals "
            f"size 0x{pg['gsize']:X}"]
    for r in pg["rows"]:
        n, ty = r["member"]
        out.append(f"- PipeGas {hx(r['va'])}: {GSET} +0x{r['off']:X} = Globals::{n} ({ty}); proto counterpart "
                   f"{hx(r['pt'])}: module records starting there {r['nrec']}, S_LDATA32 {r['nld']} -> U screen "
                   + ("passes" if r["ok"] else "refused (no S_LDATA32 record at the exact start: a member of a "
                      "public object, not a file-scope static); nothing entered"))
    out += ["- 0x001C8330 stays held (D162 rider); not touched", "", "## Carriers (candidates.compute before -> after)"]
    for c in CARRIERS:
        out.append(f"- carrier {hx(c)}: {hp.rstate(p, before, c)} -> {hp.rstate(p, after, c)}")
    n_adm = len(props) + (1 if alias else 0)
    out += ["", "## Totals",
            f"- lines entered {n_adm} (slot {len(props)}, alias {1 if alias else 0}); not entered {len(held)}; "
            f"PipeGas refused {sum(not r['ok'] for r in pg['rows'])} of {len(pg['rows'])}"]
    return out


if __name__ == "__main__":
    main()
