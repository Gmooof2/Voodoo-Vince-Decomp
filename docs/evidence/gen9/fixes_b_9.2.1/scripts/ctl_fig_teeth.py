"""T9.1.c2 control c teeth: figures --self-test with the C0575 rule disabled (relink_cut_fail -> None), as HEAD has no rule."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[5] / "tools"))
import public_walk as pw  # noqa: E402

pw.relink_cut_fail = lambda setup, live: None
sys.exit(pw.fig_selftest())
