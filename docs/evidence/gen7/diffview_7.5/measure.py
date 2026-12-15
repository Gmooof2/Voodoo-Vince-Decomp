"""7.5 T5.c2 diff-view measurement: four known sites through three views (plan Context "Diff-view rule").

Cases: T20's three winners (matched at 83d484520) and Critter::CanJorgeCollideWithMe 0x000ED7EA (C0400).
Per winner: losing form = `git show 83d484520^:<path>` with ONLY its own `#ifdef NON_MATCHING` flipped (found by its
`// FUNCTION: USA <va>` marker, C0053; helper guards, i.e. guards with no FUNCTION marker in the block or 3 lines
above, only when the copy fails to compile); winning form = `git show 83d484520:<path>` as is. Critter: losing = HEAD's
guarded draft (`git show HEAD:<path>`, own guard flipped), no winning form. Both compiled as free probes (C0345):
msvc71.compile_one with build.flags_of(unit), `/I<real src dir>` first, src include root last (as packs.py). Never
match_one, never a ledger entry (D89).
Known site = the first instruction (offset in the losing obj) where the losing and winning objects of the symbol
differ: instruction lists by the va_dis printer, bytes compared outside relocation fields, relocations by target name.
Critter's site is C0400's `jne` at +0x55, confirmed when its losing obj's va_dis first difference is that line.
sites.json is written to --out and printed BEFORE any view runs.
Views, each on the losing obj vs retail: (a) `va_dis.py obj OBJ SYM VA`: its differing row is the `>>` row only;
(b) probe_form normdiff of that text, first six lines (module from --probe-form, default `git show
be07559f9:tools/probe_form.py` copied into --out: the view as it stood before T5.c1); (c) `objdiff-cli diff -1 <retail
target obj> -2 <our obj> SYM -o JSON --format json` (objdiff_cli from config/local_paths.json; target obj =
derived/delink/retail-<pin8>/<unit with \\ -> __>, as gate.py builds it), rows with a diff_kind, in order.
"Places" = the known site's offset is among the view's first three differing rows. Prints the 4x3 table, each cell's
first three offsets, the task-(d) count (objdiff places and both va_dis and probe_form miss; (d) funded only if >= 2),
and per winner whether the rebuilt losing form sufficed (compiled, and its va_dis first difference is an offset the
83d484520^ guard comment lines record as `+0x..`).
Output only under --out (must lie under REPO/.run/; holds game-derived disassembly, D46). Source copies and compile
scratch (<out>/work/) are deleted at the end; objs stay in <out>/objs/ as the views' inputs. Exit 0 when every view
ran, 1 when a compile or view failed, 2 usage or refusal.
usage: measure.py --out .run/<phase>/<dir> [--probe-form PATH]
"""
import argparse
import importlib.util
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

REPO = next(d for d in Path(__file__).resolve().parents if (d / "tools" / "build.py").is_file())
sys.path.insert(0, str(REPO / "tools"))
import build  # noqa: E402
import coff_info  # noqa: E402
import msvc71  # noqa: E402
import va_dis  # noqa: E402
import vv_inputs  # noqa: E402

PY = sys.executable
SRC = REPO / "src"
GUARD = "#ifdef NON_MATCHING"
WIN = "83d484520"
PF_REV = "be07559f9"
XBE_PIN8 = "2953b782"  # config/matched_set.toml xbe_sha1[:8]; asserted at start
VIEWS = ("va_dis", "probe_form", "objdiff")

CASES = [  # (short, VA, mangled symbol, path, unit, losing rev, winning rev or None)
    ("Rocket", "00081BCB", "?FrameTick@RocketMain@@UAEXXZ",
     "src/Apps/Vince/scripts/french_quarter/Rocket.cpp", "Xbox\\OfficialRelease\\Rocket.obj", WIN + "^", WIN),
    ("FallOfDoom", "000F8041", "?FrameTick@VinceFallOfDoom@@UAEXXZ",
     "src/Apps/Vince/core/Vince.cpp", "core\\XBox\\OfficialRelease\\Vince.obj", WIN + "^", WIN),
    ("CheckLineAgainstSphere", "000B1F90",
     "?CheckLineAgainstSphere@CollidableNode@@QBE?AV?$Ptr@VCollisionResultObject@@@@ABUVector3@@0M0M@Z",
     "src/Libs/Swamp/Xbox/Official_Release/SwampCollide.cpp", "Xbox\\Official_Release\\SwampCollide.obj",
     WIN + "^", WIN),
    ("Critter", "000ED7EA", "?CanJorgeCollideWithMe@Critter@@UBE_NPBVSwampSceneNode@@ABUVector3@@@Z",
     "src/Apps/Vince/core/Critter.cpp", "core\\XBox\\OfficialRelease\\Critter.obj", "HEAD", None),
]
CRITTER_SITE = (0x55, "jne")  # C0400 (a byte offset: the site is the instruction holding it)


def git_show(rev, path):
    r = subprocess.run(["git", "-C", str(REPO), "show", f"{rev}:{path}"], capture_output=True)
    if r.returncode != 0:
        raise SystemExit(f"measure: git show {rev}:{path} failed: {r.stderr.decode(errors='replace').strip()}")
    return r.stdout.decode("utf-8")


def guard_spans(lines):
    """[(start, end)] of `#ifdef NON_MATCHING` blocks (depth-matched #endif); packs.py's."""
    out = []
    for i, l in enumerate(lines):
        if l.strip() == GUARD:
            d = 0
            for j in range(i, len(lines)):
                s = lines[j].strip()
                if s.startswith("#if"):
                    d += 1
                elif s.startswith("#endif"):
                    d -= 1
                    if d == 0:
                        out.append((i, j))
                        break
    return out


def compile_form(raw, path, va, flip_own, wd, tag):
    """-> (obj or None, info). flip_own: flip the marker's own guard (losing form); helper guards only on failure."""
    crlf = "\r\n" in raw
    lines = raw.replace("\r\n", "\n").split("\n")
    pat = re.compile(rf"//\s*FUNCTION:\s*USA\s+0x{va}\b", re.I)
    info = {"rev_path": path, "flipped": [], "helpers": [], "comments": [], "fail": None}
    mk = next((i for i, l in enumerate(lines) if pat.search(l)), None)
    if mk is None:
        info["fail"] = f"no `// FUNCTION: USA 0x{va}` marker"
        return None, info
    spans = guard_spans(lines)
    flip = []
    if flip_own:
        own = None  # the first guard after the marker with only comment/blank lines between (packs.py's rule)
        for k in range(mk + 1, len(lines)):
            s = lines[k].strip()
            if s == GUARD:
                own = next(((a, b) for a, b in spans if a == k), None)
                break
            if s and not s.startswith("/"):
                break
        if own is None:
            info["fail"] = "no own `#ifdef NON_MATCHING` after the marker's comment lines"
            return None, info
        flip = [own[0]]
        info["flipped"] = [own[0] + 1]
        typo = [k for k in range(own[0] + 1, own[1]) if re.match(r"\s*/[^/*]", lines[k])]
        for k in typo:  # scratch-only: `/ note` (one slash) in the tracked draft is a syntax error once flipped
            lines[k] = lines[k].replace("/", "//", 1)
        if typo:
            info["fix"] = f"scratch-only: lone-slash comment line(s) {[k + 1 for k in typo]} made `//`"
        # guard notes: comment lines between the marker and the definition (a lone `/ ...` typo line included)
        for l in lines[mk + 1:own[1]]:
            s = l.strip()
            if s.startswith("/"):
                if not re.match(r"//\s*(PROTOTYPE|NAME|FUNCTION):", s):
                    info["comments"].append(s)
            elif s and s != GUARD:
                break
    units = build.unit_map(build.UNITS).get(Path(path).relative_to("src").as_posix().lower(), [])
    if len(units) != 1:
        info["fail"] = f"{len(units)} units map to {path}"
        return None, info
    real = REPO / path
    flags = [f"/I{real.parent}"] + build.flags_of(units[0]) + build.src_include(SRC)
    bindir = vv_inputs.load_config().get("msvc71_dir")
    wd.mkdir(parents=True, exist_ok=True)
    copy, obj = wd / real.name, wd / f"{tag}.obj"

    def go(fl):
        ls = list(lines)
        for s in fl:
            ls[s] = "#if 1"
        txt = "\n".join(ls)
        copy.write_bytes((txt.replace("\n", "\r\n") if crlf else txt).encode("utf-8"))
        if obj.exists():
            obj.unlink()
        return msvc71.compile_one(bindir, copy, flags, obj, scratch=wd)
    ok, codes, text = go(flip)
    if not ok and flip_own:
        helpers = [s for s, e in spans if s != flip[0]
                   and not any("FUNCTION:" in l for l in lines[max(0, s - 3):e + 1])]
        info["helpers"] = [s + 1 for s in helpers]
        info["first_fail"] = " ".join(codes)
        ok, codes, text = go(flip + helpers)
    if not ok:
        info["fail"] = f"compile failed {codes}: {text[:300]}"
        return None, info
    return obj, info


def insns(obj, sym):
    """va_dis-style instruction list of sym in obj: [(off, bytes, text, ((rel_off, target name), ...))]."""
    data = obj.read_bytes()
    c = coff_info.parse(data)
    hit = next((s for s in c["symbols"].values() if s["name"] == sym and s["section"] > 0), None)
    if hit is None:
        raise SystemExit(f"measure: {sym} not defined in {obj}")
    sec = c["sections"][hit["section"] - 1]
    start = hit["value"]
    end = min([s["value"] for s in c["symbols"].values()
               if s["section"] == hit["section"] and s["value"] > start and s["class"] in (2, 3, 6)] + [sec["size"]])
    buf = data[sec["rawPtr"] + start:sec["rawPtr"] + end]
    rel = {r["offset"] - start: c["symbols"][r["symbol"]]["name"] for r in sec["relocs"] if start <= r["offset"] < end}
    out = []
    for a, b, t in va_dis.lines(buf, 0):
        rs = tuple((q - a, rel[q]) for q in range(a, a + len(b)) if q in rel)
        mask = {o + k for o, _ in rs for k in range(4)}
        out.append((a, bytes(0 if j in mask else x for j, x in enumerate(b)), t, rs))
    return out


def first_site(lose, win, skip_displaced=False):
    """skip_displaced: pass over a jump/call that differs only in its target (same mnemonic and length, C0053)."""
    for k in range(max(len(lose), len(win))):
        lo, wo = (lose[k] if k < len(lose) else None), (win[k] if k < len(win) else None)
        if (skip_displaced and lo and wo and len(lo[1]) == len(wo[1]) and lo[3] == wo[3]
                and lo[2].split()[0] == wo[2].split()[0] and re.match(r"j\w+$|call$|loop\w*$", lo[2].split()[0])):
            continue
        if lo is None or wo is None or lo[1:2] + lo[3:] != wo[1:2] + wo[3:]:
            return {"index": k, "offset": lo[0] if lo else None, "mnemonic": lo[2].split()[0] if lo else None,
                    "losing": lo[2] if lo else None, "winning": wo[2] if wo else None}
    return None


def va_dis_obj(obj, sym, va):
    r = subprocess.run([PY, str(REPO / "tools" / "va_dis.py"), "obj", str(obj), sym, va],
                       capture_output=True, text=True, errors="replace")
    m = re.search(r"first difference: line \d+, ours \+0x([0-9A-F]+)", r.stdout)
    return r.returncode, r.stdout + r.stderr, (int(m.group(1), 16) if m else None)


def row_off(s):
    s = s.strip()[:4]
    return int(s, 16) if re.fullmatch(r"[0-9A-Fa-f]{4}", s) else None


def objdiff_rows(cli, target, obj, sym, js):
    p = subprocess.run([cli, "diff", "-1", str(target), "-2", str(obj), sym, "-o", str(js), "--format", "json"],
                       stdin=subprocess.DEVNULL, capture_output=True, text=True, errors="replace")
    if p.returncode != 0 or not js.is_file():
        return None, f"objdiff-cli rc {p.returncode}: {(p.stdout + p.stderr).strip()[-300:]}"
    d = json.loads(js.read_text(encoding="utf-8"))
    side = {}
    for k in ("left", "right"):
        hit = [s for s in d.get(k, {}).get("symbols", []) if s.get("name") == sym]
        if len(hit) != 1:
            return None, f"objdiff json: {len(hit)} `{sym}` symbols on the {k} side"
        side[k] = hit[0]
    base = int(side["right"].get("address", 0))  # protobuf JSON omits a zero address
    L, R = side["left"].get("instructions", []), side["right"].get("instructions", [])
    rows = []
    for k in range(max(len(L), len(R))):
        lr, rr = (L[k] if k < len(L) else {}), (R[k] if k < len(R) else {})
        kind = rr.get("diff_kind") or lr.get("diff_kind")
        if kind and kind != "DIFF_NONE":
            ri = rr.get("instruction")
            rows.append({"row": k, "kind": kind, "offset": int(ri.get("address", 0)) - base if ri else None,
                         "ours": ri.get("formatted") if ri else None,
                         "retail": (lr.get("instruction") or {}).get("formatted")})
    return rows, f"match_percent {side['right'].get('match_percent')}"


def hx(o):
    return "-" if o is None else f"+0x{o:X}"


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--out", required=True)
    ap.add_argument("--probe-form", default=None)
    a = ap.parse_args(argv)
    out = Path(a.out).resolve()
    if not out.is_relative_to((REPO / ".run").resolve()):
        print(f"measure: REFUSED --out {out} is not under {REPO / '.run'} (game-derived output, D46)", file=sys.stderr)
        return 2
    ms = (REPO / "config" / "matched_set.toml").read_text(encoding="utf-8")
    if f'xbe_sha1 = "{XBE_PIN8}' not in ms:
        print(f"measure: REFUSED matched_set.toml xbe_sha1 no longer starts {XBE_PIN8}", file=sys.stderr)
        return 2
    tdir = REPO / "derived" / "delink" / f"retail-{XBE_PIN8}"
    out.mkdir(parents=True, exist_ok=True)
    work, objs, views = out / "work", out / "objs", out / "views"
    for d in (objs, views):
        d.mkdir(exist_ok=True)
    if a.probe_form:
        pf_path = Path(a.probe_form).resolve()
    else:
        pf_path = out / f"probe_form_{PF_REV}.py"
        pf_path.write_text(git_show(PF_REV, "tools/probe_form.py"), encoding="utf-8", newline="\n")
    spec = importlib.util.spec_from_file_location("probe_form_view", pf_path)
    pf = importlib.util.module_from_spec(spec)
    sys.dont_write_bytecode = True  # no __pycache__ beside the copied view
    spec.loader.exec_module(pf)
    cli = str(vv_inputs.load_config()["objdiff_cli"])
    bad = 0

    # 1. forms and known sites, recorded before any view
    sites, losing = {}, {}
    try:
        for short, va, sym, path, unit, lrev, wrev in CASES:
            lobj, linfo = compile_form(git_show(lrev, path), path, va, True, work / short, "losing")
            rec = {"va": f"0x{va}", "symbol": sym, "path": path, "losing_rev": lrev, "winning_rev": wrev,
                   "losing_compile": {k: v for k, v in linfo.items() if k != "comments"},
                   "guard_notes": linfo["comments"]}
            if lobj is None:
                bad = 1
                rec["site"] = None
                sites[short] = rec
                continue
            keep = objs / f"{short}.losing.obj"
            shutil.copyfile(lobj, keep)
            losing[short] = keep
            if wrev:
                wobj, winfo = compile_form(git_show(wrev, path), path, va, False, work / short, "winning")
                rec["winning_compile"] = winfo
                if wobj is None:
                    bad = 1
                    rec["site"] = None
                else:
                    wkeep = objs / f"{short}.winning.obj"
                    shutil.copyfile(wobj, wkeep)
                    rec["winning_va_dis_rc"] = va_dis_obj(wkeep, sym, va)[0]
                    L, W = insns(keep, sym), insns(wkeep, sym)
                    rec["site"] = first_site(L, W)
                    if rec["site"]:
                        rec["site"]["source"] = "first losing/winning instruction difference"
                    alt = first_site(L, W, skip_displaced=True)  # recorded, not the table's site (brief: the first)
                    if alt and rec["site"] and alt["offset"] != rec["site"]["offset"]:
                        rec["site_non_displaced"] = alt
            else:
                rc, _, off = va_dis_obj(keep, sym, va)
                L = insns(keep, sym)
                hold = next(((o, t.split()[0]) for o, b, t, _ in L if o <= CRITTER_SITE[0] < o + len(b)), (None, None))
                rec["site"] = {"offset": hold[0], "mnemonic": hold[1], "source": f"C0400 byte {hx(CRITTER_SITE[0])}",
                               "confirmed": rc == 1 and off == hold[0] and hold[1] == CRITTER_SITE[1],
                               "va_dis_first_difference": hx(off)}
            sites[short] = rec
    finally:
        shutil.rmtree(work, ignore_errors=True)
    (out / "sites.json").write_text(json.dumps(sites, indent=2) + "\n", encoding="utf-8", newline="\n")
    print("== sites.json (written before any view)")
    for short, rec in sites.items():
        s = rec.get("site")
        print(f"{short} {rec['va']}: " + ("NO SITE" if not s else
              f"{hx(s['offset'])} {s['mnemonic']} ({s['source']}"
              + (f", confirmed {s['confirmed']}" if "confirmed" in s else f"; losing `{s['losing']}` "
                 f"winning `{s['winning']}`; winning va_dis rc {rec.get('winning_va_dis_rc')}") + ")"))
    sys.stdout.flush()

    # 2. views on each losing obj vs retail
    table, suff, alts = {}, {}, {}
    for short, va, sym, path, unit, lrev, wrev in CASES:
        rec = sites[short]
        site = (rec.get("site") or {}).get("offset")
        if short not in losing:
            table[short] = {v: (None, []) for v in VIEWS}
            suff[short] = "no: losing form did not compile"
            continue
        obj = losing[short]
        rc, text, first = va_dis_obj(obj, sym, va)
        span = next(((o, o + len(b)) for o, b, _, _ in insns(obj, sym) if o == first), (first, (first or 0) + 1))
        (views / f"{short}.va_dis.txt").write_text(text, encoding="utf-8", newline="\n")
        cells = {"va_dis": [first] if first is not None else []}
        nd = pf.normdiff(text)
        (views / f"{short}.normdiff.txt").write_text("\n".join(nd) + "\n", encoding="utf-8", newline="\n")
        cells["probe_form"] = [row_off(ln) for ln in nd[:6]][:3]
        target = tdir / build_tname(unit)
        if not target.is_file():
            print(f"measure: retail target obj missing {target}; rebuild it with tools/delink.py (not run here)")
            od, note = None, "target missing"
        else:
            od, note = objdiff_rows(cli, target, obj, sym, views / f"{short}.objdiff.json")
        if od is None:
            bad = 1
            print(f"{short}: objdiff view failed: {note}")
            cells["objdiff"] = []
        else:
            (views / f"{short}.objdiff_rows.json").write_text(json.dumps(od, indent=1) + "\n", encoding="utf-8",
                                                              newline="\n")
            cells["objdiff"] = [r["offset"] for r in od[:3]]
            print(f"{short}: objdiff {note}, {len(od)} differing rows")
        print(f"{short}: va_dis rc {rc}, normdiff {len(nd)} lines")
        table[short] = {v: (site is not None and site in cells[v], cells[v]) for v in VIEWS}
        alt = (rec.get("site_non_displaced") or {}).get("offset")
        if alt is not None:
            alts[short] = (alt, rec["site_non_displaced"]["mnemonic"], {v: alt in cells[v] for v in VIEWS})
        if wrev:
            notes = sorted({int(m, 16) for c in rec["guard_notes"] for m in re.findall(r"\+0x([0-9A-Fa-f]+)", c)})
            ok = first is not None and any(span[0] <= n < span[1] for n in notes)
            fx = rec["losing_compile"].get("fix")
            suff[short] = (f"{'yes' if ok else 'no'}: compiled{' after ' + fx if fx else ''}, "
                           f"va_dis first difference {hx(first)} (instruction bytes {hx(span[0])}..{hx(span[1] - 1)}); "
                           f"guard notes record {', '.join(hx(n) for n in notes) or 'none'}")

    # 3. table, verdict, sufficed
    lines = ["case | site | " + " | ".join(VIEWS)]
    for short, _, _, _, _, _, _ in CASES:
        s = sites[short].get("site") or {}
        lines.append(f"{short} | {hx(s.get('offset'))} {s.get('mnemonic') or ''} | " + " | ".join(
            f"{'yes' if table[short][v][0] else 'no'} [{', '.join(hx(o) for o in table[short][v][1])}]"
            for v in VIEWS))
    d_count = sum(1 for short in table if table[short]["objdiff"][0]
                  and not table[short]["va_dis"][0] and not table[short]["probe_form"][0])
    lines.append(f"(d) verdict: {d_count} case(s) where objdiff places and both va_dis and probe_form miss; "
                 f"(d) {'funded (>= 2)' if d_count >= 2 else 'not funded (< 2)'}")
    for short, (o, mn, pl) in alts.items():
        lines.append(f"note {short}: site is a displaced jump; first non-displaced difference {hx(o)} {mn}: "
                     + ", ".join(f"{v} {'yes' if pl[v] else 'no'}" for v in VIEWS))
    for short, v in suff.items():
        if short != "Critter":
            lines.append(f"sufficed {short}: {v}")
    lines.append(f"probe_form view: {pf_path}")
    (out / "table.txt").write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    print("== table (" + str(out / "table.txt") + ")")
    print("\n".join(lines))
    return bad


def build_tname(u):
    """gate.py _tname: unit -> delinked target file name."""
    name = u.replace("\\", "__").replace("/", "__")
    return name if name.lower().endswith(".obj") else name + ".obj"


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
