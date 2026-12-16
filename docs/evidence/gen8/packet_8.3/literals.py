"""8.3 T2.c1 evidence (read-only; nothing applied: 8.3 rules these classes): census class C1 (reloc-target/.rdata,
literals named by content) measured for the 8.3 ruling packet, and the row counts of C2, C3, C6 on their keys with a
record. Figures land in literals.md beside this script.

Census in memory through census_8.2_demo.py's Ctx (naming_levers build / needs_compute / census_compute; its sub-class
key counts asserted against census_8.2_keys.md); m_rdata re-run for the census's own C1 line, then the same measure per
key: proto `??_C@`/`__real@` publics byte-equal to the retail content at the target -> unique / several / none.
Conflict keys: a unique name chosen for two class targets (two-vas), or a name already in a symbols table at another
VA (other-va). Usable = unique minus conflict.
Lever arithmetic: naming_levers.lever over N["held"] (the census's rule: alone = rows whose needs all lie in the set).
Replant: one scratch copy of config/retail/symbols_pin.txt under .run/8.3/t2/c1/ with one line per planted key in the
TAGS form census_8.2_demo.line_for gives (literal-bytes / real-bytes); pin_rows State.replant on the copy (the lines'
fails, round 1 = admits / refuses by reason); refused lines dropped and the copy replanted until every planted line is
admitted; candidates.compute() with SYMS_PIN = that copy against the base copy: held rows (N["held"]) whose candidates
row goes from failing to passing = freed, measured; rows whose blocking targets (unresolved or not accepted) drop but
whose reloc check still fails = partly. Copies deleted.
Risks over the usable set: (a) float-in-a-table: a float-read target in .rdata within 8 bytes; a site reaching the
target through a base or index register (iced_x86 decode of the referring rows' retail bytes); the target strictly
inside a sized entry of symbols.txt / symbols_pin.txt; the literal's proto public inside a proto S_GDATA32/S_LDATA32
record extent (pdb_types.tsize). (b) named-const-array: a proto data record start or a non-literal, non-exec proto
public whose bytes equal the content; a referring site that is not a literal operand (string: imm32 / lea; float: an
x87/SSE float read), by the same decode. Sites are the census's: the held rows' (C["info"]).
C2 / C3: census_8.2_demo name_measure's classification kept per key; C6: its 5 keys. Floor input: match_one.load_ledger.
Prints names, VAs and counts only (D46: ??_C@ names masked by pin_rows.mask; no string text, no bytes).
--strict (8.3 T2.c7; prints only its own section, scratch .run/8.3/t2/c7/): the usable and conflict keys under the four
conditions an independent blind reading (T2.b2) found the content key alone needs. References: a whole-image scan of
every 4-byte window of every retail code section (a section named as a proto exec section; the XBE flags every
section executable) whose value is an .rdata VA; the covering instruction by a
majority vote over SWEEPS iced_x86 linear decodes (a decode meeting an invalid opcode at or before the window has
no vote); a window is a reference only when it is that instruction's imm32 or
disp32 field. A: every reference fits the kind (string: imm32 or lea with no base/index; float4/float8: an absolute
float32/float64 memory read) and a string's byte before is NUL or the target is 4-aligned; undecided with 0 references.
B: no other .rdata VA holding the content has a reference (code, or a 4-aligned dword of a section named as a proto
non-exec section).
C: no proto .rdata/.data copy of the content outside every literal public's extent at an item boundary (string: byte
before NUL or 4-aligned; float4: 4-aligned; float8: 8-aligned). D: the references fix one length (all address uses:
through the first NUL; all 4-byte reads: 4; all 8-byte reads: 8; else undecided) and exactly one proto literal public
has those bytes at its own length, a ??_C@ for an address use, a __real@ for a read, and it is the key's name. Strict = pass on all four. Then
lever and replant (as above) for strict, strict strings, strict floats; neighbour agreement (equal bytes before and
after, retail vs the public, cap 64); 0x001EC730 as a wide string (one-line replant); 0x00202020's reference forms.
Usage: literals.py [--repo DIR] [--strict]. Exit 0 when every block printed; 2 on a refused input.
"""
import argparse
import bisect
import importlib.util
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
SUB = "reloc-target/.rdata"
CENSUS = {"keys": 348, "unique": 318, "measured": 346, "alone": (74, 35518), "with": (146, 104399), "conflicts": 5}
NEAR = 8  # bytes: a float-read target this close is "adjacent"


def load_demo():
    spec = importlib.util.spec_from_file_location("census_8_2_demo", HERE.parent / "census_8.2_demo.py")
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


def hx(v):
    return f"0x{v:08X}" if v is not None else "-"


def nb(n):
    return f"{n:,}"


class Lit:
    def __init__(self, repo, scr="c1"):
        self.demo = load_demo()
        made = [p for p in (repo / ".run" / "8.2", repo / ".run" / "8.2" / "t13", repo / ".run" / "8.2" / "t13" / "c3")
                if not p.exists()]
        self.cx = cx = self.demo.Ctx(repo)
        for p in reversed(made):  # Ctx makes the 8.2 demo's scratch folder: removed again when this run made it
            if p.is_dir() and not any(p.iterdir()):
                p.rmdir()
        cx.scr = repo / ".run" / "8.3" / "t2" / scr / "trial"
        cx.scr.mkdir(parents=True, exist_ok=True)
        self.repo, self.nl, self.pr, self.cand = repo, cx.nl, cx.pr, cx.cand
        self.img, self.x, self.E = cx.img, cx.x, cx.E
        self.held = cx.N["held"]
        self.keys = cx.subs[SUB]
        self.tables = defaultdict(list)  # name -> [(va, table file, kind, size, status)]
        self.sized = []
        for path in (self.cand.SYMS, self.cand.SYMS_PIN):
            for ln in path.read_text(encoding="utf-8").splitlines():
                if not ln.strip() or ln.startswith("#"):
                    continue
                f = ln.split()
                va, size = int(f[0], 16), None if f[2] == "-" else int(f[2], 16)
                self.tables[" ".join(f[3:-2])].append((va, path.name, f[1], size, f[-1]))
                if size:
                    self.sized.append((va, va + size, path.name))
        self.sized.sort()

    def size(self, ix):
        return sum(self.held[i][0]["size"] for i in ix)

    def lever(self, ks):
        lv = self.nl.lever(self.held, set(ks))
        return lv, (len(lv["alone"]), self.size(lv["alone"])), (len(lv["with"]), self.size(lv["with"]))

    # -- C1 per key: m_rdata's measure kept per key
    def per_key(self):
        img, ns, cx = self.img, self.cx.ns, self.cx
        lit = defaultdict(set)
        for n, pvs in self.x["byname"].items():
            for pt in pvs:
                b = None
                if n.startswith("??_C@"):
                    L = ns.str_len(img, n, pt)
                    b = img.pbytes(pt, L) if L else None
                elif n.startswith("__real@") and len(n) - 7 in (8, 16):
                    b = img.pbytes(pt, (len(n) - 7) // 2)
                if b:
                    lit[bytes(b)].add(n)
        K = {}
        for k in self.keys:
            ty, t = cx.why_tail(k), k[1]
            c = None
            if ty == "string":
                s = img.rsec(t)
                b = img.rbytes(t, min(4096, s["virtualAddr"] + s["rawSize"] - t)) or b""
                z = b.find(b"\0")
                c = bytes(b[:z + 1]) if z >= 0 else None
            elif ty in ("float4", "float8"):
                c = bytes(img.rbytes(t, int(ty[5:])) or b"") or None
            nm = sorted(lit.get(c, set())) if c else []
            K[t] = {"k": k, "ty": ty, "c": c, "names": nm,
                    "state": "other" if ty not in ("string", "float4", "float8") else
                    "unique" if len(nm) == 1 else "several" if nm else "none"}
        chosen = defaultdict(list)
        for t, d in K.items():
            if d["state"] == "unique":
                chosen[d["names"][0]].append(t)
        for t, d in K.items():
            d["conf"] = []
            if d["state"] != "unique":
                continue
            n = d["names"][0]
            for t2 in chosen[n]:
                if t2 != t:
                    d["conf"].append(("two-vas", t2, "class C1 key"))
            for va, tab, _kd, _sz, st in self.tables.get(n, ()):
                if va != t:
                    d["conf"].append(("other-va", va, f"{tab} ({st})"))
        return K

    # -- trials
    def plant(self, ts, label):
        cx = self.cx
        base = cx.pin_base if cx.pin_base.endswith("\n") else cx.pin_base + "\n"
        nbase = len(base.split("\n"))  # first planted line's 1-based number
        lines = {t: cx.line_for(SUB, t)[0] for t in ts}
        cur, first, rounds = list(ts), None, 0
        p = cx.scr / f"pin_{label}.txt"
        try:
            while True:
                rounds += 1
                p.write_bytes((base + "".join(lines[t] + "\n" for t in cur)).encode("utf-8"))
                try:
                    s2 = cx.st.replant(p)
                except self.pr.Refuse as e:
                    return {"refused_file": str(e), "first": {}, "admitted": [], "rounds": rounds, "rows": {}}
                by = {r["line"]: r for r in s2.rows}
                res = {t: (by[nbase + i]["fails"] if nbase + i in by else ["no row"]) for i, t in enumerate(cur)}
                if first is None:
                    first = res
                bad = [t for t in cur if res[t]]
                if not bad:
                    break
                cur = [t for t in cur if not res[t]]
            moved = sum(1 for r in cx.st.rows if r["line"] not in by or r["fails"] != by[r["line"]]["fails"])
            rows = cx.compute(p)
        finally:
            p.unlink(missing_ok=True)
        return {"first": first, "admitted": cur, "rounds": rounds, "rows": rows, "moved": moved}

    def blocking(self, r, funcs):
        return {s["target"] for s in r["sites"] if s["resolved"] is None
                or not self.cand.accepted(s["resolved"], s["target"], funcs)}

    def effect(self, base, rows):
        funcs = self.cand.load_symbols()[0]
        held = {r["va"] for r, _nd in self.held}
        freed, partly, other = [], [], 0
        for va, b in sorted(base.items()):
            a = rows.get(va)
            if a is None or b["pass"]:
                continue
            bb, ab = self.blocking(b, funcs), self.blocking(a, funcs)
            if a["pass"] and va in held:
                freed.append(a)
            elif a["pass"]:
                other += 1
            elif len(ab) < len(bb):
                partly.append(a)
        return freed, partly, other

    # -- decode a referring site (iced_x86, the decoder pin_rows uses)
    def site_form(self, rva, rsize, off, t):
        from iced_x86 import Decoder, MemorySize, Mnemonic, OpKind, Register
        if not hasattr(self, "_mn"):
            self._mn = {v: k for k, v in vars(Mnemonic).items() if isinstance(v, int) and k.isupper()}
        rb = self.img.rbytes(rva, rsize)
        if rb is None:
            return "no-bytes", None
        d = Decoder(32, bytes(rb), ip=rva)
        at = rva + off
        for ins in d:
            if not ins.ip <= at < ins.ip + ins.len:
                continue
            mn = self._mn.get(ins.mnemonic, str(ins.mnemonic))
            imm = any(ins.op_kind(i) in (OpKind.IMMEDIATE32, OpKind.IMMEDIATE8TO32) for i in range(ins.op_count)) \
                and (ins.immediate32 & 0xFFFFFFFF) == t
            mem = any(ins.op_kind(i) == OpKind.MEMORY for i in range(ins.op_count)) \
                and (ins.memory_displacement & 0xFFFFFFFF) == t
            if imm and not mem:
                return "imm", mn
            if not mem:
                return "other", mn
            reg = ins.memory_base != Register.NONE or ins.memory_index != Register.NONE
            if reg:
                return "indexed", mn
            if ins.mnemonic == Mnemonic.LEA:
                return "lea-abs", mn
            write = ins.op_count and ins.op_kind(0) == OpKind.MEMORY and mn in (
                "MOV", "MOVSS", "MOVSD", "FST", "FSTP", "FIST", "FISTP", "MOVQ", "MOVAPS", "MOVUPS")
            if ins.memory_size in (MemorySize.FLOAT32, MemorySize.FLOAT64):
                return ("float-write" if write else "float-read"), mn
            return ("mem-write" if write else "mem-read"), mn
        return "undecoded", None


SWEEPS, BACK = 24, 48  # T2.c7: linear decodes per window, started at window-48 .. window-25 (T2.b2's insn_at)
NB_CAP = 64  # T2.c7 neighbour agreement cap, bytes
WIDTH = {"UINT32": 4, "INT32": 4, "FLOAT32": 4, "UINT64": 8, "INT64": 8, "FLOAT64": 8}
NOREF = ("split", "not-operand")


class Refs:
    """T2.c7 whole-image reference scan: every 4-byte window of every retail executable section whose value is an
    .rdata VA; 4-aligned dwords of the other sections with such a value (data pointers)."""

    def __init__(self, img):
        from iced_x86 import InstructionInfoFactory, MemorySize, Mnemonic, OpAccess
        self.img, self.fac = img, InstructionInfoFactory()
        self.msz = {v: k for k, v in vars(MemorySize).items() if isinstance(v, int) and k.isupper()}
        self.LEA, self.INVALID = Mnemonic.LEA, Mnemonic.INVALID
        self.reads = {OpAccess.READ, OpAccess.COND_READ}
        xs = img.x["sections"]
        self.rd = next(s for s in xs if s["name"] == ".rdata")
        self.lo, self.hi = self.rd["virtualAddr"], self.rd["virtualAddr"] + self.rd["rawSize"]
        # every retail section carries the XBE EXECUTABLE flag: code = a retail section named as a proto exec section
        pex = {s["name"]: s["exec"] for s in img.psecs}
        self.code = [s["name"] for s in xs if pex.get(s["name"])]
        self.data = [s["name"] for s in xs if pex.get(s["name"]) is False]
        self.win = defaultdict(list)  # .rdata VA -> code windows holding it
        self.dptr = set()
        for s in xs:
            if s["name"] not in pex:
                continue
            buf = img.xb[s["rawAddr"]:s["rawAddr"] + s["rawSize"]]
            ex = pex[s["name"]]
            for sh in (range(4) if ex else ((-s["virtualAddr"]) % 4,)):
                m = (len(buf) - sh) // 4
                for k, d in enumerate(struct.unpack_from(f"<{m}I", buf, sh)):
                    if self.lo <= d < self.hi:
                        if ex:
                            self.win[d].append(s["virtualAddr"] + sh + 4 * k)
                        else:
                            self.dptr.add(d)
        self.memo = {}

    def form(self, w):
        """Window w -> the vote-winning form of its covering instruction: imm | lea-abs | lea-idx |
        <abs|idx>-<MemorySize>-<read|write|none> (w is the disp32) | not-operand | split (no instruction covers w..w+3)."""
        if w in self.memo:
            return self.memo[w]
        from iced_x86 import Decoder, Register
        s = self.img.rsec(w)
        lo, hi = s["virtualAddr"], s["virtualAddr"] + s["rawSize"]
        votes = Counter()
        st0 = max(lo, w - BACK)
        for st in range(st0, min(st0 + SWEEPS, w + 1)):
            d = Decoder(32, bytes(self.img.rbytes(st, min(w + 16, hi) - st)), ip=st)
            for ins in d:
                if ins.mnemonic == self.INVALID and ins.ip <= w:
                    break  # an invalid opcode before or at w: this sweep is out of sync, no vote
                if ins.ip + ins.len <= w:
                    continue
                f = "split"
                if ins.mnemonic != self.INVALID and ins.ip <= w and w + 4 <= ins.ip + ins.len:
                    off, co = w - ins.ip, d.get_constant_offsets(ins)
                    f = "not-operand"
                    if co.has_immediate and co.immediate_offset == off and co.immediate_size == 4:
                        f = "imm"
                    elif co.has_displacement and co.displacement_offset == off and co.displacement_size == 4:
                        idx = ins.memory_base != Register.NONE or ins.memory_index != Register.NONE
                        if ins.mnemonic == self.LEA:
                            f = "lea-idx" if idx else "lea-abs"
                        else:
                            acc = {m.access for m in self.fac.info(ins).used_memory()}
                            rw = "read" if acc and acc <= self.reads else "write" if acc else "none"
                            f = f"{'idx' if idx else 'abs'}-{self.msz.get(ins.memory_size, ins.memory_size)}-{rw}"
                votes[(ins.ip, f)] += 1
                break
        self.memo[w] = f = votes.most_common(1)[0][0][1] if votes else "split"
        return f

    def refs(self, t):
        return [f for f in (self.form(w) for w in self.win.get(t, ())) if f not in NOREF]

    def referenced(self, v):
        return v in self.dptr or bool(self.refs(v))


def occ(buf, base, c):
    out, i = [], buf.find(c)
    while i >= 0:
        out.append((base + i, i))
        i = buf.find(c, i + 1)
    return out


def strict_main(repo, demo):
    prog = demo.prog
    step, NSTEP = 0, 9

    def tick():
        nonlocal step
        step += 1
        prog("steps", step, NSTEP)
    prog("steps", 0, NSTEP)
    S = Lit(repo, "c7")
    cx, img, nl, ns = S.cx, S.img, S.nl, S.cx.ns

    def mask(n):  # main's mask (D46)
        return re.sub(r"__real@[0-9A-Fa-f]+", "__real@ (float literal)", cx.mask(n))
    cx.m_rdata()
    K = S.per_key()
    uniq = sorted(t for t, d in K.items() if d["state"] == "unique")
    conf = sorted(t for t in uniq if K[t]["conf"])
    usable = sorted(t for t in uniq if not K[t]["conf"])
    named = {t for t in cx.names if t in K}
    if set(uniq) != named:
        print(f"REFUSED per-key unique set ({len(uniq)}) != m_rdata's named set ({len(named)})")
        return 2
    tick()
    R = Refs(img)
    tick()
    lit, ext = defaultdict(set), []  # literal public bytes -> names; extents
    for n, pvs in cx.x["byname"].items():
        for pt in pvs:
            L = None
            if n.startswith("??_C@"):
                L = ns.str_len(img, n, pt)
            elif n.startswith("__real@") and len(n) - 7 in (8, 16):
                L = (len(n) - 7) // 2
            b = img.pbytes(pt, L) if L else None
            if b:
                lit[bytes(b)].add(n)
                ext.append((pt, pt + L))
    ext.sort()
    ext_lo = [a for a, _b in ext]

    def in_lit(v):
        i = bisect.bisect_right(ext_lo, v) - 1
        while i >= 0 and ext[i][0] > v - 4096:
            if ext[i][0] <= v < ext[i][1]:
                return True
            i -= 1
        return False
    pim = [(img.base + s["va"], img.exe[s["rawptr"]:s["rawptr"] + s["rawsize"]]) for s in img.psecs
           if s["name"] in (".rdata", ".data")]
    rbuf = img.xb[R.rd["rawAddr"]:R.rd["rawAddr"] + R.rd["rawSize"]]

    def wide(t):
        b = img.rbytes(t, min(4096, R.hi - t)) or b""
        for i in range(0, len(b) - 1, 2):
            if b[i:i + 2] == b"\0\0":
                return bytes(b[:i + 2])
        return None

    def conds(t, ty, c, names):
        """-> ({A, B, C, D: pass | fail | undecided}, detail) for key t of kind ty (string, wide, float4, float8)."""
        refs = R.refs(t)
        st = ty in ("string", "wide")
        fit = (lambda f: f in ("imm", "lea-abs")) if st else (lambda f: f == f"abs-FLOAT{32 if ty == 'float4' else 64}-read")
        start = (img.rbytes(t - 1, 1) == b"\0" or t % 4 == 0) if st else True
        A = "fail" if not start else "undecided" if not refs else "pass" if all(map(fit, refs)) else "fail"
        others = [o for o, _i in occ(rbuf, R.lo, c) if o != t and R.referenced(o)]
        B = "fail" if others else "pass"
        al = 4 if ty == "float4" else 8 if ty == "float8" else None
        copies = []
        for sv, buf in pim:
            for v, i in occ(buf, sv, c):
                if in_lit(v):
                    continue
                if (i == 0 or buf[i - 1] == 0 or v % 4 == 0) if al is None else v % al == 0:
                    copies.append(v)
        C = "fail" if copies else "pass"
        ws = {"str" if f in ("imm", "lea-abs") else WIDTH.get(m.group(1)) if (m := re.fullmatch(r"abs-(\w+)-read", f))
              else None for f in refs}
        D, dn = "undecided", []
        if len(ws) == 1 and None not in ws:
            w = next(iter(ws))
            if w == "str":
                cd, want = (wide(t) if ty == "wide" else c), "??_C@"
            else:
                cd, want = bytes(img.rbytes(t, w) or b""), "__real@"
            dn = sorted(lit.get(cd, set())) if cd else []
            D = "pass" if len(dn) == 1 and dn[0].startswith(want) and dn == sorted(names) else "fail"
        return {"A": A, "B": B, "C": C, "D": D}, {"refs": refs, "start": start, "others": others, "copies": copies,
                                                  "dnames": dn, "ws": ws}

    res = {}
    allk = usable + conf
    for i, t in enumerate(allk):
        res[t] = conds(t, K[t]["ty"], K[t]["c"], K[t]["names"])
        if (i + 1) % 50 == 0 or i + 1 == len(allk):
            prog("keys", i + 1, len(allk))
    tick()
    nwin = sum(len(v) for v in R.win.values())
    dec = Counter(R.form(w) if R.form(w) in NOREF else "operand" for t in allk for w in R.win.get(t, ()))
    print("== strict conditions (T2.c7)")
    print(f"  scan: code sections {len(R.code)} ({', '.join(R.code)}); code windows holding an .rdata VA "
          f"{nb(nwin)}; .rdata VAs held by a 4-aligned dword of {', '.join(R.data)} {nb(len(R.dptr))}")
    print("  windows at the measured keys: " + ", ".join(f"{k} {v}" for k, v in sorted(dec.items())))
    TY = ("string", "float4", "float8")
    for lab, ts in (("usable", usable), ("conflict", conf)):
        print(f"== conditions over the {lab} keys ({len(ts)}: " + ", ".join(
            f"{ty} {sum(K[t]['ty'] == ty for t in ts)}" for ty in TY) + ")")
        for cnd in "ABCD":
            cc = Counter((res[t][0][cnd], K[t]["ty"]) for t in ts)
            print(f"  {cnd}: " + "; ".join(f"{o} {sum(cc[(o, ty)] for ty in TY)} (" + ", ".join(
                f"{ty} {cc[(o, ty)]}" for ty in TY) + ")" for o in ("pass", "fail", "undecided")))
            for o in ("fail", "undecided"):
                for ty in TY:
                    vs = [t for t in ts if res[t][0][cnd] == o and K[t]["ty"] == ty]
                    if vs:
                        print(f"    {cnd} {o} {ty} {len(vs)}: " + ", ".join(hx(t) for t in vs))
            if cnd == "A":
                fm = Counter(f for t in ts if res[t][0]["A"] == "fail" for f in set(res[t][1]["refs"]))
                ns_ = sum(1 for t in ts if not res[t][1]["start"])
                print(f"    A fail: string start (byte before not NUL, not 4-aligned) {ns_}; reference forms on failing "
                      "keys: " + ", ".join(f"{k} {v}" for k, v in sorted(fm.items())))
                for t in ts:
                    if res[t][0]["A"] == "undecided":
                        print(f"    A undecided {hx(t)}: code windows " + (", ".join(f"{k} {v}" for k, v in sorted(
                            Counter(R.form(w) for w in R.win.get(t, ())).items())) or "none")
                              + f"; held by a data-section dword {'yes' if t in R.dptr else 'no'}")
            if cnd == "B":
                for t in ts:
                    if res[t][0]["B"] == "fail" and K[t]["ty"] != "string":
                        print(f"    B fail {hx(t)}: other referenced .rdata VAs " + ", ".join(
                            hx(o) for o in res[t][1]["others"]))
            if cnd == "D":
                wc = Counter("+".join(sorted(str(w) for w in res[t][1]["ws"])) or "none" for t in ts
                             if res[t][0]["D"] != "pass")
                print("    D not pass, reference-fixed lengths: " + ", ".join(f"{k} {v}" for k, v in sorted(wc.items())))
        sp = [t for t in ts if all(v == "pass" for v in res[t][0].values())]
        print(f"  pass all four: {len(sp)} (" + ", ".join(f"{ty} {sum(K[t]['ty'] == ty for t in sp)}" for ty in TY) + ")")
    strict = [t for t in usable if all(v == "pass" for v in res[t][0].values())]
    sets = (("strict", strict), ("strict strings", [t for t in strict if K[t]["ty"] == "string"]),
            ("strict floats", [t for t in strict if K[t]["ty"] != "string"]))

    # replants
    bp = cx.scr / "pin_base.txt"
    bp.write_bytes(cx.pin_base.encode("utf-8"))
    try:
        base = cx.compute(bp)
    finally:
        bp.unlink(missing_ok=True)
    tick()
    for lab, ts in sets:
        lv, al, wi = S.lever([K[t]["k"] for t in ts])
        print(f"== {lab} ({len(ts)} keys): lever carriers {len(lv['carry'])}; alone {al[0]} rows {nb(al[1])} B; "
              f"with co {wi[0]} rows {nb(wi[1])} B")
        if not ts:
            tick()
            continue
        r = S.plant(ts, lab.replace(" ", "_"))
        tick()
        if "refused_file" in r:
            print(f"  pin_rows REFUSED the copy: {r['refused_file']}")
            continue
        fr = Counter(";".join(f) or "admitted" for f in r["first"].values())
        print(f"  replant: lines planted {len(ts)}; round 1 pin_rows: " + ", ".join(
            f"{k} {v}" for k, v in sorted(fr.items(), key=lambda kv: (-kv[1], kv[0]))))
        print(f"  rounds to a fail-free copy {r['rounds']}; lines admitted {len(r['admitted'])}; existing rows whose "
              f"fails moved {r['moved']}")
        freed, partly, other = S.effect(base, r["rows"])
        keep = [x for x in freed if any(k[0] != "va" for k in cx.held[x["va"]][1])]
        clean = [x for x in freed if x not in keep]
        print(f"  held rows failing -> passing: {len(freed)} rows {nb(sum(x['size'] for x in freed))} B; no need left "
              f"(freed alone) {len(clean)} rows {nb(sum(x['size'] for x in clean))} B; still a note or bucket need "
              f"{len(keep)} rows {nb(sum(x['size'] for x in keep))} B (" + ", ".join(hx(x['va']) for x in keep) + ")")
        print(f"  rows losing blockers but staying held: {len(partly)} rows {nb(sum(x['size'] for x in partly))} B; "
              f"rows passing that are not held rows: {other}")
        la = {S.held[i][0]["va"] for i in lv["alone"]}
        fv = {x["va"] for x in clean}
        print(f"  vs lever alone: both {len(la & fv)}; lever only {len(la - fv)}; replant only {len(fv - la)}")

    # neighbour agreement
    def eq_run(rva, pva, sign):
        n = 0
        while n < NB_CAP:
            a = img.rbytes(rva - n - 1 if sign < 0 else rva + n, 1)
            b = img.pbytes(pva - n - 1 if sign < 0 else pva + n, 1)
            if a is None or b is None or bytes(a) != bytes(b):
                break
            n += 1
        return n
    nbr = {}
    for t in strict:
        pts = sorted(cx.x["byname"][K[t]["names"][0]])
        L = len(K[t]["c"])
        nbr[t] = (eq_run(t, pts[0], -1), eq_run(t + L, pts[0] + L, 1), len(pts))
    z = [t for t in strict if nbr[t][:2] == (0, 0)]
    print(f"== neighbour agreement over the strict set ({len(strict)}; cap {NB_CAP}; publics with more than one VA "
          f"{sum(1 for v in nbr.values() if v[2] > 1)})")
    for ty in TY:
        ts = [t for t in strict if K[t]["ty"] == ty]
        print(f"  {ty} {len(ts)}: 0 both sides {sum(1 for t in ts if nbr[t][:2] == (0, 0))}; 0 one side only "
              f"{sum(1 for t in ts if (nbr[t][0] == 0) != (nbr[t][1] == 0))}; at least 1 both sides "
              f"{sum(1 for t in ts if nbr[t][0] and nbr[t][1])}; cap both sides "
              f"{sum(1 for t in ts if nbr[t][:2] == (NB_CAP, NB_CAP))}")
    print(f"  0 both sides {len(z)}: " + ", ".join(hx(t) for t in z))

    # 0x001EC730 and 0x00202020
    t = 0x001EC730
    wc = wide(t)
    wn = sorted(lit.get(wc, set())) if wc else []
    print(f"== {hx(t)} (census type {K[t]['ty']}): wide string through a 2-byte NUL, length {len(wc) if wc else '-'} B; "
          f"proto literal publics with those bytes {len(wn)} (??_C@_1 {sum(n.startswith('??_C@_1') for n in wn)}): "
          + ", ".join(mask(n) for n in wn))
    if len(wn) == 1:
        cw, dw = conds(t, "wide", wc, wn)
        print("  conditions as a wide string: " + ", ".join(f"{k} {v}" for k, v in cw.items())
              + f"; reference forms {'/'.join(dw['refs'])}")
        pts = sorted(cx.x["byname"][wn[0]])
        print(f"  neighbours: before {eq_run(t, pts[0], -1)}, after {eq_run(t + len(wc), pts[0] + len(wc), 1)}")
        cx.names[t] = (wn[0], "proto PDB public, wide string bytes equal", "data", None)
        _lv, al, wi = S.lever([K[t]["k"]])
        r = S.plant([t], "wide")
        print(f"  lever alone {al[0]} rows {nb(al[1])} B; with co {wi[0]} rows")
        if "refused_file" in r:
            print(f"  pin_rows REFUSED the copy: {r['refused_file']}")
        else:
            print(f"  replant one line: pin_rows round 1 {';'.join(r['first'][t]) or 'admitted'}; lines admitted "
                  f"{len(r['admitted'])}; existing rows whose fails moved {r['moved']}")
            freed, partly, other = S.effect(base, r["rows"])
            print(f"  held rows failing -> passing {len(freed)}: " + ", ".join(
                f"{hx(x['va'])} {mask(x['symbol'])} {x['size']} B" for x in freed)
                + f"; rows losing blockers but staying held {len(partly)}; not held rows passing {other}")
    tick()
    t = 0x00202020
    fm = Counter(R.form(w) for w in R.win.get(t, ()))
    pz = "yes" if img.rbytes(t - 1, 1) == b"\0" else "no"
    print(f"== {hx(t)} (census type {K[t]['ty']}): code windows " + ", ".join(f"{k} {v}" for k, v in sorted(fm.items()))
          + f"; held by a data-section 4-aligned dword {'yes' if t in R.dptr else 'no'}; float reads "
          f"{sum(1 for f in R.refs(t) if 'FLOAT' in f)}; byte before NUL {pz}")
    tick()
    try:
        cx.scr.rmdir()
    except OSError:
        pass
    print("literals --strict: done")
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--repo")
    ap.add_argument("--strict", action="store_true", help="T2.c7: the strict conditions section only")
    a = ap.parse_args()
    demo = load_demo()
    repo = demo.find_repo(a.repo)
    if a.strict:
        return strict_main(repo, demo)
    prog = demo.prog
    step, NSTEP = 0, 11

    def tick():
        nonlocal step
        step += 1
        prog("steps", step, NSTEP)
    prog("steps", 0, NSTEP)
    S = Lit(repo)
    cx, img, nl = S.cx, S.img, S.nl
    def mask(n):  # pin_rows.mask, and a __real@ name's hex (the float's bytes) masked too (D46)
        return re.sub(r"__real@[0-9A-Fa-f]+", "__real@ (float literal)", cx.mask(n))
    tick()

    L_census, haz = cx.m_rdata()
    K = S.per_key()
    tick()
    st = Counter((d["ty"], d["state"]) for d in K.values())
    uniq = sorted(t for t, d in K.items() if d["state"] == "unique")
    conf = sorted(t for t in uniq if K[t]["conf"])
    usable = sorted(t for t in uniq if not K[t]["conf"])
    named = {t for t in cx.names if t in K}
    if set(uniq) != named:
        print(f"REFUSED per-key unique set ({len(uniq)}) != m_rdata's named set ({len(named)})")
        return 2
    print("== C1 keys")
    print(f"  census m_rdata (re-run): {L_census[0]}")
    print(f"  census hazard (re-run): {haz}")
    print(f"  keys {len(K)}; measured (string/float4/float8) {sum(v for (ty, s), v in st.items() if s != 'other')}; "
          f"unique {len(uniq)}; several {sum(v for (ty, s), v in st.items() if s == 'several')}; none "
          f"{sum(v for (ty, s), v in st.items() if s == 'none')}; other {sum(v for (ty, s), v in st.items() if s == 'other')}")
    print("  by type: " + ", ".join(f"{ty} {s} {v}" for (ty, s), v in sorted(st.items())))
    print(f"  conflict keys {len(conf)}; usable {len(usable)} (unique minus conflict)")

    # lever arithmetic
    rows_all = [K[t]["k"] for t in K]
    for lab, ks in (("all 348", rows_all), ("unique", [K[t]["k"] for t in uniq]), ("usable", [K[t]["k"] for t in usable])):
        lv, al, wi = S.lever(ks)
        print(f"  lever {lab} ({len(ks)} keys): carriers {len(lv['carry'])}; alone {al[0]} rows {nb(al[1])} B; with co "
              f"{wi[0]} rows {nb(wi[1])} B")
    tick()

    # replants
    bp = cx.scr / "pin_base.txt"
    bp.write_bytes(cx.pin_base.encode("utf-8"))
    try:
        base = cx.compute(bp)
    finally:
        bp.unlink(missing_ok=True)
    tick()
    P = {}
    for lab, ts in (("unique", uniq), ("usable", usable)):
        P[lab] = r = S.plant(ts, lab)
        tick()
        print(f"== replant {lab}: lines planted {len(ts)}")
        if "refused_file" in r:
            print(f"  pin_rows REFUSED the copy: {r['refused_file']}")
            continue
        fr = Counter(";".join(f) or "admitted" for f in r["first"].values())
        print("  round 1 pin_rows: " + ", ".join(f"{k} {v}" for k, v in sorted(fr.items(), key=lambda kv: (-kv[1], kv[0]))))
        print(f"  rounds to a fail-free copy {r['rounds']}; lines admitted in the final copy {len(r['admitted'])}; "
              f"existing rows whose fails moved {r['moved']}")
        freed, partly, other = S.effect(base, r["rows"])
        r["freed"] = freed
        print(f"  held rows freed (failing -> passing), measured: {len(freed)} rows {nb(sum(x['size'] for x in freed))} B")
        keep = [x for x in freed if any(k[0] != "va" for k in cx.held[x["va"]][1])]
        clean = [x for x in freed if x not in keep]
        print(f"    of those, no need left (every need a planted key): {len(clean)} rows "
              f"{nb(sum(x['size'] for x in clean))} B; still carrying a note or bucket need: {len(keep)} rows "
              f"{nb(sum(x['size'] for x in keep))} B")
        print(f"  rows whose blocking targets dropped but still failing: {len(partly)} rows "
              f"{nb(sum(x['size'] for x in partly))} B")
        print(f"  rows passing now that are not held rows: {other}")
        lab_keys = [K[t]["k"] for t in ts]
        lv, al, _wi = S.lever(lab_keys)
        la = {S.held[i][0]["va"] for i in lv["alone"]}
        fv = {x["va"] for x in freed}
        print(f"  vs lever alone ({al[0]} rows): both {len(la & fv)}; lever only {len(la - fv)}; replant only "
              f"{len(fv - la)}")
        for va in sorted(la - fv):
            b, a2 = base.get(va), r["rows"].get(va)
            why = "not a lane row" if a2 is None else cx.cand.fails(a2) or "passes"
            print(f"    lever-only {hx(va)}: {why}")
        for va in sorted(fv - la):
            nd = cx.held[va][1]
            print(f"    replant-only {hx(va)}: needs " + ", ".join(nl.key_str(k) for k in sorted(nd, key=nl.key_sort)))

    # conflicts
    print("== conflict keys")
    first = P["unique"].get("first", {})
    for t in conf:
        d = K[t]
        n = d["names"][0]
        print(f"  {hx(t)} {d['ty']} {mask(n)}: pin_rows (planted, round 1) {';'.join(first.get(t, [])) or 'admitted'}")
        for why, v, tab in d["conf"]:
            same = img.rbytes(v, len(d["c"]))
            print(f"    {why}: other VA {hx(v)} in {tab}; section {(img.rsec(v) or {}).get('name', 'none')}; "
                  f"same literal (retail bytes at it equal) {'yes' if same is not None and bytes(same) == d['c'] else 'no'}")
        for v in [t] + [v for _w, v, _t in d["conf"]]:
            refs = sorted({(r["va"], r["unit"]) for r in base.values() for s in r["sites"] if s["target"] == v})
            units = sorted({u for _va, u in refs})
            print(f"    VA {hx(v)} section {(img.rsec(v) or {}).get('name', 'none')}: referring lane rows {len(refs)} "
                  + "; ".join(f"{hx(rv)} {u}" for rv, u in refs) + f" (units {len(units)})")
        print(f"    proto publics of the name: {len(cx.x['byname'].get(n, ()))} at "
              + ", ".join(hx(p) for p in sorted(cx.x["byname"].get(n, ()))))
    tick()

    # risks over the usable set
    fread = set()  # float-read targets: any lane row's abs site read as float, and __real@ table entries
    forms = {}  # (row va, off) -> (form, mnemonic)
    for r in base.values():
        for s in r["sites"]:
            if s["kind"] != "abs":
                continue
            t = s["target"]
            if (img.rsec(t) or {}).get("name") != ".rdata":
                continue
            rb = img.rbytes(r["va"], r["size"])
            if rb is not None and nl.read_width(bytes(rb), s["off"]) in (4, 8):
                fread.add(t)
    for n, ents in S.tables.items():
        if n.startswith("__real@"):
            fread.update(va for va, *_ in ents)
    fread_s = sorted(fread)
    # proto data record extents
    import pdb_types
    rec_iv, rec_unk = [], 0
    rec_starts = set()
    for g in ("glob", "mod"):
        for pv, recs in cx.x["drecs"][g].items():
            rec_starts.add(pv)
            sz = set()
            try:
                for tis in recs.values():
                    for ti in tis:
                        sz |= set(pdb_types.tsize(ti))
            except (pdb_types.TypeSizeError, KeyError):
                rec_unk += 1
                continue
            if sz:
                rec_iv.append((pv, pv + max(sz)))
    rec_iv.sort()
    # non-literal non-exec proto publics and record starts by a 3-byte prefix
    pre = defaultdict(set)
    for n, pvs in cx.x["byname"].items():
        if n.startswith(("??_C@", "__real@")):
            continue
        for pv in pvs:
            if not img.pexec(pv):
                b = img.pbytes(pv, 3)
                if b:
                    pre[bytes(b)].add(("public", pv))
    for pv in rec_starts:
        b = img.pbytes(pv, 3)
        if b:
            pre[bytes(b)].add(("record", pv))
    risk = defaultdict(set)
    fc = Counter()
    for t in usable:
        d = K[t]
        n = d["names"][0]
        fl = d["ty"].startswith("float")
        w = len(d["c"])
        i = bisect.bisect_left(fread_s, t - NEAR)
        while i < len(fread_s) and fread_s[i] <= t + w - 1 + NEAR:
            if fread_s[i] != t and fl:
                risk["a1 adjacent float-read target"].add(t)
            i += 1
        sites = cx.sites_of(d["k"])
        nonlit = False
        for r, s in sites:
            f = forms.setdefault((r["va"], s["off"]), S.site_form(r["va"], r["size"], s["off"], t)
                                 if s["kind"] == "abs" else ("rel", None))
            fc[(d["ty"][:5], f[0])] += 1
            if f[0] == "indexed":
                risk["a2 indexed or based site"].add(t)
            lit_ok = f[0] == "float-read" if fl else f[0] in ("imm", "lea-abs")
            nonlit |= not lit_ok
        if nonlit:
            risk["b2 site not a literal operand"].add(t)
        j = bisect.bisect_right(S.sized, (t, float("inf"), "")) - 1
        while j >= 0 and S.sized[j][0] > t - 0x100000:
            a0, b0, _tab = S.sized[j]
            if a0 < t < b0:
                risk["a3 strictly inside a sized table entry"].add(t)
                break
            j -= 1
        for pt in cx.x["byname"].get(n, ()):
            q = bisect.bisect_right(rec_iv, (pt, float("inf"))) - 1
            while q >= 0 and rec_iv[q][0] > pt - 0x100000:
                if rec_iv[q][0] <= pt < rec_iv[q][1]:
                    risk["a4 proto public inside a proto data record" + (" (at its start)" if rec_iv[q][0] == pt
                                                                         else " (strictly inside)")].add(t)
                    break
                q -= 1
        for kind, pv in pre.get(d["c"][:3], ()):
            if pv in cx.x["byname"].get(n, ()):
                continue
            b = img.pbytes(pv, w)
            if b is not None and bytes(b) == d["c"]:
                risk[f"b1 same bytes as a proto {kind}"].add(t)
    tick()
    print(f"== risks over the usable set ({len(usable)} keys; float {sum(K[t]['ty'] != 'string' for t in usable)}, "
          f"string {sum(K[t]['ty'] == 'string' for t in usable)})")
    print(f"  inputs: float-read .rdata targets {len(fread)}; sized table entries {len(S.sized)}; proto data record "
          f"extents {len(rec_iv)} (type size unknown {rec_unk})")
    print("  site forms (held rows' sites of usable keys): " + ", ".join(f"{a} {b} {v}" for (a, b), v in sorted(fc.items())))
    for lab in sorted(risk):
        ts = risk[lab]
        print(f"  {lab}: {len(ts)} (float {sum(K[t]['ty'] != 'string' for t in ts)}, string "
              f"{sum(K[t]['ty'] == 'string' for t in ts)})")
    ra = set().union(*(v for k, v in risk.items() if k.startswith("a")))
    rb_ = set().union(*(v for k, v in risk.items() if k.startswith("b")))
    print(f"  (a) float-in-a-table, any check: {len(ra)}; (b) named-const-array, any check: {len(rb_)}; either "
          f"{len(ra | rb_)}")
    for lab in sorted(risk):
        if len(risk[lab]) <= 12:
            print(f"    {lab}: " + ", ".join(hx(t) for t in sorted(risk[lab])))

    # none and other keys
    print("== keys with no public, and other")
    for t, d in sorted(K.items()):
        if d["state"] not in ("none", "other"):
            continue
        sites = cx.sites_of(d["k"])
        fs = Counter(S.site_form(r["va"], r["size"], s["off"], t)[0] if s["kind"] == "abs" else "rel" for r, s in sites)
        rows = len({r["va"] for r, _s in sites})
        ex = f"{d['ty']} {d['state']}: section {(img.rsec(t) or {}).get('name', 'none')}; rows {rows}; site forms " \
             + "/".join(f"{a} {v}" for a, v in sorted(fs.items()))
        if d["ty"] == "float4":
            v = struct.unpack("<I", d["c"])[0]
            nm = f"__real@{v:08x}"
            ex += (f"; __real@<8 hex> form computable from the content: in proto publics "
                   f"{'yes' if nm in cx.x['byname'] else 'no'}, in a symbols table {'yes' if nm in S.tables else 'no'}")
        if d["state"] == "other":
            b = img.rbytes(t, 16) or b""
            pr = next((i for i, c in enumerate(b) if not (0x20 <= c < 0x7F)), len(b))
            ws = Counter()
            for r, s in sites:
                rb = img.rbytes(r["va"], r["size"])
                ws[nl.read_width(bytes(rb), s["off"]) if rb is not None and s["kind"] == "abs" else None] += 1
            dw = struct.unpack("<I", bytes(b[:4]))[0] if len(b) >= 4 else None
            ex += (f"; align {t % 16 if t % 16 else 16}; printable prefix {pr}; float read widths at sites "
                   + "/".join(f"{k} {v}" for k, v in ws.items()) + f"; first dword is a VA in "
                   f"{(img.rsec(dw) or {}).get('name', 'no section') if dw else 'no section'}; inside a sized table "
                   f"entry {'yes' if any(a0 < t < b0 for a0, b0, _x in S.sized) else 'no'}")
        print(f"  {hx(t)} {ex}")
    tick()

    # C2, C3, C6
    print("== C2 / C3 / C6 on the keys with a record")
    import pdb_info
    import vv_inputs
    dr = cx.x["drecs"]
    pdb = pdb_info.parse_pdb(vv_inputs.input_path("prototype_dir", "default.pdb", vv_inputs.load_config()).read_bytes())
    at, ix = defaultdict(set), defaultdict(set)
    for m in pdb["modules"]:
        for p in m["procs"]:
            if 1 <= p["seg"] <= len(img.psecs):
                v = img.base + img.psecs[p["seg"] - 1]["va"] + p["off"]
                at[v].add(p["name"])
                ix[p["name"]].add(v)
    meas = {"no-public/data-name": (lambda pt: set(dr["glob"].get(pt, {})) | set(dr["mod"].get(pt, {})),
                                    cx.drec_index()),
            "no-public/static-func": (lambda pt: at.get(pt, set()) if pt in cx.x["procs"] else set(), ix)}
    for sub, (recs_at, rix) in meas.items():
        cls = defaultdict(list)
        for k in cx.subs[sub]:
            pts = cx.ptargets(k)
            recs = sorted({r for pt in pts for r in recs_at(pt)})
            c = ("none" if not recs else "several" if len(recs) > 1 or len(pts) > 1
                 else "unique" if len(rix[recs[0]]) == 1 else "shared")
            cls[c].append(k)
        print(f"  {sub} ({len(cx.subs[sub])} keys): " + ", ".join(f"{c} {len(v)}" for c, v in sorted(cls.items())))
        rec = cls["unique"] + cls["shared"] + cls["several"]
        for lab, ks in (("with a record", rec), ("unique", cls["unique"]), ("shared", cls["shared"]),
                        ("several", cls["several"]), ("all keys", cx.subs[sub])):
            if not ks:
                continue
            _lv, al, wi = S.lever(ks)
            print(f"    {lab} ({len(ks)} keys): alone {al[0]} rows {nb(al[1])} B; with co {wi[0]} rows {nb(wi[1])} B")
    ks6 = cx.subs["no-public/lib-data"]
    _lv, al, wi = S.lever(ks6)
    print(f"  no-public/lib-data ({len(ks6)} keys, no record at any): alone {al[0]} rows {nb(al[1])} B; with co "
          f"{wi[0]} rows {nb(wi[1])} B")
    for k in ks6:
        lv1, a1, w1 = S.lever([k])
        print(f"    {hx(k[1])}: carriers {len(lv1['carry'])}; alone {a1[0]} rows {nb(a1[1])} B; with co {w1[0]} rows")
    tick()

    # floor input
    import match_one
    led, led_sym = defaultdict(list), defaultdict(list)
    for r in match_one.load_ledger():
        led[str(r.get("va"))].append(r)
        led_sym[r.get("symbol")].append(r)
    freed = P["usable"].get("freed", [])
    cnt = Counter()
    print(f"== floor input: rows the usable set frees alone (replant, {len(freed)})")
    for r in sorted(freed, key=lambda r: r["va"]):
        rs = led.get(hx(r["va"]), []) + [x for x in led_sym.get(r["symbol"], []) if str(x.get("va")) != hx(r["va"])]
        best = ("byte-equal" if any(x.get("bytes") == "match" for x in rs) else
                "objdiff 100" if any(str(x.get("objdiff")) == "100.0" for x in rs) else
                f"attempted (best objdiff {max((float(x['objdiff']) for x in rs if x.get('objdiff') not in (None, 'None')), default=0):g})"
                if rs else "never attempted")
        cnt[best.split(" (")[0]] += 1
        print(f"  {hx(r['va'])} {mask(r['symbol'])} size {r['size']}: {best}; attempts {len(rs)}")
    print("  " + ", ".join(f"{k} {v}" for k, v in sorted(cnt.items())))
    tick()
    try:
        cx.scr.rmdir()
    except OSError:
        pass
    print("literals: done")
    return 0


if __name__ == "__main__":
    sys.exit(main())
