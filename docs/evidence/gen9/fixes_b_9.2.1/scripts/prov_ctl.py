"""T9.1.c4 scratch control: plant provenance_lint message cases in a src copy; print the planted FAIL lines.
usage: prov_ctl.py <tools dir> <label>"""
import shutil
import sys
from pathlib import Path

HERE = Path.cwd()  # 9.2.1 T9.1.c7: scratch = the cwd (was this script's folder)
sys.path.insert(0, str(Path(sys.argv[1]).resolve()))
import provenance_lint as pl  # noqa: E402

dst = HERE / f"src_{sys.argv[2]}"
shutil.rmtree(dst, ignore_errors=True)
shutil.copytree(pl.REPO / "src", dst)
p = dst / "Apps/Vince/core/Roach.cpp"
ls = p.read_text(encoding="utf-8").split("\n")
if ls and ls[-1] == "":
    ls.pop()
first = len(ls) + 1
ls += ["// NAME: proto-pdb:default.pdb",          # A: tag, binds 3 lines down (blank, comment skipped)
       "",
       "// planted comment",
       "struct ZzSelftestBound;",                  # A's bound line: not in PDB
       "// NAME: proto-pdb:default.pdb",          # B: no code within 7 lines
       "", "", "", "// c", "", "#if 0", "#endif",
       "struct ZzSelftestAfterWindow;",
       "#if 0", "}; // NAME: proto-pdb:default.pdb", "#endif",  # B2: trailing tag, no identifier on its line
       "// FUNCTION: USA 0x00010000",             # C: FUNCTION binds next line, not in PDB
       "void ZzSelftestNotInPdbFn();",
       "// FUNCTION: USA 0x00010004",             # D: no code within 7 lines to EOF
       "", "", "", "", "", "", "", ""]
p.write_text("\n".join(ls) + "\n", encoding="utf-8", newline="\n")
pdb, xbe = pl.inputs()
fails = pl.run_checks(dst, pdb, xbe, None, pl.matched_vas())[0]
print(f"planted from Roach.cpp:{first}")
for f in fails:
    parts = f.split()
    loc = parts[2] if len(parts) > 2 else ""
    if "Roach.cpp:" in loc and int(loc.split("Roach.cpp:")[1].split(":")[0]) >= first:
        print(f)
shutil.rmtree(dst, ignore_errors=True)
