"""Count entries in tracked lists at sampled commits (read-only; git show only)."""
import subprocess, sys

ROOT = next(str(p) for p in __import__("pathlib").Path(__file__).resolve().parents if (p / "tools" / "run.sh").is_file())  # the repo root; was the absolute J: path
FILES = [
    "config/provenance_accepted.txt", "config/pin_accepted.txt",
    "config/audit_address_accepted.txt", "config/audit_private_accepted.txt",
    "export/allowlist.txt", "export/release_list.txt", "config/verifier.sha256",
    "tools/verifier.sha256", "rules/INDEX.md", "cookbook/INDEX.md",
    "phase-ends/DISCUSSION_INDEX.md", ".claude-state/journal/TOPICS.md",
]


def git(*a):
    return subprocess.run(["git", "-C", ROOT, *a], capture_output=True, text=True, encoding="utf-8", errors="replace")


def count(rev, path):
    r = git("show", f"{rev}:{path}")
    if r.returncode:
        return "-"
    n = 0
    for ln in r.stdout.splitlines():
        s = ln.strip()
        if s and not s.startswith("#") and not s.startswith("<!--"):
            n += 1
    return n


revs = git("rev-list", "--reverse", "HEAD").stdout.split()
k = int(sys.argv[1]) if len(sys.argv) > 1 else 10
picks = [revs[int(i * (len(revs) - 1) / (k - 1))] for i in range(k)]
dates = {r: git("log", "-1", "--format=%cs", r).stdout.strip() for r in picks}
subj = {r: git("log", "-1", "--format=%s", r).stdout.strip()[:20] for r in picks}
print("file".ljust(36), " ".join(dates[r][5:] for r in picks))
for f in FILES:
    print(f.ljust(36), " ".join(str(count(r, f)).rjust(5) for r in picks))
print("subjects:", " | ".join(subj[r] for r in picks))
