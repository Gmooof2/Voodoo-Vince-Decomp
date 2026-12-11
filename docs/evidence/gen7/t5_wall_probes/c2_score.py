# Scratch scorer (T5.c2): objdiff % of probe objs against the delinked retail unit, as match_one computes it (no ledger).
# usage: c2_score.py SRC SYMBOL OBJ...  (OBJ from tools/probe_form.py; specs from c2_mkspec_*.py)
import hashlib, sys, shutil
from pathlib import Path
REPO = next(d for d in Path(__file__).resolve().parents if (d / "tools" / "gate.py").is_file())
sys.path.insert(0, str(REPO / "tools"))
import build, gate, coff_info, vv_inputs  # noqa
src, sym, objs = Path(sys.argv[1]).resolve(), sys.argv[2], sys.argv[3:]
rel = src.relative_to(REPO / "src").as_posix().lower()
u = build.unit_map(build.UNITS)[rel][0]["name"]
tdir = REPO / "derived" / "delink" / f"retail-{(coff_info.pinned_sha() or '')[:8]}"
name, hashes = gate._tname(u), gate._hashes(tdir)
t = tdir / name
assert t.is_file() and hashlib.sha256(t.read_bytes()).hexdigest() == hashes[name], "target mismatch"
cfg = vv_inputs.load_config(None)
for o in objs:
    o = Path(o).resolve()
    b = o.parent / ("sc_" + o.stem)
    shutil.rmtree(b, ignore_errors=True); b.mkdir()
    rep, gv = gate._objdiff(b, {u: (t, o)}, cfg)
    print(f"{o.name}: {rep.get(u.replace(chr(92), '/'), {}).get(sym) if gv == 'pass' else gv}")
    shutil.rmtree(b, ignore_errors=True)
