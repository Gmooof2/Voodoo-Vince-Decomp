"""7.2 T3.c3 scratch: evidence class S (single-caller bss static named by reference-offset correspondence).

A data row (VA, N), N not ??_7/??_C@/__real@, status outside ACCEPTED_STATUS, is settled when every condition holds
(the first failing one is the refusal reason). Extent E = pin_rows.data_equal's bound (next proto public, next retail
table name, the PDB data type size when one).
  public-not-unique    N is one PDB public p
  va-two-names         no other table name at VA;  name-two-vas: N at no other VA
  not-bss              retail VA lies in a section's zero-fill tail (no raw bytes; else the byte route D102 applies)
  no-proto-ref         1+ proto .reloc location whose dword lies in [p, p+E)
  proto-ref-not-code   every such location inside a PDB proc
  proto-callers-N      all such locations in exactly one proc F_p
  caller-unnamed       F_p (any of its publics) has exactly one accepted retail VA F_r (symbols.txt or a passing pin row
                       of an ACCEPTED_STATUS); caller-ambiguous when 2+
  site-not-corresponding  each proto reference at F_p+o (target p+d) has a retail counterpart: the dword at F_r+o is a
                       zero-fill VA, else (equal abs-mask counts in F_p and F_r) the same-ordinal abs mask
  ref-va-differs       every counterpart equals VA+d
  retail-other-ref     a whole-image raw dword scan finds no value in [VA, VA+E) outside [F_r, F_r + size)
CLI: check_s.py -> writes result_s.txt beside itself (names, VAs, counts only: D46)."""
import struct
import sys
from collections import Counter, defaultdict
from array import array

import common
from common import pin_rows

OUT = common.HERE / "result_s.txt"
SKIP = ("??_7", "??_C@", "__real@")


class S:
    def __init__(self, s):
        self.s, img = s, s.img
        self.ptgt = defaultdict(list)  # proto target -> [reloc location]
        for loc in img.prelocs:
            b = img.pbytes(loc, 4)
            if b:
                self.ptgt[struct.unpack("<I", b)[0]].append(loc)
        self.zf = []  # retail zero-fill ranges
        for sec in img.x["sections"]:
            if sec["virtualSize"] > sec["rawSize"]:
                self.zf.append((sec["virtualAddr"] + sec["rawSize"], sec["virtualAddr"] + sec["virtualSize"]))
        self.rref = defaultdict(list)  # retail zero-fill value -> [locations], every byte alignment
        for sec in img.x["sections"]:
            raw = img.rbytes(sec["virtualAddr"], sec["rawSize"])
            if not raw:
                continue
            for k in range(4):
                n = (len(raw) - k) // 4
                a = array("I", raw[k:k + 4 * n])
                for i, val in enumerate(a):
                    if self.is_zf(val):
                        self.rref[val].append(sec["virtualAddr"] + k + 4 * i)

    def is_zf(self, v):
        return any(a <= v < e for a, e in self.zf)

    def extent(self, p, va):
        s = self.s
        import bisect
        i = bisect.bisect_right(s.pub_vas, p)
        b = [min(s.pub_vas[i] - p, pin_rows.EXT_CAP) if i < len(s.pub_vas) else pin_rows.EXT_CAP]
        j = bisect.bisect_right(s.tab_sorted, va)
        if j < len(s.tab_sorted):
            b.append(s.tab_sorted[j] - va)
        sizes = set()
        for ti in s.dtypes.get(p, ()):
            try:
                sizes |= pin_rows.pdb_types.tsize(ti)
            except pin_rows.pdb_types.TypeSizeError:
                pass
        if len(sizes) == 1:
            b += sizes
        return max(1, min(b))

    def refs(self, p, ext):
        return sorted((loc, t) for t in range(p, p + ext) for loc in self.ptgt.get(t, ()))

    def check(self, va, n):
        s, img = self.s, self.s.img
        info = {}
        ps = sorted(s.byname.get(n, ()))
        if len(ps) != 1:
            return "public-not-unique", info
        p = ps[0]
        if (set(s.sy_va.get(va, ())) | {r["name"] for r in s.by_row_va.get(va, ())}) - {n}:
            return "va-two-names", info
        if (set(s.sy_name.get(n, ())) | {r["va"] for r in s.by_row_name.get(n, ()) if r.get("va") is not None}) - {va}:
            return "name-two-vas", info
        if not self.is_zf(va):
            return "not-bss", info
        ext = info["ext"] = self.extent(p, va)
        refs = self.refs(p, ext)
        if not refs:
            return "no-proto-ref", info
        procs = {common.proc_at(s, loc) for loc, _t in refs}
        if None in procs:
            return "proto-ref-not-code", info
        info["proto_callers"] = len(procs)
        if len(procs) != 1:
            return f"proto-callers-{min(len(procs), 3)}{'+' if len(procs) > 3 else ''}", info
        fp, fl = procs.pop()
        vas, names = set(), {}
        for x in s.pubs.get(fp, ()):
            for v in common.accepted_vas(s, x):
                vas.add(v)
                names[v] = x
        if not vas:
            return "caller-unnamed", info
        if len(vas) > 1:
            return "caller-ambiguous", info
        fr = vas.pop()
        fname = names[fr]
        rsize = common.retail_size(s, fname, fr, fl)
        info["caller"] = (fname, fr, rsize, len(refs))
        pb, rb = img.pbytes(fp, fl), img.rbytes(fr, rsize)
        if not rb:
            return "site-not-corresponding", info
        pm = [o for o, _w, k in pin_rows.mask_proc(pb, fp, img.plo, img.phi)[0] if k == "abs"]
        rm = [o for o, _w, k in pin_rows.mask_proc(rb, fr, img.rlo, img.rhi)[0] if k == "abs"]
        how = set()
        for loc, t in refs:
            o, d = loc - fp, t - p
            got = struct.unpack_from("<I", rb, o)[0] if o + 4 <= len(rb) else None
            if got is not None and self.is_zf(got) and o in rm:
                how.add("same-offset")
            elif o in pm and len(pm) == len(rm):
                got = struct.unpack_from("<I", rb, rm[pm.index(o)])[0]
                how.add("ordinal")
            else:
                return "site-not-corresponding", info
            if got != va + d:
                info["got"] = got
                return "ref-va-differs", info
        info["how"] = "+".join(sorted(how))
        other = [loc for v in range(va, va + ext) for loc in self.rref.get(v, ()) if not fr <= loc < fr + rsize]
        if other:
            info["other"] = len(other)
            return "retail-other-ref", info
        return None, info


def candidates(s):
    return [r for r in s.rows if "grammar" not in r["fails"] and r["kind"] == "data"
            and not r["name"].startswith(SKIP) and r["status"] not in pin_rows.ACCEPTED_STATUS]


def main(argv):
    s = common.state()
    c = S(s)
    cand = candidates(s)
    reasons, settled, bycaller = Counter(), [], defaultdict(list)
    for r in cand:
        why, info = c.check(r["va"], r["name"])
        reasons[why or "settled"] += 1
        if not why:
            settled.append((r, info))
            bycaller[info["caller"][1]].append(r["name"])
    nbss = sum(1 for r in cand if c.is_zf(r["va"]))
    freed, partial = common.freed_rows({r["va"] for r, _i in settled}, set(s.matched))
    lines = [f"class S candidates (data pin rows not ??_7/??_C@/__real@, status outside ACCEPTED_STATUS): {len(cand)}; "
             f"in retail zero-fill: {nbss}",
             f"settled {len(settled)}; refused " + ", ".join(f"{k} {n}" for k, n in sorted(reasons.items()) if k != "settled"),
             f"function rows freed (candidates.jsonl, only reloc fails, all provisional targets settled): {len(freed)}; "
             f"rows with a settled target still blocked by another: {partial}",
             f"callers with 2+ settled statics (swap-plant pairs): {sum(1 for v in bycaller.values() if len(v) > 1)}"]
    for fva, sym, lane in freed:
        lines.append(f"  freed 0x{fva:08X} {sym} {lane}")
    for r, info in sorted(settled, key=lambda t: t[0]["va"]):
        fn, fr, sz, k = info["caller"]
        lines.append(f"  settled 0x{r['va']:08X} {r['name']} ext 0x{info['ext']:X} caller {fn}@0x{fr:08X} refs {k} "
                     f"{info['how']}")
    for fr, ns in sorted(bycaller.items()):
        if len(ns) > 1:
            lines.append(f"  pair-caller 0x{fr:08X} " + " ".join(ns))
    out = "\n".join(lines) + "\n"
    OUT.write_text(out, encoding="utf-8")
    print("\n".join(lines[:4]) + f"\n... ({len(lines)} lines in {OUT.name})")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
