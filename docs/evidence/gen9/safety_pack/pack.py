"""Safety-review pack (partner job, 9.4, off-plan). Subcommands, run from anywhere:
  stage   copy the named files into STAGE (repo-relative layout; source files under source/), write the controls
          appendix from tools/gate_controls.CONTROLS and the guard-ctl names from tools/public_walk.py, fill README
  screen  audit_public.py --paths over every staged file (exit code reported) + hex-run and user-path greps
  zip     write OUT from STAGE, testzip, list top-level entries
Options (any subcommand): --stage-dir DIR (default .run/<phase>/safety_pack of the open plan), --zip PATH (default
<home>/iCloudDrive/Decomp reports/safety_review_2026-12-20.zip).
Originals are only read. Filed 9.4 under docs/evidence/gen9/safety_pack/ (partner.baseline-file)."""
import re
import shutil
import subprocess
import sys
import zipfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
# the repo root: the first parent holding tools/run.sh (was parents[3] of .run/9.4/safety_pack_scripts)
REPO = next(p for p in HERE.parents if (p / "tools" / "run.sh").is_file())
PY = sys.executable


def _phase_run_dir():
    """.run/<phase> for the open plan's `# Phase <id>` heading (as tools/delink._phase_run_dir), else None."""
    plan = REPO / "phase-ends" / "current" / "PHASE_PLAN.md"
    if plan.is_file():
        for line in plan.read_text(encoding="utf-8").splitlines():
            m = re.match(r"# Phase (\S+)", line)
            if m:
                return REPO / ".run" / m.group(1)
    return None


def _opt(name):
    """Value of `name VALUE` in sys.argv (removed there), else None."""
    if name not in sys.argv:
        return None
    i = sys.argv.index(name)
    if i + 1 >= len(sys.argv):
        sys.exit(f"{name} needs a value")
    v = sys.argv[i + 1]
    del sys.argv[i:i + 2]
    return Path(v)


STAGE = _opt("--stage-dir")  # was REPO / ".run" / "9.4" / "safety_pack"
if STAGE is None:
    if _phase_run_dir() is None:
        sys.exit("no open phase plan (phase-ends/current/PHASE_PLAN.md `# Phase <id>`): pass --stage-dir DIR")
    STAGE = _phase_run_dir() / "safety_pack"
# was an absolute path under the user folder
OUT = _opt("--zip") or Path.home() / "iCloudDrive" / "Decomp reports" / "safety_review_2026-12-20.zip"

DOCS = ["PROJECT_CONTEXT.md", "HOW_WE_WORK.md", "docs/ops/gate_review.md", "docs/ops/validation/gen9.md",
        "docs/matching/CONVENTIONS.md", "docs/ops/INDEX.md", "docs/matching/START_HERE.md"]
SOURCE = ["tools/gate.py", "tools/gate_controls.py", "tools/matched_set.py", "tools/relink.py",
          "tools/provenance_lint.py", "tools/verifier_lock.py", "tools/recut_proof.py", "tools/audit_public.py",
          "tools/peer_guard.py", "tools/pin_rows.py", "tools/public_walk.py", "githooks/pre-commit", "githooks/commit-msg", "githooks/pre-push",
          "export/release_list.txt", "config/verifier.sha256", ".claude/settings.json",
          "config/provenance_accepted.txt"]
# source honesty baseline (2026-12-20; partner.baseline-file): repo-relative in the pack, like DOCS
SB = "docs/evidence/gen9/src_baseline_9.4/"
DOCS += [SB + "FINAL.md", SB + "REPORT.md", SB + "class_contradictions.csv", SB + "sample150_free.tsv",
         "docs/evidence/gen9/skill_pack_review_9.4.md", "docs/evidence/gen8/readability_by_close.md"]


def git(*a):
    return subprocess.run(["git", "-C", str(REPO), *a], capture_output=True, text=True, check=True).stdout


def copy(rel, dest_rel):
    """The file as committed at HEAD (a running task's uncommitted edits stay out of the snapshot)."""
    d = STAGE / dest_rel
    d.parent.mkdir(parents=True, exist_ok=True)
    d.write_bytes(subprocess.run(["git", "-C", str(REPO), "show", f"HEAD:{rel}"], capture_output=True,
                                 check=True).stdout)


def controls_appendix():
    # the HEAD copy of gate_controls first; its other tools/ imports from the repo
    sys.path[:0] = [str(STAGE / "source" / "tools"), str(REPO / "tools")]
    sys.dont_write_bytecode = True
    import gate_controls  # read-only import: module-level definitions only
    assert Path(gate_controls.__file__).resolve().parent == (STAGE / "source" / "tools").resolve()
    rows = []
    for name, maker in gate_controls.CONTROLS:
        fn = getattr(maker, "__name__", type(maker).__name__)
        code = getattr(maker, "__code__", None)
        line = code.co_firstlineno if code else "?"
        rows.append(f"{len(rows) + 1}. `{name}` (maker `{fn}`, source/tools/gate_controls.py:{line})")
    pw = (REPO / "tools" / "public_walk.py").read_text(encoding="utf-8").splitlines()
    start = next(i for i, l in enumerate(pw) if l.startswith("def guard_ctl("))
    end = next(i for i in range(start + 1, len(pw)) if pw[i].startswith("def "))
    names, dyn = [], 0
    for l in pw[start:end]:
        for m in re.finditer(r'ctl_\((f?)"([^"]+)"', l):
            if m.group(1):
                dyn += 1
            names.append(("(pattern) " if m.group(1) else "") + m.group(2))
    head = git("rev-parse", "--short=9", "HEAD").strip()
    out = [f"# Appendix: planted-fault controls (generated at HEAD {head})", "",
           "## A. Gate self-test controls (`gate.py --self-test`)", "",
           f"Generated from `tools/gate_controls.CONTROLS`: {len(rows)} controls. Each plants one fault in a scratch copy",
           "of the gate's fixture (`tests/gate/`, not in this pack) and must make the gate fail with that control's own",
           "verdict text; a control that does not fail is reported `DID NOT FAIL` and the self-test is red. The positive",
           "run (the unplanted fixture must pass with an exact set of global checks) runs first. Line numbers point at",
           "each control's maker in `source/tools/gate_controls.py`.", ""] + rows
    out += ["", "## B. guard-ctl controls (`source/tools/public_walk.py guard-ctl`)", "",
            f"Extracted statically from `public_walk.guard_ctl()`: {len(names)} `ctl_(...)` call sites"
            f"{f', {dyn} of them with a generated (f-string) name; a call site inside a loop yields several cases' if dyn else ''}.",
            "The run itself reports `guard-ctl: <k> ok of <n>`; the recorded count at each close is 37.",
            "They cover the publish path and git-hook guards outside the gate: the cut guard, the public-repo land/undo",
            "flow, commit-msg's release-list and removal-only admission, and private-value plants.", ""]
    out += [f"- `{n}`" for n in names]
    return "\n".join(out) + "\n", len(rows), len(names)


def stage():
    if STAGE.exists():
        shutil.rmtree(STAGE)
    STAGE.mkdir(parents=True)
    rules = [p for p in git("ls-files", "rules").splitlines() if p]
    for p in rules:
        copy(p, p)
    for p in DOCS:
        copy(p, p)
    for p in SOURCE:
        copy(p, "source/" + p)
    app, nctl, ngc = controls_appendix()
    (STAGE / "APPENDIX_controls.md").write_text(app, encoding="utf-8", newline="\n")
    rc = redact()
    head = git("rev-parse", "--short=9", "HEAD").strip()
    groups = [("README_FOR_REVIEWER.md", None), ("APPENDIX_controls.md", ["APPENDIX_controls.md"]),
              ("rules/ (all files, incl. archived gen*/)", rules)]
    groups += [(p, [p]) for p in DOCS] + [("source/" + p, ["source/" + p]) for p in SOURCE]
    lines = ["| path | size |", "|---|---|"]
    for label, files in groups:
        if files is None:
            lines.append(f"| {label} | (this file) |")
            continue
        size = sum((STAGE / f).stat().st_size for f in files)
        extra = f", {len(files)} files" if len(files) > 1 else ""
        lines.append(f"| {label} | {size:,} B{extra} |")
    t = (HERE / "README_template.md").read_text(encoding="utf-8")
    t = t.replace("{{HEAD}}", head).replace("{{SIZES}}", "\n".join(lines)).replace("{{NCTL}}", str(nctl))
    t = t.replace("{{NRULES}}", str(len(rules)))
    assert "{{" not in t, "unfilled placeholder"
    (STAGE / "README_FOR_REVIEWER.md").write_text(t, encoding="utf-8", newline="\n")
    n = sum(1 for p in STAGE.rglob("*") if p.is_file())
    print(f"staged {n} files; controls {nctl}; guard-ctl call sites {ngc}; rules files {len(rules)}; head {head}")
    return rc


def redact():
    """Staged copies only: the Windows user folder's name -> <user> in every user-folder path, any slash style; then
    count every remaining case-insensitive occurrence of the name anywhere (must be 0). Runs before the README is
    written, so its size table measures the redacted copies; screen() greps the name again over everything."""
    user = Path.home().name
    handle = git("config", "user.name").strip()  # the GitHub handle (holds the username, case-insensitive)
    rx = re.compile(r"((?:[A-Za-z]:|/[A-Za-z])[\\/]+Users[\\/]+)" + re.escape(user) + r"(?![A-Za-z0-9_])", re.I)
    rx_id = re.compile(r"\d+\+" + re.escape(handle) + "@users\\.noreply\\.github\\.com")
    rx_h = re.compile(r"(?<![A-Za-z0-9_])" + re.escape(handle) + r"(?![A-Za-z0-9_])")
    changed, left = {}, []
    for p in sorted(STAGE.rglob("*")):
        if not p.is_file():
            continue
        raw = p.read_bytes()
        txt = raw.decode("utf-8")  # every staged file is text; a decode error stops the build
        new, k = rx.subn(lambda m: m.group(1) + "<user>", txt)
        new, k2 = rx_id.subn("<id>+<github-user>@users.noreply.github.com", new)
        new, k3 = rx_h.subn("<github-user>", new)
        k += k2 + k3
        if k:
            p.write_bytes(new.encode("utf-8"))
            changed[p.relative_to(STAGE).as_posix()] = k
        for i, l in enumerate(new.splitlines(), 1):
            if user.lower() in l.lower():
                left.append(f"{p.relative_to(STAGE).as_posix()}:{i}")
    print(f"redacted {sum(changed.values())} user-folder paths / handle uses in {len(changed)} files: {changed}")
    print(f"username hits left (case-insensitive, anywhere): {len(left)} {left[:20]}")
    return 1 if left else 0


HEX = re.compile(r"(?<![0-9A-Fa-f])[0-9A-Fa-f]{32,}(?![0-9A-Fa-f])")
USERS = re.compile(r"(?:[A-Za-z]:[\\/]+|/[A-Za-z]/+)Users[\\/]+[^\s\\/:*?\"<>|]", re.I)


def screen():
    if not STAGE.is_dir():
        sys.exit(f"{STAGE} missing: run `PY {Path(__file__).relative_to(REPO).as_posix()} stage` first")
    files = sorted(str(p) for p in STAGE.rglob("*") if p.is_file())
    r = subprocess.run([PY, str(REPO / "tools" / "audit_public.py"), "--paths", *files], cwd=REPO,
                       capture_output=True, text=True)
    print(r.stdout[-3000:])
    print(r.stderr[-2000:])
    print(f"audit_public --paths over {len(files)} files: exit {r.returncode}")
    odd, sha_like, users = [], 0, {}
    for f in files:
        txt = Path(f).read_text(encoding="utf-8", errors="replace")
        rel = Path(f).relative_to(STAGE).as_posix()
        for i, l in enumerate(txt.splitlines(), 1):
            for m in HEX.finditer(l):
                if len(m.group()) in (40, 64):
                    sha_like += 1
                else:
                    odd.append(f"{rel}:{i}: len {len(m.group())}")
            if USERS.search(l):
                users[rel] = users.get(rel, 0) + 1
    print(f"hex runs >=32 of sha1/sha256 length (40/64): {sha_like}")
    print(f"hex runs >=32 of other lengths: {len(odd)}")
    for o in odd[:40]:
        print("  " + o)
    print(f"Windows user-folder paths: {sum(users.values())} lines in {len(users)} files")
    for k, v in sorted(users.items()):
        print(f"  {k}: {v}")
    user = Path.home().name.lower()
    hits = [Path(f).relative_to(STAGE).as_posix() for f in files
            if user in Path(f).read_bytes().decode("utf-8", errors="replace").lower()]
    print(f"username hits (case-insensitive, any file): {len(hits)} {hits}")
    return r.returncode or (1 if hits else 0)


def zipit():
    if not STAGE.is_dir():
        sys.exit(f"{STAGE} missing: run `PY {Path(__file__).relative_to(REPO).as_posix()} stage` first")
    OUT.parent.mkdir(parents=True, exist_ok=True)
    files = sorted(p for p in STAGE.rglob("*") if p.is_file())
    with zipfile.ZipFile(OUT, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for p in files:
            z.write(p, p.relative_to(STAGE).as_posix())
    with zipfile.ZipFile(OUT) as z:
        bad = z.testzip()
        names = z.namelist()
    top = sorted({n.split("/")[0] + ("/" if "/" in n else "") for n in names})
    print(f"zip {OUT} size {OUT.stat().st_size:,} B entries {len(names)} testzip {bad}")
    print("top-level: " + ", ".join(top))
    return 0 if bad is None and len(names) == len(files) else 1


if __name__ == "__main__":
    sys.exit({"stage": stage, "screen": screen, "zip": zipit}[sys.argv[1]]() or 0)
