Paths are under <repo>\. "est." marks an estimate; everything else was read or returned by a retriever.

## 1. Tools (tool | verdict | change | traps retired | lock | task)

- progress | keep | No code change. docs/ops/tools.md:106 row: a default run writes docs/progress.md and docs/function_map.{md,svg} (progress.py:507-509); add `--last` and `--self-test` (neither writes a doc). | none | release-list | T7 (doc row only; tools.md is in neither list, progress.py untouched)
- function_map | keep | No code change: its refusals already name the remedy (progress.py:150 `absent (run PY tools/gate.py)`; :447-464 all end `re-run PY tools/gate.py`). Prove with one known-bad run, `--check --last <absent path>`: rc 2, stderr holds `run PY tools/gate.py`; then cut C0563 down to its inclone line. | C0563 (function_map half) | neither | T7
- cited_ids | fix | When the scan set holds untracked files, print `untracked, not scanned: N`, up to 5 names, `(git add -N to include)`. rc and the `dangling ids:` line unchanged. One `--control` case: a planted untracked file with a dangling id. | C0497 (its cited_ids line) | neither | T7
- readability_census | fix | `--label` without `--out` refuses (exit 2) and names both forms: `--out .run/<phase>/<file>` (by-close census, docs/evidence/gen8/readability_by_close.md:4) or `--out docs/evidence/readability.md`. `--out` without `--label` refuses too (silently ignored today, :1168). Drop the DOC default (:1129). Help: whole docstring as description (name_scan.py:674 form) and help text on `--label`, `--out`, `--self-test`; the doc header (:819-821) and tools.md:112 name the explicit form. Self-test gains the refusal case (tracked doc sha unchanged). | C0558 (its readability_census part) | neither | T7
- xdk_report | keep | None. Sole producer of derived/xdk/, help and docs agree, no trap; the 300-line main is not a defect. | none | neither | none
- plan_draft/md2html | keep while pa3_issues 3.32.9 and 3.32.12 are open (both open, docs/ops/pa3_issues.md:136, :156); retire when both close | Usage guard: wrong argument count or an argument starting with `-` prints the usage line, exit 2 (today `--help` ends in IndexError, :5). | none | neither | T7
- plan_draft/plan_squares | keep | The only check of the dialog budget (plan_edit's lint has just the per-line 4000 warning, tools/plan_edit.py:1009-1013). Same usage guard. In plan_squares.py:1 and pa3_issues.md:133, cite `planview.ts dialogFault` and the plan_edit lint by name, no line ranges (the two ranges disagree; those files are Project Architect's and move on update). | none | neither | T7
- plan_draft/plan_fields | retire | No use after 5.4; imports PA3's parse_task_line. Move to docs/retired/ (unit_header precedent, docs/retired/tools_history.md:53), update tools_history.md:81, drop tools.md:94. | none | neither | T7
- plan_draft/plan_split | retire | Not run since 5.4 (8.1 only cited its LINE_CAP). It writes `done-when (cont.):` labels; the live plan has 0, and plan_edit takes continuation by indent (plan_edit.py:232-233). Same move, drop tools.md:96, reword pa3_issues.md:60's cite of :15. | none | neither | T7
- plan_draft/plan_samewords | retire | Only proves plan_split's output; goes with it. Same move, drop tools.md:95. | none | neither | T7

No merge: progress, function_map and readability_census already share one code path by import.

## 2. New tools

**N1 tidy_check: BUILD, as one row-table runner, `tools/screen.py <group>...`.**
- Must:
  - Each row is a name, argv, a pass rule (rc, plus the exact bare line where the tool has one) and its groups.
  - `tidy`: staged set empty; cited_ids (`dangling ids: 0`); rules/ and cookbook/INDEX.md under the demote line (one constant); `card.py check` (rc only); eol_fix dry run (`0 to rewrite`); no `link/all=pre_*`; no `.run/<phase>/` except the current one (phase from build.phase_id(), not a seventh copy of the lookup); `run_cleanup.py --cites` as an info row (it always exits 0, so its line is printed verbatim and never judged).
  - `gates`: gate and self-test, rc 0 plus the bare line (D26, D123).
  - `session`: pa3_hotfix/status, backup_check (rc 2 counts as red), peer_canary, plus a fixed line saying the live peer_guard probe stays Claude's (docs/ops/INDEX.md:19).
  - Every row runs and prints one line: name, rc, the tool's own bare line verbatim, seconds. A red row adds its log path and last 10 lines. `PROGRESS: k/n` is flushed per row. Logs go to `.run/<phase>/screen/`. Exit 0 green, 1 any red, 2 refusal.
  - Wrong rc, a missing line (`NO MATCH`) and a command that cannot run (`CANNOT RUN`) are all red. No row is ever skipped (HOW_WE_WORK.md:62-63).
- Must not: fix, apply, demote, delete, regenerate, commit or `git add`; write a tracked file; parse card.py's or run_cleanup.py's text (Project Architect's: rc only, text passed through, so an update shows as red, never a silent pass); call run.sh or pa_guard from inside.
- Control (`--control`, line `controls: N failed as expected of N`):
  1. Stub rows in scratch: right rc and line is green; rc 1, line absent, wrong count with rc 0, and a missing command are each red, and the run exits 1.
  2. Each native check against a planted scratch root (a staged file, an INDEX one line over, a `pre_x` dir, a second `.run/<phase>/`): each red; a clean root green.
  3. `git status --porcelain` identical before and after a real `tidy` run.
- Replaces: the mechanical half of each opening tidy-up task (the docs/ops/INDEX.md:299-306 list, the start figures, their hand-typed V-lines). The task stays, shrunk to "run the screen, act on the red rows". No tidy from 8.1 to 9.2.1 started all green (eol_fix red in five, closed `.run` folders in four, cookbook over the line in two), so "green phase, no tidy task" will be rare.
- Saving: T1 mean $7.13 over six phases (R9.2.1-015). I believe $2-4 a phase (est.): the 9.1 and 9.2.1 records are mostly mechanical, 8.2-8.4 mostly judgement, judged from record lines, not cost. With three or four phases left in Gen 9 that is $6-16 against one coder task of unmeasured cost, so about break-even on dollars. The reason to build is correctness: closes lost the rc or exit line to a pipe in three recorded cases (docs/ops/validation/gen9.md:82; phase-8.5 T15.md:12; a T12.md:18), and the runner makes the D26 match code, not eyesight.

**N2 close_run: NOT as proposed. Build only its check half, as the `close` group of the same runner.**
- Why not: the regen list and order differed at each of 8.4, 8.5 and 9.1 (8.4 ran candidates, pool_buckets and the censuses with no progress or function_map; 9.1 ran progress, function_map, cut and walk with no candidates or pool_buckets). "The six docs/matching reports" is defined nowhere; at least nine tools write into docs/matching. progress and function_map are already run and committed by tools/match_finish_batch.py:437-447. A runner would freeze one phase's list.
- Scope: `close` = the session rows, the gates rows, cited_ids, and `function_map.py --check` after the gate (a stale map otherwise shows only when the cut refuses, public_walk.py:466-470; precedent gen8.md:191). No regen, cut, walk, land, push or commit (R1140, R1194), and nothing of phaseend_index's.
- Control: the runner's; a group is only rows.
- Replaces: the hand-run close checks (phase-8.5 T15.md:4, :10-16; gen9.md:81-89), about three per phase (R9.2.1-013).
- Saving: close rows cost $5.50-8.59 (R9.2.1-015); with regen left out, at most $1-2 a phase (est.). The marginal build cost is table rows.
- Would change my mind: two closes running the same regen commands in the same order. A `regen` group is then a table edit.

**N3 vlines: NOT as a tool.**
- Its line is the runner's output format.
- Standalone it needs an expected-line table for every tool, or it guesses (D26). run.sh already prints `exit=<n> log=... lines=<n>` (tools/run.sh:80).
- Saving unmeasured (R9.2.1-013:30). The runner already covers the gate and self-test lines (35 of 374 V-lines).
- Revisit after two phases with the runner if hand-copied lines still carry errors.

Rejected:
- readability_census "defaults to scratch" (T5's wording): it trades the wrong write for a silent non-write of a doc whose header says `--label` generates it. A refusal has no wrong outcome either way.
- Three separate tools: the same run-a-row-and-match-a-line code three times.
- cited_ids scanning untracked files: drafts in tracked folders would go red and the V-line counts would shift.
- Full-docstring help for progress, function_map and xdk_report: no trap here; it is the cross-area theme's call, and progress would need T9.1.

## 3. Not judged

- Demote line: 375 (phase-ends/current/PHASE_PLAN.md:164; acted on in tidy_8.2.md:29 and tidy_8.4.md:10-11) or 400 (docs/ops/INDEX.md:302, the only written rule). It is absent from rules/M44.md, HOW_WE_WORK.md and curate.py. Question: which number is the rule? I lean 375, the stricter and the practised one; the runner's constant then becomes the one source and INDEX.md:302 points at it.
- cited_ids slash pairs (C0490): tools/cited_ids.py:247-250 skips both ids of `<id>/<id>`, with no reason in the source. Question: how many such pairs does the scan set hold, and does every side resolve? If all resolve, count both as citations (twin of RANGE_RE, :83) in T7; if there are none, leave it.
- name_scan `--label` writes the same tracked doc with no `--out` (tools/name_scan.py:689-693). Question: does the pins_naming verdict give it the same refusal?
- An existing runner: the retriever hit its cap before checking the skills; T6's inventory lists none. Question: does any `.claude/skills` file already chain three or more of these rows?
- Unread, for the builder: eol_fix's dry-run rc, pa3_hotfix/status.py's pass rc, whether the name `screen.py` is free.

Thin evidence:
- The mechanical share of tidy cost comes from record lines, not cost.
- No small-tool build cost is tabled.
- function_map.generate (:180-211) was not read; the known-bad run in section 1 is what settles C0563.

## 4. Order

1. The demote-line answer before the runner's INDEX row.
2. The ops_hygiene verdicts on eol_fix, pa3_hotfix/status, peer_canary and backup_check before the row table is frozen (a retired tool is no row).
3. The cited_ids fix (T7) before T8: the row matches `dangling ids: 0`, which must not move.
4. public_walk's import mkdir fix (C0564, release-listed, T9.1) before a guard-ctl row joins `gates`. guard-ctl recreates `.run/9.1/public_walk/walk` (docs/evidence/gen9/tidy_9.2.1.md:36-38), which would turn the runner's own closed-folder row red on every later run. T8 ships `gates` with gate and self-test; T9.1 adds the row with the fix.
5. plan_split's move and the pa3_issues.md:60 reword in one commit.
6. After the runner lands: docs/ops/INDEX.md:299-306 names the one command, and the next plan's tidy task says "run it, act on red".
