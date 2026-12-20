"""9.3 T9.c2 stray-address census (one-time, read-only on retail): in every matched function, each 4-byte imm or
disp operand of the retail bytes whose value lies in the XBE image [base, base + sizeOfImage) and has no relocation
at that offset in our BUILT object. Expected 0. The decompathon_xbox_9.2.1.md borrow 4 probe.

Why the built object, not the delinked one: the question is whether our source hard-codes an image address. The gate
(D123) compares bytes after applying our object's relocations; a literal address in our source yields the same bytes
with no relocation and passes. The delinked object's relocations come from Ghidra's references and answer a
different question (delink fidelity).
Matched: matched_set.is_done rows of derived/gate/last.json, symbol / unit / size from config/matched_set.toml.
Build: build.build(src/, <scratch>/build) as the gate builds (deleted after); a function is checked when its unit
built to exactly one object, its symbol is one function there, and the extent equals the listed size (as
byte_compare.compare); others are counted `not checked` with the reason.
Operands: proto_map.mask_proc `abs` masks (imm32 or disp32 in the image range; branch rel32 excluded), on the
retail bytes. A hit field that overlaps a relocation field at another offset is decoded data under a relocation (a
jump table read as code) and is counted apart, not a hit.
Hit class: real address = a memory displacement, or a value equal to a table function entry or a named symbol;
else a constant that happens to fall in range.
Known case: one value planted in memory (a copy of a matched function's bytes, an out-of-range imm32 with no
relocation set to an in-image value) must give exactly one new hit at that offset.
Prints VAs, names, counts only (D46). Exit 0 when it runs; the figure is the final RESULT line.
usage: plateau_9.3_stray.py [--scratch DIR]  (default <open phase run dir>/t9/c2/stray)
"""
import argparse
import shutil
import struct
import sys
import tomllib
from pathlib import Path

REPO = next(d for d in Path(__file__).resolve().parents if (d / "tools" / "build.py").is_file())
sys.path.insert(0, str(REPO / "tools"))
import build  # noqa: E402
import byte_compare  # noqa: E402
import call_align  # noqa: E402
import delink  # noqa: E402
import matched_set  # noqa: E402
import progress  # noqa: E402
import proto_map  # noqa: E402
import xbe_info  # noqa: E402
from iced_x86 import Decoder  # noqa: E402

MATCHED = REPO / "config" / "matched_set.toml"


def scan(buf, va, lo_img, hi_img, rel):
    """-> (hits [(off, value, is_disp)], overlapped) for abs masks of buf with no relocation at the field."""
    masks, _err = proto_map.mask_proc(buf, va, lo_img, hi_img)
    disp = set()
    d = Decoder(32, buf, ip=va)
    for ins in d:
        c = d.get_constant_offsets(ins)
        if c.has_displacement and c.displacement_size == 4:
            disp.add(ins.ip - va + c.displacement_offset)
    hits, over = [], 0
    for o, _n, k in masks:
        if k != "abs" or o in rel:
            continue
        if any(r != o and r < o + 4 and o < r + 4 for r in rel):
            over += 1
            continue
        hits.append((o, struct.unpack_from("<I", buf, o)[0], o in disp))
    return hits, over


def plant(buf, va, lo_img, hi_img, rel):
    """-> (offset, planted buf) for the first non-branch imm32 with no relocation and an out-of-image value."""
    d = Decoder(32, buf, ip=va)
    for ins in d:
        c = d.get_constant_offsets(ins)
        if c.has_immediate and c.immediate_size == 4 and not (ins.is_call_near or ins.is_jmp_near
                                                              or ins.is_jcc_short_or_near):
            o = ins.ip - va + c.immediate_offset
            v = struct.unpack_from("<I", buf, o)[0]
            if o not in rel and not lo_img <= v < hi_img:
                b = bytearray(buf)
                struct.pack_into("<I", b, o, lo_img + 0x1000)
                return o, bytes(b)
    return None


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--scratch", default=None, help="default: <open phase run dir>/t9/c2/stray")
    a = ap.parse_args(argv)
    scratch = Path(a.scratch).resolve() if a.scratch else delink._phase_run_dir() / "t9" / "c2" / "stray"
    try:
        pin, byname, _t, _xp, xb, x = byte_compare.setup(argparse.Namespace(symbols=None, xbe=None, config=None))
    except byte_compare.Refuse as e:
        sys.exit(f"byte_compare.setup: {e}")
    lo_img, hi_img = x["header"]["baseAddr"], x["header"]["baseAddr"] + x["header"]["sizeOfImage"]
    inp = progress.load(progress.LAST)
    done = {row["va"] for row in inp["last"].get("rows", []) if matched_set.is_done(row)}
    mset = {f["va"]: f for f in tomllib.loads(MATCHED.read_text(encoding="utf-8")).get("function", [])}
    fj = REPO / "derived" / "ghidra" / f"retail-{pin[:8]}" / "applied" / "functions.jsonl"
    entries = {int(f["entry"], 16) for f in delink.load_jsonl(fj)}
    names, _rows = call_align.table()
    named = set(names) | {v for vs in byname.values() for v in vs}
    print(f"matched (is_done) {len(done)}; in matched_set.toml {len(done & set(mset))}", flush=True)

    print("PROGRESS: stages 1/3", flush=True)
    bdir = scratch / "build"
    try:
        try:
            built = build.build(REPO / "src", bdir)
            failed = set()
        except build.BuildFailed as e:
            built, failed = e.built, {f["unit"] for f in e.failures}
        except build.Refuse as e:
            sys.exit(f"build: REFUSED {e}")
        objs = {}
        for b in built:
            objs.setdefault(b["unit"], []).append(b["obj"])
        print(f"built objects {len(built)}, failed units {len(failed)}", flush=True)

        print("PROGRESS: stages 2/3", flush=True)
        hits, over, checked, notc, plant_done, plant_ok = [], 0, 0, {}, None, None
        vas = sorted(done)
        for k, va in enumerate(vas):
            if k % 500 == 0:
                print(f"PROGRESS: functions {k}/{len(vas)}", flush=True)
            f = mset.get(va)
            if f is None:
                notc["not in matched_set.toml"] = notc.get("not in matched_set.toml", 0) + 1
                continue
            ol = objs.get(f["unit"], [])
            if len(ol) != 1:
                why = f"unit built to {len(ol)} objects"
                notc[why] = notc.get(why, 0) + 1
                continue
            data, c = byte_compare.load_obj(ol[0])
            cands = [y for y in c["symbols"].values() if y["name"] == f["symbol"] and byte_compare.is_func(y)]
            if len(cands) != 1:
                why = f"{len(cands)} function symbols in its object"
                notc[why] = notc.get(why, 0) + 1
                continue
            sec, lo, hi = byte_compare.extent(c, cands[0])
            if hi - lo != f["size"]:
                notc["extent != listed size"] = notc.get("extent != listed size", 0) + 1
                continue
            rel = {r["offset"] - lo for r in sec["relocs"] if lo <= r["offset"] < hi}
            off = xbe_info.va_to_off(x, va)
            buf = xb[off:off + f["size"]]
            h, ov = scan(buf, va, lo_img, hi_img, rel)
            checked += 1
            over += ov
            hits += [(va, f["symbol"], o, v, dp) for o, v, dp in h]
            if plant_done is None:
                p = plant(buf, va, lo_img, hi_img, rel)
                if p:
                    h2, _ = scan(p[1], va, lo_img, hi_img, rel)
                    new = {o for o, _v, _d in h2} - {o for o, _v, _d in h}
                    plant_done, plant_ok = (va, p[0]), new == {p[0]}
        print(f"PROGRESS: functions {len(vas)}/{len(vas)}", flush=True)
    finally:
        shutil.rmtree(bdir, ignore_errors=True)

    print("PROGRESS: stages 3/3", flush=True)
    if plant_done is None:
        print("known case: no plant site found -> FAIL")
    else:
        print(f"known case: planted in-image value at 0x{plant_done[0]:08X}+0x{plant_done[1]:X} -> exactly one new "
              f"hit there: {'PASS' if plant_ok else 'FAIL'}")
    print(f"checked {checked} of {len(done)}; not checked: "
          + (", ".join(f"{v} {k}" for k, v in sorted(notc.items())) or "0"))
    print(f"fields overlapping another relocation (data under a relocation, not hits): {over}")
    real = 0
    print("hits: VA+off | symbol | value | class")
    for va, sym, o, v, dp in hits:
        isreal = dp or v in entries or v in named
        real += isreal
        print(f"- 0x{va:08X}+0x{o:X} | {sym} | 0x{v:08X} | "
              f"{'real address' if isreal else 'constant in range'}{' (disp)' if dp else ''}")
    print(f"RESULT: stray-address hits {len(hits)} in {checked} checked matched functions (built objects); real "
          f"address {real}, constant in range {len(hits) - real}; not checked {sum(notc.values())}; known case "
          f"{'PASS' if plant_ok else 'FAIL'}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
