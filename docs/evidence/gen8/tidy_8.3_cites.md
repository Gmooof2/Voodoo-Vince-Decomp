# Tidy 8.3: stale scratch citations (T1.c1)

Method: `PY tools/run_cleanup.py --cites`; one "(missing)" line = one stale citation (per file, per distinct path).
Live vs archived per rule M44's "live document" line (R1343), as listed in the T1.c1 brief. Live: edited in place
(repointed to a repo path verified to exist, or path dropped keeping task id / log name). Archived: never edited, counted.
Paths below are relative to the `.run/` scratch root, written without it so this page cites none.

## Counts
- Before (8.3 T1.c1 start, after the expert's folder deletions): 568 missing lines; 127 files cite 499 distinct paths (8 exist).
- After: 506 missing lines; 86 files cite 464 distinct paths (8 exist).
- Live: 89 before; 62 fixed (64 in-line edits, 45 files); 27 left with reasons below.
- Archived: 479 (unchanged): docs/ops/validation/gen1-7 366; phase-ends 44; docs/evidence (gen7/, *_5.5, tail_account_6.5.tsv) 31;
  cookbook/gen*/ 22; docs/retired 13; docs/PHASE_HISTORY.md + docs/project-architect.md 2; templates/HISTORY.json 1.
- Live fixed by group: cookbook 21, docs/evidence 18, docs/ops 11, tools 10, config 1, tests 1.

## Repointed
- docs/ops/codex_review_kit.md:31 kit reference `4.5/codex_review/REVIEW_KIT.md` -> `docs/ops/codex_review_kit.md`; report path
  `4.5/codex_review/REPORT-<letter>.md` -> `.run/<phase>/codex_review/REPORT-<letter>.md` (also :117).
- docs/ops/contributor.md:54 `4.5/codex_review/REVIEW_KIT.md` -> `docs/ops/codex_review_kit.md` ("a gitignored file" -> "a private file").

## Dropped (path removed, provenance kept; reason: scratch gone, not kept)
- config/pool_notes.toml:294 `6.5/t18/c5/result.tsv` -> "c5's result.tsv, scratch not kept".
- cookbook/C0006.md:14 `1.1/hooks_rehearsal.sh` -> 1.1 T9 `hooks_rehearsal.sh`, scratch not kept.
- cookbook/C0019.md:18 `6.5/naming/vstore.py` -> 6.5 T5 scratch.
- cookbook/C0023.md:11 `1.4/T4/tpi.py` -> scratch `tpi.py`.
- cookbook/C0039.md:9 `6.5/logs/t11-finish-c2.log` -> 6.5 run.sh logs t11-finish-c2...
- cookbook/C0040.md:8 `6.5/t11/c4/rdiff.py` -> 6.5 T11.c4 rdiff.py.
- cookbook/C0042.md:21 `1.6/size_assert_check/run.py` -> scratch `size_assert_check/run.py`.
- cookbook/C0060.md:7 `6.5/t17/c1/audit.py` -> 6.5 T17.c1 scratch.
- cookbook/C0068.md:9 `2.2/T6/locals.py` -> 2.2 T6 scratch (successor `tools/pdb_types.py locals` already named).
- cookbook/C0075.md:6 `6.5/t18/c5/vtscan.py` -> 6.5 T18.c5 scratch.
- cookbook/C0139.md:19 `4.1/t1/gate_timed.py` -> 4.1 T1.c1 `gate_timed.py`.
- cookbook/C0250.md:10 `4.3/T16/rl_iso.keep.py` -> 4.3 T16.
- cookbook/C0268.md:10 `4.4/t11/precheck.py` -> 4.4 T11 harness.
- cookbook/C0275.md:6 `4.4/t11/c14/xdiff.py` -> 4.4 T11.c14.
- cookbook/C0288.md:12 `4.5/logs` -> 4.5 run.sh logs (log names kept).
- cookbook/C0416.md:7 `5.4/t27` -> 5.4 T27 scratch (tools/registerme/ named).
- cookbook/C0445.md:17 `5.5/t17/modlines2.py` -> 5.5 T17 `modlines2.py`.
- cookbook/C0468.md:8 `6.3/T6/write_eq.py` -> 6.3 T6 scratch.
- cookbook/C0481.md:61 `6.5/t14/c3/lits.py` -> c3's scratch lits.py.
- cookbook/C0488.md:70 `6.4/t16/c1/diag.py` -> 6.4 T16.c1 scratch; :83 `6.5/logs/t11-finish-i10.log` -> 6.5 run.sh log t11-finish-i10.
- cookbook/C0501.md:45 `6.3/t11/prove.py` -> 6.3 T11.
- docs/evidence/boot.md:6,53,69,81 `2.4/logs`, `2.5/logs`, `2.6/logs`, `3.5/logs`, `3.5/t10/inclone.py` -> "<phase> scratch folder (gone)", 3.5 T10 `inclone.py`.
- docs/evidence/compiler_pin.md:3 `1.4/T4/scan.py` -> `scan.py` (1.4 T4); :626 `6.5/naming/b_rows.tsv` -> 6.5 naming scratch. Line count kept.
- docs/evidence/d135_sites.md:5 `5.5/t2/census_bc.py` -> 5.5 T2; :11 `5.4/t3` -> "the 5.4 T3 scratch".
- docs/evidence/inline_helpers.md:8 `4.2/t3/a` -> 4.2 T3 scratch.
- docs/evidence/relink.md:172 `2.3/build/{Globals,Main}.obj` -> 2.3 scratch build; :358 `3.4/probe` -> 3.4 probe scratch.
- docs/evidence/relink_walls.md:6 `4.3/t2/c1/repo`, `4.3/t2/c2/repo` -> 4.3 T2.c1/T2.c2; :35 `relink_fold.patch`, :46 `rows.patch` -> 4.3 T2.c1.
- docs/evidence/units.md:165 `3.2/T5/s0|s1` -> 3.2 T5 scratch; :173 `3.2/logs/T2-before-gate.log`, `t5-gate.log` -> 3.2 log names.
- docs/ops/INDEX.md:205 `5.5/c6` -> 5.5 c6 scratch; :247 `4.5/codex_review` -> "moved from 4.5 scratch".
- docs/ops/inputs.md:61 `2.4` -> 2.4 scratch.
- docs/ops/pa3_issues.md:236 `4.5/d107` (quoted plan value) -> `<4.5 scratch>/d107/`; :308 `6.5/t1/proof.py` -> 6.5 T1 scratch.
- docs/ops/public_route.md:151 `4.1/logs/t13_probe.log` -> log names, 4.1 scratch; :249 `4.4` -> 4.4 scratch.
- docs/ops/runtime.md:46 `2.4/logs/t51-deploy.log` -> 2.4 log name.
- docs/ops/validation.md:296 `3.2/logs/T2-before-gate.log` -> 3.2 scratch log name.
- tests/probe_form_controls.py:117, tools/name_scan.py:57-58, tools/peer_canary.py:60, tools/readability_census.py:46
  (`# was` comments: `7.5/t5/c1/live`, `3.6`, `6.1/t5/controls`, `3.6`) -> "was a fixed <phase> scratch path/folder".
- tools/naming_levers.py:5,21,338 `4.2/t2`, `4.2/t2/levers.py` -> 4.2 T2 scratch (comment/docstring; the file's sha12 it prints changes).
- tools/pa3_hotfix/README.md:8 `5.4/pa3fix-3.32.15` -> 5.4 T18 scratch `pa3fix-3.32.15/`.
- tools/pool_sizing.py:216 `5.2/t15/delinked.py` -> 5.2 T15 scratch; tools/readability_census.py:398 `6.5/fakes/census.py` -> not kept.
- tools/registerme/classify.py:1, litpins.py:1 `5.4/t27` -> 5.4 T27 scratch.

## Left (27)
- left: locked/gate-called: config/retail/symbols_pin.txt `6.4/start/t6_list.jsonl`, `6.4/t14/c1_refused.txt` (never-edit list);
  tools/pdb_types.py `2.2/T9/tpi.py`, tools/provenance_lint.py `3.2/provenance_locals`, `3.2/provenance_selftest` (verifier_lock LISTED);
  tools/audit_public.py `1.1/audit_selftest`, tools/gate.py `phase`, tools/gate_controls.py `phase` (LISTED; also runtime paths).
- left: live path (the `1.1` self-test scratch of locked tools): docs/ops/INDEX.md:190 `1.1/audit_selftest`, docs/ops/inputs.md:94 `1.1/xbe_selftest`.
- left: runtime path the tool creates: `<phase>` placeholders read as `phase` in tests/precheck_controls.py, tools/match_finish_batch.py,
  match_finish_controls.py, match_one.py, precheck.py; flags/locks/defaults tools/discussion.py `DISCUSSION`, history.py `history`,
  journal_rollup.py `journal_rollup.lock`, launch.py `next_mode`, msvc_fixtures.py `fixtures`;
  docs/evidence/gen8/census_8.2_demo.py `8.2/t13/c3` (its code writes there, :122).
- left: command argument (output dir the recorded command creates): docs/evidence/gen8/rocket_objdiff_8.2.md:63,66 `8.2/t5/m1`,
  `8.2/t5/m1/objs/Rocket.winning.obj`; docs/evidence/relink.md:173 `2.3/build` (`build.py --out`).
- left: test fixture strings: tests/peer_guard/cases.jsonl `6.1/x`, `6.1/x.txt`, `6.1/x/g.py`.
