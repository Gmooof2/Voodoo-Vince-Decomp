# PDB probe 9.3 (T13.c1, 2026-12-19; M11, D46, D108; counts only)

Read-only probe of the prototype PDBs (default.pdb, vc70.pdb, Vince_qa.pdb, reached through vv_inputs
`prototype_dir`). No opt, pin, src, tool or config change. Script: Appendix (save as `pdb_probe.py` anywhere under the
repo; it finds `tools/` by walking up). `PY` = the card's Python. Each run exit 0 (run.sh logs `t13_<sub>`).
Module symbols are walked only to cbSyms (modi +36), so record kinds past it (the earlier histogram's junk) are gone.

## Q1 Compile flags in default.pdb
Answer: no per-unit compile flags in the PDB. Every compile record is S_COMPILE2 with an empty string block after
the version string; no S_ENVBLOCK (0x113D, a VC8+ record) anywhere. opt keeps coming from control compiles.
Command: `PY pdb_probe.py compile`
- modules 689, with a symbol stream 686; compile records: S_COMPILE2 846, S_COMPILE 0, S_COMPILE2_ST 0, S_COMPILE3 0
  (846 = S_OBJNAME count; some modules carry more than one object's records).
- S_ENVBLOCK 0; compile tail strings: empty 846, non-empty 0. Distinct record kinds within cbSyms: 14.
- Flags vs units.toml `opt`: not applicable (no module carries flags): agree 0, differ 0, unknown all.
- units.toml: 689 units, `opt = "unknown"` 436 (parsed with tomllib). The grep count of 437 includes one comment
  line `# was: opt = "unknown"` (units.toml:3734).
- Known-good: SearchlightBeam.obj S_COMPILE2 version `Microsoft (R) Optimizing Compiler`, tail 4 bytes, 0 nonzero,
  0 strings. Known-bad control: a synthetic S_COMPILE2 with a filled block (`cwd`, path, `cl`, `cl.exe`) -> 4 strings,
  so the check would see flags if they were there.

## Q2 C11 line data in default.pdb
Answer: line data is present for every module that declares it and parses at the cbSyms boundary (C0445 layout; no
scan needed). It maps 87% of game procs to their source file; 1,321 game procs sit in a header (inline bodies).
Command: `PY pdb_probe.py lines`
- modules 689; cbLines > 0: 547; C13 (modi +44) > 0: 0; modules with lines parsed at cbSyms: 547 of 547.
- distinct source files 772 (headers .h/.inl/.hpp 214), game and SDK together.
- game procs (units.toml kind "game", keyed by DBI module index) 10,867, mapped to a file 9,481, in a header 1,321;
  other (xdk/linker) procs 1,645, mapped 1,603.
- game files holding procs 505; with more than one proc 477 (order within a file recoverable from offsets and lines).
- Correction to C0445: its "names start `d:\`" test rejected 82 modules whose line data also names `c:\` SDK
  headers; any drive letter is accepted here, and the cbSyms boundary is reliable for all 547.
- Known-good: SearchlightBeam files 2 (searchlightbeam.cpp, fogzone.h); `FogZone::~FogZone -> fogzone.h:23`,
  reproducing C0445's pilot.

## Q3 vc70.pdb vs default.pdb
Answer: vc70.pdb is a 6-stream type-only PDB (no DBI, no modules) holding a subset of default's types: SDK/library
types, none of the game's (FogZone absent). No compile or command-line strings.
Command: `PY pdb_probe.py vc70`
- streams default 701, vc70 6; TPI records default 78,532, vc70 16,977.
- type names default 7,650, vc70 1,521; only in vc70 4: `_D3DMATRIX::__unnamed`, `_D3DMATRIX::__unnamed::__unnamed`,
  `_XINPUT_FEEDBACK::__unnamed`, `_XMEDIAPACKET::__unnamed` (anonymous unions; that default names the same unions
  differently is a guess, not checked). Only in default 6,133.
- members only in vc70 36 (the fields of those unions, e.g. `_D3DMATRIX::__unnamed::_11`); only in default 53,574.
- command-like strings (`/O..`, `/Z..`, `/G..`, `cl.exe`, `.pdb`) in any vc70 stream: 0; no DBI stream, so no
  compile records. The scan has no positive control on a real PDB (limit).
- Known-good: default vs itself only-in 0, with one planted name 1; FogZone in default yes, in vc70 no.

## Q4 Vince_qa.pdb vs default.pdb
Answer: the QA build is a near-superset of default that adds debug and cheat code. default has only 4 publics qa
lacks (3 CRT, 1 PCH symbol) and 2 CRT modules (memcpy, strlen); no procs, types or members.
Command: `PY pdb_probe.py qa`
- default: modules 689, publics 21,806, procs 12,513; qa: modules 691, publics 22,241, procs 12,834.
- publics only in qa 439 (e.g. `?$S10@?1??Instance@DebugChannel@@SAAAV2@XZ@4IA`, STL instantiations for Param/
  Image); only in default 4 (`_memcpy`, `_memset`, `_strlen`, the `_PchSym_` symbol).
- procs only in qa 307 (e.g. `AddSkull`, `AllPowers`, `BSP::GetTriangles`, `Bayou_GotCrawdad`, `Bayou_KillHannah`,
  `BeepFile::OpenForModify`); only in default 0.
- modules only in qa 5 (debugchannel.obj, gcvt.obj, mscript.obj, mscriptwrapper.obj, xbdm.dll); only in default 2
  (memcpy.obj, strlen.obj).
- TPI records default 78,532, qa 79,367; types only in qa 67 (e.g. `DebugChannel`, `DebugScript`, `MSEngine`,
  `VinceDebugDumpLocScript`, `_DM_CMDCONT`); only in default 0. Members only in qa 609 (e.g.
  `BumperCarMain::_debugFly`, `DebugChannel::Poll`); only in default 0.
- Known-good: SearchlightBeam procs qa 5, default 5, equal.

## Recommendation per gap
- Compile flags (Q1): drop. The PDB records no flags for any unit; the 436 unknown opts stay with control compiles.
- Line data (Q2): build. A source-file-per-function map (9,481 game procs, 1,321 header inlines, 477 multi-proc
  files) serves readability (header placement, C0445) and unit splitting; a small importable reader generalizes
  this probe's `c11()`.
- vc70.pdb (Q3): drop. A type subset of default with no game types and no build strings; nothing to gain.
- Vince_qa.pdb (Q4): park. It adds only debug/cheat code and types absent from default; worth it only if retail
  holds debug-only code default.pdb does not name (unchecked).

## Appendix: pdb_probe.py
```python
"""T13.c1 read-only PDB probe (counts only, D46). Usage: pdb_probe.py compile|lines|vc70|qa
PDBs come only through vv_inputs prototype_dir. Module symbols are walked only to cbSyms (modi +36)."""
import collections, re, struct, sys, tomllib
from pathlib import Path
REPO = next(p for p in Path(__file__).resolve().parents if (p / "tools/pdb_info.py").exists())  # save under the repo
sys.path.insert(0, str(REPO / "tools"))
import pdb_info, pdb_types, vv_inputs  # noqa: E402

KG = "SearchlightBeam"  # known-good module


def load(name):
    return pdb_info.read_streams(vv_inputs.input_path("prototype_dir", name).read_bytes())["streams"]


def modules(st):
    """DBI modi -> dicts: name, obj, sn, symsz, c11 (cbLines +40), c13 (+44)."""
    dbi, out = st[3], []
    o, end = 64, 64 + struct.unpack_from("<i", dbi, 24)[0]
    while o + 64 <= end:
        sn, symsz, c11, c13 = struct.unpack_from("<HIII", dbi, o + 34)
        name = pdb_info._cstr(dbi, o + 64)
        o2 = o + 64 + len(name.encode()) + 1
        obj = pdb_info._cstr(dbi, o2)
        o = (o2 + len(obj.encode()) + 1 + 3) & ~3
        sb = st[sn] if sn != 0xFFFF and sn < len(st) else None
        out.append({"index": len(out), "name": name, "obj": obj, "sb": sb, "symsz": symsz, "c11": c11, "c13": c13})
    return out


def units():
    return tomllib.loads((REPO / "config/retail/units.toml").read_text(encoding="utf-8"))["unit"]


def tail_strs(k, p):
    """Bytes after the compile record's version string, and the key/value strings in them."""
    vo = 4 if k == 0x0001 else 22 if k == 0x113C else 18
    vl = p[vo] + 1 if k in (0x0001, 0x1013) else p.index(b"\0", vo) - vo + 1
    tail = p[vo + vl:]
    return tail, [s.decode("latin-1") for s in tail.split(b"\0") if s]


def cmd_compile(st):
    bad = bytes(18) + b"Compiler\0cwd\0d:\\x\0cl\0cl.exe\0\0"  # known-bad control: a filled string block
    print("control: synthetic S_COMPILE2 with flags block -> strings", len(tail_strs(0x1116, bad)[1]))
    mods, kinds, env, tails, flagged = modules(st), collections.Counter(), 0, collections.Counter(), {}
    for m in mods:
        if not m["sb"]:
            continue
        for k, p in pdb_info.iter_records(m["sb"], 4, m["symsz"]):
            kinds[k] += 1
            env += k == 0x113D
            if k in pdb_info.COMPILE_KINDS:
                c = pdb_info.parse_compile(k, p)
                tail, strs = tail_strs(k, p)
                tails["non-empty" if strs else "empty"] += 1
                if strs:
                    flagged[m["obj"].lower()] = strs
                if KG in m["name"]:
                    print(f"known-good {m['name'].rsplit(chr(92), 1)[-1]}: {pdb_info.COMPILE_KINDS[k]} version "
                          f"{c['version']!r} tail bytes {len(tail)} nonzero {sum(1 for x in tail if x)} strings {len(strs)}")
    print(f"modules {len(mods)} with stream {sum(1 for m in mods if m['sb'])}")
    print("compile kinds:", {pdb_info.COMPILE_KINDS[k]: kinds[k] for k in pdb_info.COMPILE_KINDS})
    print(f"S_ENVBLOCK 0x113D: {env}; compile tail strings: {dict(tails)}")
    print(f"distinct record kinds within cbSyms: {len(kinds)}; top:",
          ", ".join(f"{k:#06x}:{v}" for k, v in kinds.most_common(12)))
    us = units()
    print(f"units.toml units {len(us)}, opt unknown {sum(1 for u in us if u.get('opt') == 'unknown')}")
    if flagged:
        cmp = collections.Counter()
        for u in us:
            f = flagged.get(u.get("objname", "").lower())
            cmp["unknown" if f is None or u.get("opt") == "unknown" else
                "agree" if all(t in " ".join(f) for t in u["opt"].split()) else "differ"] += 1
        print("flags vs units.toml opt:", dict(cmp))
        for k, v in sorted(flagged.items())[:10]:
            print(" ", k.rsplit("\\", 1)[-1], v[:6])


def c11(sb, symsz, n):
    """C11 lines at sb[symsz:symsz+n] (C0445 layout) -> [(file, [(seg, start, end, [(off, line)])])]; None if invalid."""
    L, b = symsz, sb
    try:
        cf, cs = struct.unpack_from("<HH", b, L)
        bases = struct.unpack_from(f"<{cf}I", b, L + 4)
        files = []
        for base in bases:
            fs = struct.unpack_from("<H", b, L + base)[0]
            lnb = struct.unpack_from(f"<{fs}I", b, L + base + 4)
            rng = struct.unpack_from(f"<{2 * fs}I", b, L + base + 4 + 4 * fs)
            name = pdb_info._cstr(b, L + base + 4 + 12 * fs)
            if not re.match(r"[a-z]:\\", name, re.I):  # d:\ game, c:\ SDK headers
                return None
            blocks = []
            for i, lb in enumerate(lnb):
                seg, cp = struct.unpack_from("<HH", b, L + lb)
                offs = struct.unpack_from(f"<{cp}I", b, L + lb + 4)
                lines = struct.unpack_from(f"<{cp}H", b, L + lb + 4 + 4 * cp)
                blocks.append((seg, rng[2 * i], rng[2 * i + 1], list(zip(offs, lines))))
            files.append((name, blocks))
        return files
    except (struct.error, IndexError):
        return None


def cmd_lines(st):
    kind = {u["index"]: u["kind"] for u in units()}  # units.toml index = DBI module index
    mods, cnt, allfiles, perfile = modules(st), collections.Counter(), set(), collections.Counter()
    for m in mods:
        cnt["c11>0"] += m["c11"] > 0
        cnt["c13>0"] += m["c13"] > 0
        if not m["sb"] or not m["c11"]:
            continue
        files = c11(m["sb"], m["symsz"], m["c11"])
        if files is None:
            cnt["c11 unparsed at cbSyms"] += 1
            continue
        cnt["modules with lines"] += 1
        allfiles.update(f.lower() for f, _ in files)
        game = kind.get(m["index"]) == "game"
        for p in pdb_info.parse_module_symbols(m["sb"][4:m["symsz"]])["procs"]:
            hit = next(((f, blk) for f, bl in files for blk in bl
                        if blk[0] == p["seg"] and blk[1] <= p["off"] <= blk[2]), None)
            cnt[f"{'game' if game else 'other'} procs"] += 1
            if not hit:
                continue
            f, blk = hit
            cnt[f"{'game' if game else 'other'} procs mapped"] += 1
            hdr = f.lower().endswith((".h", ".inl", ".hpp"))
            if game:
                cnt["game procs in header"] += hdr
                perfile[f.lower()] += 1
            if KG in m["name"] and hdr:
                ln = max((x for x in blk[3] if x[0] <= p["off"]), default=(0, 0))[1]
                print(f"known-good {KG}: {p['name']} -> {f.rsplit(chr(92), 1)[-1]}:{ln}")
        if KG in m["name"]:
            print(f"known-good {KG}: files {len(files)}:", ", ".join(f.rsplit("\\", 1)[-1] for f, _ in files))
    print(f"modules {len(mods)}; distinct source files {len(allfiles)} "
          f"(headers {sum(1 for f in allfiles if f.endswith(('.h', '.inl', '.hpp')))})")
    print("counts:", dict(sorted(cnt.items())))
    print(f"game files with procs {len(perfile)}, with >1 proc {sum(1 for v in perfile.values() if v > 1)}")


def tpi(st):
    pdb_types.recs.clear()
    pdb_types.load_tpi(st)
    t, mem = pdb_types.names()
    return len(pdb_types.recs), t, {f"{k}::{x}" for k, v in mem.items() for x in v}


def diff(label, a, b, an, bn):
    for x, y, nm in ((a, b, an), (b, a, bn)):
        only = sorted(x - y)
        print(f"{label} only in {nm}: {len(only)}", [s[:60] for s in only[:10]])


def cmd_vc70(st):
    v = load("vc70.pdb")
    nd, td, md = tpi(st)
    nv, tv, mv = tpi(v)
    print(f"streams default {len(st)} vc70 {len(v)}; TPI records default {nd} vc70 {nv}")
    print(f"type names default {len(td)} vc70 {len(tv)}; members default {len(md)} vc70 {len(mv)}")
    print(f"control: default vs itself only-in {len(td - td)}, +1 planted name {len((td | {'_p_'}) - td)}; FogZone in default {'FogZone' in td} vc70 {'FogZone' in tv}")
    diff("types", tv, td, "vc70", "default")
    diff("members", mv, md, "vc70", "default")
    pat = re.compile(rb"[ -~]{6,}")
    cmdre = re.compile(r"(^|\s)[/-](O[12bdgistxy]|Z[7Ii]|G[56yFXR]|Gm|MT|ML|c\b)|cl\.exe|\.pdb\b", re.I)
    hits = collections.Counter()
    for i, s in enumerate(v):
        if not s:
            continue
        for mm in pat.finditer(s):
            if cmdre.search(mm.group().decode("latin-1")):
                hits[i] += 1
    leaf = collections.Counter(lf for lf, _ in pdb_types.recs.values())
    print(f"vc70 command-like strings per stream: {dict(hits)}; LF_BUILDINFO/LF_STRING_ID: "
          f"{leaf[0x1603]}/{leaf[0x1605]}; module streams with compile records: "
          f"{sum(1 for m in modules(v) if m['sb'] and any(k in pdb_info.COMPILE_KINDS for k, _ in pdb_info.iter_records(m['sb'], 4, m['symsz'])))}"
          if len(v) > 3 and v[3] else f"vc70 command-like strings per stream: {dict(hits)}; no DBI stream")
    for i in sorted(hits)[:3]:
        s = next(mm.group().decode("latin-1") for mm in pat.finditer(v[i]) if cmdre.search(mm.group().decode("latin-1")))
        print(f"  stream {i} sample: {s[:80]!r}")


def cmd_qa(st):
    q = load("Vince_qa.pdb")
    pd, pq = (pdb_info.parse_pdb(vv_inputs.input_path("prototype_dir", n).read_bytes())
              for n in ("default.pdb", "Vince_qa.pdb"))
    for nm, a in (("default", pd), ("qa", pq)):
        print(f"{nm}: modules {len(a['modules'])} publics {len(a['publics'])} "
              f"procs {sum(len(m['procs']) for m in a['modules'])}")
    pub = [{p["name"] for p in a["publics"]} for a in (pq, pd)]
    prc = [{p["name"] for m in a["modules"] for p in m["procs"]} for a in (pq, pd)]
    mod = [{m["name"].lower().rsplit("\\", 1)[-1] for m in a["modules"]} for a in (pq, pd)]
    diff("publics", *pub, "qa", "default")
    diff("procs", *prc, "qa", "default")
    kg = [sorted(p["name"] for m in a["modules"] if KG in m["name"] for p in m["procs"]) for a in (pq, pd)]
    print(f"known-good {KG} procs qa {len(kg[0])} default {len(kg[1])} equal {kg[0] == kg[1]}")
    diff("modules", *mod, "qa", "default")
    nd, td, md = tpi(st)
    nq, tq, mq = tpi(q)
    print(f"TPI records default {nd} qa {nq}")
    diff("types", tq, td, "qa", "default")
    diff("members", mq, md, "qa", "default")


if __name__ == "__main__":
    {"compile": cmd_compile, "lines": cmd_lines, "vc70": cmd_vc70, "qa": cmd_qa}[sys.argv[1]](load("default.pdb"))
```
