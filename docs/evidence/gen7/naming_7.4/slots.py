"""7.4 T9.c1 scratch measurement (D140, D153, R915, D152): every override and boundary slot target of V7.4-S8
(docs/ops/validation.md "7.4 Start") plus 7.3 T19's hand-pin extras (V7.4-S9), each (class, slot offset, target VA)
tested on D140's three conditions with tools/pin_rows.State (imported read-only; C0185 method):
  (i)   the class's ??_7 row is accepted (symbols.txt, or a pin row of an ACCEPTED_STATUS with no fail) and a store of
        the class's own ??0/??1/??_G/??_E corresponds to a retail store writing that table VA (State.vptr_evid)
  (ii)  prototype slot count (State.vt_slots) equals the retail one (State.rt_slots)
  (iii) one public at the proto slot target, and that name held at no other retail VA (symbols.txt, pin rows,
        matched_set.toml)
  (iv)  T9.c5 (C0364): a public of another class (an inherited slot) needs that base class's accepted ??_7 table to hold
        the same retail VA at the same offset; else the triple is inherited-differs (a retail-added override)
Verdict per target VA: already-named (D152: an accepted non-label name at the VA), d140 (a triple passes all four and
the passing triples agree on one name), inherited-differs (a triple passes (i)-(iii) and fails only (iv)),
fold-alias-admitted / fold-alias-refused (T9.c5: retail-only whose triple fails only (iii) on a proto fold holding the
class's own public; that public planted as a fold-alias row in a scratch clone, `pin_rows.py --build` run there), else
retail-only (`function_<VA8>`, R915). d140 targets carry the func route's answer at the VA (callee test, sites).
T9.c5 args: --clone <folder under game_dir> (inclone.py) --build <clone-relative build dir> (build.py --out there).
Offsets missing from S8 come from the class's retail table (slots equal to the VA); missing VAs from the retail slot.
Run from a copy at .run/<phase>/t<n>/c<k>/ (same depth as this folder, so `parents[3]` is the repo); writes slots.md
beside itself. Output: names, VAs and counts only (D46)."""
import argparse
import difflib
import json
import re
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[3]
sys.path.insert(0, str(REPO / "tools"))
import pin_rows  # noqa: E402

VALID = REPO / "docs" / "ops" / "validation.md"
GHIDRA = sorted((REPO / "derived" / "ghidra").glob("retail-*/applied/functions.jsonl"))
OWNP = ("??0", "??1", "??_G", "??_E")
LABEL = re.compile(r"(?:_s_|boundary_)[0-9A-F]{8}")
# 7.3 T19 hand-pin items (V7.4-S9): (class, offset or None, VA, the item's name)
EXTRAS = [("BubbaTrapRegionMain", None, 0x00023083, "?LeavingRegion@BubbaTrapRegionMain"),
          ("WalkWayIntactMain", None, 0x0008ABD2, "?Message@WalkWayIntactMain"),
          ("ChuteKillerDilloMain", 0x58, 0x00123C87, "ChuteKillerDilloMain +58 (also TrainMain +58)"),
          ("TrainMain", 0x58, 0x00123C87, "ChuteKillerDilloMain +58 (also TrainMain +58)"),
          ("ChuteKillerDilloMain", 0x60, 0x001234D9, "ChuteKillerDilloMain +60")]
# S8 needs with neither VA nor offset: the method pool_notes names (pool_notes.toml "0x00084624": "HitBy override pin")
NOTE_METHOD = {"ClockPlatformMain": "?HitBy@"}


def hx(v):
    return f"0x{v:08X}"


VERDICTS = ("already-named", "d140", "inherited-differs", "fold-alias-admitted", "fold-alias-refused", "retail-only")
FOLD_TAG = "proto-pdb-public+fold-alias+callee-bytes"


def pub_cls(n):
    """Class of a member public `?M@X@@...`, `??0X@@`, `??_GX@@` -> X (first scope), else None."""
    m = re.match(r"\?\?(?:_[GE]|[01])([^@?]+)@", n) or re.match(r"\?[^?@][^@]*@([^@?]+)@", n)
    return m.group(1) if m else None


# -- S8 parse
def s8_lines():
    L = VALID.read_text(encoding="utf-8").splitlines()
    k = next(i for i, ln in enumerate(L) if ln.startswith("- V7.4-S8 "))
    out = {}
    for ln in L[k + 1:k + 8]:
        m = re.match(r"  - (override|boundary) \((\d+) targets; rows freed (\d+)\): (.*)$", ln)
        if m:
            out[m.group(1)] = (int(m.group(2)), int(m.group(3)), m.group(4))
    assert set(out) == {"override", "boundary"}, f"S8 lines found: {sorted(out)}"
    return out


def vas(t):
    return [int(x, 16) for x in re.findall(r"0x[0-9A-F]{8}", t or "")]


def cls_off(t):
    m = re.fullmatch(r"(\S+?)(?:\+([0-9A-F]{2}))?", t.strip())
    return m.group(1), int(m.group(2), 16) if m.group(2) else None


def parse_entry(kind, e):
    m = re.fullmatch(r"(0x[0-9A-F]{8}|no VA) \[(.*?)\] blocks (\d+) \((.*?)\), freed (\d+)(?: \((.*?)\))?", e)
    if m:
        need = [cls_off(x) for x in m.group(2).split(",")]
        blocks, freed = vas(m.group(4)), vas(m.group(6))
        assert len(blocks) == int(m.group(3)) and len(freed) == int(m.group(5)), e
    else:
        m = re.fullmatch(r"(0x[0-9A-F]{8}|no VA) (.*?) -> (0x[0-9A-F]{8})(\*?)", e)
        assert m, f"unparsed S8 entry: {e[:80]}"
        if m.group(2).startswith("vt "):
            need = [("vt " + m.group(2).split()[1].split("+")[0], int(m.group(2).split("+")[1], 16))]
        else:
            need = [cls_off(x) for x in m.group(2).split(",")]
        blocks = [int(m.group(3), 16)]
        freed = blocks if m.group(4) else []
    va = None if m.group(1) == "no VA" else int(m.group(1), 16)
    return {"kind": kind, "va": va, "need": need, "blocks": blocks, "freed": freed, "src": "S8"}


def targets():
    out, want = [], {}
    for kind, (n, fr, body) in s8_lines().items():
        es = [parse_entry(kind, e) for e in body.split(" · ")]
        assert len(es) == n, f"S8 {kind}: {len(es)} entries, header says {n}"
        want[kind] = (n, fr)
        out += es
    for cls, off, va, item in EXTRAS:
        t = next((t for t in out if t["src"] == "T19" and t["va"] == va), None)
        if t is None:
            t = {"kind": "t19", "va": va, "need": [], "blocks": [], "freed": [], "src": "T19", "item": item}
            out.append(t)
        t["need"].append((cls, off))
    return out, want


# -- State lookups
class Look:
    def __init__(self, s):
        self.s = s
        self.mva = defaultdict(set)
        for nm, (v, _sz) in s.matched.items():
            self.mva[v].add(nm)
        self.gsize, self.tabs = {}, {}
        if GHIDRA:
            for ln in GHIDRA[0].read_text(encoding="utf-8").splitlines():
                d = json.loads(ln)
                self.gsize[int(d["entry"], 16)] = d["size"]

    def u32(self, va):
        b = self.s.img.rbytes(va, 4)
        return struct.unpack("<I", b)[0] if b else None

    def name_vas(self, n):
        s = self.s
        return (set(s.sy_name.get(n, ())) | {r["va"] for r in s.by_row_name.get(n, ()) if r.get("va") is not None}
                | {v for v, ns in self.mva.items() if n in ns})

    def acc_names(self, va):
        """Accepted non-label names at VA: symbols.txt, accepted pin rows with no fail, matched_set (D152)."""
        s = self.s
        out = [(n, "symbols.txt") for n in sorted(s.sy_va.get(va, ()))]
        out += [(r["name"], f"symbols_pin.txt:{r['line']} {r['tag']} {r['status']}") for r in s.by_row_va.get(va, ())
                if r.get("status") in pin_rows.ACCEPTED_STATUS and not r["fails"]]
        out += [(n, "matched_set.toml") for n in sorted(self.mva.get(va, ()))]
        return [(n, w) for n, w in out if not LABEL.fullmatch(n)]

    def rows_at(self, va):
        return [f"symbols_pin.txt:{r['line']} {r['name']} {r['tag']} {r['status']}"
                + (f" size 0x{r['size']:X}" if r.get("size") else "") + (f" fails {','.join(r['fails'])}" if r["fails"] else "")
                for r in self.s.by_row_va.get(va, ())]

    def tab(self, cls):  # T9.c5: table() memo (main's and (iv)'s base lookups share it)
        if cls not in self.tabs:
            self.tabs[cls] = self.table(cls)
        return self.tabs[cls]

    def func_route(self, pub, va):
        """T9.c5 item 2: the func route's answer for (VA, pub) with no row: State.callee over the proto proc length
        (refusal reason, or body equal), a differing-instruction count when the bytes differ, the site index's
        agreeing and other retail dests of the proto proc (site_test's agree/conf inputs)."""
        s = self.s
        ps = sorted(s.byname.get(pub, ()))
        if len(ps) != 1:
            return f"proto VAs {len(ps)}"
        p = ps[0]
        ln = s.procs.get(p)
        if not ln:
            return "refused no-proc-length"
        rs = self.gsize.get(va)
        ag = sum(len(c) for rd, c in s.by_pd.get(p, {}).items() if rd == va)
        ot = sum(len(c) for rd, c in s.by_pd.get(p, {}).items() if rd != va)
        site = f"; sites agree {ag} other {ot}"
        why = s.callee(p, va, ln)
        szd = f"; size-differs retail 0x{rs:X} proto 0x{ln:X}" if rs and rs != ln else ""
        if why is None:
            return "body equal" + szd + site
        if why != "callee-bytes-differ":
            return f"refused {why}" + szd + site
        img = s.img
        pt = pin_rows.tokens(img.pbytes(p, ln), p, img.plo, img.phi)
        rt = pin_rows.tokens(img.rbytes(va, rs or ln) or b"", va, img.rlo, img.rhi)
        ops = difflib.SequenceMatcher(None, pt, rt, autojunk=False).get_opcodes()
        nd = sum(max(i2 - i1, j2 - j1) for tg, i1, i2, j1, j2 in ops if tg != "equal")
        return (f"body differs: {nd} differing instructions (proto {len(pt)}, retail {len(rt)})" + szd + site)

    def table(self, cls):
        """-> dict: n7, tva, p, row (evidence), acc (bool), storers [(name, VA)], slots (proto), rt, rslots."""
        s = self.s
        if cls.startswith("vt "):
            tva = int(cls[3:], 16)
            ns = sorted(n for n in set(s.sy_va.get(tva, ())) | {r["name"] for r in s.by_row_va.get(tva, ())}
                        if n.startswith("??_7"))
            n7 = ns[0] if len(ns) == 1 else None
            tv = {tva}
        else:
            n7 = f"??_7{cls}@@6B@"
            tv = self.name_vas(n7)
        T = {"n7": n7, "tva": None, "p": None, "row": "no ??_7 name", "acc": False, "storers": [], "slots": [], "rt": 0,
             "rslots": [], "why": None}
        if len(tv) != 1:
            T["row"] = f"??_7 retail VAs {len(tv)}"
            return T
        T["tva"] = tva = next(iter(tv))
        T["rt"] = s.rt_slots(tva)
        T["rslots"] = [self.u32(tva + 4 * k) for k in range(T["rt"])]
        if n7 is None:
            return T
        cls = n7[4:-3]
        if tva in s.sy_name.get(n7, ()):
            T["row"], T["acc"] = "symbols.txt", True
        else:
            rs = [r for r in s.by_row_va.get(tva, ()) if r["name"] == n7]
            T["row"] = "; ".join(f"symbols_pin.txt:{r['line']} {r['tag']} {r['status']}"
                                 + (f" fails {','.join(r['fails'])}" if r["fails"] else "") for r in rs) or "no row"
            T["acc"] = any(r["status"] in pin_rows.ACCEPTED_STATUS and not r["fails"] for r in rs)
        ps = sorted(s.byname.get(n7, ()))
        if len(ps) == 1:
            T["p"] = p = ps[0]
            T["slots"] = s.vt_slots(p, tva)
            T["why"] = s.vptr_why(n7, p, tva) or "pass"
        for e in sorted(s.vptr_evid().get(tva, set()), key=lambda e: (e[1], e[2] or 0)):
            if e[0] == n7 and any(m.startswith(tuple(x + cls for x in OWNP)) for m in s.pubs.get(e[1], ())):
                v, m, _bad = s.accepted_of(e[1])
                T["storers"].append((m or sorted(s.pubs[e[1]])[0], v if v is not None else e[2]))
        return T


def triple(lk, T, cls, off, va):
    """(i), (ii), (iii), (iv) for one (class, offset, VA) -> dict. T9.c5: c4 (iv) and fold (the class's own public at
    a proto fold slot target, or None)."""
    s = lk.s
    r = {"cls": cls, "off": off, "va": va, "n7": T["n7"], "tva": T["tva"], "c4": True, "c4d": "", "fold": None}
    r["c1"] = bool(T["acc"] and T["storers"])
    r["c1d"] = (f"{T['n7']} {hx(T['tva']) if T['tva'] else '-'} {T['row']}; class V why {T['why']}; own storers "
                + (", ".join(f"{m} {hx(v)}" for m, v in T["storers"]) or "none"))
    r["c2"] = bool(T["slots"]) and len(T["slots"]) == T["rt"]
    r["c2d"] = f"proto {len(T['slots'])} retail {T['rt']}"
    r["c3"], r["c3d"], r["pub"] = False, "", None
    k = off // 4 if off is not None else None
    if k is None:
        r["c3d"] = "offset unknown"
        return r
    if k < len(T["rslots"]) and va is not None and T["rslots"][k] != va:
        r["c3d"] = f"retail slot +{off:02X} is {hx(T['rslots'][k])}, not the target"
        return r
    if k >= len(T["slots"]):
        r["c3d"] = f"no proto slot +{off:02X}"
        return r
    pv = T["slots"][k][0]
    pubs = sorted(s.pubs.get(pv, ()))
    own = T["n7"][4:-5] if T["n7"] else cls  # ??_7X@@6B@ -> X
    if len(pubs) != 1:
        held = sorted({v for n in pubs for v in lk.name_vas(n)} - {va})
        r["c3d"] = (f"proto slot target has {len(pubs)} publics" + (f" ({', '.join(pubs[:3])})" if pubs else "")
                    + (f"; held at {', '.join(hx(v) for v in held)}" if held else ""))
        mine = [n for n in pubs if pub_cls(n) == own]
        if len(pubs) > 1 and len(mine) == 1 and va is not None:
            r["fold"] = mine[0]
            r["c3d"] += f"; own public {mine[0]}"
        return r
    r["pub"] = pubs[0]
    other = sorted(lk.name_vas(pubs[0]) - {va})
    r["c3"] = not other
    r["c3d"] = f"public {pubs[0]}" + (f" held at {', '.join(hx(v) for v in other)}" if other else " unique")
    base = pub_cls(pubs[0])
    if base and base != own:  # (iv), T9.c5 (C0364): inherited slot -> the base's accepted table at the same offset
        B = lk.tab(base)
        bv = B["rslots"][k] if k < len(B["rslots"]) else None
        r["c4"] = bool(B["acc"] and bv == va)
        an = lk.acc_names(bv) if bv is not None else []
        r["c4d"] = (f"inherited from {base}: {B['n7']} {hx(B['tva']) if B['tva'] else '-'} "
                    + ("accepted" if B["acc"] else f"not accepted ({B['row']})")
                    + (f", retail +{off:02X} {hx(bv)}" if bv is not None else f", no retail +{off:02X}")
                    + (" equals the target" if bv == va else " differs from the target")
                    + (f"; accepted at {hx(bv)}: {', '.join(n for n, _w in an)}" if an and bv != va else ""))
    else:
        r["c4d"] = "own class" if base else "no class in public"
    return r


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--clone", help="T9.c5 plants: a folder name under game_dir (tools/inclone.py)")
    ap.add_argument("--build", help="T9.c5 plants: the clone's built objects, clone-relative (build.py --out)")
    a = ap.parse_args()
    s = pin_rows.state(None)
    lk = Look(s)
    tg, want = targets()
    lines, res = [], []
    for i, t in enumerate(tg, 1):
        if i % 25 == 0:
            print(f"PROGRESS: targets {i}/{len(tg)}", flush=True)
        trs, notes = [], []
        for cls, off in t["need"]:
            T = lk.tab(cls)
            if off is None and t["va"] is None and cls in NOTE_METHOD:
                ks = [k for k, (pv, _rv) in enumerate(T["slots"])
                      if any(n.startswith(NOTE_METHOD[cls]) for n in s.pubs.get(pv, ()))]
                off = 4 * ks[0] if len(ks) == 1 else None
                notes.append(f"{cls}: offset from pool_notes' method {NOTE_METHOD[cls]} ({len(ks)} slots)")
            if off is None:
                ks = [k for k, v in enumerate(T["rslots"]) if v == t["va"]] if t["va"] is not None else []
                if not ks:
                    notes.append(f"{cls}: VA not in its retail table" if T["tva"] else f"{cls}: {T['row']}")
                    trs.append(triple(lk, T, cls, None, t["va"]))
                for k in ks:
                    trs.append(triple(lk, T, cls, 4 * k, t["va"]))
            else:
                va = t["va"]
                if va is None and off // 4 < len(T["rslots"]):
                    va = T["rslots"][off // 4]
                trs.append(triple(lk, T, cls, off, va))
        tvas = {r["va"] for r in trs if r["va"] is not None}
        if t["va"] is None:
            assert len(tvas) <= 1, f"no-VA target resolves to {sorted(tvas)}"
            t["va"] = next(iter(tvas), None)
        va = t["va"]
        an = lk.acc_names(va) if va is not None else []
        good = sorted({r["pub"] for r in trs if r["c1"] and r["c2"] and r["c3"] and r["c4"]})
        inh = sorted({r["pub"] for r in trs if r["c1"] and r["c2"] and r["c3"] and not r["c4"]})
        if an:
            v, why = "already-named", "; ".join(f"{n} ({w})" for n, w in an)
        elif len(good) == 1:
            v, why = "d140", good[0]
        elif not good and inh:
            v, why = "inherited-differs", ", ".join(inh) + " fails (iv); " + "; ".join(
                r["c4d"] for r in trs if r["pub"] in inh and not r["c4"]) + (f"; name function_{va:08X}" if va else "")
        else:
            fails = []
            for r in trs:
                f = [c for c, k in (("i", "1"), ("ii", "2"), ("iii", "3"), ("iv", "4")) if not r["c" + k]]
                fails.append(f"{r['cls']}{'+%02X' % r['off'] if r['off'] is not None else ''} fails ({','.join(f)})")
            if len(good) > 1:
                fails.append("passing triples disagree: " + ", ".join(good))
            v, why = "retail-only", ("; ".join(fails) or "no triple") + (f"; name function_{va:08X}" if va else "")
        t.update(verdict=v, why=why, trs=trs, notes=notes, rows=lk.rows_at(va) if va is not None else [])
        res.append(t)
    # a target whose VA another target holds too (S8's no-VA needs resolve to listed VAs): say so; a d140 name proposed
    # at two VAs would fail name-two-vas: demote both
    byva = defaultdict(list)
    for t in res:
        if t["va"] is not None:
            byva[t["va"]].append(t)
    for t in res:
        t["same"] = [f"{o['kind']} {o['src']}#{res.index(o) + 1}" for o in byva.get(t["va"], ()) if o is not t]
    names = defaultdict(set)
    for t in res:
        if t["verdict"] == "d140":
            names[t["why"]].add(t["va"])
    for t in res:
        if t["verdict"] == "d140" and len(names[t["why"]]) > 1:
            t["verdict"], t["why"] = "retail-only", (f"{t['why']} proposed at {len(names[t['why']])} VAs "
                                                     f"({', '.join(hx(v) for v in sorted(names[t['why']]))}); "
                                                     f"name function_{t['va']:08X}")
    for t in res:  # T9.c5 item 2: why the func route does not already name a d140 target
        t["route"] = lk.func_route(t["why"], t["va"]) if t["verdict"] == "d140" else None
    # T9.c5 item 3: retail-only targets whose (i),(ii)-passing triple fails only (iii) on a proto fold holding the
    # class's own public: plant those publics as fold-alias rows at the VA in a clone, one group per VA
    groups = {}
    for t in res:
        fp = sorted({r["fold"] for r in t["trs"] if r["c1"] and r["c2"] and not r["c3"] and r["fold"]})
        if t["verdict"] == "retail-only" and fp:
            groups.setdefault(t["va"], fp)
            t["plant"] = fp
    plant = {}
    if groups:
        if not (a.clone and a.build):
            print(f"slots: {len(groups)} fold-alias plant groups need a clone: PY tools/inclone.py config <name> on a git "
                  f"clone at <game_dir>/<name>, PY tools/inclone.py <name> -- {{PY}} tools/build.py --src src --out <dir>,"
                  f" then rerun with --clone <name> --build <dir>")
            return 2
        plant = plants(lk, a.clone, a.build, groups)
        for t in res:
            if t.get("plant") and t["verdict"] == "retail-only":
                rs = [plant[(t["va"], n)] for n in t["plant"]]
                t["verdict"] = "fold-alias-admitted" if all(x.startswith("admitted") for x in rs) else "fold-alias-refused"
                t["why"] = "; ".join(f"{n} {x}" for n, x in zip(t["plant"], rs))
    # every S8 VA evaluated
    for kind in ("override", "boundary"):
        got = [t for t in res if t["kind"] == kind]
        assert len(got) == want[kind][0], f"{kind}: {len(got)} evaluated, S8 says {want[kind][0]}"
        assert all("verdict" in t for t in got)
    cnt = Counter(t["verdict"] for t in res)
    assert sum(cnt.values()) == len(res)
    item4 = va_573cd(lk)
    write_md(lk, res, want, cnt, plant, item4)
    for t in res:
        for r in t["trs"]:
            print(f"{t['kind']} {hx(t['va']) if t['va'] else 'no-VA'} {r['cls']} "
                  f"{'+%02X' % r['off'] if r['off'] is not None else '+?'} i={int(r['c1'])} ii={int(r['c2'])} "
                  f"iii={int(r['c3'])} iv={int(r['c4'])} {r['c3d']}" + (f" (iv: {r['c4d']})" if r["c4d"] else ""))
        print(f"  -> {t['verdict']}: {t['why']}" + (f" · func route: {t['route']}" if t.get("route") else ""))
    for x in item4:
        print(f"0x000573CD: {x}")
    if plant:
        rs = [x for k, x in plant.items() if k not in ("control", "other")] + [plant["control"][1]]
        ok = sum(x.startswith("admitted") for x in rs)
        print(f"plants {len(rs)} admitted {ok} refused {len(rs) - ok}")
        (cv, cn), cr = plant["control"]
        print(f"control {hx(cv)} {cn}: {cr}")
        for x in plant.get("other", ()):
            print(f"plant other-row fail: {x}")
    print(f"targets {len(res)}")
    for k in VERDICTS:
        print(f"verdict {k} {cnt.get(k, 0)}")
    return 0


def control(lk, groups, va):
    """Wrong-name control: a public of group va's class from a different proto fold (2+ publics), planted alone at va
    (plants() passes the first VA whose own public was admitted) -> (VA, name)."""
    s = lk.s
    own = groups[va][0]
    cls, pv = pub_cls(own), sorted(s.byname[own])[0]
    for n in sorted(s.byname):
        if pub_cls(n) == cls and n != own and n.startswith("?") and not lk.name_vas(n):  # held nowhere: no dup fail
            ps = sorted(s.byname[n])
            if len(ps) == 1 and ps[0] != pv and len(s.pubs.get(ps[0], ())) > 1 and s.procs.get(ps[0]):
                return va, n
    raise SystemExit(f"slots: no control public for {cls}")


def plants(lk, clone, build, groups):
    """Each group (and the control alone) appended as fold-alias rows to the clone's config/retail/symbols_pin.txt (the
    file's own eol), `pin_rows.py --build` run there through inclone, the file's bytes restored. A row is admitted when no
    fail line names its pin line; fail lines absent from the unplanted baseline on other rows are reported too.
    -> {(VA, name): 'admitted' | 'refused <fails>', 'control': ((VA, name), result)}."""
    import public_walk as pw  # tools/, on sys.path
    pin = pw.GD / clone / "config" / "retail" / "symbols_pin.txt"
    if not pin.is_file():
        raise SystemExit(f"slots: no clone pin file; PY tools/inclone.py config {clone} on a git clone first")
    orig = pin.read_bytes()
    olines = orig.splitlines(keepends=True)
    lnum = re.compile(r"symbols_pin\.txt:\d+:")

    def run(rows):
        """-> (fail lines, planted rows' 1-based line numbers, replaced boundary_ name or None). A boundary_<VA> row at
        the group's VA is replaced in place (C0426, slots.md item 5), each planted row keeping that line's eol; else
        the rows are appended with the file's last eol."""
        at = None
        if rows:
            v = rows[0][0]
            at = next((i for i, ln in enumerate(olines)
                       if ln.startswith(f"{hx(v)} ".encode()) and f" boundary_{v:08X} ".encode() in ln), None)
        pos = at if at is not None else len(olines)
        eol = (olines[pos] if at is not None else olines[-1])
        eol = b"\r\n" if eol.endswith(b"\r\n") else b"\n"
        body = [(f"{hx(v)} func {('0x%X' % lk.gsize[v]) if lk.gsize.get(v) else '-'} {n} {FOLD_TAG} disasm-verified"
                 ).encode() + eol for v, n in rows]
        new = olines[:pos] + body + olines[pos + (1 if at is not None else 0):]
        if at is None and olines and not olines[-1].endswith(b"\n"):
            raise SystemExit("slots: clone pin file lacks a final eol")
        try:
            pin.write_bytes(b"".join(new))
            p = subprocess.run([sys.executable, str(REPO / "tools" / "inclone.py"), clone, "--", "{PY}",
                                "tools/pin_rows.py", "--build", build], capture_output=True, text=True,
                               encoding="utf-8", errors="replace")
        finally:
            pin.write_bytes(orig)
        fl = [ln for ln in p.stdout.splitlines() if ln.startswith("FAIL ")]
        summ = next((ln for ln in p.stdout.splitlines() if ln.startswith("pin-row: ") and " rows, " in ln), None)
        if summ is None:
            raise SystemExit(f"slots: pin_rows run gave no summary (rc {p.returncode}): {p.stdout[-300:]} {p.stderr[-300:]}")
        bnd = olines[at].split()[3].decode() if at is not None else None
        return fl, [pos + 1 + j for j in range(len(rows))], bnd

    base = {lnum.sub("symbols_pin.txt:N:", ln) for ln in run([])[0]}
    out, jobs = {}, [(v, [(v, n) for n in ns]) for v, ns in sorted(groups.items())] + [("control", None)]
    for i, (key, rows) in enumerate(jobs, 1):
        print(f"PROGRESS: plant groups {i}/{len(jobs)}", flush=True)
        if rows is None:  # the control, at the first VA whose own public was admitted (else the first group's VA)
            cv = next((k[0] for k, x in sorted(out.items()) if x.startswith("admitted")), min(groups))
            rows = [control(lk, groups, cv)]
        fl, nums, bnd = run(rows)
        tags = [f"symbols_pin.txt:{k}:" for k in nums]
        new = [ln for ln in fl if any(tg in ln for tg in tags) or lnum.sub("symbols_pin.txt:N:", ln) not in base]
        for (v, n), tag in zip(rows, tags):
            mine = sorted({ln.split(tag, 1)[1].split(" (", 1)[0].strip() for ln in new if tag in ln})
            res = ("admitted" if not mine else "refused " + ", ".join(mine)) + (f" (replacing {bnd} in place)" if bnd
                                                                                else "")
            if key == "control":
                out["control"] = ((v, n), res)
            else:
                out[(v, n)] = res
        other = [ln for ln in new if not any(tg in ln for tg in tags)]
        if other:
            out.setdefault("other", []).extend(f"{key if key == 'control' else hx(key)}: {ln[:160]}" for ln in other)
    return out


def va_573cd(lk):
    """T9.c5 item 4: 0x000573CD's rows and matched_set entry; every ??_7 table (symbols.txt or pin rows) whose retail
    slots point at 0x000573CD or 0x000CB0D1, with its offsets and the classes whose code stores it (vptr_evid)."""
    s, out = lk.s, []
    va = 0x000573CD
    out.append("rows " + ("; ".join(lk.rows_at(va)) or "none") + "; symbols.txt " + (", ".join(sorted(s.sy_va.get(va, ())))
                                                                                     or "none")
               + "; matched_set.toml " + (", ".join(sorted(lk.mva.get(va, ()))) or "absent"))
    n7s = sorted({n for n in s.sy_name if n.startswith("??_7")} | {n for n in s.by_row_name if n.startswith("??_7")})
    ev = s.vptr_evid()
    for c in ("AirplaneCam", "ShootingCam", "SwampCamera"):
        T = lk.tab(c)
        out.append(f"{T['n7']} {hx(T['tva']) if T['tva'] else '-'} ({T['row']}): retail +28 "
                   + (hx(T["rslots"][10]) if len(T["rslots"]) > 10 else "none")
                   + (f", proto +28 publics {', '.join(sorted(s.pubs.get(T['slots'][10][0], ())))}"
                      if len(T["slots"]) > 10 else ", no proto +28") + f"; slots proto {len(T['slots'])} retail {T['rt']}")
    r = triple(lk, lk.tab("ShootingCam"), "ShootingCam", 0x28, va)  # (iv)'s teeth on C0364's instance
    out.append(f"(iv) on ShootingCam+28 -> {hx(va)}: i/ii/iii/iv {int(r['c1'])}/{int(r['c2'])}/{int(r['c3'])}/"
               f"{int(r['c4'])} ({r['c3d']}; {r['c4d']}); already-named first (D152): "
               + (", ".join(f"{n} ({w})" for n, w in lk.acc_names(va)) or "no accepted name"))
    for want in (0x000573CD, 0x000CB0D1):
        for n7 in n7s:
            for tva in sorted(lk.name_vas(n7)):
                ks = [k for k in range(s.rt_slots(tva)) if lk.u32(tva + 4 * k) == want]
                if not ks:
                    continue
                st = sorted({m for e in ev.get(tva, ()) for m in s.pubs.get(e[1], ())
                             if m.startswith(tuple(x for x in OWNP))})
                out.append(f"{hx(want)} in {n7} {hx(tva)} at " + ", ".join(f"+{4 * k:02X}" for k in ks)
                           + "; stored by " + (", ".join(st) or "none in vptr_evid"))
    return out


def pin_line(t, r, size):
    return (f"{hx(t['va'])}\t{r['pub']}\tfunc\tproto-pdb-public+retail-disasm\tevidence-found\t"
            f"compiler_pin.md:<NNN> ### Hand pins (7.4 T16)")


def bullet(t, trs, size, bnd):
    r = trs[0]
    sz = f"size 0x{size:X}" if size else "size unknown: no derived/ghidra functions.jsonl entry, no sized pin row"
    parts = [f"retail {x['n7']} {hx(x['tva'])} slot {x['off'] // 4} (+0x{x['off']:02X})" for x in trs]
    return (f"- `{r['pub']}` {hx(t['va'])} ({sz}; D140): " + "; ".join(parts) + f"; slot counts {trs[0]['c2d']}; "
            + trs[0]["c1d"].split("own storers ", 1)[1].join(("vptr store by ", ""))
            + (f"; replaces {bnd} (C0426)" if bnd else "") + ".")


def write_md(lk, res, want, cnt, plant, item4):
    P = []
    a = P.append
    a("# 7.4 T9.c1/T9.c5 slot targets: D140, inherited-differs, fold-alias or retail-only (V7.4-S8, V7.4-S9)")
    a("")
    a("Generated by slots.py (this folder; run from a scratch copy, see its docstring). D140's conditions: (i) ??_7 row")
    a("accepted and stored by the class's own ctor/dtor (vptr_evid), (ii) proto slots = retail slots, (iii) one proto")
    a("public at the slot target, held at no other retail VA; T9.c5 adds (iv) (C0364): a public of another class needs")
    a("that base's accepted table to hold the same retail VA at the same offset. already-named first (D152). Names, VAs,")
    a("counts only (D46).")
    a("")
    a("## Counts")
    a("")
    left = cnt.get("retail-only", 0)
    a(f"- T9.c5: d140 {cnt.get('d140', 0)}, inherited-differs {cnt.get('inherited-differs', 0)}, fold-alias admitted "
      f"{cnt.get('fold-alias-admitted', 0)}, fold-alias refused {cnt.get('fold-alias-refused', 0)}, retail-only left "
      f"{left}, already-named {cnt.get('already-named', 0)} (targets {len(res)}; T9.c1 was d140 153, retail-only 22, "
      f"already-named 2)")
    for kind in ("override", "boundary", "t19"):
        ts = [t for t in res if t["kind"] == kind]
        c = Counter(t["verdict"] for t in ts)
        a(f"- {kind}: targets {len(ts)}" + (f" (S8 {want[kind][0]}, S8 rows freed {want[kind][1]})" if kind in want else "")
          + "; " + ", ".join(f"{k} {c.get(k, 0)}" for k in VERDICTS))
    dv = {}
    for t in res:
        if t["va"] is not None:
            dv.setdefault(t["va"], t["verdict"])
    a(f"- distinct target VAs {len(dv)} (targets without a VA {sum(1 for t in res if t['va'] is None)}): "
      + ", ".join(f"{k} {Counter(dv.values()).get(k, 0)}" for k in VERDICTS))
    a(f"- all: targets {len(res)}; " + ", ".join(f"{k} {cnt.get(k, 0)}" for k in VERDICTS))
    a("- rows per verdict (S8 blocks/freed columns, distinct row VAs; freed = freed by that one target alone):")
    for k in VERDICTS:
        ts = [t for t in res if t["verdict"] == k]
        b = set().union(*[set(t["blocks"]) for t in ts]) if ts else set()
        f = set().union(*[set(t["freed"]) for t in ts]) if ts else set()
        a(f"  - {k}: blocks {len(b)}, freed {len(f)}" + (f" ({' '.join(hx(v) for v in sorted(f))})" if f else ""))
    fails = Counter()
    for t in res:
        if t["verdict"] == "retail-only":
            for r in t["trs"]:
                for c in ("1", "2", "3", "4"):
                    if not r["c" + c]:
                        fails[c] += 1
    a(f"- retail-only triples failing (i) {fails['1']}, (ii) {fails['2']}, (iii) {fails['3']}, (iv) {fails['4']} (a "
      f"triple may fail several)")
    a("")
    a("## Condition (iv): every triple whose proto public belongs to another class (T9.c5)")
    a("")
    a("Form: target VA verdict · class+off pass/fail · (iv) detail.")
    a("")
    for t in res:
        for r in t["trs"]:
            if r["pub"] and r["c4d"].startswith("inherited"):
                a(f"- {hx(t['va'])} {t['verdict']} · {r['cls']}+{r['off']:02X} {r['pub']} (iv) "
                  f"{'pass' if r['c4'] else 'FAIL'} ({'i-iii pass' if r['c1'] and r['c2'] and r['c3'] else 'i-iii fail'})"
                  f" · {r['c4d']}")
    a("")
    a("## Fold-alias plants (T9.c5 item 3)")
    a("")
    a(f"Rows `0x<VA> func <size> <public> {FOLD_TAG} disasm-verified` appended to a scratch clone's")
    a("config/retail/symbols_pin.txt, one group per target VA (the control alone), `pin_rows.py --build` run there through")
    a("tools/inclone.py; admitted = no fail line names the planted row; fail lines new against the unplanted baseline on")
    a("other rows listed below. The clone is deleted after the run.")
    a("")
    if plant:
        rs = [x for k, x in plant.items() if k not in ("control", "other")] + [plant["control"][1]]
        ok = sum(x.startswith("admitted") for x in rs)
        a(f"- plants {len(rs)} admitted {ok} refused {len(rs) - ok}")
        for k in sorted(x for x in plant if x not in ("control", "other")):
            a(f"- {hx(k[0])} {k[1]}: {plant[k]}")
        (cv, cn), cr = plant["control"]
        a(f"- control (a public of the same class from a different proto fold) {hx(cv)} {cn}: {cr}")
        for x in plant.get("other", ()):
            a(f"- other-row fail: {x}")
    else:
        a("- no target qualified")
    a("")
    a("## 0x000573CD (T9.c5 item 4)")
    a("")
    for x in item4:
        a(f"- {x}")
    a("")
    a("## d140: proposed pin_hand lines (TAB-separated) and compiler_pin.md bullets (not written to config/)")
    a("")
    done = set()
    for t in res:
        if t["verdict"] != "d140" or t["va"] in done:
            continue
        done.add(t["va"])
        trs = [r for r in t["trs"] if r["c1"] and r["c2"] and r["c3"] and r["c4"]]
        size = lk.gsize.get(t["va"]) or next((r["size"] for r in lk.s.by_row_va.get(t["va"], ()) if r.get("size")), None)
        bnd = next((ln.split()[1] for ln in t["rows"] if ln.split()[1].startswith("boundary_")), None)
        a(f"- {t['kind']} {hx(t['va'])}: `{pin_line(t, trs[0], size)}`")
        a("  " + bullet(t, trs, size, bnd))
        a(f"  func route at the VA without a row (T9.c5 item 2): {t['route']}")
    a("")
    a("## Can a plain `function_<VA>` serve a vtable slot at relink? (item 4)")
    a("")
    a("No. Our object's vtable slot is a DIR32 to the member symbol its class declaration emits: a declared override")
    a("emits its decorated name `?M@X@@...`, an undeclared one leaves the base's default in the slot (C0297, C0300:")
    a("undeclared -> `.rdata digest`, declared but unnamed in retail -> `does not resolve by name`). relink resolves")
    a("our undefined externals by exact name only: Ghidra's applied tables (`relink.py:798-805` `_our_names`), then")
    a("symbols_pin.txt (`relink.py:1470-1478`, refusal `external <nm> does not resolve by name`). No alias,")
    a("`/alternatename` or emitter map turns a decorated member into another row's name, and nothing in tools/ or")
    a("config/ treats the `function_` prefix specially (retriever-code, T9.c1). An undecorated `function_<VA8>` row")
    a("names the retail VA for the census and the cut, but no C++ vtable of ours ever references it: the slot still")
    a("fails relink exactly as an unnamed or `boundary_` slot does. What can serve a slot is a row carrying the")
    a("decorated member name our object emits: D140's proto public (the d140 rows here), or a class-qualified")
    a("`X::function_<VA>` member (R915 left it unbuilt; it needs a declaration the PDB lacks, D78), which is its own")
    a("item. Retail-only targets therefore stay relink walls for the rows they block whatever name they take.")
    a("")
    a("## Boundary targets: the existing row and what changes before a name lands (item 5)")
    a("")
    a("d140: the `boundary_<VA>` row (tag `retail-disasm+cut-boundary`, status boundary) is replaced in place by the")
    a("named row at the same VA and size, tag `proto-pdb-public+retail-disasm` disasm-verified, with its pin_hand.txt")
    a("line and compiler_pin.md bullet (C0116, C0405; precedent 6.5 T16 `?Message@HannahMain` 0x0002AB43 replacing")
    a("boundary_0002AB43, C0426 'remove boundary_<va> rows at slot VAs first'); symbols_pin.txt and pin_hand.txt are")
    a("locked inputs, so the delink cut hash is rebound in the same landing (6.5 T7: delink_cut.sha256, verifier.sha256,")
    a("pin_hand.txt; C0081 for the pin check). retail-only: a `function_<VA>` in place of `boundary_<VA>` changes no")
    a("relink outcome (both undecorated; C0300 `.rdata digest` stays). Note: the brief's C0256 is today's g_swamp entry;")
    a("C0426's '(C0256)' pointer predates the renumbering.")
    a("")
    for t in res:
        if t["kind"] == "boundary" or (t["kind"] != "override" and any("boundary_" in x for x in t["rows"])):
            b = [x for x in t["rows"] if "boundary_" in x]
            a(f"- {hx(t['va'])} {t['verdict']}: " + ("; ".join(b) or "no boundary_ row")
              + (f" -> {t['why']}" if t["verdict"] == "d140" else ""))
    a("")
    a("## Every target")
    a("")
    a("Form: kind VA verdict: reason · triples `class+off i/ii/iii/iv (iii detail; counts; iv detail)` · func route (d140)"
      " · rows at the VA · S8 blocks/freed.")
    a("")
    for t in res:
        tri = " · ".join(f"{r['cls']}{'+%02X' % r['off'] if r['off'] is not None else '+?'} "
                         f"{int(r['c1'])}/{int(r['c2'])}/{int(r['c3'])}/{int(r['c4'])} ({r['c3d']}; {r['c2d']}"
                         + (f"; {r['c4d']}" if r["c4d"].startswith("inherited") else "") + ")" for r in t["trs"])
        if t.get("route"):
            tri += f" · func route {t['route']}"
        tb = sorted({(r["n7"], r["tva"]) for r in t["trs"] if r["n7"]}, key=lambda x: x[0])
        a(f"- {t['kind']} {hx(t['va']) if t['va'] else 'no-VA'} **{t['verdict']}**: {t['why']} · {tri}"
          + (" · notes " + "; ".join(t["notes"]) if t["notes"] else "")
          + " · tables " + (", ".join(f"{n} {hx(v) if v else '-'}" for n, v in tb) or "none")
          + " · rows " + ("; ".join(t["rows"]) or "none")
          + f" · blocks {len(t['blocks'])} freed {len(t['freed'])}" + (f" · {t['item']}" if t.get("item") else "")
          + (f" · same VA as {', '.join(t['same'])}" if t["same"] else ""))
    a("")
    a("## Table condition (i) detail")
    a("")
    seen = {}
    for t in res:
        for r in t["trs"]:
            seen.setdefault(r["cls"], r["c1d"])
    for c in sorted(seen):
        a(f"- {c}: {seen[c]}")
    (HERE / "slots.md").write_text("\n".join(P) + "\n", encoding="utf-8")


if __name__ == "__main__":
    sys.exit(main())
