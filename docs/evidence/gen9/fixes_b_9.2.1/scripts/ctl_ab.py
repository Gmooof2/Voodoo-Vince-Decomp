"""T9.1.c2 control a+b: HEAD's and the new public_walk.py in a scratch layout (tools/, config/, a plan naming phase
7.7): what `--help` and a bare import create under <layout>/.run, and HERE. Prints counts and relative paths only."""
import shutil, subprocess, sys
from pathlib import Path

C2 = Path.cwd()  # 9.2.1 T9.1.c7: scratch = the cwd (was this script's folder)
REPO = Path(__file__).resolve().parents[5]  # 9.2.1 T9.1.c7: moved from scratch; was C2.parents[3]
PY = sys.executable
for kind, src in (("head", C2 / "head_public_walk.py"), ("new", REPO / "tools" / "public_walk.py")):
    root = C2 / f"ab_{kind}"
    if root.exists():
        shutil.rmtree(root)
    (root / "tools").mkdir(parents=True)
    (root / "config").mkdir()
    (root / "phase-ends" / "current").mkdir(parents=True)
    shutil.copyfile(src, root / "tools" / "public_walk.py")
    shutil.copyfile(REPO / "config" / "local_paths.json", root / "config" / "local_paths.json")
    (root / "phase-ends" / "current" / "PHASE_PLAN.md").write_text("# Phase 7.7 control\n", encoding="utf-8")
    for label, cmd in (("--help", [PY, "tools/public_walk.py", "--help"]),
                       ("import", [PY, "-c", "import sys; sys.path.insert(0, 'tools'); import public_walk as p; "
                                   "print('HERE', p.HERE.relative_to(p.REPO).as_posix())"])):
        if (root / ".run").exists():
            shutil.rmtree(root / ".run")
        r = subprocess.run(cmd, cwd=root, capture_output=True, text=True)
        made = sorted(p.relative_to(root).as_posix() for p in (root / ".run").rglob("*")) if (root / ".run").exists() else []
        here = [l for l in r.stdout.splitlines() if l.startswith("HERE ")]
        print(f"{kind} {label}: rc {r.returncode}, created {len(made)} {made} {here[0] if here else ''}")
    shutil.rmtree(root)
