Root for all paths: <repo>\

SUMMARY. Drop nothing. Fix two (commit-msg release-list probe; guard hook timeout). Add one (piped run.sh refusal, inside peer_guard). Reject three candidates as project hooks: two go to pa3_issues, CRLF goes to tidy. Two probes may add deny rules.

## 1. Hooks and deny groups
`item | verdict | change | who | friction`

- `githooks/commit-msg | fix |`
  - (a) :47-51: after the HEAD test, `ENT=$(git ls-tree HEAD -- export/release_list.txt) || refuse "cannot list export/release_list.txt at HEAD"`.
    - Empty ENT = absent = empty list (today's behaviour kept).
    - Non-empty ENT: `git show` must succeed (:49 unchanged), and the filtered list must be non-empty, else refuse "export/release_list.txt at HEAD read empty". The list names itself (release_list.txt:7), so empty is never legitimate; same rule as :45.
    - Controls: missing-object entry -> rc 1 (today rc 0); list absent at HEAD -> rc 0; comments-only list -> rc 1.
  - (b) Exact-revert admission: do not add.
    - Hypothetical: found by reasoning (phase-ends/current/tasks/T4.1.md:55), no occurrence on record.
    - The task's own gate run catches a wrong removal before landing.
    - A safe admission must tell a reviewed removal from an unreviewed one, which needs a plan lookup of an old task.
    - Cost today: one `question` plus a plan edit.
    - Revisit at the first real occurrence. Minimum form then: hits within REMOVAL_OK + lock; staged blobs byte-equal to the parent of the newest commit touching them; that commit re-proved removal-only and not from a review: yes task; lookup failure refuses.
  - (c) Docs only: plan Interfaces line map -> hooks.md:18-21 values; hooks.md:13 says release_list.txt:7, the entry is :8.
  - `| T9.1; plan line via plan_edit | none on a healthy repo`
- `githooks/pre-commit | keep | none; time it once on a 3-file stage (never measured) | T9.1, measure only | one audit per commit`
- `githooks/pre-push | keep | none | - | developer only`
- `PreToolUse -> tools/peer_guard_shim.py | fix | .claude/settings.json:80 "timeout": 10 -> 60. onFailure stays block, so nothing weakens: a slow guard passes late instead of refusing. First check peer_canary's launcher control does not pin 10. Plus candidate 4. | developer | fewer false refusals under load; a truly hung guard holds a call 60 s, not 10`
- `deny: Bash git verbs (12) | keep | no rule change now; probes P1 and P2 may add rules. Correct denymatch_9.2.1.py and hooks.md:141: ":*" equals " *" with a word boundary, so git commit-tree is not matched. Keep git -C <other dir> open: scratch clones use it. | T9.1 (script, docs); developer if a probe adds rules | none`
  - Treat this group as a tripwire for the plain habit. Wrappers pass it: `bash tools/run.sh x -- git commit` is not matched and is auto-allowed by settings.json:19. No bypass or lost work is on record.
- `deny: other projects (16) | keep | none; no Write twins. Edit rules govern Write and NotebookEdit, a Write(path) rule matches nothing, and peer_canary.py:220 compares for equality so twins would fail it. | - | none`
- `deny: Published (2) | keep | none, same reason | - | none`
- `deny: peer-probe (4) | keep | add probe P3 to the Session checks (docs/ops/INDEX.md:12-17) | T9 | none`
- `deny: guard files (12) | keep | none. The 6 Write(...) rules are no-ops per the docs; keep them (peer_canary.py:224 expects them, dropping gains nothing). The 6 "/" rules anchor at the session's primary working directory; keep as twins of //j/. | - | none`
- `deny: local (10) | keep | none | - | none`
- Flags:
  - 16 bare-folder rules: keep; they cost nothing and may cover folder-level Glob/Grep (docs unconfirmed).
  - 6 "/" rules: keep.
  - 22 Edit-without-Write: closed by the docs; P3 confirms on this build.
  - Case: not judged.

## 2. Candidates

1. **CRLF commit refusal: not.**
   - Recorded cost is eol_fix dry-run churn plus one 386-line normalising commit; no red gate or refused commit is traced to it.
   - The index is LF (.gitattributes:1), so it would refuse right content.
   - pre-commit is LISTED (a review stop); the developer's own commits would hit it; it misses never-staged copies.
   - The one harmful case, a CRLF copy of a LISTED (-text) file, is already stopped: sha mismatch at the gate (verifier_lock.py:153-154), write() refuses CRLF (:181-183), commit-msg:115.
   - Instead (tools, not hooks): N1 tidy_check fails on eol_fix dry run > 0; tidy applies the PROVEN case if R1483 stands; named writers get newline="\n" (README.md:37).
   - Changes my mind: a red gate, wrong figure or refused commit traced to a CRLF working copy. Then a post-commit normaliser for that commit's PROVEN paths, still not a refusal.

2. **commit_task.sh sweep: not as a project hook.**
   - Where: tools/commit_task.sh (Project Architect).
   - Mechanism (retriever): the commit is always `--only` (:129), but AUTO areas are staged wholesale (:103-105) and every staged path in them is committed (:120-121).
   - Every sweep on record is an AUTO-area file: research/.next, INDEX.md, R8.4-006.md; TOPICS.md; RECAP.md and the inbox archive.
   - So the pa3_issues candidate "refuse when the index holds unnamed paths" aims at the wrong mechanism.
   - A commit-msg check on foreign task ids would block the innocent caller and miss research files.
   - pa3_issues line: AUTO adds only the caller's own task files; other AUTO paths only when named.
   - Known-bad (scratch clone): edit another task's log, run `commit_task.sh T-B "x" B`; want the commit to hold B only, the other log still modified.
   - Known-good: the caller's own log plus B, both committed.
   - Friction: none.
   - Who: T9 reproduces in a scratch clone, then corrects the 2026-12-18 entry (docs/ops/pa3_issues.md:29-38).

3. **Partner commits during a close: not as a project hook.**
   - Where: commit_task.sh / the mod (Project Architect).
   - git takes index.lock before any hook runs, so a hook can neither wait nor absorb; the mod's state is invisible to project files.
   - Recorded cost: one close failed and was retried; the partner commit swept RECAP.md and the inbox archive (candidate 2's root cause).
   - pa3_issues line: commit_task.sh waits and retries on index.lock (bounded, about 30 s). Add a close marker only if collisions persist after that and fix 2. Checked in commit_task.sh, it never touches the developer's GitHub Desktop commits.
   - Known-bad: hold .git/index.lock 5 s, run commit_task.sh; want it to land after the wait.
   - Known-good: no lock, no delay.
   - Friction: none.

4. **Piped run.sh: add.**
   - Where: tools/peer_guard.py. Same process, no added latency; a second hook adds a Python start per shell call, the cost R1403 shows.
   - Refuses (not ask), for Bash and PowerShell: a pipeline stage whose command is tools/run.sh or tools/run.ps1 (direct, or as `bash|sh|pwsh <path>`) followed by `|` or `|&` outside quotes.
   - Message: `peer_guard: tools/run.sh is piped (RUN-PIPE): the pipe replaces its exit code and can cut the exit=<n> line, so a failed run reads green. Run it unpiped; use --tail N or --grep PAT, or grep the log it names. To pipe inside the wrapped command: -- bash -c '<a | b>'.`
   - Known-bad: `bash tools/run.sh x -- cmd | tail`; `bash tools/run.sh x -- cmd 2>&1 | grep FAIL`.
   - Known-good: unpiped; `-- bash -c 'a | b'`; `bash tools/run.sh x -- cmd || echo failed`; `grep -n exit tools/run.sh | head` (run.sh is an argument there).
   - Limit: `$(...)` and subshell groups are best effort.
   - Friction: one refusal instead of today's rerun (9 or more recorded slips, each rerun); a false refusal only on a misparsed `|`.
   - Who: a T9 coder writes the patch as a proposal file plus tests/peer_guard/cases.jsonl lines; the developer applies; `peer_canary --cases` and `--controls` green after.
   - Fallback if the developer wants the guard untouched: a separate `Bash|PowerShell` hook entry with onFailure continue.

## 3. Not judged
- **P1 PowerShell.** Docs (snippet level) say Bash(...) deny rules do not govern the PowerShell tool. Sessions here have it and no PowerShell(...) deny exists. Probe: PowerShell tool, `git clean -n`. If it runs, add the 12 verbs as PowerShell(...) twins (developer).
- **P2 sequencer verbs.** Do `git revert --no-edit`, `cherry-pick`, `rebase` run pre-commit and commit-msg? My recollection of git is that they do not; unverified here. hookcases ran the hooks directly, so invocation is proven only for commit_task.sh commits. Test in a scratch clone with a LISTED file. If skipped, add revert, cherry-pick, rebase, merge, am to the deny group, plain and `-C .`.
- **P3 Edit covers Write on this build.** Write `peer-probe/Probe Deny Only/probe.txt`; want a permission-layer refusal.
- **Case.** Read the deny-only probe root with altered case; refused?
- **R1403 identity.** The refusal reads "[command hook 2]: timed out; blocking because onFailure is "block"" and names no script. settings.json:75-81 is the only repo hook with SendMessage and onFailure block. Does any plugin or user-level hook also set onFailure block? If so, the timeout change goes to pa3_issues too. The job that loaded the CPU is unknown.
- **V9.2.1-S1.** docs/PHASE_HISTORY.md is not an AUTO area; was it named explicitly? (`git show --stat` of that commit.)
- **eol_fix.py:6, :26** say agents never run --apply (R1293); eol_writers_9.1.md:51 says R1483 allows the safe case. Which is current?
- **Skill shell commands** fire PreSkillShellCommand, not PreToolUse (docs snippet). Does any .claude/skills/*/SKILL.md hold one?
- **LSP and Artifact tools.** Do they take local paths? The tools table was not read whole.
- **run.sh self-detection.** Under the Bash tool, does `[ -p /dev/stdout ]` differ unpiped versus piped?
- **Hook-bypassed landings.** Nothing outside commit-msg pins commit-msg or the release list (not in check_env, gate or verifier_lock). No incident; design question for T9.1.

## Facts relied on
- **Read by me:** githooks/commit-msg, pre-commit, pre-push (whole); .claude/settings.json:18-92; tools/peer_guard_shim.py; export/release_list.txt:1-15; hooks.md; README.md:1-39.
- **retriever-code:** commit_task.sh :98, :103-105, :120-121, :129, no index.lock handling; run.sh has no pipe detection, `exit=` is line 1; the only repo hook is settings.json:72-86; check_env.py:143-150 checks core.hooksPath as a gate layer (gate.py:617-618); peer_canary.py:220, :224 equality; eol_fix skips -text files; verifier_lock.py:87, :153-154, :181-183.
- **retriever-digest:** CRLF harm is churn only (R9.1-012:14-20; eol_writers_9.1.md); R1403 text (.claude-state/journal/2026-12-17.md:587, :1047-1048); R1194 cost; sweep cases (2026-12-17.md:1045, :6901); pipe slips with no harm recorded; exact-revert hypothetical; pa3_issues entries :29-38, :67, :83, :273.
- **retriever-web (fetched 2026-12-18):** Edit governs Write/NotebookEdit and Write(path) matches nothing (code.claude.com/docs/en/agent-sdk/permissions); "/" anchors at the session's primary working directory (…/settings); ":*" word boundary (…/permissions); onFailure continue|block, default command timeout 600 s (…/hooks); issue #77568 closed not planned.
- **Thin:** the web permissions and tools pages were read as snippets, not whole; bare-folder coverage and the PowerShell claim are snippet level; P2 rests on my memory of git.

Files:
- <repo>\githooks\commit-msg
- <repo>\.claude\settings.json
- <repo>\tools\peer_guard.py
- <repo>\tools\commit_task.sh
- <repo>\docs\ops\pa3_issues.md
- <repo>\docs\evidence\gen9\tool_overview_9.2.1\hooks.md
- <repo>\docs\evidence\gen9\tool_overview_9.2.1\denymatch_9.2.1.py
