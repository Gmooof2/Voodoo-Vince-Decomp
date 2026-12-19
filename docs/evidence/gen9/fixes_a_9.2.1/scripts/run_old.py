"""Scratch: run a HEAD copy of tools/<name>.py as if it were tools/<name>.py. argv: copy name, args..."""
import sys, types
from pathlib import Path
repo = Path(__file__).resolve().parents[5]  # 9.2.1 T7.c8: moved here from T7.c2 scratch; was parents[4]
copy, name, args = Path(sys.argv[1]), sys.argv[2], sys.argv[3:]
sys.path.insert(0, str(repo / "tools"))
m = types.ModuleType("__main__"); m.__file__ = str(repo / "tools" / f"{name}.py"); sys.modules["__main__"] = m
sys.argv = [f"{name}.py", *args]
exec(compile(copy.read_text(encoding="utf-8"), str(copy), "exec"), m.__dict__)
