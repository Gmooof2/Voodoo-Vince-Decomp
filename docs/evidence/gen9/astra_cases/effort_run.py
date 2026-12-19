"""Run Astra alone on the 29 effort cases (9.2.1 T13) at medium, high and xhigh: 87 calls.

Usage: python docs/evidence/gen9/astra_cases/effort_run.py <out.jsonl>

Method frozen in docs/evidence/gen9/astra_effort_9.2.1.md ("Before the run"):
- cases in sorted id order; case i runs its three levels starting at LEVELS[i % 3], rotating
  (so time of day does not line up with a level);
- per call: `astra_review.py pack <spec> --id eff-<level>-<id>`, `run eff-<level>-<id> --effort <level>`;
  exit 1 (call failed) is retried at most twice on the same packet; exit 2 (invalid answer) is not retried;
- one jsonl line per call (id, level, exit, verdict, confidence, need, tool_items, tokens, seconds, brief_chars,
  retries), appended as soon as the call ends; then the packet folder is deleted;
- a (id, level) already in the jsonl is skipped, so a stopped run resumes where it stopped;
- stop, exit 3, with nothing written for that call: Astra off (exit 4) or a call still failing after its retries
  with a usage-limit message. The runner never switches anything.
Prints `PROGRESS: calls <n>/87` after each call. Exit 0 when all 87 calls are in the jsonl.
This script never reads the key.
"""
import json
import re
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[3]
TOOL = REPO / "tools" / "astra_review.py"
LEVELS = ("medium", "high", "xhigh")
CASES = sorted("""k0066 k008c k0493 k0643 k0d69 k0dce k0f68 k1136 k3470 k37e6 k52b0 k56d4 k5917 k6208 k69c2
k6c53 k6e8c k73e0 k7bb1 k7d6f k8350 k8526 k8a51 k8a9e k8cf9 k8e11 kdab1 kf579 kffaf""".split())
LIMIT = re.compile(r"usage limit|rate limit|quota|limit reached|too many requests|429", re.I)
TOKENS = ("input_tokens", "cached_input_tokens", "output_tokens", "reasoning_output_tokens", "total_tokens")


def tool(*args):
    r = subprocess.run([sys.executable, str(TOOL), *args], cwd=REPO, capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    return r.returncode, (r.stdout or "") + (r.stderr or "")


def order():
    for i, cid in enumerate(CASES):
        for j in range(3):
            yield cid, LEVELS[(i + j) % 3]


def main(argv):
    if len(argv) != 2:
        print(__doc__)
        return 2
    sys.path.insert(0, str(REPO / "tools"))
    import astra_review  # read-only use: where the tool puts its packets
    root = astra_review.astra_root()
    out = Path(argv[1])
    done = set()
    if out.is_file():
        for ln in out.read_text(encoding="utf-8").splitlines():
            if ln.strip():
                r = json.loads(ln)
                done.add((r["id"], r["level"]))
    total = len(CASES) * len(LEVELS)
    n = len(done)
    print(f"PROGRESS: calls {n}/{total}", flush=True)
    for cid, level in order():
        if (cid, level) in done:
            continue
        pid = f"eff-{level}-{cid}"
        d = root / pid
        if d.exists():
            shutil.rmtree(d)  # a packet left by a stopped run: rebuilt from its spec
        rc, msg = tool("pack", str(HERE / cid / "spec.json"), "--id", pid)
        if rc != 0:
            print(f"pack {pid} rc {rc}: {msg.strip()}", flush=True)
            return 3
        brief_chars = len((d / "brief.md").read_text(encoding="utf-8"))
        retries = 0
        while True:
            rc, msg = tool("run", pid, "--effort", level)
            print(f"run {pid} rc {rc}: {msg.strip()[:400]}", flush=True)
            if rc == 4:
                print(f"STOP: Astra is off ({msg.strip()})", flush=True)
                shutil.rmtree(d, ignore_errors=True)
                return 3
            if rc == 1 and retries < 2:
                retries += 1
                continue
            break
        if rc == 1 and LIMIT.search(msg):
            print(f"STOP: call failed after {retries} retries with a limit message: {msg.strip()[:400]}", flush=True)
            shutil.rmtree(d, ignore_errors=True)
            return 3
        meta = json.loads((d / "meta.astra.json").read_text(encoding="utf-8")) if (d / "meta.astra.json").is_file() else {}
        ans = json.loads((d / "answer.astra.json").read_text(encoding="utf-8")) if rc == 0 else {}
        row = {"id": cid, "level": level, "exit": rc, "verdict": ans.get("verdict"),
               "confidence": ans.get("confidence"), "need": ans.get("need"), "tool_items": meta.get("tool_items"),
               **{k: meta.get(k) for k in TOKENS}, "seconds": meta.get("seconds"), "brief_chars": brief_chars,
               "retries": retries}
        if rc not in (0,):
            row["error"] = msg.strip()[:300]
        with out.open("a", encoding="utf-8", newline="\n") as f:
            f.write(json.dumps(row, ensure_ascii=False) + "\n")
        shutil.rmtree(d)
        n += 1
        print(f"PROGRESS: calls {n}/{total}", flush=True)
    return 0 if n == total else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv))
