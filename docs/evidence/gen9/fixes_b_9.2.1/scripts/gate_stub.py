"""T9.1.c5 scratch: call gate_run() of the recut_proof copy at argv[1] with a stubbed not-clean gate (no gate.py run).
Pass when its output holds the first 20 FAIL / `gate: REFUSED` lines (not the 21st+) and the gate's last line, rc None."""
import contextlib, importlib.util, io, subprocess, sys, types
from pathlib import Path
spec = importlib.util.spec_from_file_location("rp_under_test", sys.argv[1])
m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
lines = ["gate: start"] + [f"FAIL sym{i}: build pass; bytes mismatch (masked 0)" for i in range(24)] + \
        ["PASS relink: pass", "gate: REFUSED cut: planted", "FAIL lock: planted", "3 passed, 24 failed of 27",
         "gate: last line planted"]
def run(*a, **k):
    return subprocess.CompletedProcess(a, 1, "\n".join(lines) + "\n", "")
m.subprocess = types.SimpleNamespace(run=run, DEVNULL=subprocess.DEVNULL)
m.LAST = Path(sys.argv[1]).parent / "no_last.json"
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    g = m.gate_run()
out = buf.getvalue().splitlines()
want = [ln for ln in lines if ln.startswith(("FAIL", "gate: REFUSED"))][:20]
shown = [ln for ln in want if any(ln in o for o in out)]
extra = [ln for ln in lines if ln.startswith(("FAIL", "gate: REFUSED")) and ln not in want and any(ln == o.strip() for o in out)]
last = any("gate: last line planted" in o for o in out)
print(f"gate_stub {sys.argv[1]}: returned {g!r}; lines printed {len(out)}; FAIL/REFUSED shown {len(shown)}/20; "
      f"beyond 20 shown {len(extra)}; last line shown {last}")
for o in out[-4:]:
    print("  |", o)
ok = g is None and len(shown) == 20 and not extra and last
print("gate_stub:", "PASS" if ok else "FAIL")
sys.exit(0 if ok else 1)
