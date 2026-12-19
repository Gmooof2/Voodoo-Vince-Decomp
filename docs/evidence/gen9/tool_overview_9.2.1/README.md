# Tool, new-tool and hook overview, 9.2.1 T6 (2026-12-18, HEAD ef622cb4b)

Input for the deep-thinker verdicts (M48): keep, fix, merge or retire per tool; build or not per new-tool idea;
keep, fix, add or drop per hook and candidate. The 8 thinker answers are in thinker/ (word for word, root path as
`<repo>`); verdicts.md sorts them into T7, T8 and T9.1 with the conditional, open and beyond-scope items (part f).

## Files
- matching.md (18 tools), pins_naming.md (11), peers.md (4), cut_relink.md (18, five Ghidra java scripts in 2 blocks),
  public_route.md (6), evidence_census.md (10), runtime_box.md (15), ops_hygiene.md (18): 100 project tool files.
  Each block: purpose, in/out, callers, overlaps, traps (T5's list, docs/evidence/gen9/cookbook_sort_9.2.1.md:100-215),
  docs/help (stale findings, `--help` run or why not), lock (LISTED / release-list / neither), spans (M28), notes.
- new_tools.md: 3 ideas (N1 tidy_check, N2 close_run, N3 vlines), each with the three lines and its cost basis.
- hooks.md: githooks commit-msg, pre-commit, pre-push; the PreToolUse peer_guard_shim; 46 + 10 deny rules by group;
  4 candidate hooks with expected friction. Its re-run scripts: hookcases_9.2.1.py (argv: scratch clone) and
  denymatch_9.2.1.py (argv: repo root).
- Validation record: docs/ops/validation/gen9.md "9.2.1 Tool overview" V9.2.1-O1..O7.

## Project Architect's tools (listed by name only; no verdicts here, R1326)
Told apart by `.claude/pa3-managed.json` (the managed-file record), which lists 31 files under tools/:
_bench_grade, _credit, _genplan, bench, card, commit_task.sh, cookbook_add.sh, curate, discussion, genend_index,
history, journal_rollup, launch, managed, outline, pa3_update, pa_bugreport, pa_ext, pa_guard, pa_park,
phaseend_index, plan_edit, records, research_add, rules_add, run.ps1, run.sh, run_cleanup, skill_add, status,
task_log. R9.2-005 had counted 24 and taken _bench_grade, _credit, _genplan, bench, history, journal_rollup and
run_cleanup as the project's; the managed record shows they are Project Architect's. Their defects go to
docs/ops/pa3_issues.md (2026-12-18 entry for this task).

## Suggested thinker briefs (one per file or pair, each naming the file and the spans inside it)
1 matching.md · 2 pins_naming.md · 3 cut_relink.md · 4 runtime_box.md · 5 ops_hygiene.md ·
6 public_route.md + peers.md · 7 evidence_census.md + new_tools.md · 8 hooks.md.

## Cross-area themes (from the area files' Observations)
- `--help` shows only the docstring's first line in about 20 argparse tools (exit codes, writes, refusals live only
  in source); name_scan.py:674 already shows the full-docstring form.
- Import side effects: public_walk.py writes `.run/<PHASE>/public_walk/walk` at import with PHASE fixed at "9.1"
  (:73, :102-103; gen9.md:95), and inclone imports it; the `.run/<phase>` lookup is copied in at least 6 tools.
- Fixed old scratch paths in self-tests: audit_public (`.run/1.1/`), xbe_info, xbe_pristine, pe_info, pdb_info,
  journal_blank (5.5).
- CRLF writers not in eol_writers_9.1.md: gen_stl.py:84, registerme/litpins.py:85-104, dup_report.py:272.
- No-caller retire candidates: match_finish.sh (superseded by match_finish_batch), plan_draft/{plan_split,
  plan_samewords,plan_fields}, six pa3_hotfix scripts, xbe_pristine, compiler_pin, gate_golden, delink `pick`.
