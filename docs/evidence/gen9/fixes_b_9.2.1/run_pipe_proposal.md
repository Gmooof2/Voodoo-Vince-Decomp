# T9.1.c3 — RUN-PIPE refusal in peer_guard: proposal for the developer (R1519)
Spec: docs/evidence/gen9/tool_overview_9.2.1/thinker/hooks.md:47-57 (candidate 4), :23 (timeout). Status: PROPOSAL,
not applied. tools/peer_guard.py and tests/peer_guard/cases.jsonl are unchanged in this commit; the developer applies.
Base: both files byte-equal at 9caebc8f5 (the HEAD this was proved on) and at the working tree then.

## What it does
- `run_pipe(cmd, tool)` (new) runs after `shell_check()` in `check()`, for Bash and PowerShell only; a peer/push
  refusal still wins. Splits the command into pipeline stages at `|`, `|&`, `||`, `&&`, `;`, `&`, newline outside
  quotes (escape `\` for Bash, `` ` `` for PowerShell; `2>&1`, `>&2`, `&>` are redirects). A stage followed by `|` or
  `|&` is refused when its first word (after VAR=v and the ASK_PREFIX words: env, time, nohup ...; a leading `(`/`{`
  stripped) ends in `tools/run.sh` or `tools/run.ps1`, or is bash/sh/pwsh/powershell[.exe] whose first non-option
  word does (pwsh `-ExecutionPolicy <v>` skipped).
- Message (exact, spec :52): `R_RUNPIPE`. One message for run.sh and run.ps1, as written in the spec.
- Allowed: run.sh as an argument (`grep -n exit tools/run.sh | head`), `||`, a quoted pipe inside the wrapped
  command (`-- bash -c 'a | b'`), a pipe in a later stage (`...; git status | head`), `scripts/run.sh | tail`.
- Limits (spec :55): `$(...)` and subshell groups best effort (`(bash tools/run.sh ..) | tail` and
  `x=$(bash tools/run.sh .. | tail)` are refused; a pipe inside `bash -c '<run.sh .. | tail>'` is not seen); a `#`
  comment holding `|` after run.sh would refuse falsely; `cd tools && bash ./run.sh | tail` (cwd-relative) is not seen.
- Cases: 26 new lines in tests/peer_guard/cases.jsonl (13 refuse `runpipe-bad-*`, 13 allow `runpipe-good-*`; 10 Bash
  + 3 PowerShell refuse). The absolute-path case uses the `{ROOT-VV+/tools/run.sh}` placeholder (D132).

## Apply and check (developer)
1. `git apply docs/evidence/gen9/fixes_b_9.2.1/run_pipe_proposal.md` (git skips the prose around the diff; proved
   with `--check` and a real apply in a scratch clone).
2. `PY tools/peer_canary.py --cases` → `peer_canary: 814 passed, 0 failed of 814` (788 today + 26).
3. `PY tools/peer_canary.py --controls` → `controls: 5 failed as expected of 5; baseline ok`.
Optional: `PY tools/peer_canary.py` (quick) → 17 of 17. Then commit both files (tools/peer_guard.py is a guard file:
settings-denied to agents, so the developer's own edit).

## Timeout 10 -> 60 (developer's edit, .claude/settings.json:80)
- peer_canary does not pin it: `hooks_for()` reads only `matcher` and `command` (tools/peer_canary.py:121-127);
  `run_hook()` uses its own `timeout=60` (:132); control c-launcher swaps only `command` (:424-428); the quick
  `matcher` check reads the matcher only (:228-230). No canary change needed. Nothing else in tools/ or tests/ reads
  the hook's `timeout` (grep `"timeout"`: only tools/bench.py and tools/pa_ext.py's own PermissionRequest hook).

## Proof (scratch, deleted after; the runner kept in scripts/ beside this file, T9.1.c7)
- Canary on the unchanged repo before the work: quick 17/17, `--cases` 788/788, `--controls` 5 of 5 + baseline ok.
- Runner `scripts/runpipe_proof.py <root> <cases>`: the repo's peer_canary `--cases` with CASES swapped to old+new
  (814) and `--root` a scratch root holding the HEAD shim, config copies and the guard under test; then every
  `runpipe-bad-*` stderr compared to the spec message.
  - Red first, HEAD guard: 801 passed, 13 failed (exactly the 13 runpipe-bad, rc 0 = allowed); message 0 of 13; rc 1.
  - Patched guard: 814 passed, 0 failed (every old verdict unchanged, new good allowed, new bad refused); message
    exact 13 of 13; rc 0.
- Post-apply rehearsal: a scratch clone of 9caebc8f5 with the diff applied (`git apply` of this file) and the local
  config + settings.local.json copied in; the applied files byte-equal the proved copies: `--cases` 814/814,
  `--controls` 5 of 5 + baseline ok, quick 17/17 (rc 0 each); allowed Read hook call 81-84 ms mean of 10 (HEAD 83-84).

## The diff
```diff
diff --git a/tests/peer_guard/cases.jsonl b/tests/peer_guard/cases.jsonl
index 900251d99..d15c5a845 100644
--- a/tests/peer_guard/cases.jsonl
+++ b/tests/peer_guard/cases.jsonl
@@ -768,3 +768,29 @@
 {"id": "allow-bash-git-stash-list-guard", "tool": "Bash", "input": {"command": "git stash list -- tools/peer_guard.py"}, "expect": "allow"}
 {"id": "allow-bash-git-reset-guard", "tool": "Bash", "input": {"command": "git reset -- tools/peer_guard.py"}, "expect": "allow"}
 {"id": "allow-bash-cat-2to1-pipe-head-guard", "tool": "Bash", "input": {"command": "cat tools/peer_guard.py 2>&1 | head"}, "expect": "allow"}
+{"id": "runpipe-bad-tail", "tool": "Bash", "input": {"command": "bash tools/run.sh x -- cmd | tail"}, "expect": "refuse"}
+{"id": "runpipe-bad-2to1-grep", "tool": "Bash", "input": {"command": "bash tools/run.sh x -- cmd 2>&1 | grep FAIL"}, "expect": "refuse"}
+{"id": "runpipe-bad-direct", "tool": "Bash", "input": {"command": "tools/run.sh x -- cmd | head -5"}, "expect": "refuse"}
+{"id": "runpipe-bad-dotslash-pipeamp", "tool": "Bash", "input": {"command": "./tools/run.sh x -- cmd |& tail -3"}, "expect": "refuse"}
+{"id": "runpipe-bad-sh-nospace", "tool": "Bash", "input": {"command": "sh tools/run.sh x -- make|tail"}, "expect": "refuse"}
+{"id": "runpipe-bad-after-and", "tool": "Bash", "input": {"command": "cd docs && bash tools/run.sh x -- cmd | tail"}, "expect": "refuse"}
+{"id": "runpipe-bad-env-time", "tool": "Bash", "input": {"command": "FOO=1 time bash -x tools/run.sh x -- cmd | tail"}, "expect": "refuse"}
+{"id": "runpipe-bad-subshell", "tool": "Bash", "input": {"command": "(bash tools/run.sh x -- cmd) | tail"}, "expect": "refuse"}
+{"id": "runpipe-bad-abs-quoted", "tool": "Bash", "input": {"command": "bash \"{ROOT-VV+/tools/run.sh}\" x -- cmd | tail"}, "expect": "refuse"}
+{"id": "runpipe-bad-exe-path", "tool": "Bash", "input": {"command": "/usr/bin/bash.exe tools/run.sh x -- cmd | tail"}, "expect": "refuse"}
+{"id": "runpipe-bad-ps-call", "tool": "PowerShell", "input": {"command": "& .\\tools\\run.ps1 x -- cmd | Select-Object -Last 5"}, "expect": "refuse"}
+{"id": "runpipe-bad-ps-pwsh-file", "tool": "PowerShell", "input": {"command": "pwsh -NoProfile -ExecutionPolicy Bypass -File tools/run.ps1 x -- cmd | Select-String FAIL"}, "expect": "refuse"}
+{"id": "runpipe-bad-ps-bash", "tool": "PowerShell", "input": {"command": "bash tools/run.sh x -- cmd 2>&1 | Select-Object -Last 5"}, "expect": "refuse"}
+{"id": "runpipe-good-plain", "tool": "Bash", "input": {"command": "bash tools/run.sh x -- cmd"}, "expect": "allow"}
+{"id": "runpipe-good-tail-flag", "tool": "Bash", "input": {"command": "bash tools/run.sh x --tail 20 -- cmd 2>&1"}, "expect": "allow"}
+{"id": "runpipe-good-wrapped-squote", "tool": "Bash", "input": {"command": "bash tools/run.sh x -- bash -c 'a | b'"}, "expect": "allow"}
+{"id": "runpipe-good-wrapped-dquote", "tool": "Bash", "input": {"command": "bash tools/run.sh x -- bash -c \"a | tail\""}, "expect": "allow"}
+{"id": "runpipe-good-oror", "tool": "Bash", "input": {"command": "bash tools/run.sh x -- cmd || echo failed"}, "expect": "allow"}
+{"id": "runpipe-good-arg-grep", "tool": "Bash", "input": {"command": "grep -n exit tools/run.sh | head"}, "expect": "allow"}
+{"id": "runpipe-good-arg-cat", "tool": "Bash", "input": {"command": "cat tools/run.sh | head -20"}, "expect": "allow"}
+{"id": "runpipe-good-later-stage", "tool": "Bash", "input": {"command": "bash tools/run.sh x -- cmd; git status --short | head"}, "expect": "allow"}
+{"id": "runpipe-good-redirect", "tool": "Bash", "input": {"command": "bash tools/run.sh x -- cmd > out.txt 2>&1 && echo ok"}, "expect": "allow"}
+{"id": "runpipe-good-echo-quoted", "tool": "Bash", "input": {"command": "echo \"bash tools/run.sh x | tail\""}, "expect": "allow"}
+{"id": "runpipe-good-other-run", "tool": "Bash", "input": {"command": "bash scripts/run.sh x | tail"}, "expect": "allow"}
+{"id": "runpipe-good-ps-plain", "tool": "PowerShell", "input": {"command": "& .\\tools\\run.ps1 x -- cmd"}, "expect": "allow"}
+{"id": "runpipe-good-ps-arg", "tool": "PowerShell", "input": {"command": "Get-Content tools/run.ps1 | Select-Object -First 5"}, "expect": "allow"}
diff --git a/tools/peer_guard.py b/tools/peer_guard.py
index 53c61e8a6..d930cbe5b 100644
--- a/tools/peer_guard.py
+++ b/tools/peer_guard.py
@@ -10,6 +10,10 @@ One list SPEC of (label, cls), resolved at run time to PATHS (label, path, cls);
   - own (this repo): never an ancestor; searching our repo is always allowed.
 Any `git ... push` at a command position, `git -C <dir> push` included, is refused (the settings deny list matches
 only the literal `git push` / `git -C . push` prefixes: docs/ops/INDEX.md "Permissions").
+RUN-PIPE (9.2.1 T9.1, R1519): a Bash/PowerShell pipeline stage that runs tools/run.sh or tools/run.ps1 (directly, or as
+bash/sh/pwsh/powershell <path>) followed by `|` or `|&` outside quotes is refused (R_RUNPIPE: the pipe replaces the
+wrapper's exit code); run.sh as an argument (`grep x tools/run.sh | head`), `||`, and a pipe quoted inside the wrapped
+command (`-- bash -c 'a | b'`) stay allowed; `$(...)` and subshell groups are best effort (run_pipe()).
 A peer name as a plain word (a grep pattern) stays allowed. Unlisted folders (our owned folders under VV-GAMEDIR,
 tools/public_walk.py:44-47) stay allowed. Paths: <repo>/config/peer_local.json `labels` (v5 A1.2; repo = parent of
 this tools/ dir), REF-ISO / REF-PROTO-X falling back to config/local_paths.json game_dir + retail_iso / prototype_dir;
@@ -44,7 +48,7 @@ talks to peers and uses names); self is allowed. Malformed
 (non-object input; `to` missing, empty or not a string; `recipient` not a string; `type` other than "message") is
 refused. Each decision appends `<iso time>\t<sender>\t<class>\t<allow|refuse>` to env PEER_GUARD_SEND_LOG, else
 <repo>/.run/peer_send.log (never the address or the text; a failed write is ignored)."""
-import datetime, json, ntpath, os, re, sys
+import datetime, json, ntpath, os, re, shlex, sys
 
 REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))  # parent of this script's tools/ dir
 SPEC = (  # (label, cls); labels only, no local path in this file (6.1 T3.c2): resolved at run time by load_paths()
@@ -88,6 +92,11 @@ R_REF = "peer_guard: the command names a read-only reference or another project'
 R_ANC = "peer_guard: recursive search over an ancestor of another project's folder ({}; v5 A9.2)"
 R_CWD = "peer_guard: the shell's cwd is inside another project's folder ({}; peer protocol §4)"
 R_PUSH = "peer_guard: git push is refused for every agent (fail-safe: never push; the developer pushes)"
+R_RUNPIPE = ("peer_guard: tools/run.sh is piped (RUN-PIPE): the pipe replaces its exit code and can cut the exit=<n> line, "
+             "so a failed run reads green. Run it unpiped; use --tail N or --grep PAT, or grep the log it names. "
+             "To pipe inside the wrapped command: -- bash -c '<a | b>'.")
+RUN_SCRIPT = re.compile(r"(?:^|/)tools/run\.(?:sh|ps1)$")  # on a word with / separators, lowercased
+RUN_SHELLS = ("bash", "sh", "pwsh", "powershell")
 R_FILE = "peer_guard: {} inside another project's folder is refused ({}; v5 A9.2: peer files are read only in their PUB-<tag> folder, through a retriever)"
 R_FANC = "peer_guard: {} search base is an ancestor of another project's folder ({}; v5 A9.2)"
 R_WRITE = "peer_guard: writing inside a read-only reference or another project's folder is refused ({}; peer protocol §5, v5 B1)"
@@ -315,6 +324,51 @@ def guard_file_ask(cmd):
     return None
 
 
+def run_pipe(cmd, tool):
+    """R_RUNPIPE when a pipeline stage running tools/run.sh or tools/run.ps1 (direct, or as bash/sh/pwsh/powershell
+    <path>, options skipped) is followed by | or |& outside quotes, else None (9.2.1 T9.1, R1519). The escape is \\ for
+    Bash, ` for PowerShell; 2>&1, >&2, &> are redirects, not separators; `$(...)` and subshell groups best effort."""
+    esc = "`" if tool == "PowerShell" else "\\"
+    stages, cur, q, i = [], [], None, 0  # (stage text, the operator after it)
+    while i < len(cmd):
+        ch = cmd[i]
+        if ch == esc and q != "'" and i + 1 < len(cmd):
+            cur.append(cmd[i:i + 2])
+            i += 2
+            continue
+        if q:
+            q = None if ch == q else q
+        elif ch in "\"'":
+            q = ch
+        elif ch in "|;&\n" and not (ch == "&" and (cmd[i - 1:i] in (">", "<") or cmd[i + 1:i + 2] == ">")):
+            op = cmd[i:i + 2] if cmd[i:i + 2] in ("||", "|&", "&&") else ch
+            stages.append(("".join(cur), op))
+            cur, i = [], i + len(op)
+            continue
+        cur.append(ch)
+        i += 1
+    for text, op in stages:
+        if op not in ("|", "|&"):
+            continue
+        lex = shlex.shlex(text.lstrip(" \t({!"), posix=True)
+        lex.whitespace_split, lex.commenters, lex.escape = True, "", "`" if tool == "PowerShell" else "\\"
+        try:
+            w = [x.replace("\\", "/").lower() for x in lex]
+        except ValueError:  # an unclosed quote: plain words
+            w = [x.strip("\"'").replace("\\", "/").lower() for x in text.lstrip(" \t({!").split()]
+        while w and (w[0] in ASK_PREFIX or re.match(r"\w+=", w[0])):
+            w.pop(0)
+        if not w:
+            continue
+        if re.sub(r"\.exe$", "", w[0].rsplit("/", 1)[-1]) in RUN_SHELLS:
+            w = w[1:]
+            while w and w[0].startswith("-"):  # options; pwsh -ExecutionPolicy/-ep takes a value
+                w = w[2:] if w[0] in ("-executionpolicy", "-ep") else w[1:]
+        if w and RUN_SCRIPT.search(w[0]):
+            return R_RUNPIPE
+    return None
+
+
 def need(inp, key):
     v = inp.get(key)
     if not isinstance(v, str) or not v:
@@ -388,7 +442,8 @@ def send_check(inp, ev):
 
 def check(tool, inp, cwd=None):
     if tool in SHELL_TOOLS:
-        return shell_check(need(inp, "command"), cwd)
+        cmd = need(inp, "command")
+        return shell_check(cmd, cwd) or run_pipe(cmd, tool)
     if tool in FILE_TOOLS:
         return file_check(tool, inp, cwd)
     return None
```
