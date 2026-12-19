"""T9.1.c2: run only screen.py's new guard-ctl row (run_rows, the screen's own path) without the gate rows lane 1 owns."""
import sys
from pathlib import Path

C2 = Path.cwd()  # 9.2.1 T9.1.c7: scratch = the cwd (was this script's folder)
REPO = Path(__file__).resolve().parents[5]  # 9.2.1 T9.1.c7: moved from scratch; was C2.parents[3]
sys.path.insert(0, str(REPO / "tools"))
import screen  # noqa: E402

assert "guard-ctl" in screen.GROUPS["gates"], "row not in gates"
code, st = screen.run_rows(["guard-ctl"], REPO, "9.2.1", C2 / "screen_logs")
print("screen row guard-ctl:", st, "exit", code)
sys.exit(code)
