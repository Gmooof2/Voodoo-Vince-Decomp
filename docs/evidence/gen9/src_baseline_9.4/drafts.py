"""Item 3: re-score every NON_MATCHING draft whose `// best:` line claims objdiff 100 or bytes match.

  PY drafts.py list            write out/drafts.csv (one row per claim line: where, VA, symbol, claim, opener line)
  PY drafts.py run [--limit N] score each listed draft with tools/match_one.py (not a match claim), as follows:
      --src  = SCRATCH/srccopy (a full copy of src/, made here, deleted by `PY drafts.py clean`)
      mode A: the draft's own guard opener line is replaced by `#if 1` (`#ifdef NON_MATCHING`) or `#if 0`
              (`#ifndef NON_MATCHING`); nothing else changes
      mode B (only when mode A did not build): `#define NON_MATCHING` prepended to the unit file as well
      --ledger SCRATCH/out/drafts_ledger.jsonl, --workdir srcbaseline (match_one's own folder .run/<phase>/
      match_one.srcbaseline, wiped by match_one on pass, removed by `clean` otherwise); each run's kept-source copy
      .run/<phase>/match_one_src/<sha256>.<ext> is recorded in out/drafts_kept_new.txt when it was not there before
      the run, and `clean` deletes exactly those files.
      Prints `PROGRESS: drafts <i>/<n>`; writes out/drafts_results.csv and per-run logs in out/drafts_logs/.
  PY drafts.py clean           delete srccopy, the match_one workdir and lock, and the recorded new kept-source files
"""
import csv
import hashlib
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import common  # noqa: E402
import census  # noqa: E402
from lex import lex  # noqa: E402

PY = sys.executable
COPY = common.BASE / "srccopy"  # was HERE / "srccopy"
OUT = common.OUT
WORKDIR = "srcbaseline"
TASK = "T0.c1"  # match_one needs a T-form id; it lands only in this scratch ledger
PHASE_RUN = common.PHASE_RUN or sys.exit("drafts.py: no open phase plan; match_one works in .run/<phase>/")  # was common.REPO / ".run" / HERE.parent.name


def symbols():
    by = {}
    for fn in ("symbols.txt", "symbols_pin.txt"):
        for line in (common.REPO / "config" / "retail" / fn).read_text(encoding="utf-8").splitlines():
            if line.startswith("#"):
                continue
            p = line.split()
            if len(p) >= 4 and p[1] == "func":
                by.setdefault(int(p[0], 16), []).append(p[3])
    return by


def opener(lines, i):
    """Index of the #if* line that opens the innermost NON_MATCHING frame containing line i, or None."""
    depth = 0
    for k in range(i - 1, -1, -1):
        pp = lines[k].pp
        if pp == "endif":
            depth += 1
        elif pp in ("if", "ifdef", "ifndef"):
            if depth == 0:
                if re.match(r"^\s*#\s*if(n?def)\s+NON_MATCHING\b", lines[k].code):
                    return k
                # a non-NM frame encloses i: keep looking outward
            else:
                depth -= 1
    return None


def do_list():
    syms = symbols()
    rows = []
    for p in common.src_files():
        lines = lex(p)
        for i, L in enumerate(lines):
            if not (L.own and census.kind_own(L.ctext) == "best"):
                continue
            b100, bok = bool(census.R_BEST100.search(L.ctext)), bool(census.R_BYTESOK.search(L.ctext))
            if not (b100 or bok):
                continue
            va = None
            for k in range(i - 1, -1, -1):
                m = common.FUNC_RE.match(lines[k].ctext) if lines[k].own else None
                if m:
                    va = int(m.group(1), 16)
                    break
            op = opener(lines, i) if L.nm else None
            names = syms.get(va, []) if va is not None else []
            rows.append([common.rel(p), L.no, int(L.nm), "" if va is None else f"0x{va:08X}", "|".join(names),
                         int(b100), int(bok), "" if op is None else op + 1,
                         "" if op is None else lines[op].code.strip()[:40], L.ctext.strip()[:200]])
    with open(OUT / "drafts.csv", "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["file", "line", "in_draft", "va", "symbols", "claims_obj100", "claims_bytes", "opener_line",
                    "opener", "best"])
        w.writerows(rows)
    print(f"claims {len(rows)}; in a draft {sum(r[2] for r in rows)}; with opener {sum(1 for r in rows if r[7])}; "
          f"one symbol {sum(1 for r in rows if r[4] and '|' not in r[4])}")


def _parse(out):
    ob = re.search(r"^(PASS|FAIL) objdiff: (\S+)", out, re.M)
    by = re.search(r"^(PASS|FAIL) bytes: (.*)$", out, re.M)
    return (ob.group(1) if ob else "", ob.group(2) if ob else "", by.group(1) if by else "",
            by.group(2).strip()[:120] if by else "")


def _kept_path(src_file):
    return PHASE_RUN / "match_one_src" / (hashlib.sha256(src_file.read_bytes()).hexdigest() + src_file.suffix.lower())


def _one(sym, unit_rel, logname):
    """Run match_one once on the current COPY; -> (rc, objdiff verdict, pct, bytes verdict, bytes text, elapsed)."""
    kp = _kept_path(COPY / unit_rel)
    existed = kp.exists()
    t0 = time.time()
    p = subprocess.run([PY, str(common.REPO / "tools" / "match_one.py"), "--symbol", sym, "--task", TASK,
                        "--src", str(COPY), "--ledger", str(OUT / "drafts_ledger.jsonl"), "--workdir", WORKDIR],
                       capture_output=True, text=True, cwd=common.REPO)
    dt = time.time() - t0
    out = p.stdout + "\n--- stderr\n" + p.stderr
    (OUT / "drafts_logs").mkdir(exist_ok=True)
    (OUT / "drafts_logs" / logname).write_text(out, encoding="utf-8")
    if not existed and kp.exists():
        with open(OUT / "drafts_kept_new.txt", "a", encoding="utf-8") as f:
            f.write(str(kp) + "\n")
    return (p.returncode,) + _parse(p.stdout) + (round(dt, 1),)


def do_run(limit=None):
    common.need(OUT / "drafts.csv", "drafts.py list")
    rows = list(csv.DictReader(open(OUT / "drafts.csv", encoding="utf-8")))
    todo = [r for r in rows if r["in_draft"] == "1" and r["opener_line"]]
    if limit:
        todo = todo[:limit]
    if not COPY.is_dir():
        shutil.copytree(common.SRC, COPY)
        print(f"copied src -> {COPY}", flush=True)
    res = []
    n = len(todo)
    print(f"PROGRESS: drafts 0/{n}", flush=True)
    for i, r in enumerate(todo, 1):
        f_rel = r["file"][len("src/"):]
        unit = COPY / f_rel
        orig = (common.SRC / f_rel).read_text(encoding="utf-8")
        assert unit.read_text(encoding="utf-8") == orig, f"{unit} differs from src before the run"
        syms = r["symbols"].split("|") if r["symbols"] else []
        row = [r["file"], r["line"], r["va"], syms[0] if syms else "", r["claims_obj100"], r["claims_bytes"]]
        if len(syms) != 1:
            res.append(row + ["skip", "", f"{len(syms)} symbols at the VA", "", "", "", ""])
            print(f"PROGRESS: drafts {i}/{n}", flush=True)
            continue
        lines = orig.split("\n")
        k = int(r["opener_line"]) - 1
        lines[k] = "#if 0" if re.match(r"^\s*#\s*ifndef", lines[k]) else "#if 1"
        a_text = "\n".join(lines)
        try:
            unit.write_text(a_text, encoding="utf-8", newline="")
            out = _one(syms[0], f_rel, f"{i:03d}_A.txt")
            mode = "A"
            if out[0] == 2:  # refused (symbol not defined, build failure, ...): retry with NON_MATCHING defined
                unit.write_text("#define NON_MATCHING\n" + a_text, encoding="utf-8", newline="")
                outb = _one(syms[0], f_rel, f"{i:03d}_B.txt")
                if outb[0] != 2:
                    out, mode = outb, "B"
                else:
                    mode = "A+B none"
        finally:
            unit.write_text(orig, encoding="utf-8", newline="")
        rc, ov, pct, bv, btxt, dt = out
        res.append(row + [mode, rc, ov, pct, bv, btxt, dt])
        print(f"{i}/{n} {r['va']} mode {mode} rc {rc} objdiff {pct} bytes {bv} {dt}s", flush=True)
        print(f"PROGRESS: drafts {i}/{n}", flush=True)
    with open(OUT / "drafts_results.csv", "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["file", "line", "va", "symbol", "claims_obj100", "claims_bytes", "mode", "rc", "objdiff_verdict",
                    "objdiff", "bytes_verdict", "bytes", "seconds"])
        w.writerows(res)
    print(f"done {len(res)} drafts -> {OUT / 'drafts_results.csv'}", flush=True)


def do_clean():
    if COPY.is_dir():
        shutil.rmtree(COPY)
    w = PHASE_RUN / f"match_one.{WORKDIR}"
    if w.is_dir():
        shutil.rmtree(w)
    lk = Path(str(w) + ".lock")
    if lk.exists():
        lk.unlink()
    kn = OUT / "drafts_kept_new.txt"
    n = 0
    if kn.is_file():
        for line in kn.read_text(encoding="utf-8").splitlines():
            q = Path(line.strip())
            if q.is_file() and q.parent.name == "match_one_src":
                q.unlink()
                n += 1
    print(f"clean: srccopy and workdir removed; {n} kept-source files of this run deleted")


if __name__ == "__main__":
    cmd = sys.argv[1] if len(sys.argv) > 1 else ""
    if cmd == "list":
        do_list()
    elif cmd == "run":
        do_run(int(sys.argv[3]) if "--limit" in sys.argv else None)
    elif cmd == "clean":
        do_clean()
    else:
        sys.exit(__doc__)
