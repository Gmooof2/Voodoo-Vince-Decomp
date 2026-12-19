# T9.1.c2 — public route and commit-msg fixes: controls and checks
Spec: docs/evidence/gen9/tool_overview_9.2.1/thinker/public_route_peers.md:7, :11, :20-25; hooks.md:9-12.
HEAD copies: `git show HEAD:<path>` into scratch (deleted). Commits: 3e83b94b0 (a, b), then the T9.1.c2 commit holding
the rest. Each item: command · HEAD-copy result · new result · what catches a wrong accept.
Control scripts (scripts/ beside this file, moved from scratch in T9.1.c7; HEAD copies and scratch under the cwd):
`ctl_ab.py` (a, b), `ctl_fig_teeth.py` (c, rule off), `ctl_probe.py` (commit-msg probe), `ctl_values.py` (values
forms), `screen_row.py` (screen guard-ctl row).

## public_walk a — import writes nothing
- Command: scratch layout (tools/public_walk.py, config, a plan naming phase 7.7); `PY tools/public_walk.py --help`
  and `import public_walk`; count what appears under the layout's `.run`.
- HEAD: both create 3 entries, `.run/9.1/public_walk/walk`. New: both create 0.
- Wrong accept caught by: the count itself (any mkdir at import shows); screen `closed_run` would show a `.run/9.1/`.
- Writers now make their folder: run() before a named log, ctl() before name_scan's rows file, walk_ctl() before the
  move into HERE. guard-ctl, figures --self-test and inclone --control ran green after it.

## public_walk b — HERE under the open phase
- Same layout. HEAD: HERE `.run/9.1/public_walk`. New: `.run/7.7/public_walk` (the plan's phase). PHASE stays `9.1`
  (names the sets; not derived). Lookup as inclone.phase_run_dir (falls back to `.run` with no plan).
- Stray `.run/9.1/` deleted (0 files, only `public_walk/walk`); `.run/8.5/public_walk/` was absent.

## public_walk c — figures live relink_cut rule (C0575)
- Command: `PY tools/public_walk.py figures --self-test`; the teeth run is the same self-test with
  `relink_cut_fail` patched to return None (HEAD has no rule, and no relink param).
- Rule off: `plant relink cut objects +1: rc 0 NO FAIL LINE FAIL stale relink_cut SETUP.md:111`, `5 failed as
  expected of 6`, rc 1. New: `FAIL stale relink_cut SETUP.md:111 stated ... 525 objects, ... source ... 526 objects,
  126s (relink.py cut)`, `6 failed as expected of 6, clean pass`, rc 0.
- Wrong accept caught by: the sixth plant keeps SETUP and the facts in agreement (the C0575 failure mode: both stale
  together), so only the live-line rule can fail it; the clean copy must still pass.
- Wiring: `figures(..., relink=_LAST)` default runs `relink.py cut` in the repo (cut via cut_finish, standalone
  `figures`); recheck_real passes relink=None (land); guard-ctl's fig fixture and the self-test pass fixed lines.
- Not run live: the 2-minute `relink.py cut` in the working repo (would rewrite derived/relink while lane 1 edits
  locked tools). First live use is the next `cut`.

## public_walk d — run(progress=...)
- run() takes `progress`: None (default) prints the child's PROGRESS line redacted, as before; else progress(k).
- Control: inclone-progress below (the only caller).

## public_walk e — text
- Docstring :3 points at docs/ops/validation.md; :70 states the PHASE/AUTHOR rule.
- docs/ops/public_route.md:7-8 already states the same rule (T7); no edit.

## commit-msg — release-list probe (hooks.md:9-12)
- Command: `public_walk.relist_probe_cases(d, hook)` on one scratch repo (staged src/x.cpp no list names, message with
  no task prefix), run against HEAD's hook copy and the new hook; then guard-ctl.
- HEAD: absent rc 0, comments-only rc 0, missing-object rc 0. New: absent rc 0; comments-only rc 1 `export/
  release_list.txt at HEAD read empty`; missing-object rc 1 `cannot read export/release_list.txt at HEAD`.
- guard-ctl controls: commitmsg-relist-absent, -comments-only, -missing-object (each checks rc and the refusal text).
- Wrong accept caught by: missing-object deletes the list's loose blob, the case `git cat-file -e` read as absent.
- Not built: the exact-revert admission (hooks.md:13-18).

## inclone — heartbeat per child PROGRESS line
- Command: `INCLONE_CTL_WRAP=<HEAD copy> PY tools/inclone.py --control`, then `PY tools/inclone.py --control`.
- HEAD wrapped: `inclone-progress wrapped: heartbeat False, plant leaked False, rc 0: FAIL`, rc 1. New: `heartbeat
  True, plant leaked False, rc 0: ok`, rc 0, all four controls ok.
- Wrong accept caught by: the raw arm, public_walk.run(stream=True) with no progress, prints the planted credential
  URL live (`DID NOT FAIL without the heartbeat`), the overview's rejected form.
- Heartbeat: `PROGRESS: inclone child progress lines <k>`. Not a constant text: pa_guard reads a repeated identical
  PROGRESS text as no sign of life (pa_guard.py:589-601), so a fixed line would turn a long run's row yellow.

## export_public — `--author` required
- Command: `PY tools/export_public.py` (no args) and with `--commit HEAD --out <scratch>`.
- HEAD: `required: --commit, --out` rc 2; with both, `REFUSED --author is required` rc 2 (export()'s check).
  New: `required: --commit, --out, --author` rc 2; with both, `required: --author` rc 2.
- Wrong accept caught by: export()'s own check (:452-453) stays behind the parser.

## screen — guard-ctl row in `gates`
- HEAD `screen.py --help`: gates = gate, self-test. New: + `guard-ctl: PY tools/public_walk.py guard-ctl; rc 0 + line
  ^guard-ctl: (\d+) ok of \1$, N>=1`. `close` keeps gate, self-test only.
- Row run alone through screen.run_rows (not `screen.py gates`: gate rows are lane 1's): `ok guard-ctl rc=0
  guard-ctl: 37 ok of 37`. `screen.py --control`: 14 of 14, rc 0.
- guard-ctl prints `PROGRESS: controls done <k>` after each control (pa_guard's count).

## Checks not judged by the thinker
- values lowercase forms (:52): a stem hit fails nothing: `values` exits 0 always and only `whole hits` counts, and
  neither cut nor walk runs it. Shown: the current drive's git-bash `/x/...` form of game_dir planted in a scratch
  tree gave whole hits 0 (stem hits 1). Fixed: values adds V's path forms per key; same plant whole hits 1; guard-ctl
  control values-gitbash-form.
- C0575 zero-cost source (:53): no. Per-section `cut.complete` `objects <n>` is the object-file count
  (relink.py:434 `delink.write_marker(d, len(files))`; the top marker's n is its hashes.txt lines). But nothing
  refuses a cut stale for the current ranges: relink._read_top (:456-467) and byte_compare.cut_check (:291-308) check
  markers and hashes only, never partition.tsv against recomputed ranges. So the 2-minute live run stays.
- Does cut reach figures (:82): yes, cut() ends `sys.exit(cut_finish(EXP, sha))` (public_walk.py:523 after this
  change, :501 at HEAD) and cut_finish calls `(figs or figures)(exp, rev=sha)` (:535, was :513).

## Doc lines for the docs coder (not edited here)
- docs/ops/tools.md:111 (public_walk row): every subcommand; figures' live relink_cut rule (2 min, off at land);
  guard-ctl 37 controls with the PROGRESS count; values' V forms.
- docs/ops/tools.md:39 (export_public row): `--author` (required), `--parent-repo`, `--parent`.
- docs/ops/tools.md:52 (inclone row): `--control`; the live heartbeat line.
- docs/ops/INDEX.md commit-msg section and the plan `## Interfaces` "githooks/commit-msg": release-list probe by
  `git ls-tree`; comments-only list refuses.
- Screen docs: `gates` group adds guard-ctl.
- cookbook C0563 (inclone hides progress) and C0575 (check relink count before a cut) can be retired or reworded.
