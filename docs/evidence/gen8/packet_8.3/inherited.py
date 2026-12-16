"""8.3 T2.c4 evidence (read-only; nothing applied, R1145): the re-cut's inherited pins for the 8.3 ruling packet.

Items (verdict lines `V<item>.<n> ...`, checked against inherited.md's verdict block):
  1. ??0ActivatorMain 0x00107F5C (symbols_pin site-corr): every existing promote route dry (name_sites --promote-corr,
     --promote-class, --promote-data, --near, run in-process on a scratch pin copy with name_sites' outputs redirected
     to scratch, so derived/ is not written) and each func tag retagged on a scratch copy through pin_rows replant;
     then the proposed hand line (scratch pin_hand + compiler_pin copies) replanted.
  2. ??_7ActivatorMain@@6B@ 0x001EF888 (in no pin file): a site-corr row planted on a scratch copy, then name_sites
     --promote-class dry (its printed reason counts, delta against the same copy without the row) and the class V
     retag replanted directly; before and after item 1's line (the storer dependency).
  3. Alias order (C0199) on a scratch copy: ??_GActivatorMain last at 0x00107FBF, ??_GDigitalClockHud last at
     0x000841A6; items 1-3 replanted together (pin_rows rows, rows moved) and candidates.compute (SYMS_PIN at the
     copy, C0511) for rows 0x00107F5C, 0x00107F98, 0x00107FBF, 0x000841A6, base vs scenario.
  4. The 7 IV_UNCOMPUTABLE lines: each base table's retail VA from its storer's vptr store, the class V verdict of a
     planted site-corr row, then D140 (iv) (State.hand_iv) per line and per cited pair with the pins on the copy and
     IV_UNCOMPUTABLE emptied (the gate's view without the waiver).
  5. AsyncFileHandler ReadAsync/WriteAsync arity facts: retail `ret` operands, the held callers' pushes and vtable slot,
     the PDB decorated names' argument bytes, the prototype bodies' `ret`, the FileHandler base slot's bodies.
Usage: inherited.py [--repo DIR]. Scratch: .run/8.3/t2/c4/ under the repo (created, its copies deleted at exit).
Exit 0 when the printed verdict lines equal inherited.md's `verdicts` block; 1 when they differ; 2 on a refusal.
Output: names, VAs, counts only (D46); no string-literal names are printed.
"""
import argparse
import copy
import io
import json
import re
import shutil
import struct
import sys
from contextlib import redirect_stdout
from pathlib import Path

HERE = Path(__file__).resolve().parent
CT = "??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z"
CF = "?creationFunc@ActivatorMain@@CAPAVSwampScript@@PAVSwampSceneNode@@@Z"
VT_A = "??_7ActivatorMain@@6B@"
PP = "proto-pdb-public+"
HAND_TAG = PP + "retail-disasm"
HEAD = "### Hand pins (8.3 T2)"
# base table classes of the 7 lines -> (storer name, storer retail VA)
STORERS = {"ActivatorMain": (CT, 0x00107F5C), "SwampSceneNode": ("??0SwampSceneNode@@QAE@H@Z", 0x000B4376),
           "BasicDoorMain": ("??0BasicDoorMain@@QAE@PAVSwampSceneNode@@@Z", 0x00107C33),
           "ZipFileHandler": ("??0ZipFileHandler@@QAE@PAX@Z", 0x00037090)}
ROWS3 = (0x00107F5C, 0x00107F98, 0x00107FBF, 0x000841A6)
OUT = []


def hx(v):
    return f"0x{v:08X}" if v is not None else "-"


def V(tag, text):
    line = f"V{tag} {text}"
    OUT.append(line)
    print(line, flush=True)


def find_repo(arg):
    if arg:
        return Path(arg).resolve()
    for p in HERE.parents:
        if (p / "CLAUDE.md").is_file() and (p / "tools" / "pin_rows.py").is_file():
            return p
    raise SystemExit("repo not found: pass --repo <repo root>")


class Ctx:
    def __init__(self, repo):
        sys.path.insert(0, str(repo / "tools"))
        import candidates
        import name_sites
        import pin_rows
        self.repo, self.pr, self.ns, self.cand = repo, pin_rows, name_sites, candidates
        if candidates.ARGS is None:
            candidates.ARGS = argparse.Namespace(config=None)
        self.scr = repo / ".run" / "8.3" / "t2" / "c4"
        self.scr.mkdir(parents=True, exist_ok=True)
        self.nsout = self.scr / "ns_out"
        self.nsout.mkdir(exist_ok=True)
        # name_sites' outputs to scratch: derived/name_sites/ is never written by this script
        name_sites.OUT, name_sites.CORR, name_sites.CORR_TMP = self.nsout, self.nsout / "corr.jsonl", self.scr / "corr_tmp"
        self.st = pin_rows.state()
        self.pin_text = pin_rows.PIN.read_bytes().decode("utf-8")
        self.hand_text = pin_rows.HAND.read_bytes().decode("utf-8")
        self.evid_text = self.st.evid
        self.made = []

    # -- scratch copies
    def write(self, name, text):
        p = self.scr / name
        p.write_bytes(text.encode("utf-8"))
        self.made.append(p)
        return p

    def base_state(self, hand_add=(), evid_add=()):
        """A State copy whose hand table and evidence doc are the real ones plus the proposed lines."""
        b = copy.copy(self.st)
        if hand_add:
            ht = self.hand_text if self.hand_text.endswith("\n") else self.hand_text + "\n"
            b.hand_path = self.write("pin_hand_scr.txt", ht + "".join(x + "\n" for x in hand_add))
        if evid_add:
            b.evid = self.evid_text.rstrip("\n") + "\n" + "".join(x + "\n" for x in evid_add)
        return b

    def replant(self, lines, b=None, label="scn"):
        p = self.write(f"pin_{label}.txt", "\n".join(lines))
        return (b or self.st).replant(p), p

    @staticmethod
    def row(s, va, n):
        return [r for r in s.rows if r.get("va") == va and r.get("name") == n]

    def moved(self, s, skip):
        """Rows of the real file whose fails differ in s (lines in skip excluded; same line numbers assumed)."""
        by = {r["line"]: r for r in s.rows}
        return sum(1 for r in self.st.rows if r["line"] not in skip and (r["line"] not in by or r["fails"] != by[r["line"]]["fails"]))

    def ns_run(self, flags, pin, b=None):
        """name_sites main in-process over pin (a scratch copy), pin_rows.state() -> b while it runs."""
        old = self.pr.state
        if b is not None:
            self.pr.state = lambda cfg=None: b
        buf = io.StringIO()
        try:
            with redirect_stdout(buf):
                rc = self.ns.main(flags + ["--pins", str(pin)])
        finally:
            self.pr.state = old
        return rc, buf.getvalue()

    def cand_rows(self, pin):
        old = self.cand.SYMS_PIN
        self.cand.SYMS_PIN = pin
        try:
            res = self.cand.compute()
        finally:
            self.cand.SYMS_PIN = old
        return {r["va"]: r for r in res["out"] + res["near"] + res["amb"] if not r.get("done")}

    def cstate(self, rows, va):
        r = rows.get(va)
        if r is None:
            return "not a lane row"
        fl = self.cand.fails(r)
        return ("pass" if r["pass"] else "held") + (f" ({fl})" if fl else "")

    def u32(self, va):
        b = self.st.img.rbytes(va, 4)
        return struct.unpack("<I", b)[0] if b else None


def reasons(out):
    return {ln.strip() for ln in out.splitlines() if ln.strip().startswith("reason ")}


def counts_line(out):
    return next((ln.strip() for ln in out.splitlines() if ln.startswith("name_sites --promote-class")), "")


def delta(a, b):
    """Reason lines of b not in a (the planted row's own reason, as the tool printed its count line)."""
    return sorted(reasons(b) - reasons(a))


# ---------------------------------------------------------------- item 1
def item1(cx):
    st, lines = cx.st, cx.pin_text.split("\n")
    i = next(k for k, ln in enumerate(lines) if ln.startswith("0x00107F5C func ") and CT in ln)
    V("1.0", f"row symbols_pin.txt:{i + 1} 0x00107F5C {CT} status {lines[i].split()[-1]}")
    pin = cx.write("pin_base.txt", cx.pin_text)
    for flags in (["--promote-corr"], ["--promote-class"], ["--promote-data"], ["--near"]):
        rc, out = cx.ns_run(flags, pin)
        hits = []
        for f in sorted(cx.nsout.iterdir()):
            if f.suffix == ".jsonl":
                for ln in f.read_text(encoding="utf-8").splitlines():
                    if ln.strip():
                        e = json.loads(ln)
                        if e.get("va") == "0x00107F5C":
                            hits.append((f.name, e))
        if flags == ["--promote-corr"]:
            e = next(e for n, e in hits if n == "corr.jsonl")
            for ln in (cx.nsout / "corr.jsonl").read_text(encoding="utf-8").splitlines():
                bd = json.loads(ln) if '"0x00107C33"' in ln else None
                if bd:
                    V("1.1b", f"name_sites --promote-corr, same run, ??0BasicDoorMain 0x00107C33 (item 4's storer): route "
                              f"{bd['route']} verdict {bd['verdict']} reason {bd['reason']}")
            V("1.1", f"name_sites --promote-corr (rc {rc}): route {e['route']} verdict {e['verdict']} reason {e['reason']}")
        elif flags == ["--near"]:
            e = next(e for n, e in hits if n == "near.jsonl")
            written = "0x00107F5C" in (cx.nsout / "near_pins.txt").read_text(encoding="utf-8")
            V("1.4", f"name_sites --near (rc {rc}): reason {e['reason']} (sim {e['sim']}, agree {e['agree']}); "
                     f"near_pins line written: {'yes' if written else 'no'} (only new/upgrade lines are written; a "
                     f"sized site-corr line is `already`)")
        else:
            n_c = counts_line(out) if flags == ["--promote-class"] else next(
                (ln.strip() for ln in out.splitlines() if ln.startswith("name_sites --promote-data")), "")
            V("1.2" if flags == ["--promote-class"] else "1.3",
              f"name_sites {flags[0]} (rc {rc}): no candidate entry for 0x00107F5C (the route takes data rows only; "
              f"{n_c.split(': ', 1)[1] if ': ' in n_c else n_c})")
        for f in cx.nsout.iterdir():
            f.unlink()
    # every func tag on the same line, replanted
    for tag in ("site-corr+callee-bytes disasm-verified", "proto-neighbour+retail-bytes disasm-verified",
                "anchor-window+caller-xref near-corr", "retail-xref disasm-verified", "retail-disasm disasm-verified"):
        ls = list(lines)
        ls[i] = f"0x00107F5C func 0x3C {CT} {PP}{tag}"
        s, _p = cx.replant(ls)
        r = cx.row(s, 0x00107F5C, CT)[0]
        V("1.5", f"retag +{tag.split()[0]} -> {';'.join(r['fails']) or 'passes'}")
    # facts for the hand line
    p = sorted(st.byname[CT])[0]
    pcf = sorted(st.byname[CF])[0]
    lcf = st.procs[pcf]
    mp = st.img.match(pcf, 0x00107F98, lcf)
    pb, rb = st.img.pbytes(pcf, lcf), st.img.rbytes(0x00107F98, lcf)
    xr = [(o, cx.pr.target(pb, pcf, o, k), cx.pr.target(rb, 0x00107F98, o, k)) for o, _w, k in (mp or []) if k == "rel"]
    site = [(o, pd, rd) for o, pd, rd in xr if pd == p]
    cfrow = cx.row(st, 0x00107F98, CF)
    pst = [x for x in st.vstores(st.img.pbytes(p, st.procs[p]), p)]
    rst = [x for x in st.vstores(st.img.rbytes(0x00107F5C, 0x3C), 0x00107F5C)]
    V("1.6", f"facts: proto {CT} {hx(p)} ({len(st.pubs[p])} public, proc length {st.procs[p]}; retail size 60; "
             f"callee bytes {st.callee(p, 0x00107F5C, st.procs[p]) or 'equal'}); caller {CF} 0x00107F98 "
             f"{cfrow[0]['status']} {'fail-free' if not cfrow[0]['fails'] else 'failing'}, masked-equal to proto "
             f"{hx(pcf)} ({'yes' if mp is not None else 'no'}), rel32 at "
             + ", ".join(f"+0x{o:X} proto {hx(pd)} retail {hx(rd)}" for o, pd, rd in site)
             + f"; pin_rows site index entries for retail 0x00107F5C: {len(st.by_rd.get(0x00107F5C, {}))} (built from "
             f"symbols.txt functions only)")
    V("1.7", f"facts: vptr stores proto {', '.join(f'+0x{x[0]:X} {hx(x[1])}' for x in pst)} "
             f"({'/'.join(sorted(st.pubs.get(pst[0][1], ())))}), retail {', '.join(f'+0x{x[0]:X} {hx(x[1])}' for x in rst)}")
    return i, p, pcf, site, rst


def ctor_bullet(p, pcf, site):
    o, pd, rd = site[0]
    return (f"- `{CT}` 0x00107F5C (size 0x3C, as its site-corr row; D140 not involved): caller-xref from "
            f"`{CF}` 0x00107F98 (disasm-verified, fail-free row), masked-equal to proto {hx(pcf)}, whose rel32 at "
            f"+0x{o:X} reaches proto {hx(pd)} (1 public, this name) and retail {hx(rd)}; vptr store at +0x12 in both, "
            f"proto {VT_A} 0x005D8468, retail 0x001EF888; slot counts proto 28 = retail 28; body differs (proto proc "
            f"length 53, retail 60: pin_rows route-func:callee-bytes-differ); pin_rows' site index omits the caller "
            f"(a pin row, not a symbols.txt function), so route-near:no-agreeing-site.")


def vt_bullet(cls, va, storer, sva, off, pvt, slots):
    return (f"- `??_7{cls}@@6B@` {hx(va)}: vptr store by `{storer}` {hx(sva)} at +0x{off:X} (the proto storer's "
            f"store at the same offset writes proto ??_7{cls}@@6B@ {hx(pvt)}); slot counts proto {slots} = retail "
            f"{slots}; no other name at the VA.")


# ---------------------------------------------------------------- items 2-4 helpers
def vt_facts(cx, cls):
    st = cx.st
    sname, sva = STORERS[cls]
    ln = 0x3C if sva == 0x00107F5C else next((r["size"] for r in st.by_row_name.get(sname, ()) if r.get("va") == sva and r.get("size")), None) \
        or st.sy_size.get((sva, sname))
    rs = st.vstores(st.img.rbytes(sva, ln), sva)
    n7 = f"??_7{cls}@@6B@"
    pvt = sorted(st.byname[n7])[0]
    ps = sorted(st.byname[sname])[0]
    pss = [x for x in st.vstores(st.img.pbytes(ps, st.procs[ps]), ps) if x[1] == pvt]
    rx = next(x for x in rs if pss and x[0] == pss[0][0])
    va = rx[1]
    return {"cls": cls, "n7": n7, "va": va, "off": rx[0], "storer": sname, "sva": sva, "pvt": pvt,
            "slots": len(st.vt_slots(pvt, va)), "rslots": st.rt_slots(va),
            "names": sorted(set(st.sy_va.get(va, ())) | {r["name"] for r in st.by_row_va.get(va, ())})}


def plant_vt(lines, f, tag):
    return lines + [f"0x{f['va']:08X} data - {f['n7']} {PP}{tag}"]


def class_v(cx, label, lines, f, b=None):
    """Planted site-corr row through --promote-class (count delta) and the vptr retag replanted directly."""
    p0 = cx.write(f"pin_{label}_0.txt", "\n".join(lines))
    _rc0, o0 = cx.ns_run(["--promote-class"], p0, b)
    l1 = plant_vt(lines, f, "site-corr site-corr")
    p1 = cx.write(f"pin_{label}_1.txt", "\n".join(l1))
    rc1, o1 = cx.ns_run(["--promote-class"], p1, b)
    d = delta(o0, o1)
    s, _p = cx.replant(plant_vt(lines, f, "site-corr+vptr-store corr-verified"), b, label)
    r = cx.row(s, f["va"], f["n7"])[0]
    fl = vt_flips(cx, lines, plant_vt(lines, f, "site-corr+vptr-store corr-verified"), b, label, (f["va"], f["n7"]))
    return (f"--promote-class (rc {rc1}) count line without the row `{counts_line(o0)}`, with it `{counts_line(o1)}`, "
            f"reason lines only in the second {' / '.join('`' + x + '`' for x in d) if d else 'none'}; direct "
            f"+site-corr+vptr-store replant -> {';'.join(r['fails']) or 'passes'}; other class V candidates whose "
            f"verdict the new row changes: {len(fl)}" + (f" ({'; '.join(fl)})" if fl else "")), (not r["fails"])


def vt_flips(cx, la, lb, b, label, skip):
    """Every site-corr ??_7 data row retagged to class V in la and in lb (as --promote-class does), replanted; the
    candidates other than skip whose fails differ -> ['0x<VA> name: before -> after']."""
    def retag(ls):
        out = []
        for ln in ls:
            f = ln.split()
            if (len(f) == 6 and f[1] == "data" and f[3].startswith("??_7") and f[4] == PP + "site-corr"
                    and f[5] == "site-corr"):
                ln = " ".join(f[:4] + [PP + "site-corr+vptr-store", "corr-verified"])
            out.append(ln)
        return out
    res = []
    for ls, t in ((la, "a"), (lb, "b")):
        s, _p = cx.replant(retag(ls), b, f"{label}_f{t}")
        res.append({(r.get("va"), r.get("name")): r["fails"] for r in s.rows if r.get("status") == "corr-verified"
                    and (r.get("tag") or "").endswith("+vptr-store")})
    return [f"{hx(k[0])} {k[1]}: {';'.join(res[0][k]) or 'passes'} -> {';'.join(res[1][k]) or 'passes'}"
            for k in sorted(res[0], key=lambda k: (k[0] or 0, k[1])) if k != skip and k in res[1] and res[0][k] != res[1][k]]


def iv_lines(cx, s):
    """D140 (iv) for the 7 listed lines in state s, IV_UNCOMPUTABLE emptied -> [(key, line verdict, pairs, row fails)]."""
    pr = cx.pr
    ev = s.evid.splitlines()
    s.iv_acc = s.hand_iv_acc()
    out = []
    for key in pr.IV_UNCOMPUTABLE:
        va, n = key
        _ecls, ln, ln2 = s.hand_ptr[key]
        bul = s.ev_bullet(ev, ln)
        if ln2 != ln:
            bul = "\n".join(dict.fromkeys(s.ev_bullet(ev, k) for k in range(ln, ln2 + 1)))
        line = s.hand_iv(va, n, bul)
        pairs = [(m.group(1), m.group(3), s.hand_iv(va, n, m.group(0))) for m in pr.HAND_IV_CITE.finditer(bul)]
        rf = [x for r in cx.row(s, va, n) for x in r["fails"]]
        out.append((key, line, pairs, rf))
    return out


def fmt_iv(key, line, pairs, rf):
    agg = {}
    for y, k, (v, why) in pairs:
        agg.setdefault(f"{v}{':' + why if why else ''}", []).append(f"{y} slot {k}")
    return (f"{hx(key[0])} {key[1]}: line {line[0]}{':' + line[1] if line[1] else ''}; pairs "
            + "; ".join(f"{k} x{len(v)} ({', '.join(v[:3])}{' +' + str(len(v) - 3) if len(v) > 3 else ''})" for k, v in agg.items())
            + f"; row fails without the waiver: {';'.join(rf) or 'none'}")


# ---------------------------------------------------------------- item 5
def args_bytes(n):
    """Stack argument bytes of a __thiscall member `?M@C@@UAEX<args>@Z` for the argument codes these names use
    (I unsigned, H int, PAX/PBX pointer, digit back-reference to a pointer) -> (count, bytes); refuses others."""
    m = re.fullmatch(r"\?\w+@\w+@@UAEX(.+)@Z", n)
    if not m:
        raise SystemExit(f"REFUSED args_bytes: {n}")
    a, k = m.group(1), 0
    i = 0
    while i < len(a):
        if a[i] in "IH":
            i += 1
        elif a[i] == "P" and a[i + 1] in "AB" and a[i + 2] == "X":
            i += 3
        elif a[i].isdigit():
            i += 1
        else:
            raise SystemExit(f"REFUSED args_bytes: {n} at {a[i:]}")
        k += 1
    return k, 4 * k


def dis(buf, va, stop_ret=True, cap=64):
    from iced_x86 import Decoder, Mnemonic
    out = []
    for ins in Decoder(32, buf, ip=va):
        out.append(ins)
        if stop_ret and ins.mnemonic == Mnemonic.RET or len(out) >= cap:
            break
    return out


def ret_of(buf, va):
    from iced_x86 import Mnemonic
    ins = dis(buf, va)
    r = [x for x in ins if x.mnemonic == Mnemonic.RET]
    return (r[0].immediate16 if r[0].op_count else 0, r[0].ip) if r else (None, None)


def item5(cx):
    from iced_x86 import Mnemonic, OpKind
    st = cx.st
    for va, rn, base in ((0x00037213, "?ReadAsync@AsyncFileHandler@@UAEXIPAXI0@Z", "?ReadAsync@FileHandler@@UAEXIPAXI0@Z"),
                         (0x00037237, "?WriteAsync@AsyncFileHandler@@UAEXIPBXIPAX@Z", "?WriteAsync@FileHandler@@UAEXIPBXIPAX@Z")):
        ret, rip = ret_of(st.img.rbytes(va, 0x40), va)
        pv = sorted(st.byname[rn])
        pret, _ = ret_of(st.img.pbytes(pv[0], st.procs[pv[0]]), pv[0])
        k, nb = args_bytes(rn)
        kb, nbb = args_bytes(base)
        names = sorted(set(st.sy_va.get(va, ())) | {r["name"] for r in st.by_row_va.get(va, ())})
        V("5.1", f"{hx(va)} retail ret {ret} (at {hx(rip)}); no table name ({len(names)}); PDB {rn} at proto {hx(pv[0])} "
                 f"({len(st.pubs[pv[0]])} public, proc length {st.procs[pv[0]]}): {k} args = {nb} bytes, proto ret {pret}")
        bp = sorted(st.byname[base])[0]
        bret, _ = ret_of(st.img.pbytes(bp, st.procs[bp]), bp)
        V("5.2", f"base {base}: {kb} args = {nbb} bytes; proto body {hx(bp)} ({len(st.pubs[bp])} publics, proc length "
                 f"{st.procs[bp]}) ret {bret}")
    # vtable slots: the derived and base tables
    for n7 in ("??_7AsyncFileHandler@@6B@", "??_7FileHandler@@6B@"):
        pvt = sorted(st.byname[n7])[0]
        tva = sorted(cx.st.hand_iv_acc()[n7])[0]
        sl = st.vt_slots(pvt, tva)
        for k in (11, 12):
            rd = cx.u32(tva + 4 * k)
            rret, _ = ret_of(st.img.rbytes(rd, 0x40), rd)
            pubs = sorted(st.pubs.get(sl[k][0], ()))
            tn = sorted(set(st.sy_va.get(rd, ())) | {r["name"] for r in st.by_row_va.get(rd, ())})
            V("5.3", f"{n7} {hx(tva)} slot {k} (+0x{4 * k:X}): retail {hx(rd)} ret {rret}, {len(tn)} table name(s); "
                     f"proto slot {hx(sl[k][0])} {len(pubs)} public(s)"
                     + (f" incl. {', '.join(p for p in pubs if 'Async' in p)}" if any('Async' in p for p in pubs) else ""))
    # held callers: pushes before the call and the call's slot
    for cva in (0x000371D5, 0x000371F4):
        ins = dis(st.img.rbytes(cva, 0x40), cva)
        ci = next(j for j, x in enumerate(ins) if x.mnemonic == Mnemonic.CALL)
        pushes_before = sum(1 for x in ins[:ci] if x.mnemonic == Mnemonic.PUSH)
        call = ins[ci]
        slot = call.memory_displacement // 4 if call.op0_kind == OpKind.MEMORY else None
        ret, _ = ret_of(st.img.rbytes(cva, 0x40), cva)
        nm = [r["name"] for r in st.by_row_va.get(cva, ())]
        pops_after = sum(1 for x in ins[ci + 1:] if x.mnemonic == Mnemonic.POP)
        V("5.4", f"caller {hx(cva)} {nm[0] if nm else '-'}: {pushes_before} pushes before its call, {pops_after} pops "
                 f"after it (saved registers), so {pushes_before - pops_after} argument pushes; indirect call through "
                 f"vtable slot {slot} (+0x{4 * slot:X}); caller ret {ret}")
    notes = (cx.repo / "config" / "pool_notes.toml").read_text(encoding="utf-8").splitlines()
    cite = [ln for ln in notes if re.search(r"0x0*37213|0x0*37237|00037213|00037237|0x37213|0x37237", ln)]
    wall = [ln.split(" = ")[0].strip('"') for ln in cite if '"wall-thinker"' in ln]
    other = [ln.split(" = ")[0].strip('"') for ln in cite if '"wall-thinker"' not in ln]
    bk = {}
    for ln in cite:
        if '"wall-thinker"' not in ln:
            m = re.search(r'= \["([^"]+)"', ln)
            bk[m.group(1) if m else "?"] = bk.get(m.group(1) if m else "?", 0) + 1
    V("5.5", f"pool_notes rows citing 0x00037213/0x00037237: {len(cite)}; wall-thinker (the arity wall): "
             f"{', '.join(wall)}; others {len(other)} (buckets {', '.join(f'{k} {v}' for k, v in sorted(bk.items()))}), "
             f"e.g. {', '.join(other[:3])}")


# ---------------------------------------------------------------- main
def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--repo")
    a = ap.parse_args()
    repo = find_repo(a.repo)
    cx = Ctx(repo)
    try:
        return run(cx)
    finally:
        for p in cx.made:
            p.unlink(missing_ok=True)
        for d in (cx.nsout, cx.scr / "corr_tmp"):
            if d.is_dir():
                for f in d.iterdir():
                    f.unlink()
                d.rmdir()


def run(cx):
    st = cx.st
    print("PROGRESS: items 0/5", flush=True)
    i, p, pcf, site, rst = item1(cx)
    lines = cx.pin_text.split("\n")
    # proposed ctor hand line: pin_hand + compiler_pin bullet (appended heading at the end of compiler_pin.md)
    ev0 = cx.evid_text.rstrip("\n").split("\n")
    L0 = len(ev0)
    intro = (f"Hand lines for 8.3 (T2 packet, proposed: the re-cut's inherited pins). Addresses, names and counts only, "
             f"no bytes (D46).")
    ctor_b = ctor_bullet(p, pcf, site)
    ctor_ln = L0 + 4  # blank, heading, intro, bullet
    ctor_row = f"0x00107F5C func 0x3C {CT} {HAND_TAG} disasm-verified"
    ctor_hand = f"0x00107F5C\t{CT}\tfunc\t{HAND_TAG}\tevidence-found\tcompiler_pin.md:{ctor_ln} {HEAD}"
    V("1.8", f"proposed symbols_pin line {i + 1} (retag in place): {ctor_row}")
    V("1.9", f"proposed pin_hand line: {ctor_hand.replace(chr(9), ' <TAB> ')}")
    evid_add = ["", HEAD, intro, ctor_b]
    b1 = cx.base_state([ctor_hand], evid_add)
    l1 = list(lines)
    l1[i] = ctor_row
    s1, _p = cx.replant(l1, b1, "s1")
    r = cx.row(s1, 0x00107F5C, CT)[0]
    V("1.10", f"replant ctor hand line: {r['status']} {';'.join(r['fails']) or 'passes'}; other rows moved {cx.moved(s1, {i + 1})}")
    print("PROGRESS: items 1/5", flush=True)

    # ---- item 2
    fa = vt_facts(cx, "ActivatorMain")
    V("2.0", f"{VT_A} {hx(fa['va'])}: stored by {CT} {hx(fa['sva'])} at +0x{fa['off']:X}; proto {hx(fa['pvt'])}; slots "
             f"proto {fa['slots']} retail {fa['rslots']}; names at the VA {len(fa['names'])}")
    msg, ok0 = class_v(cx, "c2a", lines, fa)
    V("2.1", f"class V before item 1 (ctor site-corr): {msg}")
    msg, ok1 = class_v(cx, "c2b", l1, fa, b1)
    V("2.2", f"class V after item 1 (ctor hand line): {msg}")
    vt_row_v = f"0x001EF888 data - {VT_A} {PP}site-corr+vptr-store corr-verified"
    vt_hand_b = vt_bullet("ActivatorMain", fa["va"], CT, fa["sva"], fa["off"], fa["pvt"], fa["slots"])
    vt_row_h = f"0x001EF888 data - {VT_A} {HAND_TAG} disasm-verified"
    vt_hand = f"0x001EF888\t{VT_A}\tdata\t{HAND_TAG}\tevidence-found\tcompiler_pin.md:{ctor_ln + 1} {HEAD}"
    if ok1:
        V("2.3", f"proposed symbols_pin line (new row, route class V; no hand line): {vt_row_v}")
        vt_lines, hand_add, ev_add = [vt_row_v], [ctor_hand], evid_add
    else:
        V("2.3", f"proposed symbols_pin line (new row, hand): {vt_row_h}; pin_hand: {vt_hand.replace(chr(9), ' <TAB> ')}")
        vt_lines, hand_add, ev_add = [vt_row_h], [ctor_hand, vt_hand], evid_add + [vt_hand_b]
    print("PROGRESS: items 2/5", flush=True)

    # ---- item 3: reorder + replant together
    l3 = list(l1)
    ja = next(k for k, ln in enumerate(l3) if ln.startswith("0x00107FBF func ") and "??_GActivatorMain@@" in ln)
    jc = next(k for k, ln in enumerate(l3) if ln.startswith("0x00107FBF func ") and "??_GCrossBowMain@@" in ln)
    jd = next(k for k, ln in enumerate(l3) if ln.startswith("0x000841A6 func ") and "??_GDigitalClockHud@@" in ln)
    je = next(k for k, ln in enumerate(l3) if ln.startswith("0x000841A6 func ") and "??_EDigitalClockHud@@" in ln)
    V("3.0", f"real order: ??_GActivatorMain :{ja + 1} before ??_GCrossBowMain :{jc + 1}; ??_GDigitalClockHud :{jd + 1} "
             f"before ??_EDigitalClockHud :{je + 1}")
    l3[ja], l3[jc] = l3[jc], l3[ja]  # swap: ??_GActivatorMain to :jc+1
    dg = l3.pop(jd)
    l3.insert(je, dg)  # after the pop, index je is the line after ??_E (je > jd)
    l3 += ["# 8.3 T2 (proposed): the re-cut's inherited pins"] + vt_lines

    def last(ls, va):
        return [ln.split()[3] for ln in ls if ln.startswith(f"0x{va:08X} func ")][-1]
    V("3.1", f"scratch order: last name at 0x00107FBF {last(l3, 0x00107FBF)}, at 0x000841A6 {last(l3, 0x000841A6)} "
             f"(ApplySymbols: the last line at a VA names the cut symbol, C0199/C0130)")
    b3 = cx.base_state(hand_add, ev_add)
    s3, p3 = cx.replant(l3, b3, "s3")
    for va, n in ((0x00107F5C, CT), (0x001EF888, VT_A), (0x00107FBF, "??_GActivatorMain@@UAEPAXI@Z"),
                  (0x00107FBF, "??_GCrossBowMain@@UAEPAXI@Z"), (0x000841A6, "??_GDigitalClockHud@@UAEPAXI@Z"),
                  (0x000841A6, "??_EDigitalClockHud@@UAEPAXI@Z"), (0x00107F98, CF)):
        r = cx.row(s3, va, n)[0]
        V("3.2", f"replant {hx(va)} {n}: {r['status']} {';'.join(r['fails']) or 'passes'}")
    nf = sum(1 for r in s3.rows if r["fails"])
    nf0 = sum(1 for r in st.rows if r["fails"])
    V("3.3", f"replant rows with fails: real file {nf0}, scenario {nf}")
    print("PROGRESS: candidates 0/2", flush=True)
    c0 = cx.cand_rows(cx.write("pin_real.txt", cx.pin_text))
    print("PROGRESS: candidates 1/2", flush=True)
    c3 = cx.cand_rows(p3)
    print("PROGRESS: candidates 2/2", flush=True)
    for va in ROWS3:
        V("3.4", f"candidates row {hx(va)}: real {cx.cstate(c0, va)} -> scenario {cx.cstate(c3, va)}")
    moved = sorted(va for va in set(c0) | set(c3) if va not in ROWS3 and cx.cstate(c0, va) != cx.cstate(c3, va))
    V("3.5", f"other candidates rows changed: {len(moved)}" + (f" ({'; '.join(f'{hx(v)}: {cx.cstate(c0, v)} -> {cx.cstate(c3, v)}' for v in moved[:6])})" if moved else ""))
    print("PROGRESS: items 3/5", flush=True)

    # ---- item 4: base tables
    fz = {c: vt_facts(cx, c) for c in ("SwampSceneNode", "BasicDoorMain", "ZipFileHandler")}
    fz["ActivatorMain"] = fa
    for c in ("SwampSceneNode", "ZipFileHandler", "BasicDoorMain", "ActivatorMain"):
        f = fz[c]
        acc = sorted(st.hand_iv_acc().get(f["n7"], ()))
        V("4.0", f"{f['n7']} {hx(f['va'])}: storer {f['storer']} {hx(f['sva'])} store +0x{f['off']:X}; slots proto "
                 f"{f['slots']} retail {f['rslots']}; real-file accepted retail VA(s) {', '.join(hx(v) for v in acc) or 'none'}")
    # class V on the item-3 scenario for SwampSceneNode and BasicDoorMain (ActivatorMain is item 2)
    l4, h4, e4 = list(l3), list(hand_add), list(ev_add)
    for c in ("SwampSceneNode", "BasicDoorMain"):
        f = fz[c]
        msg, ok = class_v(cx, f"c4{c[:3]}", l4, f, cx.base_state(h4, e4))
        V("4.1", f"{f['n7']} class V (with items 1-3): {msg}")
        if ok:
            l4 += [f"0x{f['va']:08X} data - {f['n7']} {PP}site-corr+vptr-store corr-verified"]
            V("4.2", f"proposed symbols_pin line (new row, route class V): {l4[-1]}")
        else:
            e4.append(vt_bullet(c, f["va"], f["storer"], f["sva"], f["off"], f["pvt"], f["slots"]))
            h4.append(f"0x{f['va']:08X}\t{f['n7']}\tdata\t{HAND_TAG}\tevidence-found\tcompiler_pin.md:"
                      f"{L0 + len(e4)} {HEAD}")  # e4[j] lands on compiler_pin.md line L0 + 1 + j
            l4 += [f"0x{f['va']:08X} data - {f['n7']} {HAND_TAG} disasm-verified"]
            V("4.2", f"proposed symbols_pin line (new row, hand): {l4[-1]}; pin_hand: {h4[-1].replace(chr(9), ' <TAB> ')}")
    b4 = cx.base_state(h4, e4)
    b4.iv_uncomputable = {}
    s4, _p = cx.replant(l4, b4, "s4")
    for ln in l4[len(l3):]:
        f = ln.split()
        r = cx.row(s4, int(f[0], 16), f[3])[0]
        V("4.3", f"replant {f[0]} {f[3]}: {r['status']} {';'.join(r['fails']) or 'passes'}")
    b0 = copy.copy(st)
    b0.iv_uncomputable = {}
    s0, _p = cx.replant(lines, b0, "s0")
    for (key, line, pairs, rf), (_k, line4, pairs4, rf4) in zip(iv_lines(cx, s0), iv_lines(cx, s4)):
        V("4.4", "real: " + fmt_iv(key, line, pairs, rf))
        V("4.5", "pinned: " + fmt_iv(key, line4, pairs4, rf4))
    nf4 = [r for r in s4.rows if r["fails"]]
    V("4.6", f"pinned scenario (IV_UNCOMPUTABLE emptied) rows with fails: {len(nf4)}"
             + (f" ({'; '.join(hx(r.get('va')) + ' ' + str(r.get('name')) + ': ' + ';'.join(r['fails']) for r in nf4[:4])})" if nf4 else ""))
    b5 = cx.base_state(h4, e4)  # IV_UNCOMPUTABLE as in pin_rows today
    s5, _p = cx.replant(l4, b5, "s5")
    nf5 = [r for r in s5.rows if r["fails"]]
    V("4.8", f"pinned scenario (IV_UNCOMPUTABLE as listed) rows with fails: {len(nf5)}")
    # ZipFileHandler: the uncomputable pair is the bullet's MemoryFileHandler slot 0 citation (a fold slot of another
    # class); its own table is accepted. What X's proto slot 0 holds, and the line without that one citation.
    zk = (0x00037178, "?Write@ZipFileHandler@@UAE_NPBXI@Z")
    zf = fz["ZipFileHandler"]
    zs0 = sorted(s4.pubs.get(s4.vt_slots(zf["pvt"], zf["va"])[0][0], ()))
    _e, zln, _z2 = s4.hand_ptr[zk]
    zb = s4.ev_bullet(s4.evid.splitlines(), zln)
    cut = "??_7MemoryFileHandler@@6B@ slot 0, "
    zv = s4.hand_iv(zk[0], zk[1], zb.replace(cut, "", 1)) if cut in zb else ("-", "citation not found")
    V("4.9", f"{zk[1]}: ZipFileHandler proto slot 0 holds {len(zs0)} public(s), {'the row name among them' if zk[1] in zs0 else 'not the row name'}; "
             f"bullet compiler_pin.md:{zln} without `{cut.strip(', ')}` -> line {zv[0]}{':' + zv[1] if zv[1] else ''} (not proposed: "
             f"a bullet rewrite, no pin)")
    for x in e4[len(evid_add):]:
        V("4.7", f"proposed compiler_pin.md bullet: {x}")
    V("1.11", f"proposed compiler_pin.md heading `{HEAD}` after line {L0}, bullet line {ctor_ln}: {ctor_b}")
    print("PROGRESS: items 4/5", flush=True)
    item5(cx)
    print("PROGRESS: items 5/5", flush=True)
    return check_md(cx)


def check_md(cx):
    md = HERE / "inherited.md"
    if not md.is_file():
        print(f"inherited.md missing: {md}")
        return 1
    text = md.read_text(encoding="utf-8")
    m = re.search(r"```verdicts\n(.*?)```", text, re.S)
    got = m.group(1).rstrip("\n").split("\n") if m else []
    if got != OUT:
        miss = [x for x in OUT if x not in got]
        extra = [x for x in got if x not in OUT]
        print(f"inherited.md verdicts differ: {len(miss)} printed line(s) missing, {len(extra)} extra")
        for x in (miss + extra)[:4]:
            print("  " + x[:160])
        return 1
    print(f"inherited.md verdicts equal ({len(OUT)} lines)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
