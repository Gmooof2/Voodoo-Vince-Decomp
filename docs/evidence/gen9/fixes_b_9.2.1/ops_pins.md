# T9.1.c4 ops_hygiene + pins_naming fixes: red-then-green controls (9.2.1)

Spec: docs/evidence/gen9/tool_overview_9.2.1/thinker/ops_hygiene.md:6-7,:11,:39; pins_naming.md:5.
Base: HEAD 9c06920a3 (the four tools unchanged there at the red runs: `git diff --stat HEAD` empty for them). Red runs
use the working tree before any edit (= HEAD's copies, lock green); green runs after the edits and `verifier_lock write`.
Control scripts (scripts/ beside this file, moved from scratch in T9.1.c7; scratch under the cwd): `prov_ctl.py <tooldir> <label>` (src copy,
7 planted lines appended to core/Roach.cpp, a NAMES-headed matched file, `run_checks(rev None)`, prints the FAIL lines
at or after the planted line); `pin_ctl.py <tooldir>` (pin_hand.txt copy + 2 pairs: 0x00017884 no row; the first
fold-route row not listed, State.replant -> `hand-stale` lines); `ctl_ctl.py <tooldir>` (gate_controls._one for
lane-recs-shared and lane-proc-dead inline, fixed .run dirs rebound as `worker`, `pin_rows.check` wrapped to add one
planted `FAIL pin-row` line).

## gate.py (text only)
- :9 `Then 287 controls` -> `Then the controls` (count lives in HOW_WE_WORK.md:69); `masked in gate_golden` dropped at :164, :951.
- No control (docstring/comment); self-test and gate below.

## gate_controls.py (message only)
- `ctl_ctl.py tools` with pin_rows planted red: HEAD: both `DID NOT FAIL as expected ... (rc 1)`, no further line
  -> new: same DID NOT FAIL line, then `control <name>: this control asserts a green live pin_rows; pin_rows is red:
  clear the `FAIL pin-row` lines and re-run; do not edit the control`; `_one` result 0 both runs (verdict unchanged).
- Mechanism: PIN_GREEN names the two controls; lane-proc-dead reads `g["pin_rows"]` (its _core glob); lane-recs-shared
  is `direct`, so its expect copies its inner run's `gl["pin_rows"]` into the runner's `g` before its print; its return
  expression (HEAD :4518, now :4520) and lane-proc-dead's (HEAD :4676, now :4678) unchanged; diff shows no change to either.
- Line printed only when pin_rows is present and not `pass`: a lock-red run (pin_rows absent) printed no line (run
  between edit and lock write); the self-test (pin_rows green) printed 0 such lines (`grep -c` 0).
- Docstring :3: importers are gate.main (--self-test) and tests/control_only.py (_one).
- Wrong accept caught by: `_one` result and self-test count (verdict change shows as 294/295); the planted-red run (line missing).

## provenance_lint.py (messages and help only)
`prov_ctl.py tools head|new`, planted from Roach.cpp:787:
- (1) own-line tag, no code in 7 lines (:791): HEAD `no identifier found for the NAME tag` -> new `... for the NAME tag
  within the 7 lines after the tag (blank, comment and # lines count)`; trailing tag (:801): -> `... in the code on its
  line`; FUNCTION line under NAMES (:805): HEAD `no identifier found for the FUNCTION line (under the file's NAMES line)`
  -> new `... for the FUNCTION line within the 7 lines after it (blank, comment and # lines count; under the file's NAMES line)`.
- (2) own-line tag bound 3 lines down (:787 -> :790): HEAD `` `ZzSelftestBound` not in default.pdb names `` (bound line
  not named) -> new `... (the tag bound to line 790)`; FUNCTION line :803 -> :804: new `... (the FUNCTION line 803 binds this line)`.
- (3) `--help` on HEAD's copy (`git show HEAD:...` in scratch, PYTHONPATH=tools): six options with no help text, no
  exit codes -> new: help on all six, `--casts` "writes tracked docs/matching/cast_census.md", epilog `Exit: 0 ... 1 any
  failure; 2 refusal ...`.
- (4) docs/matching/CONVENTIONS.md §2 binding bullet (7-line window, what counts), §5 undrafted-row guard form (C0524:8-9).
- FAIL set: planted run 7 lines both, identical `FAIL <id> <file>:<line>` prefixes; live tree `PASS 0 failure(s)` before and after.
- Wrong accept caught by: the planted FAIL prefixes (a check change moves or drops a line); self-test prov-* controls.

## pin_rows.py
`pin_ctl.py tools`:
- (a) no row (0x00017884 zz_selftest_no_row): HEAD `unused (no hand/xref row of that va and name)` -> new `unused
  (symbols_pin.txt has no row of that va and name: add the hand/xref row or delete this line)`; fold row 0x00011178:
  HEAD same text -> new `unused (that row is routed fold-alias+callee-bytes, which takes no pin_hand line: delete this line)`.
- (b) `--help`: HEAD the docstring's first line, `--config CONFIG` with no help -> new full docstring (82 help lines,
  RawDescriptionHelpFormatter, name_scan.py:674 form), `--config` help "local paths config (passed to vv_inputs.load_config) ...".
- FAIL set: planted 2 lines both, same prefixes and tokens `hand-stale`, `unused (`; live `--build <scratch build>`
  `9189 rows, 9189 pass; fails 0` before and after. gate control pin-hand-unused (`": unused "`) failed as expected.
- Wrong accept caught by: pin-hand-unused in the self-test; the planted pair prefixes.

## Lock, self-test, gate
- `verifier_lock.py write` (35 files) then `check` -> `verifier_lock: pass` rc 0.
- `gate.py --self-test`: `controls: 295 failed as expected of 295`, exit=0. `gate.py`: `4194 passed, 0 failed of 4194`, exit=0.
