All paths are under <repo>\. Result: 6 fix, 7 retire, 5 keep, 0 merge.

## 1. Verdicts
`tool | verdict | change | traps retired | lock | task`

- gate | fix | tools/gate.py:9 docstring: drop the control figure (says 287, AST 295); the count lives only in HOW_WE_WORK.md:69. Drop the gate_golden mentions at :164, :951. Rows docs/ops/tools.md:43 and HOW_WE_WORK.md:39 gain `[--config P] [--warm-audit]`. | none (C0560 goes with gate_controls) | LISTED | T9.1
- gate_controls | fix | Message only. When `lane-recs-shared` or `lane-proc-dead` prints DID NOT FAIL (tools/gate_controls.py:5311-5312) and that run's `pin_rows` is not `pass`, print one more line: "this control asserts a green live pin_rows; pin_rows is red: clear the `FAIL pin-row` lines and re-run; do not edit the control". Expects (:4518, :4676) and rc untouched. Docstring :3 adds tests/control_only.py as an importer. | C0560 | LISTED | T9.1
- gate_golden | retire | Delete tools/gate_golden.py and row tools.md:45; one line in docs/retired/tools_history.md. | none | neither | T7
- control_only | keep | No change. | none | neither | none
- verifier_lock | keep | No change. | none | LISTED | none
- provenance_lint | fix | Messages and help only. (1) tools/provenance_lint.py:1504-1506 (and :1396-1398): "no identifier found ... within the 7 lines after the tag (blank, comment and # lines count)". (2) The `not in default.pdb names` failure (:1509, :1400) names the line the tag bound to. (3) `help=` on all six options; `--casts` says "writes tracked docs/matching/cast_census.md"; an epilog with the exit codes. (4) Same commit, docs/matching/CONVENTIONS.md: a NAME tag binds to the first code line within 7 lines; the guard form from cookbook/C0524.md:8-9. | C0531, C0524; corrects the window line in C0484, C0486 (its "8" is wrong), C0540 | LISTED | T9.1
- annotations | keep | No code change; the C0524 doc line is in provenance_lint's row. | C0524 (shared) | LISTED | none
- eol_fix | fix | (1) tools/eol_fix.py:6, :26, :259, :265: replace "an agent never runs --apply" with R1493's text (agent may when the dry run shows no DIFFERS and no LISTED path, then re-checks to 0; otherwise the developer); tools.md:28 cites the same id. (2) After its writes, `--apply` runs `git add --renormalize` on exactly the paths it wrote and asserts `git diff --cached --name-only` is the same before and after (exit 1, and print the command, if not); HELP :24-25 loses "no index update"; `--control` gains the case. | C0499 | neither | T7
- journal_blank | fix | argparse for `--check`, `--self-test`, `PATH...`: an unknown dash argument is refused rc 2 before any file opens, and `--help` works. SCRATCH (tools/journal_blank.py:17) takes the current phase. Row tools.md:53 gains `PATH...` and `--self-test`. | none | neither | T7
- timing | keep | Row tools.md:129 gains `add`, `--self-test`. No code change; it stays LISTED. | none | LISTED | T7 (doc row only, no locked file)
- astra_review | keep | Row tools.md:18: drop the case count (says 60, astra_review.md:156 says 67), add `run --kind`. The five subcommand help strings wait for the next reviewed edit of the file. | none | release-list | T7 (doc row only, no listed file)
- pa3_hotfix/run.sh | retire | Delete; drop row tools.md:70; replace the recipe steps in tools/pa3_hotfix/README.md:10-22 with one line naming the last commit that held the scripts. | none | neither | T7
- pa3_hotfix/astdiff | retire | Delete; drop row tools.md:71. | none | neither | T7
- pa3_hotfix/equiv | retire | Delete; drop row tools.md:72. | none | neither | T7
- pa3_hotfix/fullpass | retire | Delete; drop row tools.md:73. | none | neither | T7
- pa3_hotfix/manifest_check | retire | Delete; drop row tools.md:74. | none | neither | T7
- pa3_hotfix/manifest_install | retire | Delete; drop row tools.md:75. | none | neither | T7
- pa3_hotfix/status | fix | `git mv` to tools/pa3_update_check.py. Keep `traps()` (:17-35) and `--tree`; drop PROVEN, `--root` and the hotfix half (:44-63); print one ok line when there is no FAIL; exit 0 or 1. Same commit: HOW_WE_WORK.md:73, docs/ops/INDEX.md:13, docs/ops/restore.md:42, tools.md:76. Dated pa3_issues.md entries stay. | none | neither | T7

## 2. Merges across areas
None.
- eol_fix and the proposed pre-commit `i/lf w/crlf` guard (hooks, R1492): no merge. The guard detects; eol_fix proves and repairs. The guard should use eol_fix's candidate rule (HELP :16-18) so the two cannot disagree, and its refusal should name `eol_fix.py`.
- journal_blank and audit_public: no merge. audit_public is LISTED and only detects; journal_blank rewrites.
- timing and pa_guard, status and pa3_update: the other side is Project Architect's (R1326).
- gate and precheck, provenance_lint and annotations: no merge; no trap comes from the overlap.

## 3. Not judged
None.

## 4. Order
1. T7: eol_fix lands before the hooks-area CRLF guard, because the guard's message will point at it and today its help says agents never run `--apply`.
2. T7: the status move and its four doc sites are one commit, so the session check never names a missing path. The six deletions and the README edit are one commit.
3. T7 deletes gate_golden; T9.1's gate.py edit then drops the two comment mentions.
4. T9.1: gate.py, gate_controls.py and provenance_lint.py edits, then one `verifier_lock.py write`, then gate and self-test (HOW_WE_WORK.md:77). The CONVENTIONS.md lines go in the provenance_lint commit.
5. journal_blank's scratch change waits for public_walk's phase fix (public_route verdict), so there is no seventh copy of the lookup; its argparse change has no dependency.
6. A trap entry retires only after its fix's control or self-test shows the new behaviour.

## Reasoning that decides
- **C0560:** both controls run `_core` on the live config and their expects require `pin_rows == "pass"`. That assertion shows a dead or shared lane leaves the other layers intact, so removing it weakens the control. 8.5 T21 only made the pins green; the coupling is still there.
- **C0499:** run, don't print. The cookbook's form is whole-tree `git add --renormalize .`, typed by hand, which can stage unrelated files; with the R1402 sweep risk, a path-limited run inside the tool with a nothing-staged assert is safer.
- **timing:** T6's observation is wrong. gate.py:310 imports timing, and `verifier_lock.write` refuses any closure module not LISTED (tools/verifier_lock.py:159-180), so moving `free_mb` would not unlock it.
- **gate_golden:** no tool, hook or recipe names it, and its last run was gen5. The LISTED recipe's evidence is a review task, a re-cut proof, gate and self-test. It is not a gate layer, so retiring weakens no check.
- **status:** `traps()` is the only guard that commit_task.sh still commits `--only --pathspec-from-file`. Today an unreadable ~/.claude/pa3 returns 2 (:53-55) before the traps run (:64); dropping the hotfix half fixes that.
- **journal_blank:** it is live (recipe at docs/ops/INDEX.md:198-199, journals written to 2026-12-17, peer protocol v5). A mistyped `--check` after a path rewrites that file (:30-43).
- **`--help` theme:** in this area the fuller help goes only into a locked file already open for a trap (provenance_lint).

## Rejected
- **eol_fix refusing `--apply` outside the safe case, with an override flag:** `apply()` never writes a DIFFERS file (:154-158), and a PROVEN LISTED file is rewritten to its own index blob. The refusal adds an option and protects no content.
- **C0560 by running the controls with pins off, or on fixture pin tables:** the first weakens the control; the second is a new fixture plus a pin_rows change in two locked files.
- **Widening the NAME window:** it loosens a check.
- **Help strings in annotations, timing, astra_review now:** locked or release-listed files with no trap behind the edit.
- **Leaving status.py in the retired folder:** a live session check beside a README that says RETIRED.

## Would change my mind
- gate_golden: T9.1's reviewer wants byte evidence for the locked message edits. Then keep it, add `record` before and `check` after to gate_review.md, and run its `--self-test` first.
- eol_fix: the control cannot reproduce or clear the stale rows with the path-limited form. Then print the follow-up instead.
- journal_blank: audit_public's pre-commit run already refuses `game_dir` and `ghidra_project_dir` values in journal files. Then `--check` duplicates the hook and only the rewrite is unique.

## Facts and sources
- C0560 mechanism: retriever-code (gate_controls.py:4488-4519, :4671-4678, :5302-5312; gate.py:905-916). T21 left the coupling: retriever-digest (phase-8.5 T21.md:4-10).
- C0499: stale stat rows; `git update-index --refresh` does not clear them; `git add --renormalize .` did and staged only .gitattributes: retriever-digest (cookbook/C0499.md:4-15, phase-8.1 T11.md:11-17).
- NAME window is 7 lines (provenance_lint.py:318-328), messages at :1504-1506 and :1263-1264, no `help=` at :1918-1924: retriever-code.
- None of tools.md, HOW_WE_WORK.md, INDEX.md, CONVENTIONS.md, restore.md is release-listed (11 exact paths, export/release_list.txt:5-15); the hook's review rule is at githooks/commit-msg:42-62, :140-151: retriever-code.
- R1293 text, "amended, now R1493" (rules/INDEX.md:216); `apply()` has no LISTED check: retriever-code.
- gate_golden, journal_blank and hotfix liveness: retriever-code (gen5.md:904; INDEX.md:198-199; README.md:3).
- Read directly: eol_fix.py:1-36, :141-167, :256-284; verifier_lock.py:28-64, :136-185; gate.py:286-322; pa3_hotfix/status.py:1-71; journal_blank.py:1-45.

## Thin evidence
- Why the rows go stale (git trusting a changed cached size) is my inference, and the log's proof used the whole-tree form. The new `--control` case settles it.
- R1489 was not found in rules/; only R1293/R1493 was. Confirm the id tools.md:28 should cite.
- C0524: no guard-specific check or message was found in annotations.py; the passing form comes from the cookbook entry only.
- `lane-recs-shared` runs `_core` inside its own expect (:4513-4519), so where the note reads `pin_rows` from is the coder's call.
- tools.md:507 says the export publishes the hotfix README. Whether it leaves the export is the public_route brief's question.
- Whether a hook should call `traps()` is the hooks brief's question; pre-commit is LISTED and ships publicly (verifier_lock.py:41).
