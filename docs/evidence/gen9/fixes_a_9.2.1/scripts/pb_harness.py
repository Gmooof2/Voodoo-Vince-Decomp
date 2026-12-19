"""Scratch: run pool_buckets main (old = HEAD copy, new = tools/) with candidates.fresh() patched to [] (live
candidates.jsonl is stale vs units.toml; refreshing it is out of T7.c2 scope). argv: old|new, then pool_buckets args."""
import sys
from pathlib import Path
REPO = Path(__file__).resolve().parents[5]  # 9.2.1 T7.c8: moved here from T7.c2 scratch; was parents[4]
sys.path.insert(0, str(REPO / "tools"))
import candidates
candidates.fresh = lambda *a, **k: []
which, args = sys.argv[1], sys.argv[2:]
src = (Path(__file__).parent / "pool_buckets_old.py") if which == "old" else REPO / "tools/pool_buckets.py"
text = src.read_text(encoding="utf-8").replace("REPO = Path(__file__).resolve().parent.parent", f"REPO = Path({str(REPO)!r})")
import types
m = types.ModuleType("__main__")
m.__file__ = str(REPO / "tools/pool_buckets.py")
sys.modules["__main__"] = m
g = m.__dict__
sys.argv = ["pool_buckets.py", *args]
code = compile(text, str(src), "exec")
try:
    exec(code, g)
except SystemExit as e:
    print(f"harness: rc {e.code}"); raise
