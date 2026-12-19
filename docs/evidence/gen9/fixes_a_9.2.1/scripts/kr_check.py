"""Scratch: guard_row on a K&R body prints the hint (new) / not (old via --old copy path)."""
import importlib.util, sys
from pathlib import Path
src, d = Path(sys.argv[1]), Path(sys.argv[2])
d.mkdir(parents=True, exist_ok=True)
(d / "kr.c").write_text("// FUNCTION: USA 0x00010000\nint f(a)\nint a;\n{\n    return a;\n}\n", encoding="utf-8")
sys.path.insert(0, str(Path("tools").resolve()))
spec = importlib.util.spec_from_file_location("mfb_kr", src)
m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
m.REPO = d
m.source_of = lambda u, units: "kr.c"
m._journal_write = lambda: None
try:
    m.guard_row({"symbol": "_f", "unit": "u", "va": 0x10000, "verdicts": {}}, ["bytes"], [], {})
    print("no failure"); sys.exit(0)
except m.Fail as e:
    print(f"Fail: {e}")
