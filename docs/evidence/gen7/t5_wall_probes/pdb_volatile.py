"""7.3 T5.c1 P4: is `volatile` recorded on g_swamp or on any Swamp member in the prototype PDB?

Renders a type index fully (LF_MODIFIER attr bits const/volatile/unaligned, LF_POINTER attr isvolatile/isconst bits),
finds every S_GDATA32/S_LDATA32 (and *_ST) record named NAME in every stream, renders the Swamp fieldlist member
types, and counts volatile LF_MODIFIER / volatile LF_POINTER records in the whole TPI. Control: AllocateMemory's
PDB-typed volatile locals (C0146) must render volatile, or the method has no teeth (exit 1).
Usage: PY pdb_volatile.py [--name g_swamp] [--cls Swamp] [--control AllocateMemory]. Prints names/type text only.
"""
import argparse
import struct
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(REPO / "tools"))
import pdb_types as P  # noqa: E402
import vv_inputs  # noqa: E402
from pdb_info import read_streams  # noqa: E402

DATA_KINDS = {0x110C: "S_LDATA32", 0x110D: "S_GDATA32", 0x1007: "S_LDATA32_ST", 0x1008: "S_GDATA32_ST"}


def render(t, depth=0):
    """-> (text, volatile_found) for type index t, every modifier/pointer level shown with its raw attr."""
    if t < 0x1000:
        return f"prim{t:#x}", False
    leaf, b = P.recs[t]
    if leaf in (0x1001, 0x0001):  # LF_MODIFIER (32-bit / 16-bit TI)
        if leaf == 0x1001:
            ut, attr = struct.unpack_from("<IH", b, 0)
        else:
            attr, ut = struct.unpack_from("<HH", b, 0)
        inner, v = render(ut, depth + 1)
        vol = bool(attr & 2)
        return f"MODIFIER[{t:#x} attr={attr:#x} const={attr & 1} volatile={int(vol)}]({inner})", v or vol
    if leaf in (0x1002, 0x0002):  # LF_POINTER
        if leaf == 0x1002:
            ut, attr = struct.unpack_from("<II", b, 0)
        else:
            attr, ut = struct.unpack_from("<HH", b, 0)
        vol = bool(attr & (1 << 9))
        if depth > 3:
            return f"POINTER[{t:#x} attr={attr:#x} isvolatile={int(vol)}]->{P.tname(ut)}", vol
        inner, v = render(ut, depth + 1)
        return f"POINTER[{t:#x} attr={attr:#x} mode={(attr >> 5) & 7} isvolatile={int(vol)} " \
               f"isconst={(attr >> 10) & 1}]->{inner}", v or vol
    return f"{P.tname(t)}[{t:#x} leaf={leaf:#x}]", False


def data_syms(streams, name):
    want = name.encode()
    out = []
    for si, st in enumerate(streams):
        if not st:
            continue
        i = st.find(want)
        while i != -1:
            for kind, nameoff in ((0x110C, 14), (0x110D, 14), (0x1007, 15), (0x1008, 15)):
                q = i - nameoff
                if q < 0:
                    continue
                k = struct.unpack_from("<H", st, q + 2)[0]
                if k != kind:
                    continue
                if nameoff == 14 and st[i + len(want):i + len(want) + 1] != b"\0":
                    continue
                if nameoff == 15 and st[i - 1] != len(want):
                    continue
                ti, off, seg = struct.unpack_from("<IIH", st, q + 4)
                out.append((si, DATA_KINDS[kind], ti, seg, off))
            i = st.find(want, i + 1)
    return out


def members(cls):
    for ti, (leaf, b) in P.recs.items():
        if leaf not in (0x1504, 0x1505):
            continue
        cnt, prop, fl, der, vs = struct.unpack_from("<HHIII", b, 0)
        size, o = P.num(b, 16)
        n, _ = P.cstr(b, o)
        if n != cls or prop & 0x80:
            continue
        fb = P.recs[fl][1]
        o = 0
        while o < len(fb):
            if fb[o] >= 0xF0:
                o += fb[o] & 0xF
                continue
            lf = struct.unpack_from("<H", fb, o)[0]
            if lf == 0x150D:
                attr, t = struct.unpack_from("<HI", fb, o + 2)
                off, p = P.num(fb, o + 8)
                mn, o = P.cstr(fb, p)
                yield off, mn, t
            elif lf in (0x150F, 0x1510, 0x150E):
                _, o = P.cstr(fb, o + 8)
            elif lf == 0x1511:
                attr = struct.unpack_from("<H", fb, o + 2)[0]
                p = o + 8 + (4 if (attr >> 2) & 7 in (4, 6) else 0)
                _, o = P.cstr(fb, p)
            elif lf == 0x1400:
                _, o = P.num(fb, o + 8)
            elif lf == 0x1409:
                o += 8
            else:
                print(f"  ?leaf {lf:#x}; stop")
                return
        return


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--name", default="g_swamp")
    ap.add_argument("--cls", default="Swamp")
    ap.add_argument("--control", default="AllocateMemory")
    a = ap.parse_args()
    pdb = vv_inputs.input_path("prototype_dir", "default.pdb", vv_inputs.load_config(None))
    streams = read_streams(pdb.read_bytes())["streams"]
    P.load_tpi(streams)

    print("== control: locals of", a.control)
    teeth = False
    for p in P.locals(streams, a.control):
        for x in p["locals"]:
            txt, v = render(x["ti"])
            teeth |= v
            print(f"  {x['name']}: {txt} volatile={int(v)}")
    print(f"control volatile found: {teeth}")

    print("== data symbols named", a.name)
    gvol = False
    syms = data_syms(streams, a.name)
    for si, kind, ti, seg, off in syms:
        txt, v = render(ti)
        gvol |= v
        print(f"  stream {si} {kind} seg {seg} off {off:#x} ti {ti:#x}: {txt} volatile={int(v)}")
    print(f"{a.name}: {len(syms)} records, volatile anywhere: {gvol}")

    print("== members of", a.cls)
    mvol = 0
    for off, mn, t in members(a.cls):
        txt, v = render(t)
        mvol += v
        print(f"  {off:#x} {mn}: {txt} volatile={int(v)}")
    print(f"{a.cls} members with volatile: {mvol}")

    mods = [t for t, (lf, b) in P.recs.items() if lf == 0x1001 and struct.unpack_from("<H", b, 4)[0] & 2]
    mods16 = [t for t, (lf, b) in P.recs.items() if lf == 0x0001 and struct.unpack_from("<H", b, 0)[0] & 2]
    ptrs = [t for t, (lf, b) in P.recs.items() if lf == 0x1002 and struct.unpack_from("<I", b, 4)[0] & (1 << 9)]
    ptrs16 = [t for t, (lf, b) in P.recs.items() if lf == 0x0002 and struct.unpack_from("<H", b, 0)[0] & (1 << 9)]
    print(f"TPI records {len(P.recs)}: LF_MODIFIER volatile {len(mods)} (16-bit {len(mods16)}), "
          f"LF_POINTER isvolatile {len(ptrs)} (16-bit {len(ptrs16)})")
    for t in mods[:12]:
        print(f"  mod {render(t)[0]}")
    for t in ptrs[:12]:
        print(f"  ptr {render(t)[0]}")
    return 0 if teeth else 1


if __name__ == "__main__":
    sys.exit(main())
