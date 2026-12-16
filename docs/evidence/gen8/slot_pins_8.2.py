"""8.2 T4.c1/T4.c2 evidence (D140 (iv), read-only; C0185 method: tools/pin_rows.State imported, nothing written outside
--out): every config/pin_hand.txt row whose cited compiler_pin.md bullet names a vtable slot, read per (row, cited
table ??_7Y@@6B@ at retail T, slot k):
  the retail dword at T+4k (must be the row VA, else `fails: bullet-slot-not-va`); the proto ??_7Y slot k target's
  publics (the row name must be one, else uncomputable); the row name's defining class X (first scope of `?M@X@@`):
  X == Y -> `holds (own)`; else X's accepted retail ??_7X (symbols.txt or an accepted fail-free symbols_pin row) must
  have a proto slot k holding the same public, and its retail dword at +4k must equal the row VA -> `holds (inherited)`,
  else `fails`; anything not computable -> `uncomputable: <why>`. Row roll-up: fails > uncomputable > holds.
T4.c2: per group A/B row also every accepted primary retail ??_7Y@@6B@ not cited in the bullet (truncated `(+N more)`
lists) whose retail slot dword is the row VA and whose proto slot publics hold the row name: same pair verdict, marked
`(not in bullet)`. T4.c3: only those whose proto slot holds exactly 1 public are listed and in the roll-up; fold ones
(several publics: D140 (iii) not met) are not evaluated or listed, only counted per row VA. Fold flag over listed pairs:
`fold` if any proto slot has several publics, else `unknown` if any count was not computed, else `single`.
Groups: A, the bullet matches pin_rows.hand_va's slot regex for the name's own class (pin_rows.py hand_va); B, other
rows whose bullet cites any `??_7Y@@6B@ ... slot k`; C, the rest (counted by tag).
Also: ShootingCam (the worked failing case, no pin_hand row), the converse list (own publics whose public sits in
another accepted table's proto slot while that table's retail dword differs), and K13 raw facts for five held VAs
((i)-(iv) from docs/evidence/gen7/naming_7.4/slots.py `triple`, imported).
Usage: slot_pins_8.2.py [--repo DIR] [--out DIR] [--control]. Repo: --repo, else the first parent holding CLAUDE.md.
Writes slot_pins_8.2_rows.md and slot_pins_8.2_rows.tsv (one line per pair; group C one dash line per row) to --out
(default: beside this script; slot_pins_8.2.md there is the expert's page, never written). Output: names, VAs, counts,
ret imm values and offsets only, no code bytes (D46). Deterministic (pin_hand file order, sorted sets)."""
import argparse
import importlib.util
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
SHOOT = (0x000573CD, "?GetViewMatrix@SwampCamera@@UBE?AUMatrix@@XZ", "ShootingCam", 0x001D5FAC, 10)
# --control's known-holding inherited pair, taken from this script's first run (a group-A/B pair verdict
# `holds (inherited)`): (VA, name, table class, table VA, slot)
HOLD = (0x000F77EC, "?AnimationTrigger@VinceMain@@UAEXABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@MMI@Z",
        "VinceInWind", 0x001CC658, 10)  # pin_hand row 0x000F77EC; ??_7VinceMain 0x001EEA70 +0x28 holds the VA
K13 = (0x0005FD88, 0x0007DF60, 0x00094DD2, 0x00037213, 0x00037237)
K13_CALLERS = {0x00037213: 0x000371D5, 0x00037237: 0x000371F4}  # pool_notes.toml rows naming the callee VA
CITE = re.compile(r"(?<!proto )\?\?_7([A-Za-z_][\w@]*?)@@6B@`?\s*(?:\(?0x([0-9A-Fa-f]{8})\)?)?\s*(?:\(ctor VA\))?:?\s*slot (\d+)")


ANYCITE = re.compile(r"retail \?\?_7[A-Za-z0-9_@]+@@6B@ \(?0x[0-9A-Fa-f]{8}\)? slot [0-9]+")  # the 178-line form


def hx(v):
    return f"0x{v:08X}" if v is not None else "-"


def find_repo(arg):
    if arg:
        return Path(arg).resolve()
    for p in HERE.parents:
        if (p / "CLAUDE.md").is_file() and (p / "tools" / "pin_rows.py").is_file():
            return p
    raise SystemExit("repo not found: pass --repo <repo root>")


def pub_cls(n):
    """Class of a member public `?M@X@@...`, `??0X@@`, `??_GX@@` -> X (first scope), else None (slots.py pub_cls)."""
    m = re.match(r"\?\?(?:_[GE]|[01])([^@?]+)@", n) or re.match(r"\?[^?@][^@]*@([^@?]+)@", n)
    return m.group(1) if m else None


class Ctx:
    def __init__(self, repo):
        sys.path.insert(0, str(repo / "tools"))
        import pin_rows
        self.pr = pin_rows
        self.repo = repo
        self.s = s = pin_rows.state(None)
        self.ev = s.evid.splitlines()
        self.evid, self.own = s.vptr_evid(), s.vindex()[3]
        self.mva = defaultdict(set)
        for nm, (v, _sz) in s.matched.items():
            self.mva[v].add(nm)
        self.tabs = {}
        self.n7s = sorted({n for n in s.sy_name if n.startswith("??_7")}
                          | {n for n in s.by_row_name if n.startswith("??_7")})
        self.cls_pubs = defaultdict(set)
        for n in s.byname:
            c = pub_cls(n)
            if c:
                self.cls_pubs[c].add(n)
        self.sym_vas = sorted(set(s.sy_va) | set(s.by_row_va) | set(self.mva))
        self.pool = (repo / "config" / "pool_notes.toml").read_text(encoding="utf-8").splitlines()
        self.md = None

    def u32(self, va):
        b = self.s.img.rbytes(va, 4)
        return struct.unpack("<I", b)[0] if b else None

    def acc_vas(self, n7):
        s = self.s
        return (set(s.sy_name.get(n7, ())) | {r["va"] for r in s.by_row_name.get(n7, ()) if r.get("va") is not None
                                             and r.get("status") in self.pr.ACCEPTED_STATUS and not r["fails"]})

    def acc_names(self, va):
        s = self.s
        out = sorted(s.sy_va.get(va, ()))
        out += sorted(r["name"] for r in s.by_row_va.get(va, ())
                      if r.get("status") in self.pr.ACCEPTED_STATUS and not r["fails"])
        out += sorted(self.mva.get(va, ()))
        return list(dict.fromkeys(out))

    def own_store(self, cls):
        vt = f"??_7{cls}@@6B@"
        return sorted({t for t, es in self.evid.items() for (pub, q, _f) in es
                       if pub == vt and cls + "@@" in self.own.get(q, ())})

    def tab(self, cls):
        """-> {n7, pvs (proto VAs), tvas (accepted retail VAs), tva (the one or None), slots (proto, vs tva), why}."""
        if cls in self.tabs:
            return self.tabs[cls]
        s, n7 = self.s, f"??_7{cls}@@6B@"
        T = {"n7": n7, "pvs": sorted(s.byname.get(n7, ())), "tvas": sorted(self.acc_vas(n7)), "tva": None,
             "slots": [], "why": None}
        if not T["pvs"]:
            T["why"] = "no-proto-vt"
        elif len(T["pvs"]) > 1:
            T["why"] = f"proto-vt-ambiguous:{len(T['pvs'])}"
        if not T["tvas"]:
            T["why"] = T["why"] or "no-accepted-retail-vt"
        elif len(T["tvas"]) > 1:
            T["why"] = T["why"] or "retail-vt-ambiguous:" + ",".join(hx(v) for v in T["tvas"])
        else:
            T["tva"] = T["tvas"][0]
        if len(T["pvs"]) == 1 and T["tva"] is not None:
            T["slots"] = s.vt_slots(T["pvs"][0], T["tva"])
        self.tabs[cls] = T
        return T

    def pair(self, va, name, Y, tcite, k):
        """D140 (iv) for one (row, cited table, slot) -> dict with the recorded facts and `verdict`."""
        s = self.s
        TY = self.tab(Y)
        r = {"va": va, "name": name, "Y": Y, "tcite": tcite, "k": k, "acc_y": TY["tvas"], "own_y": self.own_store(Y),
             "cls": pub_cls(name), "pubs": [], "np": None, "def": None, "X": None, "xtva": None, "xd": None,
             "inb": True}
        T = tcite if tcite is not None else TY["tva"]
        r["T"] = T
        if T is None:
            r["verdict"] = "uncomputable: " + (TY["why"] or "no-accepted-retail-vt")
            return r
        r["d"] = d = self.u32(T + 4 * k)
        if d != va:
            r["verdict"] = "fails: bullet-slot-not-va"
            return r
        if len(TY["pvs"]) != 1:
            r["verdict"] = "uncomputable: " + ("no-proto-vt" if not TY["pvs"] else f"proto-vt-ambiguous:{len(TY['pvs'])}")
            return r
        ps = s.vt_slots(TY["pvs"][0], T)
        if k >= len(ps):
            r["verdict"] = f"uncomputable: proto-slot-out-of-range:{len(ps)}-slots"
            return r
        r["pubs"] = pubs = sorted(s.pubs.get(ps[k][0], ()))
        r["np"] = len(pubs)
        if name not in pubs:
            r["verdict"] = "uncomputable: row-name-not-in-proto-slot"
            return r
        X = r["cls"]
        if X is None:
            r["verdict"] = "uncomputable: no-class-in-name"
            return r
        if X == Y:
            r["def"], r["verdict"] = "own", "holds (own)"
            return r
        r["def"], r["X"] = f"inherited from {X}", X
        TX = self.tab(X)
        r["xtva"] = TX["tva"]
        if TX["why"]:
            r["verdict"] = f"uncomputable: {TX['why']}"
            return r
        if k >= len(TX["slots"]):
            r["verdict"] = f"uncomputable: base-slot-out-of-range:{len(TX['slots'])}-slots"
            return r
        if name not in s.pubs.get(TX["slots"][k][0], ()):
            r["verdict"] = "uncomputable: base-proto-slot-other-public"
            return r
        r["xd"] = xd = self.u32(TX["tva"] + 4 * k)
        r["verdict"] = "holds (inherited)" if xd == va else "fails"
        return r

    # -- body facts (no bytes: counts, ret imm, offsets)
    def facts(self, buf, va):
        if self.md is None:
            import capstone
            self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
            self.md.detail = True
            self.cs = capstone
        cs, n, rets, hi = self.cs, 0, set(), {}
        for i in self.md.disasm(buf or b"", va):
            n += 1
            if i.mnemonic == "ret":
                rets.add(i.operands[0].imm if i.operands else 0)
            for o in i.operands:
                if o.type == cs.x86.X86_OP_MEM and o.mem.base in (cs.x86.X86_REG_ESP, cs.x86.X86_REG_EBP) \
                        and o.mem.index == 0 and o.mem.disp > 0:
                    b = i.reg_name(o.mem.base)
                    hi[b] = max(hi.get(b, 0), o.mem.disp)
        return {"insns": n, "rets": sorted(rets), "hi": hi}

    def body_end(self, va, bound):
        """T4.c2: retail body size = end of the first unconditional `ret` no earlier branch jumps past (the furthest
        in-bound branch target seen so far lies before it), within `bound` (the next symbol); else `bound`."""
        if self.md is None:
            self.facts(b"", va)
        far = va
        for i in self.md.disasm(self.s.img.rbytes(va, bound) or b"", va):
            if i.group(self.cs.CS_GRP_JUMP) and i.operands and i.operands[0].type == self.cs.x86.X86_OP_IMM:
                t = i.operands[0].imm
                if va <= t < va + bound:
                    far = max(far, t)
            if i.mnemonic == "ret" and i.address + i.size > far:
                return i.address + i.size - va
        return bound

    def rfacts(self, va):
        import bisect
        i = bisect.bisect_right(self.sym_vas, va)
        nxt = self.sym_vas[i] if i < len(self.sym_vas) else va + 0x1000
        size = self.body_end(va, nxt - va)
        f = self.facts(self.s.img.rbytes(va, size), va)
        f["size"] = size
        return f

    def pfacts(self, p):
        ln = self.s.procs.get(p)
        if not ln:
            return None
        f = self.facts(self.s.img.pbytes(p, ln), p)
        f["size"] = ln
        return f


def fstr(f):
    if f is None:
        return "no proto proc length"
    return (f"size 0x{f['size']:X}, ret imm {','.join(f'0x{x:X}' for x in f['rets']) or 'none'}, highest arg "
            + (", ".join(f"[{b}+0x{v:X}]" for b, v in sorted(f["hi"].items())) or "none") + f", {f['insns']} insns")


def bullet_cites(text):
    return [(m.group(1), int(m.group(2), 16) if m.group(2) else None, int(m.group(3))) for m in CITE.finditer(text)]


def eval_row(cx, va, name, text):
    pairs = [cx.pair(va, name, Y, t, k) for Y, t, k in bullet_cites(text)]
    return pairs, rollup(pairs)


def rollup(pairs):
    vs = [p["verdict"] for p in pairs]
    if any(v.startswith("fails") for v in vs):
        roll = "fails"
    elif any(v.startswith("uncomputable") for v in vs):
        roll = "uncomputable"
    elif vs:
        roll = "holds"
    else:
        roll = "-"
    return roll


def slot_index(cx):
    """T4.c2: retail dword -> [(class, table VA, slot)] over every accepted primary one-scope ??_7Y@@6B@ table."""
    ix = defaultdict(list)
    for n7 in cx.n7s:
        if not n7.endswith("@@6B@") or "@" in n7[4:-5]:
            continue
        for tva in sorted(cx.acc_vas(n7)):
            for k in range(cx.s.rt_slots(tva)):
                ix[cx.u32(tva + 4 * k)].append((n7[4:-5], tva, k))
    return ix


def extra_pairs(cx, ix, va, name, cited):
    """T4.c2: pairs for accepted retail tables not cited in the bullet whose retail slot dword is the row VA and whose
    proto slot publics hold the row name (pair() re-reads the dword and the publics)."""
    cy, ct = {p["Y"] for p in cited}, {p["T"] for p in cited}
    out = []
    for Y, tva, k in ix.get(va, ()):
        if Y in cy or tva in ct:
            continue
        p = cx.pair(va, name, Y, tva, k)
        if name in p["pubs"]:
            p["inb"] = False
            out.append(p)
    return out


def fold(pairs):
    if any(p["np"] is not None and p["np"] > 1 for p in pairs) or not pairs:
        return "fold"
    return "unknown" if any(p["np"] is None for p in pairs) else "single"


def pline(p):
    t = p["T"]
    tn = ("bullet VA" if p["tcite"] is not None else "accepted VA (no VA in bullet)")
    if not p["inb"]:
        tn = "accepted VA (not in bullet)"
    eq = (f"; = accepted ??_7 {'yes' if t in p['acc_y'] else 'no (' + (','.join(hx(v) for v in p['acc_y']) or 'none') + ')'}"
          f"; = own-store {'yes' if t in p['own_y'] else 'no (' + (','.join(hx(v) for v in p['own_y']) or 'none') + ')'}")
    s = (f"  - ??_7{p['Y']} T {hx(t)} ({tn}{eq if t is not None else ''}) slot {p['k']} (+0x{4 * p['k']:X})"
         + (f": dword {hx(p.get('d'))}" if "d" in p else ""))
    if p["pubs"]:
        s += (f"; proto slot publics {len(p['pubs'])}: " + ", ".join(p["pubs"][:2])
              + (f" (+{len(p['pubs']) - 2})" if len(p["pubs"]) > 2 else ""))
    if p["def"]:
        s += f"; {p['def']}"
    if p["X"]:
        s += f"; ??_7{p['X']} {hx(p['xtva'])} +0x{4 * p['k']:X} {hx(p['xd'])}"
    return s + f" -> {p['verdict']}" + ("" if p["inb"] else " (not in bullet)")


def control(cx):
    ok = True
    for (va, name, Y, T, k), want in ((SHOOT, "fails"), (HOLD, "holds (inherited)")):
        text = f"- `{name}` {hx(va)}: retail ??_7{Y}@@6B@ {hx(T)} slot {k} (+0x{4 * k:X}); planted control line."
        pairs, roll = eval_row(cx, va, name, text)
        got = pairs[0]["verdict"] if len(pairs) == 1 else f"{len(pairs)} pairs"
        print(f"control {hx(va)} {name} ??_7{Y} slot {k}: {got} (want {want})")
        ok &= got == want
    print("control", "PASS" if ok else "FAIL")
    return 0 if ok else 1


def k13(cx, out):
    s = cx.s
    spec = importlib.util.spec_from_file_location("slots74", cx.repo / "docs/evidence/gen7/naming_7.4/slots.py")
    sl = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(sl)
    lk = sl.Look(s)
    out.append("## K13 raw facts (five held VAs; no judgement)\n")
    for va in K13:
        rf = cx.rfacts(va)
        out.append(f"### {hx(va)}\n")
        out.append(f"- accepted names at VA: {', '.join(cx.acc_names(va)) or 'none'}")
        out.append(f"- retail body: {fstr(rf)} (size to the first ret not jumped past, within the next symbol)")
        hits = []
        for n7 in cx.n7s:
            for tva in sorted(cx.acc_vas(n7)):
                for k in range(s.rt_slots(tva)):
                    if cx.u32(tva + 4 * k) == va:
                        hits.append((n7, tva, k))
        out.append(f"- accepted retail ??_7 tables holding the VA: {len(hits)}")
        slot_pubs = set()
        for n7, tva, k in hits:
            if not n7.endswith("@@6B@") or "@" in n7[4:-5]:
                out.append(f"  - {n7} {hx(tva)} slot {k} (+0x{4 * k:X}); not a primary one-scope table, triple not run")
                continue
            cls = n7[4:-5]
            T = lk.tab(cls)
            r = sl.triple(lk, T, cls, 4 * k, va)
            pubs = sorted(s.pubs.get(T["slots"][k][0], ())) if k < len(T["slots"]) else []
            slot_pubs |= set(pubs)
            out.append(f"  - {n7} {hx(tva)} slot {k} (+0x{4 * k:X}); proto slot publics {len(pubs)}: "
                       + (", ".join(pubs[:6]) or "none") + (" ..." if len(pubs) > 6 else "")
                       + f"; i/ii/iii/iv {int(r['c1'])}/{int(r['c2'])}/{int(r['c3'])}/{int(r['c4'])}"
                       f" ({r['c2d']}; {r['c3d']}" + (f"; {r['c4d']}" if r["c4d"] else "") + ")")
        cands = []
        for pub in sorted(slot_pubs):
            for p in sorted(s.byname.get(pub, ())):
                cands.append(("slot public", pub, p, cx.pfacts(p)))
            c = pub_cls(pub)
            more = []  # T4.c2: every other proto public of the class with the retail ret imm, nearest 12 by insns
            for n in sorted(cx.cls_pubs.get(c, ())):
                if n in slot_pubs:
                    continue
                for p in sorted(s.byname.get(n, ())):
                    f = cx.pfacts(p)
                    if f and f["rets"] == rf["rets"]:
                        more.append((abs(f["insns"] - rf["insns"]), n, p, f))
            more.sort(key=lambda x: (x[0], x[1], x[2]))
            TC = cx.tab(c)
            for _d, n, p, f in more[:12]:
                avs = sorted(cx.acc_vas(n) | {v for v, ns in cx.mva.items() if n in ns})
                where = []
                for v in avs:
                    ks = ([f"+0x{4 * k:X}" for k in range(s.rt_slots(TC["tva"])) if cx.u32(TC["tva"] + 4 * k) == v]
                          if TC["tva"] is not None else [])
                    where.append(f"{hx(v)} {'/'.join(ks) or '-'}")
                cands.append((f"{c} public, same ret imm; retail VA(s) where accepted (??_7{c} "
                              f"{hx(TC['tva'])} slot offsets): {', '.join(where) or 'none'}", n, p, f))
        if va in K13_CALLERS:
            cv = K13_CALLERS[va]
            rc = [i for i in cx.calls(cx.s.img.rbytes(cv, cx.rfacts(cv)["size"]), cv)]
            names = cx.acc_names(cv)
            out.append(f"- caller {hx(cv)} ({', '.join(names) or 'no accepted name'}): retail calls {len(rc)}, "
                       f"to the VA at call index {[i for i, t in enumerate(rc) if t == va]}")
            for n in names:
                for p in sorted(s.byname.get(n, ())):
                    ln = s.procs.get(p)
                    pc = cx.calls(s.img.pbytes(p, ln), p) if ln else []
                    for i in [i for i, t in enumerate(rc) if t == va]:
                        if i < len(pc) and len(pc) == len(rc):
                            cp = sorted(s.pubs.get(pc[i], ()))
                            out.append(f"  - proto caller {n} {hx(p)}: proto calls {len(pc)}; call {i} -> {hx(pc[i])} "
                                       f"{', '.join(cp) or 'unnamed'}")
                            for q in cp:
                                cands.append(("proto callee (same call index)", q, pc[i], cx.pfacts(pc[i])))
                        else:
                            out.append(f"  - proto caller {n} {hx(p)}: proto calls {len(pc)} vs retail {len(rc)}; "
                                       "call index not comparable")
        seen = set()
        out.append(f"- candidate proto publics (retail ret imm {','.join(f'0x{x:X}' for x in rf['rets']) or 'none'}):")
        for why, n, p, f in cands:
            if (n, p) in seen:
                continue
            seen.add((n, p))
            out.append(f"  - {n} proto {hx(p)} [{why}]: {fstr(f)}")
        pn = [ln.strip() for ln in cx.pool if f"{va:08X}" in ln.upper()]
        out.append(f"- pool_notes.toml lines naming the VA: {len(pn)}")
        out += [f"  - {ln}" for ln in pn]
        out.append("")


def _calls(self, buf, va):
    if self.md is None:
        self.facts(b"", va)
    out = []
    for i in self.md.disasm(buf or b"", va):
        if i.mnemonic == "call" and i.operands and i.operands[0].type == self.cs.x86.X86_OP_IMM:
            out.append(i.operands[0].imm)
    return out


Ctx.calls = _calls


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--repo")
    ap.add_argument("--out", default=str(HERE))
    ap.add_argument("--control", action="store_true")
    a = ap.parse_args()
    repo = find_repo(a.repo)
    cx = Ctx(repo)
    if a.control:
        return control(cx)
    pr = cx.pr
    rows = []
    for i, ln in enumerate(cx.s.hand_path.read_text(encoding="utf-8").splitlines(), 1):
        if not ln.strip() or ln.startswith("#"):
            continue
        f = ln.split("\t")
        m = re.match(r"compiler_pin\.md:(\d+)\b", f[5])
        rows.append((i, int(f[0], 16), f[1], f[3], int(m.group(1)) if m else 0))
    res = []
    ix = slot_index(cx)
    for i, va, name, tag, cl in rows:
        bul = pr.State.ev_bullet(cx.ev, cl)
        m = pr.HAND_MEMBER.match(name)
        if m and re.search(r"retail " + re.escape(f"??_7{m.group(1)}@@6B@") + r" \(?0x[0-9A-Fa-f]{8}\)? slot \d+", bul):
            g = "A"
        elif bullet_cites(bul):
            g = "B"
        else:
            g = "C"
        cit = eval_row(cx, va, name, bul)[0] if g != "C" else []
        ex = extra_pairs(cx, ix, va, name, cit) if g != "C" else []
        pairs = cit + [p for p in ex if p["np"] == 1]  # T4.c3: fold not-in-bullet pairs are counted only
        res.append({"line": i, "va": va, "name": name, "tag": tag, "cl": cl, "g": g, "cit": cit, "pairs": pairs,
                    "roll": rollup(pairs), "croll": rollup(cit), "nfold": len(ex) - len(pairs) + len(cit),
                    "fold": fold(pairs) if g != "C" else "-",
                    "more": len(re.findall(r"\(\+\d+ more\)", bul))})
    shoot = eval_row(cx, SHOOT[0], SHOOT[1], f"retail ??_7{SHOOT[2]}@@6B@ {hx(SHOOT[3])} slot {SHOOT[4]}")[0][0]
    gc = Counter(r["g"] for r in res)
    rc = Counter((r["g"], r["roll"]) for r in res if r["g"] != "C")
    pc = Counter(p["verdict"] for r in res for p in r["cit"])
    nb = Counter(p["verdict"] for r in res for p in r["pairs"] if not p["inb"])
    pf = Counter((p["verdict"], "single" if p["np"] == 1 else "unknown" if p["np"] is None else "fold")
                 for r in res for p in r["pairs"])
    chg = [r for r in res if r["g"] != "C" and r["roll"] != r["croll"]]
    rf = Counter((r["roll"], r["fold"]) for r in res if r["g"] != "C")
    ctag = Counter(r["tag"] for r in res if r["g"] == "C")
    bad = [r for r in res if r["roll"] in ("fails", "uncomputable")]
    # converse: own publics whose public sits in another accepted table's proto slot with a differing retail dword
    conv = []
    for r in res:
        for p in r["cit"]:
            if p["verdict"] != "holds (own)":
                continue
            cited = {q["Y"] for q in r["cit"]}
            for n7 in cx.n7s:
                Z = n7[4:-5]
                if Z in cited or not n7.endswith("@@6B@"):
                    continue
                TZ = cx.tab(Z)
                k = p["k"]  # the same slot k (a public at another slot index is not this converse)
                if k < len(TZ["slots"]) and r["name"] in cx.s.pubs.get(TZ["slots"][k][0], ()) \
                        and TZ["slots"][k][1] != r["va"]:
                    conv.append((r["va"], r["name"], p["Y"], k, n7, TZ["tva"], len(cx.s.pubs[TZ["slots"][k][0]]),
                                 TZ["slots"][k][1]))
    conv = sorted(set(conv), key=lambda c: ([x["va"] for x in res].index(c[0]), c[1], c[4], c[6]))
    L = ["# D140 (iv) over pin_hand slot rows (8.2 T4.c1, T4.c2)", "",
         "Generated by slot_pins_8.2.py (read-only; tools/pin_rows.State). Names, VAs, counts, ret imm values and",
         "offsets only (D46). Verdicts: `holds (own)`, `holds (inherited)`, `fails`, `uncomputable: <why>`.", "",
         "## Counts", "",
         f"- pin_hand data rows {len(res)} = A {gc['A']} + B {gc['B']} + C {gc['C']}",
         f"- compiler_pin.md lines with `retail ??_7Y@@6B@ (0x..) slot k` (any class Y): "
         f"{sum(1 for ln in cx.ev if ANYCITE.search(ln))}",
         "- row roll-up (cited and single not-in-bullet pairs): " + ", ".join(f"{g} {v} {n}" for (g, v), n in sorted(rc.items())),
         "- cited pair verdicts: " + ", ".join(f"{v} {n}" for v, n in sorted(pc.items())),
         f"- single not-in-bullet pairs {sum(nb.values())} (rows {sum(1 for r in res if len(r['pairs']) > len(r['cit']))}): "
         + (", ".join(f"{v} {n}" for v, n in sorted(nb.items())) or "none"),
         "- listed pair verdicts by fold (cited + single not-in-bullet; single = proto slot 1 public, unknown = "
         "count not computed): "
         + ", ".join(f"{v} {f} {n}" for (v, f), n in sorted(pf.items())),
         f"- rows whose roll-up differs from cited pairs alone: {len(chg)}"
         + "".join(f"; {hx(r['va'])} {r['croll']} -> {r['roll']}" for r in chg),
         "- row roll-up by fold (over listed pairs): "
         + ", ".join(f"{v} {f} {n}" for (v, f), n in sorted(rf.items())),
         f"- rows whose bullet truncates its table list `(+N more)`: "
         f"{sum(1 for r in res if r['more'] and r['g'] != 'C')}",
         "- group C by tag: " + ", ".join(f"{t} {n}" for t, n in sorted(ctag.items())),
         f"- converse list (info): {len(conv)}", "",
         "### Fold not-in-bullet pairs (outside D140 (iii): proto slot holds several publics; not evaluated, not "
         "listed): count per row VA", ""]
    fv, fr = Counter(), Counter()
    for r in res:
        if r["nfold"]:
            fv[r["va"]] += r["nfold"]
            fr[r["va"]] += 1
    L += [f"- {hx(v)} {fv[v]} (rows {fr[v]})" for v in sorted(fv)] or ["- none"]
    L += ["",
         "## ShootingCam (worked failing case; no pin_hand row)", "", f"- {hx(SHOOT[0])} {SHOOT[1]}", pline(shoot), "",
         "## Failing and uncomputable rows", ""]
    for r in bad:
        L.append(f"- {hx(r['va'])} {r['name']} (pin_hand:{r['line']}, group {r['g']}) -> {r['roll']}; "
                 f"matched_set {'yes' if r['name'] in cx.s.matched else 'no'}; pool_notes entry at VA "
                 f"{'yes' if any(ln.startswith(chr(34) + hx(r['va']) + chr(34)) for ln in cx.pool) else 'no'}; "
                 f"accepted at VA: {', '.join(cx.acc_names(r['va'])) or 'none'}")
        for p in r["pairs"]:
            if not p["verdict"].startswith("holds"):
                L.append(pline(p) + (f"; accepted at base dword: {', '.join(cx.acc_names(p['xd'])) or 'none'}"
                                     if p["xd"] is not None else ""))
    if not bad:
        L.append("- none")
    L += ["", "## Converse (info, not a verdict): own public, another accepted table's proto slot holds it, retail "
          "dword differs", ""]
    L += [f"- {hx(v)} {n} (own in ??_7{Y} slot {k}): {n7} {hx(t)} slot {k} retail {hx(rv)}; proto slot publics {np}"
          for v, n, Y, k, n7, t, np, rv in conv] or ["- none"]
    L += ["", "## Rows (pin_hand order; groups A and B with pairs)", ""]
    for r in res:
        if r["g"] == "C":
            continue
        L.append(f"- {hx(r['va'])} {r['name']} (pin_hand:{r['line']}, compiler_pin.md:{r['cl']}, group {r['g']}) "
                 f"-> {r['roll']} ({r['fold']})" + (f"; bullet lists +more tables {r['more']}" if r["more"] else ""))
        L += [pline(p) for p in r["pairs"]]
    L.append("")
    k13(cx, L)
    out = Path(a.out)
    (out / "slot_pins_8.2_rows.md").write_text("\n".join(L) + "\n", encoding="utf-8", newline="\n")
    tsv = ["va\tname\tgroup\tpin_hand_line\ttable_class\ttable_va\tslot\tin_bullet\tproto_publics\tdefining"
           "\tbase_table_va\tbase_dword\tpair_verdict\trow_verdict"]
    for r in res:
        head = f"{hx(r['va'])}\t{r['name']}\t{r['g']}\t{r['line']}"
        if not r["pairs"]:
            tsv.append(head + "\t-" * 9 + f"\t{r['roll']}")
        for p in r["pairs"]:
            dfn = "own" if p["def"] == "own" else f"inherited:{p['X']}" if p["X"] else "-"
            tsv.append(f"{head}\t{p['Y']}\t{hx(p['T'])}\t{p['k']}\t{'yes' if p['inb'] else 'no'}\t"
                       f"{p['np'] if p['np'] is not None else '-'}\t{dfn}\t{hx(p['xtva'])}\t{hx(p['xd'])}\t"
                       f"{p['verdict']}\t{r['roll']}")
    (out / "slot_pins_8.2_rows.tsv").write_text("\n".join(tsv) + "\n", encoding="utf-8", newline="\n")
    lg = Counter()
    for i, ln in enumerate(cx.ev, 1):
        if ANYCITE.search(ln):
            gs = {r["g"] for r in res if r["cl"] == i}
            lg["A" if "A" in gs else "B" if "B" in gs else "none"] += 1
    print(L[7])
    print(L[8] + f" (group A {gc['A']}; of those lines, cited by group-A rows {lg['A']}, by group-B rows only {lg['B']} "
          f"(first retail table another class's), by no pin_hand row {lg['none']})")
    for x in L[9:L.index("", 9)]:
        print(x)
    print(f"- ShootingCam: {shoot['verdict']}")
    print(f"- failing/uncomputable rows {len(bad)}; wrote {out / 'slot_pins_8.2_rows.md'} and .tsv")
    return 0


if __name__ == "__main__":
    sys.exit(main())
