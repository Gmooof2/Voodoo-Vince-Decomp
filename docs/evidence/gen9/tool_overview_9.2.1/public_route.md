# Tool overview 9.2.1: public route (T6.c4)
- Area: public route. Tools (6): export_public, public_walk, pub_vv, audit_public, inclone, backup_check. Date 2026-12-18.
- Gathered: `PY tools/<t>.py --help` for export_public, pub_vv, audit_public, backup_check (scratch script, rc + output kept
  until hand-back); public_walk and inclone not run (import side effect, below); `PY tools/backup_check.py` run once (rc 0,
  `backup: lagging within grace`, 7 unpushed, 0.2 h); callers by `grep -rnE "\b<t>(\.py)?\b"` over tools/ tests/ githooks/
  docs/ops/ docs/matching/ HOW_WE_WORK.md .claude/skills/ .claude/agents/; card `PY tools/card.py slice expert`; module-level
  side effects by an ast scan of top-level calls. PY = the project Python (HOW_WE_WORK.md).
- Counts: 6 blocks; `--help` run 4, not run 2; stale-doc findings 7; LISTED 1 (audit_public); release-list 2.

### export_public — `tools/export_public.py`
- purpose: one-commit public repo from git objects at a rev (never the working copy), overlay applied, verifier re-pinned; the
  cut step of public_walk.
- in/out: `--commit REV --out DIR [--author "Name <email>"] [--parent-repo DIR --parent REV]` (help rc 0). Reads
  export/allowlist.txt and export/overlay/** at REV (:25-31), the parent repo read-only; writes DIR (absent or empty; in-repo only
  under .run/). Exit 0 ok, 2 refusal (`export_public: REFUSED <why>`; a refusal after writing empties DIR). Argparse errors
  become refusals (Parser.error, :79-81).
- callers: tools: public_walk.py:473 (cut), public_walk.py:1163-1164 (guard-ctl imports it in-process), name_scan.py:52,
  :567-574, :694 (imports select/ALLOWLIST/OVERLAY/denied/Refuse); hooks: none; gate controls: none; docs: tools.md:39,
  :381-386, public_route.md (4 hits); docs/ops 31 hits total.
- overlaps: name_scan reuses its selection (import, not a copy); none duplicating.
- traps: C0497 (`--author` required; misread; mostly settled, cookbook_sort_9.2.1.md:132-135).
- docs/help: `--help` rc 0. stale: (1) `--author` is optional in argparse (:495) and in `--help` usage, required in code
  (:452-453 `--author is required`) and in the docstring CLI line (:3); tools.md:39 row omits `--author` and `--parent*`
  (the C0497 misread source).
- lock: release-list (export/release_list.txt:9).
- spans: `tools/export_public.py:1-12` (docstring contract), `:25-72` (ALLOWLIST, OVERLAY, OVERLAY_FILES, DENY, REPIN_MAY_DIFFER,
  CLOSURE_EXEMPT), `:100-215` (denied, tree_at, select, listed_at, plan_files), `:257-373` (closure_gaps, out_checks, repin),
  `:419-507` (resolve_parent, export, main).
- notes: does not ship (not on the allowlist, :11); its guards are controlled only from public_walk guard-ctl (tools.md:386).

### public_walk — `tools/public_walk.py`
- purpose: the whole public re-cut route: cut (export + figures + marks), post, clone, walk (SETUP steps in a clean clone),
  land/undo into `<game_dir>/public`, plus controls (guard-ctl, walk-ctl, ctl, figures --self-test) and `values`.
- in/out: subcommand dispatch, no argparse (:1532-1574): `cut <rev> [--replace]`, `post`, `clone`, `walk [step]
  [--stop-before S]`, `land [--undo]`, `walk-ctl`, `ctl`, `values <tree|export>`, `guard-ctl`, `figures [DIR|--self-test]`;
  contract in the docstring (:2-71). Reads config/local_paths.json at import (:76); writes `<game_dir>/public-<PHASE>`,
  `public-clone-<PHASE>`, the export's `vv-walk/` marks, docs/ops/public_walked.txt (:105, :1543-1548), logs under
  `.run/<PHASE>/public_walk/`. Exit 0/1 (mismatch or figures FAIL)/2 (refusal) per subcommand (docstring).
- callers: tools: inclone.py:33 (imports V, red, run, rm), journal_blank.py:8 (imports V, RX, cfg), readability_census.py:8
  (doc mention); hooks: none; gate controls: none (guard-ctl is its own control set); docs: tools.md:111, :386, :504,
  public_route.md (16 hits), docs/ops/validation/gen9.md:95; docs/ops 88 hits total.
- overlaps: inclone (redaction reused by import, one routine); export_public (called); function_map --check (called at :466);
  backup_check none.
- traps: C0575 (figures passes a stale relink object count; misbehaved; open, cookbook_sort_9.2.1.md:127-129); C0564
  (mkdir `.run/<PHASE>/public_walk/walk` at import; misbehaved; open, :168-171).
- docs/help: no --help run: importing it runs `LOGS.mkdir` under `.run/9.1/` (:75, :102-103) and reads the config (:76), a write
  outside this task's scope; `-h/--help` prints `__doc__` (:1533-1535), read in source instead. stale: (2) PHASE = "9.1"
  (:73) while the open phase is 9.2.1: HERE (:75) and every `<game_dir>` set name follow it, so guard-ctl wrote a closed phase's
  folder (docs/ops/validation/gen9.md:95, `it created 9.1/public_walk/walk`); the same file derives the phase from the plan for
  its timing label only (:1561-1565); (3) docstring :3 sends results to docs/ops/validation/gen8.md, docs/ops/validation.md:5
  says gen9.md; (4) tools.md:111 `<step>` hides the non-step subcommands (values, guard-ctl, figures, ctl).
- lock: release-list (export/release_list.txt:12).
- spans: `tools/public_walk.py:2-71` (contract), `:73-104` (PHASE, HERE, cfg, GD, PARENT, PUBLIC_URL, AUTHOR, LOGS mkdir),
  `:108-145` (_vals, red), `:146-181` (run: stream vs buffered), `:215-240` (prune), `:344-440` (land), `:441-520` (cut,
  cut_finish), `:646-700` (STEPS, PROMISES), `:720-830` (walk, record_walk, walk_ctl), `:920-1277` (guard_ctl),
  `:1385-1473` (figures; C0575 site :1402), `:1532-1574` (dispatch).
- notes: 1,574 lines, 93 KB: largest file in the area; `Set PHASE and AUTHOR for a new release` (:71) is a hand step each cut,
  and the lag it allows is the gen9.md:95 defect; PARENT is set at run time from public_state (:82, :272).

### pub_vv — `tools/pub_vv.py`
- purpose: the peer protocol v5 PUB-VV copy step: publishes a fixed file list from HEAD with local paths labelled, writes
  MANIFEST.json, refreshes the local file's `gaps` from docs/ops/peer_gaps.md. Only PUB-VV writer.
- in/out: `[--root R] [--pub P] [--local L] [--self-test]` (help rc 0; env PUB_VV_ROOT/DIR/LOCAL). Reads config/peer_local.json,
  config/local_paths.json (leak check), `git show HEAD:<path>`; writes PUB-VV/* and MANIFEST.json, the local file's `gaps`.
  Exit 0 written, 2 refused (nothing written), 1 self-test failed (docstring :9-13).
- callers: tools: peer_doc.py:33 (doc mention), inclone.py:262 (comment); hooks: none; gate controls: none; docs: card
  (binding D132 line), HOW_WE_WORK.md (1), tools.md:110, :506-509; docs/ops 18 hits.
- overlaps: none (inclone and public_walk redact for the public route; pub_vv labels for the peer route: different value
  sources, peer_local.json labels vs local_paths.json).
- traps: none.
- docs/help: `--help` rc 0. stale: (5) `--help` gives no text for any option (:265-268); the meaning sits in the docstring only,
  which `--help` does not print (description = first line, :264); tools.md:110 omits `--self-test`. FILES (:21-29): all 7
  sources exist (checked).
- lock: neither.
- spans: `tools/pub_vv.py:1-14` (contract), `:19-46` (FILES, phase_run_dir), `:54-131` (forms, labels, leak needles, gaps),
  `:133-182` (run, guarded), `:183-253` (self_test), `:263-276` (main).
- notes: phase_run_dir (:37-45) is one of several copies (Observations).

### audit_public — `tools/audit_public.py`
- purpose: public firewall audit of worktree, staged, history, ranges or paths: forbidden hashes, magic, oversize, toolchain,
  text runs, private values (address, boot-folder, original-install), user-path and binary in a PUBLIC_TREE tree.
- in/out: `[--worktree|--staged|--history|--range OLD..NEW|--paths P...]`, `[--cache FILE [--warm]]`, `--self-test`,
  `--public-ci` (help rc 0, prints `__doc__`, :882-884). Reads the manifest + config/check.*.sha, local config, the accept lists
  config/audit_address_accepted.txt, config/audit_private_accepted.txt; writes only the opt-in cache FILE and self-test scratch.
  Exit 0 clean, 1 offenders, 2 refusal.
- callers: tools: gate.py:302 (import), :667 (lane), :681-701; gate_controls.py:25 and 123 hits (lane controls :254-278,
  :859-876, :1351-1356); public_walk.py (11 hits, post/clone/land re-check); verifier_lock.py (3); hooks: githooks/pre-commit:25
  (`--staged`), pre-push:52 (`--range`), commit-msg:32 (`--paths` on the message); docs: tools.md:19, :276, :376-379;
  docs/ops 148 hits.
- overlaps: name_scan and public_walk `values` also hunt private values over a tree (labels only); audit_public is the gate/hook
  one.
- traps: none.
- docs/help: `--help` rc 0 (after _route_pin, :879-884, which is pure). stale: (6) self-test scratch is fixed at
  `.run/1.1/audit_selftest/` (SELFTEST_DIR :68, help line :4), not the open phase's folder (house rule §6, no phase scratch by a
  fixed path); tools.md:19 row omits `--paths`, `--range`, `--public-ci`, `--cache/--warm` (the help covers them).
- lock: LISTED (tools/verifier_lock.py:44).
- spans: `tools/audit_public.py:1-49` (contract), `:64-116` (paths, regexes), `:196-216` (classify), `:311-337` (iter_scope),
  `:395-486` (value rules, _verdict), `:518-643` (pool, audit), `:818-913` (parse, public_ci, _route_pin, main),
  `:969-` (self_test).
- notes: 1,471 lines, 81 KB; any change is a LISTED re-pin.

### inclone — `tools/inclone.py`
- purpose: run one command in a private clone (or `.`) with every config value and remote URL redacted; make a venv, write a
  clone's config, leak-check paths, drop folders it made and marked.
- in/out: `[--venv NAME] <clone> -- <cmd...>`, `config <clone> [--ghidra NAME]`, `venv NAME`, `drop NAME...`,
  `leakcheck PATH...`, `--control` (dispatch :371-378, no argparse; contract :2-29). Reads local config via public_walk, git
  remotes; writes under `<game_dir>` (venv, config, marks), deletes on `drop`. Exit = the command's (run), 0/1 (leakcheck, drop),
  127 cannot run (:130-132).
- callers: tools: public_walk.py:200, :1532 (comments only); hooks: none; gate controls: none; docs: tools.md:52, setup.md steps
  2, 4, 8 (per tools.md:52); docs/ops 42 hits.
- overlaps: public_walk (shares V/red/run by import, :33); journal_blank (same V/RX for journal text).
- traps: C0563 (output buffered, pa_guard sees no PROGRESS; misbehaved, low; open, cookbook_sort_9.2.1.md:165-167): confirmed,
  do_run calls `pw.run(d, *cmd, env=env)` without `stream=True` (:128; stream exists at public_walk.py:158-170).
- docs/help: no --help run: `import public_walk` (:33) runs its import mkdir under `.run/9.1/` (public_walk.py:102-103);
  `-h/--help` and no args print `__doc__` (:372-374), read in source. stale: (7) tools.md:52 omits `--control`.
- lock: neither.
- spans: `tools/inclone.py:1-39` (contract, import), `:42-86` (remote_urls, mask, rn, out), `:87-136` (clone_dir, venv_py,
  leaks, do_run), `:137-239` (config, venv, drop, leakcheck), `:240-370` (controls), `:371-382` (main).
- notes: inherits public_walk's import side effect and its stale PHASE folder.

### backup_check — `tools/backup_check.py`
- purpose: read-only check that HEAD is on origin's `backup` branch (asks the remote via ls-remote); session check.
- in/out: `[--repo DIR] [--remote origin] [--branch backup] [--grace-h 2]` (help rc 0). Reads git only; may `git fetch` the
  backup branch when the remote commit is unknown locally (:35-38). Exit 0 parity or lag within grace, 1 stale, 2 cannot tell.
- callers: tools: none; hooks: none; gate controls: none; docs: card (Session checks), docs/ops/INDEX.md "Session checks",
  public_route.md:176, HOW_WE_WORK.md (1); docs/ops 21 hits.
- overlaps: none.
- traps: none.
- docs/help: `--help` rc 0. stale: none found (docstring :1 says Read-only, but :36 fetches; a fetch writes only refs/objects,
  not the tree: weigh, not a mismatch).
- lock: neither.
- spans: `tools/backup_check.py:1-55` (whole tool).
- notes: run once this session: rc 0, `unpushed 7 commit(s), oldest 0.2 h old (grace 2 h)`.

## Observations
- Phase scratch by a fixed path, three places: public_walk PHASE "9.1" (:73) drives HERE and every `<game_dir>` set name and
  mkdirs at import (:102-103), so guard-ctl wrote `.run/9.1/` in 9.2.1 (gen9.md:95); audit_public self-test `.run/1.1/` (:68).
  Fix candidate: derive the phase from the plan as public_walk already does for timing (:1561-1565); the public set names
  may stay a hand-set release constant, but HERE should not.
- `.run/<phase>` derivation is copied at least 6 times (pub_vv.py:37, inclone.py:262, cited_ids.py:358, byte_compare.py:39,
  delink.py:80, build.phase_id :184): merge candidate (one helper), outside this area's six.
- inclone C0563 still open (:128 buffered); one-argument fix (`stream=True`) already exists in public_walk.run.
- export_public `--author` optional in the parser, required in code: make it `required=True` (:495) and the C0497 misread goes.
- public_walk docstring :3 points at gen8.md; tools.md rows for public_walk, audit_public, pub_vv, inclone list fewer forms than
  their help.
- No retirement candidate: every tool has a live caller (hooks, gate, card session checks, or the cut route).
- No Project Architect tool defect seen in this area (no PA3 tool is a caller of these six).
