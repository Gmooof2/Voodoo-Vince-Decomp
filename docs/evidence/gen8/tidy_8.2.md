# Phase 8.2 T1: tidy-up, before and after (2026-12-15)

Before = the tree at the 8.2 approval (e805b62cb). After = this task's last commit. Commands: docs/ops/INDEX.md
"Tidy-up". PY = the project Python.

## The five checks

- `PY tools/cited_ids.py`: before exit 0, dangling 0, 11,164 citations, 1,166 files; after exit 0, dangling 0,
  11,190 citations, 1,157 files. Next cookbook id before C0500, held
  by none; after C0502 (C0500 banked and C0501 a merged entry, both this task).
- `wc -l rules/INDEX.md cookbook/INDEX.md`: before 196 and 392; after 185 and 348. Both under 400.
- `PY tools/eol_fix.py`: before `0 to rewrite`; mid-task `7 to rewrite (mixed 7)`, the seven rule files
  `rules_add.py add --force` rewrote (header CRLF, body LF); CRLF rewritten to LF in those seven; after `0 to rewrite`.
- `ls -d derived/relink/retail-*/link/all=pre_*`: none, before and after.
- `PY tools/card.py check`: before 9,743 of 10,000; after 9,855 (four skill lines in, five figures moved to
  docs/ops/INDEX.md "Card figures").
- `PY tools/verifier_lock.py check`: pass after (no LISTED file touched; no tool a gate control calls changed).

## Rules

- rules/INDEX.md: 196 lines, 190 rows before; 185 lines, 179 rows after, no blank line in the row block.
- Seven ratified merges filed (developer, 8.2 approval, "add (Recommended)" on each card): M38 absorbs M13; M28
  absorbs M14, M39; M33 absorbs M35, M36, M37; M41 absorbs T5; D92 absorbs D100, D142; D89 absorbs D159; D140 absorbs
  D158. The eleven absorbed rules sit superseded in rules/gen8/, one row each. Commits 6008cda29, 7b6353988.
- M44 (index health) was added by the approval itself; its "live document" line by this task (see Cookbook).

## Cookbook

Target: cookbook/INDEX.md at most 365 lines. Result: 393 -> 348 lines, 384 -> 339 rows, 79,465 bytes (87,766 before).

First measure, under 8.1 T3's leave rule as written (cookbook_trim_8.1.md "Leave rule"): 383 live rows, 0 may leave
(`tidy_8.2_leave_set.md`). 8.1 T3 had applied the same rule the same day. Returned as a question with these figures,
rows by the strongest document class keeping them: Gen 6 summaries 52, Gen 7 summaries 53, Gen 8 summaries 18,
docs/ops or docs/matching pages 14, src comments 46, tools 38, config/ 77, rules 7, the live plan 37, card-level 41.

The developer's answer (2026-12-15): "Yes: Gen 6 summaries don't count as live; clarify M44 to say so". rules/M44.md
now defines "live document" (640e2b70d): the card, rules, tools, src, config, docs/ops and docs/matching pages, the
live plan, and task summaries of the current and the previous generation.

Trim under that reading (T1.c6; detail `tidy_8.2_trim.md`, set `tidy_8.2_leave_set_m44.md`):
- 52 rows kept only by Gen 6 summaries; 6 excluded (C0044, C0047, C0304, C0309: a token in a LISTED file; C0035,
  C0139: a token in docs/ops/pa3_issues.md); 46 demoted to cookbook/gen7/, a stub at each id (C0493).
- 16 TECHNIQUE entries folded word for word first: 13 into C0480-C0488, 3 into the new C0501; containment proof
  `tidy_8.2_trim_proof.py`: 0 misses of 16, 1 miss on the planted copy. 30 OTHER entries archived only.
- Bare tokens of the demoted ids gen-qualified in 12 live cookbook entries and docs/ops/validation/gen5-7.md; tokens
  in Gen 6 and older phase files stay bare and resolve through the stub and the gen7 row.
- cited_ids after: exit 0, dangling 0, 11,190 citations, next id C0502 held by none.
- Gate after: `4071 passed, 0 failed of 4071`, exit 0, PASS relink, 59.3 s. Self-test: `controls: 287 failed as
  expected of 287`, exit 0. (Run although no gate input changed, on the coordinator's note.)

cookbook/INDEX.md's C0256 token (the C0020 row title) already read `cookbook/gen4/C0256` (8.1 T3.c3, 1b9955026).

## Skills, session check, readability

- Four project skills through `skill_add.py`: run-sh-no-pipe, pa-guard-rc, commit-precheck, rules-demote-order.
  Proof (run-sh-no-pipe): two coders, same task (a check that prints 60 "ok" lines and exits 3), one brief naming
  the skill and one silent. Both ran run.sh unpiped and reported exit 3. The named-skill coder read the skill, took
  the last lines from the log as it says, and found an error in its text (the `exit=` line is printed first),
  since corrected. The silent coder did not fall into the trap in this one run, so the proof shows the skill is
  reached and followed when a brief names it, not that it prevented a failure.
- Reach: experts and planners see the card's `## Skills` lines; coders have no Skill tool and no card slice with
  that section, so a coder gets a skill only when its brief names the SKILL.md path.
- Session check: `PY tools/pa3_hotfix/status.py` exits 1 on a commit_task.sh without its
  `git commit --only --pathspec-from-file` line or on any `*.yours` file; shown on planted copies (T1.c5) and on a
  planted `.yours` in the real tree (the expert's re-run).
- Readability: `docs/evidence/gen8/readability_by_close.md`, first row 8.1's close.
