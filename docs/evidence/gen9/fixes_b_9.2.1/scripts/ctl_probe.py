"""T9.1.c2 control 2: public_walk.relist_probe_cases against HEAD's commit-msg (scratch copy) and the new githooks/commit-msg."""
import sys
from pathlib import Path

C2 = Path.cwd()  # 9.2.1 T9.1.c7: scratch = the cwd (was this script's folder)
REPO = Path(__file__).resolve().parents[5]  # 9.2.1 T9.1.c7: moved from scratch; was C2.parents[3]
sys.path.insert(0, str(REPO / "tools"))
import public_walk as pw  # noqa: E402

for kind, hook in (("head", C2 / "head_commit-msg"), ("new", REPO / "githooks" / "commit-msg")):
    d = C2 / f"probe_{kind}"
    pw.rm(d)
    try:
        out = pw.relist_probe_cases(d, hook)
    finally:
        pw.rm(d)
    for k, (rc, o) in out.items():
        print(f"{kind} {k}: rc {rc} | {o.splitlines()[-1][:150] if o else ''}")
