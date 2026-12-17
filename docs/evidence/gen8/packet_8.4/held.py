"""8.4 T12.c3 (ruling packet K41 on; read-only, nothing applied, R1145): held pin lines P1-P5, the kept form on
0x0002A9F6, the levers a rule barred in T11, the rule walls of T10 and 8.4, and the AsyncFileHandler arity facts.

Method (C0511, C0514; precedent docs/evidence/gen8/packet_8.3/hand_pins.py, pins_8.4/t3_pins.py, whose helpers it
imports): every candidate line is planted on scratch copies of config/retail/symbols_pin.txt, config/pin_hand.txt and
docs/evidence/compiler_pin.md under <scratch>/<trial>/, pin_rows State.replant runs over the copies (hand_path, evid
repointed), and candidates.compute runs with SYMS_PIN = the copy. Trial A plants three wrong lines beside the real
ones (wrong VA in a non-slot bullet, a name missing from its bullet, a wrong slot): the replant is trusted only when
all three are refused (C0514). P1's compile fact comes from a probe_form compile of VinceCarryHeavy.cpp (ctor guard
flipped, ctor declared) and the COFF relocation at ??_7VinceCarryHeavy@@6B@ +0x00; 0x0002A9F6 is re-probed with its
T11 spec. All copies and build outputs are deleted at the end.
Usage: held.py --scratch <dir under .run/> [--write]. Without --write the generated page must equal held.md (exit 1
on a difference); --write writes it. Exit 0 green; 1 differs; 2 an evidence assertion or a control failed.
Prints names, VAs and counts only (D46).
"""
import argparse
import copy
import importlib.util
import os
import re
import shutil
import subprocess
import sys
import tomllib
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[3]
OUT = HERE / "held.md"
PY = sys.executable
HEADING = "### Hand pins (8.4 T12 trial)"
HTAG = "proto-pdb-public+retail-disasm"
FTAG = "proto-pdb-public+fold-alias+callee-bytes"


def load(name, path):
    sp = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(sp)
    sp.loader.exec_module(m)
    return m


t3 = load("t3_pins", REPO / "docs" / "evidence" / "gen8" / "pins_8.4" / "t3_pins.py")
hp = t3.hp
hx = hp.hx


def die(msg):
    print(f"REFUSED {msg}")
    sys.exit(2)


VCH, VCH7, P1VA = "VinceCarryHeavy", 0x001F7548, 0x001276EA
ACT, ACT7, P2VA = "ActivatorMain", 0x001EF888, 0x00051F8C
FFC, FFC7 = "FireFlyNodeClone", 0x001EB4D0
P3 = [(0x001005BE, "size", 0x005157D1, 0x0012CDC8), (0x00100618, "capacity", 0x005157FC, 0x0012CDE0)]
D162KEY = 0x001C8330
T10_WALLS = [0x000D69DF, 0x0006B425, 0x001255DB, 0x000D0973, 0x000DC46C, 0x000AD679, 0x000D563B, 0x000E13B7,
             0x000371D5, 0x000371F4, 0x0007F27D, 0x000D0C95, 0x000D8682, 0x000E6546, 0x0015160D]
ASYNC = [(0x00037213, "ReadAsync"), (0x00037237, "WriteAsync")]
IDLE = [(0x001CC70C, "_IDLE_MIN_TIME"), (0x001CC710, "_IDLE_MAX_TIME")]
HANNAH = "src/Apps/Vince/scripts/Bayou/Hannah.cpp"
VCH_SRC = "src/Apps/Vince/core/VinceCarryHeavy.cpp"
SPECS = REPO / "docs" / "evidence" / "gen8" / "wall_specs_8.4"
# T11 barred levers (wall_specs_8.4/README.md:21-26, results_register.md:64-67, results_x87.md:86-88):
# (row, lever tags searched in the specs, rule, thinker, note)
BARRED = [
    (0x000406CC, ["refarg"], "D117 new helper", "Fable", ""),
    (0x000406CC, ["chk"], "D117 new helper", "Fable", ""),
    (0x000406CC, ["outp"], "D117 new helper", "Fable", ""),
    (0x000406CC, ["box"], "D78 invented type", "Fable", ""),
    (0x000406CC, ["ones3"], "D78 (diagnostic, never kept)", "Fable", "model check: SetState line x4"),
    (0x0002A9F6, ["ctl_drop_null"], "D78 (diagnostic, never kept)", "Fable", "drops the `script &&` guard"),
    (0x0002A9F6, ["createsound", "create_false", "cs_false"], "D78 (diagnostic, never kept)", "Opus",
     "CreateSound last arg true->false"),
    (0x0002A9F6, ["bodies2", "bodies3", "getscript", "fetch"], "D78 callee bodies not in matched code", "Opus",
     "bodies trials 2-3 (GetScript 0x00017B2F, Fetch); trial 1 (matched bodies) was probed: = base"),
    (0x000DE552, ["forceinline", "fi"], "D116/D117 `__forceinline` operators", "both (named as rejected)", ""),
    (0x000DE0F6, ["forceinline", "fi"], "D116/D117 `__forceinline` operators", "both (named as rejected)", ""),
    (0x000DDC1E, ["helper", "inline_op"], "D116/D117 inline-operator helper guard", "-",
     "results_x87.md:86-88: draft depends on it; not probed"),
]
GROUPS = ["asm sqrt (K38)", "zero static (K39)", "D162 co-referrer", "unnamed vtable slot or fold",
          "AsyncFileHandler arity", "non-trivial type", "D116 volatile g_swamp", "ctor or vtable pin unverified (i10)",
          "unnamed callee, datum or funclet", "other"]


def group_of(t, kind=""):
    s = t.lower()
    if "needs objdiff 100" in s:
        return "other", "objdiff below 100 (D123)"
    if "rsqrtss" in s or "inline-asm sqrt" in s:
        return "asm sqrt (K38)", "retail inline-asm rsqrtss sqrt (D116)"
    if "zero d162 static" in s or "k39" in s:
        return "zero static (K39)", "zero D162 static: .bss vs .data"
    if "readasync" in s or "writeasync" in s or "arity" in s:
        return "AsyncFileHandler arity", "callee arity retail 3, PDB 4"
    if "trivial" in s:
        return "non-trivial type", "user Vector4 ctor: Matrix non-trivial"
    if "volatile g_swamp" in s:
        return "D116 volatile g_swamp", "needs volatile g_swamp read (D116)"
    if "const volatile" in s:
        return "other", "needs static const volatile read (D116)"
    if "slot stride" in s:
        return "other", "retail 0xA4 Slot layout (D78)"
    if "co-referrer" in s or "also read by unmatched" in s or "also read by an unmatched" in s:
        return "D162 co-referrer", "D162 static shared, co-referrer unmatched"
    if kind == "wall-vtable-relink":
        return "unnamed vtable slot or fold", "vtable slot unnamed or fold overlap"
    if ("site-corr pin" in s or "provisional pin" in s or "no verified retail va" in s or "pin verified" in s
            or "class v, d153" in s or "corr-verified" in s or "ctor pin" in s):
        return "ctor or vtable pin unverified (i10)", "target pin site-corr or provisional"
    if "funclet" in s or ".text$x" in s:
        return "unnamed callee, datum or funclet", "EH funclet unnamed or interleaved"
    if "??_7" in s and "unpinned" in s:
        return "unnamed vtable slot or fold", "emitted ??_7 unpinned"
    if "unnamed callee" in s or "unnamed .data" in s or "unnamed code target" in s or "unnamed, calls unnamed" in s:
        return "unnamed callee, datum or funclet", "callee or datum unnamed"
    if "d116" in s:
        return "other", "D116 (form not stated in note)"
    if "d78" in s:
        return "other", "D78 barred lever"
    return "other", "unit-coupled guarded callee"


class H(t3.Q):
    pass


# -- planting

def plant(p, st, scr, name, rows, removes=()):
    """rows: dicts va, name, size, kind ('hand' with bullet, or 'fold' symbols_pin row only), before (row text prefix
    to insert before, else append). removes: exact symbols_pin row prefixes dropped. -> verdict per row, other new
    FAIL lines, pin copy path."""
    pr = p.pr
    d = Path(scr) / name
    d.mkdir(parents=True, exist_ok=True)
    pin_l = pr.PIN.read_text(encoding="utf-8").rstrip("\n").split("\n")
    hand_l = pr.HAND.read_text(encoding="utf-8").rstrip("\n").split("\n")
    ev_l = pr.EVID.read_text(encoding="utf-8").rstrip("\n").split("\n") + ["", HEADING,
                                                                              "Scratch trial lines (8.4 T12.c3)."]
    for rm in removes:
        hit = [i for i, x in enumerate(pin_l) if x.startswith(rm)]
        if len(hit) != 1:
            die(f"{name}: remove `{rm[:60]}` matches {len(hit)} rows")
        del pin_l[hit[0]]
    for e in rows:
        tag = HTAG if e["kind"] == "hand" else FTAG
        e["pinrow"] = f"{hx(e['va'])} func 0x{e['size']:X} {e['name']} {tag} disasm-verified"
        if e["kind"] == "hand":
            ev_l.append(e["bullet"])
            hand_l.append("\t".join([hx(e["va"]), e["name"], "func", HTAG, "evidence-found",
                                     f"compiler_pin.md:{len(ev_l)} {HEADING}"]))
        if e.get("before"):
            i = next(k for k, x in enumerate(pin_l) if x.startswith(e["before"]))
            pin_l.insert(i, e["pinrow"])
        else:
            pin_l.append(e["pinrow"])
    pc, hc, ec = d / "symbols_pin.txt", d / "pin_hand.txt", d / "compiler_pin.md"
    pc.write_text("\n".join(pin_l) + "\n", encoding="utf-8", newline="\n")
    hc.write_text("\n".join(hand_l) + "\n", encoding="utf-8", newline="\n")
    ec.write_text("\n".join(ev_l) + "\n", encoding="utf-8", newline="\n")
    base_fail = set(st.row_fail_lines())
    s2 = copy.copy(st)
    s2.hand_path, s2.evid = hc, ec.read_text(encoding="utf-8")
    s2 = s2.replant(pc)
    new_fail = [x for x in s2.row_fail_lines() if x not in base_fail]
    for e in rows:
        line = pin_l.index(e["pinrow"]) + 1
        r = next((r for r in s2.rows if r["line"] == line), None)
        if r is None or r["name"] != e["name"]:
            die(f"{name}: planted row {e['name'][:40]} not found at line {line}")
        f = sorted(set(r["fails"] + [x.split(": ", 1)[-1][:110] for x in new_fail
                                      if hx(e["va"]) in x and e["name"][:20] in x]))
        e["verdict"] = "admitted" if not f else "refused: " + "; ".join(f)
    other = [x for x in new_fail if not any(hx(e["va"]) in x for e in rows)]
    return other, pc


def rows_of(p, pin):
    return hp.rows_of(p, pin)


def held_rows(p, rows, vas):
    """Lane rows whose fail text names one of vas -> {va: fail text}."""
    out = {}
    for va, r in rows.items():
        if r["pass"]:
            continue
        f = p.cand.fails(r)
        if any(f"0x{v:X}".lower() in f.lower() or hx(v).lower() in f.lower() for v in vas):
            out[va] = f
    return out


# -- image helpers

def text_bytes(p):
    """Per-section (VA, bytes) of the retail image (Img.rbytes refuses a range crossing a section end)."""
    out = []
    for sec in p.img.x["sections"]:
        b = p.img.rbytes(sec["virtualAddr"], sec["rawSize"])
        if b:
            out.append((sec["virtualAddr"], b))
    if not out:
        die("no retail section bytes read")
    return out


def call_sites(p, secs, target):
    return [x for lo, b in secs for x in _calls(lo, b, target)]


def _calls(buf_lo, buf, target):
    out = []
    for m in re.finditer(b"\xE8", buf):
        i = m.start()
        if i + 5 > len(buf):
            continue
        rel = int.from_bytes(buf[i + 1:i + 5], "little", signed=True)
        if buf_lo + i + 5 + rel == target:
            out.append(buf_lo + i)
    return out


def abs_refs(secs, va):
    key = va.to_bytes(4, "little")
    return [lo + m.start() for lo, buf in secs for m in re.finditer(re.escape(key), buf)]


def owner(p, va):
    g = [v for v in p.lk.gsize if v <= va < v + p.lk.gsize[v]]
    return max(g) if g else None


def nm(p, va):
    a = [n for n, _w in p.acc(va)]
    return a[0] if a else ("matched " + sorted(p.lk.mva[va])[0] if p.lk.mva.get(va) else "unnamed")


def decode(p, va, n):
    from iced_x86 import Decoder
    return list(Decoder(32, p.img.rbytes(va, n) or b"", ip=va))


def pushes_before(p, fn, call):
    from iced_x86 import Mnemonic
    ins = decode(p, fn, p.lk.gsize[fn])
    k = next(i for i, x in enumerate(ins) if x.ip == call)
    n = 0
    for x in reversed(ins[:k]):
        if x.is_call_near or x.is_call_far or x.is_call_near_indirect:
            break
        if x.mnemonic == Mnemonic.PUSH:
            n += 1
    return n


def ret_imm(p, va):
    from iced_x86 import Mnemonic
    rs = {x.immediate(0) if x.op_count else 0 for x in decode(p, va, p.lk.gsize.get(va) or 0x40)
          if x.mnemonic == Mnemonic.RET}
    return sorted(rs)


# -- the trials and the evidence

def p1_compile(scr):
    """Compile VinceCarryHeavy.cpp with the ctor guard flipped and the ctor declared (scratch spec); read the vtable's
    relocation at +0x00 and the storage class of ??_E/??_G in the object."""
    d = Path(scr) / "p1"
    spec = Path(scr) / "p1_ctor.spec"
    spec.write_text(repr({"base": [
        ("class VinceCarryHeavy : public VinceMain { // NAME: proto-pdb:default.pdb\npublic:\n",
         "class VinceCarryHeavy : public VinceMain { // NAME: proto-pdb:default.pdb\npublic:\n"
         "    VinceCarryHeavy(SwampSceneNode* node);\n"),
        ("class VinceMain : public VinceShared { // NAME: proto-pdb:default.pdb\npublic:\n",
         "class VinceMain : public VinceShared { // NAME: proto-pdb:default.pdb\npublic:\n"
         "    VinceMain(SwampSceneNode* node, int dummy);\n"),
        ("VinceCarryHeavy::VinceCarryHeavy(SwampSceneNode* node)\n{",
         "VinceCarryHeavy::VinceCarryHeavy(SwampSceneNode* node) : VinceMain(node, 0)\n{")]}), encoding="utf-8")
    env = dict(os.environ, MSYS_NO_PATHCONV="1")
    r = subprocess.run([PY, str(REPO / "tools" / "probe_form.py"), VCH_SRC, "--symbol",
                        "??0VinceCarryHeavy@@QAE@PAVSwampSceneNode@@@Z", "--va", "0x00127519", "--at",
                        "VinceCarryHeavy::VinceCarryHeavy(", "--out", str(d.relative_to(REPO)), "--spec", str(spec)],
                       cwd=REPO, capture_output=True, text=True, env=env)
    obj = d / "base.obj"
    if not obj.is_file():
        die(f"P1 compile: no object (probe_form exit {r.returncode}: {r.stdout.strip()[-200:]})")
    import coff_info
    c = coff_info.parse(obj.read_bytes())
    sy = c["symbols"]
    v = next(s for s in sy.values() if s["name"] == "??_7VinceCarryHeavy@@6B@" and s["section"] > 0)
    sec = c["sections"][v["section"] - 1]
    rel = sorted((x["offset"] - v["value"], sy[x["symbol"]]["name"]) for x in sec["relocs"]
                 if x["offset"] >= v["value"])
    fam = {}
    for s in sy.values():
        if s["name"] in ("??_EVinceCarryHeavy@@UAEPAXI@Z", "??_GVinceCarryHeavy@@UAEPAXI@Z"):
            k = ("defined" if s["section"] > 0 else "weak external" if s["class"] == 105 else "external")
            fam.setdefault(s["name"], set()).add(k)
    return dict(slot0=rel[0][1] if rel and rel[0][0] == 0 else None, nslots=len(rel),
                fam={k: sorted(x) for k, x in fam.items()})


def hannah_probe(scr):
    env = dict(os.environ, MSYS_NO_PATHCONV="1")
    res = {}
    for tag in ("base", "dup_head_else"):
        r = subprocess.run([PY, str(REPO / "tools" / "probe_form.py"), HANNAH, "--symbol",
                            "?TimerEvent@HannahMain@@UAEXI@Z", "--va", "0x0002A9F6", "--at",
                            "void HannahMain::TimerEvent(", "--out",
                            str((Path(scr) / "hannah").relative_to(REPO)), "--spec",
                            str(SPECS / "0002A9F6_dup.spec"), "--tags", tag], cwd=REPO, capture_output=True,
                           text=True, env=env)
        m = re.search(rf"== {tag} rc (\d+) .*?\((\d+) B.*normdiff (\d+)", r.stdout)
        if not m:
            die(f"0x0002A9F6 probe {tag}: no result line (exit {r.returncode})")
        res[tag] = dict(rc=int(m.group(1)), size=int(m.group(2)), nd=int(m.group(3)))
    return res


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--scratch", required=True, help="scratch dir under .run/ (created, emptied after)")
    ap.add_argument("--write", action="store_true")
    a = ap.parse_args()
    scr = Path(a.scratch).resolve()
    if REPO / ".run" not in scr.parents:
        die(f"--scratch {scr} is not under {REPO / '.run'}")
    scr.mkdir(parents=True, exist_ok=True)
    try:
        md = run(scr)
    finally:
        for x in scr.iterdir():
            if x.is_dir() and x.name in ("A", "B", "C", "F", "p1", "hannah"):
                shutil.rmtree(x, ignore_errors=True)
            elif x.name == "p1_ctor.spec":
                x.unlink()
    text = "\n".join(md) + "\n"
    if a.write:
        OUT.write_text(text, encoding="utf-8", newline="\n")
        print(f"held: wrote {OUT.relative_to(REPO)}")
    elif not OUT.is_file() or OUT.read_text(encoding="utf-8") != text:
        print(f"held: {OUT.relative_to(REPO)} differs from this run (re-run with --write)")
        for ln in md:
            if ln.startswith(("- verdict", "- sort", "- control", "- group")):
                print(ln)
        sys.exit(1)
    for ln in md:
        if ln.startswith(("- verdict", "- sort", "- control", "- group", "- total")):
            print(ln)


def run(scr):
    import pin_rows as pr
    print("PROGRESS: steps 1/9", flush=True)
    st = pr.state()
    p = H(st)
    lk = p.lk
    E = {}
    # ---- P1
    T = lk.tab(VCH)
    r1 = p.slots.triple(lk, T, VCH, 0x00, P1VA)
    if T["tva"] != VCH7 or r1["c3"] or not (r1["c1"] and r1["c2"]):
        die(f"P1 triple changed: {r1['c1']}{r1['c2']}{r1['c3']}")
    pv1 = T["slots"][0][0]
    pubs1 = sorted(st.pubs.get(pv1, ()))
    if pubs1 != ["??_EVinceCarryHeavy@@UAEPAXI@Z", "??_GVinceCarryHeavy@@UAEPAXI@Z"]:
        die(f"P1 proto publics {pubs1}")
    gname = pubs1[1]
    ln1 = st.procs.get(pv1)
    E["p1"] = dict(pv=pv1, pubs=pubs1, ln=ln1, acc=p.acc(P1VA), held=sorted(lk.name_vas(gname) | lk.name_vas(pubs1[0])),
                   route=lk.func_route(gname, P1VA), gsize=lk.gsize.get(P1VA),
                   meq=p.img.match(pv1, P1VA, ln1) is not None, c1d=r1["c1d"], c2d=r1["c2d"], c3d=r1["c3d"])
    print("PROGRESS: steps 2/9", flush=True)
    E["p1"]["cc"] = p1_compile(scr)
    # ---- P2
    T2 = lk.tab(ACT)
    r2 = p.slots.triple(lk, T2, ACT, 0x04, P2VA)
    aname = "?TestActivate@ActivatorMain@@UBE_NXZ"
    pv2 = sorted(st.byname.get(aname, ()))
    if T2["tva"] != ACT7 or r2.get("fold") != aname or len(pv2) != 1:
        die(f"P2 evidence changed: fold {r2.get('fold')}, proto VAs {len(pv2)}")
    pv2 = pv2[0]
    ln2 = st.procs.get(pv2)
    E["p2"] = dict(pv=pv2, npub=len(st.pubs.get(pv2, ())), ln=ln2, meq=p.img.match(pv2, P2VA, ln2) is not None,
                   acc=[n for n, _w in p.acc(P2VA)], held=sorted(lk.name_vas(aname)), c3d=r2["c3d"])
    # ---- P3
    E["p3"] = []
    secs = text_bytes(p)
    for va, what, pfold, mva in P3:
        pubs = sorted(st.pubs.get(pfold, ()))
        sl = [n for n in pubs if "USlot@LevelLoader" in n and n.startswith(f"?{what}@")]
        if len(sl) != 1:
            die(f"P3 {hx(va)}: Slot {what} publics at proto {hx(pfold)}: {len(sl)}")
        calls = call_sites(p, secs, va)
        callers = sorted({owner(p, c) for c in calls if owner(p, c) is not None})
        E["p3"].append(dict(va=va, what=what, name=sl[0], pfold=pfold, npub=len(pubs), mva=mva,
                            acc=[n for n, _w in p.acc(va)], held=sorted(lk.name_vas(sl[0])),
                            gsize=lk.gsize.get(va), mapinfo=[n for n, _w in p.acc(mva)],
                            meq_retail=p.img.match(pfold, va, st.procs.get(pfold) or 0x18) is not None,
                            meq_mapinfo=p.img.match(pfold, mva, st.procs.get(pfold) or 0x18) is not None,
                            ncalls=len(calls), callers=[(c, nm(p, c)) for c in callers]))
    # ---- P4
    T4 = lk.tab(FFC)
    r4 = p.slots.triple(lk, T4, FFC, 0x24, P2VA)
    E["p4"] = dict(c1d=r4["c1d"], c2d=r4["c2d"], c3d=r4["c3d"], rt=T4["rt"], np=len(T4["slots"]),
                   base=[(tn, lk.tab(tn)["rt"], len(lk.tab(tn)["slots"]),
                          lk.tab(tn)["rslots"][9] if lk.tab(tn)["rt"] > 9 else None)
                         for tn in ("FireFlyNode", "SwampSceneNode")])
    print("PROGRESS: steps 3/9", flush=True)
    # ---- trials
    g = p.lk.gsize
    sz1 = g.get(P1VA) or ln1
    p1b = (f"- `{gname}` {hx(P1VA)} (size 0x{sz1:X}; D140): retail ??_7VinceCarryHeavy@@6B@ {hx(VCH7)} slot 0 "
           f"(+0x00); slot counts {r1['c2d']}; proto slot target {hx(pv1)} holds 2 publics (??_E, ??_G).")
    ctl3b = (f"- `{pubs1[0]}` {hx(P1VA)} (size 0x{sz1:X}; D140): retail ??_7VinceCarryHeavy@@6B@ {hx(VCH7)} slot 1 "
             f"(+0x04); planted wrong slot (control).")

    def alias_b(n, va, cited=None):
        return (f"- `{n}` {hx(cited or va)} (size 0x{ln2:X}; D103 fold alias, C0130): proto PDB public at proto "
                f"{hx(pv2)} ({E['p2']['npub']} publics incl. this one, proc length 0x{ln2:X}), that proto body "
                f"masked-equal to retail {hx(cited or va)}; row inserted before ?TestActivate@RidesCannonMain@@UBE_NXZ "
                f"(C0199); D103/C0130.")
    before = f"{hx(P2VA)} func 0x3 ?TestActivate@RidesCannonMain@@UBE_NXZ "
    p3rows = []
    for e in E["p3"]:
        p3rows.append(dict(va=e["va"], name=e["name"], size=e["gsize"] or 0x18, kind="hand", bullet=(
            f"- `{e['name']}` {hx(e['va'])} (size 0x{(e['gsize'] or 0x18):X}; caller correspondence, C0517 stride): "
            f"proto fold {hx(e['pfold'])} of {e['npub']} publics (Slot, MapInfo); retail split: this body divides by "
            f"the retail Slot stride 0xA4; callers {', '.join(hx(c) for c, _n in e['callers'])}.")))
    A = [dict(va=P1VA, name=gname, size=sz1, kind="hand", bullet=p1b, tag="P1 D140 hand slot line"),
         dict(va=P2VA, name=aname, size=ln2, kind="hand", bullet=alias_b(aname, P2VA), before=before,
              tag="P2 D103 fold-alias hand line")] + [dict(r, tag=f"P3 {r['name'][1:5]} caller-corr hand line")
                                                       for r in p3rows]
    ctl = [dict(va=P2VA, name="?TestActivate@ChopperMain@@UBE_NXZ", size=ln2, kind="hand", before=before,
                bullet=alias_b("?TestActivate@ChopperMain@@UBE_NXZ", P2VA, P2VA + 1),
                tag="control wrong VA in a non-slot bullet", want="hand-va-not-in-evidence"),
           dict(va=P2VA, name="?TestActivate@HammersMain@@UBE_NXZ", size=ln2, kind="hand", before=before,
                bullet=alias_b("?TestActivate@CymbalMonkeyMain@@UBE_NXZ", P2VA),
                tag="control name missing from its bullet", want="hand-name-not-in-evidence"),
           dict(va=P1VA, name=pubs1[0], size=sz1, kind="hand", bullet=ctl3b, tag="control wrong slot",
                want="hand-va-cited-slot")]
    print("PROGRESS: steps 4/9", flush=True)
    otherA, pcA = plant(p, st, scr, "A", A + ctl)
    for c in ctl:
        if not c["verdict"].startswith("refused") or c["want"] not in c["verdict"]:
            die(f"{c['tag']}: {c['verdict'][:160]} (want {c['want']}): the replant does not read the copies")
    B = [dict(va=P1VA, name=n, size=sz1, kind="fold", tag=f"P1 D156 fold-alias row {n[:4]}") for n in pubs1]
    otherB, _pcB = plant(p, st, scr, "B", B)
    C = [dict(r, tag=f"P3 {r['name'][1:5]} caller-corr hand line, P1/P2 absent") for r in copy.deepcopy(p3rows)]
    otherC, _pcC = plant(p, st, scr, "C", C)
    print("PROGRESS: steps 5/9", flush=True)
    # rows freed at pin level: A's admitted real lines only (controls and refused lines removed)
    keep = [e for e in B + A[1:] if e["verdict"] == "admitted"]  # P1 by its ruled form (D156 rows), not the D140 hand line
    otherF, pcF = plant(p, st, scr, "F", [dict(e) for e in keep]) if keep else ([], None)
    before_rows = rows_of(p, None)
    after_rows = rows_of(p, pcF) if pcF else before_rows
    print("PROGRESS: steps 6/9", flush=True)
    freed = sorted(v for v, r in after_rows.items() if r["pass"] and v in before_rows and not before_rows[v]["pass"])
    lost = sorted(v for v, r in after_rows.items() if not r["pass"] and v in before_rows and before_rows[v]["pass"])
    carriers = {0x00127519: "P1", 0x00107F5C: "P2", 0x00107FBF: "P2", 0x000C8A93: "P4", 0x000C8A19: "P4",
                0x001075F7: "P3"}
    for e in E["p3"]:
        for c, _n in e["callers"]:
            carriers.setdefault(c, "P3")
    hold_by = held_rows(p, before_rows, [P1VA, P2VA] + [v for v, *_ in P3] + [D162KEY])
    # ---- 2A9F6
    hp_res = hannah_probe(scr)
    print("PROGRESS: steps 7/9", flush=True)
    rte = [x for x in decode(p, 0x0002A9F6, 333) if x.is_call_near]
    rtn = {}
    for x in rte:
        rtn.setdefault(x.near_branch_target, []).append(x.ip)
    reg = {t: ips for t, ips in rtn.items() if any("RegisterTimerEvent" in n for n, _w in p.acc(t))}
    idle = []
    for v, n in IDLE:
        refs = abs_refs(secs, v)
        own = sorted({owner(p, x) for x in refs} - {None})
        idle.append((v, n, len(refs), [(o, nm(p, o), bool(lk.mva.get(o))) for o in own]))
    # ---- rule walls
    print("PROGRESS: steps 8/9", flush=True)
    notes = tomllib.loads((REPO / "config" / "pool_notes.toml").read_text(encoding="utf-8"))
    flat = {}

    def walk(d):
        for k, v in d.items():
            if isinstance(v, dict):
                walk(v)
            elif isinstance(v, list) and len(v) == 2 and all(isinstance(x, str) for x in v):
                flat[k] = v
    walk(notes)
    walls = []
    for k, (kind, txt) in flat.items():
        segs = [s.strip() for s in txt.split(" · ")]
        va = int(k, 16) if re.fullmatch(r"0x[0-9A-Fa-f]{8}", k) else None
        if va is None:
            m = re.search(r"\(0x([0-9A-F]{8})", txt)
            va = int(m.group(1), 16) if m else None
        rw84 = [s for s in segs if s.startswith("8.4") and "cause: rule wall" in s]
        src = "T10" if va in T10_WALLS else "8.4" if rw84 else None
        if not src:
            continue
        seg = rw84[-1] if rw84 else segs[-1]
        grp, why = group_of(seg if src == "8.4" else txt, kind)
        walls.append(dict(key=k, va=va, kind=kind, src=src, seg=seg, grp=grp, why=why, stale=stale(p, va, seg, grp, k)))
    walls.sort(key=lambda w: (GROUPS.index(w["grp"]), w["va"] or 0))
    if sum(w["src"] == "T10" for w in walls) != 15:
        die(f"T10 rule walls found {sum(w['src'] == 'T10' for w in walls)} of 15")
    # ---- arity
    from iced_x86 import FlowControl as FC, Mnemonic as Mn, OpKind as OK
    ar = []
    for va, n in ASYNC:
        names = [x for x, _w in p.acc(va)]
        pnames = sorted(x for x in st.byname if x.startswith(f"?{n}@AsyncFileHandler@@"))
        pdb = None
        for x in pnames:
            try:
                pdb = p.t16.arg_bytes(x)[0]
            except Exception:  # noqa: BLE001 - a name the sizer cannot read stays unknown
                pass
        cs = call_sites(p, secs, va)
        caller = {0x00037213: 0x000371D5, 0x00037237: 0x000371F4}[va]
        pc = []
        k, entry = 0, True  # the entry run of register pushes is the prologue's saves, not arguments
        for x in decode(p, caller, p.lk.gsize.get(caller) or 0x20):
            if x.mnemonic == Mn.PUSH and entry and x.op0_kind == OK.REGISTER:
                continue
            entry = False
            if x.mnemonic == Mn.PUSH:
                k += 1
            elif x.flow_control in (FC.CALL, FC.INDIRECT_CALL):
                pc.append((caller, k, "indirect" if x.flow_control == FC.INDIRECT_CALL else "direct"))
                k = 0
        ar.append(dict(va=va, n=n, names=names, pnames=pnames, ret=ret_imm(p, va), pdb=pdb, calls=len(cs), pc=pc))
    print("PROGRESS: steps 9/9", flush=True)
    return render(p, E, A, ctl, B, C, otherA, otherB, otherC, otherF, freed, lost, carriers, before_rows, after_rows,
                  hold_by, hp_res, reg, idle, walls, ar)


def stale(p, va, seg, grp, key):
    """The note's blocker re-checked at HEAD where it names VAs: -> (verdict, check text). VAs from the need clause,
    else the whole clause; the key's own VA and the D162 statics themselves are skipped."""
    statics = {0x00204D4C, 0x001CC70C, 0x001CC710, 0x001CFFEC, 0x001C8328, 0x00238C20, 0x00239964}
    tail = re.split(r"need[s:]?", seg, maxsplit=1)

    def vas_in(z):
        vs = [int(x, 16) for x in re.findall(r"0x([0-9A-Fa-f]{6,8})\b", z)]
        return [v for v in dict.fromkeys(vs) if v != va and 0x10000 <= v < 0x300000 and v not in statics]
    vas = vas_in(tail[1]) if len(tail) > 1 else []
    vas = vas or vas_in(seg)
    if grp in ("asm sqrt (K38)", "zero static (K39)", "non-trivial type", "D116 volatile g_swamp", "other"):
        return "not checkable", "the blocker is a rule or a form, not a missing name"
    if not vas:
        return "not checkable", "no VA in the note's 8.4 clause"
    lk = p.lk
    cls = set(re.findall(r"\?\?_[GE7]([A-Za-z]\w*?)(?:@@|\b)|\?\w+@(\w+)(?:@@| alias)",
                         tail[1] if len(tail) > 1 else seg))
    cls = {a or b for a, b in cls} - {"std"}
    if not cls:
        m = re.match(r"\?\?[0-9_][A-Z]?(\w+?)@@", key if not key.startswith("0x") else nm(p, va))
        cls = {m.group(1)} if m else set()
    parts, ok = [], []
    for v in vas:
        rows = lk.s.by_row_va.get(v, ())
        st_ = sorted({r["status"] for r in rows})
        names = [n for n, _w in p.acc(v)]
        matched = bool(lk.mva.get(v))
        if grp == "D162 co-referrer":
            good = matched
            parts.append(f"{hx(v)} {'matched' if matched else 'unmatched'}")
        elif grp == "ctor or vtable pin unverified (i10)":
            good = bool(st_) and all(x in ("corr-verified", "disasm-verified") for x in st_)
            parts.append(f"{hx(v)} {'/'.join(st_) or ('named, no pin row' if names else 'no row')}")
        elif grp == "unnamed vtable slot or fold" and cls:
            good = any(f"@{c}@@" in n or n.startswith((f"??_G{c}@@", f"??_E{c}@@", f"??_7{c}@@")) for n in names
                       for c in cls)
            parts.append(f"{hx(v)} {'named for ' + '/'.join(sorted(cls)) if good else 'not named for ' + '/'.join(sorted(cls))}")
        else:
            good = bool(names) or matched
            parts.append(f"{hx(v)} {'named' if names else 'matched' if matched else 'unnamed'}")
        ok.append(good)
    return ("STALE (need met at HEAD; the row's own gate not re-run)" if all(ok) else "holds"), "; ".join(parts)


def render(p, E, A, ctl, B, C, otherA, otherB, otherC, otherF, freed, lost, carriers, before_rows, after_rows, hold_by,
           hp_res, reg, idle, walls, ar):
    rs = lambda rows, v: hp.rstate(p, rows, v)  # noqa: E731
    e1, e2, e4 = E["p1"], E["p2"], E["p4"]
    vd = {e["tag"]: e["verdict"] for e in A + ctl + B + C}
    out = ["# 8.4 T12.c3 packet K41 on: held pins, the kept form, barred levers, rule walls", "",
           "Generated by `PY docs/evidence/gen8/packet_8.4/held.py --scratch <scratch dir> --write` (checks itself "
           "without --write). Nothing applied (R1145): every line below was planted on scratch copies of "
           "symbols_pin.txt, pin_hand.txt and compiler_pin.md (deleted after). Names, VAs and counts only (D46).", "",
           "## Replant controls (C0514: the replant reads the copies)"]
    for c in ctl:
        out.append(f"- control {c['tag']}: `{c['name']}` {hx(c['va'])} -> {c['verdict']}")
    out += [f"- new FAIL lines naming no planted VA: trial A {len(otherA)}, B {len(otherB)}, C {len(otherC)}, "
            f"admitted-only F {len(otherF)}", ""]
    # P1
    cc = e1["cc"]
    out += [f"## P1 {hx(P1VA)} slot +0x00 of ??_7VinceCarryHeavy@@6B@ {hx(VCH7)}",
            f"- retail: slot +0x00 target {hx(P1VA)}, Ghidra size "
            f"{('0x%X' % e1['gsize']) if e1['gsize'] else '-'}; accepted names there {len(e1['acc'])}; "
            f"(i) {e1['c1d'][:150]}; (ii) {e1['c2d']}",
            f"- proto: slot target {hx(e1['pv'])} (proc length 0x{e1['ln']:X}) holds 2 publics {', '.join(e1['pubs'])}; "
            f"masked-equal to retail {'y' if e1['meq'] else 'n'}; func route for ??_G: {e1['route'][:120]}",
            f"- our compiler (probe_form compile of VinceCarryHeavy.cpp, ctor guard flipped and declared, scratch): "
            f"??_7VinceCarryHeavy@@6B@ has {cc['nslots']} slot relocations; +0x00 -> `{cc['slot0']}`; in the object "
            + "; ".join(f"`{k}` {'/'.join(v)}" for k, v in sorted(cc["fam"].items())),
            "- reading: the two proto publics are one body because cl emits ??_E as a weak external defaulting to "
            "??_G (no vector delete needed), not an identical-code fold of two functions; the slot names ??_E, the "
            "body is ??_G",
            f"- ruled form tried: D140 hand slot line `??_G` -> {vd['P1 D140 hand slot line']}",
            f"- ruled form tried: D156 fold-alias rows (??_E and ??_G, tag {FTAG}) -> "
            f"??_E {vd['P1 D156 fold-alias row ??_E']}; ??_G {vd['P1 D156 fold-alias row ??_G']}",
            "- reading: D140 (iii) fails (2 publics) and D140 keeps a proto fold held, so the D140 hand line, though "
            "the tool admits it, is not the ruled form; D156 is: it names a class's ??_G/??_E at a fold VA from its "
            "accepted ??_7 slot 0 by the callee byte check, and here the ??_7 is corr-verified, the body is equal and "
            + ("both D156 rows are admitted on scratch: no ruling needed, a pin pass writes the two fold-alias rows"
               if vd['P1 D156 fold-alias row ??_E'] == vd['P1 D156 fold-alias row ??_G'] == 'admitted'
               else "the D156 rows are refused (above): a ruling would be needed"),
            f"- carrier ??0VinceCarryHeavy 0x00127519: {rs(before_rows, 0x00127519)} -> {rs(after_rows, 0x00127519)} "
            "(the row is undrafted; its wall is relink of the vtable, which a pin pass alone does not show)",
            "- silent residue (R1365): the gate's relink resolves ??_E through the weak external to the ??_G "
            "symbol; a wrong body at the slot shows as bytes once the ctor's ??_G matches; a ??_E/??_G name swap is "
            "never caught (both resolve to the same body)", ""]
    # P2
    out += [f"## P2 `?TestActivate@ActivatorMain@@UBE_NXZ` {hx(P2VA)} slot +0x04 of ??_7ActivatorMain@@6B@ {hx(ACT7)}",
            f"- retail: {hx(P2VA)} carries {len(e2['acc'])} accepted names ({', '.join(x.split('@')[1] for x in e2['acc'])}); "
            f"the name is held at {', '.join(hx(v) for v in e2['held']) or 'no VA'}",
            f"- proto: public at fold {hx(e2['pv'])} ({e2['npub']} publics), proc length 0x{e2['ln']:X}; masked-equal to "
            f"retail {'y' if e2['meq'] else 'n'}; D140 (iii): {e2['c3d'][:110]}",
            f"- form: D103/C0130 fold-alias hand line, the form T3 entered for PotionOfKnowledge -> "
            f"{vd['P2 D103 fold-alias hand line']}",
            f"- carriers: ??0ActivatorMain 0x00107F5C {rs(before_rows, 0x00107F5C)} -> {rs(after_rows, 0x00107F5C)}; "
            f"0x00107FBF {rs(before_rows, 0x00107FBF)} -> {rs(after_rows, 0x00107FBF)}",
            "- silent residue: a 3-byte constant-return body fold; any of the 18 publics' bytes are the same, so a "
            "wrong class name is never caught by bytes; relink resolves the slot by name", ""]
    # P3
    out.append("## P3 vector<LevelLoader::Slot> size and capacity (retail split of the proto fold)")
    for e in E["p3"]:
        tag = f"P3 {e['name'][1:5]} caller-corr hand line"
        out += [f"- {hx(e['va'])} `{e['name'][:40]}...` ({e['what']}): Ghidra size "
                f"{('0x%X' % e['gsize']) if e['gsize'] else '-'}; accepted names {len(e['acc'])}; name held at "
                f"{', '.join(hx(v) for v in e['held']) or 'no VA'}; proto fold {hx(e['pfold'])} ({e['npub']} publics) "
                f"masked-equal to this body {'y' if e['meq_retail'] else 'n'}, to the MapInfo copy {hx(e['mva'])} "
                f"{'y' if e['meq_mapinfo'] else 'n'} (named {len(e['mapinfo'])}); direct calls {e['ncalls']} from "
                + (", ".join(f"{hx(c)} {n[:50]}" for c, n in e["callers"]) or "none"),
                f"  - verdict hand line beside P1/P2 (trial A): {vd[tag]}",
                f"  - verdict hand line alone (trial C): {vd[tag + ', P1/P2 absent']}"]
    out += ["- evidence class: caller correspondence plus element stride (C0517), the class of the 8.3 T10 hand line "
            "for Slot `_Buy` 0x001030F8 (compiler_pin.md:873); the proto fold body matches the MapInfo copy, not "
            "this one, so bytes never pick the Slot name",
            "- silent residue: a Slot/MapInfo swap at the two split copies is caught only by the stride once a caller "
            "matches (C0517); our Slot is declared 0x8C (slot_stride_8.4.md), so a caller drafted on it fails the gate "
            "until the 0xA4 layout lands", ""]
    # P4
    out += [f"## P4 slot +0x24 of ??_7FireFlyNodeClone@@6B@ {hx(FFC7)}",
            f"- retail table {e4['rt']} slots, proto {e4['np']}: (ii) {e4['c2d']}; (iii) {e4['c3d']}; (i) "
            f"{e4['c1d'][:160]}",
            "- bases: " + "; ".join(f"??_7{n} retail {rt} slots, proto {np_}, retail +0x24 "
                                    f"{hx(t) if t else '-'} ({nm(p, t) if t else '-'})" for n, rt, np_, t in e4["base"]),
            f"- reading: +0x24 is a virtual retail added in FireFlyNode (FireFlyNode proto 9 slots, retail 10; "
            f"SwampSceneNode 9 in both); FireFlyNodeClone's override is the 3-byte fold {hx(P2VA)}; no proto public "
            "names the slot; nothing planted (D78; D140: a retail-only target gets no name)",
            f"- carriers 0x000C8A93 {rs(before_rows, 0x000C8A93)}, 0x000C8A19 {rs(before_rows, 0x000C8A19)}; also "
            "blocked by the table's class V refusal (slot counts differ)", ""]
    # P5
    out += [f"## P5 {hx(D162KEY)} `_JIMMY_CHECKTIME_MAX` (D162 rider)",
            "- notes found (retriever-code, checked at the cited lines): census_8.2_keys.md:481 = census_8.3_keys.md:468 "
            "`new-class / no-public/data-name: no-public in .rdata; proto non-public data`; packet_8.3/statics.md:23 "
            "(U key, CrawdadJimmys.obj) and :92 (a referring site with no protoTarget). rules/D162.md:7 does not name "
            "its two notes; these are the only ones in scope",
            "- conflict: none in name, unit or section; what is missing is the rider's own step: no initial-bytes "
            "comparison bullet exists for this key (its siblings 0x001C8324, 0x001C8328 have one, compiler_pin.md:876-877)",
            f"- rows holding on it: " + (", ".join(f"{hx(v)}" for v, f in sorted(hold_by.items()) if "1C8330" in f.upper())
                                         or "none in the lane"),
            "- verdict: no line planted (the rider holds it until reconciled); smallest step: the D162 initial-bytes "
            "scan for this one key written as its bullet; no ruling needed if it agrees", ""]
    # sort
    p1ok = vd['P1 D156 fold-alias row ??_E'] == vd['P1 D156 fold-alias row ??_G'] == 'admitted'
    p2ok = vd['P2 D103 fold-alias hand line'] == 'admitted'
    p3v = {e["what"]: vd[f'P3 {e["name"][1:5]} caller-corr hand line, P1/P2 absent'] for e in E['p3']}
    adm = ([f"P1 (D156 fold-alias rows ??_E and ??_G)"] if p1ok else []) + (
        ["P2 (D103 fold-alias hand line)"] if p2ok else []) + [
        f"P3 {w} (caller-correspondence hand line)" for w, v in p3v.items() if v == "admitted"]
    rul = ([] if p1ok else ["P1"]) + ([] if p2ok else ["P2"]) + [
        f"P3 {w} ({v}: no proto site agrees at the retail copy, the proto fold's sites land on the MapInfo copy; "
        "pin_rows' only exemption is pin_accepted.txt for ??_C@/__real@ names, so it needs a ruling on a "
        "caller-plus-stride line against conflicting fold sites, or a caller site that agrees)"
        for w, v in p3v.items() if v != "admitted"]
    out += ["## Sort",
            "- sort admitted today by an existing form (pin pass only): " + ("; ".join(adm) or "none"),
            "- sort needs a ruling: " + ("; ".join(rul) or "none"),
            "- sort no evidence: P4 (retail-added slot); P5 held by its rider (an initial-bytes scan, not a ruling)", "",
            "## Rows at pin level (candidates.compute; admitted lines replanted alone: P1 as the D156 rows, P2, admitted P3)",
            f"- rows held -> pass {len(freed)}: " + (", ".join(f"{hx(v)} ({carriers.get(v, '-')})" for v in freed) or "none"),
            f"- rows pass -> held {len(lost)}: " + (", ".join(hx(v) for v in lost) or "none"),
            "- carriers: " + "; ".join(f"{hx(v)} {k} {rs(before_rows, v)} -> {rs(after_rows, v)}"
                                        for v, k in sorted(carriers.items())),
            "- reading: the carriers already pass candidates (their walls are relink of the vtable or undrafted "
            "bodies, which a pin pass does not show); rows freed at pin level are the count above", ""]
    # 2A9F6
    b, d = hp_res["base"], hp_res["dup_head_else"]
    out += ["## 0x0002A9F6 HannahMain::TimerEvent `dup_head_else` (kept form)",
            f"- HEAD probe (probe_form, spec 0002A9F6_dup.spec): base va_dis rc {b['rc']}, normdiff {b['nd']}, "
            f"{b['size']} B; dup_head_else va_dis rc {d['rc']} ({'no difference' if d['rc'] == 0 else 'differs'}), "
            f"normdiff {d['nd']} (the 3 `push <string>` floor), {d['size']} B; ledger T11.1 line (attempts-8.4.jsonl:114) "
            "100 + bytes match; Hannah.cpp unchanged since (last commit c01f4bca8, before the ledger line)",
            "- form in words: in the TIMER_TIMESUP arm the first test `if (script && name == \"vinceswing\")` is split into "
            "`if (script) { if (name == \"vinceswing\") {...} } else { RegisterTimerEvent(TIMER_TIMESUP, 1.0f, false); "
            "break; }`: the call the later else-arm makes for a null script is written a second time, as the else "
            "of the null test; behaviour is unchanged",
            f"- retail bytes: calls to RegisterTimerEvent in the body {sum(len(v) for v in reg.values())} at "
            + ", ".join(f"+0x{ip - 0x0002A9F6:X}" for ips in reg.values() for ip in ips)
            + "; ours under the form is byte-equal, so the duplicate leaves no second call: cl merges the two "
            "identical blocks after allocation; a compiler-steering form, not observable in retail",
            "- nearest CONVENTIONS §4 entry: a `!FAKE` construct of kind `c2 register allocation` / `c2 block layout` "
            "with instrument `reordered statement`; not on the list because §4 names dummy locals, temporaries, "
            "reordered statements, casts and split expressions, never a duplicated call; landed precedent at HEAD: "
            "0x000D1A27 FireFlyResource (C0549) keeps duplicated zero stores plus a redundant else test under "
            "`!FAKE: c2 block layout`",
            "- 0x0002A4ED HannahMain::SetState (C0520 screen of its D162 statics, absolute references in the image): "
            + "; ".join(f"{n} {hx(v)} refs {k} in " + ", ".join(f"{hx(o)} {nmx[:40]} ({'matched' if m_ else 'unmatched'})" for o, nmx, m_ in own)
                        for v, n, k, own in idle),
            "  - with 0x0002A9F6 matched no other unmatched referrer remains, so SetState's co-referrer wall clears; "
            "SetState itself is undrafted (0 attempts), so the scratch confirmation is the screen, not a relink",
            "- 0x000BD419 `reuse`: best reuse2/reuse3 normdiff 6->14, hidden 5->0, frame 0x34->0x30 (retail), a 3-slot "
            "permutation left; did not match (results_stack.md:10-24)",
            "- 0x000406CC `split_kill`: 110/5/469 = base (copy still folded); did not match (results_register.md:27-34)",
            ""]
    # barred
    out.append("## Levers a rule barred in T11 (tried = a spec tag in wall_specs_8.4/ carries it)")
    tags = {}
    for f in SPECS.glob("*.spec"):
        for t in re.findall(r"'([A-Za-z0-9_]+)': \[", f.read_text(encoding="utf-8")):
            tags.setdefault(f.name[:8].upper(), set()).add(t.lower())
    nb = 0
    for va, tg, rule, who, note in BARRED:
        tried = any(t in tags.get(f"{va:08X}", set()) for t in tg)
        nb += 1
        out.append(f"- {hx(va)} `{tg[0]}`: {rule}; thinker {who}; tried {'y' if tried else 'n'}"
                   + (f"; {note}" if note else ""))
    out += [f"- total barred {nb}; probed as a diagnostic 0 (no spec tag carries any of them)", ""]
    # walls
    out.append("## Rule walls (T10's 15 + notes whose rule-wall clause was filed in 8.4)")
    for gname in GROUPS:
        ws = [w for w in walls if w["grp"] == gname]
        if not ws:
            continue
        out.append(f"### {gname} ({len(ws)})")
        for w in ws:
            nm_ = nm(p, w["va"]) if w["va"] else w["key"]
            out.append(f"- {hx(w['va']) if w['va'] else w['key'][:30]} {nm_[:60]} [{w['src']}]: {w['why']}; "
                       f"stale check: {w['stale'][0]} ({w['stale'][1][:150]})")
    out.append("")
    for gname in GROUPS:
        n = sum(w["grp"] == gname for w in walls)
        if n:
            out.append(f"- group {gname}: {n}")
    out += [f"- total rule walls {len(walls)} (T10 {sum(w['src'] == 'T10' for w in walls)}, 8.4 "
            f"{sum(w['src'] == '8.4' for w in walls)}); stale {sum(w['stale'][0].startswith('STALE') for w in walls)}", ""]
    # arity
    out.append("## AsyncFileHandler arity (0x000371D5, 0x000371F4)")
    for x in ar:
        out.append(f"- {x['n']} {hx(x['va'])}: accepted names {', '.join(x['names']) or 'none'}; retail ret imm "
                   f"{x['ret']}; proto public {', '.join(x['pnames']) or 'none'}, arg bytes by its mangling {x['pdb']}; direct calls "
                   f"to it {x['calls']} (a virtual); in the wall row "
                   + ", ".join(f"{hx(o)} {kd} call after {k} argument pushes (prologue saves skipped)" for o, k, kd in x["pc"]))
    out.append("- vs the held facts (retail pops 12, PDB names say 16, callers push 3): "
               + ("unchanged at HEAD" if all(x["ret"] == [12] and x["pdb"] == 16 and any(k == 3 for _o, k, _d in x["pc"])
                                             for x in ar) else "DIFFERS at HEAD (see above)"))
    return out


if __name__ == "__main__":
    main()
