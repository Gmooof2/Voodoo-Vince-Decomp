# Fixes A, matching part 1 (9.2.1 T7.c1)
Verdicts: docs/evidence/gen9/tool_overview_9.2.1/thinker/matching.md:9-25. PY = the card's python.

## 1. match_finish.sh retired (:21) + match_finish_controls sh-* cases dropped (:25)
- before: `PY tools/match_finish_controls.py` rc 0, `controls: 8 as expected of 8` (4 sh-*, 4 batch-*).
- tools/match_finish.sh deleted; sh_case and its loop entry removed; START_HERE.md §4 sh bullet removed (batch bullet
  names the one-row form); tools.md row removed; mentions repointed: match_finish_batch.py docstring :2, :34, _func_why;
  docs/ops/validation.md I7; cookbook C0104 (title + index line), C0135, C0136.
- after: `PY tools/match_finish_controls.py` rc 0, `controls: 4 as expected of 4`; `--help` rc 0, 24 lines;
  `PY tools/cited_ids.py` rc 0.
- left: docs/ops/validation/gen3.md, gen6.md (dated records, not repointed); export/allowlist.txt:9 comment (T9.1).

## 2. match_finish_batch (:23) + batch-listed-dirty (:25)
- docstring: gate `--warm-audit` and LISTED check (exit 1, restored) added; kill-recovery and usage lines condensed to
  keep H: `--help` rc 0, 40 lines (was 44).
- listed_clean message adds `; commit or revert those LISTED files, then re-run`.
- K&R hint, docs/evidence/gen9/fixes_a_9.2.1/scripts/kr_check.py on a K&R body: HEAD copy `Fail: guard of _f: ; before any { (a
  declaration, not a body)`; new adds `; K&R body: guard by hand (FUNCTION/NAME outside #ifdef NON_MATCHING, body
  inside), re-run without this row`.
- batch-listed-dirty, red first: listed_clean patched to `return` (scratch, reverted) -> `batch-listed-dirty: rc=[0, 0]
  committed=[True, True] ... NOT as expected`, `controls: 4 as expected of 5`, rc 1.
- green: `PY tools/match_finish_controls.py` rc 0, `controls: 5 as expected of 5`; listed-dirty runs rc 1 each,
  no commit, restored; lines `gate green on uncommitted LISTED files (1): ...; commit or revert ...`,
  `gate green but last.json has no tree listed_dirty`.
- tools.md rows: batch row adds `--symbols-from FILE`; controls row lists the cases.

## 3. match_one a-j (:9-19); scratch ledgers (scratch, deleted; never the tracked ledger), --workdir t7c1
Old = HEAD 31055489e before the edit; new = this commit.
- a `--task`: old `--task T7.c1` rc 2 `REFUSED --task T<n> or T<n>.<k> required (got 'T7.c1')`, no row; new rc 0,
  row task `T7.c1`; `T7.x1` still rc 2 (refusal names plan id and agent id forms). START_HERE.md §3, tools.md row.
- b size to compare: known-good first, 3 listed rows (two GameOptions members, _LocString_GetStringID) rc 0 each,
  PASS bytes. Known-bad `_inflate` 0x0003932A on an un-guarded --src copy: old rc 0 `PASS bytes: match (masked 0)`;
  new rc 1 `FAIL bytes: REFUSED extent of _inflate 0x367 != listed size 0x32F; if the build is right: a trailing jump
  table in the cut symbol (C0070)`. Deviation: rc 1 counted fail (the gate's bytes verdict is a fail), not rc 2:
  rc 2 would leave every size-changing failed attempt uncounted (seen: a `--control "/O1 /Oy-"` run, 0x25 != 0x22).
- c last line: `not a match claim: pin_rows and relink are not run here; the gate decides (coders: precheck first)`.
- d/e: --src copy holding only inflate.c plus `#include "t7c1_missing.h"`: old rc 1 `FAIL build: ... ['C1083']`, no
  cl text, a counted attempt row; new rc 2 `match_one: REFUSED build: C1083: --src must be a full copy of src/
  (headers too); not counted, the same source may be re-run`, cl's last lines printed (`fatal error C1083: Cannot
  open include file`); the same source re-run: rc 2 again, no resubmission refusal.
- f: `--control "/O1 /Oy-"` from Git Bash: old rc 2 with a row, opt `C:/Program Files/Git/O1 /Oy-`; new rc 2
  `REFUSED --control 'C:/Program Files/Git/O1 /Oy-': Git Bash rewrote the flags: prefix this command with
  MSYS_NO_PATHCONV=1`, rows added 0; with MSYS_NO_PATHCONV=1 the control runs (rc 1, objdiff 68.3).
- g: SKIPPED, not reproduced. Three-symbol `while read` loops (mangled, qualified, piped `cat |`, plain and
  --listing) on old code: 3 of 3 runs, 3 rows, all rc 0. A CRLF symbol file reproduces C0539's symptom exactly
  (3 rows rc 2, va null, symbol ending `\r`). fd 0 fix not applied; C0539 trap line kept.
- h: guarded `_inflate` on src: old `REFUSED bytes: symbol _inflate not defined in <W>inflate.obj`; new adds `; row
  still under #ifdef NON_MATCHING? un-guard it in a --src copy`, rc 2.
- i: `--table --ledger <empty scratch>`: old rc 1 `FAIL 4194 of 4194 matched symbols unledgered ...; table not
  written`; new rc 1, same plus `; after a re-cut rename: match_one --symbol <new name> --task T<n> per name listed`.
- j: epilog (forms, exits, files written, refusals), help= on --symbol/--src/--config: `--help` rc 0, 35 lines.
- traps trimmed: C0546 (match_one --task clause), C0551 (--task sentence), C0558 (re-ledger bullet), C0571 (extent
  bullet; K&R bullet, the batch fix of section 2), C0519 (cl codes line), C0542 (C1083 line), C0555 (MSYS line),
  C0486 (not-defined line). `PY tools/cited_ids.py` rc 0.
