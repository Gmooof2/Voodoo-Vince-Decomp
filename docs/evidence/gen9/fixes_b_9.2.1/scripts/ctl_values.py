"""T9.1.c2 check (:52): a game_dir value in git-bash form (/x/..., the current drive) planted in a scratch tree:
does `values` count it as a whole hit, or only as a stem hit? Prints counts only (stdout of values hidden)."""
import contextlib, io, re, shutil, sys
from pathlib import Path

C2 = Path.cwd()  # 9.2.1 T9.1.c7: scratch = the cwd (was this script's folder)
sys.path.insert(0, str(Path(__file__).resolve().parents[5] / "tools"))  # 9.2.1 T9.1.c7: was C2.parents[3]
import public_walk as pw  # noqa: E402

t = C2 / "values_tree"
shutil.rmtree(t, ignore_errors=True)
t.mkdir()
gd = str(pw.GD)
m = re.match(r"([A-Za-z]):[\\/](.*)", gd)
(t / "planted.txt").write_text("x /" + m[1].lower() + "/" + m[2].replace("\\", "/") + "/y z\n", encoding="utf-8")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    whole = pw.values(str(t))
line = next(l for l in buf.getvalue().splitlines() if l.startswith("game_dir "))
stem = re.search(r"\| stem files (\d+) hits (\d+)", line)
print(f"git-bash form of game_dir: whole hits {whole}, game_dir stem files {stem[1]} hits {stem[2]}")
shutil.rmtree(t)
