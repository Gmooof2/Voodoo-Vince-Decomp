"""7.4 T9.c2 measurement (D156, D129, D152, D78): the slot-0 fold-alias pins of V7.4-S8's 28 fold targets and the
7.3 T19 fold items (V7.4-S9), each planted alone in a scratch clone's symbols_pin.txt and checked by the existing route
(`tools/pin_rows.py --build <dir>`, the CLI, one subprocess per plant), then all admitted plants together.

Per (fold VA, class): the class's own `??_G<C>@@` prototype public, else its `??_E<C>@@` (D78: PDB publics only; none ->
`no-proto-public`, no plant); a (VA, name) row already in symbols_pin.txt -> `already-pinned` (D152), no plant. Row:
`0x<VA8> func <size> <name> proto-pdb-public+fold-alias+callee-bytes disasm-verified`, size = the retail size at the VA
(an existing func row there, else symbols.txt), else the prototype proc length (noted). Inserted after the last row at a
VA <= the plant's, with that row's eol (C0426); the original bytes are restored after every run and checked at the end.
No-VA targets (S8 `no VA`) and RoachMain+00: the class's ??_7 retail VA from symbols_pin/symbols.txt, else the vptr
imm32 its ctor (S8's blocked row) stores; slot 0 = the retail dword there; the names at it.
Control: ??_GAppleMain (fold 0x0003C6C8) planted at 0x00025012 must be refused.

Run from the repo root of a clone under game_dir (refuses anywhere else; never the working copy):
  PY docs/evidence/gen7/naming_7.4/folds.py --build .run/<phase>/build   (build.py --out first)
Writes folds.txt beside this file; prints counts. Exit 0 when admitted + refused = plants and the control is refused.
Output: names, VAs and counts only (D46)."""
import argparse
import json
import re
import subprocess
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[3]
sys.path.insert(0, str(REPO / "tools"))
import pin_rows  # noqa: E402

TAG = "proto-pdb-public+fold-alias+callee-bytes"
# V7.4-S8 (validation.md:4779): fold VA or None, classes, blocked rows, freed rows ('*' rows for singles)
S8 = [
    (0x00025012, "EvilVinceBeginRegionMain FlameWallMain GatesRegionMain PterybombMain VinceInWindmill "
     "VinceKickedByHorse VinceLeaveBurlesque VinceLeaveStore1 VinceLeaveTheater VincePlayHorn VinceSwitch VinceWalkIn "
     "VinceWindmillGibletsMain WalkwayDebrisMain",
     [0x00027F76, 0x000281E1, 0x0004300B, 0x000707B9, 0x00071CE0, 0x00071F19, 0x000720CF, 0x00072A10, 0x00086624,
      0x0008AAE0, 0x0008B14A, 0x0009D8D9, 0x00128885, 0x00136655], [0x000281E1, 0x000720CF, 0x0008AAE0, 0x0008B14A]),
    (0x0003C6C8, "AppleMain BowlingBallMain HeavyObjectMain MasqueradeMaskMain MoneyMain PopcornMain SpringMain",
     [0x0003DF74, 0x0005C23D, 0x000713BF, 0x0007151A, 0x000718D9, 0x00085F61, 0x0010F0F8],
     [0x0003DF74, 0x00085F61, 0x0010F0F8]),
    (0x000E2D89, "ClockPlatformMain ClownMissileMain RidesCannonMain SewingBulletMain TrainingSignMain VinceCutScene "
     "VinceThrowApple WrenchMain",
     [0x000412BC, 0x0004A6A3, 0x0004FE45, 0x0007F8C3, 0x00084624, 0x00086091, 0x0012264A, 0x00136907],
     [0x000412BC, 0x00136907]),
    (0x00073BE0, "VinceGatekeeperJam VincePinHitMain ZombieCryptMain", [0x00058A18, 0x00061AE6, 0x00061BE3],
     [0x00061AE6]),
    (0x0006C681, "GateHarpMain SwitchMuseumMain", [0x00061953, 0x0008B485], [0x00061953]),
]
for _va, _c, _r, _star in [
        (0x000223AC, "MirrorMonsterRegionMain", 0x00043720, 1), (0x000406B0, "BarMain", 0x000615D3, 1),
        (0x00057FFA, "CryptImpMain", 0x00057F9A, 1), (0x0005F9A5, "BellRingerMain", 0x0006C088, 1),
        (0x000F51F5, "MonsterMain", 0x000F5020, 1), (0x000F89C0, "VinceClockPlatform", 0x0008459D, 1),
        (0x000244CE, "BakeryRegionMain", 0x0007021B, 0), (0x00025128, "CreditsScroll", 0x0013C326, 0),
        (0x0003E9CA, "TrapBubbaGatorMain", 0x0003E917, 0), (0x000576D3, "MuseumUpperDeckCam", 0x000753BD, 0),
        (0x0007823D, "VinceInBlender", 0x00077FD9, 0), (0x0007C238, "TerradactylMain", 0x0008BABE, 0),
        (0x000841A6, "DigitalClockHud", 0x00083F7A, 0), (0x000F4F4E, "MonsterGiblets", 0x000F4E73, 0),
        (0x00107FBF, "CrossBowMain", 0x0009C3EC, 0), (0x001212EE, "GateMoleMain", 0x0005FEED, 0),
        (0x001228D0, "GbcmlMain", 0x000585CA, 0), (0x0012A10D, "VinceCarryLight", 0x00129E56, 0),
        (0x001337F7, "RoachMain", 0x001333B2, 0), (None, "CrawdadJimmyMain", 0x0006A74F, 0),
        (None, "MoleTombMain", 0x0005F92A, 0), (None, "LanternMain", 0x0006A615, 0), (None, "Beret", 0x0008FEDF, 0)]:
    S8.append((_va, _c, [_r], [_r] if _star else []))
# V7.4-S9 (validation.md:4784), 7.3 T19 fold items: (VA, class, the row it blocks, the other pins the row needs)
# 7.4 T16.c1: was credited freed automatically ([r], [r]); S9 says BubbaTrapRegionMain's row is "freed 0 alone" (it also
# needs ?LeavingRegion@BubbaTrapRegionMain 0x00023083, V7.4-K15), so a row counts freed only when every other pin it
# needs is a row in the pin file the run reads (`--tally` recomputes against the current pins).
T19 = [(0x00025012, "KosmoEnter", 0x000773A4, []), (0x000223AC, "MuseumUpperDeckRegionMain", 0x0007548C, []),
       (0x00025012, "BubbaTrapRegionMain", 0x0003E1A5,
        [(0x00023083, "?LeavingRegion@BubbaTrapRegionMain@@UAEXPAVSwampSceneNode@@@Z")])]
CONTROL = (0x00025012, "AppleMain")
SLOT0_CHECK = {"RoachMain", "CrawdadJimmyMain", "MoleTombMain", "LanternMain", "Beret"}


def has_row(s, va, name):
    return any(r.get("name") == name for r in s.by_row_va.get(va, ()))


def tally(s):
    """7.4 T16.c1 `--tally`: no plants, no clone. Each (class, fold VA) item against the current pin file: already-pinned
    (D152) or not, and the rows freed when every item's ??_G is pinned (S8 freed columns; S9 rows whose other needs are
    rows too). Prints counts; writes nothing."""
    groups = [(va, cs.split(), rows, freed, "S8") for va, cs, rows, freed in S8]
    groups += [(va, [c], [r], [r] if all(has_row(s, v, n) for v, n in need) else [], "S9") for va, c, r, need in T19]
    items = [(va, c, rows, fr, src) for va, cs, rows, fr, src in groups for c in cs]
    st, freed = Counter(), set()
    for va, cs, rows, fr, src in groups:  # a group's freed rows need every class of the group pinned
        miss = []
        for c in cs:
            v = va if va is not None else slot0(s, c, rows[0])[1]
            name, _ = own_dtor_public(s, c)
            ok = v is not None and name is not None and has_row(s, v, name)
            st[f"{src} {'pinned' if ok else 'not-pinned'}"] += 1
            if not ok:
                miss.append(c)
        if not miss:
            freed |= set(fr)
        elif fr:
            print(f"not freed: {' '.join('0x%08X' % f for f in fr)} (??_G not a row: {' '.join(miss)})")
    for va, c, r, need in T19:
        miss = [f"{n} 0x{v:08X}" for v, n in need if not has_row(s, v, n)]
        print(f"S9 0x{r:08X} {c}: other needs {'met' if not miss else 'missing ' + ', '.join(miss)}")
    print(f"tally: items {dict(sorted(st.items()))}; rows freed {len(freed)} of "
          f"{len({f for it in items for f in it[3]} | {r for _v, _c, r, _n in T19})}: "
          f"{' '.join('0x%08X' % f for f in sorted(freed))}")
    return 0


def names_at(s, va):
    return sorted({r["name"] for r in s.by_row_va.get(va, ()) if r.get("name")} | s.sy_va.get(va, set()))


def retail_va(s, name):
    vs = {r["va"] for r in s.by_row_name.get(name, ()) if r.get("va") is not None} | s.sy_name.get(name, set())
    return sorted(vs)


def own_dtor_public(s, cls):
    """-> (name or None, note): ??_G<C>@@ first, else ??_E<C>@@ (prototype publics only)."""
    g = sorted(n for n in s.byname if n.startswith(f"??_G{cls}@@"))
    e = sorted(n for n in s.byname if n.startswith(f"??_E{cls}@@"))
    if g:
        return g[0], ("+??_E" if e else "")
    if e:
        return e[0], "??_E only"
    return None, "no-proto-public"


def ctor_vptr(s, ctor_va):
    """-> the imm32 VAs a retail ctor stores (`mov dword [mem], imm32` into a non-exec retail section), in order."""
    from iced_x86 import Decoder, OpKind
    size = next((r["size"] for r in s.by_row_va.get(ctor_va, ()) if r.get("size")), None)
    size = size or max((sz for (v, _n), sz in s.sy_size.items() if v == ctor_va), default=0x100)
    out = []
    for ins in Decoder(32, s.img.rbytes(ctor_va, size), ip=ctor_va):
        if ins.op_count == 2 and ins.op0_kind == OpKind.MEMORY and ins.op1_kind == OpKind.IMMEDIATE32 \
                and ins.memory_size == 4:  # MemorySize UInt32/Int32/DwordOffset all size 4
            v = ins.immediate32
            if s.img.rlo <= v < s.img.rhi and v not in out:
                out.append(v)
    return out


def slot0(s, cls, ctor):
    vt = f"??_7{cls}@@6B@"
    vas = retail_va(s, vt)
    src = "??_7 row"
    if not vas:
        vas, src = ctor_vptr(s, ctor)[:1], "ctor vptr imm32"
    if not vas:
        return None, None, src, []
    t = int.from_bytes(s.img.rbytes(vas[0], 4), "little")
    return vas[0], t, src, names_at(s, t)


def size_at(s, va, name):
    rs = [r["size"] for r in s.by_row_va.get(va, ()) if r.get("kind") == "func" and r.get("size")]
    if rs:
        return rs[0], "pin row"
    sy = [sz for (v, _n), sz in s.sy_size.items() if v == va]
    if sy:
        return sy[0], "symbols.txt"
    pv = sorted(s.byname.get(name, ()))
    return (s.procs.get(pv[0]) if pv else None), "proto proc length"


def plant_bytes(orig, rows):
    lines = orig.splitlines(keepends=True)
    if lines and not lines[-1].endswith(b"\n"):
        lines[-1] += b"\n"
    for va, ln in sorted(rows):
        at, eol = len(lines), b"\n"
        for i, x in enumerate(lines):
            m = re.match(rb"0x([0-9A-F]{8}) ", x)
            if m and int(m.group(1), 16) <= va:
                at, eol = i + 1, x[len(x.rstrip(b"\r\n")):] or b"\n"
        lines.insert(at, ln.encode() + eol)
    return b"".join(lines)


def run_cli(build):
    p = subprocess.run([sys.executable, str(REPO / "tools" / "pin_rows.py"), "--build", build], cwd=REPO,
                       capture_output=True, text=True)
    fails = [ln for ln in p.stdout.splitlines() if ln.startswith("FAIL ")]
    tail = [ln for ln in p.stdout.splitlines() if ln.startswith("pin-row: ") and " rows, " in ln]
    return p.returncode, fails, (tail[0] if tail else p.stdout.strip().splitlines()[-1:] or ["?"])


def verdict(fails, base, va, name):
    new = [f for f in fails if f not in base]
    own = [f for f in new if f.split()[3:5] == [f"0x{va:08X}", name]]
    reasons = sorted({f.split(": ", 1)[1].rsplit(" (", 1)[0] for f in own})
    other = len(new) - len(own)
    return ("admitted" if not own else "refused"), reasons, other


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--build", help="built objects (build.py --out), relative to the clone root")
    ap.add_argument("--tally", action="store_true", help="7.4 T16.c1: count pinned items and freed rows against the "
                    "current pin file; no plants, no clone, writes nothing")
    a = ap.parse_args()
    if a.tally:
        return tally(pin_rows.state(None))
    if not a.build:
        ap.error("--build is required without --tally")
    game = Path(json.loads((REPO / "config" / "local_paths.json").read_text(encoding="utf-8"))["game_dir"])
    if REPO.parent.resolve() != game.resolve():
        sys.exit("folds: run from a clone under game_dir (tools/inclone.py <clone> -- {PY} ...), never in place")
    pin = pin_rows.PIN
    orig = pin.read_bytes()
    s = pin_rows.state(None)
    out, plants, res = [], [], {}
    rc0, base, t0 = run_cli(a.build)
    out.append(f"baseline: rc {rc0}; {t0}")
    if rc0 not in (0, 1):
        sys.exit(f"folds: baseline pin_rows rc {rc0}: {t0}")
    items = [(va, c, rows, freed, "S8") for va, cs, rows, freed in S8 for c in cs.split()]
    items += [(va, c, [r], [r] if all(has_row(s, v, n) for v, n in need) else [], "S9") for va, c, r, need in T19]
    out.append("# slot 0 (S8 no-VA targets and RoachMain+00)")
    s0 = {}  # every class: its own ??_7's slot 0 against the fold VA (the route itself never reads ??_7, D156)
    for i, (va, c, rows, freed, src) in enumerate(items):
        vt, t, how, nm = slot0(s, c, rows[0])
        s0[c] = ("no-??_7" if vt is None else
                 f"slot0-ok (??_7 0x{vt:08X}, {how})" if va in (None, t) else
                 f"slot0-differs (??_7 0x{vt:08X}, {how}; slot 0 0x{t:08X})")
        if c in SLOT0_CHECK:
            out.append(f"slot0 {c}: ??_7 {('0x%08X' % vt) if vt else 'none'} ({how}); slot 0 -> "
                       f"{('0x%08X' % t) if t is not None else '-'}: {' | '.join(nm) or '?'}"
                       f"{'' if va is None or va == t else f' (S8 VA 0x{va:08X} differs)'}")
            if va is None and t is not None:
                items[i] = (t, c, rows, freed, src)
    out.append("# plants (one per run)")
    for va, c, rows, freed, src in items:
        key = (va, c)
        name, note = own_dtor_public(s, c)
        if va is None:
            res[key] = ("no-va", [], note, name)
            continue
        if name is None:
            res[key] = ("no-proto-public", [], note, None)
            continue
        if any(r.get("name") == name for r in s.by_row_va.get(va, ())):
            res[key] = ("already-pinned", [], note, name)
            continue
        size, szsrc = size_at(s, va, name)
        else_va = [v for v in retail_va(s, name) if v != va]
        if else_va:
            note += f" pinned-elsewhere 0x{else_va[0]:08X}"
        if szsrc != "pin row":
            note += f" size from {szsrc}"
        plants.append((va, c, name, f"0x{va:08X} func 0x{size:X} {name} {TAG} disasm-verified"))
    vc, cc = CONTROL
    cname, _ = own_dtor_public(s, cc)
    csize, _ = size_at(s, vc, cname)
    control = (vc, cc, cname, f"0x{vc:08X} func 0x{csize:X} {cname} {TAG} disasm-verified")
    try:
        for k, (va, c, name, ln) in enumerate(plants + [control], 1):
            print(f"PROGRESS: plants {k}/{len(plants) + 1}", flush=True)
            pin.write_bytes(plant_bytes(orig, [(va, ln)]))
            rc, fails, tail = run_cli(a.build)
            v, why, other = verdict(fails, base, va, name)
            if (va, c, name) == control[:3] and k == len(plants) + 1:
                res["control"] = (v, why, other, rc)
            else:
                res[(va, c)] = (v, why, other, name)
        adm = [p for p in plants if res[p[:2]][0] == "admitted"]
        pin.write_bytes(plant_bytes(orig, [(p[0], p[3]) for p in adm]))
        rc, fails, tail = run_cli(a.build)
        new = [f for f in fails if f not in base]
        together = f"all admitted together: {len(adm)} rows planted; rc {rc}; new fails {len(new)}; {tail}"
    finally:
        pin.write_bytes(orig)
    if pin.read_bytes() != orig:
        sys.exit("folds: symbols_pin.txt not restored")
    for va, c, rows, freed, src in items:
        r = res[(va, c)]
        nm = r[3] if len(r) > 3 and r[3] else "-"
        extra = f" reasons {','.join(r[1])}" if r[0] == "refused" else ""
        extra += f" other-row-fails {r[2]}" if r[0] in ("admitted", "refused") and r[2] else ""
        extra += f" ({r[2]})" if r[0] not in ("admitted", "refused") and r[2] else ""
        out.append(f"{src} {('0x%08X' % va) if va else 'no-VA'} {c} {nm}: {r[0]}{extra} {s0[c]}"
                   f" blocks {' '.join('0x%08X' % x for x in rows)}"
                   f" freed-in-S8 {' '.join('0x%08X' % x for x in freed) or '-'}")
    notes = {}
    for va, c, rows, freed, src in items:
        name, note = own_dtor_public(s, c)
        if va is not None and name:
            sz, szsrc = size_at(s, va, name)
            ev = [v for v in retail_va(s, name) if v != va]
            n = (note + (f" pinned-elsewhere 0x{ev[0]:08X}" if ev else "") +
                 ("" if szsrc == "pin row" else f" size from {szsrc}")).strip()
            if n:
                notes[(va, c)] = n
    out.append("# notes")
    out += [f"note 0x{va:08X} {c}: {n}" for (va, c), n in sorted(notes.items())]
    out.append("# names at each fold VA (before plants)")
    for va in sorted({it[0] for it in items if it[0] is not None}):
        out.append(f"at 0x{va:08X}: {' | '.join(names_at(s, va)) or '-'}")
    v, why, other, crc = res["control"]
    out.append(f"control {control[2]} at 0x{vc:08X}: {v} reasons {','.join(why) or '-'} other-row-fails {other}")
    out.append(together)
    st = Counter(res[(it[0], it[1])][0] for it in items)
    reasons = Counter(x for it in items for x in (res[(it[0], it[1])][1] if res[(it[0], it[1])][0] == "refused"
                                                   else []))
    freed_got = sorted({f for it in items for f in it[3] if res[(it[0], it[1])][0] in ("admitted", "already-pinned")})
    out.append(f"status {dict(sorted(st.items()))}; refusal reasons {dict(sorted(reasons.items()))}")
    out.append(f"rows freed (S8/S9 freed rows whose class plant is admitted or already pinned): {len(freed_got)} "
               f"of {len({f for it in items for f in it[3]})}: {' '.join('0x%08X' % f for f in freed_got)}")
    n, adm_n = len(plants), st["admitted"]
    summ = f"plants {n} admitted {adm_n} refused {st['refused']}"
    out.append(summ)
    (HERE / "folds.txt").write_text("\n".join(out) + "\n", encoding="utf-8")
    print(summ)
    print(f"control: {v}; {together}")
    return 0 if adm_n + st["refused"] == n and v == "refused" else 1


if __name__ == "__main__":
    sys.exit(main())
