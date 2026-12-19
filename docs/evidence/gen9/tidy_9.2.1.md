# Phase 9.2.1 T1: tidy-up and start (2026-12-18)

Tree: HEAD 83b5592d0 (master, "partner: rules: M47 superseded by M51, M50 by M52 (9.2.1 approval)").
Commands: docs/ops/INDEX.md "Tidy-up". PY = the project Python. Staged set at start: empty at 83b5592d0 (the 9.1
close's staged docs/PHASE_HISTORY.md was carried by the partner's 83b5592d0, R1402's pattern). Unstaged at start:
phase-ends/DISCUSSION_INDEX.md (the partner's; not touched). Scratch paths below are written as folder names under the
scratch root. Start figures: docs/ops/validation/gen9.md "9.2.1 Start" (gate rc 0 `4194 passed, 0 failed of 4194`;
self-test rc 0 `controls: 295 failed as expected of 295`; guard-ctl rc 0 `guard-ctl: 32 ok of 32`).

## The five checks

- `PY tools/cited_ids.py` (log t1_cited_start): exit 0, `dangling ids: 0`, `dangling citations: 0`, `next cookbook
  id: C0576`, held by none, 1255 files scanned. Green.
- `wc -l rules/INDEX.md cookbook/INDEX.md`: 216 and 374. Both under 375; no demote, no `curate.py`. Green.
- `PY tools/eol_fix.py` (dry run, log t1_eol): exit 0, `1 to rewrite (crlf 1, mixed 0); 0 differ beyond line
  endings`. `--list`: `PROVEN crlf docs/evidence/gen9/walk_cut16_9.1.txt` (entered 7c5714430, 9.1 T14, walk log
  moved to evidence). Not LISTED (tools/verifier_lock.py:28-64, export/release_list.txt:5-13), differs only in line
  endings: `--apply` run under R1493, `wrote 1 files`; dry re-run exit 0 `0 to rewrite (crlf 0, mixed 0); 0 differ
  beyond line endings`. The working copy then showed as modified with no content diff; `git add --renormalize` on
  that path cleared it, nothing staged (C0499). Green.
- `ls -d derived/relink/retail-*/link/all=pre_*`: none (rc 2, no match). Green.
- `PY tools/card.py check`: exit 0, `chars=9896 own=5780 cap=10000 placeholders=0 standing=0`. Green.

## Closed scratch

- Order: self-test and guard-ctl ran first (9.2.1 Start), then the count and the deletion.
- Before: `PY tools/run_cleanup.py --cites` (log t1_cites_before) rc 0, `116 files cite 498 distinct paths under
  .run/ (10 exist)`, 549 "(missing)" lines; 17 lines cite `8.5` paths.
- Deleted: `8.5` (the empty tree `public_walk/walk`, 0 files). `rmdir 8.5/public_walk 8.5` refused (`Directory not
  empty`: it held the empty `walk`); `rmdir 8.5/public_walk/walk 8.5/public_walk 8.5` rc 0. No `rm`.
- After: `--cites` (log t1_cites_after) rc 0, `116 files cite 498 distinct paths under .run/ (8 exist)`, 552
  "(missing)" lines (+3: `8.5` twice and `8.5/public_walk`, now missing; 2 fewer existing paths).

## guard-ctl and closed-phase folders (for T6)

- Scratch listed before the start guard-ctl: `8.5`, `9.2.1` (+ non-phase entries), no `9.1`. After it: `9.1` new,
  holding the empty tree `public_walk/walk` (0 files). tools/public_walk.py:73 `PHASE = "9.1"`: guard-ctl creates
  `9.1/public_walk/walk` under a closed phase; a later guard-ctl or walk makes it again until PHASE is bumped.
- `8.5` was not made by this task's runs: its folder time is 06:57 today, before aed977789 (07:21, 9.1 T7.c2) set
  PHASE "9.1" (was "8.5"); so it is the trace of a run before that bump (which run: not proven).
- Scratch listed after the end self-test and gate: `9.1` (from the start guard-ctl) and `9.2.1`; neither run made a
  closed-phase folder. `9.1` (0 files) deleted by rmdir after the final verify; it comes back with each guard-ctl or
  walk until T6 rules on it.

## After the edits

- In order: `PY tools/cited_ids.py` (log t1_cited) exit 0, `dangling ids: 0`, `dangling citations: 0`;
  `PY tools/card.py check` exit 0 `chars=9636` (start 9896); self-test (t1_selftest_end) exit 0 `controls: 295 failed
  as expected of 295`, 150 s wall; gate (t1_gate_end) exit 0 `4194 passed, 0 failed of 4194`, PASS relink,
  `listed_dirty 0`, total 68.78 s. Figures: docs/ops/validation/gen9.md "9.2.1 Tidy".
