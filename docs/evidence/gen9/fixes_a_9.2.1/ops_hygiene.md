# Fixes A 9.2.1 T7.c4: ops_hygiene
Verdicts: docs/evidence/gen9/tool_overview_9.2.1/thinker/ops_hygiene.md (order :35-41). Counts only (D46).

## gate_golden (:8) retired
- `git rm tools/gate_golden.py`; row docs/ops/tools.md:45 dropped; one line in docs/retired/tools_history.md.
- Left: tools/gate.py:164, :951 comments (LISTED, T9.1 per :38); export/allowlist.txt:12 comment (release-listed,
  T9.1); dated records (validation/gen5.md, gate_marker.md:48, cookbook/gen7) unchanged; cookbook/C0439.md:9 names
  it (expert's call).

## eol_fix (:13, R-b, R1493)
- Control case added: crlf/mixed staged once at their CRLF size (C0499 setup); after apply no ` M` row for them and
  `git diff --cached --name-only` empty.
- RED (old apply, new case): `PY tools/eol_fix.py --control` rc 1, `controls: 8 held of 9`, the C0499 case FAILED.
- GREEN: `apply()` runs `git add --renormalize` on exactly the written paths (`:(literal)`, pathspec-file-nul) and
  compares `git diff --cached --name-only` before/after (FAIL line with the command, rc 1). `--control` rc 0
  `controls: 9 held of 9; mutation: 1 failed as expected of 1` (two runs; one earlier run read `real repo ... FAILED`
  while parallel coders were changing the shared tree, then held twice).
- Text: :6, HELP, description, `--apply` help now R1493 (agent only when the dry run shows no DIFFERS and no LISTED
  path, then dry re-run to 0); HELP drops "no index update". tools.md row cites R1493 (was R1489/R1293);
  cookbook C0498:12, C0564:11 stale "developer only, R1293" reworded.
- Dry run rc 0 `0 to rewrite`; `--help` rc 0, 33 lines.

## journal_blank (:14, argparse only; SCRATCH waits for R-d)
- Control (.run scratch script): a plant file holding one config value form, then `journal_blank.py <plant> --chek`.
- RED (old): rc 1 `FileNotFoundError ... '--chek'`, plant rewritten: True.
- GREEN (argparse `--check`, `--self-test`, `PATH...`): rc 2 `journal_blank.py: error: unrecognized arguments:
  --chek`, plant rewritten: False; known-good `--check <plant>` rc 1 `1 hits in 1 files (check)`.
- `--self-test` rc 0 `5 ok of 5`; `--help` rc 0, 16 lines (docstring gains writes and exit lines).
- Note: `--check` over the real journal reads `1273 hits in 38 files` rc 1 (pre-existing; nothing written).
- tools.md row: `[--check] [PATH...] | --self-test`.

## timing (:15), astra_review (:16) rows (doc only; files LISTED / release-listed untouched)
- timing row: `run|summary|add|--self-test [DIR]`.
- astra_review row: `run --kind K`; the case count dropped (`--control` cases).

## pa3_hotfix six scripts (:17-22, R-c) retired
- Deleted run.sh, astdiff.py, equiv.py, fullpass.py, manifest_check.py, manifest_install.py; tools.md rows dropped;
  README.md kept (pub_vv publishes it), its recipe (:10-22) replaced by one line naming ee45f792f; six
  tools_history lines. `git grep` for the six names outside dated records: 0.

## pa3_hotfix/status.py -> tools/pa3_update_check.py (:23)
- Before the move: `PY tools/pa3_hotfix/status.py` rc 0 (hotfix marker absent, as expected; no FAIL).
- Moved (rename in one commit); `traps()` and `--tree` kept; PROVEN, `--root` and the hotfix half dropped; prints
  `pa3 update check: ok` when no FAIL; exit 0/1.
- Known-bad: `--tree <scratch>` with a commit_task.sh lacking the line and one `*.yours`: 2 FAIL lines, rc 1.
- Known-good: `PY tools/pa3_update_check.py` rc 0 `pa3 update check: ok`; `--help` rc 0, 14 lines.
- Same commit: HOW_WE_WORK.md:73 Session checks (card check rc 0, 9959/10000), docs/ops/INDEX.md:13-14,
  restore.md:42, tools.md row (after pa3_update), pa3_issues.md :11 and :27 live lines (dated entries unchanged).
