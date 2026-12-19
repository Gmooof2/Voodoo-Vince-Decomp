"""usage: trace_scratch.py <tooldir> <module> [args...]: runs the module's main as __main__ with Path.mkdir traced;
prints each created dir under the module's .run (relative to its REPO) and whether it exists after the run."""
import pathlib, runpy, sys
tooldir, mod, args = pathlib.Path(sys.argv[1]).resolve(), sys.argv[2], sys.argv[3:]
repo = tooldir.parent
made, orig = [], pathlib.Path.mkdir
def mk(self, *a, **k):
    p = pathlib.Path(self).resolve()
    if ".run" in p.parts and p not in made:
        made.append(p)
    return orig(self, *a, **k)
pathlib.Path.mkdir = mk
sys.path.insert(0, str(tooldir))
sys.argv = [str(tooldir / f"{mod}.py")] + args
rc = 0
try:
    runpy.run_path(sys.argv[0], run_name="__main__")
except SystemExit as e:
    rc = e.code
roots = {}
for p in made:
    rel = p.relative_to(repo).as_posix().split("/")
    root = "/".join(rel[:3]) if len(rel) > 2 and rel[1] != "9.2.1" or len(rel) <= 2 else "/".join(rel[:3])
    roots.setdefault(root, p.relative_to(repo).parts[:3] and repo.joinpath(*rel[:3]))
for root, p in roots.items():
    print(f"TRACE made {root} exists_after={p.exists()}")
print(f"TRACE rc={rc}")
