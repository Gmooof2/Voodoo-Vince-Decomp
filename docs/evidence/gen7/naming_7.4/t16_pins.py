"""7.4 T16.c1 (V7.4-R1 K13, R2 K15, R8 K23, R9 K24, R11 K14/K18; D140/D158, D156, D152, D78): the ruled and
route-admitted pin edits for one re-cut, and K13's two hold-checks (plan note R1209).

K13 lines come from slots.md "## d140" (this folder). Before a line is written:
  callee-pop  every `ret`/`ret imm16` reached by recursive descent of the retail body [VA, VA+size) pops the argument
              bytes of the prototype public's decorated name (thiscall: `this` in ecx, not popped). A body with no
              `ret` reached (tail jmp) is noted, not held. The arg sizer is cross-checked against the prototype
              body's own ret (sizer-disagree is counted; 0 expected).
  better-fit  for a line whose slots.md func-route shows unequal instruction counts or `size-differs`: no other
              prototype function public of the same class (one proto VA, a proc length) has fewer differing
              instructions against the retail body (pin_rows.tokens + difflib, slots.py's func_route measure).
A line failing either is held (not written). Size: pin_size.py `propose` (retail reach + next start), else the
slots.md size if this script's descent audit passes (C0060: end on an instruction boundary, last instruction a ret or
jmp, no direct branch leaving [VA, end)), else held `no-size`. A replaced boundary_ row keeps its own size.

The state is built from `git show HEAD:` copies of symbols_pin.txt and pin_hand.txt written under --work (C0021).
--write applies every item to HEAD's bytes of config/retail/symbols_pin.txt, config/pin_hand.txt and
docs/evidence/compiler_pin.md and writes the tree files (reruns start from HEAD again); --drop VA:name (repeatable)
leaves out a line pin_rows refused. Writes t16_pins.md beside this file. Names, VAs and counts only (D46).
  PY docs/evidence/gen7/naming_7.4/t16_pins.py --work .run/<phase>/t16/c1/work [--write] [--drop 0x<VA8>:<name>]"""
import argparse
import difflib
import re
import subprocess
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[3]
sys.path.insert(0, str(REPO / "tools"))
sys.path.insert(0, str(HERE))
import pin_rows  # noqa: E402
from iced_x86 import Code, Decoder, FlowControl, Mnemonic, OpKind, Register  # noqa: E402

PY = sys.executable
PIN, HAND, EVID = "config/retail/symbols_pin.txt", "config/pin_hand.txt", "docs/evidence/compiler_pin.md"
SLOTS = HERE / "slots.md"
HEADING = "### Hand pins (7.4 T16)"
HAND_TAG = "proto-pdb-public+retail-disasm"
FOLD = "proto-pdb-public+fold-alias+callee-bytes disasm-verified"
CALLEE = "proto-pdb-public+site-corr+callee-bytes disasm-verified"
SAVE = "?Save@{}@@UAE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ"
# K14 (V7.4-K14, R11): (VA, [names in file order; the last is the cut label])
K14 = [(0x00057ACA, ["?Load@GbcmlMain@@UAEXABVBeepTDF@@@Z"]),
       (0x00123C87, [SAVE.format("KillerDilloMain"), SAVE.format("TrainMain")]),  # ChuteKillerDilloMain's (inherited)
       (0x00132407, ["?Activate@TerradactylMain@@UAEXXZ"]),
       (0x001324C5, ["?TimerEvent@RoachMain@@UAEXI@Z"]),
       (0x001324DC, ["?SecondaryAnimationFinished@RoachMain@@UAEXXZ"])]
# K15 (V7.4-K15, R2): (VA, name, class whose table slot holds VA)
K15 = [(0x00051F8C, f"?TestActivate@{c}@@UBE_NXZ", c) for c in
       ("CaptainBrusqueMain", "DollyMain", "GeneratorMain", "RidesCannonMain")]
K15 += [(0x00023083, "?LeavingRegion@BubbaTrapRegionMain@@UAEXPAVSwampSceneNode@@@Z", "BubbaTrapRegionMain"),
        (0x000946F7, "?Load@TrainMain@@UAEXABVBeepTDF@@@Z", "TrainMain")]
# K18 extra (singles.md:47-51): the 4 rows at 0x00136462, VinceWalkOut last
K18_WALK = (0x00136462, 0x2A, ["??_EWalkWayIntactMain@@UAEPAXI@Z", "??_GWalkWayIntactMain@@UAEPAXI@Z",
                               "??_EVinceWalkOut@@UAEPAXI@Z", "??_GVinceWalkOut@@UAEPAXI@Z"])
# K23 (V7.4-K23, R8): (VA, name moved after the last row at the VA, the HEAD row it must follow)
K23 = [(0x00073BE0, "??_GStoreDoorMain@@UAEPAXI@Z", "??_GZombieCryptMain@@UAEPAXI@Z"),
       (0x0003F9AB, "?AnimationFinished@TargetSwitchMain@@UAEXXZ", "?AnimationFinished@RagDollMain@@UAEXXZ"),
       (0x000E2D89, "??_GUIHealthMain@@UAEPAXI@Z", "??_GVoodooShopVinceMain@@UAEPAXI@Z")]
K24 = (0x000C9FDF, "?DestroyAll@RegionManager@@QAEXXZ")


def hx(v):
    return f"0x{v:08X}"


# -- decorated-name argument bytes (MSVC 7.1 member functions; a by-value class/struct arg is unknown -> None)
def _qname(s, i):
    while s[i] != "@":
        if s[i].isdigit():
            i += 1
        elif s.startswith("?$", i):
            i = s.index("@", i + 2) + 1
            targs = []
            while s[i] != "@":
                _, i = _typ(s, i, targs)
            i += 1
        else:
            i = s.index("@", i) + 1
    return i + 1


def _typ(s, i, back):
    st, c = i, s[i]
    if c == "X":
        return 0, i + 1
    if c in "CDEFGHIJKM":
        return 4, i + 1
    if c in "NO":
        return 8, i + 1
    if c.isdigit():
        return (back[int(c)] if int(c) < len(back) else None), i + 1
    if c == "_":
        return (8 if s[i + 1] in "JK" else 4), i + 2
    if c in "PQAB":
        _, i = _typ(s, i + 2, back)  # cv char, then the pointee
        sz = 4
    elif c in "VU":
        i, sz = _qname(s, i + 1), None
    elif c == "W":
        i, sz = _qname(s, i + 2), 4
    else:
        raise ValueError(f"type code {c!r} at {i} in {s}")
    if i - st > 1:
        back.append(sz)
    return sz, i


def arg_bytes(name):
    """-> (bytes the callee pops or None, calling convention char)."""
    m = re.match(r"\?[^?@][^@]*@(?:[^@]+@)+@([A-Z])([AB]?)([AEG])", name)
    if not m:
        raise ValueError(f"not a member public: {name}")
    i, cc = m.end(), m.group(3)
    if name.startswith("?A", i):
        i += 2
    hidden, back = 0, []
    rs, i = _typ(name, i, back)
    if name[m.end():].startswith("?A"):
        hidden = 4  # by-value class return: hidden result pointer
    back = []
    if name[i] == "X":
        tot = 0
    else:
        tot = 0
        while name[i] not in "@Z":
            sz, i = _typ(name, i, back)
            tot = None if sz is None or tot is None else tot + sz
    pops = (tot + hidden) if tot is not None else None
    return (0 if cc == "A" else pops), cc


# -- recursive descent over [va, va+size)
def descend(buf, va, size):
    """-> (ret pops list, reached end, last instruction at end (None when a switch table ends the reach), branches
    leaving [va, va+size), indirect jmps not read as a switch table). A `jmp [r*4+tbl]` with tbl in range reads
    dword entries while each lands in range (pin_size's method) and follows them; the table counts to the reach."""
    work, seen, rets, leave, last, tend, unres = [va], set(), [], [], {}, va, 0
    hi = va + size
    while work:
        ip = work.pop()
        if ip in seen or not va <= ip < hi:
            continue
        d = Decoder(32, buf[ip - va:size], ip=ip)
        while d.can_decode:
            ins = d.decode()
            if ins.ip in seen:
                break
            seen.add(ins.ip)
            last[ins.next_ip] = ins
            if ins.code == Code.INVALID:
                break
            fc = ins.flow_control
            if ins.mnemonic == Mnemonic.RET:
                rets.append(ins.immediate16 if ins.op_count else 0)
                break
            if fc in (FlowControl.UNCONDITIONAL_BRANCH, FlowControl.CONDITIONAL_BRANCH):
                if ins.op0_kind in (OpKind.NEAR_BRANCH32, OpKind.NEAR_BRANCH16):
                    t = ins.near_branch_target
                    (work.append(t) if va <= t < hi else leave.append(t))
                if fc == FlowControl.UNCONDITIONAL_BRANCH:
                    break
            elif fc == FlowControl.INDIRECT_BRANCH:
                tb = ins.memory_displacement
                if ins.memory_index_scale == 4 and ins.memory_base == Register.NONE and va <= tb < hi:
                    k = tb
                    while k + 4 <= hi:
                        x = int.from_bytes(buf[k - va:k - va + 4], "little")
                        if not va <= x < hi:
                            break
                        work.append(x)
                        k += 4
                    tend = max(tend, k)
                else:
                    unres += 1
                break
            elif fc in (FlowControl.INTERRUPT, FlowControl.EXCEPTION):
                break
    end = max(max(last) if last else va, tend)
    return rets, end, last.get(end), leave, unres


def tok_nd(s, p, ln, va, size):
    img = s.img
    pt = pin_rows.tokens(img.pbytes(p, ln), p, img.plo, img.phi)
    rt = pin_rows.tokens(img.rbytes(va, size) or b"", va, img.rlo, img.rhi)
    ops = difflib.SequenceMatcher(None, pt, rt, autojunk=False).get_opcodes()
    return sum(max(i2 - i1, j2 - j1) for tg, i1, i2, j1, j2 in ops if tg != "equal"), len(pt), len(rt)


def pub_cls(n):
    m = re.match(r"\?\?(?:_[GE]|[01])([^@?]+)@", n) or re.match(r"\?[^?@][^@]*@([^@?]+)@", n)
    return m.group(1) if m else None


# -- slots.md "## d140" entries
def k13_lines():
    txt = SLOTS.read_text(encoding="utf-8").splitlines()
    a = txt.index("## d140: proposed pin_hand lines (TAB-separated) and compiler_pin.md bullets (not written to config/)")
    b = next(i for i in range(a + 1, len(txt)) if txt[i].startswith("## "))
    out = []
    for i in range(a + 1, b):
        m = re.match(r"- (\w+) (0x[0-9A-F]{8}): `(0x[0-9A-F]{8})\t([^\t]+)\tfunc\t", txt[i])
        if not m:
            continue
        bl, fr = txt[i + 1].strip(), txt[i + 2].strip()
        sm = re.search(r"\(size (0x[0-9A-F]+);", bl)
        cm = re.search(r"\(proto (\d+), retail (\d+)\)", fr)
        out.append(dict(kind=m.group(1), va=int(m.group(3), 16), name=m.group(4), bullet=bl, route=fr,
                        size=int(sm.group(1), 16) if sm else None,
                        uneq=bool(cm and cm.group(1) != cm.group(2)) or "size-differs" in fr))
    return out


def pin_size(vas):
    p = subprocess.run([PY, str(REPO / "tools" / "pin_size.py"), "propose"] + [hx(v) for v in vas], cwd=REPO,
                       capture_output=True, text=True)
    if p.returncode not in (0, 1):
        sys.exit(f"t16: pin_size rc {p.returncode}: {p.stderr[-300:]}")
    res = {}
    for ln in p.stdout.splitlines():
        f = ln.split()
        if len(f) >= 3 and re.fullmatch(r"0x[0-9A-Fa-f]{8}", f[0]):
            res[int(f[0], 16)] = (int(f[-1], 16) if f[-2] == "size" else None, " ".join(f[2:]))
    return res


def head_bytes(path):
    p = subprocess.run(["git", "show", f"HEAD:{path}"], cwd=REPO, capture_output=True)
    if p.returncode:
        sys.exit(f"t16: git show HEAD:{path} rc {p.returncode}")
    return p.stdout


def vt_slot(s, cls, va):
    for v in sorted({r["va"] for r in s.by_row_name.get(f"??_7{cls}@@6B@", ()) if r.get("va")}
                    | s.sy_name.get(f"??_7{cls}@@6B@", set())):
        for k in range(128):
            b = s.img.rbytes(v + 4 * k, 4)
            if b and int.from_bytes(b, "little") == va:
                return f"retail ??_7{cls}@@6B@ {hx(v)} slot {k} (+0x{4 * k:02X})"
    return f"no retail ??_7{cls}@@6B@ slot holds {hx(va)}"


def check_k13(s, lines, psz):
    img = s.img
    gh = sorted((REPO / "derived" / "ghidra").glob("retail-*/applied/functions.jsonl"))
    starts = {r["va"] for r in s.rows if r.get("va") is not None and r.get("kind") == "func"}
    starts |= {v for v, _n in s.sy_func} | {t["va"] for t in lines}
    if gh:
        import json
        starts |= {int(json.loads(x)["entry"], 16) for x in gh[0].read_text(encoding="utf-8").splitlines() if x}
    starts = sorted(starts)
    for t in lines:
        va, nm = t["va"], t["name"]
        brow = [r for r in s.by_row_va.get(va, ()) if r.get("name", "").startswith("boundary_")]
        t["rows"] = [r for r in s.by_row_va.get(va, ()) if r not in brow]
        t["brow"] = brow[0] if brow else None
        ps, why = psz.get(va, (None, "no answer"))
        notes = []
        if t["brow"] and t["brow"]["size"]:
            size = t["brow"]["size"]
            src = "boundary row"
            if ps and ps != size:
                notes.append(f"pin_size 0x{ps:X} differs from the boundary row 0x{size:X}")
        elif ps:
            size, src = ps, "pin_size"
            if t["size"] and t["size"] != ps:
                notes.append(f"slots.md size 0x{t['size']:X} differs from pin_size")
        elif t["size"]:
            size, src = t["size"], f"slots.md (pin_size {why})"
        else:  # pin_size's rule with the K13 VAs as known starts too: reach end == next start
            n = next((x for x in starts if x > va), None)
            _r, e, li, lv, ind = descend(img.rbytes(va, n - va), va, n - va) if n else (None, None, None, None, 1)
            if e == n:
                size, src = n - va, f"reach to next start {hx(n)} (pin_size {why})"
            elif e and li is not None and li.mnemonic in (Mnemonic.RET, Mnemonic.JMP) and not lv and not ind:
                lm = "ret" if li.mnemonic == Mnemonic.RET else "jmp"
                size, src = e - va, (f"reach end (pin_size {why}; C0060 audit: ends on {lm}, no branch leaves, "
                                     f"no indirect jmp; next start {hx(n)})")
            else:
                size, src = None, f"none (pin_size {why}; reach {hx(e) if e else '-'}, next start {hx(n) if n else '-'})"
        t["fsize"], t["szsrc"], t["hold"] = size, src, []
        if not size:
            t["hold"].append(f"no-size: {src}")
            t["notes"] = notes
            continue
        rets, end, lastins, leave, _u = descend(img.rbytes(va, size), va, size)
        if src != "pin_size":  # C0060 audit
            bad = []
            if end != va + size:
                bad.append(f"reach ends {hx(end)} not {hx(va + size)}")
            if end == va + size and lastins is None:
                pass  # a switch table ends the reach
            elif lastins is None or lastins.mnemonic not in (Mnemonic.RET, Mnemonic.JMP):
                bad.append("last instruction not ret/jmp")
            if leave:
                bad.append(f"branch leaves to {hx(leave[0])}")
            if bad:
                notes.append("size audit: " + "; ".join(bad))
        pops, cc = arg_bytes(nm)
        pv = sorted(s.byname.get(nm, ()))
        p = pv[0] if len(pv) == 1 else None
        ln = s.procs.get(p) if p else None
        prets = descend(img.pbytes(p, ln), p, ln)[0] if ln else []
        t["sizer"] = "agree" if prets and set(prets) == {pops} else (f"disagree proto ret {sorted(set(prets))}"
                                                                     if prets else "no proto ret")
        if not rets:
            t["pop"] = f"no ret reached (args {pops}); unchecked"
        elif pops is None:
            t["pop"] = f"ret {sorted(set(rets))}, args unknown (by-value class)"
            t["hold"].append("callee-pop: args unknown")
        elif set(rets) == {pops}:
            t["pop"] = f"ret {pops} = args {pops}"
        else:
            t["pop"] = f"ret {sorted(set(rets))} != args {pops}"
            t["hold"].append(f"callee-pop: retail ret {sorted(set(rets))}, decorated args {pops}")
        t["fit"] = "-"
        if t["uneq"] and ln:
            own = tok_nd(s, p, ln, va, size)
            cls = pub_cls(nm)
            best = []
            for n2, ps2 in s.byname.items():
                if n2 == nm or pub_cls(n2) != cls or len(ps2) != 1:
                    continue
                p2 = next(iter(ps2))
                l2 = s.procs.get(p2)
                if not l2 or not img.pexec(p2):
                    continue
                nd2, pl2, _rl = tok_nd(s, p2, l2, va, size)
                if nd2 <= own[0]:
                    best.append((nd2, n2, pl2))
            better = sorted(b for b in best if b[0] < own[0])
            ties = sorted(b for b in best if b[0] == own[0])
            t["fit"] = (f"own {own[0]} differing (proto {own[1]}, retail {own[2]}); {cls} publics fitting better "
                        f"{len(better)}, equal {len(ties)}")
            if better:
                b0 = better[0]
                held = sorted({r["va"] for r in s.by_row_name.get(b0[1], ()) if r.get("va")} | s.sy_name.get(b0[1], set())
                              | ({s.matched[b0[1]][0]} if b0[1] in s.matched else set()))
                t["fit"] += (f" (best {b0[1]} {b0[0]} differing, proto {b0[2]} instructions; its retail VAs "
                             f"{' '.join(hx(v) for v in held) or 'none'})")
                t["hold"].append(f"better-fit: {b0[1]} {b0[0]} differing (proto {b0[2]} instructions; held at "
                                 f"{' '.join(hx(v) for v in held) or 'no retail VA'}) vs own {own[0]} "
                                 f"(proto {own[1]}, retail {own[2]})")
        elif t["uneq"]:
            t["hold"].append("better-fit: no proto proc length")
        t["notes"] = notes


# -- K18 (folds.py items, against the state's pins)
def k18_rows(s):
    import folds
    items = [(va, c, rows) for va, cs, rows, _f in folds.S8 for c in cs.split()]
    items += [(va, c, [r]) for va, c, r, *_ in folds.T19]
    out, already, other = [], [], []
    for va, c, rows in items:
        if va is None:
            vt, t, _how, _nm = folds.slot0(s, c, rows[0])
            va = t
        name, _note = folds.own_dtor_public(s, c)
        if va is None or name is None:
            other.append((va, c, "no-va" if va is None else "no-proto-public"))
            continue
        if any(r.get("name") == name for r in s.by_row_va.get(va, ())):
            already.append((va, name))
            continue
        size, szsrc = folds.size_at(s, va, name)
        out.append((va, name, size, szsrc))
    return out, already, other


# -- edits on HEAD bytes
class Pins:
    def __init__(self, pin, hand, evid):
        self.pl = pin.decode().split("\n")
        self.hl = hand.decode().rstrip("\n").split("\n")
        self.el = evid.decode().rstrip("\n").split("\n")
        assert self.pl[-1] == "", "symbols_pin.txt lacks a final newline"
        self.pl.pop()
        self.blocks = {}

    def at(self, va):
        return [i for i, ln in enumerate(self.pl) if ln.startswith(hx(va) + " ")]

    def name_at(self, i):
        return self.pl[i].split()[3]

    def above_last(self, va, ln):
        i = self.at(va)
        if not i:
            return False
        self.pl.insert(i[-1], ln)
        return True

    def after_last(self, va, ln):
        i = self.at(va)
        if not i:
            return False
        self.pl.insert(i[-1] + 1, ln)
        return True

    def block(self, key, header, ln):
        self.blocks.setdefault(key, [header]).append(ln)

    def replace(self, va, old, ln):
        hit = [i for i in self.at(va) if self.name_at(i) == old]
        assert len(hit) == 1, f"{len(hit)} rows {old} at {hx(va)}"
        self.pl[hit[0]] = ln

    def last(self, va, name, follows):
        hit = [i for i in self.at(va) if self.name_at(i) == name]
        assert len(hit) == 1, f"{len(hit)} rows {name} at {hx(va)}"
        tail = self.at(va)[-1]
        assert self.name_at(tail) == follows, f"last row at {hx(va)} is {self.name_at(tail)}, not {follows}"
        ln = self.pl.pop(hit[0])
        self.pl.insert(self.at(va)[-1] + 1, ln)

    def retag(self, va, name, tag):
        hit = [i for i in self.at(va) if self.name_at(i) == name]
        assert len(hit) == 1, f"{len(hit)} rows {name} at {hx(va)}"
        f = self.pl[hit[0]].split()
        self.pl[hit[0]] = " ".join(f[:4] + tag.split())

    def hand(self, va, name, bullet):
        if HEADING not in self.el:
            self.el += ["", HEADING, "Hand lines for 7.4 T16 (V7.4-R1 K13 slot names by position, D140/D158; V7.4-R2 "
                        "K15 short-stub aliases). Addresses, names and counts only, no bytes (D46)."]
        self.el.append(bullet)
        self.hl.append(f"{hx(va)}\t{name}\tfunc\t{HAND_TAG}\tevidence-found\tcompiler_pin.md:{len(self.el)} {HEADING}")

    def bytes(self):
        pl = list(self.pl)
        for key in sorted(self.blocks):
            hdr, *rows = self.blocks[key]
            pl += [hdr] + sorted(rows, key=lambda r: r.split()[0]) if key != "k14" else [hdr] + rows
        return ("\n".join(pl) + "\n").encode(), ("\n".join(self.hl) + "\n").encode(), ("\n".join(self.el) + "\n").encode()


def row(va, size, name, tag):
    return f"{hx(va)} func {('0x%X' % size) if size else '-'} {name} {tag}"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--work", required=True, help="scratch dir for HEAD copies of the pin files (made here)")
    ap.add_argument("--write", action="store_true", help="write the tree's pin files from HEAD + every item")
    ap.add_argument("--drop", action="append", default=[], help="0x<VA8>:<name> a refused line to leave out")
    a = ap.parse_args()
    work = Path(a.work)
    work.mkdir(parents=True, exist_ok=True)
    hb = {p: head_bytes(p) for p in (PIN, HAND, EVID)}
    (work / "symbols_pin.txt").write_bytes(hb[PIN])
    (work / "pin_hand.txt").write_bytes(hb[HAND])
    pin_rows.PIN, pin_rows.HAND = work / "symbols_pin.txt", work / "pin_hand.txt"
    s = pin_rows.state(None)
    drop = set(a.drop)
    lines = k13_lines()
    psz = pin_size([t["va"] for t in lines] + [v for v, _n, _c in K15] + [v for v, _ in K14])
    check_k13(s, lines, psz)
    held = [t for t in lines if t["hold"]]
    k18, already, k18o = k18_rows(s)
    md = ["# 7.4 T16.c1: K13 hold-checks and the written pin items (V7.4-R1, R2, R8, R9, R11)",
          "Script: `t16_pins.py` (this folder); state from HEAD's pin files (C0021). Checks per the script docstring "
          "(plan note R1209). Names, VAs and counts only (D46).", "", "## Counts"]
    c = Counter(t["kind"] for t in lines)
    md.append(f"- K13 lines (one per VA; slots.md's 153 targets name 143 VAs) {len(lines)} ({dict(sorted(c.items()))}); "
              f"held {len(held)}; unequal-count or size-differs lines checked for a better fit {sum(t['uneq'] for t in lines)}")
    md.append(f"- sizes: {dict(Counter(t['szsrc'].split(' (')[0] for t in lines))}; size notes "
              f"{sum(bool(t['notes']) for t in lines)}")
    md.append(f"- callee-pop sizer vs proto ret: {dict(Counter(t.get('sizer', '-').split(' proto')[0] for t in lines))}")
    md.append(f"- K18 rows to write {len(k18)} + {len(K18_WALK[2])} at {hx(K18_WALK[0])}; already pinned {len(already)}; "
              f"other {len(k18o)}")
    md += ["", "## Held K13 lines (not written)"]
    md += [f"- {hx(t['va'])} {t['name']}: {'; '.join(t['hold'])}" for t in held] or ["- none"]
    md += ["", "## K13 per line (VA name · size source · callee-pop · better-fit · notes)"]
    for t in lines:
        md.append(f"- {t['kind']} {hx(t['va'])} {t['name']} · size {('0x%X' % t['fsize']) if t['fsize'] else '-'} "
                  f"{t['szsrc']} · {t.get('pop', '-')} (sizer {t.get('sizer', '-')}) · fit {t.get('fit', '-')}"
                  + (f" · {'; '.join(t['notes'])}" if t["notes"] else "") + (" · HELD" if t["hold"] else ""))
    md += ["", "## K18 rows (fold VA, name, size source)"]
    md += [f"- {hx(v)} {n} 0x{sz:X} ({src})" for v, n, sz, src in k18]
    md += [f"- {hx(K18_WALK[0])} {n} 0x{K18_WALK[1]:X} (singles.md:47-51)" for n in K18_WALK[2]]
    md += [f"- other {v if v is None else hx(v)} {cl}: {w}" for v, cl, w in k18o]
    if not a.write:
        (HERE / "t16_pins.md").write_text("\n".join(md) + "\n", encoding="utf-8")
        print(f"t16: K13 {len(lines)} lines, held {len(held)}; K18 {len(k18)}+4; dry (no --write)")
        return 0
    P = Pins(hb[PIN], hb[HAND], hb[EVID])
    wrote = Counter()
    dropped = []

    def keep(va, nm):
        if f"{hx(va)}:{nm}" in drop:
            dropped.append(f"{hx(va)} {nm}")
            return False
        return True
    H14 = "# 7.4 T16.c1 K14 (V7.4-K14, R11): fold slots the route admits; at 0x00123C87 KillerDilloMain's Save first " \
          "(ChuteKillerDilloMain +58, inherited), TrainMain's last"
    for va, names in K14:
        for nm in names:
            if not keep(va, nm):
                continue
            ps = psz.get(va, (None,))[0]
            b = f"boundary_{va:08X}"
            if any(P.name_at(i) == b for i in P.at(va)):
                sz = next(int(P.pl[i].split()[2], 16) for i in P.at(va) if P.name_at(i) == b)
                P.replace(va, b, row(va, sz, nm, FOLD))
            else:
                P.block("k14", H14, row(va, ps or s.procs.get(min(s.byname[nm])), nm, FOLD))
            wrote["K14"] += 1
    H15 = "# 7.4 T16.c1 K15 (V7.4-R2): short-stub aliases by hand line (pin_hand.txt; compiler_pin.md ### Hand pins (7.4 T16))"
    for va, nm, cls in K15:
        if not keep(va, nm):
            continue
        p = min(s.byname[nm])
        ln = s.procs.get(p)
        ps = psz.get(va, (None,))[0]
        sz = 0x3 if va == 0x000946F7 else (ps or ln)
        r = row(va, sz, nm, HAND_TAG + " disasm-verified")
        if va == 0x000946F7:
            assert P.after_last(va, r)
        elif not P.above_last(va, r):
            P.block("k15", H15, r)
        P.hand(va, nm, f"- `{nm}` {hx(va)} (size 0x{sz:X}): {vt_slot(s, cls, va)}; proto {hx(p)} ({len(s.pubs[p])} "
                       f"publics incl. this one, proc length 0x{ln:X}); route refused `route-fold:callee-short` (body under "
                       f"8 bytes); V7.4-K15, V7.4-R2.")
        wrote["K15"] += 1
    H18 = "# 7.4 T16.c1 K18 (V7.4-R11, D156): slot-0 ??_G fold aliases at VAs with no row (folds.md, singles.md:47-51)"
    for va, nm, sz, _src in k18:
        if not keep(va, nm):
            continue
        r = row(va, sz, nm, FOLD)
        if not P.above_last(va, r):
            P.block("k18", H18, r)
        wrote["K18"] += 1
    for nm in K18_WALK[2]:
        if keep(K18_WALK[0], nm):
            P.block("k18", H18, row(K18_WALK[0], K18_WALK[1], nm, FOLD))
            wrote["K18"] += 1
    for va, nm, fol in K23:
        P.last(va, nm, fol)
        wrote["K23"] += 1
    P.retag(K24[0], K24[1], CALLEE)
    wrote["K24"] += 1
    H13 = "# 7.4 T16.c1 K13 (V7.4-R1, D140/D158): slot names by position (pin_hand.txt; compiler_pin.md ### Hand pins (7.4 T16))"
    for t in lines:
        va, nm = t["va"], t["name"]
        if t["hold"] or not keep(va, nm):
            continue
        r = row(va, t["fsize"], nm, HAND_TAG + " disasm-verified")
        if t["brow"]:
            P.replace(va, t["brow"]["name"], r)
        elif t["rows"]:
            sys.exit(f"t16: K13 {hx(va)} has non-boundary rows; place it by hand")
        else:
            P.block("k13", H13, r)
        bl = re.sub(r"\(size [^;]*;", f"(size 0x{t['fsize']:X}, {t['szsrc'].split(' (')[0]};", t["bullet"], count=1)
        P.hand(va, nm, bl.rstrip(".") + f"; {t['route'].split(': ', 1)[1]}; callee-pop {t['pop']}"
               + (f"; better-fit {t['fit']}" if t["uneq"] else "") + "; V7.4-K13, V7.4-R1.")
        wrote["K13"] += 1
    nb = P.bytes()
    for p_, b in zip((PIN, HAND, EVID), nb):
        (REPO / p_).write_bytes(b)
    md += ["", "## Written (--write)", f"- {dict(sorted(wrote.items()))}; dropped (pin_rows refusals) {len(dropped)}"]
    md += [f"- dropped {d}" for d in dropped]
    (HERE / "t16_pins.md").write_text("\n".join(md) + "\n", encoding="utf-8")
    print(f"t16: wrote {dict(sorted(wrote.items()))}; held {len(held)}; dropped {len(dropped)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
