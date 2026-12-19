# Fixes A 9.2.1 T7.c7: evidence_census
Verdicts: docs/evidence/gen9/tool_overview_9.2.1/thinker/evidence_census_new_tools.md (items :5-14, order :69-76). Counts only (D46).

## progress (:5) doc row
- docs/ops/tools.md progress row: default run writes docs/progress.md + docs/function_map.{md,svg}; `--last`, `--self-test` write no doc. progress.py untouched (release-listed).

## function_map (:6) known-bad run, no code change
- `PY tools/function_map.py --check --last <absent path>` rc 2, stderr `function_map: REFUSED <path> absent (run PY tools/gate.py)` (stdout empty).
- C0563: function_map line deleted; inclone and clone-rebuild lines kept.

## cited_ids (:7) fix + slash pairs (:59)
- First step, slash pairs (`<id>/<id>`, scan set, read-only count): 136; 56 hold a colliding T/I/P/X id (explicit-form rule still applies); 3 are MSVC codes (DIAG_RE); the other 77 resolve on both sides. So both ids now count (SLASH_RE/SLASH_NEXT_RE, twin of RANGE_RE).
- Red: scratch git tree, docs/ops/new.md untracked holding a dangling id. HEAD cited_ids `--root <tree>` rc 1 (scratch lacks NOT_CITATIONS files), no untracked line; new rc 1, only diff `untracked, not scanned: 1 docs/ops/new.md (git add -N to include)`.
- `--control` rc 0, new case `control untracked: caught`.
- Real tree `PY tools/cited_ids.py` rc 0: `dangling ids: 0`, `citations total: 12538` (was 12377; slash pairs), no untracked line.
- `--help` rc 0, 57 lines (over H's 40 before and after; help form not in the verdict).
- C0497: cited_ids line deleted.

## readability_census (:8) fix
- Red: HEAD copy (exec'd as tools/readability_census.py) `--label zz-c7`, no --out: rc 0, wrote docs/evidence/readability.md (sha 7658547ebce8 -> ddff1b90cb20, section added); restored from a copy, `git status` clean.
- New `--label zz-c7`: rc 2 `REFUSED --label needs --out: --out .run/<phase>/<file> (by-close census, docs/evidence/gen8/readability_by_close.md) or --out docs/evidence/readability.md`.
- New `--out <scratch>` alone: rc 2 `REFUSED --out writes only a --label section; add --label NAME`.
- Known-good `--label zz-c7 --out <scratch r.md>` (scratch, deleted): rc 0, section to scratch; tracked doc sha unchanged (7658547ebce8).
- `--self-test`: rc 0, `controls: 38 failed as expected of 38` (new: both refusals, tracked doc unchanged).
- `--help` rc 0, 37 lines (docstring as description; help on --label, --out, --self-test). Doc header and tools.md row name `--out`.
- C0558: readability line deleted (flag_census line kept, not this area).

## plan_draft/md2html (:10), plan_squares (:11) usage guard
- Red (HEAD): `md2html.py --help` rc 1 IndexError; `md2html.py a.md` rc 1 IndexError; `plan_squares.py` (no arg) rc 1 IndexError; `plan_squares.py --help` rc 1 FileNotFoundError.
- New: `md2html.py a.md`, `-x b c` rc 2, stderr the usage line; `plan_squares.py` with none, `-x`, `a b` rc 2, usage line; `-h/--help` rc 0 (docstring: usage, exit codes, file written; 5 and 6 lines).
- Known-good: `md2html.py <plan> <scratch>.html plan` rc 0 `wrote ...: 152 blocks`; `plan_squares.py <plan>` rc 0.
- plan_squares.py docstring and pa3_issues.md (3.32.12 cause line) cite `planview.ts dialogFault` and `plan_edit.py lint` by name, no line ranges. md2html keep condition names 3.32.9 and 3.32.12.

## plan_draft/plan_fields, plan_split, plan_samewords (:12-14) retired
- Moved (plain mv) to docs/retired/{plan_fields,plan_split,plan_samewords}.py; tools.md rows dropped; tools_history.md plan_draft row narrowed + one line each; pa3_issues.md 3.36.13 evidence line reworded (plan_split's 1200 cite), same commit.
- `git grep -n -w` for the three names outside retired/records: only the reworded pa3_issues.md line. `PY tools/cited_ids.py` rc 0, `dangling ids: 0`.

## xdk_report (:9) kept, untouched.
