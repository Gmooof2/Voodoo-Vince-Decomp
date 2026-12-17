"""8.2 T13.c3 evidence (read-only; nothing applied: 8.3 rules these classes): for each new-class sub-class of
docs/evidence/gen8/census_8.2_keys.md, the measurement of the evidence the class has and one demonstration.

Census in memory: naming_levers build / needs_compute / census_compute (the `--census` run, nothing written); the
sub-class key counts are asserted against the keys doc before anything else (348, 196, 83, 72, 17, 5, 3, 2).
Measurements (prototype PDB and retail image through name_sites / pin_rows / pdb_info helpers):
  reloc-target/.rdata (string, float4, float8): proto `??_C@`/`__real@` publics whose bytes (str_len through the NUL;
    4 or 8 bytes by the __real@ hex width) equal the retail bytes at the target (string through its NUL) -> unique /
    several / none; hazards: one name for two retail targets, a name already in a table at another VA.
  reloc-target/.text (unpinned): the target is a retail Ghidra function entry (applied functions.jsonl) of size S;
    proto procs of length S masked-equal (name_sites.Images.masked_equal) at the target -> unique / several / none,
    the unique proc's publics (1 = a name; 0 = static; >1 = fold); hazard: unique matches under 16 bytes.
  reloc-target/.data and no-public/data-name: the no-public residue rows' protoTarget; S_GDATA32/S_LDATA32 record
    names there (name_sites.data_records); a record name is unique when no other proto VA holds a record of that name;
    link name: a proto public `N`, `_N` or `?<scope reversed>@@...` (rec_size's test) anywhere = decorated exists,
    else undecorated only. proto-mismatch rows carry no protoTarget (C0510): counted.
  no-public/static-func: S_LPROC32/S_GPROC32 names at protoTarget (pdb_info.parse_pdb modules); same uniqueness and
    link-name measure.
  no-public/lib-data: XDK library labels (Ghidra T5 symbols.jsonl, xbsymdb or xtlid) at the VA exactly, and the
    nearest such label below it.
  data-name/noted: the VAs of each noted row's pool_notes text, by the census class of their need key.
  vt-storer-sibling (7.4 K20): per ??_7 table VA, retail storer functions (C0019 scan: the VA as the imm32 of a
    `mov [reg+d], imm32` ending at the occurrence, its Ghidra function) and slot 0 (the retail dword at the VA): an
    accepted name there (symbols.txt or a fail-free accepted pin row) is ??_E/??_G of the table's class (agrees),
    of another class, or none.
Demonstration per class: the first c2 candidate row (phase-ends T13.c2 log: rows carried by one key of the class only)
whose key the measurement names; a scratch copy of config/retail/symbols_pin.txt in the --scratch folder with one
added line (vt-storer-sibling: the existing provisional line retagged, its pin row exists) in an existing TAGS form,
then three checks on the copy: pin_rows (State.replant, the locked pin-row checker: the new row's fails, and existing
rows whose fails moved), candidates.compute() with SYMS_PIN = the copy (the 7.4 probe's row method: the row's reloc
check and the key's sites before / after), and `name_sites.py --pins COPY --check-cut` (rc; it needs a re-cut to name
any new pin, so it is printed, not part of the verdict). Verdict: shown = pin_rows passes the line and every key site
of the row resolves accepted; failed = otherwise (the tool's message printed); no name derivable = the measurement
names no candidate row's key. Copies are deleted. Prints names, VAs and counts only (D46: ??_C@ names masked).
Usage: census_8.2_demo.py --scratch DIR [--repo DIR] (DIR under the repo's .run/, 8.4 T1). Exit 0 when every class printed its block; 2 on a refused input.
"""
import argparse
import bisect
import json
import re
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
ORDER = ("reloc-target/.rdata", "reloc-target/.text", "reloc-target/.data", "no-public/data-name",
         "no-public/static-func", "no-public/lib-data", "data-name/noted", "vt-storer-sibling")
WANT = dict(zip(ORDER, (348, 72, 17, 196, 83, 5, 3, 2)))  # census_8.2_keys.md Sub-classes table
# c2's candidate rows (row VA, key VA): carried by one key of the class only
CAND = {
    "reloc-target/.rdata": [(0x00057F45, 0x001D6570), (0x0008BD46, 0x001E1788), (0x00079887, 0x001DE430)],
    "reloc-target/.text": [(0x000774D6, 0x00077455), (0x00126BEC, 0x00126562), (0x000D3991, 0x000D3895)],
    "reloc-target/.data": [(0x000E1053, 0x0021EE68)],
    "no-public/data-name": [(0x000FFE20, 0x00239964), (0x00125F5F, 0x00222EC0), (0x0003737A, 0x00204D4C)],
    "no-public/static-func": [(0x0003A975, 0x0003A5F0), (0x0003906C, 0x00038CC6), (0x000C3291, 0x000C19A1)],
    "no-public/lib-data": [(0x001501C2, 0x0016767C), (0x000CA80A, 0x00167678)],
}
PP = "proto-pdb-public+"
SHORT = 16  # a masked-equal body under this many bytes is a weak identity


def hx(v):
    return f"0x{v:08X}" if v is not None else "-"


def find_repo(arg):
    if arg:
        return Path(arg).resolve()
    for p in HERE.parents:
        if (p / "CLAUDE.md").is_file() and (p / "tools" / "pin_rows.py").is_file():
            return p
    raise SystemExit("repo not found: pass --repo <repo root>")


def scratch_dir(repo, arg):
    """8.4 T1: the run's scratch folder, given by --scratch; refused (exit 2) unless under <repo>/.run/."""
    p = Path(arg).resolve()
    if p == repo / ".run" or not p.is_relative_to(repo / ".run"):
        print(f"refused: --scratch {arg} is not under {repo / '.run'}", file=sys.stderr)
        raise SystemExit(2)
    return p


def prog(word, i, n):
    print(f"PROGRESS: {word} {i}/{n}", flush=True)


class Ctx:
    def __init__(self, repo, scr):
        sys.path.insert(0, str(repo / "tools"))
        import candidates
        import name_sites
        import naming_levers as nl
        import pin_rows
        self.repo, self.nl, self.cand, self.ns, self.pr = repo, nl, candidates, name_sites, pin_rows
        if candidates.ARGS is None:
            candidates.ARGS = argparse.Namespace(config=None)
        self.ctx = nl.build()
        self.N = nl.needs_compute(self.ctx)
        self.C = nl.census_compute(self.ctx, self.N)
        self.E = self.C["E"]
        self.x = self.E["x"]
        self.img = self.x["img"]
        self.st = self.E["st"]
        self.subs = defaultdict(list)
        for k, c in sorted(self.C["keys"].items(), key=lambda kc: nl.key_sort(kc[0])):
            if c[0] == "new-class":
                self.subs[c[1]].append(k)
        got = {s: len(self.subs.get(s, ())) for s in ORDER}
        if got != WANT or set(self.subs) != set(ORDER):
            raise SystemExit(f"REFUSED census sub-classes {got} (+{sorted(set(self.subs) - set(ORDER))}) != keys doc "
                             f"{WANT}: re-run `PY tools/naming_levers.py --census --write` and re-read the doc")
        self.held = {r["va"]: (r, nd) for r, nd in self.N["held"]}
        self.pin8 = self.img.pin[:8]
        gd = repo / "derived" / "ghidra" / f"retail-{self.pin8}"
        self.gfun = {}
        for ln in (gd / "applied" / "functions.jsonl").read_text(encoding="utf-8").splitlines():
            if ln.strip():
                f = json.loads(ln)
                self.gfun[int(f["entry"], 16)] = (f["size"], int(f["bodyMin"], 16), int(f["bodyMax"], 16))
        self.gents = sorted(self.gfun)
        self.gsym = gd / "symbols.jsonl"
        self.tabname = defaultdict(set)  # name -> table VAs (symbols.txt + live pin lines)
        for t in self.x["tab"]:
            self.tabname[t["name"]].add(t["va"])
        self.pubnames = sorted(self.x["byname"])
        self.names = {}  # key VA -> (name, source, kind, size) when a class's evidence names it
        self.pin_base = (repo / "config" / "retail" / "symbols_pin.txt").read_bytes().decode("utf-8")
        self.scr = scr  # 8.4 T1: the caller's scratch (scratch_dir); was a fixed .run/8.2/t13/c3
        self.scr.mkdir(parents=True, exist_ok=True)
        self.base_rows = None

    # -- shared helpers
    def sites_of(self, k):
        return self.C["info"][k]["sites"]

    def ptargets(self, k):
        out = set()
        for r, s in self.sites_of(k):
            y = self.E["res"].get((f"0x{r['va']:08X}", s["off"]))
            if y and y["reason"] == "no-public" and y["protoTarget"]:
                out.add(int(y["protoTarget"], 16))
        return out

    def why_tail(self, k):
        return self.C["keys"][k][2].rsplit("; ", 1)[-1]

    def decorated(self, r):
        """A proto public anywhere named r, _r or ?<scope reversed>@@... (name_sites.rec_size's test) -> sorted names."""
        out = [n for n in (r, "_" + r) if n in self.x["byname"]]
        p = "?" + "@".join(reversed(r.split("::"))) + "@@"
        i = bisect.bisect_left(self.pubnames, p)
        while i < len(self.pubnames) and self.pubnames[i].startswith(p):
            out.append(self.pubnames[i])
            i += 1
        return sorted(set(out))

    def u32(self, va):
        b = self.img.rbytes(va, 4)
        return struct.unpack("<I", b)[0] if b else None

    def gfunc_of(self, va):
        i = bisect.bisect_right(self.gents, va) - 1
        if i >= 0 and self.gfun[self.gents[i]][1] <= va <= self.gfun[self.gents[i]][2]:
            return self.gents[i]
        return None

    def mask(self, n):
        return self.pr.mask(n)

    # -- row and pin checks
    def compute(self, pin):
        old = self.cand.SYMS_PIN
        self.cand.SYMS_PIN = pin
        try:
            res = self.cand.compute()
        finally:
            self.cand.SYMS_PIN = old
        return {r["va"]: r for r in res["out"] + res["near"] + res["amb"] if not r.get("done")}

    def row_state(self, rows, rva, key):
        r = rows.get(rva)
        if r is None:
            return "not a lane row", False
        funcs = self.cand.load_symbols()[0]
        ks = [s for s in r["sites"] if s["target"] == key]
        acc = sum(1 for s in ks if s["resolved"] is not None and self.cand.accepted(s["resolved"], key, funcs))
        kst = sorted({str(s["resolved"]) for s in ks})
        fl = self.cand.fails(r)
        return (f"row {'pass' if r['pass'] else 'held'}; key sites {len(ks)} accepted {acc} (resolved "
                f"{'/'.join(kst) or '-'}); " + (f"fails: {fl}" if fl else "no failing check")), acc == len(ks) > 0

    def check(self, label, line, retag=None):
        """One scratch copy: base + line (or the retag line replacing `retag`), the three checks -> result dict."""
        base = self.pin_base if self.pin_base.endswith("\n") else self.pin_base + "\n"
        if retag:
            ls = base.split("\n")
            i = ls.index(retag)
            ls[i] = line
            text, lineno = "\n".join(ls), i + 1
        else:
            text, lineno = base + line + "\n", len(base.split("\n"))
        p = self.scr / f"pin_{re.sub(r'[^A-Za-z0-9]+', '_', label)}.txt"
        p.write_bytes(text.encode("utf-8"))
        try:
            try:
                s2 = self.st.replant(p)
                by = {r["line"]: r for r in s2.rows}
                nr = by.get(lineno)
                prf = ("no row" if nr is None else ";".join(nr["fails"]) or "passes")
                moved = sum(1 for r in self.st.rows if r["line"] != lineno and (r["line"] not in by
                            or r["fails"] != by[r["line"]]["fails"]))
            except self.pr.Refuse as e:
                prf, moved = f"REFUSED {e}", 0
            rows = self.compute(p)
            cc = subprocess.run([sys.executable, str(self.repo / "tools" / "name_sites.py"), "--pins", str(p),
                                 "--check-cut"], capture_output=True, text=True, cwd=str(self.repo))
            fl = [ln.strip() for ln in cc.stdout.splitlines() if ln.strip().startswith(("FAIL", "STALE"))]
        finally:
            p.unlink(missing_ok=True)
        return {"pin_rows": prf, "moved": moved, "rows": rows, "cc_rc": cc.returncode, "cc_fail": fl}

    # -- measurements; each -> (lines, hazard line)
    def m_rdata(self):
        img, ns = self.img, self.ns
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
        res = Counter()
        chosen = defaultdict(list)
        other_va = 0
        for k in self.subs["reloc-target/.rdata"]:
            ty, t = self.why_tail(k), k[1]
            if ty not in ("string", "float4", "float8"):
                res[f"{ty} (not measured)"] += 1
                continue
            if ty == "string":
                s = img.rsec(t)
                b = img.rbytes(t, min(4096, s["virtualAddr"] + s["rawSize"] - t)) or b""
                z = b.find(b"\0")
                c = b[:z + 1] if z >= 0 else None
            else:
                c = img.rbytes(t, int(ty[5:]))
            nm = lit.get(bytes(c), set()) if c else set()
            res[(ty, "unique" if len(nm) == 1 else "several" if nm else "none")] += 1
            if len(nm) == 1:
                n = next(iter(nm))
                chosen[n].append(t)
                if self.tabname.get(n, set()) - {t}:
                    other_va += 1
                self.names[t] = (n, f"proto PDB public, {ty} bytes equal", "data", None)
        tot = sum(res.values())
        L = [f"keys {tot}: " + ", ".join(f"{ty} {sum(v for (a, *_), v in res.items() if a == ty)} (unique "
                                         f"{res[(ty, 'unique')]}, several {res[(ty, 'several')]}, none "
                                         f"{res[(ty, 'none')]})" for ty in ("string", "float4", "float8"))
             + "".join(f", {a} {v}" for a, v in res.items() if isinstance(a, str))]
        two = sum(len(v) for v in chosen.values() if len(v) > 1)
        haz = (f"equal bytes, two retail VAs: {two} unique-match target(s) share their name with another target of "
               f"the class ({sum(1 for v in chosen.values() if len(v) > 1)} names); {other_va} name(s) already in a "
               f"symbols table at another VA; several {sum(v for (a, *r), v in res.items() if r == ['several'])} "
               "(equal content under two proto names)")
        return L, haz

    def m_text(self):
        img, procs = self.img, self.x["procs"]
        bylen = defaultdict(list)
        for p, ln in procs.items():
            bylen[ln].append(p)
        res, short, two = Counter(), 0, 0
        for k in self.subs["reloc-target/.text"]:
            t = k[1]
            if self.why_tail(k) != "unpinned":
                continue
            if t not in self.gfun:
                res["not a function entry"] += 1
                continue
            S = self.gfun[t][0]
            hit = [p for p in sorted(bylen.get(S, ())) if img.masked_equal(p, t, S)]
            if len(hit) != 1:
                res["several procs" if hit else "no proc"] += 1
                continue
            pubs = sorted(self.x["pubs"].get(hit[0], ()))
            res[f"unique proc, {'1 public' if len(pubs) == 1 else 'no public' if not pubs else 'fold'}"] += 1
            short += S < SHORT
            if len(pubs) == 1:
                two += bool(self.tabname.get(pubs[0], set()) - {t})
                self.names[t] = (pubs[0], f"proto PDB public of the one masked-equal proc ({S} bytes)", "func", S)
        n = sum(res.values())
        L = [f"unpinned keys {n}: " + ", ".join(f"{a} {v}" for a, v in sorted(res.items()))]
        haz = (f"masked-equal is shape, not identity: {res['several procs']} target(s) match several procs; {short} "
               f"unique match(es) under {SHORT} bytes; {two} derived name(s) already in a table at another VA")
        return L, haz

    def drec_index(self):
        if not hasattr(self, "_drix"):
            ix = defaultdict(set)
            for g in ("glob", "mod"):
                for pv, recs in self.x["drecs"][g].items():
                    for r in recs:
                        ix[r].add(pv)
            self._drix = ix
        return self._drix

    def m_data(self):
        ks = self.subs["reloc-target/.data"]
        n = sum(1 for k in ks if self.ptargets(k))
        return ([f"keys {len(ks)}: protoTarget present {n} (proto-mismatch residue rows carry none, C0510); a "
                 f"non-public data record at it {n}"],
                f"no record is reached; a record by proto-twin reading (a note's `?X+4`) would be a member of another "
                f"named object, not its own name")

    def name_measure(self, ks, recs_at, rec_ix, kind, size_of):
        res, shared = Counter(), 0
        for k in ks:
            pts = self.ptargets(k)
            recs = sorted({r for pt in pts for r in recs_at(pt)})
            if not recs:
                res["no record"] += 1
                continue
            if len(recs) > 1 or len(pts) > 1:
                res["several records at protoTarget"] += 1
                continue
            r = recs[0]
            uniq = len(rec_ix[r]) == 1
            dec = self.decorated(r)
            res[("unique" if uniq else "shared", "decorated" if dec else "undecorated")] += 1
            shared += not uniq
            if uniq and " " not in r:
                self.names[k[1]] = (r, f"proto PDB {kind} record at protoTarget (undecorated; "
                                       f"{'a decorated public of that name elsewhere' if dec else 'no decorated public'})",
                                    "data" if kind == "data" else "func", size_of(next(iter(pts))))
        return res, shared

    def m_dataname(self):
        ix = self.drec_index()
        dr = self.x["drecs"]
        ks = self.subs["no-public/data-name"]
        res, shared = self.name_measure(ks, lambda pt: set(dr["glob"].get(pt, {})) | set(dr["mod"].get(pt, {})), ix,
                                        "data", lambda pt: None)
        rec = sum(v for a, v in res.items() if isinstance(a, tuple)) + res["several records at protoTarget"]
        L = [f"keys {len(ks)}: proto data record at protoTarget {rec}, none {res['no record']}",
             "of those: " + ", ".join(f"{a[0]} name + {a[1]} link {v}" for a, v in sorted(
                 (a, v) for a, v in res.items() if isinstance(a, tuple)))
             + f", several records {res['several records at protoTarget']}"]
        return L, (f"a static name shared by two units: {shared} record name(s) held at another proto VA too; the "
                   "undecorated record name is not the link name of a C++ static (its decoration needs the type)")

    def m_static(self):
        import pdb_info
        import vv_inputs
        pdb = pdb_info.parse_pdb(vv_inputs.input_path("prototype_dir", "default.pdb", vv_inputs.load_config())
                                 .read_bytes())
        at, ix = defaultdict(set), defaultdict(set)
        for m in pdb["modules"]:
            for p in m["procs"]:
                if 1 <= p["seg"] <= len(self.img.psecs):
                    v = self.img.base + self.img.psecs[p["seg"] - 1]["va"] + p["off"]
                    at[v].add(p["name"])
                    ix[p["name"]].add(v)
        ks = self.subs["no-public/static-func"]
        res, shared = self.name_measure(ks, lambda pt: at.get(pt, set()) if pt in self.x["procs"] else set(), ix,
                                        "proc", lambda pt: self.x["procs"].get(pt))
        rec = sum(v for a, v in res.items() if isinstance(a, tuple)) + res["several records at protoTarget"]
        L = [f"keys {len(ks)}: proto proc (S_LPROC32/S_GPROC32) at protoTarget {rec}, none {res['no record']}",
             "of those: " + ", ".join(f"{a[0]} name + {a[1]} link {v}" for a, v in sorted(
                 (a, v) for a, v in res.items() if isinstance(a, tuple)))
             + f", several records {res['several records at protoTarget']}"]
        return L, (f"a static name shared by two units: {shared} proc name(s) at another proto VA too; the record "
                   "name is undecorated (a C static links as _name, a C++ one needs its signature)")

    def m_lib(self):
        lab = []
        for ln in self.gsym.read_text(encoding="utf-8").splitlines():
            if ln.strip():
                s = json.loads(ln)
                if s.get("xbsymdb") or s.get("xtlid"):
                    lab.append((int(s["va"], 16), f"{s['namespace']}::{s['name']}" if s.get("namespace") else s["name"]))
        lab.sort()
        vas = [a for a, _n in lab]
        L, exact, inside = [], 0, 0
        for k in self.subs["no-public/lib-data"]:
            t = k[1]
            ex = [n for a, n in lab if a == t]
            i = bisect.bisect_left(vas, t) - 1
            below = f"{lab[i][1]} -0x{t - lab[i][0]:X}" if i >= 0 else "-"
            exact += bool(ex)
            inside += not ex
            L.append(f"{hx(t)}: XDK label at VA {len(ex)}{' (' + ', '.join(ex) + ')' if ex else ''}; nearest below "
                     f"{below}")
            if len(ex) == 1:
                self.names[t] = (ex[0].rpartition("::")[2], "XDK library label (Ghidra T5 xbsymdb/xtlid)", "data",
                                 None)
        L.insert(0, f"keys {len(self.subs['no-public/lib-data'])}: an XDK symbol resolves to the VA {exact}, none "
                    f"{inside}")
        return L, (f"a label below the VA names a table the target is a member of ({inside} with no label at the VA): "
                   "its name +offset is not the target's own name")

    def noted_targets(self):
        out = []
        for k in self.subs["data-name/noted"]:
            r, _nd = self.held[int(k[1], 16)] if isinstance(k[1], str) else self.held[k[1]]
            ts = []
            for m in self.nl.TOK_VA.finditer(r["note"]["text"]):
                v = int(m.group(1) or m.group(0), 16)
                if v != r["va"] and v not in ts:
                    ts.append(v)
            out.append((k, r, ts))
        return out

    def m_noted(self):
        L, cls = [], Counter()
        for k, r, ts in self.noted_targets():
            parts = []
            for t in ts:
                c = self.C["keys"].get(("va", t))
                sec = (self.img.rsec(t) or {}).get("name", "none")
                s = c[1] if c else f"no need key ({sec}, {self.nl.state_of(self.x, t)})"
                cls[s] += 1
                parts.append(f"{hx(t)} {s}")
            L.append(f"row {hx(r['va'])}: " + "; ".join(parts))
        L.insert(0, f"keys {len(self.subs['data-name/noted'])}, target VAs {sum(cls.values())}: "
                    + ", ".join(f"{a} {v}" for a, v in sorted(cls.items())))
        return L, ("a note's VA is the instruction's operand, not the object start: a member word (`+4`) named as "
                   "its own object")

    def sib_measure(self, vas):
        img = self.img
        ex = [s for s in img.x["sections"] if s["name"] == ".text" or s.get("exec")]
        if not ex:
            ex = [s for s in img.x["sections"] if s["name"] == ".text"]
        bufs = [(s["virtualAddr"], img.rbytes(s["virtualAddr"], s["rawSize"]) or b"") for s in ex]
        out = {}
        for va, n in vas:
            pat, fns = struct.pack("<I", va), set()
            for base, b in bufs:
                o = b.find(pat)
                while o >= 0:
                    for d in range(2, 8):
                        s0 = o - d
                        st = self.st.vstores(b[s0:o + 4], base + s0) if s0 >= 0 else []
                        if st and st[0][0] == 0 and st[0][1] == va and len(st) == 1:
                            fns.add(self.gfunc_of(base + s0))
                            break
                    o = b.find(pat, o + 1)
            cls = n[4:-3]
            s0 = self.u32(va)
            acc = set(self.st.sy_va.get(s0, ())) | {r["name"] for r in self.st.by_row_va.get(s0, ())
                                                    if r.get("status") in self.pr.ACCEPTED_STATUS and not r["fails"]}
            own = any(a.startswith(("??_E" + cls + "@@", "??_G" + cls + "@@")) for a in acc)
            dt = [a for a in acc if a.startswith(("??_E", "??_G"))]
            out[va] = (len(fns - {None}), "agrees" if own else "other class" if dt else "unnamed")
        return out

    def m_sib(self):
        keys = [(k[1], self.C["info"][k]["name"]) for k in self.subs["vt-storer-sibling"]]
        pins = [(va, next(p["name"] for p in self.E["prow"][va] if p["name"].startswith("??_7")))
                for va in self.C["sib_pins"]]
        mk, mp = self.sib_measure(keys), self.sib_measure(pins)
        L = [f"live keys {len(keys)}: " + "; ".join(f"{hx(v)} {n} retail storers {mk[v][0]}, slot 0 {mk[v][1]}"
                                                    for v, n in keys)]
        c2 = Counter((min(s, 2), a) for s, a in mp.values())
        L.append(f"pin level {len(pins)}: " + ", ".join(f"storers {'2+' if s == 2 else s} slot0 {a} {v}"
                                                         for (s, a), v in sorted(c2.items())))
        settle = sum(1 for s, a in mp.values() if s >= 2 or a == "agrees")
        L.append(f"K20 distinction holds (>= 2 retail storers or slot 0 agrees): pin level {settle} of {len(pins)}, "
                 f"live keys {sum(1 for s, a in mk.values() if s >= 2 or a == 'agrees')} of {len(keys)}")
        for v, n in keys:
            self.names[v] = (n, "existing site-corr pin (proto PDB public), retagged class V", "data", None)
        return L, ("slot 0 agreement is by name only: an inherited ??_E/??_G (a base's deleting dtor in the slot) or a "
                   f"folded one agrees for the wrong class; storers 0 at {sum(1 for s, _a in mp.values() if s == 0)} "
                   "pin(s) (the scan misses a store not of the C0019 form)")

    # -- demonstrations
    def line_for(self, sub, t):
        n, _src, kind, size = self.names[t]
        if sub == "vt-storer-sibling":
            old = next(p for p in self.E["prow"][t] if p["name"] == n)
            retag = self.pin_base.split("\n")[old["line"] - 1]
            return f"{hx(t)} data - {n} {PP}site-corr+vptr-store corr-verified", retag
        if kind == "func":
            return f"{hx(t)} func 0x{size:X} {n} {PP}site-corr+callee-bytes disasm-verified", None
        if n.startswith("??_C@"):
            return f"{hx(t)} data - {n} {PP}site-corr+literal-bytes disasm-verified", None
        if n.startswith("__real@"):
            return f"{hx(t)} data - {n} {PP}site-corr+real-bytes disasm-verified", None
        if sub == "no-public/lib-data":
            return f"{hx(t)} data - {n} retail-disasm disasm-verified", None
        return f"{hx(t)} data - {n} {PP}site-corr+data-bytes disasm-verified", None

    def pick(self, sub):
        """-> (row VA, key VA, note) of the first candidate whose key is named; None when none is."""
        if sub in CAND:
            for rva, t in CAND[sub]:
                if t in self.names:
                    return rva, t, ""
            return None
        if sub == "data-name/noted":
            for _k, r, ts in self.noted_targets():
                for t in ts:
                    if t in self.names:
                        return r["va"], t, "noted row"
            return None
        k = self.subs[sub][0]
        r = self.sites_of(k)[0][0]
        return r["va"], k[1], ""

    def demo(self, sub):
        pk = self.pick(sub)
        if pk is None:
            tried = ", ".join(f"{hx(t)} (row {hx(r)})" for r, t in CAND.get(sub, ())) or "every noted target"
            return {"verdict": "no name derivable", "lines": [f"candidates tried: {tried}: the evidence names none"]}
        rva, t, _note = pk
        n, src, _kind, _size = self.names[t]
        line, retag = self.line_for(sub, t)
        nd = self.held.get(rva, (None, {}))[1]
        r = self.check(sub, line, retag)
        before, _ = self.row_state(self.base_rows, rva, t)
        after, cleared = self.row_state(r["rows"], rva, t)
        ok = r["pin_rows"] == "passes" and cleared
        cc_t = [f for f in r["cc_fail"] if f"-> {hx(t)}" in f]
        L = [f"key {hx(t)}; row {hx(rva)} (needs {len(nd)}: {'this key only' if set(nd) == {('va', t)} else 'this key + ' + str(len(nd) - (('va', t) in nd)) + ' other'})",
             f"name {self.mask(n)}; source {src}",
             f"line {'retag of the existing pin line' if retag else 'added'}: {self.mask(line.split()[3])} "
             f"{line.split()[-2]} {line.split()[-1]}",
             f"check pin_rows (State.replant on the copy): {r['pin_rows']}; existing rows whose fails moved {r['moved']}",
             f"check candidates.compute (SYMS_PIN = copy) before: {before}",
             f"check candidates.compute (SYMS_PIN = copy) after: {after}",
             f"check name_sites --pins COPY --check-cut: rc {r['cc_rc']}, FAIL lines {len(r['cc_fail'])}, at this key "
             f"{len(cc_t)}" + (f" (e.g. {self.mask_fail(cc_t[0])})" if cc_t else "") + " (no re-cut: info only)"]
        verdict = "shown" if ok else "failed"
        if ok and set(nd) != {("va", t)}:
            L.append("key site cleared; the row stays held by its other needs")
        return {"verdict": verdict, "lines": L}

    @staticmethod
    def mask_fail(s):
        """D46: ??_C@ names and Ghidra string labels (s_/u_<text>) carry string text (pin_rows.mask's rule)."""
        s = re.sub(r"\?\?_C@[^'\s\]]*", "??_C@ (string literal)", s)
        return re.sub(r"(?<![\w@?$])[su]_\w+", "string label", s)


MEASURE = {"reloc-target/.rdata": "m_rdata", "reloc-target/.text": "m_text", "reloc-target/.data": "m_data",
           "no-public/data-name": "m_dataname", "no-public/static-func": "m_static", "no-public/lib-data": "m_lib",
           "data-name/noted": "m_noted", "vt-storer-sibling": "m_sib"}


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--repo")
    ap.add_argument("--scratch", required=True, metavar="DIR", help="scratch folder under the repo's .run/")
    a = ap.parse_args()
    repo = find_repo(a.repo)
    cx = Ctx(repo, scratch_dir(repo, a.scratch))
    meas = {}
    for i, sub in enumerate(ORDER, 1):  # all measurements first: the noted class reads the others' names
        meas[sub] = getattr(cx, MEASURE[sub])()
        prog("measurements", i, len(ORDER))
    base = cx.scr / "pin_base.txt"
    base.write_bytes(cx.pin_base.encode("utf-8"))
    try:
        cx.base_rows = cx.compute(base)
    finally:
        base.unlink(missing_ok=True)
    tally = Counter()
    for i, sub in enumerate(ORDER, 1):
        d = cx.demo(sub)
        prog("demonstrations", i, len(ORDER))
        tally[d["verdict"]] += 1
        L, haz = meas[sub]
        print(f"== class {sub} ({len(cx.subs[sub])} keys)")
        for ln in L:
            print(f"  measure: {ln}")
        print(f"  could be wrong: {haz}")
        for ln in d["lines"]:
            print(f"  demo: {ln}")
        print(f"  verdict: {d['verdict']}")
    print(f"demo: {tally['shown']} shown, {tally['failed']} failed, {tally['no name derivable']} no name derivable "
          f"of {len(ORDER)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
