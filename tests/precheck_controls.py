"""Negative and known-good controls for tools/precheck.py (7.5 T3.c1; C0036 teeth first; cases from R7.5-007).

Usage: PY tests/precheck_controls.py [--precheck PATH | --rev REV] [--cases NAME,...]
  --precheck PATH  the precheck under test (default tools/precheck.py); --rev REV: REV's tools/precheck.py
  --cases          run only these cases (default all, in table order)
Each case runs the precheck under test, copied to <wt>/tools/precheck.py, in a git worktree at a pinned rev
(9.2.1 T7.c8, on re-cut t91r3: head = cf4d4c7c4, pre = 0c408a7c0: the 9.1 T12 finish b29fbd14f's parent, list without
its 4 rows; good-batch and R2 plant FINISH's src files and head's CUT_FILES (the cut derived/ holds); was head
1d0ba1b6a, pre 9eb282e34, 7.4 T19's 53 rows),
with config/local_paths.json copied in and derived/ as a junction. Plants are uncommitted edits in the worktree, passed
as FILE args and restored after the case. A bad case fails as expected when rc == its rc and its named line is
printed; a good case passes when rc == 0. 8.1 T6.c1: link-cleanup (good) runs the baseline twice, PRECHECK_KEEP=1
first, and passes only when derived/relink/retail-*/link/all=pre_<TAG>/ is there after that run and gone after the
plain one (the precheck removes its link folder; was: left for the next wipe). Prints per case `failed as expected` / `DID NOT FAIL as expected` /
`known-good ok` / `known-good FAILED`, then `controls: K failed as expected of N`. Exit 0 iff every bad case failed as
expected and every good case passed; 1 otherwise; 2 an unknown --cases name. Logs:
<.run/phase>/precheck_controls/<label>/<case>.log. Worktrees, the junction
and the relink link folder of the TAG are removed at the end. Never commits; never touches the main tree's src/config.
9.2.1 T7: case syms-not-file passes a symbol where the SYMS file goes (want rc 2, `REFUSED SYMS ... is not a file`).
"""
import argparse
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO / "tools"))
import byte_compare  # noqa: E402

PY = sys.executable
REVS = {"head": "cf4d4c7c4", "pre": "0c408a7c0"}  # 9.2.1 T7.c8; was {"head": "1d0ba1b6a", "pre": "9eb282e34"} (7.4)
FINISH = "b29fbd14f"  # 9.1 T12 finish: the 4 rows its gate passed, with its src; was "9ec58943d" (7.4 T19, 53 rows)
CUT_FILES = ("config/retail/units.toml", "config/units_text.txt", "config/delink_cut.sha256")  # 9.2.1 T7.c8
TAG = "precheck_ctl"
NOSUCH = "?NoSuchSymbolForControl@@YAXXZ"  # not in symbols.txt: matched_set add refuses it
LISTED = "?BackupState@GameOptions@@QAEXXZ"  # in head's list (R1, 7.4 T7)
GUARDED = "??0CryptBlockMain@@QAE@PAVSwampSceneNode@@@Z"  # guarded at head; the add accepts it
CTOR = "??0VinceWalkOut@@QAE@PAVSwampSceneNode@@@Z"  # 0x00136386; calls ?PutOutFire@Vince (site-corr pin)
WALKOUT = "src/Apps/Vince/core/VinceWalkOut.cpp"
LOCATOR = "src/Apps/Vince/core/Locator.cpp"
SHOOTCAM = "src/Apps/Vince/scripts/Carnival/ShootingCam.cpp"
BASE = None  # request nothing: `--baseline TAG` when the precheck has it, else an empty SYMS file
FAILED_LAYER = r"(?m)^(build|matched_set|annotations|gate_check|provenance|pin_rows) rc [1-9]"


def unguard(t, va):
    """The row at va unguarded: its `#ifdef NON_MATCHING`, the note lines under it and its `#endif` dropped."""
    a = t.index(f"// FUNCTION: USA {va}")
    i = t.index("#ifdef NON_MATCHING\n", a)
    j = i + len("#ifdef NON_MATCHING\n")
    while t.startswith("//", j):
        j = t.index("\n", j) + 1
    k = t.index("\n#endif\n", j)
    return t[:i] + t[j:k + 1] + t[k + len("\n#endif\n"):]


def plant_r3(t):
    """R3 (7.4 T19.c2, LNK2005): Vince::SetWalkInAnimName defined in Locator.cpp too (body of the FanBoat.cpp match)."""
    m = "    SwampString _walkInName;           // 0x2D8 (proto 0x2C8)\n};\n"
    assert m in t, "Locator.cpp: class Vince tail not found"
    return t.replace(m, m + "\nvoid Vince::SetWalkInAnimName(const SwampString& name)\n{\n    _walkInName = name;\n}\n", 1)


def plant_r4(t):
    """R4 (7.4 T19, .rdata digest at ??_7OverheatUI +1C/+20): the UINode::Update / OverheatUI::Render decls dropped."""
    out = [ln for ln in t.splitlines(keepends=True)
           if not re.search(r"virtual void (Update\(\);|Render\(const Matrix&\) const;) +// vtable\+0x(1C|20) \(retail ", ln)]
    assert len(out) == len(t.splitlines(keepends=True)) - 2, "ShootingCam.cpp: decls not found"
    return "".join(out)


def git(*a, cwd=REPO, check=True):
    return subprocess.run(["git", "-C", str(cwd), *a], capture_output=True, text=True, encoding="utf-8",
                          errors="replace", check=check).stdout


def finish_rows():
    """The symbols the FINISH commit added to the list (its gate passed them)."""
    d = git("diff", f"{REVS['pre']}..{FINISH}", "--", "config/matched_set.toml")
    return re.findall(r'(?m)^\+symbol = "(.*)"$', d)


def finish_src():
    """9.2.1 T7.c8: {src file FINISH changed: FINISH} (the batch's own src) plus {CUT_FILES: head} (today's cut,
    re-cut t91r3 after FINISH: pre's own units.toml names an older cut, relink refuses `not the .text cut`)."""
    return {**{f: FINISH for f in git("diff", "--name-only", f"{REVS['pre']}..{FINISH}", "--", "src").split()},
            **{f: REVS["head"] for f in CUT_FILES}}


# name, kind, worktree, request (list | BASE | str: passed as SYMS), --control, plant {path: fn(text) | rev},
# expected rc, named line
def cases():
    batch, fsrc = finish_rows(), finish_src()
    assert len(batch) == 4, f"finish {FINISH} added {len(batch)} rows, expected 4"  # was 53 (7.4 T19)
    return [
        ("empty", "bad", "head", [], None, {}, 2, r"precheck: REFUSED .*empty"),
        # 9.2.1 T7: a str request is passed as SYMS itself (a symbol where the file goes); was a FileNotFoundError
        ("syms-not-file", "bad", "head", NOSUCH, None, {}, 2, r"precheck: REFUSED SYMS .* is not a file"),
        ("duplicate", "bad", "head", [NOSUCH, NOSUCH], None, {}, 2, r"precheck: REFUSED .*twice"),
        ("already-listed-R1", "bad", "head", [LISTED], None, {}, 2, r"precheck: REFUSED .*already in HEAD's list"),
        ("add-fails", "bad", "head", [NOSUCH], None, {}, 1, r"ADD FAIL"),
        ("list-missing", "bad", "head", [GUARDED], "list-missing", {}, 1, r"LIST MISMATCH"),
        ("list-extra", "bad", "head", BASE, "list-extra", {}, 1, r"LIST MISMATCH"),
        ("list-renamed", "bad", "head", BASE, "list-renamed", {}, 1, r"LIST MISMATCH"),
        ("pin-rows-i10", "bad", "head", [CTOR], None, {WALKOUT: lambda t: unguard(t, "0x00136386")}, 1,
         r"(?m)^pin_rows rc 1"),
        # 9.2.1 T7.c8: the ctor is guarded at pre now: unguarded by plant; was plants {} (unguarded at 9eb282e34)
        ("R2-pin-rows-i10", "bad", "pre", batch + [CTOR], None,
         {**fsrc, WALKOUT: lambda t: unguard(t, "0x00136386")}, 1, r"(?m)^pin_rows rc 1"),
        ("R3-lnk2005", "bad", "head", BASE, None, {LOCATOR: plant_r3}, 1, FAILED_LAYER),
        ("R4-rdata-digest", "bad", "head", BASE, None, {SHOOTCAM: plant_r4}, 1, FAILED_LAYER),
        ("good-batch", "good", "pre", batch, None, fsrc, 0, None),  # was {WALKOUT: FINISH} (7.4 T19)
        ("baseline", "good", "head", BASE, None, {}, 0, None),
        # 8.1 T6.c1: 9th field: run with PRECHECK_KEEP=1 then without; the link folder present after, then gone
        ("link-cleanup", "good", "head", BASE, None, {}, 0, None, "link"),
    ]


def link_dirs():
    """The TAG's relink link folders (relink creates them in gate_check; the main tree's derived/)."""
    return sorted((REPO / "derived/relink").glob(f"retail-*/link/all=pre_{TAG}"))


def _is_link(p):
    return p.is_junction() or p.is_symlink()


def teardown(wt):
    """Junction first (never through it), then the worktree and git's record of it."""
    j = wt / "derived"
    if _is_link(j):
        os.rmdir(j)
    if j.exists():
        raise SystemExit(f"precheck_controls: {j} is not a junction; not removing {wt}")
    if wt.exists():
        git("worktree", "remove", "--force", str(wt), check=False)
    git("worktree", "prune")
    if wt.exists():
        raise SystemExit(f"precheck_controls: {wt} still there after git worktree remove")


def setup(root, key):
    wt = root / f"wt-{key}"
    teardown(wt)
    git("worktree", "add", "--detach", str(wt), REVS[key])
    shutil.copy(REPO / "config/local_paths.json", wt / "config/local_paths.json")
    subprocess.run(["cmd", "/c", "mklink", "/J", str(wt / "derived"), str(REPO / "derived")], check=True,
                   capture_output=True)
    return wt


def run_case(c, wt, pc_text, logdir, i, n):
    name, kind, _key, req, control, plants, want_rc, named = c[:8]
    link = len(c) > 8  # 8.1 T6.c1: the link-cleanup check
    saved = {f: (wt / f).read_bytes() for f in ["tools/precheck.py", *plants]}
    syms = logdir / f"{name}.syms"
    syms.write_text("".join(s + "\n" for s in (req if isinstance(req, list) else [])), encoding="utf-8")
    args = (["--control", control] if control else [])
    if req is BASE and "--baseline" in pc_text:
        args += ["--baseline", TAG]
    elif isinstance(req, str):  # 9.2.1 T7: syms-not-file
        args += [req, TAG]
    else:
        args += [str(syms), TAG]
    args += list(plants)  # FILE args: the plants
    env = {k: v for k, v in os.environ.items() if k != "PRECHECK_KEEP"}
    # 8.1 T6.c1: link-cleanup runs twice, PRECHECK_KEEP=1 first, so the plain (last) run proves the removal
    runs = [("keep", {**env, "PRECHECK_KEEP": "1"}), ("", env)] if link else [("", env)]
    seen = []  # link-cleanup: the TAG's link folders after each run
    try:
        (wt / "tools/precheck.py").write_text(pc_text, encoding="utf-8")
        for f, how in plants.items():
            p = wt / f
            new = git("show", f"{how}:{f}") if isinstance(how, str) else how(p.read_text(encoding="utf-8"))
            p.write_text(new, encoding="utf-8", newline="")
        rcs = []
        for sfx, e in runs:
            log = logdir / f"{name}{'.' + sfx if sfx else ''}.log"
            with open(log, "w", encoding="utf-8") as fh:
                p = subprocess.Popen([PY, str(wt / "tools/precheck.py"), *args], cwd=wt, stdout=subprocess.PIPE,
                                     stderr=subprocess.STDOUT, text=True, encoding="utf-8", errors="replace", env=e)
                out = []
                for ln in p.stdout:
                    fh.write(ln)
                    out.append(ln)
                    if ln.startswith("PROGRESS: "):
                        print(ln.rstrip(), flush=True)
                rcs.append(p.wait())
            seen.append(len(link_dirs()))
        rc = max(rcs)
        text = "".join(out)
    finally:
        for f, b in saved.items():
            (wt / f).write_bytes(b)
    left = git("status", "--porcelain", "--untracked-files=no", cwd=wt).strip()
    if left:
        raise SystemExit(f"precheck_controls: {wt} not restored after {name}: {left[:200]}")
    hit = bool(named and re.search(named, text))
    if kind == "bad":
        ok = rc == want_rc and hit
        verdict = "failed as expected" if ok else "DID NOT FAIL as expected"
    else:
        ok = rc == 0 and (not link or (seen[0] > 0 and seen[1] == 0))
        verdict = "known-good ok" if ok else "known-good FAILED"
    last = [ln for ln in text.splitlines() if ln.strip()][-1:] or [""]
    if link:
        print(f"case {i}/{n} {name}: link folder(s) all=pre_{TAG}: {seen[0]} after PRECHECK_KEEP=1 (want >0), "
              f"{seen[1]} after the plain run (want 0); rcs {rcs}", flush=True)
    print(f"case {i}/{n} {name} ({kind}): rc {rc} (want {want_rc}), named line "
          f"{'printed' if hit else 'absent' if named else '-'}: {verdict}; log {log.name}; last: {last[0][:160]}",
          flush=True)
    return kind, ok


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    g = ap.add_mutually_exclusive_group()
    g.add_argument("--precheck", default=str(REPO / "tools/precheck.py"), help="the precheck under test")
    g.add_argument("--rev", help="test REV's tools/precheck.py")
    ap.add_argument("--cases", help="comma-separated case names (default all)")
    a = ap.parse_args()
    sys.stdout.reconfigure(errors="replace", line_buffering=True)
    pc_text = git("show", f"{a.rev}:tools/precheck.py") if a.rev else Path(a.precheck).read_text(encoding="utf-8")
    label = a.rev or "file"
    table = cases()
    if a.cases:
        want = a.cases.split(",")
        bad = [w for w in want if w not in [c[0] for c in table]]
        if bad:
            print(f"precheck_controls: unknown case(s) {', '.join(bad)}")
            return 2
        table = [c for c in table if c[0] in want]
    root = byte_compare._phase_run_dir() / "precheck_controls"
    logdir = root / label
    logdir.mkdir(parents=True, exist_ok=True)
    print(f"precheck_controls: precheck under test {a.rev + ':tools/precheck.py' if a.rev else a.precheck}; "
          f"{len(table)} case(s); logs {logdir}")
    wts, res = {}, []
    try:
        for i, c in enumerate(table, 1):
            print(f"PROGRESS: controls {i}/{len(table)}", flush=True)
            if c[2] not in wts:
                wts[c[2]] = setup(root, c[2])
            res.append(run_case(c, wts[c[2]], pc_text, logdir, i, len(table)))
    finally:
        for wt in wts.values():
            teardown(wt)
        for d in (REPO / "derived/relink").glob(f"retail-*/link/all=pre_{TAG}"):
            shutil.rmtree(d, ignore_errors=True)
    nbad = sum(1 for k, _ in res if k == "bad")
    kbad = sum(1 for k, ok in res if k == "bad" and ok)
    goods = [ok for k, ok in res if k == "good"]
    print(f"controls: {kbad} failed as expected of {nbad}; known-good {sum(goods)} ok of {len(goods)}")
    return 0 if kbad == nbad and all(goods) else 1


if __name__ == "__main__":
    sys.exit(main())
