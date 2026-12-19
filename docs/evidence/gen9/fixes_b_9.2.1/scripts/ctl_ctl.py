"""T9.1.c4 scratch control: lane-recs-shared and lane-proc-dead run inline (_one) with pin_rows.check planted red.
usage: ctl_ctl.py <tools dir>  (as gate_controls.worker: the fixed .run dirs rebound under this folder)"""
import shutil
import sys
from pathlib import Path

HERE = Path.cwd()  # 9.2.1 T9.1.c7: scratch = the cwd (was this script's folder)
sys.path.insert(0, str(Path(sys.argv[1]).resolve()))
import gate  # noqa: E402
import gate_controls as gc  # noqa: E402

root = HERE / "ctl"
shutil.rmtree(root, ignore_errors=True)
root.mkdir()
gc._bind(gate)
gate.byte_compare._phase_run_dir = lambda: root
gate.matched_set.SCRATCH = root
gate.provenance_lint.LOCALS_SCRATCH = root / "provenance_locals"
real = gate.pin_rows.check
gate.pin_rows.check = lambda *a, **kw: real(*a, **kw) + ["FAIL pin-row planted 0x00000000 zz: T9.1.c4 control"]
known = dict(gc.CONTROLS)
for name in ("lane-recs-shared", "lane-proc-dead"):
    print(f"result {name}: {gc._one(name, known[name], root, None)}")
shutil.rmtree(root, ignore_errors=True)
