# Phase 9.4 T1: tidy-up and start (2026-12-20)

Commands: docs/ops/INDEX.md "Tidy-up". Figures: docs/ops/validation/gen9.md "9.4 Start" (V9.4-S1..S8). Read-only run:
nothing in tools/, config/ or src/ changed. Scratch logs are named by their run.sh name only. Counts only (D46).

## Tree

- Task start: HEAD ccb01905b, `git diff --cached` empty (R1402). Unstaged, not T1's, left: .claude/agents/pa-coder.md,
  .claude/agents/pa-expert.md, .claude/pa3-managed.json, phase-ends/DISCUSSION_INDEX.md.
- The partner committed twice while T1 ran, documents only: c43963a7f (docs/ops/pa3_issues.md, 07:03:05) and
  b5c97311a (docs/evidence/gen9/readability_split_gen10.md, 07:08:03). `git diff --stat ccb01905b b5c97311a`: those
  two files, 13 insertions; nothing under tools/, config/ or src/.
- `verifier_lock.py check` at b5c97311a: rc 0 `verifier_lock: pass`; config/verifier.sha256 has 37 lines; none of the
  five files `git status` shows modified is on it (listed dirty 0).

## Screen (`screen.py tidy gates`, pa_guard, twice)

- Run 1 (07:03 to 07:06:49, exit 1): 10 green, 1 red, 1 info of 12. Red: `staged: 1`, docs/ops/pa3_issues.md, staged
  by the partner between T1's empty check and the screen's first row and committed as c43963a7f seconds later. Not
  T1's file; no leftover. Gates in this run: gate rc 0 `4276 passed, 0 failed of 4276`, `PASS relink: pass`, 64.5 s
  (gate's own total 63.68); self-test rc 0 `controls: 300 failed as expected of 300`, 131.8 s; guard-ctl rc 0
  `guard-ctl: 37 ok of 37`, 17.4 s.
- Run 2 (07:07 to 07:10:41, rc 0; started at c43963a7f, b5c97311a landed during its gate row): 11 green, 0 red,
  1 info of 12. This is the start record.
  - staged 0; cited_ids `dangling ids: 0`; card `chars=9993 own=6223 cap=10000 placeholders=0 standing=0`;
    eol_fix `eol_fix: 0 to rewrite`; rules/INDEX.md 235 lines (under 375); cookbook_index `529 live, 227 archived;
    crowded tags 69, pairs 8, variants 6; red 0`; pre_links `link/all=pre_*: 0`; closed_run `closed .run/<phase>/: 0
    (current 9.4)`.
  - gate rc 0 `4276 passed, 0 failed of 4276`, `PASS relink: pass`, 61.7 s (gate's own total 60.83: relink 35.81,
    audit 30.26, matched_set 11.49, provenance 11.35, build 6.23, bytes 5.53).
  - self-test rc 0 `controls: 300 failed as expected of 300`, 134.3 s.
  - guard-ctl rc 0 `guard-ctl: 37 ok of 37`, 16.9 s.
- `card.py check` alone: rc 0, same line. The card's self-test line still says 295 (HOW_WE_WORK.md:69); the count is
  300. Not edited here: the card is at 9,993 of 10,000 and the line is T13's subject.

## Pool sums

`pool_buckets.py --out` to scratch (rc 0, no tracked file written): `pool 3072, matched 2667, unmatched 405 in 18
buckets; near 230 in 10 buckets; named 73 in 7 buckets`. 3072 = 2667 + 405. Equal to the 9.3 close (V9.3-Z4).

## Closed scratch and its citations

- .run/9.3/ is absent (the 9.3 close deleted it); .run/ holds only 9.4/ and the mod's own files.
- `run_cleanup.py --cites` (t1_cites, rc 0): `130 files cite 532 distinct paths under .run/ (7 exist)` (9.3 start:
  132 files, 527 paths, 7 exist). The 7 that exist: .run/9.4, .run/credit, .run/gate, .run/peer_guard_lkg and its
  peer_guard.py, .run/peer_send.log, .run/plan.sha.
- Citations of .run/9.3/: seven files. None is a live document that depends on the path, so none was edited (M44):
  - the live plan (T1's and T19's own check text) and research R9.4-003;
  - phase-ends/TASK_INDEX.md (index lines of 9.3 summaries);
  - four record lines 9.3 T12 already ruled kept: docs/evidence/gen9/k38_9.3.md, pin_pass_9.3.md,
    second_pass_9.3.py (its rebuild message), stale_guards_9.2.2.md (generated).
- All citations by class (counted from t1_cites; a path a file cites twice counts once per file): live documents
  (card, rules, tools, src, config, docs/ops, docs/matching, cookbook, githooks, export, the live plan and research)
  38 files, 434 citations, nearly all of scratch folders of phases 1.1 to 8.5 that no longer exist (comments and
  provenance notes) or of name patterns a tool rebuilds (.run/walk, .run/fixtures, .run/recut); records and archives
  (docs/evidence, older phase-ends, retired docs) 92 files, 205 citations. The row is info, never judged; the old
  comment citations sit partly in LISTED tools and are not touched in 9.4.

## timing.py --self-test baseline (I189)

Run twice (t1_timing_st1, t1_timing_st2), each into an empty scratch folder: both exit 1, `timing self-test: 18 of 19
ok`, the same control failing both times. Per control, run 1 / run 2:

- unwritable-records: ok / ok
- sampler-failure: ok / ok
- summary: ok / ok
- summary-failed: ok / ok
- selftest-dir: ok / ok
- append-locked: ok / ok
- overlap-markers: ok / ok
- overlap-mid-run: ok / ok
- marker-folder-is-file: ok / ok
- marker-lifecycle: ok / ok
- marker-holder-child: FAIL / FAIL (`rc 0, markers during None`, `child project None, child overlap no record`): the
  known failure
- marker-holder-nested: ok / ok
- marker-v5-label: ok / ok
- marker-v5-created: ok / ok
- marker-v5-size: ok / ok
- marker-v5-created-mismatch: ok / ok
- marker-v5-pid-reused: ok / ok
- marker-v5-denied: ok / ok
- marker-v5-eta-fields: ok / ok

Baseline for T3 and T16: 18 of 19, only marker-holder-child failing. 9.3 T11 saw 17 or 18 of 19; the second failing
control of its 17 run did not show here. tools/timing.py is LISTED and was not changed.

## Folders under <game_dir>

18 entries, 22,606 MB. Listed read-only; no agent deletes any.

Cut 19's land prunes (public_walk.py `prune`, folders of a phase before the cut's):
- public-9.3/ 45 MB (2,391 files, git)
- public-clone-9.3/ 827 MB (7,894 files, git)
- ghidra-public-9.3/ 104 MB (21 files)

Left from 9.2.2, and no land will prune them (finding below):
- public-9.2.2/ 44 MB (2,783 files, git)
- public-clone-9.2.2/ 804 MB (8,024 files, git)
- ghidra-public-9.2.2/ 104 MB (21 files)

In use, stay: public/ 48 MB (git; main 43a88b3e at drafting), ghidra/ 104 MB (22 files), toolchain/ 1,709 MB,
tools/ (1 file), extracted/ 2,526 MB (407 files).

The developer's, for the developer:
(the four source images are named by their role, not their folder name: the commit audit refuses a local install
name in a tracked file)
- the retail disc image, one file, 7,463 MB
- the prototype's image folder, 3,740 MB (3 files)
- an extracted copy of the retail disc, 2,523 MB (397 files)
- the preview build's folder, 2,524 MB (406 files)
- one loose picture file, 0.3 MB

Agent-made, origin not on record, for the developer:
- ghidra_t2c2/ 44 MB (9 files): a trial Ghidra project by its name (a T2 coder's c2); no task summary of 9.2.2 or
  9.3 and no docs/ops page names it.
- .run/ (2 files, under 0.1 MB).

## Findings (not fixed here)

- Prune misses three-part phase ids: public_walk.py:218 `PRUNE_RX` is `(public|public-clone|ghidra-public)-(\d+)\.(\d+)`,
  matched whole, so `public-9.2.2`, `public-clone-9.2.2` and `ghidra-public-9.2.2` (952 MB together) were not pruned by
  cut 18's land and will not be by cut 19's. Read from the source line and the folders present; not reproduced by a
  run. public_walk.py is not LISTED (config/verifier.sha256 has no line for it), so this is no T4 finding: it goes to
  T11 (cut 19) and the developer, who may delete the three by hand.
- No tidy row was red at the start record, so no finding for T4 comes from T1.
