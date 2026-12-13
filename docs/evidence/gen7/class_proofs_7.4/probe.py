"""7.4 T8.c1 scratch probe (I147, D153): class V's storer-sibling refusals at HEAD and candidate distinctions that
could replace that one refusal (C0185 method on tools/pin_rows.State, imported read-only; C0291, C0290, C0019).

Sets (pin copies beside this file, State.replant, the gate's own path):
  rowed    every site-corr ??_7 row (tag proto-pdb-public+site-corr) retagged +site-corr+vptr-store corr-verified
           (V7.3-L4's copy); refused set = rows failing route-vptr:storer-sibling
  unrowed  class_proofs_7.2/result_v.txt's 111 unrowed ??_7 publics planted as +site-corr+vptr-store corr-verified rows
           on HEAD's pins with 7.3 T16's rows for them dropped (T16's run: 69 kept, 42 refused)
Conditions (each replaces only the storer-sibling refusal; a copy of State.vptr_why with a hook there, checked equal
to State.vptr_why on every row first):
  a       2+ distinct accepted retail storers (accepted_of) among the class's own corresponding storers of VA
  a-scan  a + retail-scan storers (C0019: `mov dword [mem], imm32` with imm VA in a proto-exec section) whose
          containing function carries an accepted ??0/??1/??_G/??_E name of the class; scan storers outside the
          proto correspondence are listed for every table
  b       retail slot 0 targets a VA whose accepted names include the class's ??_E/??_G and no other class's name
  c       unmasked vptr imm32 (C0291): for one own storer, every masked-equal sibling storer has its own accepted
          retail VA (not the storer's), whose store at the same offset writes an imm32 other than VA
  d       own slot name: a retail slot targets a VA whose accepted names are all the class's own (1+)
CLI (run from a copy at .run/<phase>/t<n>/c<k>/<dir>/, same depth as this folder; never in place):
  probe.py sets        -> sets.txt  (reconciliation, per-table list)
  probe.py conds       -> conds.txt (per condition settled, FFlyController, plants)
  probe.py preflight   -> preflight.txt (candidates.compute() over per-condition pin copies: rows freed at reloc)
Output: names, VAs and counts only (D46)."""
import argparse
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

from iced_x86 import Decoder, Mnemonic, OpKind

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[3]
sys.path.insert(0, str(REPO / "tools"))
import pin_rows  # noqa: E402

PP = "proto-pdb-public+"
CORR = PP + "site-corr"
VTAG = PP + "site-corr+vptr-store"
RESULT_V = REPO / "docs" / "evidence" / "gen7" / "class_proofs_7.2" / "result_v.txt"
T16_HEAD = "# 7.3 T16 class V (D153)"
CONDS = ("a", "a-scan", "b", "c", "d")
FFLY = (0x001DB09C, "??_7FFlyController@@6B@")
FFLY3 = (0x001DB0AC, "??_7FFlyControllerV3@@6B@")
OWNP = ("??0", "??1", "??_G", "??_E")


def prog(word, n, m):
    print(f"PROGRESS: {word} {n}/{m}", flush=True)


# -- pin copies
def pin_lines():
    return pin_rows.PIN.read_text(encoding="utf-8").splitlines()


def row_text(va, name, tag=VTAG, status="corr-verified"):
    return f"0x{va:08X} data - {name} {tag} {status}"


def write_pin(name, lines):
    p = HERE / name
    p.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return p


def unrowed_111():
    out = []
    for ln in RESULT_V.read_text(encoding="utf-8").splitlines():
        if ln.startswith("  unrowed 0x"):
            f = ln.split()
            out.append((int(f[1], 16), f[2]))
    assert len(out) == 111, f"result_v.txt: {len(out)} unrowed lines, want 111"
    return out


def rowed_lines(L):
    """HEAD's site-corr ??_7 rows -> {line index: (va, name)}."""
    out = {}
    for k, ln in enumerate(L):
        f = ln.split()
        if not ln.startswith("#") and len(f) == 6 and f[1] == "data" and f[3].startswith("??_7") and f[4] == CORR \
                and f[5] == "site-corr":
            out[k] = (int(f[0], 16), f[3])
    return out


def t16_lines(L, unr):
    """Indices of 7.3 T16's rows (after its header comment) for the 111 unrowed publics."""
    want = {(v, n) for v, n in unr}
    k0 = next(k for k, ln in enumerate(L) if ln.startswith(T16_HEAD))
    out = []
    for k in range(k0 + 1, len(L)):
        if L[k].startswith("#"):
            break
        f = L[k].split()
        if f and (int(f[0], 16), f[3]) in want:
            out.append(k)
    return out


def pin_with(L, retag=(), drop=(), add=(), rename=None):
    """L with lines retag {k} -> VTAG corr-verified, drop {k} removed, rename {k: name} (and retagged), add rows."""
    drop, retag, rename = set(drop), set(retag), rename or {}
    out = []
    for k, ln in enumerate(L):
        if k in drop:
            continue
        if k in retag or k in rename:
            f = ln.split()
            out.append(row_text(int(f[0], 16), rename.get(k, f[3])))
        else:
            out.append(ln)
    out += [row_text(v, n) for v, n in add]
    return out


# -- the hooked vptr_why
def why(s, n, p, va, cond=None, info=None, skip=False):
    """State.vptr_why (pin_rows.py:1322-1356) verbatim, with cond(s, n, p, va, cls, ok, ev) -> (bool, detail)
    replacing only the storer-sibling refusal when given. skip (plants only, V7.3-L5's layering): store-va-differs,
    site-not-corresponding / storer-ambiguous / storer-unnamed and va-claimed-by-other set aside (ok = every own
    storer with a corresponding store), so the plant reaches the storer-sibling step and the condition alone."""
    _vtp, pst, by_vt, _own, _bl, _rd = s.vindex()
    if (set(s.sy_va.get(va, ())) | {r["name"] for r in s.by_row_va.get(va, ())}) - {n}:
        return "va-two-names"
    if (set(s.sy_name.get(n, ())) | {r["va"] for r in s.by_row_name.get(n, ()) if r.get("va") is not None}) - {va}:
        return "name-two-vas"
    slots = s.vt_slots(p, va) if n.startswith("??_7") else []
    if not slots or s.rt_slots(va) != len(slots):
        return "slot-count-differs"
    cls = n[4:-3]
    mine = [q for q in by_vt.get(p, ()) if any(m.startswith(("??0" + cls, "??1" + cls, "??_G" + cls, "??_E" + cls))
                                                for m in s.pubs.get(q, ()))]
    if not mine:
        return "no-own-store"
    got = [(q, s.vptr_corr(q, y)) for q in mine for y in pst[q] if y[1] == p]
    if not skip and any(g[0] is not None and g[0] != va for _q, g in got):
        return "store-va-differs"
    ok = [q for q, g in got if (g[0] is not None if skip else g[0] == va)]
    if not ok and not skip:
        for w in ("site-not-corresponding", "storer-ambiguous", "storer-unnamed"):
            if any(g[1] == w for _q, g in got):
                return w
    ev = s.vptr_evid().get(va, set())
    if not skip and {e[0] for e in ev} - {n}:
        return "va-claimed-by-other"
    if all(s.vptr_sibling(q, cls) for q in ok) and len({e[2] for e in ev if e[0] == n}) < 2:
        if cond is None:
            return "storer-sibling"
        good, detail = cond(s, n, p, va, cls, ok, ev)
        if info is not None:
            info["detail"] = detail
        return None if good else "storer-sibling"
    return None


# -- names and evidence
def acc_names(s, va):
    """Accepted names at a retail VA: symbols.txt, or a pin row of an ACCEPTED_STATUS with no fail."""
    return set(s.sy_va.get(va, ())) | {r["name"] for r in s.by_row_va.get(va, ())
                                       if r.get("status") in pin_rows.ACCEPTED_STATUS and not r["fails"]}


def evid(s, name, va):
    if name in s.sy_va.get(va, ()):
        return "symbols.txt"
    r = next((r for r in s.by_row_va.get(va, ()) if r["name"] == name), None)
    return f"pin {r['tag']} {r['status']}" if r else "none"


def class_of(m):
    """X@@ of a member name (??0/??1/??_G/??_E/??_7 X@@..., ?f@X@@...), else None."""
    for pre in ("??_7", "??_G", "??_E", "??0", "??1"):
        if m.startswith(pre):
            i = m.find("@@", len(pre))
            return m[len(pre):i + 2] if i > 0 else None
    if m.startswith("?") and not m.startswith("??"):
        j = m.find("@", 1)
        i = m.find("@@", j + 1)
        return m[j + 1:i + 2] if j > 0 and i > 0 else None
    return None


# -- retail scan (C0019)
class Scan:
    def __init__(self, s):
        self.s = s
        img = s.img
        pexec = {x["name"] for x in img.psecs if x["exec"]}
        self.secs = []
        for x in img.x["sections"]:
            if x["name"] in pexec:
                b = img.rbytes(x["virtualAddr"], x["rawSize"])
                if b:
                    self.secs.append((x["virtualAddr"], b))
        fn = {}
        for v, n in s.sy_func:
            sz = s.sy_size.get((v, n))
            if sz:
                fn.setdefault(v, [sz, set()])[1].add(n)
        for r in s.rows:
            if r.get("kind") == "func" and r.get("va") is not None and r.get("size"):
                fn.setdefault(r["va"], [r["size"], set()])[1].add(r["name"])
        self.fn = sorted((v, sz, ns) for v, (sz, ns) in fn.items())
        self.starts = [x[0] for x in self.fn]

    def stores(self, va):
        """Retail instruction VAs of `mov dword [mem], imm32` with imm == va."""
        pat, out = struct.pack("<I", va), []
        for base, b in self.secs:
            o = b.find(pat)
            while o >= 0:
                for k in range(2, 8):
                    st = o - k
                    if st < 0:
                        continue
                    ins = next(iter(Decoder(32, b[st:o + 4], ip=base + st)))
                    if (ins.len == k + 4 and ins.mnemonic == Mnemonic.MOV and ins.op0_kind == OpKind.MEMORY
                            and ins.op1_kind == OpKind.IMMEDIATE32 and ins.immediate32 == va):
                        out.append(base + st)
                        break
                o = b.find(pat, o + 1)
        return out

    def func_of(self, a):
        import bisect
        i = bisect.bisect_right(self.starts, a) - 1
        if i >= 0 and self.fn[i][0] <= a < self.fn[i][0] + self.fn[i][1]:
            return self.fn[i][0]
        return None


SCAN = {}


def scan_of(s):
    if "x" not in SCAN:
        SCAN["x"] = Scan(s)
    return SCAN["x"]


# -- conditions
def storers(s, ok):
    return sorted({s.accepted_of(q)[0] for q in ok})


def c_a(s, n, p, va, cls, ok, ev):
    vs = storers(s, ok)
    return len(vs) >= 2, f"own corresponding storers {len(vs)}"


def c_ascan(s, n, p, va, cls, ok, ev):
    sc = scan_of(s)
    corr = set(storers(s, ok))
    fs = {sc.func_of(a) for a in sc.stores(va)}
    own = {f for f in fs if f is not None and any(m.startswith(tuple(x + cls for x in OWNP)) for m in acc_names(s, f))}
    allf = corr | own
    out = sorted(fs - corr, key=lambda f: -1 if f is None else f)
    return len(allf) >= 2, (f"scan storers {len(fs)}; outside corr {len(out)}: "
                            + ", ".join(f"0x{f:08X} {sorted(acc_names(s, f))[:1] or ['unnamed']}" if f else "no-func"
                                        for f in out))


def c_b(s, n, p, va, cls, ok, ev):
    b = s.img.rbytes(va, 4)
    t = struct.unpack("<I", b)[0] if b else None
    ns = acc_names(s, t) if t is not None else set()
    own = sorted(m for m in ns if m.startswith(("??_E" + cls, "??_G" + cls)))
    other = sorted(m for m in ns if class_of(m) != cls)
    good = bool(own) and not other
    return good, (f"slot0 0x{t:08X} own {len(own)} other {len(other)}" + (f" {other[0]}" if other else "")
                  + (f"; name {own[0]} via {evid(s, own[0], t)}" if own else "")) if t is not None else "no slot0"


def c_c(s, n, p, va, cls, ok, ev):
    _vtp, pst, _bv, own, bylen, _rd = s.vindex()
    det = []
    for q in ok:
        v, m, _b = s.accepted_of(q)
        ln = s.retail_size(m, v, s.procs[q])
        sibs = [q2 for q2 in bylen.get(ln, ()) if cls not in own[q2] and s.img.match(q2, v, ln) is not None]
        offs = {y[0] for y in s.rstores(v, ln) if y[1] == va}
        good = bool(sibs) and bool(offs)
        sd = []
        for q2 in sibs:
            v2, m2, bad2 = s.accepted_of(q2)
            if bad2 or v2 == v:
                good = False
                sd.append(f"{sorted(s.pubs[q2])[0]} {'retail ' + bad2 if bad2 else 'same retail VA'}")
                continue
            l2 = s.retail_size(m2, v2, s.procs[q2])
            imm2 = {y[0]: y[1] for y in s.rstores(v2, l2)}
            diff = [o for o in offs if imm2.get(o) is None or imm2[o] == va]
            if diff:
                good = False
            rb, rb2 = s.img.rbytes(v, ln), s.img.rbytes(v2, ln)
            nd = sum(1 for i in range(0, ln - 3, 4) if rb[i:i + 4] != rb2[i:i + 4]) if rb and rb2 else -1
            sd.append(f"{m2}@0x{v2:08X} ({evid(s, m2, v2)}) imm {'same/absent' if diff else 'differs'}; "
                      f"raw dwords differ {nd}")
        det.append((good, f"storer {m}@0x{v:08X} ({evid(s, m, v)}) sibs {len(sibs)}: " + "; ".join(sd)))
    return any(g for g, _d in det), " | ".join(d for _g, d in det)


def c_d(s, n, p, va, cls, ok, ev):
    k = s.rt_slots(va)
    hits = []
    for i in range(k):
        t = struct.unpack("<I", s.img.rbytes(va + 4 * i, 4))[0]
        ns = acc_names(s, t)
        if ns and all(class_of(m) == cls for m in ns):
            hits.append((i, sorted(ns)[0], evid(s, sorted(ns)[0], t)))
    return bool(hits), (f"own-only slots {len(hits)} of {k}" + (f"; first {hits[0][0]} {hits[0][1]} via {hits[0][2]}"
                                                                 if hits else ""))


COND = {"a": c_a, "a-scan": c_ascan, "b": c_b, "c": c_c, "d": c_d}


# -- sets
def build_sets():
    s0 = pin_rows.state(None)
    L = pin_lines()
    unr = unrowed_111()
    rl = rowed_lines(L)
    sA = s0.replant(write_pin("pin_rowed.txt", pin_with(L, retag=rl)))
    t16 = t16_lines(L, unr)
    sB = s0.replant(write_pin("pin_unrowed.txt", pin_with(L, drop=t16, add=unr)))
    return s0, L, unr, rl, t16, sA, sB


def rfail(s, va, n):
    rs = [r for r in s.by_row_va.get(va, ()) if r["name"] == n]
    if len(rs) != 1:
        return "no-row" if not rs else "rows-%d" % len(rs)
    f = [x for x in rs[0]["fails"] if x.startswith("route-vptr:")]
    return f[0][len("route-vptr:"):] if f else ("pass" if not rs[0]["fails"] else "other:" + rs[0]["fails"][0])


def refused(s, items):
    """[(va, name, p)] of items whose pin_rows route fails storer-sibling; also the reason Counter. Checks why()
    against pin_rows' own reason on every item (assertion)."""
    out, cnt = [], Counter()
    for va, n in items:
        rf = rfail(s, va, n)
        cnt[rf] += 1
        ps = sorted(s.byname.get(n, ()))
        if len(ps) == 1 and not rf.startswith(("other:", "no-row", "rows-")):
            mine = why(s, n, ps[0], va)
            assert (mine or "pass") == rf, f"why() {mine} != pin_rows {rf} at 0x{va:08X} {n}"
        if rf == "storer-sibling":
            out.append((va, n, ps[0]))
    return out, cnt


def sib_classes(s, n, p, va):
    """Classes of the masked-equal sibling storers of n's own corresponding storers."""
    _vtp, pst, by_vt, own, bylen, _rd = s.vindex()
    cls = n[4:-3]
    out = set()
    for q in by_vt.get(p, ()):
        if not any(m.startswith(tuple(x + cls for x in OWNP)) for m in s.pubs.get(q, ())):
            continue
        v, m, bad = s.accepted_of(q)
        if bad:
            continue
        ln = s.retail_size(m, v, s.procs[q])
        for q2 in bylen.get(ln, ()):
            if cls not in own[q2] and s.img.match(q2, v, ln) is not None:
                out |= own[q2]
    return out


def cmd_sets():
    s0, L, unr, rl, t16, sA, sB = build_sets()
    RA, ca = refused(sA, sorted(rl.values()))
    RB, cb = refused(sB, unr)
    out = [f"HEAD site-corr ??_7 rows: {len(rl)}; pin copy rowed (retagged {VTAG} corr-verified): "
           + ", ".join(f"{k} {v}" for k, v in sorted(ca.items()))]
    out.append(f"unrowed 111 (result_v.txt); 7.3 T16 rows dropped {len(t16)}; planted copy: "
               + ", ".join(f"{k} {v}" for k, v in sorted(cb.items())))
    sA0 = s0.replant(write_pin("pin_rowed_not16.txt", pin_with(L, retag=rl, drop=t16)))
    for va, n in sorted(rl.values()):
        a, b = rfail(sA, va, n), rfail(sA0, va, n)
        if a != b or a not in ("storer-sibling", "no-own-store", "slot-count-differs"):
            out.append(f"drift: 0x{va:08X} {n} rowed copy {a}; same copy without T16's 69 rows {b}; "
                       f"retail slots {sA.rt_slots(va)} vs {sA0.rt_slots(va)}")
    (HERE / "pin_rowed_not16.txt").unlink(missing_ok=True)
    t16set = {(int(L[k].split()[0], 16), L[k].split()[3]) for k in t16}
    kept_pass = sum(1 for va, n in unr if (va, n) in t16set and rfail(sB, va, n) == "pass")
    out.append(f"T16 rows at HEAD {len(t16set)}, of them passing in the planted copy {kept_pass}; refused unrowed "
               f"in T16 rows: {sum(1 for va, n, _p in RB if (va, n) in t16set)}")
    va_a, va_b = {x[0] for x in RA}, {x[0] for x in RB}
    ca_, cb_ = {x[1][4:-3] for x in RA}, {x[1][4:-3] for x in RB}
    out.append(f"refused storer-sibling: rowed {len(RA)}, unrowed {len(RB)}, union {len(va_a | va_b)}; "
               f"overlap by VA {len(va_a & va_b)}, by class name {len(ca_ & cb_)}")
    sc = {}
    for s, R in ((sA, RA), (sB, RB)):
        for va, n, p in R:
            sc[(va, n)] = sib_classes(s, n, p, va)
    cross_a = sum(1 for va, n, _p in RA if sc[(va, n)] & cb_)
    cross_b = sum(1 for va, n, _p in RB if sc[(va, n)] & ca_)
    nosib = sum(1 for v in sc.values() if not v)
    out.append(f"sibling-storer classes: rowed tables with a sibling class in the unrowed set {cross_a}; unrowed with "
               f"one in the rowed set {cross_b}; tables whose siblings are refused tables too "
               f"{sum(1 for k, v in sc.items() if v & (ca_ | cb_))} of {len(sc)}; no sibling found {nosib}")
    out.append("list (va name source sibling-classes):")
    for va, n, _p in sorted(RA + RB):
        src = "rowed" if va in va_a else "unrowed"
        out.append(f"  0x{va:08X} {n} {src} " + ",".join(sorted(sc[(va, n)])))
    txt = "\n".join(out) + "\n"
    (HERE / "sets.txt").write_text(txt, encoding="utf-8")
    print("\n".join(out[:6]))
    return 0


def cond_results(s, R):
    res = {}
    for i, c in enumerate(CONDS):
        prog("conditions", i + 1, len(CONDS))
        for va, n, p in R:
            info = {}
            w = why(s, n, p, va, COND[c], info)
            res[(c, va, n)] = (w, info.get("detail", ""))
    return res


def pairs(s, R):
    """Sibling pairs among R: (X, Y) with Y's class among X's sibling-storer classes, first 3 by VA plus FFly."""
    names = {n[4:-3]: (va, n, p) for va, n, p in R}
    out, seen = [], set()
    for va, n, p in sorted(R):
        for c in sorted(sib_classes(s, n, p, va)):
            y = names.get(c)
            if y and y[1] != n and frozenset((n, y[1])) not in seen:
                seen.add(frozenset((n, y[1])))
                out.append(((va, n, p), y))
    return out


def cmd_conds():
    s0, L, unr, rl, t16, sA, sB = build_sets()
    RA, _ = refused(sA, sorted(rl.values()))
    RB, _ = refused(sB, unr)
    out = []
    rs = {}
    for lab, s, R in (("rowed", sA, RA), ("unrowed", sB, RB)):
        r = cond_results(s, R)
        rs.update(r)
    tables = [("rowed", x) for x in RA] + [("unrowed", x) for x in RB]
    for c in CONDS:
        n_set = Counter(src for src, (va, n, _p) in tables if rs[(c, va, n)][0] is None)
        out.append(f"condition {c}: settled {sum(n_set.values())} of {len(tables)} (rowed {n_set['rowed']}, "
                   f"unrowed {n_set['unrowed']})")
    # c evidence of storer names among c-settled
    evc = Counter()
    for src, (va, n, _p) in tables:
        if rs[("c", va, n)][0] is None:
            d = rs[("c", va, n)][1]
            evc[d.split("(", 1)[1].split(")", 1)[0] if "(" in d else "?"] += 1
    out.append("condition c settled, storer name evidence: " + ", ".join(f"{k} {v}" for k, v in evc.most_common()))
    evb = Counter()
    for src, (va, n, _p) in tables:
        d = rs[("b", va, n)][1]
        if rs[("b", va, n)][0] is None:
            evb[d.split(" via ", 1)[1] if " via " in d else "?"] += 1
    out.append("condition b settled, slot-0 name evidence: " + ", ".join(f"{k} {v}" for k, v in evb.most_common()))
    scan_out = Counter()
    for src, (va, n, _p) in tables:
        d = rs[("a-scan", va, n)][1]
        k = int(d.split("outside corr ", 1)[1].split(":", 1)[0])
        scan_out["with" if k else "without"] += 1
    out.append(f"retail-scan storers outside the proto correspondence: tables with {scan_out['with']}, without "
               f"{scan_out['without']}")
    # FFlyController
    for (va, n) in (FFLY, FFLY3):
        hit = [x for x in tables if x[1][0] == va and x[1][1] == n]
        if not hit:
            out.append(f"FFly 0x{va:08X} {n}: not in the refused set")
            continue
        for c in CONDS:
            w, d = rs[(c, va, n)]
            out.append(f"FFly 0x{va:08X} {n} {hit[0][0]} condition {c}: {w or 'settled'}; {d}")
    # plants: sibling-pair name swaps (both rows retagged), evaluated on a combined copy
    allR = [x for _s, x in tables]
    sAB = s0.replant(write_pin("pin_both.txt", pin_with(L, retag=rl, drop=t16, add=unr)))
    pr = pairs(sAB, allR)
    eq = [(x, y) for x, y in pr if len(sAB.vt_slots(x[2], x[0])) == len(sAB.vt_slots(y[2], y[0]))
          and sAB.rt_slots(x[0]) == sAB.rt_slots(y[0])]
    ff = [x for x in eq if {x[0][1], x[1][1]} == {FFLY[1], FFLY3[1]}]
    setc = {c: {(va, n) for (cc, va, n), (w, _d) in rs.items() if cc == c and w is None} for c in CONDS}
    chosen = list(ff)
    for c in ("c", "d"):  # 2 pairs whose members both settle under c, then d (the plant tests that condition)
        chosen += [x for x in eq if x not in chosen and x[0][:2] in setc[c] and x[1][:2] in setc[c]][:2]
    chosen += [x for x in eq if x not in chosen][:max(0, 6 - len(chosen))]
    out.append(f"sibling pairs among the refused set: {len(pr)}; equal proto and retail slot counts {len(eq)}; "
               f"planted (swap): {len(chosen)}")
    kof = {(int(ln.split()[0], 16), ln.split()[3]): k for k, ln in enumerate(L) if not ln.startswith("#") and ln.split()}
    planted_accept = 0
    for i, (x, y) in enumerate(chosen):
        prog("plants", i + 1, len(chosen))
        base = pin_with(L, retag=rl, drop=t16, add=unr)
        ln = {k: t for k, t in enumerate(base)}
        kx = next(k for k, t in ln.items() if t.startswith(f"0x{x[0]:08X} data - {x[1]} "))
        ky = next(k for k, t in ln.items() if t.startswith(f"0x{y[0]:08X} data - {y[1]} "))
        base[kx], base[ky] = row_text(x[0], y[1]), row_text(y[0], x[1])
        sp = s0.replant(write_pin("pin_plant.txt", base))
        for va, nm in ((x[0], y[1]), (y[0], x[1])):
            p = sorted(sp.byname[nm])[0]
            line = [f"plant 0x{va:08X} {nm}: pin_rows {rfail(sp, va, nm)}"]
            for c in CONDS:
                w = why(sp, nm, p, va, COND[c])
                planted_accept += w is None
                line.append(f"{c} {w or 'ACCEPTED'}")
            line.append("earlier conditions set aside:")
            for c in CONDS:
                info = {}
                w = why(sp, nm, p, va, COND[c], info, skip=True)
                planted_accept += w is None
                line.append(f"{c} {w or 'ACCEPTED'}" + (f" ({info['detail'][:160]})" if w is None else ""))
            cls = nm[4:-3]
            bad = sorted({f"{r['name']} {r['fails'][0]}" for q in sp.vindex()[2].get(p, ())
                          for m in sp.pubs.get(q, ()) if m.startswith(tuple(x + cls for x in OWNP))
                          for r in sp.by_row_name.get(m, ()) if r["fails"]})
            if bad:
                line.append("own storer pin rows failing: " + ", ".join(bad[:3]))
            # the condition alone with the unplanted copy's storer names (storer pins accepted there): ok = the
            # planted class's own storers with a corresponding store, ev at the planted VA
            pst, by_vt = sAB.vindex()[1:3]
            ok0 = [q for q in by_vt.get(p, ()) if any(m.startswith(tuple(x + cls for x in OWNP)) for m in sAB.pubs[q])
                   and any(sAB.vptr_corr(q, y)[0] is not None for y in pst[q] if y[1] == p)]
            line.append(f"condition alone, unplanted storer names (own storers {len(ok0)}):")
            for c in CONDS:
                g, d = COND[c](sAB, nm, p, va, cls, ok0, sAB.vptr_evid().get(va, set()))
                planted_accept += bool(g)
                line.append(f"{c} {'ACCEPTED ' + d[:200] if g else 'refused'}")
            out.append("; ".join(line))
    # in place FFlyControllerV3 (its own row, retagged): HEAD and each condition
    va, n = FFLY3
    p = sorted(sA.byname[n])[0]
    out.append(f"in place 0x{va:08X} {n}: pin_rows {rfail(sA, va, n)}; "
               + "; ".join(f"{c} {why(sA, n, p, va, COND[c]) or 'settled'}" for c in CONDS))
    out.append(f"plants accepted by a condition (findings): {planted_accept}")
    out.append("per table (va name source; condition: result detail):")
    for src, (va, n, _p) in sorted(tables, key=lambda t: t[1][0]):
        out.append(f"  0x{va:08X} {n} {src}")
        for c in CONDS:
            w, d = rs[(c, va, n)]
            out.append(f"    {c}: {w or 'settled'}; {d}")
    (HERE / "pin_plant.txt").unlink(missing_ok=True)
    txt = "\n".join(out) + "\n"
    (HERE / "conds.txt").write_text(txt, encoding="utf-8")
    print("\n".join(x for x in out if not x.startswith("  ") and not x.startswith("    ")))
    return 0


def settled_by(fname="conds.txt"):
    """conds.txt per-table block -> {cond: {(va, name, src)}} settled."""
    out = defaultdict(set)
    cur = None
    for ln in (HERE / fname).read_text(encoding="utf-8").splitlines():
        if ln.startswith("  0x"):
            f = ln.split()
            cur = (int(f[0], 16), f[1], f[2])
        elif ln.startswith("    ") and cur:
            c, rest = ln.strip().split(": ", 1)
            if rest.startswith("settled"):
                out[c].add(cur)
            out["all"].add(cur)
    return out


def cmd_preflight():
    import candidates
    if not (HERE / "conds.txt").is_file():
        sys.exit("preflight: conds.txt missing; run `probe.py conds` first (it rebuilds it)")
    candidates.ARGS = argparse.Namespace(config=None)
    L = pin_lines()
    unr = unrowed_111()
    t16 = t16_lines(L, unr)
    st = settled_by()
    kof = {}
    for k, ln in enumerate(L):
        f = ln.split()
        if not ln.startswith("#") and len(f) == 6:
            kof[(int(f[0], 16), f[3])] = k

    def run(pin):
        old = candidates.SYMS_PIN
        candidates.SYMS_PIN = pin
        try:
            res = candidates.compute()
        finally:
            candidates.SYMS_PIN = old
        return {(r["va"], r["symbol"], r["lane"]): r["checks"] for r in res["out"] + res["near"] if not r.get("done")}

    jobs = [("HEAD", None)] + [(c, st[c]) for c in CONDS] + [("all-refused", st["all"])]
    base = None
    out = []
    for i, (lab, sset) in enumerate(jobs):
        prog("pin copies", i + 1, len(jobs))
        if sset is None:
            pin = pin_rows.PIN
        else:
            retag = {kof[(va, n)] for va, n, src in sset if src == "rowed"}
            add = [(va, n) for va, n, src in sset if src == "unrowed"]
            pin = write_pin("pin_pre.txt", pin_with(L, retag=retag, add=add))
        ch = run(pin)
        if base is None:
            base = ch
            rel = sum(1 for c in ch.values() if not c["reloc"]["pass"])
            out.append(f"HEAD: unmatched lane rows {len(ch)}, reloc fail {rel}")
            continue
        freed = [k for k, c in ch.items() if k in base and not base[k]["reloc"]["pass"] and c["reloc"]["pass"]
                 and all(base[k][x]["pass"] for x in base[k] if x != "reloc")]
        relp = [k for k, c in ch.items() if k in base and not base[k]["reloc"]["pass"] and c["reloc"]["pass"]]
        lost = [k for k, c in ch.items() if k in base and base[k]["reloc"]["pass"] and not c["reloc"]["pass"]]
        out.append(f"{lab}: settled {len(sset)}; reloc fail -> pass {len(relp)}; freed (only reloc failed before) "
                   f"{len(freed)} by lane {dict(Counter(k[2] for k in freed))}; reloc pass lost {len(lost)}")
        for k in sorted(freed):
            out.append(f"  freed {lab} 0x{k[0]:08X} {k[1]} {k[2]}")
    (HERE / "pin_pre.txt").unlink(missing_ok=True)
    txt = "\n".join(out) + "\n"
    (HERE / "preflight.txt").write_text(txt, encoding="utf-8")
    print("\n".join(x for x in out if not x.startswith("  ")))
    return 0


if __name__ == "__main__":
    cmd = sys.argv[1] if len(sys.argv) > 1 else ""
    sys.exit({"sets": cmd_sets, "conds": cmd_conds, "preflight": cmd_preflight}.get(cmd, lambda: sys.exit(
        "probe.py sets | conds | preflight"))())
