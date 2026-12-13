"""7.4 T9.c3 (V7.4-S9 singles): plant each ??1 pin, rename and hand line of the T19/T20 single items in a scratch
clone's pin files, run `tools/pin_rows.py --build B` once per plant, print `<item> admitted|refused <reason>`.

Run in a clone only (C0081; the cwd's folder name must start with `clone-`), through inclone:
  PY tools/inclone.py clone-<name> -- {PY} <this file> --build <built objects dir>
The build dir comes from `PY tools/build.py --src src --out <dir>` (the clone's src equals the working copy's);
a dir with no .obj stops the run with that command. Each plant edits config/retail/symbols_pin.txt (each row keeps
its own line ending: a new row takes the eol of the row it follows), config/pin_hand.txt and
docs/evidence/compiler_pin.md (hand plants), runs pin_rows, then restores the three files byte for byte. The run
refuses to start when any of them differs from HEAD. Admitted = pin_rows exit 0 with 0 fails (the clone's baseline
is 0 fails; checked first). Refused = the FAIL lines (class, VA, name). Names, VAs and reasons only (D46).
Exit 0 when every plant ran and every file was restored; 1 a baseline fail or a restore mismatch; 2 a refusal.
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

PIN = Path("config/retail/symbols_pin.txt")
HAND = Path("config/pin_hand.txt")
EVID = Path("docs/evidence/compiler_pin.md")
FOLD = "proto-pdb-public+fold-alias+callee-bytes disasm-verified"
CALLEE = "proto-pdb-public+site-corr+callee-bytes disasm-verified"
HAND_PP = "proto-pdb-public+retail-disasm"  # hand route, claims a public
HAND_RD = "retail-disasm"  # hand route, no public claimed
HEAD = "### Hand pins (7.4 T9.c3 plant)"


def row(va, size, name, tag):
    return f"0x{va:08X} func 0x{size:X} {name} {tag}"


# Plants: (item, [ops]). Ops: ("add", va, row) after the last row at va (the cut label, C0130/C0171); ("new", va,
# rows) where va has no row, before the first row of a higher VA; ("drop", va, name); ("last", va, name) moves the row
# after the last row at va; ("retag", va, name, tag) rewrites the row's tag; ("hand", va, size, name, tag, why) adds a
# row with a hand tag, its pin_hand line and its compiler_pin bullet (C0116); ("rehand", va, name, why) retags an
# existing row to the hand tag HAND_PP with the same two lines.
CRITTER = ["CannonMain", "VinceDrinkjug", "MirrorUrnMain", "PipeGasMain"]
WALK = 0x00136462
PLANTS = []
for c in CRITTER:
    d = f"??1{c}@@UAE@XZ"
    PLANTS.append((f"dtor-{c}@0x000186B2-fold", [("add", 0x000186B2, row(0x000186B2, 0x1A, d, FOLD))]))
    PLANTS.append((f"dtor-{c}@0x000E2D89-fold", [("add", 0x000E2D89, row(0x000E2D89, 0x1C, d, FOLD))]))
    PLANTS.append((f"dtor-{c}@0x000186B2-hand", [("hand", 0x000186B2, 0x1A, d, HAND_RD,
                   f"??_7{c} slot 0 = ??_G{c} 0x000E2D89, which calls 0x000186B2 (symbols.txt ??1CritterMain)")]))
PLANTS += [
    ("dtor-VinceWalkOut@0x00136462-fold", [("add", WALK, row(WALK, 0x2A, "??1VinceWalkOut@@UAE@XZ", FOLD))]),
    ("dtor-VinceWalkOut@0x00136462-hand", [("hand", WALK, 0x2A, "??1VinceWalkOut@@UAE@XZ", HAND_RD,
      "??_7VinceWalkOut slot 0 = 0x00136462, a ??_G body with the member and ??1SwampScript calls inline")]),
    ("sdd-VinceWalkOut@0x00136462-fold4", [("new", WALK, [row(WALK, 0x2A, n, FOLD) for n in (
        "??_EWalkWayIntactMain@@UAEPAXI@Z", "??_GWalkWayIntactMain@@UAEPAXI@Z", "??_EVinceWalkOut@@UAEPAXI@Z",
        "??_GVinceWalkOut@@UAEPAXI@Z")])]),
    ("sdd-VinceWalkOut@0x0004BA94-hand-wrong", [("hand", 0x0004BA94, 0x2A, "??_GVinceWalkOut@@UAEPAXI@Z", HAND_PP,
      "control: a wrong VA (an unnamed function), to see which check catches it")]),
    ("rename-0x00073BE0-StoreDoor-last", [("last", 0x00073BE0, "??_GStoreDoorMain@@UAEPAXI@Z")]),
    ("rename-0x0003F9AB-drop-RagDoll", [("drop", 0x0003F9AB, "?AnimationFinished@RagDollMain@@UAEXXZ")]),
    ("rename-0x0003F9AB-drop-TargetSwitch", [("drop", 0x0003F9AB, "?AnimationFinished@TargetSwitchMain@@UAEXXZ")]),
    ("rename-0x0003F9AB-TargetSwitch-last", [("last", 0x0003F9AB, "?AnimationFinished@TargetSwitchMain@@UAEXXZ")]),
    ("rename-0x000946F7-TrainLoad-fold-last", [("add", 0x000946F7, row(0x000946F7, 0x3,
      "?Load@TrainMain@@UAEXABVBeepTDF@@@Z", FOLD))]),
    ("rename-0x000946F7-TrainLoad-hand-last", [("hand", 0x000946F7, 0x3, "?Load@TrainMain@@UAEXABVBeepTDF@@@Z",
      HAND_PP, "proto 0x004FD174 (28 publics incl. this one; BoltroidBattle.obj proc TrainMain::Load, length 3)")]),
    ("rename-0x000E2D89-Airplane-last", [("last", 0x000E2D89, "??_GAirplaneMain@@UAEPAXI@Z")]),
    ("rename-0x000E2D89-UIHealth-last", [("last", 0x000E2D89, "??_GUIHealthMain@@UAEPAXI@Z")]),
    ("r1182-DestroyAll-callee", [("retag", 0x000C9FDF, "?DestroyAll@RegionManager@@QAEXXZ", CALLEE)]),
    ("r1182-DiaryNew-callee", [("retag", 0x00100280,
      "?New@Diary@@QAEXPBGABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z", CALLEE)]),
    ("r1182-DestroyAll-hand", [("rehand", 0x000C9FDF, "?DestroyAll@RegionManager@@QAEXXZ",
      "proto 0x004B5228 public, 5-byte jmp each side to ?clear (proto 0x004B50B0, retail 0x000C9E67)")]),
    ("r1182-DiaryNew-hand", [("rehand", 0x00100280,
      "?New@Diary@@QAEXPBGABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z",
      "proto 0x004EAE08 public, proto_map near (sim 88.24) with candidateVA 0x0010027B")]),
]


def va_of(line):
    m = re.match(rb"0x([0-9A-Fa-f]{8}) ", line)
    return int(m.group(1), 16) if m else None


def name_of(line):
    return line.split()[3].decode()


def eol(line):
    return line[len(line.rstrip(b"\r\n")):] or b"\n"


def apply(item, ops, pin, hand, evid):
    """-> (pin, hand, evid) bytes with the item's ops applied; raises SystemExit(2) on a missing anchor."""
    pl = pin.splitlines(keepends=True)
    hl, el = hand.splitlines(keepends=True), evid.splitlines(keepends=True)
    for op in ops:
        k, va = op[0], op[1]
        at = [i for i, ln in enumerate(pl) if va_of(ln) == va]
        if k == "add" and at:
            i = at[-1]
            pl.insert(i + 1, op[2].encode() + eol(pl[i]))
        elif k in ("add", "new"):  # no pin row at va (a symbols.txt-only VA): before the first row of a higher VA
            if at:
                sys.exit(f"singles: REFUSED {item}: 0x{va:08X} already has rows")
            rows = op[2] if k == "new" else [op[2]]
            i = next(i for i, ln in enumerate(pl) if va_of(ln) is not None and va_of(ln) > va)
            pl[i:i] = [t.encode() + eol(pl[i]) for t in rows]
        elif k in ("drop", "last", "retag", "rehand"):
            hit = [i for i in at if name_of(pl[i]) == op[2]]
            if len(hit) != 1:
                sys.exit(f"singles: REFUSED {item}: {len(hit)} rows of {op[2]} at 0x{va:08X}")
            i = hit[0]
            if k == "drop":
                del pl[i]
            elif k == "last":
                ln = pl.pop(i)
                j = [x for x, l2 in enumerate(pl) if va_of(l2) == va][-1]
                pl.insert(j + 1, ln.rstrip(b"\r\n") + eol(pl[j]))  # takes the eol of the row it follows
            else:
                f = pl[i].rstrip(b"\r\n").decode().split()
                tag = op[3] if k == "retag" else HAND_PP + " disasm-verified"
                pl[i] = row(va, int(f[2], 16), op[2], tag).encode() + eol(pl[i])
                if k == "rehand":
                    el, hl = hand_lines(el, hl, va, int(f[2], 16), op[2], HAND_PP, op[3])
        elif k == "hand":
            _, va, size, name, tag, why = op
            r = row(va, size, name, tag + " disasm-verified").encode()
            if at:
                pl.insert(at[-1] + 1, r + eol(pl[at[-1]]))
            else:
                i = next(i for i, ln in enumerate(pl) if va_of(ln) is not None and va_of(ln) > va)
                pl.insert(i, r + eol(pl[i]))
            el, hl = hand_lines(el, hl, va, size, name, tag, why)
    return b"".join(pl), b"".join(hl), b"".join(el)


def hand_lines(el, hl, va, size, name, tag, why):
    """compiler_pin bullet under HEAD (made at the end once) + the pin_hand row pointing at it (C0116)."""
    nl = eol(el[-1])
    if not any(ln.rstrip(b"\r\n") == HEAD.encode() for ln in el):
        if not el[-1].endswith((b"\n", b"\r")):
            el[-1] += nl
        el += [nl, HEAD.encode() + nl]
    el.append(f"- `{name}` 0x{va:08X} (size 0x{size:X}): {why}".encode() + nl)
    hl.append(f"0x{va:08X}\t{name}\tfunc\t{tag}\tevidence-found\tcompiler_pin.md:{len(el)} {HEAD}".encode()
              + eol(hl[-1]))
    return el, hl


def pin_rows(build):
    p = subprocess.run([sys.executable, "tools/pin_rows.py", "--build", build], capture_output=True, text=True)
    fails = [ln[len("FAIL pin-row "):] for ln in p.stdout.splitlines() if ln.startswith("FAIL pin-row ")]
    return p.returncode, fails, p.stdout.splitlines()[-2:] if p.stdout else [p.stderr.strip()[-300:]]


def short(f):
    """`<class> 0x<VA> <name> <file>:<line>: <why>` -> `<class> 0x<VA> <name>: <why>` (why cut to 90 chars)."""
    m = re.match(r"(\S+) (0x[0-9A-F]{8}|-) (\S+) (?:\S+:\d+: ?)?(.*)", f)
    return f"{m.group(1)} {m.group(2)} {m.group(3)}: {m.group(4).strip()[:90]}" if m else f[:200]


def reasons(fails):
    """One entry per fail line; a class with more than 2 lines is told as its count and its first line."""
    by = {}
    for f in fails:
        by.setdefault(f.split()[0], []).append(short(f))
    return "; ".join(v[0] if len(v) == 1 else (" ; ".join(v) if len(v) == 2 else f"{v[0][:150]} (+{len(v) - 1} more {k})")
                     for k, v in by.items())


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--build", required=True, help="built objects dir (build.py --out)")
    a = ap.parse_args()
    if not Path.cwd().name.startswith("clone-"):
        sys.exit("singles: REFUSED run in a scratch clone (folder name clone-*), through tools/inclone.py")
    if not any(Path(a.build).rglob("*.obj")):
        sys.exit(f"singles: REFUSED no .obj under --build; make it: PY tools/build.py --src src --out <dir>")
    dirty = subprocess.run(["git", "status", "--porcelain", "--", str(PIN), str(HAND), str(EVID)],
                           capture_output=True, text=True).stdout.strip()
    if dirty:
        sys.exit("singles: REFUSED pin files differ from HEAD; restore them first")
    orig = {p: p.read_bytes() for p in (PIN, HAND, EVID)}
    rc, fails, tail = pin_rows(a.build)
    if rc != 0 or fails:
        print(f"baseline: pin_rows rc {rc}, fails {len(fails)}; {tail}")
        return 1
    print(f"baseline: pin_rows rc 0, fails 0 ({tail[0] if tail else ''})")
    bad = 0
    for n, (item, ops) in enumerate(PLANTS, 1):
        new = apply(item, ops, orig[PIN], orig[HAND], orig[EVID])
        try:
            for p, b in zip((PIN, HAND, EVID), new):
                p.write_bytes(b)
            rc, fails, tail = pin_rows(a.build)
        finally:
            for p in (PIN, HAND, EVID):
                p.write_bytes(orig[p])
        if any(p.read_bytes() != orig[p] for p in orig):
            print(f"{item} RESTORE MISMATCH")
            bad = 1
        verdict = "admitted" if rc == 0 and not fails else "refused"
        why = reasons(fails) or (f"pin_rows rc {rc}" if rc else "pin_rows 0 fails")
        print(f"{item} {verdict} {why}")
        print(f"PROGRESS: plants {n}/{len(PLANTS)}", file=sys.stderr)
    return bad


if __name__ == "__main__":
    sys.exit(main())
