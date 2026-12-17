"""8.4 T12.c2 evidence (read-only; nothing applied): ruling packet K39 (zero statics in retail .data) and K40 (the D162
static's provenance tag form). Figures land in statics.md beside this script.

Parts (each prints its own block):
  A placement of the two K39 statics (0x00238C20 `_searchMe`, 0x00239964 `_g_CurrentFont`): retail section, file-stored
    part or uninitialized tail, bytes zero, width (PDB tsize); the prototype record's section, stored or tail, bytes, the
    PDB section contribution that holds it (module, characteristics: 0x40 initialized / 0x80 uninitialized); neighbours
    each side (retail: pinned names; prototype: file-scope data records of any module).
  B class: every D162 `_N` data pin (compiler_pin.md `### Hand pins (8.3 T10)` bullets marked D162) and every other
    non-public data pin (name not a prototype PDB public) in retail .data, two regions: the file-stored part with
    all-zero bytes over its width (the class as briefed), and the uninitialized tail (LINK's .bss; the class by
    relink's refusal). Width: D162 record tsize; sized pin its size; else the gap to the next pin, capped at 4.
    Per member: referring rows (retail functions with an absolute operand inside [VA, VA + width), pin_rows.mask_proc)
    split matched (config/matched_set.toml) / held (attempted in a docs/matching/attempts*.jsonl ledger or noted in
    config/pool_notes.toml, not matched) / never attempted.
  E D162 statics in src/: per `_N` data pin, its file-scope `static` declaration and the tag on that line (`NAME:
    proto-pdb:default.pdb`, another comment, a comment on the line above, nothing), whether it sits under `#ifdef
    NON_MATCHING`, whether the file has a stage-1 `// NAMES:` line.
Prints names, VAs, counts and widths only (D46). Exit 0 when every part printed; 2 on a refused input (the message
names the command that rebuilds it). --scratch is accepted for the packet's command line and checked to lie under
.run/; nothing is written there (no fixed .run path inside).
Usage: statics.py --scratch DIR
"""
import argparse
import json
import re
import struct
import sys
import tomllib
from collections import defaultdict
from pathlib import Path

REPO = next(p for p in Path(__file__).resolve().parents if (p / "tools" / "pin_rows.py").is_file())
sys.path.insert(0, str(REPO / "tools"))
import candidates  # noqa: E402
import matched_set  # noqa: E402
import pdb_info  # noqa: E402
import pdb_types  # noqa: E402
import pe_info  # noqa: E402
import pin_rows  # noqa: E402
import vv_inputs  # noqa: E402
import xbe_info  # noqa: E402

K39 = (0x00238C20, 0x00239964)
EVID = REPO / "docs" / "evidence" / "compiler_pin.md"
NOTES = REPO / "config" / "pool_notes.toml"
LEDGERS = REPO / "docs" / "matching"
SRC = REPO / "src"
BULLET = re.compile(r"^- `(_\w+)` 0x([0-9A-F]{8}) \(data; D162 `_N`\): proto 0x([0-9A-F]{8}) PDB (S_\w+) `(\w+)` in "
                    r"(\S+?), tsize (\d+)")
OPEN = {0x110F, 0x1110, 0x1146, 0x1147, 0x1103, 0x1102, 0x1104}  # PROC32 (+_ID), BLOCK32, THUNK32, WITH32
CLOSE = {0x0006, 0x114F}
DREC = {0x110D: ("S_GDATA32", False), 0x110C: ("S_LDATA32", False), 0x1008: ("S_GDATA32_ST", True),
        0x1007: ("S_LDATA32_ST", True)}


def refuse(msg):
    print(f"REFUSED: {msg}")
    sys.exit(2)


def hx(v):
    return f"0x{v:08X}"


def zero(b):
    return None if b is None else not any(b)


def load():
    cfg = vv_inputs.load_config()
    try:
        xb = vv_inputs.input_path("retail_xbe", cfg=cfg).read_bytes()
        exe = vv_inputs.input_path("prototype_dir", "default.exe", cfg).read_bytes()
        raw = vv_inputs.input_path("prototype_dir", "default.pdb", cfg).read_bytes()
    except (OSError, KeyError) as e:
        refuse(f"retail/prototype inputs unreadable ({e}): check config/local_paths.json")
    x = xbe_info.parse_xbe(xb)
    pe = pe_info.parse_pe(exe)
    img = pin_rows.Images(exe, pe, xb, x)
    pdb = pdb_info.parse_pdb(raw)
    st = pdb_info.read_streams(raw)["streams"]
    pdb_types.load_tpi(st)
    return {"x": x, "pe": pe, "img": img, "pdb": pdb, "st": st}


def file_scope_data(c):
    """-> [(protoVA, name, kind, module)] of module-stream data records outside any proc/block (file scope)."""
    img, st, pdb = c["img"], c["st"], c["pdb"]
    dbi = st[3]
    modi_sz = struct.unpack_from("<i", dbi, 24)[0]
    out, o, end, i = [], 64, 64 + modi_sz, 0
    while o + 64 <= end:
        sn, symsz = struct.unpack_from("<HI", dbi, o + 34)
        o2 = dbi.index(b"\0", o + 64) + 1
        o = (dbi.index(b"\0", o2) + 1 + 3) & ~3
        mname = pdb["modules"][i]["name"]
        i += 1
        if sn == 0xFFFF or sn >= len(st) or not st[sn]:
            continue
        depth = 0
        for kind, p in pdb_info.iter_records(st[sn][4:symsz]):
            if kind in OPEN:
                depth += 1
            elif kind in CLOSE:
                depth = max(0, depth - 1)
            elif kind in DREC and len(p) >= 10 and depth == 0:
                _ti, off, seg = struct.unpack_from("<IIH", p, 0)
                if 1 <= seg <= len(img.psecs):
                    out.append((img.base + img.psecs[seg - 1]["va"] + off, pdb_info._cstr(p, 10, DREC[kind][1]),
                                DREC[kind][0], mname.split("\\")[-1]))
    return sorted(out)


def contribution(c, pva):
    img, pdb = c["img"], c["pdb"]
    for r in (pdb["contributions"] or {}).get("records", []):
        s = r["section"]
        if 1 <= s <= len(img.psecs):
            lo = img.base + img.psecs[s - 1]["va"] + r["offset"]
            if lo <= pva < lo + r["size"]:
                m = pdb["modules"][r["module"]]["name"].split("\\")[-1] if r["module"] < len(pdb["modules"]) else "?"
                return m, r["characteristics"], lo, r["size"]
    return None


def d162_bullets():
    out, on = [], False
    for ln in EVID.read_text(encoding="utf-8").splitlines():
        if ln.startswith("### "):
            on = ln.startswith("### Hand pins (8.3 T10)")
        elif on and (m := BULLET.match(ln)):
            out.append({"name": m[1], "va": int(m[2], 16), "pva": int(m[3], 16), "kind": m[4], "rec": m[5],
                        "mod": m[6], "w": int(m[7])})
    if not out:
        refuse(f"{EVID.relative_to(REPO)} has no D162 data bullets under `### Hand pins (8.3 T10)`")
    return out


def rsec_part(img, va, w):
    s = img.rsec(va)
    if s is None:
        return None, None
    rend = s["virtualAddr"] + s["rawSize"]
    return s, ("file-stored" if va + w <= rend else "zero tail" if va >= rend else "straddles raw end")


def psec_part(img, pva, w):
    s = img.psec(pva)
    if s is None:
        return None, None
    rend = img.base + s["va"] + s["rawsize"]
    return s, ("file-stored" if pva + w <= rend else "zero tail" if pva >= rend else "straddles raw end")


def pinned(c):
    funcs, data = candidates.load_symbols()
    return funcs, data


def part_a(c, bul, data, recs):
    img = c["img"]
    print("## A placement of the K39 statics")
    dvas = sorted({d[0] for d in data})
    dby = defaultdict(list)
    for d in data:
        dby[d[0]].append(d)
    rbyva = defaultdict(list)
    for r in recs:
        rbyva[r[0]].append(r)
    rvas = sorted(rbyva)
    for va in K39:
        b = next(x for x in bul if x["va"] == va)
        w = b["w"]
        s, part = rsec_part(img, va, w)
        rb = img.rbytes(va, w)
        print(f"- {hx(va)} `{b['name']}` width {w}: retail {s['name']} {part} at .data+0x{va - s['virtualAddr']:X} (raw "
              f"size 0x{s['rawSize']:X}, raw end {hx(s['virtualAddr'] + s['rawSize'])}, vsize end "
              f"{hx(s['virtualAddr'] + s['virtualSize'])}); file bytes "
              + ("none (zero-fill at load)" if rb is None else "all zero" if zero(rb) else "non-zero"))
        ps, ppart = psec_part(img, b["pva"], w)
        con = contribution(c, b["pva"])
        cs = (f"contribution {con[0]} chars 0x{con[1]:08X} ({ckind(con[1])}) at {hx(con[2])} size 0x{con[3]:X}" if con
              else "no contribution")
        print(f"  proto {hx(b['pva'])} {b['kind']} `{b['rec']}` {b['mod']}: {ps['name']} {ppart}; bytes zero "
              f"{zero(img.pbytes(b['pva'], w))}; {cs}")
        i = dvas.index(va)
        for side, rng in (("before", range(i - 1, max(-1, i - 4), -1)), ("after", range(i + 1, min(len(dvas), i + 4)))):
            parts = []
            for j in rng:
                v = dvas[j]
                nxt = dvas[j + 1] if j + 1 < len(dvas) else v + 4
                d = dby[v][0]
                ww = (d[1] - d[0]) if d[4] else min(nxt - v, 4)
                sp = rsec_part(img, v, ww)[1]
                zb = zero(img.rbytes(v, ww))
                parts.append(f"{hx(v)} `{pin_rows.mask(d[3])}` w{ww} "
                             + (str(sp) if sp != "file-stored" else "zero" if zb else "non-zero"))
            print(f"  retail {side}: " + "; ".join(parts))
        k = rvas.index(b["pva"]) if b["pva"] in rbyva else None
        if k is None:
            print("  proto record not found among file-scope data records")
            continue
        for side, rng in (("before", range(k - 1, max(-1, k - 4), -1)), ("after", range(k + 1, min(len(rvas), k + 4)))):
            parts = []
            for j in rng:
                v = rvas[j]
                nxt = rvas[j + 1] if j + 1 < len(rvas) else v + 4
                r = rbyva[v][0]
                ww = min(nxt - v, 4)
                con = contribution(c, v)
                parts.append(f"{hx(v)} `{pin_rows.mask(r[1])}` {r[3]} {'zero' if zero(img.pbytes(v, ww)) else 'non-zero'}"
                             f" {ckind(con[1])}" if con else f"{hx(v)} `{r[1]}` {r[3]} no-contribution")
            print(f"  proto {side}: " + "; ".join(parts))
    ps = next(s for s in img.psecs if s["name"] == ".data")
    print(f"- proto .data {hx(img.base + ps['va'])} raw end {hx(img.base + ps['va'] + ps['rawsize'])} vsize end "
          f"{hx(img.base + ps['va'] + ps['vsize'])}")
    kinds = defaultdict(int)
    for ch, n in contrib_kinds(c).items():
        kinds[ckind(ch)] += n
    print("- proto .data contributions by kind: " + "; ".join(f"{k} {n}" for k, n in sorted(kinds.items())))


def ckind(ch):
    return "uninit" if ch & 0x80 else "init" if ch & 0x40 else f"0x{ch:X}"


def contrib_kinds(c):
    img, out = c["img"], defaultdict(int)
    for r in (c["pdb"]["contributions"] or {}).get("records", []):
        s = r["section"]
        if 1 <= s <= len(img.psecs) and img.psecs[s - 1]["name"] == ".data":
            out[r["characteristics"]] += 1
    return out


def referrers(c, funcs):
    """-> {abs target VA: {row VA}} over every pinned function (end: its size, else the next function start)."""
    img = c["img"]
    vas = sorted(funcs)
    out = defaultdict(set)
    for i, v in enumerate(vas):
        n = funcs[v]["size"] or ((vas[i + 1] - v) if i + 1 < len(vas) else 0)
        if not n or n > 0x10000:
            continue
        buf = img.rbytes(v, n)
        if buf is None:
            continue
        for o, _w, k in pin_rows.mask_proc(buf, v, img.rlo, img.rhi)[0]:
            if k == "abs":
                out[struct.unpack_from("<I", buf, o)[0]].add(v)
    return out


def statuses(funcs):
    matched = {int(str(e["va"]), 16) if not isinstance(e["va"], int) else e["va"]
               for e in matched_set.load(pin_rows.MATCHED) if e["kind"] == "function"}
    tried = set()
    for p in sorted(LEDGERS.glob("attempts*.jsonl")):
        for ln in p.read_text(encoding="utf-8").splitlines():
            if ln.strip():
                v = json.loads(ln).get("va")
                if v:
                    tried.add(int(v, 16) if isinstance(v, str) else v)
    nt = tomllib.loads(NOTES.read_text(encoding="utf-8"))
    byname = {f["name"]: v for v, f in funcs.items()}
    noted = {int(k, 16) for k in nt.get("NOTES_VA", {})} | {byname[k] for k in nt.get("NOTES", {}) if k in byname}
    return matched, tried | noted


def part_b(c, bul, funcs, data, refs, matched, held):
    """Two regions of retail .data: `stored` = the file-stored part, members all-zero over their width (the class as
    briefed); `tail` = the uninitialized tail past the raw end (no file bytes; where LINK puts .bss)."""
    img = c["img"]
    print("## B class: non-public statics in retail .data, file-stored all-zero vs uninitialized tail")
    dsec = next(s for s in c["x"]["sections"] if s["name"] == ".data")
    lo, rend, vend = dsec["virtualAddr"], dsec["virtualAddr"] + dsec["rawSize"], dsec["virtualAddr"] + dsec["virtualSize"]
    print(f"- retail .data {hx(lo)} raw end {hx(rend)} vsize end {hx(vend)}")
    pubnames = {p["name"] for p in c["pdb"]["publics"]}
    allv = sorted(set(funcs) | {d[0] for d in data})
    d162 = {b["va"]: b for b in bul}
    keys = [(r, cl) for r in ("stored", "tail") for cl in ("d162", "other")]
    tot = {k: [0, 0, 0] for k in keys}
    cnt = {k: [0, 0] for k in keys}  # [members in region, members in class (stored: all-zero; tail: all)]
    rows_all = {k: set() for k in keys}
    pub_tail, pub_rows, seen = 0, set(), set()
    for d in data:
        va, end, _st, name, sized = d
        if va in seen or not (lo <= va < vend):
            continue
        seen.add(va)
        i = allv.index(va)
        nxt = allv[i + 1] if i + 1 < len(allv) else va + 4
        if va in d162:
            cl, w = "d162", d162[va]["w"]
        elif name in pubnames:
            if va >= rend:
                pub_tail += 1
                pw = (end - va) if sized else min(nxt - va, 4)
                pub_rows |= {r for t in range(va, va + pw) for r in refs.get(t, ())}
            continue
        else:
            cl, w = "other", (end - va) if sized else min(nxt - va, 4)
        if va + w <= rend:
            reg = "stored"
        elif va >= rend:
            reg = "tail"
        else:
            continue
        cnt[(reg, cl)][0] += 1
        if reg == "stored" and not zero(img.rbytes(va, w)):
            continue
        cnt[(reg, cl)][1] += 1
        rows = sorted({r for t in range(va, va + w) for r in refs.get(t, ())})
        m = [r for r in rows if r in matched]
        h = [r for r in rows if r not in matched and r in held]
        n = [r for r in rows if r not in matched and r not in held]
        for k, lst in enumerate((m, h, n)):
            tot[(reg, cl)][k] += len(lst)
        rows_all[(reg, cl)] |= set(rows)
        print(f"- {reg} {cl} {hx(va)} `{pin_rows.mask(name)}` w{w}: rows {len(rows)} (matched {len(m)}, held "
              f"{len(h)}, never {len(n)})" + (": " if rows else "")
              + ", ".join(f"{hx(r)}{'=M' if r in matched else '=H' if r in held else ''}" for r in rows))
    for k in keys:
        print(f"- {k[0]} {k[1]}: members {cnt[k][0]}, in class {cnt[k][1]}; referring rows {len(rows_all[k])} "
              f"(matched {tot[k][0]}, held {tot[k][1]}, never attempted {tot[k][2]})")
    print(f"- public data pins in the tail (not statics; a row is affected only if its unit defines one): {pub_tail}; "
          f"referring rows {len(pub_rows)} (matched {len(pub_rows & matched)}, held {len(pub_rows - matched & held)}, "
          f"never attempted {len(pub_rows - matched - held)})")
    where = defaultdict(int)
    for b in bul:
        s, part = rsec_part(img, b["va"], b["w"])
        where[f"{s['name'] if s else '?'} {part}"] += 1
    print("- retail XBE sections named .bss: " + str(sum(s["name"] == ".bss" for s in c["x"]["sections"])))
    print("- D162 data pins by retail section: " + "; ".join(f"{k} {v}" for k, v in sorted(where.items())))


DECL = r"^\s*static\b[^;(]*\b{n}\b\s*(\[[^\]]*\]\s*)*(=|;)"


def part_e(bul, refs, matched, held):
    print("## E D162 statics declared in src/")
    files = [p for p in sorted(SRC.rglob("*")) if p.suffix.lower() in (".c", ".cpp", ".h", ".inl")]
    texts = {p: p.read_text(encoding="utf-8", errors="replace").splitlines() for p in files}
    tally, names_units, fr = defaultdict(int), set(), defaultdict(lambda: [set(), set()])
    for b in bul:
        n = b["rec"]
        rx = re.compile(DECL.format(n=re.escape(n)))
        hits = []
        for p, lines in texts.items():
            depth, guard = 0, []
            for i, ln in enumerate(lines):
                s = ln.strip()
                if s.startswith("#if"):
                    guard.append("NON_MATCHING" in s and not s.startswith("#ifndef"))
                elif s.startswith("#endif") and guard:
                    guard.pop()
                if rx.match(ln):
                    hits.append((p, i, any(guard)))
        if not hits:
            tally["no declaration"] += 1
            continue
        for p, i, g in hits:
            ln = texts[p][i]
            com = ln.split("//", 1)[1] if "//" in ln else (ln.split("/*", 1)[1] if "/*" in ln else None)
            prev = " ".join(texts[p][j].strip() for j in range(max(0, i - 3), i))  # up to 3 lines above
            if com is not None and re.search(r"\bNAME:\s*proto-pdb:default\.pdb", com):
                form = "NAME: proto-pdb tag"
            elif com is not None:
                form = "plain comment"
            elif texts[p][i - 1].strip().startswith(("//", "/*")) and (n in prev or "S_LDATA32" in prev):
                form = "comment above"
            else:
                form = "nothing"
            stage1 = any(re.match(r"^\s*(//|/\*)\s*NAMES:", ln2) for ln2 in texts[p])
            if stage1:
                names_units.add(p)
            tally[form] += 1
            rows = {r for t in range(b["va"], b["va"] + b["w"]) for r in refs.get(t, ())}
            m, h = rows & matched, rows - matched & held
            fr[form][0] |= m
            fr[form][1] |= h
            print(f"- {hx(b['va'])} `{b['name']}` {p.relative_to(REPO).as_posix()}:{i + 1} {form}"
                  f"{' guarded' if g else ''}{' NAMES-unit' if stage1 else ''}; rows matched {len(m)}, held {len(h)}, "
                  f"never {len(rows - m - h)}")
    print("- forms: " + "; ".join(f"{k} {v}" for k, v in sorted(tally.items())))
    print("- referring rows by form: " + "; ".join(f"{k} matched {len(v[0])} held {len(v[1])}" for k, v in sorted(fr.items())))
    print(f"- units with `// NAMES:` holding a D162 static: {len(names_units)}"
          + (": " + ", ".join(p.relative_to(REPO).as_posix() for p in sorted(names_units)) if names_units else ""))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--scratch", required=True)
    a = ap.parse_args()
    scr = Path(a.scratch).resolve()
    if not scr.is_relative_to(REPO / ".run"):
        refuse(f"--scratch {scr} is not under .run/")
    c = load()
    bul = d162_bullets()
    print(f"D162 data bullets: {len(bul)}")
    funcs, data = pinned(c)
    recs = file_scope_data(c)
    part_a(c, bul, data, recs)
    refs = referrers(c, funcs)
    matched, held = statuses(funcs)
    part_b(c, bul, funcs, data, refs, matched, held)
    part_e(bul, refs, matched, held)
    return 0


if __name__ == "__main__":
    sys.exit(main())
