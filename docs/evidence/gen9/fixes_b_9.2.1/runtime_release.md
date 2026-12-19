# T9.1.c6 runtime release fixes: red-then-green controls (9.2.1)

Spec: docs/evidence/gen9/tool_overview_9.2.1/thinker/runtime_box.md:6-7, :9, :35; matching.md:21; T7 summary :32.
Base: HEAD 192de8b92. No socket opened anywhere (D83): every control is a self-test, a planted config with
`socket.create_connection` and `identify` stubbed, or a git-object check in a private index.
Control scripts (scratch, deleted by T9.1.c6; not kept): `plant.py <xbdm_probe copy>` (copies the real config into
scratch with `xbox_ip` = three TEST-NET addresses, points `vv_inputs.CONFIG` at it, runs `main(["--identify"])`);
`mutant.py` (new self-test with HEAD's `_configured_host` body); `closure.py` (export_public `plan_files` +
`closure_gaps` on trees written from a private `GIT_INDEX_FILE`; nothing exported).

## xbdm_probe `_configured_host`
- `plant.py head/xbdm_probe.py`: HEAD prints `ACCEPTED: identify would contact 3 candidates`, rc 0.
- `plant.py tools/xbdm_probe.py`: new stderr `xbdm_probe: REFUSED xbox_ip must be null, one address, or two candidates
  for --identify`, rc 2 (the tool's refusal code).
- Self-test case `three xbox_ip entries refused` (asserts the exact message): `xbdm_probe.py --self-test` 60 passed,
  0 failed, rc 0. What catches a wrong accept: `mutant.py` (HEAD body under the new self-test) prints
  `FAIL self-test three xbox_ip entries refused: got 'accepted', want 'Refusal'`, 59 passed 1 failed, rc 1.

## --help (xbdm_probe, xbdm_deploy)
- HEAD: first docstring line only (probe 17 lines, deploy 15); `--help | grep -c "Exit: 0 pass"` 0 for both.
- New (check_env.py:122 form, RawDescriptionHelpFormatter): probe 35 lines, deploy 33; grep count 1 for both.
  A wrong form (first line only) gives 0 again.
- `xbdm_deploy.py --self-test`: 104 passed, 0 failed, rc 0 (guard logic unchanged; diff is the help line and comments).

## xbdm_deploy OPEN (T3) comments
- :43 GCHUNK and :48-49 number form: answered by docs/ops/runtime.md T5.1 live (sendfile + getfile readback sha1 ==
  source at the dashboard), comments now state that result.
- :227 drivelist reply shape: not answered (the record gives letters `DTUSVAPQR` while a title runs, not 200 vs 202);
  left as written.

## Release list
- tools/xbdm_probe.py and tools/xbdm_deploy.py added to export/release_list.txt in the same commit as their edits.

## xbe_pristine retirement
- Final run recorded before this task: docs/ops/validation/gen9.md:181 (pristine yes). File deleted; last at d041eaa01.
- `closure.py`, entry kept (new tree + HEAD's export/allowlist.txt): `REFUSED allowlist: tools/xbe_pristine.py absent
  at the commit`. Entry gone (new tree): plan 2233 files (HEAD 2234), xbe_pristine not shipped, closure gaps 1 =
  `tools/delink.py: tools/recut.py`, present at HEAD too (not this change).
- Stale overlay SETUP.md mention (new tree + HEAD's SETUP.md): closure does not flag it (the reference is to a path
  absent at the rev). The catch is the grep: `git ls-files` minus phase-ends/, docs/retired/, docs/evidence/,
  `grep -n xbe_pristine`; after this change the hits left are history records (journal, validation/gen1.md),
  PROJECT_CONTEXT.md:139 (never edited), cookbook/C0002.md:10, C0564.md:20, tools/audit_public.py:117 comment,
  docs/ops/tools.md:128, docs/ops/INDEX.md:184, docs/ops/inputs.md:103 (dated record, header marked retired).
- `PY tools/gap_scan.py`: rc 0, `0 unlisted`.

## allowlist comments
- :9 no longer names match_finish.sh (`match_finish_batch (needs commit_task.sh)`); :12 gate_golden line removed.
