"""8.3 T2.c2 evidence (read-only; nothing applied): which link name our compiler emits for a non-public prototype record
(census_8.2.md C2 data records, C3 proc records) and what a table-plus-offset form means for the C6 XDK keys.

Parts (each prints its own block; findings in name_form.md beside this file):
  A trial compiles (cl 13.10 via msvc71.compile_one, the unit's flags + /I<src root>) on scratch copies under
    --scratch (deleted at the end): xbfont.cpp + a trial tail (static `g_CurrentFont` as the PDB types it, a stand-in
    `WordWrapCallback` calling the callee the retail delinked reloc names), and a trial inftrees.c (static `huft_build`
    and `inflate_trees_bits` with the PDB's LF_PROCEDURE signatures; stand-in bodies; inftrees' opt is "unknown", so
    the flags of its sibling inflate.obj). SwampWater.cpp compiled as it is (`D3D__RenderState[0x5C]`, row 0x00150229).
    Prints our COFF symbol (name, storage class, section) and the row's reloc to it; the same for the retail delinked
    object of the unit (derived/delink/retail-<sha8>/).
  B binding: byte_compare.resolve (the byte layer: OUR reloc symbol by exact name in the T5 applied tables, one VA) and
    candidates.resolve_target (the reloc check: the retail target VA inside an accepted symbols.txt/symbols_pin.txt row,
    member_extents applied), each on today's tables and on an in-memory row/name (nothing written).
  C split of the no-public/data-name keys with a record (census: 119) and no-public/static-func keys with a proc (17):
    record kind, unit language, file scope vs function-local, type resolvable in the TPI, name shared across proto VAs.
  D C6 keys: nearest XDK label below, offset from `_D3D__RenderState`, its pinned extent, each carrier site's operand
    form (capstone), both resolvers on the key.
Prints names, VAs, counts and offsets only (D46; ??_C@ names masked). Exit 0 when every part printed; 2 on a refused
input (the message names the command that rebuilds it).
Usage: name_form.py [--scratch DIR under .run/]
"""
import argparse
import bisect
import json
import shutil
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

REPO = next(p for p in Path(__file__).resolve().parents if (p / "tools" / "pin_rows.py").is_file())
sys.path.insert(0, str(REPO / "tools"))
import build  # noqa: E402
import byte_compare  # noqa: E402
import candidates  # noqa: E402
import coff_info  # noqa: E402
import msvc71  # noqa: E402
import naming_levers as nl  # noqa: E402
import name_sites  # noqa: E402
import pdb_info  # noqa: E402
import pdb_types  # noqa: E402
import pin_rows  # noqa: E402
import vv_inputs  # noqa: E402

WANT = {"no-public/data-name": 119, "no-public/static-func": 17}  # census_8.2.md C2 / C3 keys with a record
C6 = (0x00167678, 0x0016767C, 0x001676B8, 0x0016771C, 0x0016773C)
TABLE = "_D3D__RenderState"
CLS = {2: "external", 3: "static"}
CC = {0: "cdecl", 4: "fastcall", 7: "stdcall", 0xB: "thiscall"}
OPEN = {0x110F, 0x1110, 0x1146, 0x1147, 0x1103, 0x1102, 0x1104}  # PROC32 (+_ID), BLOCK32, THUNK32, WITH32
CLOSE = {0x0006, 0x114F}  # S_END, S_PROC_ID_END
DREC = {0x110D: ("S_GDATA32", False), 0x110C: ("S_LDATA32", False), 0x1008: ("S_GDATA32_ST", True),
        0x1007: ("S_LDATA32_ST", True)}
PREC = {0x1110: "S_GPROC32", 0x110F: "S_LPROC32"}

XBFONT_DECL = "    float GetScalingCode(const unsigned short* str) const;\n"
XBFONT_ADD = "    float GetTextWidth(const unsigned short*) const;  // TRIAL: callee named by the retail delinked reloc\n"
XBFONT_TAIL = """
// TRIAL (8.3 T2.c2, scratch copy only): g_CurrentFont = proto PDB S_LDATA32 in xbfont.obj, type const CXBFont*;
// WordWrapCallback = ?WordWrapCallback@@YAMG@Z (float(unsigned short)); stand-in body: the one data ref and the callee.
static const CXBFont* g_CurrentFont;
float WordWrapCallback(unsigned short c)
{
    return g_CurrentFont->GetTextWidth(&c);
}
"""
INFTREES = """/* TRIAL (8.3 T2.c2, scratch only): signatures = proto PDB LF_PROCEDURE 0xaaa6 / 0xaaa9 (inftrees.obj, cdecl);
   huft_build = S_LPROC32, inflate_trees_bits = S_GPROC32. Stand-in bodies: one call and parameter use only. */
#pragma auto_inline(off) /* TRIAL: keep the call (retail calls huft_build by REL32; /O1 inlined the stand-in) */
struct inflate_huft_s;
struct z_stream_s;
static int huft_build(unsigned int* b, unsigned int n, unsigned int s, const unsigned int* d, const unsigned int* e,
                      struct inflate_huft_s** t, unsigned int* m, struct inflate_huft_s* hp, unsigned int* hn,
                      unsigned int* v);
int inflate_trees_bits(unsigned int* c, unsigned int* bb, struct inflate_huft_s** tb, struct inflate_huft_s* hp,
                       struct z_stream_s* z)
{
    return huft_build(c, *bb, *bb, (const unsigned int*)c, (const unsigned int*)bb, tb, bb, hp, c, bb) + (z != 0);
}
static int huft_build(unsigned int* b, unsigned int n, unsigned int s, const unsigned int* d, const unsigned int* e,
                      struct inflate_huft_s** t, unsigned int* m, struct inflate_huft_s* hp, unsigned int* hn,
                      unsigned int* v)
{
    unsigned int i, k = 0;
    for (i = 0; i < n; i++)
        k += b[i] + d[i] + e[i] + v[i];
    *hn = k + s;
    *m = k;
    *t = hp;
    return (int)k;
}
"""
CONTROL = """/* CONTROL (8.3 T2.c2): synthetic names and types, no game structure; does cl 13.10 decorate a C++ static? */
#pragma auto_inline(off)
struct CtlS { int a; };
static int ctl_sf(int i) { return i * 3 + 1; }
static int ctl_int;
static CtlS* ctl_ptr;
static double ctl_arr[4];
static const CtlS* ctl_cptr;
int ctl_f(int i)
{
    static int ctl_local;
    ctl_local += i;
    return ctl_sf(i) + ctl_int + ctl_ptr->a + (int)ctl_arr[i] + ctl_cptr->a + ctl_local;
}
"""


def hx(v):
    return f"0x{v:08X}" if v is not None else "-"


def refuse(msg):
    print(f"REFUSED {msg}")
    sys.exit(2)


# ---------------------------------------------------------------- COFF helpers
def secname(c, n):
    return next((s["name"] for s in c["sections"] if s["number"] == n), "UNDEF" if n == 0 else str(n))


def symline(c, y):
    return (f"sym {pin_rows.mask(y['name'])} class {y['class']} ({CLS.get(y['class'], '?')}) "
            f"section {y['section']} ({secname(c, y['section'])}) type 0x{y['type']:X}")


def func_relocs(c, data, fname):
    """Relocs inside the function symbol fname: (fsym, [(off in func, type, target sym, in-place addend)])."""
    fs = next((y for y in c["symbols"].values() if y["name"] == fname and y["section"] > 0), None)
    if fs is None:
        return None, []
    sec = next(s for s in c["sections"] if s["number"] == fs["section"])
    starts = sorted(y["value"] for y in c["symbols"].values()
                    if y["section"] == fs["section"] and y["type"] == 0x20 and y["value"] > fs["value"])
    end = starts[0] if starts else sec["size"]
    out = []
    for r in sec["relocs"]:
        if fs["value"] <= r["offset"] < end:
            add = struct.unpack_from("<i", data, sec["rawPtr"] + r["offset"])[0] if r["type"] == 0x0006 else None
            out.append((r["offset"] - fs["value"], r["type"], c["symbols"][r["symbol"]], add))
    return fs, out


def show_obj(label, path, fname, targets):
    data = path.read_bytes()
    c = coff_info.parse(data)
    print(f"  {label}: {path.relative_to(REPO).as_posix() if path.is_relative_to(REPO) else path.name}")
    fs, rel = func_relocs(c, data, fname)
    if fs is None:
        print(f"    function {fname}: not in the object")
        return c, None, []
    print(f"    function {symline(c, fs)}")
    for off, typ, t, add in rel:
        if any(s in t["name"] for s in targets):
            print(f"    reloc +0x{off:X} {coff_info.TYPE_NAMES.get(typ, hex(typ))} -> {symline(c, t)}"
                  + (f" addend 0x{add:X}" if add is not None else ""))
    for y in c["symbols"].values():
        if any(s in y["name"] for s in targets) and y is not fs and not any(y is t for _o, _t, t, _a in rel):
            print(f"    {symline(c, y)}")
    return c, fs, rel


def compile_unit(bindir, src_root, src, flags, out):
    out.parent.mkdir(parents=True, exist_ok=True)
    ok, codes, text = msvc71.compile_one(bindir, src, flags + build.src_include(src_root), out, scratch=out.parent)
    if not ok:
        print(f"  compile FAILED {src.name}: codes {codes}; {text[-400:]}")
        return False
    rel = src.relative_to(src_root).as_posix() if src.is_relative_to(src_root) else src.name
    print(f"  compiled {rel} flags {' '.join(flags)}")
    return True


# ---------------------------------------------------------------- A + B
def part_ab(scr, delink, t5names, funcs, data, dstarts):
    cfg = vv_inputs.load_config()
    bindir = Path(cfg.get("msvc71_dir") or "")
    if not (bindir / "cl.exe").is_file():
        refuse(f"msvc71_dir has no cl.exe ({bindir}): set it in config/local_paths.json")
    umap = build.unit_map(build.UNITS)
    if scr.exists():
        shutil.rmtree(scr)
    sroot = scr / "src"
    shutil.copytree(REPO / "src" / "include", sroot / "include")
    cases = []
    # data row: xbfont.cpp + trial tail
    xb = sroot / "Apps" / "Vince" / "core" / "xbfont.cpp"
    xb.parent.mkdir(parents=True)
    txt = (REPO / "src" / "Apps" / "Vince" / "core" / "xbfont.cpp").read_text(encoding="utf-8")
    if txt.count(XBFONT_DECL) != 1:
        refuse("xbfont.cpp: the GetScalingCode declaration line moved; update XBFONT_DECL")
    xb.write_text(txt.replace(XBFONT_DECL, XBFONT_DECL + XBFONT_ADD) + XBFONT_TAIL, encoding="utf-8")
    cases.append(("C2 data", xb, build.flags_of(umap["apps/vince/core/xbfont.cpp"][0]),
                  "core__XBox__OfficialRelease__xbfont.obj", "?WordWrapCallback@@YAMG@Z", 0x000FFE20, 0x00239964,
                  "g_CurrentFont", ["g_CurrentFont", "DAT_00239964"]))
    # function row: trial inftrees.c
    it = sroot / "Libs" / "BeepLib" / "Xbox" / "Official_Release" / "inftrees.c"
    it.parent.mkdir(parents=True)
    it.write_text(INFTREES, encoding="utf-8")
    sib = umap["libs/beeplib/xbox/official_release/inflate.c"][0]
    cases.append(("C3 proc", it, build.flags_of(sib), "Xbox__Official_Release__inftrees.obj", "_inflate_trees_bits",
                  0x0003A975, 0x0003A5F0, "huft_build", ["huft_build", "FUN_0003a5f0"]))
    # C6 form: SwampWater.cpp as written (D3D__RenderState[0x5C] in ?RenderOverlayCleanup@WaterField@@ 0x00150229)
    sw = sroot / "Libs" / "Swamp" / "Xbox" / "Official_Release" / "SwampWater.cpp"
    sw.parent.mkdir(parents=True)
    shutil.copy2(REPO / "src" / "Libs" / "Swamp" / "Xbox" / "Official_Release" / "SwampWater.cpp", sw)
    cases.append(("C6 form", sw, build.flags_of(umap["libs/swamp/xbox/official_release/swampwater.cpp"][0]),
                  "Xbox__Official_Release__SwampWater.obj", "?RenderOverlayCleanup@WaterField@@QBEXXZ", 0x00150229,
                  None, TABLE[1:], [TABLE, "D3DRS_", "DAT_00167"]))
    ctl = scr / "control" / "ctl.cpp"
    ctl.parent.mkdir(parents=True)
    ctl.write_text(CONTROL, encoding="utf-8")
    print("[A] control: C++ static data of four types, one function-local static, one static function; synthetic")
    if compile_unit(bindir, sroot, ctl, ["/O1", "/Oy"], scr / "obj" / "ctl.obj"):
        c = coff_info.parse((scr / "obj" / "ctl.obj").read_bytes())
        for y in c["symbols"].values():
            if "ctl_" in y["name"]:
                print(f"    {symline(c, y)}")
    for label, src, flags, dname, fname, rva, key, rec, targets in cases:
        print(f"[A] {label}: row {hx(rva)} {fname}" + (f", key {hx(key)} record `{rec}`" if key else ""))
        if src.name == "inftrees.c":
            print(f"  inftrees.obj opt is \"unknown\": flags of sibling unit {sib['name']}")
        obj = scr / "obj" / (src.stem + ".obj")
        if not compile_unit(bindir, sroot, src, flags, obj):
            continue
        c, fs, rel = show_obj("ours", obj, fname, targets)
        dpath = delink / dname
        if not dpath.is_file():
            refuse(f"delinked object missing: {dpath}; rebuild: PY tools/delink.py ingest")
        show_obj("retail delinked", dpath, fname, targets)
        # B: the two resolvers on our reloc to the record's symbol
        for off, typ, t, add in rel:
            if rec not in t["name"]:
                continue
            fld = rva + off
            tgt = key if key is not None else None
            S, dyn = byte_compare.resolve(c, t, fs, rva, t5names)
            print(f"[B] {label} our reloc +0x{off:X} -> {t['name']}: byte_compare.resolve today "
                  f"{hx(S)}{' (suffix)' if dyn else ''} -> {'resolved' if S is not None else 'masked (provisional)'}")
            if key is not None:
                for nm in (rec, t["name"]):
                    alt = dict(t5names)
                    alt[nm] = {key}
                    S2, _ = byte_compare.resolve(c, t, fs, rva, alt)
                    print(f"[B]   with a table name `{nm}` at {hx(key)} (in memory): {hx(S2)} -> "
                          f"{'resolved' if S2 is not None else 'masked'}")
                st, mem = candidates.resolve_target(tgt, rva, funcs[rva]["size"] or 1, funcs, dstarts, data)
                print(f"[B]   candidates.resolve_target({hx(tgt)}) today: status {st}"
                      f" -> {'resolved' if st is not None else 'unresolved'}")
                d2 = sorted(data + [(key, key + 1, "disasm-verified", "<any name>", False)])
                st2, _ = candidates.resolve_target(tgt, rva, funcs[rva]["size"] or 1, funcs, [d[0] for d in d2], d2)
                print(f"[B]   with any row at {hx(key)} (in memory, name not read): status {st2}")
            else:
                tv = next(iter(t5names.get(t["name"], ())), None)
                print(f"[B]   {t['name']} T5 VA {hx(tv)}; field target {hx(tv + add if tv is not None else None)} "
                      f"(retail field at {hx(fld)})")
                if tv is not None:
                    st, mem = candidates.resolve_target(tv + add, rva, funcs[rva]["size"] or 1, funcs, dstarts, data)
                    print(f"[B]   candidates.resolve_target({hx(tv + add)}): status {st} member {mem}")


# ---------------------------------------------------------------- C
def pdb_walk(img):
    """-> data recs [(protoVA, name, kind, module, lang, scope proc or None, ti)], procs same shape, TPI loaded."""
    pdb_p = vv_inputs.input_path("prototype_dir", "default.pdb", vv_inputs.load_config())
    raw = pdb_p.read_bytes()
    st = pdb_info.read_streams(raw)["streams"]
    pdb_types.load_tpi(st)
    mods = pdb_info.parse_pdb(raw)["modules"]
    dbi = st[3]
    modi_sz = struct.unpack_from("<i", dbi, 24)[0]
    drecs, procs = [], []

    def va(seg, off):
        return img.base + img.psecs[seg - 1]["va"] + off if 1 <= seg <= len(img.psecs) else None

    o, end, i = 64, 64 + modi_sz, 0
    while o + 64 <= end:
        sn, symsz = struct.unpack_from("<HI", dbi, o + 34)
        o2 = dbi.index(b"\0", o + 64) + 1
        o = (dbi.index(b"\0", o2) + 1 + 3) & ~3
        m = mods[i]
        i += 1
        lang = m["compile"]["language"] if isinstance(m["compile"], dict) else "?"
        if sn == 0xFFFF or sn >= len(st) or not st[sn]:
            continue
        stack = []
        for kind, p in pdb_info.iter_records(st[sn][4:symsz]):
            if kind in PREC:
                ti, off, seg = struct.unpack_from("<I", p, 24)[0], struct.unpack_from("<I", p, 28)[0], \
                    struct.unpack_from("<H", p, 32)[0]
                nm = pdb_info._cstr(p, 35)
                procs.append((va(seg, off), nm, PREC[kind], m["name"], lang, None, ti))
            if kind in OPEN:
                stack.append(pdb_info._cstr(p, 35) if kind in PREC else None)
            elif kind in CLOSE:
                if stack:
                    stack.pop()
            elif kind in DREC and len(p) >= 10:
                ti, off, seg = struct.unpack_from("<IIH", p, 0)
                scope = next((s for s in stack if s), None) if stack else None
                drecs.append((va(seg, off), pdb_info._cstr(p, 10, DREC[kind][1]), DREC[kind][0], m["name"], lang,
                              scope, ti))
    return drecs, procs


def resolvable(ti):
    if ti == 0:
        return False
    if ti < 0x1000:
        return True
    try:
        pdb_types.tname(ti)
        return ti in pdb_types.recs
    except (pdb_types.TypeSizeError, KeyError, struct.error, ValueError):
        return False


def proc_cc(ti):
    r = pdb_types.recs.get(ti)
    if not r or r[0] not in (0x1008, 0x1009):
        return None
    return CC.get(r[1][4] if r[0] == 0x1008 else r[1][12], f"cc{r[1][4]}")


def part_c(cx):
    drecs, procs = pdb_walk(cx["img"])
    at_d, at_p = defaultdict(list), defaultdict(list)
    vas_d, vas_p = defaultdict(set), defaultdict(set)
    for r in drecs:
        at_d[r[0]].append(r)
        vas_d[r[1]].add(r[0])
    for r in procs:
        at_p[r[0]].append(r)
        vas_p[r[1]].add(r[0])
    for sub, at, vas, isproc in (("no-public/data-name", at_d, vas_d, False),
                                 ("no-public/static-func", at_p, vas_p, True)):
        rows = []
        for k in cx["subs"][sub]:
            pts = cx["ptargets"](k)
            recs = [r for pt in pts for r in at.get(pt, ())]
            if isproc:
                recs = [r for r in recs if r[0] in cx["x"]["procs"]] or []
            if recs:
                rows.append((k, pts, recs))
        n = len(rows)
        print(f"[C] {sub}: keys {len(cx['subs'][sub])}, with a module record at protoTarget {n} (census {WANT[sub]})")
        if n != WANT[sub]:
            print(f"[C]   NOTE count differs from census_8.2.md ({WANT[sub]})")
        cat, same, shared_same = Counter(), 0, 0
        for k, pts, recs in rows:
            names = sorted({r[1] for r in recs})
            if len(names) > 1 or len(pts) > 1:
                cat["several records"] += 1
                continue
            r = recs[0]
            kinds = "/".join(sorted({x[2] for x in recs}))
            shared = len(vas[r[1]]) > 1
            res = resolvable(r[6])
            if isproc:
                cc = proc_cc(r[6])
                form = ("C `_N`" if r[4] == "c" and cc == "cdecl" else f"C {cc}" if r[4] == "c"
                        else "C++ `?N@@<sig>` (needs the LF_PROCEDURE signature)")
                det = r[4] == "c" and cc == "cdecl" or res
                trial = r[4] == "c" and cc == "cdecl" and kinds == "S_LPROC32"
            else:
                local = r[5] is not None
                form = ("C `_N`" if r[4] == "c" else "C++ function-local `?N@?<scope>??<func>@4<type>A`" if local
                        else "C++ file scope `_N`")
                det = not local  # file scope: `_N` from the name alone (trial + control); local: scope ordinal
                trial = not local and kinds == "S_LDATA32"  # and the enclosing decoration are not in the record
            cat[(kinds, r[4], form, "type resolvable" if res else "type unresolvable",
                 "determined" if det else "not determined", "shared" if shared else "unique")] += 1
            same += trial
            shared_same += trial and shared
        for c, v in sorted(cat.items(), key=lambda cv: str(cv[0])):
            print(f"[C]   {v:3d} " + (" | ".join(c) if isinstance(c, tuple) else c))
        print(f"[C]   same emitted form as the trial row: {same} (of them name shared across proto VAs {shared_same})")


# ---------------------------------------------------------------- D
def part_d(cx, funcs, data, dstarts, t5names):
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    lab = []
    for ln in cx["gsym"].read_text(encoding="utf-8").splitlines():
        if ln.strip():
            s = json.loads(ln)
            if s.get("xbsymdb") or s.get("xtlid"):
                lab.append((int(s["va"], 16), s["name"]))
    lab.sort()
    lv = [a for a, _n in lab]
    tva = next(iter(t5names.get(TABLE, ())), None)
    trow = next((d for d in data if d[3] == TABLE), None)
    print(f"[D] {TABLE}: T5 VA {hx(tva)}; gate data row " + (f"[{hx(trow[0])}, {hx(trow[1])}) sized {trow[4]}"
                                                            if trow else "none"))
    ix = cx["x"]["byname"].get(TABLE)
    if ix:
        P = next(iter(ix)) if not isinstance(ix, int) else ix
        print(f"[D]   proto public VA {hx(P)}; PDB data record size (rec_size) {name_sites.rec_size(cx['x']['drecs'], P, TABLE)}")
    img = cx["img"]
    if trow and ix:
        S = name_sites.rec_size(cx["x"]["drecs"], P, TABLE)
        full = [(g, g + S, s, n, True) if n == TABLE else (g, e, s, n, z) for g, e, s, n, z in data]
        bare = [d for d in full if not (tva < d[0] < tva + S)]
        print(f"[D]   in memory, {TABLE} row sized to the record [{hx(tva)}, {hx(tva + S)}), rows inside it kept "
              f"{len(full) - len(bare)}: " + ", ".join(
                  f"{hx(k)} {candidates.resolve_target(k, 0, 0, funcs, [d[0] for d in full], full)[0]}" for k in C6))
        print(f"[D]   in memory, same and the {len(full) - len(bare)} rows inside it dropped: " + ", ".join(
            f"{hx(k)} {'/'.join(str(v) for v in candidates.resolve_target(k, 0, 0, funcs, [d[0] for d in bare], bare))}"
            for k in C6))
    for k in C6:
        i = bisect.bisect_right(lv, k) - 1
        below = [n for a, n in lab if a == lab[i][0]]
        j = bisect.bisect_right(lv, k)
        above = lab[j] if j < len(lab) else None
        st, mem = candidates.resolve_target(k, 0, 0, funcs, dstarts, data)
        sy = [y for y in t5names.items() if k in y[1]]
        print(f"[D] {hx(k)}: {TABLE}+0x{k - tva:X}; nearest XDK label below {'/'.join(below)} -0x{k - lab[i][0]:X}; "
              f"next label above {above[1] + ' +0x%X' % (above[0] - k) if above else '-'}; "
              f"T5 name at VA {len(sy)}; candidates.resolve_target status {st} member {mem}")
        for r, s in cx["sites"](k):
            va = r["va"]
            size = funcs.get(va, {}).get("size") or (s["off"] + 16)
            buf = img.rbytes(va, size)
            form = "not decoded"
            for ins in md.disasm(buf, va):
                if ins.address <= va + s["off"] < ins.address + ins.size:
                    ops = []
                    for op in ins.operands:
                        if op.type == capstone.x86.X86_OP_MEM:
                            ops.append("mem " + ("base+" if op.mem.base else "") + ("index*%d+" % op.mem.scale
                                                                                    if op.mem.index else "")
                                       + "disp32")
                        elif op.type == capstone.x86.X86_OP_IMM and op.imm == k:
                            ops.append("imm32 (address as value)")
                    form = f"{ins.mnemonic} " + ", ".join(o for o in ops if o.startswith(("mem", "imm32 (")))
                    break
            print(f"[D]   site {hx(va)}+0x{s['off']:X} {funcs.get(va, {}).get('name', '-')}: {form}")


# ---------------------------------------------------------------- main
def census():
    if candidates.ARGS is None:
        candidates.ARGS = argparse.Namespace(config=None)
    ctx = nl.build()
    N = nl.needs_compute(ctx)
    C = nl.census_compute(ctx, N)
    E = C["E"]
    subs = defaultdict(list)
    for k, c in sorted(C["keys"].items(), key=lambda kc: nl.key_sort(kc[0])):
        if c[0] == "new-class":
            subs[c[1]].append(k)

    def sites(k):
        return C["info"][k]["sites"]

    def ptargets(k):
        out = set()
        for r, s in sites(k):
            y = E["res"].get((f"0x{r['va']:08X}", s["off"]))
            if y and y["reason"] == "no-public" and y["protoTarget"]:
                out.add(int(y["protoTarget"], 16))
        return out

    x = E["x"]
    pin8 = x["img"].pin[:8]
    return {"subs": subs, "sites": lambda k: sites(("va", k)) if isinstance(k, int) else sites(k),
            "ptargets": ptargets, "x": x, "img": x["img"], "pin8": pin8,
            "gsym": REPO / "derived" / "ghidra" / f"retail-{pin8}" / "symbols.jsonl"}


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--scratch", default=str(REPO / ".run" / "8.3" / "t2" / "c2" / "name_form"))
    a = ap.parse_args()
    scr = Path(a.scratch).resolve()
    if not scr.is_relative_to(REPO / ".run"):
        refuse(f"--scratch {scr} is not under .run/")
    cx = census()
    for sub in WANT:
        if sub not in cx["subs"]:
            refuse(f"census has no {sub} keys: re-run `PY tools/naming_levers.py --census --write`")
    t5 = REPO / "derived" / "ghidra" / f"retail-{cx['pin8']}" / "applied"
    tabs = [t5 / "functions.jsonl", t5 / "symbols.jsonl"]
    if not all(t.is_file() for t in tabs):
        refuse(f"T5 applied tables missing under {t5}: rebuild with PY tools/delink.py ingest --fresh")
    t5names, _ = coff_info.load_names(tabs)
    delink = REPO / "derived" / "delink" / f"retail-{cx['pin8']}"
    funcs, data = candidates.load_symbols()
    exe = vv_inputs.input_path("prototype_dir", "default.exe", vv_inputs.load_config()).read_bytes()
    pdb_b = vv_inputs.input_path("prototype_dir", "default.pdb", vv_inputs.load_config()).read_bytes()
    data = candidates.member_extents(funcs, data, pdb_b, exe, cx["img"], None)
    dstarts = [d[0] for d in data]
    try:
        part_ab(scr, delink, t5names, funcs, data, dstarts)
    finally:
        if scr.exists():
            shutil.rmtree(scr)
    part_c(cx)
    part_d(cx, funcs, data, dstarts, t5names)
    return 0


if __name__ == "__main__":
    sys.exit(main())
