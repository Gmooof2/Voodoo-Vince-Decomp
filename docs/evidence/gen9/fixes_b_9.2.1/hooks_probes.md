# T9.1.c3 — hook probes: canary timeout pin, commit_task sweep, P2, pre-commit cost, deny matching, two design notes
Spec: docs/evidence/gen9/tool_overview_9.2.1/thinker/hooks.md:21, :23-24, :68-77, :81, :89-90. RUN-PIPE proposal:
run_pipe_proposal.md (beside this file). Scratch clone: `git clone` of the repo at 9caebc8f5 in the task's scratch
(deleted after), `core.hooksPath githooks`, local config/*.json copied in. Each item: command · result.

## Canary timeout pin (hooks.md:23)
- Question: does peer_canary's launcher control pin the PreToolUse `"timeout": 10` (.claude/settings.json:80)?
- Answer: no. tools/peer_canary.py:121-127 `hooks_for()` reads only `matcher` and `command`; :132 `run_hook()` uses
  its own `timeout=60`; :424-428 control c-launcher swaps only `command`; :228-230 the `matcher` check reads matchers.
  grep `"timeout"` in tools/ and tests/: only tools/bench.py and tools/pa_ext.py:537 (its own PermissionRequest hook).
- So the developer's settings.json:80 edit 10 -> 60 needs no canary change; `peer_canary` and `--controls` stay green.

## Candidate 2: commit_task.sh sweep (hooks.md:68-77)
- Known-bad: in the clone, append a line to phase-ends/current/logs/T1.md (another task's log), `echo B > B.txt`,
  `bash tools/commit_task.sh T9 "candidate 2 known-bad" B.txt`. Result: rc 0, the commit holds B.txt AND logs/T1.md
  (2 files); the wanted result (B only, T1.md still modified) does not hold. Sweep reproduced.
- Known-good: new logs/T9.c9.md + B2.txt, `commit_task.sh T9 "..." B2.txt`: both committed, as wanted.
- Mechanism check: `git add C.txt` (a foreign staged path outside AUTO), then `commit_task.sh T9 "..." B3.txt`: the
  commit holds B3.txt only; C.txt stays staged (`A  C.txt`). So "refuse when the index holds unnamed paths" aims at the
  wrong mechanism: the sweep is AUTO staged wholesale (commit_task.sh:103-105) and committed (:120-121) under `--only`
  (:129).
- Corrected: docs/ops/pa3_issues.md 2026-12-18 entry, item (2) and the Suggest line (AUTO adds only the caller's own
  task files; other AUTO paths only when named).

## P2: sequencer verbs and hooks (hooks.md:81)
- Script scripts/p2.sh beside this file (moved from scratch in T9.1.c7; run from a scratch folder): wraps every hook in a scratch hooks dir that logs its name, then runs the clone's
  githooks/<hook>; core.hooksPath -> that dir. Probe commits by plumbing (`commit-tree`, no hooks): S1 = HEAD + a line
  appended to config/audit_address_accepted.txt (in verifier_lock.LISTED), X = HEAD + an unrelated file. Per verb: a
  fresh branch, the verb, the hooks logged, whether a commit changing the LISTED file landed.
- revert (`git revert --no-edit HEAD` on S1): rc 0; hooks prepare-commit-msg, post-commit; pre-commit NO, commit-msg
  NO; LISTED change landed.
- cherry-pick (`git cherry-pick S1` on HEAD): rc 0; prepare-commit-msg, post-commit; pre-commit NO, commit-msg NO;
  landed.
- rebase (`git rebase X` on S1): rc 0; pre-rebase, prepare-commit-msg, post-commit; pre-commit NO, commit-msg NO;
  landed.
- merge (`git merge --no-ff --no-edit S1` on X): rc 1; pre-merge-commit, prepare-commit-msg, commit-msg; pre-commit NO
  (githooks has no pre-merge-commit, so no firewall audit); commit-msg refused, not landed. A fast-forward merge makes no
  commit (no hook at all): not probed.
- am (`git am` of `format-patch -1 S1`, on HEAD): rc 0; applypatch-msg, pre-applypatch; pre-commit NO, commit-msg NO;
  landed.
- Controls (wrapper sees a plain commit): `commit_task.sh T1 ...` on the LISTED file: pre-commit, prepare-commit-msg,
  commit-msg run; commit-msg refused (`lock-list change ... in T1, which is not review: yes`), rc 1. `commit_task.sh
  T9 ...`: same hooks plus post-commit, landed (T9 is review: yes in the clone's plan).
- So revert, cherry-pick, rebase, am skip both hooks (git 2.55.0.windows.3); merge skips pre-commit only. Per spec
  :81 fallback: add `revert`, `cherry-pick`, `rebase`, `am` (and `merge` for the audit gap) to the deny group, plain
  and `-C .` (developer; a tripwire only: `bash tools/run.sh x -- git revert ...` is not matched).

## pre-commit cost (hooks.md:21)
- Clone, 3 files staged (README.md, docs/ops/INDEX.md, HOW_WE_WORK.md, one line each), `sh githooks/pre-commit`
  timed once: rc 0, 22.98 s wall. Its lines say `staged <class>: 0 of 6826`: audit_public `--staged` reads the whole
  index, not the 3 changed paths. One datapoint (cold cache possible); diagnostic-grade.

## Deny matching: `:*` (hooks.md:141, :24)
- `:*` equals ` *`: prefix at a word boundary; `git commit-tree` is not matched by `git commit:*`.
- docs/evidence/gen9/tool_overview_9.2.1/denymatch_9.2.1.py: probe rows now assert (commit-tree not matched; `git
  commit`, `GIT_DIR=x git commit -m y`, `echo hi; git push` matched); exits 1 when any row is off (was always 0).
  `PY denymatch_9.2.1.py .`: rc 0, `git commit-tree abc -m x | not matched | want not matched`, 60 as expected, 0 not.
  Known-bad control (scratch copy wanting commit-tree DENIED): rc 1, 59 as expected, 1 not.
- hooks.md:141 rewritten from "Ambiguous" to settled.

## Design note: run.sh self-detection with `[ -p /dev/stdout ]` (hooks.md:89)
- Probed under the Bash tool (Git Bash), test `[ -p /dev/stdout ]` in a child bash: unpiped: false (`[ -t 1 ]` false
  too; /proc/self/fd/1 shows `pipe:[...]`, the harness's native pipe, which the test does not count); `| cat`: true;
  `|& cat`: true; `> file`: false; `$(...)` capture: true. PowerShell-tool pipes: not probed (no PowerShell tool here).
- So run.sh could tell a bash pipe from a plain run today, but it would also refuse `out=$(bash tools/run.sh ...)`,
  it rests on how the harness wires stdout (a pty or MSYS pipe there would refuse every plain run), and the run has
  already started when it refuses. The peer_guard check reads the command before it runs and needs none of that.
  Recommendation: RUN-PIPE in peer_guard (proposal); no run.sh self-detection, at most a stderr warning later.

## Design note: hook-bypassed landings (hooks.md:90)
- Facts: P2 above (revert, cherry-pick, rebase, am land a LISTED change with no hook; merge skips pre-commit);
  `--no-verify` skips pre-commit and commit-msg by git's design. At 9caebc8f5 verifier_lock.LISTED holds
  githooks/pre-commit and pre-push but not githooks/commit-msg (tools/verifier_lock.py:28-64, comment "commit-msg does
  not (export/allowlist.txt)"); neither commit-msg nor export/release_list.txt appears in config/verifier.sha256,
  tools/check_env.py or tools/gate.py (grep).
- What still catches a bypassed landing: a LISTED file changed alone fails the gate's sha check (verifier_lock vs
  config/verifier.sha256). Caught by nothing: a landing that changes a LISTED file and config/verifier.sha256 together;
  any change to githooks/commit-msg or export/release_list.txt (the checker and its list).
- Options (no code here): (a) deny revert, cherry-pick, rebase, am (+ merge), plain and `-C .` (developer; settings);
  (b) pin commit-msg and release_list.txt: put them in LISTED (a review: yes change to verifier_lock, lane-1 files) or
  a check_env sha layer; (c) a gate step that re-runs commit-msg's admission over the commits since the last green
  gate (heavier; catches every bypass form). Recommended: (a) now, (b) in the next review: yes batch; (c) only after a
  real bypassed landing (none on record).

## Lines for the docs coder (not edited here)
- docs/ops/INDEX.md "Session checks" (:12-17): add probe P3 (Write `peer-probe/Probe Deny Only/probe.txt`, want a
  permission-layer refusal), per thinker/hooks.md:28, :82.
- docs/ops/INDEX.md "Permissions" / "Git hooks": revert, cherry-pick, rebase, am run neither pre-commit nor commit-msg;
  merge runs commit-msg but not pre-commit (this file, P2); `:*` deny rules match at a word boundary.
- docs/ops/INDEX.md or tools.md, pre-commit: about 23 s per commit on this tree, the whole index audited.
- After the developer applies RUN-PIPE: peer_guard row in tools.md / docs/ops (refusal RUN-PIPE, cases runpipe-*),
  and skill run-sh-no-pipe can point at the refusal.
