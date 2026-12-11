"""7.2 T3.c3 scratch: evidence class V (differing-slot vtable named by its own class's vptr store; C0019).

A `??_7X@@6B@` row (VA, X) is settled when every condition holds (first failing one is the refusal reason):
  public-not-unique   X is one PDB public p
  va-two-names        no other table name (symbols.txt, another pin row) at VA
  name-two-vas        X at no other VA
  slot-count-differs  vt_slots(p, VA) non-empty and rt_slots(VA) == the proto slot count (slot bytes may differ)
  no-own-store        a proto proc whose public is ??0/??1/??_G/??_E of X's class stores p by `mov [reg+d], imm32`
  storer-unnamed      ... and that proc has exactly one accepted retail VA (symbols.txt, or a passing pin row of an
                      ACCEPTED_STATUS); storer-ambiguous when 2+
  site-not-corresponding  the retail function has a `mov [reg+d], imm32` at the same offset with the same base and
                      displacement, else (equal vptr-store counts) at the same ordinal
  store-va-differs    every corresponding own store writes VA (one writing another VA refuses)
  va-claimed-by-other no corresponding store in any accepted-name proc writes VA for another ??_7 public
CLI: check_v.py [--plant] -> result lines; writes result_v.txt beside itself (names, VAs, counts only: D46)."""
import sys
from collections import Counter, defaultdict

from iced_x86 import Decoder, Mnemonic, OpKind, Register

import common
from common import pin_rows

OUT = common.HERE / "result_v.txt"


def stores(buf, va):
    """[(off, imm, base, disp)] of each `mov dword ptr [base+disp], imm32` (no index register)."""
    out, d = [], Decoder(32, buf, ip=va)
    for ins in d:
        if (ins.mnemonic == Mnemonic.MOV and ins.op_count == 2 and ins.op0_kind == OpKind.MEMORY
                and ins.op1_kind == OpKind.IMMEDIATE32 and ins.memory_index == Register.NONE
                and ins.memory_base != Register.NONE):
            out.append((ins.ip - va, ins.immediate32, ins.memory_base, ins.memory_displacement))
    return out


class V:
    def __init__(self, s):
        self.s = s
        img = s.img
        self.vtp = {v: n for v, ns in s.pubs.items() for n in ns if n.startswith("??_7")}
        self.pst = {}  # proto proc -> vptr stores (imm a ??_7 public)
        self.by_vt = defaultdict(list)  # proto vtable VA -> [proc]
        for p, ln in s.procs.items():
            b = img.pbytes(p, ln)
            if not b:
                continue
            st = [x for x in stores(b, p) if x[1] in self.vtp]
            if st:
                self.pst[p] = st
                for x in st:
                    if p not in self.by_vt[x[1]]:
                        self.by_vt[x[1]].append(p)
        self.rdata = [sec for sec in img.x["sections"] if sec["name"] == ".rdata"]
        self.evid = defaultdict(set)  # retail VA -> {(proto vtable name, proto proc, retail fn VA, how)}
        self.corr = {}  # (proc, off) -> (retail imm, how, retail VA) | (None, reason, retail VA)
        for p in self.pst:
            for off_i, x in enumerate(self.pst[p]):
                got = self.corresponding(p, x)
                self.corr[(p, x[0])] = got
                if got[0] is not None:
                    self.evid[got[0]].add((self.vtp[x[1]], p, got[2], got[1]))

    def retail_of(self, p):
        """Accepted retail VA of proto proc p via its publics -> (va, None) | (None, reason)."""
        vas, names = set(), {}
        for n in self.s.pubs.get(p, ()):
            for v in common.accepted_vas(self.s, n):
                vas.add(v)
                names[v] = n
        if not vas:
            return None, "storer-unnamed", None
        if len(vas) > 1:
            return None, "storer-ambiguous", None
        v = vas.pop()
        return v, None, names[v]

    def rstores(self, v, n, p):
        ln = common.retail_size(self.s, n, v, self.s.procs[p])
        b = self.s.img.rbytes(v, ln)
        if not b:
            return []
        lo = [(sec["virtualAddr"], sec["virtualAddr"] + sec["virtualSize"]) for sec in self.rdata]
        return [x for x in stores(b, v) if any(a <= x[1] < e for a, e in lo)]

    def corresponding(self, p, x):
        v, why, n = self.retail_of(p)
        if why:
            return None, why, None
        rs = self.rstores(v, n, p)
        off, _imm, base, disp = x
        for y in rs:
            if y[0] == off and y[2] == base and y[3] == disp:
                return y[1], "same-offset", v
        ps = self.pst[p]
        if len(ps) == len(rs):
            k = ps.index(x)
            y = rs[k]
            if y[2] == base and y[3] == disp:
                return y[1], "ordinal", v
        return None, "site-not-corresponding", v

    def check(self, va, x):
        """-> (None, info) settled | (reason, info)."""
        s = self.s
        info = {}
        ps = sorted(s.byname.get(x, ()))
        if len(ps) != 1:
            return "public-not-unique", info
        p = ps[0]
        others = (set(s.sy_va.get(va, ())) | {r["name"] for r in s.by_row_va.get(va, ())}) - {x}
        if others:
            return "va-two-names", info
        if (set(s.sy_name.get(x, ())) | {r["va"] for r in s.by_row_name.get(x, ()) if r.get("va") is not None}) - {va}:
            return "name-two-vas", info
        slots = s.vt_slots(p, va)
        info["slots"] = len(slots)
        info["slots_differ"] = sum(1 for pv, rv in slots if not (pv in s.procs and s.img.match(
            pv, rv, s.procs[pv], allow_const=False) is not None))
        if not slots or s.rt_slots(va) != len(slots):
            return "slot-count-differs", info
        cls = x[4:-3]
        own = [q for q in self.by_vt.get(p, ()) if any(n.startswith(("??0" + cls, "??1" + cls, "??_G" + cls, "??_E" + cls))
                                                         for n in s.pubs.get(q, ()))]
        if not own:
            return "no-own-store", info
        got = [(q, self.corr[(q, y[0])]) for q in own for y in self.pst[q] if y[1] == p]
        ok = [(q, g) for q, g in got if g[0] == va]
        bad = [(q, g) for q, g in got if g[0] is not None and g[0] != va]
        info["own"] = [(sorted(s.pubs[q])[0], g[2], g[1] if g[0] is not None else g[1]) for q, g in got]
        if bad:
            return "store-va-differs", info
        if not ok:
            reasons = Counter(g[1] for _q, g in got)
            for r in ("site-not-corresponding", "storer-ambiguous", "storer-unnamed"):
                if reasons[r]:
                    return r, info
        claim = {e[0] for e in self.evid.get(va, ())} - {x}
        if claim:
            info["claim"] = sorted(claim)
            return "va-claimed-by-other", info
        return None, info


def main(argv):
    s = common.state()
    v = V(s)
    lines = []
    cand = [r for r in s.rows if "grammar" not in r["fails"] and r["name"].startswith("??_7")
            and r["status"] not in pin_rows.ACCEPTED_STATUS]
    reasons, settled = Counter(), []
    for r in cand:
        why, info = v.check(r["va"], r["name"])
        reasons[why or "settled"] += 1
        if not why:
            settled.append((r, info))
    # unrowed: ??_7 publics with no table name anywhere, whose own corresponding stores all write one VA
    unrowed = []
    for va, ev in v.evid.items():
        for x in {e[0] for e in ev}:
            if not s.tab_name.get(x) and not s.tab_va.get(va):
                why, info = v.check(va, x)
                if not why:
                    unrowed.append((va, x))
    matched = set(s.matched)
    svas = {r["va"] for r, _i in settled}
    freed, partial = common.freed_rows(svas, matched)
    lines.append(f"class V candidates (??_7 pin rows, status outside ACCEPTED_STATUS): {len(cand)}")
    lines.append(f"settled {len(settled)}; refused " + ", ".join(f"{k} {n}" for k, n in sorted(reasons.items()) if k != "settled"))
    lines.append(f"settled with 1+ differing slot: {sum(1 for _r, i in settled if i['slots_differ'])}; slot bytes all equal: "
                 f"{sum(1 for _r, i in settled if not i['slots_differ'])}")
    lines.append(f"unrowed ??_7 publics the class would name (no table name at name or VA): {len(unrowed)}")
    for va, x in sorted(unrowed):
        lines.append(f"  unrowed 0x{va:08X} {x}")
    lines.append(f"function rows freed (candidates.jsonl, only reloc fails, all provisional targets settled): {len(freed)}; "
                 f"rows with a settled target still blocked by another: {partial}")
    for fva, sym, lane in freed:
        lines.append(f"  freed 0x{fva:08X} {sym} {lane}")
    for r, info in sorted(settled, key=lambda t: t[0]["va"]):
        lines.append(f"  settled 0x{r['va']:08X} {r['name']} slots {info['slots']} differ {info['slots_differ']} own "
                     + "; ".join(f"{n}@{rv and hex(rv)} {how}" for n, rv, how in info["own"]))
    out = "\n".join(lines) + "\n"
    OUT.write_text(out, encoding="utf-8")
    print(out if len(lines) < 40 else "\n".join(lines[:6]) + f"\n... ({len(lines)} lines in {OUT.name})")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
