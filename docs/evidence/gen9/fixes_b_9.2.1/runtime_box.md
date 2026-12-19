# T9.1.c1 runtime_box fixes: red-then-green controls (9.2.1)

Spec: docs/evidence/gen9/tool_overview_9.2.1/thinker/runtime_box.md:12-20,:23; public_route_peers.md:10 (audit_public;
scratch path per expert ruling: `vv_inputs.phase_run_dir()/"audit_selftest"`, not a phase-free hard-coded path).
Base: HEAD 3e83b94b0. HEAD copies: `git show HEAD:tools/<x>.py` into scratch `head/tools/` (REPO there = the scratch
dir, no plan, no config; config passed by `--config` where the case needs one).
Control scripts (kept in scripts/ beside this file, moved there from scratch in T9.1.c7): `ctl_cli.sh <tooldir>
<config>`; `trace_scratch.py <tooldir> <mod> --self-test` (traces `Path.mkdir` under `.run`, prints each dir made and
whether it exists after); `import_opens.py` (audit hook on `open` during import); `show_aud.py <tooldir>`,
`show_out.py <tooldir>` (audit_public SELFTEST_DIR, msvc_fixtures DEFAULT_OUT at import).

## vv_inputs
- `vv_inputs.py --help --config nonexist.json`: HEAD rc 2 `config missing: nonexist.json` (loads first) -> new rc 0, docstring printed (8 lines), no load.
- `vv_inputs.py --config <cfg> --bogus`: HEAD rc 0, 13 lines printed (argument ignored) -> new rc 2 `vv_inputs: unknown argument --bogus; usage: vv_inputs.py [--config PATH]`.
- `vv_inputs.py --config <cfg>`: lines not matching `^key: (ok|null)$`: HEAD 13 of 13 (values printed) -> new 0 of 13, rc 0.
- `phase_run_dir()`: byte_compare._phase_run_dir body moved as is; reads PHASE_PLAN.md only.
- Wrong accept caught by: the `non_ok_null` count (a value leaking back gives > 0); `--help` with a missing config (a load before help gives rc 2).

## byte_compare
- `_phase_run_dir = vv_inputs.phase_run_dir` (alias; gate.py:489 patch target kept). gate self-test 295/295 and gate 4194/4194 exercise the patched path in lanes.
- `byte_compare.py --help`: HEAD 17 lines, no `Exit:` line -> new 38 lines, `Exit:` line present, rc 0.
- Wrong accept caught by: the Exit-line count; a broken alias fails gate import (`RUN_LOCK = byte_compare._phase_run_dir()`).

## Self-test scratch moves (trace_scratch.py, dir made / exists after)
- xbe_info `--self-test`: HEAD made `.run/1.1/xbe_selftest` -> new made `.run/9.2.1/xbe_selftest`, gone after, no `.run/1.1`; rc 0.
- pe_info `--self-test`: HEAD made `.run/1.2/pe_selftest` -> new `.run/9.2.1/pe_selftest`, gone after; rc 0.
- pdb_info `--self-test`: HEAD `.run/1.2/pdb_selftest` -> new `.run/9.2.1/pdb_selftest`, gone after; rc 0.
- pdb_info `--self-test --fallback`: HEAD `.run/1.2/pdb_selftest`, `.run/1.2/pdb_fallback` -> new `.run/9.2.1/pdb_selftest`, `.run/9.2.1/pdb_fallback`, both gone after; rc 0 (clang-cl present).
- audit_public `--self-test` (via run.sh): new made `.run/9.2.1/audit_selftest`, gone after; PASS 289 of 289, rc 0. HEAD copy import: `SELFTEST_DIR = .run/1.1/audit_selftest`; new in repo `.run/9.2.1/audit_selftest`; new in a no-plan tree `.run/audit_selftest`.
- msvc_fixtures `DEFAULT_OUT` (refactor, no behaviour change intended): new in repo `.run/9.2.1/fixtures`; new in a no-plan tree `.run/fixtures` (= HEAD's no-plan branch, HEAD copy shows `.run/fixtures`).
- HEAD copies of xbe_info/pe_info/pdb_info (non-fallback) report 1 self-test failure in scratch (rc 2 on the synthetic run: no config under the scratch REPO); not a path effect.
- Wrong accept caught by: the trace (a hard-coded phase shows as `.run/1.x/...`; a dir left behind shows `exists_after=True`).

## audit_public import (pre-commit hook)
- `import_opens.py tools audit_public`: files opened at import = `phase-ends/current/PHASE_PLAN.md` only; `local_paths.json read: False`. HEAD: none opened. vv_inputs top level defines constants only; config is read in `load_config`.

## coff_info
- `coff_info.py nonexist_dir/none.obj`: HEAD rc 1 `FileNotFoundError` traceback -> new rc 2 `coff_info: REFUSED obj not found: nonexist_dir/none.obj`.
- `coff_info.py <a directory>` (unreadable): HEAD rc 1 `PermissionError` traceback -> new rc 2 REFUSED line.
- `--help`: HEAD 11 lines, no `Exit:` -> new 24 lines with `Exit:`. Docstring exit-2 list gains `obj missing or unreadable`.
- Wrong accept caught by: rc 2 plus the REFUSED text (a traceback gives rc 1).

## pdb_types
- `--help`: HEAD 18 lines, no `Exit 0 found` -> new 37 lines with it, rc 0.

## Lock, self-test, gate
- `verifier_lock.py write`: 35 files; changed lines: audit_public, byte_compare, coff_info, pdb_info, pdb_types, pe_info, vv_inputs, xbe_info. `check`: pass, rc 0.
- `gate.py --self-test`: `controls: 295 failed as expected of 295`, exit=0.
- `gate.py`: `4194 passed, 0 failed of 4194`, exit=0.
