"""Why does `Quaternion::x` pass check_members? Read-only probe of provenance_lint.Pdb."""
import sys, inspect
sys.path.insert(0, next(str(p) for p in __import__("pathlib").Path(__file__).resolve().parents if (p / "tools" / "run.sh").is_file()) + "/tools")  # was the absolute J: path
import provenance_lint as pl, vv_inputs

src = inspect.getsource(pl.lint)
cfg = vv_inputs.load_config(None) if "load_config" in dir(vv_inputs) else None
pdbp = vv_inputs.input_path("prototype_dir", "default.pdb", cfg)
exep = vv_inputs.input_path("prototype_dir", "default.exe", cfg)
print("pdb", pdbp, "exe", exep)
pdb = pl.Pdb(pdbp, exep)
for own in ("Quaternion", "Vector2", "AABox"):
    print(own, "mem:", sorted(pdb.mem.get(own, ()))[:40])
    print(own, "bases:", sorted(pdb.bases.get(own, ())))
for q in ("Quaternion::x", "Quaternion::y", "Vector2::x", "AABox::min"):
    print(q, "has_member", pdb.has_member(*q.split("::")), "resolves", pdb.resolves(q))
