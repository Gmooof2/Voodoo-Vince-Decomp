"""9.1 T10 control: wall_classes_8.4.py's tracked-file writer (main, OUT_MD) must write LF on Windows.
Loads the script, points OUT_MD into scratch, stubs the probe inputs to empty (no compile, no src read) and runs
its real main(); then counts CR bytes in the written file. Exit 0: no CR. Exit 1: CR found (the old text-mode write).
usage: wall_classes_ctl.py [--scratch .run/<phase>/t10/ctl]
"""
import importlib.util
import sys
from pathlib import Path

REPO = next(d for d in Path(__file__).resolve().parents if (d / "tools" / "build.py").is_file())
rel = sys.argv[sys.argv.index("--scratch") + 1] if "--scratch" in sys.argv else ".run/9.1/t10/ctl"
scratch = REPO / rel
scratch.mkdir(parents=True, exist_ok=True)
spec = importlib.util.spec_from_file_location("wc84", REPO / "docs/evidence/gen8/wall_classes_8.4.py")
m = importlib.util.module_from_spec(spec)
spec.loader.exec_module(m)
out = scratch / "wall_classes_ctl.md"
out.unlink(missing_ok=True)
m.OUT_MD = out
m.syms = lambda: ({}, {})
m.load_causes75 = lambda: {}
m.rows_list = lambda by_va, by_name: ([], 0)
m.decl_order = lambda s: ["- stub"]
m.main(["--scratch", rel])
data = out.read_bytes()
cr = data.count(b"\r")
print(f"wall_classes_ctl: {out.relative_to(REPO).as_posix()} {len(data)} bytes, CR {cr}: {'PASS' if cr == 0 else 'FAIL'}")
out.unlink()
(scratch / "rows.tsv").unlink(missing_ok=True)
sys.exit(0 if cr == 0 else 1)
