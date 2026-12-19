"""stale_guards_9.2.2 (9.2.2 T4): rebuild every `#ifdef NON_MATCHING` block in src/ via match_one (alone, file), score it.

Usage: stale_guards_9.2.2.py [--one 0x<VA>[,0x<VA>..]] [--limit N] [--jobs N] [--out DIR]
                             [--write-page | --page PATH | --check | --control]
Blocks: every line `#ifdef NON_MATCHING` under src/ (count printed); its #endif (nesting-aware); the VA from the
  `// FUNCTION: USA 0x<VA>` in the comment run directly above (else the run directly below); the `// best:` line
  (run below, else above). No VA there but exactly one annotation inside the block (a class + its function): that VA,
  best from that annotation's comment run (field inner). Otherwise helper block: listed (class helper), never built.
Per function block, two modes in worker copy <out>/w<k>/src (guard line -> `#if 1 // T4 stale-guard sweep`, match_one
  --symbol <mangled name for the VA from match_one._funcs()> --task T4 --src <copy> --ledger <out>/ledger.jsonl
  --workdir t4w<k>, lines restored to exact bytes): alone (only its own guard flipped) and file (every guard of its
  file flipped, helpers included; skipped when the file has one guard: same source as alone). T4.c2: file mode
  replaces c1's retry-on-build-failure (the retry was this build; keeping both would be a resubmission).
Classes per mode: flip-recorded (rc 0, best line already objdiff 100.0 + bytes match) / flip-new (rc 0, anything else);
  better / worse / same (objdiff pct vs the best line's when both numeric, else the bytes verdict, match > provisional
  > mismatch); no-baseline (nothing comparable parsed); refused (rc 2 or build failure, reason). The block's class is
  the better mode's (rc 0 over rc 1, then objdiff, then bytes; alone on ties), field mode; `worse` only when both are
  worse. helper (not built). Results: <out>/results.jsonl (rewritten per run); match_one output per block in <out>/logs/.
Page (--write-page: docs/evidence/gen9/stale_guards_9.2.2.md; --page PATH): counts (mode split), leads (flip-new,
  better, worse), one line per block with both modes.
--check: the sweep into a fresh out dir (default .run/<phase>/t4/check/, wiped; an explicit --out must be absent or
  empty), no page; last line `stale guards: <a> flip-new, <b> worse of <n> blocks`; exit 1 when a+b > 0.
--control: finds a flip-recorded block and two `same` blocks (one function block per VA) by sweeping best-line
  candidates; in a src copy plants best lines (flip-recorded -> `objdiff 50.0, bytes mismatch`, same -> `objdiff
  100.0, bytes match`); `--check --src <copy>` on the two planted must be red (1 flip-new, 1 worse), on the third
  unplanted green. Prints `controls: <k> failed as expected of <k>`; exit 0 only if all hold.
Never edits src/; nothing goes to docs/matching/attempts*.jsonl (always --ledger). Percentages and verdicts only (D46).
Out default: .run/<phase>/t4/sweep/ (phase: tools/build.py phase_id()). Worker copies and match_one.t4w<k> workdirs
  are deleted at the end. Exit: 0 swept / check green / controls hold; 1 check red / a control failed; 2 refused
  (staged changes, no open phase, --one VA has no function block, --check out dir not empty, no control candidate).
"""
import argparse
import json
import queue
import re
import shutil
import subprocess
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

REPO = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(REPO / "tools"))
import build  # noqa: E402
import match_one  # noqa: E402
import timing  # noqa: E402

PAGE = REPO / "docs" / "evidence" / "gen9" / "stale_guards_9.2.2.md"
GUARD = re.compile(r"\s*#\s*ifdef\s+NON_MATCHING\b")
OPEN = re.compile(r"\s*#\s*if(n?def)?\b")
ENDIF = re.compile(r"\s*#\s*endif\b")
ANNOT = re.compile(r"^\s*// FUNCTION: USA 0x([0-9A-Fa-f]{8})")  # as match_finish_batch.ANNOT
FLIP = "#if 1 // T4 stale-guard sweep"
BYTES_RANK = {"match": 2, "provisional": 1, "mismatch": 0}
CLASSES = ("flip-new", "flip-recorded", "better", "worse", "same", "no-baseline", "refused", "helper")
CHECK_RE = re.compile(r"^stale guards: (\d+) flip-new, (\d+) worse of (\d+) blocks$")


def _lines(data):
    return re.findall(r"[^\n]*\n|[^\n]+", data)  # \n only, EOLs kept (as match_finish_batch.guard_source)


def _comment_run(lines, start, step):
    """-> [(line index, stripped text)] of the // run from start, walking by step."""
    out, k = [], start
    while 0 <= k < len(lines) and lines[k].lstrip().startswith("//"):
        out.append((k, lines[k].strip()))
        k += step
    return out


def enumerate_blocks(src):
    blocks = []
    for f in sorted(p for p in src.rglob("*") if p.is_file()):
        data = f.read_bytes().decode("latin-1")
        if "NON_MATCHING" not in data:
            continue
        lines = _lines(data)
        for i, ln in enumerate(lines):
            if not GUARD.match(ln):
                continue
            depth, end = 1, None
            for j in range(i + 1, len(lines)):
                if OPEN.match(lines[j]):
                    depth += 1
                elif ENDIF.match(lines[j]):
                    depth -= 1
                    if depth == 0:
                        end = j
                        break
            above, below = _comment_run(lines, i - 1, -1), _comment_run(lines, i + 1, 1)
            va = next((int(m.group(1), 16) for m in (ANNOT.match(c) for _, c in above + below) if m), None)
            inner = [j for j in range(i + 1, end or i) if ANNOT.match(lines[j])]
            use_inner = va is None and len(inner) == 1  # a block wrapping helpers + one annotated function (a class + it)
            if use_inner:
                va = int(ANNOT.match(lines[inner[0]]).group(1), 16)
                above += _comment_run(lines, inner[0], -1) + _comment_run(lines, inner[0] + 1, 1)
            hit = next(((k, c) for k, c in below + above if c.startswith("// best:")), None)
            best = hit[1].split("best:", 1)[1].strip() if hit else None
            blocks.append({"file": f.relative_to(src).as_posix(), "line": i + 1, "endif": None if end is None else end + 1,
                           "va": va, "best": best, "best_line": hit[0] + 1 if hit else None, "inner": use_inner})
    return blocks


def parse_best(text):
    """-> (objdiff pct float|None, bytes verdict|None, tolerance) from free text. tolerance: half a unit of the pct's last
    written decimal (99.97 covers 99.96795), 0 for 100 (match_one prints 100.0 only when exact)."""
    if not text:
        return None, None, 0
    m = re.search(r"objdiff:?\s+(\d+(?:\.(\d+))?)", text)
    pct = float(m.group(1)) if m else None
    tol = 0 if pct is None or pct == 100.0 else 0.5 * 10 ** -len(m.group(2) or "")
    m = re.search(r"bytes:?\s+(match|mismatch|provisional|PASS|FAIL|equal|\+0x)", text)
    b = None if not m else {"PASS": "match", "equal": "match", "FAIL": "mismatch", "+0x": "mismatch"}.get(m.group(1),
                                                                                                      m.group(1))
    return pct, b, tol


def parse_today(out):
    m = re.search(r"^(?:PASS|FAIL) objdiff: (\S+)", out, re.M)
    od = None if not m else (float(m.group(1)) if re.fullmatch(r"\d+(?:\.\d+)?", m.group(1)) else m.group(1))
    m = re.search(r"^(?:PASS|FAIL) bytes: (\S+)", out, re.M)
    b = m.group(1).rstrip(";,") if m else None
    return od, b


def classify(rc, od, b, base_pct, base_b, tol, out):
    if rc == 0:
        return ("flip-recorded" if base_pct == 100.0 and base_b == "match" else "flip-new"), None
    refused = re.findall(r"match_one: REFUSED (.*)", out)
    if rc == 2:
        return "refused", (refused[-1] if refused else "rc 2")[:160]
    if "FAIL build" in out or od is None:
        m = re.search(r"^FAIL (build: .*|target: .*)$", out, re.M)
        return "refused", (m.group(1) if m else "no objdiff result")[:160]
    tp = od if isinstance(od, float) else None
    if tp is not None and base_pct is not None and abs(tp - base_pct) > tol:
        return ("better" if tp > base_pct else "worse"), None
    tr, br = BYTES_RANK.get(b), BYTES_RANK.get(base_b)
    if tr is not None and br is not None and tr != br:
        return ("better" if tr > br else "worse"), None
    if (tp is not None and base_pct is not None) or (tr is not None and br is not None):
        return "same", None
    return "no-baseline", None


def _flip_and_run(wsrc, blk, sym, k, ledger, all_guards):
    path = wsrc / blk["file"]
    orig = path.read_bytes()
    lines = _lines(orig.decode("latin-1"))
    idx = [i for i, ln in enumerate(lines) if GUARD.match(ln)] if all_guards else [blk["line"] - 1]
    for i in idx:
        eol = "\r\n" if lines[i].endswith("\r\n") else "\n" if lines[i].endswith("\n") else ""
        lines[i] = FLIP + eol
    path.write_bytes("".join(lines).encode("latin-1"))
    try:
        p = subprocess.run([sys.executable, str(REPO / "tools" / "match_one.py"), "--symbol", sym, "--task", "T4",
                            "--src", str(wsrc), "--ledger", str(ledger), "--workdir", f"t4w{k}"], cwd=REPO,
                           stdin=subprocess.DEVNULL, capture_output=True, text=True, encoding="utf-8", errors="replace")
    finally:
        path.write_bytes(orig)
    return p.returncode, p.stdout + p.stderr


def _score(rc, text, sym, blk):
    od, b = parse_today(text)
    bp, bb, tol = parse_best(blk["best"])
    cls, why = classify(rc, od, b, bp, bb, tol, text.replace(sym, "<symbol>").replace(str(REPO) + "\\", ""))
    return {"rc": rc, "objdiff": od, "bytes": b, "cls": cls, "reason": why}


def _pick(modes):
    """-> (mode name, score) of the better scored mode (rc 0 over rc 1, then objdiff, then bytes; alone first on ties);
    a worse pick yields to a scored mode that is not worse. None when every mode was refused."""
    scored = [(n, m) for n, m in modes if m["cls"] != "refused"]
    if not scored:
        return None
    scored.sort(key=lambda nm: (nm[1]["rc"] != 0, -(nm[1]["objdiff"] if isinstance(nm[1]["objdiff"], float) else -1.0),
                                -BYTES_RANK.get(nm[1]["bytes"], -1)))  # stable: alone stays first on a tie
    return next((s for s in scored if s[1]["cls"] != "worse"), scored[0]) if scored[0][1]["cls"] == "worse" else scored[0]


def run_block(blk, sym, wsrc, k, out):
    t0 = time.perf_counter()
    rc, text = _flip_and_run(wsrc, blk, sym, k, out / "ledger.jsonl", False)
    alone, log, file = _score(rc, text, sym, blk), text, None
    nguards = sum(1 for ln in _lines((wsrc / blk["file"]).read_bytes().decode("latin-1")) if GUARD.match(ln))
    if nguards > 1:  # 1 guard: the file build is the alone source (a resubmission)
        rc, text = _flip_and_run(wsrc, blk, sym, k, out / "ledger.jsonl", True)
        file = _score(rc, text, sym, blk)
        log += "\n--- file mode: every guard in the file flipped ---\n" + text
    (out / "logs" / f"0x{blk['va']:08X}_{blk['line']}.log").write_text(log, encoding="utf-8")
    bp, bb, _ = parse_best(blk["best"])
    pick = _pick([("alone", alone)] + ([("file", file)] if file else []))
    if pick:
        mode, m = pick
        cls, why = m["cls"], m["reason"]
    else:
        mode, m, cls = None, alone, "refused"
        why = f"alone: {alone['reason']}" + (f"; file: {file['reason']}" if file else "")
    return dict(blk, symbol=sym, cls=cls, reason=why, mode=mode, rc=m["rc"], objdiff=m["objdiff"], bytes=m["bytes"],
                base_objdiff=bp, base_bytes=bb, alone_mode=alone, file_mode=file, guards=nguards,
                seconds=round(time.perf_counter() - t0, 1))


def _fmt_mode(m):
    return f"objdiff {m['objdiff']} / bytes {m['bytes']} / rc {m['rc']}; {m['cls']}" + (
        f": {m['reason']}" if m["reason"] else "")


def _fmt(r):
    va = "-" if r["va"] is None else f"0x{r['va']:08X}"
    s = f"- {va} {r.get('symbol') or '-'} {r['file']}:{r['line']} {r['cls']}"
    if r["cls"] != "helper":
        if r.get("mode"):
            s += f" ({r['mode']})"
        if r.get("alone_mode"):
            s += f" alone({_fmt_mode(r['alone_mode'])})"
            s += f" file({_fmt_mode(r['file_mode'])})" if r.get("file_mode") else " file(skipped: 1 guard)"
        s += f" baseline(objdiff {r['base_objdiff']} / bytes {r['base_bytes']})"
        if r.get("reason") and not r.get("alone_mode"):
            s += f" reason: {r['reason']}"
    return s


def counts_by_mode(results):
    return {c: (sum(1 for r in results if r["cls"] == c),
                {m: sum(1 for r in results if r["cls"] == c and r.get("mode") == m) for m in ("alone", "file")})
            for c in CLASSES}


def check_line(results):
    """-> (rc, the bare --check line) over the built (non-helper) results."""
    built = [r for r in results if r["cls"] != "helper"]
    a = sum(1 for r in built if r["cls"] == "flip-new")
    b = sum(1 for r in built if r["cls"] == "worse")
    return (1 if a + b else 0), f"stale guards: {a} flip-new, {b} worse of {len(built)} blocks"


def write_page(path, results, cmd, nblocks, nfiles):
    counts = counts_by_mode(results)
    out = ["# Stale NON_MATCHING guards (9.2.2 T4)", "",
           f"Generated by `docs/evidence/gen9/stale_guards_9.2.2.py`; never hand-edited. Command: `{cmd}`.",
           f"Scanned: {nblocks} `#ifdef NON_MATCHING` blocks in {nfiles} files under src/; listed here: {len(results)}.",
           "Each function block built by match_one in a src copy twice (not a match claim; the gate decides): alone (its "
           "own guard flipped) and file (every guard in its file flipped; skipped with one guard). Class = the better "
           "mode (rc 0 over rc 1, then objdiff) vs the baseline, the block's `// best:` line parsed; worse only when "
           "both modes are worse. flip-recorded: rc 0 and the best line already said objdiff 100.0 + bytes match. "
           "Percentages and verdicts only (D46).", "",
           "## Counts", ""] + [f"- {c}: {n}" + (f" (alone {m['alone']}, file {m['file']})" if c != "helper" else "")
                               for c, (n, m) in counts.items()] + ["", f"Check: `{check_line(results)[1]}`", "",
                                                                    "## Leads (by VA)", ""]
    for c in ("flip-new", "better", "worse"):
        out += [f"### {c}", ""] + ([_fmt(r) for r in sorted((r for r in results if r["cls"] == c),
                                                            key=lambda r: (r["va"], r["line"]))] or ["- none"]) + [""]
    out += ["## Blocks (by file:line)", ""] + [_fmt(r) for r in sorted(results, key=lambda r: (r["file"], r["line"]))]
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")
    print(f"page: {path}")


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--one", metavar="0xVA[,0xVA..]", help="only the function block(s) of these VAs")
    ap.add_argument("--limit", type=int, help="first N function blocks (file:line order)")
    ap.add_argument("--jobs", type=int, default=1, help="parallel match_one runs, one worker copy each")
    ap.add_argument("--out", help="out dir (default .run/<phase>/t4/sweep/; --check: .run/<phase>/t4/check/)")
    ap.add_argument("--src", help=argparse.SUPPRESS)  # --check only: the tree to sweep (--control's planted copy)
    pg = ap.add_mutually_exclusive_group()
    pg.add_argument("--write-page", action="store_true", help=f"write {PAGE.relative_to(REPO).as_posix()}")
    pg.add_argument("--page", help="write the page to PATH instead")
    pg.add_argument("--check", action="store_true", help="sweep into a fresh scratch out dir, print the bare line, "
                    "exit 1 when any flip-new or worse")
    pg.add_argument("--control", action="store_true", help="planted best lines must turn --check red, one unplanted "
                    "same block green")
    a = ap.parse_args(argv)
    if a.src and not a.check:
        print("stale_guards: REFUSED --src is for --check only")
        return 2
    staged = subprocess.run(["git", "diff", "--cached", "--name-only"], cwd=REPO, capture_output=True, text=True)
    if staged.returncode != 0 or staged.stdout.strip():
        print(f"stale_guards: REFUSED staged changes (git diff --cached): {staged.stdout.strip()[:200]}")
        return 2
    phase = build.phase_id()
    if not phase:
        print("stale_guards: REFUSED no open phase (phase-ends/current/PHASE_PLAN.md `# Phase <id>`)")
        return 2
    run_dir = REPO / ".run" / phase
    if a.control:
        return control(run_dir, a.jobs)
    if a.check and a.out:
        out = Path(a.out).resolve()
        if out.exists() and any(out.iterdir()):
            print(f"stale_guards: REFUSED --check out dir {out} is not empty (a fresh dir: its ledger is empty)")
            return 2
    elif a.check:
        out = run_dir / "t4" / "check"
        if out.exists():
            shutil.rmtree(out)
    else:
        out = Path(a.out).resolve() if a.out else run_dir / "t4" / "sweep"
    src = Path(a.src).resolve() if a.src else REPO / "src"
    blocks = enumerate_blocks(src)
    nfiles = len({b["file"] for b in blocks})
    print(f"blocks: {len(blocks)} `#ifdef NON_MATCHING` in {nfiles} files; function {sum(b['va'] is not None for b in blocks)}"
          f", helper {sum(b['va'] is None for b in blocks)}; best lines {sum(b['best'] is not None for b in blocks)}, "
          f"with an objdiff figure {sum(parse_best(b['best'])[0] is not None for b in blocks)}")
    todo = [b for b in blocks if b["va"] is not None]
    helpers = [] if a.one or a.limit else [b for b in blocks if b["va"] is None]
    if a.one:
        want = {int(x, 16) for x in a.one.split(",") if x.strip()}
        todo = [b for b in todo if b["va"] in want]
        missing = sorted(want - {b["va"] for b in todo})
        if missing:
            print(f"stale_guards: REFUSED no function block for {', '.join(f'0x{v:08X}' for v in missing)}")
            return 2
    if a.limit:
        todo = todo[:a.limit]
    results, secs, jobs = sweep(todo, src, out, a.jobs, _symbols(), run_dir)
    resf = out / "results.jsonl"
    results += [dict(b, symbol=None, cls="helper") for b in helpers]
    with resf.open("a", encoding="utf-8") as fh:
        for r in results:
            if r["cls"] == "helper":
                fh.write(json.dumps(r) + "\n")
    print("classes: " + ", ".join(f"{c} {n}" + (f" (alone {m['alone']}, file {m['file']})" if c != "helper" else "")
                                  for c, (n, m) in counts_by_mode(results).items()))
    print(f"seconds: {secs:.1f} for {len(todo)} built blocks, jobs {jobs}"
          + (f", {secs / len(todo):.1f} s/block wall" if todo else ""))
    if a.write_page or a.page:
        cmd = "PY docs/evidence/gen9/stale_guards_9.2.2.py " + " ".join(argv)
        write_page(Path(a.page).resolve() if a.page else PAGE, results, cmd.strip(), len(blocks), nfiles)
    print(f"results: {resf}")
    if a.check:
        rc, line = check_line(results)
        print(line)
        return rc
    return 0


def _symbols():
    names = {}
    for n, va, size in match_one._funcs():
        names.setdefault(va, {})
        names[va][n] = max(names[va].get(n) or 0, size or 0)
    return names


def sweep(todo, src, out, jobs, names, run_dir):
    """Build every block of todo in both modes over worker copies of src -> (results, seconds, jobs).
    <out>/results.jsonl is rewritten, one line per block as it finishes."""
    jobs = max(1, min(jobs, len(todo)))
    out.mkdir(parents=True, exist_ok=True)
    (out / "logs").mkdir(exist_ok=True)
    workers = [out / f"w{k}" for k in range(jobs)]
    results = []
    lock, done = threading.Lock(), [0]
    resf = out / "results.jsonl"
    resf.write_text("", encoding="utf-8")
    t0 = time.perf_counter()
    try:
        with timing.step("stale_guards_9.2.2", label="T4", marker="T4 stale-guard sweep"):
            for w in workers:
                if w.exists():
                    shutil.rmtree(w)
                shutil.copytree(src, w / "src")
            free = queue.Queue()
            for k in range(jobs):
                free.put(k)

            def one(blk):
                cand = names.get(blk["va"], {})
                if not cand:
                    r = dict(blk, symbol=None, cls="refused", reason="no func row for the VA in gate.SYMTABS", mode=None,
                             rc=None, objdiff=None, bytes=None, base_objdiff=None, base_bytes=None, alone_mode=None,
                             file_mode=None, guards=None, seconds=0)
                else:
                    sym = sorted(cand, key=lambda n: (-cand[n], n))[0]  # the sized row, then name (fixed tie-break)
                    k = free.get()
                    try:
                        r = run_block(blk, sym, workers[k] / "src", k, out)
                    finally:
                        free.put(k)
                with lock:
                    results.append(r)
                    with resf.open("a", encoding="utf-8") as fh:
                        fh.write(json.dumps(r) + "\n")
                    done[0] += 1
                    print(f"{_fmt(r)} ({r['seconds']}s)")
                    print(f"PROGRESS: blocks {done[0]}/{len(todo)}", flush=True)

            with ThreadPoolExecutor(jobs) as ex:
                for f in [ex.submit(one, b) for b in todo]:
                    f.result()
    finally:
        for w in workers:
            shutil.rmtree(w, ignore_errors=True)
        for k in range(jobs):
            shutil.rmtree(run_dir / f"match_one.t4w{k}", ignore_errors=True)
            (run_dir / f"match_one.t4w{k}.lock").unlink(missing_ok=True)
    return results, time.perf_counter() - t0, jobs


CTL_CANDIDATES = 8  # per kind: best-line candidates swept to find one flip-recorded and two same blocks


def control(run_dir, jobs):
    """--control (module docstring) -> exit code. Scratch .run/<phase>/t4/control/: deleted when all hold, kept else."""
    scratch = run_dir / "t4" / "control"
    if scratch.exists():
        shutil.rmtree(scratch)
    src = REPO / "src"
    blocks = [b for b in enumerate_blocks(src) if b["va"] is not None]
    per_va = {}
    for b in blocks:
        per_va[b["va"]] = per_va.get(b["va"], 0) + 1
    single = [b for b in blocks if per_va[b["va"]] == 1 and b["best_line"]]  # --one selects exactly this block
    recorded = [b for b in single if parse_best(b["best"])[:2] == (100.0, "match")][:CTL_CANDIDATES]
    same = [b for b in single if (parse_best(b["best"])[0] or 100.0) < 100.0][:CTL_CANDIDATES]
    found, _, _ = sweep(recorded + same, src, scratch / "find", jobs, _symbols(), run_dir)
    cls = {(r["file"], r["line"]): r["cls"] for r in found}
    rec = next((b for b in recorded if cls[(b["file"], b["line"])] == "flip-recorded"), None)
    sames = [b for b in same if cls[(b["file"], b["line"])] == "same"][:2]
    if rec is None or len(sames) < 2:
        print(f"stale_guards: REFUSED control: flip-recorded {int(rec is not None)} of 1, same {len(sames)} of 2 among "
              f"{len(recorded)} + {len(same)} candidates ({scratch / 'find' / 'results.jsonl'})")
        return 2
    copy = scratch / "src"
    shutil.copytree(src, copy)
    plants = [(rec, "objdiff 50.0, bytes mismatch", (50.0, "mismatch"), "flip-new"),
              (sames[0], "objdiff 100.0, bytes match", (100.0, "match"), "worse")]
    for b, text, _, _ in plants:
        p = copy / b["file"]
        lines = _lines(p.read_bytes().decode("latin-1"))
        old = lines[b["best_line"] - 1]
        eol = "\r\n" if old.endswith("\r\n") else "\n" if old.endswith("\n") else ""
        lines[b["best_line"] - 1] = old[:len(old) - len(old.lstrip())] + f"// best: {text}" + eol
        p.write_bytes("".join(lines).encode("latin-1"))
    planted = {(b["file"], b["line"]): b for b in enumerate_blocks(copy)}
    took = [(b, parse_best(planted[(b["file"], b["line"])]["best"])[:2]) for b, _, want, _ in plants]
    plants_ok = all(got == want for (_, got), (_, _, want, _) in zip(took, plants))

    def check(name, vas):
        out = scratch / name
        p = subprocess.run([sys.executable, str(Path(__file__).resolve()), "--check", "--src", str(copy), "--out",
                            str(out), "--one", ",".join(f"0x{v:08X}" for v in vas), "--jobs", str(jobs)], cwd=REPO,
                           stdin=subprocess.DEVNULL, capture_output=True, text=True, encoding="utf-8", errors="replace")
        (scratch / f"{name}.log").write_text(p.stdout + p.stderr, encoding="utf-8")
        last = ([ln for ln in p.stdout.splitlines() if ln.strip()] or [""])[-1]
        res = {}
        if (out / "results.jsonl").is_file():
            res = {r["va"]: r["cls"] for r in map(json.loads, (out / "results.jsonl").read_text("utf-8").splitlines())}
        return p.returncode, CHECK_RE.match(last), last, res

    rc, m, last, res = check("red", [rec["va"], sames[0]["va"]])
    reds = []
    for i, (b, text, _, want_cls) in enumerate(plants):
        counted = m is not None and m.group(3) == "2" and int(m.group(1 if want_cls == "flip-new" else 2)) == 1
        ok = plants_ok and rc == 1 and counted and res.get(b["va"]) == want_cls
        reds.append((f"{i + 1} 0x{b['va']:08X} {b['file']}:{b['line']} best planted `{text}`", ok,
                     f"rc {rc}, class {res.get(b['va'])} (want {want_cls}), `{last}`"))
    g = sames[1]
    grc, gm, glast, gres = check("green", [g["va"]])
    green_ok = grc == 0 and gm is not None and gm.group(1, 2, 3) == ("0", "0", "1") and gres.get(g["va"]) == "same"
    for b, got in took:
        print(f"{'ok  ' if plants_ok else 'FAIL'} plant parsed at {b['file']}:{b['best_line']}: {got}")
    for case, ok, detail in reds:
        print(f"{'ok  ' if ok else 'FAIL'} {case}: {detail}")
    print(f"{'ok  ' if green_ok else 'FAIL'} green 0x{g['va']:08X} {g['file']}:{g['line']} unplanted same: "
          f"rc {grc}, class {gres.get(g['va'])}, `{glast}`")
    k = sum(1 for _, ok, _ in reds if ok)
    all_ok = plants_ok and green_ok and k == len(reds)
    if all_ok:
        shutil.rmtree(scratch, ignore_errors=True)
    else:
        print(f"kept: {scratch}")
    print(f"controls: {k} failed as expected of {len(reds)}")
    return 0 if all_ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
