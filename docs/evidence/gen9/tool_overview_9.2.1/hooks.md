# Hooks overview 9.2.1 (T6.c7): git hooks, settings PreToolUse, deny rules, candidates
HEAD ef622cb4b. Read for a verdict per hook (M28 spans per item).
Method (git hooks): scratch `git clone` of HEAD under `.run/9.2.1/t6/c7/` (deleted after), core.hooksPath githooks,
gitignored config/local_paths.json + peer_local.json copied in (private tree, S3 on). Each hook run directly:
`sh githooks/<hook> <args>` from the clone root, env PY set. Index plants by plumbing (`hash-object -w`,
`update-index --cacheinfo`, `read-tree HEAD` between cases); HEAD plants by `mktree --missing` + `commit-tree` +
`update-ref` (restored after); worktree stubs swapped and restored. No `git commit`/`git push` run anywhere.
Final pass: `hookcases: 47 as expected, 0 unexpected of 47` (commit-msg 31, pre-commit 4, pre-push 12), rc and line verbatim below.
Re-run: `PY docs/evidence/gen9/tool_overview_9.2.1/hookcases_9.2.1.py <scratch clone> [case prefixes]`; deny rules:
`PY docs/evidence/gen9/tool_overview_9.2.1/denymatch_9.2.1.py <repo root>` (T9 and T9.1 reuse them after a hook fix).
Private values (the address, folder names) were planted from local_paths.json and never printed.

## githooks/commit-msg (155 lines; not LISTED; release-listed export/release_list.txt:7)
Stops: a LISTED (tools/verifier_lock.py LISTED + config/verifier.sha256) or release-list change landing outside a
`review: yes` task; a private value in a commit message; a run without a working Python.
Matches today: yes. Calls tools/audit_public.py, verifier_lock.py, plan_edit.py, recut_proof.py, reads
HEAD:export/release_list.txt; all exist. Live repo `core.hooksPath` = githooks. Plan Interfaces line map
(":42-83") is stale after T4.1: the task-prefix check is now :139-141, plan lookup :144-146, rc-3 branch :149-153,
unreadable :155; removal-only block :69-137.
Spans: commit-msg:17-18 (public exit), :19-26 (Python), :27-40 (message audit, S3), :42-51 (LOCK, STAGED, REL),
:53-67 (hit loop), :69-137 (removal-only), :139-155 (task, plan, review, recut proof).
Branch cases (msg in .git/COMMIT_EDITMSG; `T6`/`T6.c7` not review, `T9.1` review: yes in the copied plan):
- :18 public tree. good: config/PUBLIC_TREE planted, .claude/pa.json moved aside, tools/gate.py staged,
  `router:` -> rc 0. Plant: marker with pa.json present -> rc 1, no-task-prefix line (checked as private).
- :26 no Python. Plant: PY=C:/nonexistent, pa.json python bad, PATH = git + sh dirs only -> rc 1
  `commit-msg: no Python runs (env PY '...', .claude/pa.json python '...', python on PATH); set env PY; commit blocked`.
- :34 message audit. Plant: `router: box at <address>` -> rc 1 `commit-msg: audit_public.py --paths on the message
  exit 1 (1 hits, 2 refusal); commit blocked`. good: `router: nothing locked staged`, nothing staged -> rc 0.
- :38 S3. Plant: clone local_paths.json xbox_ip null -> rc 1 `commit-msg: audit of the message left a value class
  not checked; set it in config/local_paths.json; commit blocked`.
- :43 Plant: verifier_lock.py stub raising -> rc 1 `commit-msg: cannot read verifier_lock.LISTED; commit blocked`.
  Runs on every commit, nothing staged included.
- :45 Plant: stub FP.as_posix() '' and LISTED () -> rc 1 `commit-msg: verifier_lock.LISTED read empty; commit
  blocked`. Unreachable with the real module (FP always prints).
- :46 Plant: GIT_INDEX_FILE = a garbage file -> rc 1 `commit-msg: cannot list the staged files; commit blocked`.
- :49 Plant: HEAD's export/release_list.txt blob a truncated-zlib loose object (`cat-file -e` 0, read 128) ->
  rc 1 `commit-msg: cannot read export/release_list.txt at HEAD; commit blocked`.
- :48 R1508 gap shown: HEAD's release_list.txt entry names a missing object (`mktree --missing`); tools/progress.py
  (release-listed, not LISTED) staged under `T6.c7:` -> rc 0, no output: read as an absent list, admitted. Same
  stage on the intact HEAD -> rc 1 (next item). Current behaviour recorded; T9.1 fixes it (R1508).
- :66 good: docs/ops/INDEX.md staged, `router: docs only` -> rc 0.
- :141 Plant: tools/gate.py staged, `router: edit gate` -> rc 1 `commit-msg: lock/release-list change
  ( tools/gate.py ) under a message with no task prefix: 'router: edit gate'; it belongs to a review: yes task;
  commit blocked`. Same with `partner:` -> rc 1, same line.
- :145 Plant: `T999: edit gate` -> rc 1 `commit-msg: lock/release-list change ( tools/gate.py ): plan lookup of
  T999 failed; commit blocked`.
- :148 good: `T9.1.c1: edit gate` -> rc 0; `T9.1: edit progress` (release-listed) -> rc 0.
- :150 Plant: tools/progress.py staged, `T6.c7:` -> rc 1 `commit-msg: release-list change ( tools/progress.py ) in
  T6, which is not review: yes; export/release_list.txt paths change only under a review: yes task; commit blocked`.
- :151 good (wiring only): config/delink_cut.sha256 staged, tools/recut_proof.py stubbed to exit 0 -> rc 0. A real
  clean proof was not built (needs a re-cut and gate run); recut_proof.py's own `--control` covers it.
- :153 Plant: same stage, real recut_proof.py -> rc 1 `commit-msg: lock-list change ( config/delink_cut.sha256 )
  in T6, which is not review: yes, and no clean re-cut proof admits it: refused: config/recut_proof.json not
  staged ; commit blocked`. tools/gate.py under `T6.c7:` -> rc 1, same line with `other lock-list files staged`.
- :155 Plant: plan_edit.py stub printing `{"id": "T6", "review": null}` -> rc 1 `commit-msg: lock/release-list
  change ( tools/gate.py ): plan answer for T6 unreadable (rc 4); commit blocked`.
Removal-only admission (T4.1.c1, :69-137; REMOVAL_OK :77; FP proof :118-131):
- :134 good: first non-`#` line of config/provenance_accepted.txt dropped, staged verifier.sha256 = HEAD's with that
  line's hash = sha256(staged blob), `router: drop one accept line` -> rc 0 `commit-msg: removal-only, admitted under
  any message: config/provenance_accepted.txt`. Two lists (+ audit_private_accepted.txt) -> rc 0, both named.
- rc 3 fall-through, each -> rc 1 with the :141 no-task-prefix line: removal plus an added line; a pure addition;
  removal with the lock not rebound (FP not staged); removal from config/pin_accepted.txt (not REMOVAL_OK);
  removal from tools/gate.py; removal whose staged blob is CRLF (hash matches, refused at :115).
- :135 Plant: staged provenance_accepted.txt = a truncated-zlib object -> rc 1 `commit-msg: removal-only check of
  ( config/provenance_accepted.txt ) failed (rc 1): git diff rc 128: error: header for <sha> too long, exceeds 32
  bytes fatal: unable to read <sha>; commit blocked`.
- Not repeated here: deleted list, mode change, foreign or wrong lock line: guard-ctl `commitmsg-removal-only`
  (10 cases; T4.1 summary Review 1); V9.2.1-S4 `guard-ctl: 32 ok of 32`.
Friction Gen 8-9: R9.2-005 (d) found no commit-msg refusal in 8.1-9.1 `harness:` lines; 9.1 T6:22 routed its
locked shrink to a review task T12 (the intended path, a plan edit each time). T4.1 Review 3: a red gate after a
removal-only landing needs a revert that re-adds lines, which this hook refuses outside review: yes, so the task
returns `question` (by design; T9.1 weighs an exact-revert admission). R1508 probe gap above. guard-ctl, its
control harness, writes to the closed phase's folder: tools/public_walk.py:73 `PHASE = "9.1"`, so
`.run/9.1/public_walk/` is recreated (validation/gen9.md:95; present now).

## githooks/pre-commit (38 lines; LISTED)
Stops: a staged blob holding a private value or game-derived content (audit_public --staged); an S3 class off.
Matches today: yes (tools/audit_public.py; commit_task.sh's commits run it). Spans: pre-commit:9-19, :20-38.
- good: docs/ops/INDEX.md + one line staged -> rc 0 `audit_public: OK (0 hits)`.
- :29 Plant: new docs/planted.md holding the address -> rc 1 `pre-commit: audit_public.py --staged exit 1 (1 hits,
  2 refusal); commit blocked`.
- :17 Plant: no Python (as commit-msg) -> rc 1 `pre-commit: no Python runs (...); set env PY; commit blocked`.
- :34 Plant: xbox_ip null -> rc 1 `pre-commit: audit_public.py --staged left a value class not checked in a
  private tree; set it in config/local_paths.json; commit blocked`.
Friction Gen 8-9: none in R9.2-005 (d). Cost: one audit per commit (gate's audit layer 30.51 s at V9.2.1-S2; the
hook's own time not measured).

## githooks/pre-push (94 lines; LISTED)
Stops: a push to any URL but `vv.privateRemote` from a private tree; pushed blobs with a private value; a pushed src
commit that drops a `// !FAKE:` marker with no code change (fake-diff). Matches today: yes; live repo has
vv.privateRemote set. Spans: pre-push:16-25 (remote), :26-40 (Python, S3), :43-64 (per ref, audit), :65-88
(fake-diff), :90-94. Argv `origin <url>`; stdin `<lref> <lsha> <rref> <rsha>`; commits made by `commit-tree`.
- :22 Plant: key unset -> rc 1 `pre-push: private tree: the remote is not the URL set in git config vv.privateRemote
  (unset, empty or another URL); push blocked`; key set, argv another URL -> rc 1, same line.
- :45 good: lsha zeros -> rc 0 `pre-push: refs/heads/old deletion, nothing to audit`.
- :52 good: HEAD + clean docs file, rsha HEAD -> rc 0 `audit_public: OK (0 hits)`. Plant: file with the address ->
  rc 1 `pre-push: audit_public.py --range for refs/heads/master -> refs/heads/master exit 1 (1 hits, 2 refusal)`
  then `pre-push: push blocked`.
- :47 good: orphan one-file commit, rsha zeros -> rc 0. :48-51 good: rsha `abab...` absent -> rc 0 `pre-push:
  remote sha abab... not in this clone; auditing the whole history of <lsha>`.
- :81-88 Plant: Activator.cpp:149's `// !FAKE:` line removed -> rc 1 `FAIL fake-diff
  src/Apps/Vince/core/Activator.cpp:149: removed `// !FAKE:` with no changed code line in its function (...)` /
  `pre-push: fake-diff for refs/heads/master -> refs/heads/master exit 1 (1 FAIL, else refused)` / `push blocked`.
  good: same file + one trailing newline -> rc 0.
- :33 no Python -> rc 1 `pre-push: no Python runs (...); push blocked`. :61 xbox_ip null -> rc 1 `pre-push:
  audit_public.py --range for ... left a value class not checked in a private tree; set it in
  config/local_paths.json`.
- Public tree (marker, no pa.json): no key needed: argv `any-url`, deletion line -> rc 0.
Friction Gen 8-9: none in R9.2-005 (d) (pushes are the developer's).

## .claude/settings.json PreToolUse -> tools/peer_guard_shim.py (settings.json:72-86)
Stops: any file tool at or in a peer root, writes in the reference/game and public folders, shell commands naming
them, `git ... push` in any form, SendMessage from a non-partner, shell writes of guard files (ask)
(docs/ops/INDEX.md:70-117). Matches today: yes: `PY tools/peer_canary.py --cases` rc 0 `peer_canary: 788 passed, 0
failed of 788` (500 refuse, 193 allow, 77 ask cases in tests/peer_guard/cases.jsonl; e.g. refuse
`ROOT-PC-bash-drive` `ls {P}/sub/a.txt`, allow `REF-GAME-read-raw`, ask `echo x > tools/peer_guard.py`), `lkg:
refreshed 4b30791eb344`, 84 ms mean per allowed Read. `--controls` rc 0 `controls: 5 failed as expected of 5;
baseline ok` (a-deny, b-matcher, c-launcher, d-no-pt, e-guard-deny). Live probe (Session checks,
docs/ops/INDEX.md:12-17): Write `peer-probe/Probe Guard Only/live.txt` refused `peer_guard: Write inside another
project's folder is refused (PROBE-GUARD; ...)`; every other tool call of this run passed through it (good case).
Spans: settings.json:72-86; tools/peer_guard_shim.py (3,336 chars, whole); tools/peer_guard.py by outline;
docs/ops/INDEX.md:70-155.
Friction Gen 8-9 (R9.2-005 d): 8.1 T8 `sed -n` over tools/*.py and 8.3 T12 grep of tools/run.sh, 9.1 T10
`cat tools/run.sh` refused as tool-source reads, and the >20k whole-read denials (8.1 T15, 9.1 T4, T14): those
come from Project Architect hooks, not this file (it holds one PreToolUse hook). R1403: under heavy CPU, command
hooks time out (`onFailure: block` turns that into a refusal).

## permissions.deny: 46 rules (settings.json:23-70) + 10 local (.claude/settings.local.json, labels only)
Method: a scratch matcher applied each pattern to a planted input and a near-miss good input, with the semantics
of R9.2.1-014: `//x` absolute (`//j/..` = J:/..); `/x` = the project root of a session started there; `*` one
segment, `**` any depth; Bash `P:*` a command prefix after splitting on `&& || ; | &` and newline and dropping
leading `VAR=v`. No tool call was attempted on a denied path. Result: 56 of 56 as expected (46 + 10). Today's
paths: peer_canary's `deny-rules` and `guard-deny` checks (green above) compare these rules with the guard's
resolved labels + PROBE-DENY, so the rules match today's peer map; folder existence not probed (a shell command
naming a peer root is itself refused). Spans: settings.json:23-70; docs/ops/INDEX.md:43-69, :128-134; R9.2.1-014.
- Bash git verbs (12, :24-35): push, commit, clean, reset --hard, checkout --, restore, plain and `git -C .`.
  Stops: an agent bypassing commit_task.sh or discarding tree work. Plant `cd x && git commit -m x` matched;
  good `bash tools/commit_task.sh T1 "x" a.txt`, `git reset --soft HEAD`, `git checkout master`, `git -C . status`
  pass. `git push:*` does not match `git -C . push` (hence the twins); `git -C <other dir> <verb>` matches neither
  (push alone is caught by peer_guard; the other five verbs stay open, docs/ops/INDEX.md:56-58). Settled
  (T9.1.c3): `:*` equals ` *`, a prefix at a word boundary, so `git commit-tree` is not matched by `git commit:*`.
  Friction: 8.1 T11, auto mode refused a compound command holding `git commit` in a scratch clone; this task
  drove the hooks with plumbing for that reason.
- Other projects (16, :36-51): Read and Edit, bare and `/**`, for ROOT-PC, ROOT-RC, ROOT-PT, ROOT-PF. Plant
  `<root>/sub/planted.txt` matched by `/**`; good `<root>X/planted.txt` passes. Stops: reads and edits of peer
  trees (D132). No Write rule: whether an Edit deny blocks Write is unconfirmed (R9.2.1-014); peer_guard refuses
  Write there (canary). Read deny does not cover Bash `cat`; peer_guard does.
- Published (2, :52-53): Edit only, PUB-ROOT. Same results; Read allowed on purpose (docs/ops/INDEX.md:113).
- peer-probe (4, :54-57): Read/Edit `peer-probe/Probe Deny Only`: the canary's deny-only probe root, exists to
  prove the rules fire; matched as above.
- Guard files (12, :58-69): Edit and Write of .claude/settings.json, tools/peer_guard.py, peer_guard_shim.py, as
  `//j/...` and `/...`. Plant the file itself matched; good `.claude/settings.local.json` passes. The `/` six
  hold only for a session whose primary working directory is the project root (R9.2.1-014; issue #77568 reports
  single-slash absolute intents matching nothing); the `//j/` six cover any session. Shell writes: peer_guard's
  ask. Live proof 6.1 T10 (V6.1-L5).
- Local (10): Edit bare + `/**` for REF-GAME, REF-ISO, REF-PROTO, REF-PROTO-X, OWNED-PC-ISO-X; no Read (allowed by
  design), no Write rule (same open question). The file holds literal parentheses (0 backslashes; the `\(` seen in
  the auto-mode rule list is that list's own escaping); 6.1 T10 V6.1-L2 showed spaces and parentheses holding live.
Flags (no rule is stale by path; peer_canary binds them to today's labels):
- Bare-dir rules (16: 11 here, 5 local): whether `dir` covers its contents is undocumented; each is covered only
  by its `/**` twin.
- `/`-anchored guard rules (6): session-cwd dependent, redundant with their `//j/` twins when the session starts
  in the root.
- Edit-without-Write: 22 Edit rules (other projects 8, Published 2, peer-probe 2, local 10) have no Write twin;
  Write coverage there rests on peer_guard.
- Case: whether matching ignores case on Windows is undocumented; not tested.

## Candidate hooks
1. Staged `i/lf w/crlf` refusal (pre-commit, LISTED: review: yes task). Refuses a commit when a staged path's
   `git ls-files --eol` reads `i/lf w/crlf` or `w/mixed`. Answers: R1470 (CRLF back five times since 8.1),
   R9.1-012 (8.1 1,126 files; 8.3 3; 8.4 6; 8.5 5; writers mostly unnamed), 9.1 T10 (writers named:
   docs/evidence/gen9/eol_writers_9.1.md). Signal exists: in the clone a CRLF working copy of a staged LF file
   reads `i/lf w/crlf` (clone: CRLF docs/planted_crlf.md `git add` rc 0 with git's `CRLF will be replaced by
   LF` warning, then `git ls-files --eol` `i/lf w/crlf attr/text=auto eol=lf`; its LF twin `i/lf w/lf`). Plant: that file staged -> want rc 1; good: LF copy -> rc 0. Friction: the
   index is LF anyway (`* text=auto eol=lf`), so it refuses a commit whose content is already right; it fires
   only for files in that commit, not the untouched CRLF copies eol_fix finds; the developer's GitHub Desktop
   commits hit it if his editor writes CRLF. Recommend weighing a check in tidy/eol_fix over a commit refusal.
2. commit_task.sh committing other staged files (R1087, R1402; 9.2.1 start: V9.2.1-S1, a partner commit carried
   docs/PHASE_HISTORY.md). commit_task.sh:118-129 now commits `--only --pathspec-from-file`; R1402 (2026-12-17)
   says sweeps still happen; not reproduced here (would need a commit). A git hook cannot tell: under `--only`
   git hands hooks a temporary index holding just those paths. Lives in commit_task.sh, a Project Architect file:
   a harness line, not a fix. Plant: stage A, commit_task B -> want commit holds B only, A still staged.
   Friction: none for the developer; agents lose nothing.
3. Partner commits during a close (R1140, R1194: index.lock collisions with the mod's close commit). A hook can't
   see the mod's state unless the close leaves a marker; refusing by marker would live in the mod/commit_task
   (Project Architect): harness line. Plant: marker present + partner commit -> want refused. Friction: the
   developer's own commits during a close blocked too unless the marker is agent-only.
4. Piped run.sh (9.1 T1:29, 9.1 T7:38, 8.1 T6; skill run-sh-no-pipe exists, slips persist; this coder piped it
   twice in this run). A PreToolUse check refusing `tools/run.sh ... |` outside quotes. Lives in settings.json
   (developer applies) or in run.sh's own Project Architect hook (harness line). Plant: `bash tools/run.sh x --
   cmd | tail` -> want refused; good: unpiped, and a quoted `'a|b'` inside cmd -> pass. Friction: low; a false
   refusal on a `|` the parser misreads; one more ~90 ms hooked check if added to peer_guard.
