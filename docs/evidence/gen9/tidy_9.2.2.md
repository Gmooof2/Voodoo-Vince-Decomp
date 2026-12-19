# Phase 9.2.2 T1: tidy-up and start (2026-12-18)

Tree: HEAD 66a051cae at start. Commands: docs/ops/INDEX.md "Tidy-up". Figures: docs/ops/validation/gen9.md
"9.2.2 Start" and "9.2.2 Tidy". Scratch logs are named by their run.sh name only.

## Start

- Staged at start: docs/PHASE_HISTORY.md (the 9.2.1 close's rebuild). `phaseend_index.py history` re-run: same bytes.
  Committed alone as 624f8753d; index empty after (R1402). phase-ends/DISCUSSION_INDEX.md: unstaged, the plan
  install's, left.
- `screen.py tidy gates` at 624f8753d: gate 4194 of 4194 with PASS relink, self-test 295 of 295, guard-ctl 37 of 37.
  Tidy rows: 6 green, 1 info, 2 red (cookbook_index 378 lines; cited_ids: 273 dangling ids, 3095 citations).

## Refresh (R1524)

- `candidates.py --write`, `pool_buckets.py`, `flag_census.py --flag /Ob1`, `pool_buckets.py --offpool --flag-census`:
  all rc 0. offpool_census.md's O6 section is back (767 rows). `wave_rows.py --lane named`: rc 2 before, rc 0 after.
- Changed tracked files: docs/matching/pool_buckets.md, ambiguous_residue.md, offpool_census.md.

## Retired entries

Six trap entries whose tool fix is at HEAD, demoted to gen 8 (T1.c1); a one-line stub holds each old path.
Cites in tools/ and docs/ops/ re-pointed first (f2b7c05cc); docs/ops/validation/gen9.md keeps its inventory line.
Fix commit = the one that added the fix comment (`git log -S`).
- cookbook/gen8/C0499: eol_fix `--apply` runs `git add --renormalize` on the paths it wrote, plus its control
  (eol_fix.py:26, :155, :262). Fix a3e583e21. Control `eol_fix.py --control`: 9 held of 9, mutation 1 of 1.
- cookbook/gen8/C0507: name_sites `--ambiguous` dry run names its out file and says an absent VA needs a ruling
  (name_sites.py:1958). Fix cf8eb2255. No control for it.
- cookbook/gen8/C0519: match_one prints cl's own output on a failed build (match_one.py:262). Fix f77cbf4d0.
  No control for it.
- cookbook/gen8/C0567: name_sites `--check-cut` refused while residue.jsonl is stale (name_sites.py:2312, :1002);
  pool_buckets plain `--offpool` refused (2) where it would drop the O6 section (pool_buckets.py:32, :689). Fix cf8eb2255 (name_sites),
  cf4d4c7c4 (pool_buckets). No control for it.
- cookbook/gen8/C0570: name_sites caller-xref message names the route (name_sites.py:1359); units_seed stale reason
  (units_seed.py:1553). Fix cf8eb2255. recut.py:238 restore message from a432f3e20 (T4.1.c2). Control
  `recut.py --control`: bad cases held 23/23, good case 1/1.
- cookbook/gen8/C0572: naming_levers `--census` writes only to `--out` (naming_levers.py:2594, :2644); name_sites
  and pool_buckets as C0567. Fix 83164ee6e (naming_levers), cf8eb2255, cf4d4c7c4. No control for it.

## Settled

1. M44 against the retirements. Every one of the 24 trap entries is cited by a live document as rule M44 defines
   it: phase-ends/phase-9.2.1/tasks/T5.md:24 lists all 24 (a current-generation task summary, never edited), and
   docs/ops/validation/gen9.md:163 lists them again. Most are also cited by the tool that carries the fix, as the
   fix's own comment (`# 9.2.1 T7 (<id>)`), two of them in release-listed tools (recut_cmp.py, public_walk.py) and
   one in a LISTED one (gate_controls.py). Read as written, M44 lets none retire, so the index cannot get under 375
   by retirements.
   Fix landed at HEAD by the tool's own comment, no cite in the plan, the card, rules, skills, config, src or
   docs/matching, cites only in unlocked tools and docs/ops: the eol_fix renormalize entry (eol_fix.py:26, :155,
   control :262), the name_sites fold-alias dry-run entry (name_sites.py:1958), the match_one cl-text entry
   (match_one.py:262), the two offpool-section entries (pool_buckets.py:33, :689; name_sites.py:1002, :2312;
   naming_levers.py:2594, :2644), the recut restore entry (recut.py:238; name_sites.py:1359; units_seed.py:1553).
   Six entries; four are enough when they go to the existing gen8 folder.
   Settled: M44 clarified (d56f63a41, rules/M44.md); the six retired as above, cites gen-qualified; cookbook/INDEX.md
   372 lines.
2. cited_ids red. Plan approval 20b6f030d wrote four rules under the ids of the records and tasks that proposed
   them: R1516, T3.1, T4.1, T13. The first sits in the records' id namespace; since then every `R<n>` citation
   (3095) reads as a dangling rule id. T13's text still carries "(only if Review decision 3 is taken as
   recommended)".
   Settled: d56f63a41 re-filed them as M54-M56, removed rules/R1516.md, moved T3.1, T4.1, T13 to rules/gen9/; `cited_ids.py` after T1.c1: rc 0, `dangling ids: 0`.
