"""Route teeth runner (7.3 T10.c3, moved from .run/7.3/t10/c3/ by 7.3 T22; cookbook C0291).
Runs the four class V/S controls inline (gate_controls._one), optionally with one condition of tools/pin_rows.py
stubbed out by a source replacement exec'd into the module (the file is never written): stubbed -> DID NOT FAIL,
unstubbed -> failed as expected.
CLI: teeth.py [--stub OLD=>NEW] [names...]
Run from a copy at .run/<phase>/t<n>/<dir>/teeth.py (same depth, so parents[4] is the repo); it writes its control
roots to ctl/ beside itself."""
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(REPO / "tools"))
import pin_rows  # noqa: E402
import gate_controls  # noqa: E402
import gate  # noqa: E402
gate_controls._bind(gate)

args = sys.argv[1:]
stubs = []
while args and args[0] == "--stub":
    old, new = args[1].split("=>")
    stubs.append((old, new))
    args = args[2:]
if stubs:
    src = Path(pin_rows.__file__).read_text(encoding="utf-8")
    for old, new in stubs:
        assert src.count(old) == 1, f"stub text found {src.count(old)} times: {old!r}"
        src = src.replace(old, new)
    exec(compile(src, pin_rows.__file__, "exec"), pin_rows.__dict__)
    print(f"stubbed: {stubs}")
names = args or ["pin-vptr-plant", "pin-vptr-sibling", "pin-single-swap", "pin-single-outside"]
root = Path(__file__).resolve().parent / "ctl"
root.mkdir(parents=True, exist_ok=True)
known = dict(gate_controls.CONTROLS)
tot = 0
for n in names:
    tot += gate_controls._one(n, known[n], root, None)
print(f"teeth: {tot} of {len(names)} failed as expected")
