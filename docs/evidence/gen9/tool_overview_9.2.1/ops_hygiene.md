# Tool overview 9.2.1: ops and hygiene (T6.c6)
Tools (18): gate, gate_controls, gate_golden, tests/control_only, verifier_lock, provenance_lint, annotations, eol_fix, journal_blank, timing, astra_review, pa3_hotfix/* (7).
Date 2026-12-18. Gathered: `--help` on 10 (all rc 0); read-only runs once: `eol_fix.py` rc 0 `0 to rewrite`, `verifier_lock.py check` rc 0 `pass`, `astra_review.py status` rc 0 `astra: off (enabled is false)`, `pa3_hotfix/status.py` rc 0 (3.36.15, marker absent, no FAIL).
Callers: `grep -rcE` over tools tests githooks docs/ops docs/matching HOW_WE_WORK.md .claude/skills; `.claude/settings.json` and `.claude/hooks|agents`: no hit for any tool here. No PA3-managed tool calls any of them.
Control count: AST of gate_controls.py: CONTROLS 265 literal + 30 PIN_PLANTS (:2901, starred at :5121) = 295.
Counts: 18 blocks; 8 no `--help` (module or bare argv); 6 LISTED, 1 release-list; 13 stale-doc findings.

### gate — `tools/gate.py`
- purpose: the one gate; every layer in order, never stopping (D51); rc is green (D26). `--self-test` = fixture run + controls.
- in/out: `gate.py [--self-test] [--config P] [--warm-audit]` (+ hidden `--ctl-worker`, `--lane` :1066-1067); reads src/, config/matched_set.toml, tests/gate/; writes derived/gate/last.json, .run/<phase>/gate/ (run.lock, pyc prefix, build), a timing record + docs/ops/gate_marker.md; exit 0 pass N≥1, 1 fail, 2 refusal (help epilog).
- callers: tools: precheck.py:11, match_finish.sh:13, match_finish_batch.py:331, progress.py:4, public_walk.py:667, recut_proof.py:14, gate_golden.py:24, candidates.py:94, match_one.py:14; tests/control_only.py:19 (import); hooks: none; docs: HOW_WE_WORK.md:39,:68-69, docs/ops/tools.md:268-289, INDEX.md:247 (+ ~150 validation).
- overlaps: precheck.py (7 layers on a copy).
- traps: C0560 (self-test lane-recs-shared/lane-proc-dead DID NOT FAIL when live pins red) misbehaved, open; symptom cleared 8.5 T21.
- docs/help: `--help` rc 0. stale: gate.py:9 docstring "Then 287 controls" vs HOW_WE_WORK.md:69 295 (AST 295); tools.md:43 and HOW_WE_WORK.md:39 rows `[--self-test]` omit `--warm-audit`, `--config` (in help; tools.md:282 has warm-audit).
- lock: LISTED (verifier_lock.py:49)
- spans: `tools/gate.py:1-200` (contract docstring), `:286-322` (pyc prefix, imports), `:329-361` (_tool), `:563-573` (run), `:574-980` (_core, layers), `:1033-1060` (_write_last, _positive_ok), `:1061-1121` (main, run lock).
- notes: import makes a pyc dir under .run/<phase>/gate/ even for `--help` (:292-299; removed atexit).

### gate_controls — `tools/gate_controls.py`
- purpose: the self-test's controls (CONTROLS, CFG_CONTROLS, LINE_GLOBALS, controls(), worker pool), split from gate.py at 5.4 T5.
- in/out: no CLI; `controls(gate, config, positive)` :5447, `worker()` :5332 (via `gate.py --ctl-worker`), `_one()` :5282; writes .run/<phase>/gate/controls/ scratch, removed after.
- callers: tools: gate.py:1078, :1104 (import on --self-test/worker); tests/control_only.py:20; named in export_public.py:56-58, public_walk.py:868, build.py:46, flag_census.py:32, verifier_lock.py:50; docs: tools.md:44,:291-292, gate_review.md (7), validation gen5-9 (59).
- overlaps: none (tests/control_only.py is its serial subset runner).
- traps: C0560 as gate.
- docs/help: no --help: module, no `__main__` (gate_controls.py:1-7). stale: docstring :3 "Imported only by gate.main on --self-test" vs tests/control_only.py:20 imports it too.
- lock: LISTED (verifier_lock.py:50)
- spans: `tools/gate_controls.py:1-57` (binding contract, _bind), `:2901` (PIN_PLANTS), `:5069-5263` (CONTROLS, CFG_CONTROLS), `:5282-5331` (_one, _named), `:5332-5446` (worker, _frames, _parallel), `:5447-5459` (controls).
- notes: 314,817 chars, 5,459 lines; every new control is a review: yes LISTED change.

### gate_golden — `tools/gate_golden.py`
- purpose: byte-level golden of gate / self-test stdout, timings and tree shas masked; evidence a LISTED change left verdict lines unchanged.
- in/out: `record|check gate|selftest`, `diff WHICH FILE`, `--self-test`, `--golden-dir`; runs gate.py; writes .run/<phase>/golden/<which>.txt|.rc; exit 0 same, 1 differs, gate rc if nonzero, 2 no golden.
- callers: tools: none (gate.py:164, :951 comments only); hooks: none; docs: tools.md:45, gate_marker.md:48, validation gen5.md (8).
- overlaps: gate `--self-test` (proves controls, not output); timing (layer seconds).
- traps: none
- docs/help: `--help` rc 0, positionals and options carry no help text. stale: tools.md:45 `record|check` omits `diff`, `--self-test`, `--golden-dir` (gate_golden.py:7-12).
- lock: neither
- spans: `tools/gate_golden.py:1-15` (contract), `:29-66` (TIMING_LINES, TREE_LINES, mask), `:131-169` (main).
- notes: golden lives in phase scratch, so each phase re-records first; no use found after gen5.

### control_only — `tests/control_only.py`
- purpose: run named gate controls alone, serially (teeth protocol C0036: a new control shown failing first).
- in/out: `control_only.py NAME... [--relink-lines DIR]`; imports gate, gate_controls; scratch .run/<phase>/gate/controls-only/; exit 0 all failed as expected, 1 otherwise, 2 unknown name.
- callers: tools: none; hooks: none; docs: tools.md:33, :289, validation gen5.md:886, gen7.md:420.
- overlaps: gate `--self-test` (all controls, parallel).
- traps: none
- docs/help: `--help` rc 0. stale: none found.
- lock: neither (lives in tests/ so the gate never loads it, control_only.py:15-16)
- spans: `tests/control_only.py:1-22` (contract, imports), `:24-49` (main).

### verifier_lock — `tools/verifier_lock.py`
- purpose: D76 lock: sha256 of every LISTED file in config/verifier.sha256; the gate's first layer; LISTED is also the commit-msg hook's lock list.
- in/out: `write|check` (`-h` prints docstring); write refuses rc 2 on an unlisted closure module or CRLF LISTED file (:169-185, CLI :192-195); check rc 0 pass, 1 `FAIL lock: <cause>` (:196-200); writes config/verifier.sha256 (write only).
- callers: tools: gate.py:311 (import), export_public.py:51,:160 (AST read), recut.py:23, public_walk.py:41, pin_rows.py:285, recut_proof.py:41, astra_review.py:522-524 (lock_set), progress.py:454; hooks: githooks/commit-msg:42-43 (LOCK); docs: tools.md:133,:294-303, INDEX.md:217,:234, plan Interfaces "tools/verifier_lock.py" (+ ~110 validation hits).
- overlaps: none
- traps: none
- docs/help: `--help` rc 0 (docstring). stale: none found (code lines match plan Interfaces :28-64, :192-200).
- lock: LISTED (verifier_lock.py:60; it locks itself)
- spans: `tools/verifier_lock.py:1-26` (contract), `:28-64` (LISTED), `:85-135` (fingerprint, crlf, unlisted, pycache), `:136-168` (check, closure), `:169-204` (write, main).

### provenance_lint — `tools/provenance_lint.py`
- purpose: static provenance checks on matched sources (CONVENTIONS §1,§2,§4,§7, D78); the gate's `provenance` layer and a library for others.
- in/out: `[--src] [--list TOML] [--accepted TXT] [--diff REV] [--casts] [--self-test]`; reads src/, matched_set, config/provenance_accepted.txt, PDB/EXE/XBE (inputs() :1808); `--casts` writes tracked docs/matching/cast_census.md (:1936-1940); exit 0 clean, 1 any fail, 2 refusal.
- callers: tools: gate.py:308 (import; run as a lane), precheck.py:16, match_finish_batch.py:409, matched_set.py:73, pin_rows.py:68, name_scan.py:21, readability_census.py:39, pdb_types.py:12; hooks: githooks/pre-push:10,:72; docs: tools.md:109,:314-324, CONVENTIONS.md (3), INDEX.md:237 (+ ~85 validation).
- overlaps: annotations (both parse `// FUNCTION:` lines; annotations owns their grammar); readability_census, name_scan import its parsers.
- traps: C0524 (guard with no body fails one of two checks) misread, open; C0531 (typedef fails `members`, NAME binds to next declaration) misread/partly tool, open; §4 C0540/C0484/C0486 NAME-tag look-ahead window (stated as 7 and 8 lines; site unchecked).
- docs/help: `--help` rc 0, no option has help text. stale: help silent that `--casts` writes a tracked doc (tools.md:321 says it).
- lock: LISTED (verifier_lock.py:57)
- spans: `tools/provenance_lint.py:1-102` (docstring, checks list), `:1188-1411` (fake_diff, members, params, untagged, names), `:1412-1684` (run_checks), `:1685-1775` (check_locals), `:1776-1854` (census, inputs, lint), `:1855-1916` (self_test), `:1917-1957` (main).

### annotations — `tools/annotations.py`
- purpose: the D77 annotation-line check (FUNCTION/PROTOTYPE/NAME) against config/matched_set.toml; gate layer.
- in/out: `--check [--src DIR]` (`--check` required, the only mode); writes nothing; exit 0 pass, 1 fail, 2 refusal (tools.md:311-312).
- callers: tools: gate.py:301 (import; run as a lane), precheck.py:13, public_walk.py:671, provenance_lint.py:119, readability_census.py:10; hooks: none; docs: tools.md:17,:305-312, CONVENTIONS.md (4) (+ ~18 validation).
- overlaps: provenance_lint (same source scan scope).
- traps: C0524 (with provenance_lint) misread, open.
- docs/help: `--help` rc 0, options carry no help text. stale: none found.
- lock: LISTED (verifier_lock.py:43)
- spans: `tools/annotations.py:1-45` (grammar), `:46-107` (scan, includes), `:108-167` (check), `:168-186` (main).

### eol_fix — `tools/eol_fix.py`
- purpose: list tracked files stored LF but CRLF/mixed in the worktree, prove each equal to its blob bar line endings; `--apply` writes the blob back.
- in/out: `[--root] [--list] [--apply|--control]`; dry run writes nothing, rc 0 done, 2 git/parse error; `--apply` writes worktree files only (:150-166), rc 1 if one stays a candidate; `--control` scratch repo .run/<phase>/eol_fix_ctl/.
- callers: tools: none; hooks: none; docs: tools.md:28, INDEX.md:32,:301 (tidy-up), setup.md:78, pa3_issues.md:85 (+ gen8/9 validation).
- overlaps: the pre-commit `i/lf w/crlf` guard proposed for C0564/C0573 (R1492, hooks area) would cover the detect half.
- traps: C0499 (1,115 stale ` M` rows after `--apply`; no `git add --renormalize` follow-up) misread/help gap, open (eol_fix.py:24-26).
- docs/help: `--help` rc 0. stale: help :6, :26, :259 "an agent never runs --apply (R1293)" vs tools.md:28 R1489 (agent may, when every file differs only in line endings and none is LISTED).
- lock: neither
- spans: `tools/eol_fix.py:1-36` (contract, HELP), `:49-129` (list_eol, read_blobs, prove, check), `:141-167` (report, apply), `:181-255` (control), `:256-284` (main).

### journal_blank — `tools/journal_blank.py`
- purpose: blank config/local_paths.json values in journal text to `<key>` labels before committing peer text (5.5 T15, S5).
- in/out: `[--check] [PATH...]` (default .claude-state/journal/*.md) | `--self-test`; without `--check` rewrites the files in place (:39-41); `--check` exit 1 on any hit.
- callers: tools: none; hooks: none; docs: tools.md:53, INDEX.md:196-197.
- overlaps: imports public_walk V/RX/cfg (:7); audit_public covers the same values at commit time.
- traps: none (C0532 pattern applies: a dash argument is taken as a path).
- docs/help: no --help: journal_blank.py:30 treats every non-`--check` argument as a path to rewrite, so `--help` is a path (not run). stale: tools.md:53 `[--check]` omits PATH... and `--self-test` (:3).
- lock: neither
- spans: `tools/journal_blank.py:1-27` (contract, RX, blank), `:29-45` (main), `:48-79` (self_test).
- notes: fixed scratch `.run/5.5/journal_blank` (:17) breaks the phase-scratch rule; importing public_walk runs its import-time mkdir (C0564, public_walk.py:102-103).

### timing — `tools/timing.py`
- purpose: machine-local per-step record (seconds, rc, commit, load) and label summaries; library `step()`/`run()` for heavy steps; gate_controls uses `free_mb()` to size workers.
- in/out: `summary --label L [--against] [--steps]`, `add FILE`, `run STEP [--label] -- CMD` (:1017-1029), `--self-test [DIR]`; writes `<TIMING_DIR>/records.jsonl` outside the repo (tools.md:371), step(marker=) writes docs/ops/gate_marker.md.
- callers: tools: gate.py:310,:1097 (step, marker), gate_controls (free_mb, :5455), build.py:21, delink.py:1270, relink.py:471, match_finish_batch.py:31, public_walk.py:1562, readability_census.py:40; hooks: none; docs: tools.md:129,:370-374, gate_marker.md (19).
- overlaps: pa_guard.py (PA3; times guarded runs for the statusline); gate's last.json layer seconds.
- traps: none
- docs/help: `--help` rc 0; `run` and `--self-test` only in the epilog. stale: tools.md:129 `run|summary` omits `add`, `--self-test`.
- lock: LISTED (verifier_lock.py:59, because gate_controls imports it)
- spans: `tools/timing.py:1-36` (contract), `:72-98` (free_mb), `:99-120` (record_dir), `:483-563` (step, run), `:564-663` (_load, summary_text, add_file), `:664-1012` (self_test), `:1013-1057` (main).

### astra_review — `tools/astra_review.py`
- purpose: Codex (gpt-6.3-astra) as a blind, read-only, isolated second reader of one packed question (9.2.1 T2); `landings` lists locked landings and their undo.
- in/out: `pack SPEC [--id]`, `run ID --kind K|--effort E`, `reader ID [--save]`, `agree ID`, `record ID`, `landings --since REV [--phase]`, `on|off|status`, `--control [--live] [--scratch]` (:899-923); reads config/astra.json; writes .run/<phase>/astra/<id>/, docs/evidence/gen<N>/astra/<id>.md (record), config/astra.json (on/off); exit 0, 1 call failed, 2 refused, 4 off; agree 0/1/3.
- callers: tools: none; hooks: none; docs: HOW_WE_WORK.md:41, tools.md:18, INDEX.md:226,:250-252, astra_review.md (10), gen9.md (9).
- overlaps: docs/ops/codex_review_kit.md (manual kit); `landings` reads the commit-msg rule (removed_only :527) and verifier_lock (lock_set :522).
- traps: none
- docs/help: `--help` rc 0; pack/run/reader/agree/record have no help text. stale: tools.md:18 `--control` "60 cases" vs astra_review.md:156 67; tools.md:18 omits `run --kind` (astra_review.md:15).
- lock: release-list (export/release_list.txt:10)
- spans: `tools/astra_review.py:1-50` (contract, EFFORTS :45, KIND_EFFORT :47 all high, CAP :49), `:87-109` (switch), `:196-285` (excerpt, pack), `:286-432` (validate, codex_cmd, call_codex, run_packet), `:447-498` (agree, record), `:506-620` (landings), `:627-898` (controls), `:899-979` (main).
- notes: off now; `on` only on the developer's word (astra_review.md:77).

### pa3_hotfix/run.sh — `tools/pa3_hotfix/run.sh`
- purpose: retired hotfix re-proof driver: ledger copies, equiv, two fullpass runs, summary compare.
- in/out: `bash run.sh <scratch dir>`; reads ~/.claude/usage-ledger; `rm -rf "$1/ledger"` then writes copies, sum_*.json; exit 1 on summary differ (set -e).
- callers: tools: none; hooks: none; docs: tools.md:70, pa3_hotfix/README.md:16.
- overlaps: none
- traps: none
- docs/help: no --help: run.sh:5 takes `$1` as the scratch dir and :8 `rm -rf "$1/ledger"` (not run). stale: none found.
- lock: neither
- spans: `tools/pa3_hotfix/run.sh:1-24`.
- notes: retired 2026-12-08 (README.md:3); calls bare `python`, not the card's Python (:9, :18, :20-22).

### pa3_hotfix/status — `tools/pa3_hotfix/status.py`
- purpose: session check (HOW_WE_WORK.md:73): PA3 version and hotfix marker (informational since retirement) plus two live PA3-update traps: commit_task.sh lost `--only --pathspec-from-file`; a `*.yours` file in the tree.
- in/out: `[--root DIR] [--tree DIR]`; read-only; exit 0, 1 a FAIL line, 2 cannot read.
- callers: tools: none; hooks: none; docs: HOW_WE_WORK.md:73, INDEX.md:13, restore.md:42, pa3_issues.md:11,:27, tools.md:76 (+ validation 5).
- overlaps: pa3_update.py (PA3) owns updates; the trap checks are the only live part.
- traps: none
- docs/help: `--help` rc 0. stale: none found (INDEX.md:12-16 and tools.md:76 match :1-10).
- lock: neither
- spans: `tools/pa3_hotfix/status.py:1-15` (contract, PROVEN), `:18-36` (traps), `:38-71` (main).
- notes: the hotfix half (:45-60) is dead weight; only traps (:18-36) serve the session check, under a retired folder.

### pa3_hotfix/astdiff — `tools/pa3_hotfix/astdiff.py`
- purpose: retired: AST def diff of PA3 savings.py/summary.py, originals vs patched.
- in/out: `astdiff.py ORIG PAT` (argv[1:3]); read-only; exit 1 removed/changed defs.
- callers: tools: none; hooks: none; docs: tools.md:71, README.md:19, pa3_issues.md (1).
- overlaps: none
- traps: none
- docs/help: no --help: astdiff.py:17 reads argv[1], argv[2] as dirs (not run). stale: tools.md:71 gives no arguments.
- lock: neither
- spans: `tools/pa3_hotfix/astdiff.py:1-22`.

### pa3_hotfix/equiv — `tools/pa3_hotfix/equiv.py`
- purpose: retired: savings._vanilla_walk vs _vanilla_walk_ref equivalence on a scratch ledger copy.
- in/out: no args; env PA_LEDGER_DIR, PYTHONPATH to a patched PA3 tree; asserts a .run/ ledger path (:9); read-only; exit 1 on mismatch.
- callers: tools: run.sh:18; hooks: none; docs: tools.md:72.
- overlaps: none
- traps: none
- docs/help: no --help: equiv.py:5-9 imports `pa` and opens the ledger at import, no parser (not run). stale: none found.
- lock: neither
- spans: `tools/pa3_hotfix/equiv.py:1-58`.

### pa3_hotfix/fullpass — `tools/pa3_hotfix/fullpass.py`
- purpose: retired: one summary.rebuild pass on a ledger copy with the clock frozen; writes normalized summary.json.
- in/out: `fullpass.py FIXTIME OUT` (argv); writes argv[2] and the copy's summary.json.
- callers: tools: run.sh:21-22; hooks: none; docs: tools.md:73.
- overlaps: none
- traps: none
- docs/help: no --help: fullpass.py:5 `float(sys.argv[1])` (not run). stale: none found.
- lock: neither
- spans: `tools/pa3_hotfix/fullpass.py:1-30`.

### pa3_hotfix/manifest_check — `tools/pa3_hotfix/manifest_check.py`
- purpose: retired: read-only check of ~/.claude/pa3/MANIFEST.json entries vs originals; prints patched sha256.
- in/out: `manifest_check.py VERSION PATDIR`; reads ~/.claude/pa3, ~/.claude/pa3-hotfix/<v>.
- callers: tools: none; hooks: none; docs: tools.md:74, README.md:20.
- overlaps: none
- traps: none
- docs/help: no --help: manifest_check.py:4-5 index argv[1], argv[2] at import (not run). stale: tools.md:74 gives no arguments.
- lock: neither
- spans: `tools/pa3_hotfix/manifest_check.py:1-14`.

### pa3_hotfix/manifest_install — `tools/pa3_hotfix/manifest_install.py`
- purpose: retired: rewrites ~/.claude/pa3/MANIFEST.json entries to the patched files' sha256.
- in/out: `manifest_install.py VERSION`; writes ~/.claude/pa3/MANIFEST.json (:30); exits on a mismatched entry.
- callers: tools: none; hooks: none; docs: tools.md:75, README.md:20-21, pa3_issues.md:111.
- overlaps: none
- traps: none
- docs/help: no --help: manifest_install.py:7 indexes argv[1] at import, then writes (not run). stale: tools.md:75 gives no arguments.
- lock: neither
- spans: `tools/pa3_hotfix/manifest_install.py:1-36`.
- notes: the developer's-go guard is a comment only (:3); it writes the PA3 install.

## Observations
- Retire: pa3_hotfix run.sh, astdiff, equiv, fullpass, manifest_check, manifest_install (retired 2026-12-08, README.md:3; callers only each other and README).
- pa3_hotfix/status.py: keep the session check, but only traps() (:18-36) is live. Move it out of the retired folder (e.g. a `pa3_update_check` tool) and drop the marker half; HOW_WE_WORK.md:73, INDEX.md:13 and restore.md:42 change with it.
- gate.py docstring :1-200 carries a control-count changelog that drifts (287 vs 295). Point to the card figure or drop the count.
- timing is LISTED only for free_mb (verifier_lock.py:59). Moving free_mb into a LISTED module would take timing out of the lock.
- gate_golden: no use after gen5; keep only if LISTED-change recipes name it.
- journal_blank: no --help guard (a dash argument becomes a path to rewrite), and its scratch path is fixed at an old phase (:17). Small fix or retire with the peer protocol.
- eol_fix: the help's R1293 lines contradict tools.md:28's R1489; C0499's renormalize follow-up is still open.
- Help gaps: provenance_lint, annotations, gate_golden options and five astra_review subcommands lack help text.
- Project Architect defects: none seen.
