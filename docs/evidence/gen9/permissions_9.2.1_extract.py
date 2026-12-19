"""Permission-prompt census for phases 9.1 and 9.2.1 (T14.c1).

Walks the subagent transcripts, keeps every Bash/PowerShell command that no
`permissions.allow` rule in .claude/settings.json matches, classifies it into
shapes, and writes commands.tsv and summary.md to the folder named by its one
argument (a scratch folder, .run/<phase>/...); the 9.2.1 summary is kept as
docs/evidence/gen9/permissions_9.2.1_summary.md.
Transcripts are read line by line; no transcript text is printed, only counts.
"""
import fnmatch
import glob
import json
import os
import re
import shlex
import sys
from collections import Counter, defaultdict

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
SETTINGS = os.path.join(REPO, ".claude", "settings.json")
TRANSCRIPTS = os.path.join(os.path.expanduser("~"), ".claude/projects/J--Projects-Voodoo-Vince-Decompile/*/subagents/*.jsonl")  # 9.2.2 T12: was the literal home path (user-path audit)
OUT_DIR = None  # set by main() from argv[1]; was .run/9.2.1/t14 (fixed path, T12)
T91_START = "2026-12-17T23:44:57Z"
T921_START = "2026-12-18T13:44:15Z"
MATCHING_TASKS = {"T3", "T4", "T5", "T6"}
REPO_FWD = "J:/Projects/Voodoo Vince Decompile"
SHAPES = ["leading_cd", "pipe", "git_read", "git_other", "py_heredoc", "py_c", "py_other_script",
          "write_outside_repo", "redirect", "read_only_unix", "other"]
COLS = ["9.1 matching", "9.1 tooling", "9.2.1"]


def rule_matches(rule, tool, command):
    """Shared matcher: `Tool(X:*)` = prefix X; `Tool(pattern)` = fnmatch glob."""
    m = re.fullmatch(r"(\w+)\((.*)\)", rule, re.S)
    if not m or m.group(1) != tool:
        return False
    inner = m.group(2)
    if inner.endswith(":*"):
        return command.startswith(inner[:-2])
    return fnmatch.fnmatchcase(command, inner)


def load_rules(kind):
    with open(SETTINGS, encoding="utf-8") as f:
        return json.load(f)["permissions"][kind]


def norm_ts(ts):
    # transcript timestamps look like 2026-12-18T13:44:15.123Z; compare on the second
    return ts[:19] + "Z" if ts else ""


def phase_of(ts):
    t = norm_ts(ts)
    if not t:
        return None
    if T91_START <= t < T921_START:
        return "9.1"
    if t >= T921_START:
        return "9.2.1"
    return None


def text_of(content):
    if isinstance(content, str):
        return content
    if isinstance(content, list):
        parts = []
        for c in content:
            if isinstance(c, dict):
                if c.get("type") == "text":
                    parts.append(c.get("text", ""))
                elif c.get("type") == "tool_result":
                    parts.append(text_of(c.get("content")))
            elif isinstance(c, str):
                parts.append(c)
        return "\n".join(parts)
    return ""


def task_role(brief):
    m = re.search(r"CODER TASK (T\d+(?:\.\d+)*?)\.c\d+", brief)
    if m:
        return m.group(1), "coder"
    m = re.search(r"TASK:\s*(T\d+(?:\.\d+)?)\b", brief)
    task = m.group(1) if m else "other"
    if re.search(r"^\s*QUESTION\b", brief, re.M):
        return task, "retriever"
    if m:
        return task, "expert"
    return task, "other"


def is_outside(path):
    p = path.strip("'\"").replace("\\", "/")
    if p.startswith("/dev/null"):
        return False
    absolute = bool(re.match(r"^([A-Za-z]:/|/[A-Za-z]/|/|~)", p))
    if not absolute:
        return False
    low = p.lower()
    if low.startswith(REPO_FWD.lower()) or low.startswith("/j/projects/voodoo vince decompile"):
        return False
    return True


def write_targets(cmd):
    targets = [t for t in re.findall(r"(?<![0-9&<])>>?\s*(\"[^\"]+\"|'[^']+'|[^\s;&|]+)", cmd)]
    for seg in re.split(r"\|\||&&|[;|\n]", cmd):
        try:
            toks = shlex.split(seg, posix=True)
        except ValueError:
            toks = seg.split()
        if not toks:
            continue
        head, args = toks[0], [a for a in toks[1:] if not a.startswith("-")]
        if head in ("cp", "mv") and args:
            targets.append(args[-1])
        elif head in ("tee", "mkdir", "rm", "touch"):
            targets.extend(args)
    return targets


GIT_READ = r"(log|show|diff|status|ls-files|ls-tree|rev-parse|cat-file|blame|grep|branch --list)\b"
READ_ONLY = {"ls", "cat", "head", "tail", "wc", "grep", "find", "sort", "diff"}


def shapes_of(cmd):
    s = set()
    c = cmd.strip()
    if re.match(r"cd\s", c):
        s.add("leading_cd")
    if re.search(r"(?<!\|)\|(?!\|)", c):
        s.add("pipe")
    body = re.sub(r"^cd\s+(\"[^\"]*\"|'[^']*'|\S+)\s*(&&|;)\s*", "", c)
    if re.match(r"git\s+(-C\s+(\"[^\"]*\"|'[^']*'|\S+)\s+)?" + GIT_READ, body):
        s.add("git_read")
    elif re.match(r"git\b", body):
        s.add("git_other")
    py = re.match(r"(PY|python3?|py|\S*python(\.exe)?)\b", body, re.I)
    if py:
        if "<<" in body:
            s.add("py_heredoc")
        elif re.search(r"\s-c\s", body):
            s.add("py_c")
        else:
            s.add("py_other_script")
    if any(is_outside(t) for t in write_targets(c)):
        s.add("write_outside_repo")
    if re.search(r"(?<![0-9&<])>>?\s*[^\s&]", c) and not re.search(r">\s*/dev/null", c):
        s.add("redirect")
    first = body.split()[0] if body.split() else ""
    if first in READ_ONLY or (first == "sed" and re.match(r"sed\s+-n\b", body)):
        s.add("read_only_unix")
    if not s:
        s.add("other")
    return sorted(s, key=SHAPES.index)


def leading_token(cmd):
    body = re.sub(r"^cd\s+(\"[^\"]*\"|'[^']*'|\S+)\s*(&&|;)\s*", "", cmd.strip())
    toks = body.split()
    if not toks:
        return "(empty)"
    if toks[0] == "git" and len(toks) > 1:
        if toks[1] == "-C" and len(toks) > 3:
            return "git -C " + toks[2] + " " + toks[3]
        return "git " + toks[1]
    return toks[0][:40]


def esc(s):
    return s.replace("\\", "\\\\").replace("\t", "\\t").replace("\r", "\\r").replace("\n", "\\n")


def scan(path, allow):
    """Return [(phase, task, role, command, denied)] for unmatched commands; total count."""
    first_user = None
    pending = {}
    results = {}
    total = 0
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            try:
                rec = json.loads(line)
            except ValueError:
                continue
            msg = rec.get("message") or {}
            if rec.get("type") == "user":
                if first_user is None:
                    first_user = text_of(msg.get("content"))
                content = msg.get("content")
                if isinstance(content, list):
                    for c in content:
                        if isinstance(c, dict) and c.get("type") == "tool_result" and c.get("tool_use_id") in pending:
                            t = text_of(c.get("content"))
                            results[c["tool_use_id"]] = ("denied" in t) or ("Permission" in t)
            elif rec.get("type") == "assistant":
                content = msg.get("content")
                if not isinstance(content, list):
                    continue
                for c in content:
                    if not (isinstance(c, dict) and c.get("type") == "tool_use"):
                        continue
                    name = c.get("name")
                    if name not in ("Bash", "PowerShell"):
                        continue
                    cmd = (c.get("input") or {}).get("command")
                    ph = phase_of(rec.get("timestamp", ""))
                    if not isinstance(cmd, str) or ph is None:
                        continue
                    total += 1
                    if any(rule_matches(r, name, cmd) for r in allow):
                        continue
                    pending[c.get("id")] = (ph, cmd)
    task, role = task_role(first_user or "")
    rows = [(ph, task, role, cmd, results.get(tid, False)) for tid, (ph, cmd) in pending.items()]
    return rows, total


def main():
    global OUT_DIR
    if len(sys.argv) != 2 or sys.argv[1].startswith("-"):
        sys.exit("usage: permissions_9.2.1_extract.py <out_dir>  (a scratch folder, .run/<phase>/...)")
    OUT_DIR = sys.argv[1]
    allow = load_rules("allow")
    files = sorted(glob.glob(TRANSCRIPTS))
    os.makedirs(OUT_DIR, exist_ok=True)
    total = 0
    rows = []
    for i, p in enumerate(files, 1):
        r, t = scan(p, allow)
        rows.extend(r)
        total += t
        if i % 50 == 0 or i == len(files):
            print(f"PROGRESS: files {i}/{len(files)}", flush=True)

    counts = defaultdict(Counter)
    tokens = defaultdict(Counter)
    denied_n = 0
    with open(os.path.join(OUT_DIR, "commands.tsv"), "w", encoding="utf-8", newline="\n") as out:
        out.write("phase\ttask\trole\tmatching\tshapes\tdenied\tcommand\n")
        for ph, task, role, cmd, denied in rows:
            matching = ph == "9.1" and task in MATCHING_TASKS
            col = "9.2.1" if ph == "9.2.1" else ("9.1 matching" if matching else "9.1 tooling")
            sh = shapes_of(cmd)
            for s in sh:
                counts[s][col] += 1
                tokens[s][leading_token(cmd)] += 1
            denied_n += denied
            out.write("\t".join([ph, task, role, "yes" if matching else "no", ",".join(sh),
                                 "yes" if denied else "no", esc(cmd[:200])]) + "\n")

    col_tot = Counter()
    for ph, task, role, cmd, denied in rows:
        matching = ph == "9.1" and task in MATCHING_TASKS
        col_tot["9.2.1" if ph == "9.2.1" else ("9.1 matching" if matching else "9.1 tooling")] += 1
    with open(os.path.join(OUT_DIR, "summary.md"), "w", encoding="utf-8", newline="\n") as out:
        out.write("# Unmatched Bash/PowerShell commands, 9.1 and 9.2.1 (T14.c1)\n\n")
        out.write(f"totals: commands {total}; unmatched {len(rows)}; result text denied/Permission {denied_n}; "
                  f"files {len(files)}\n")
        out.write("unmatched per column: " + "; ".join(f"{c} {col_tot[c]}" for c in COLS) + "\n\n")
        out.write("## shape x column (a command can carry several shapes)\n")
        out.write("| shape | " + " | ".join(COLS) + " |\n|---|" + "---|" * len(COLS) + "\n")
        for s in SHAPES:
            out.write(f"| {s} | " + " | ".join(str(counts[s][c]) for c in COLS) + " |\n")
        out.write("\n## top leading tokens per shape\n")
        for s in SHAPES:
            top = tokens[s].most_common(8)
            out.write(f"- {s}: " + ", ".join(f"`{k}` {v}" for k, v in top) + "\n")
    print(f"totals: commands {total}; unmatched {len(rows)}; files {len(files)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
