# Phase 9.3 T1: cookbook trap retirements (2026-12-19)

Tree: HEAD 9c2ab7f1f at start. Candidates C0497, C0506, C0531, C0532, C0558, C0563, C0568 (trap list:
docs/evidence/gen9/cookbook_sort_9.2.1.md:100-190). Test 1: the named fix is at HEAD and the entry holds no knowledge
beyond the trap. Test 2: M44 as clarified (rules/M44.md); inventory lines (docs/ops/validation/gen9.md:163,
phase-ends/phase-9.2.1/tasks/T5.md:24, T7.md:17) keep nothing. Fix commit = `git log -S` on the fix text.
cookbook/INDEX.md 374 -> 373 lines (gen8 link row already present).

## Retired entries

- cookbook/gen8/C0558 (flag_census `--out`, pool_buckets `--flag-census DIR`, `--table` after a re-cut rename,
  readability_census writes). Fix at HEAD: flag_census.py:147 `--out` required, refused outside .run/ (:153; since
  4ee63507c, the trap was a misread); pool_buckets.py:695 refusal names `flag_census.py --flag /Ob1 --out
  .run/<phase>/flag_census` and pa_guard (cf4d4c7c4); match_one.py:466-469 names the re-ledger after a rename
  (f77cbf4d0); readability_census.py:1144 `out_refusal`, no doc default (b0ef42db5); docs/ops/tools.md:43, :93 state
  both usages; last close record docs/ops/validation/gen9.md:258 (V9.2.2-Z5) runs both with `--out`. The named spots
  gen8.md:112, :230 are dated close records, not edited. No control for it.
  Cites: tools/match_one.py:469 re-pointed (45728592e); gen9.md:58, :68, :163 left (validation page, inventory).
  Demote + stub ef47c2432.

## Not retired

- C0497: Test 1, fix partly landed. Release-list check is M52 (rules/INDEX.md:214, f7cd532cc); removal-only admission
  githooks/commit-msg:76 (3d9e3c4c9); docs/ops/INDEX.md now i/lf w/lf. The bullet "`curate.py ops --reindex` reads
  top-level docs/ops/*.md only; subfolder rows are hand rows" has no fix and no other home (tools.md:36,
  pa3_issues.md hold none).
- C0506: Test 1, knowledge. pin_rows message landed (pin_rows.py:1717, 9caebc8f5), but the entry is the method for
  a hand pin (write the pin_hand line and the symbols_pin row, scratch check, `pin_rows --build`).
- C0531: Test 1, knowledge. NAME binding is in docs/matching/CONVENTIONS.md:67-69 and the lint names the bound line
  (provenance_lint.py:1512, 9caebc8f5); the entry also holds matching method (write the full basic_string type, statics
  in their own NON_MATCHING block, lint for 0-symbol coders).
- C0532: Test 1, fix not landed and knowledge. docs/evidence/gen8/tidy_8.2_leave_set.py:12 still takes argv[1] with
  no dash check; rules_add `--force` is a PA tool (pa3_issues line only); the entry is the tidy-up demote method.
- C0563: Test 1, knowledge. inclone heartbeat landed (inclone.py:27, :42; 192de8b92); the entry's second bullet
  (rebuild a dropped clone by the setup walk, controls need the derived chain) is process guidance
  (R9.2.1-012). Cites tools/inclone.py, docs/ops/tools.md:53 not re-pointed.
- C0568: Test 1, knowledge. Dry-run scratch fix landed (name_sites.py:1785, :2254; cf8eb2255); the entry now holds
  the D156 fold-alias pin practice (no pin_hand line; compiler_pin.md bullet still written). Cites
  tools/name_sites.py not re-pointed.

## Archived knowledge entries (developer's ruling, 2026-12-19)

M44 by hand: `git grep -n -w <id>` over HOW_WE_WORK.md, rules, tools, src, config, docs/ops, docs/matching, the live
plan, phase-ends/phase-9.*/tasks, phase-ends/current/tasks, .claude/skills, githooks, export; every hit read. Each id
also has an older namesake in an earlier gen folder (ids reused before 8.1); none in its target folder.
phase-ends/current/tasks/T1.md:27, :33 list all six (inventory). cookbook/INDEX.md 373 -> 368 lines (gen6, gen7
link rows already present). Demote + stubs 2654190d6.

- C0054 (6.5/T15) -> cookbook/gen6. Hits: validation gen3.md:134, gen4.md:707 cite cookbook/gen1/C0054
  (namesake, gen-qualified); gen6.md:799, gen7.md:602 section-heading id lists (inventory).
- C0189 (7.2/T7) -> cookbook/gen7. No hit beyond T1.md.
- C0290 (7.3/T6) -> cookbook/gen7. Hits: gen4.md:1389 cites cookbook/gen4/C0290 (namesake); gen7.md:370, :492,
  :507, :633, gen8.md:125, :299 section-heading id lists (inventory). phase-ends/phase-9.2.1/PHASE_PLAN.md is an
  archived plan, not live.
- C0422 (7.5/T4) -> cookbook/gen7. No hit beyond T1.md (cookbook/C0008.md cites cookbook/gen5/C0422, not live).
- C0427 (7.5/T5) -> cookbook/gen7. Hits: gen7.md:659, gen8.md:282 section-heading id lists (inventory).

## Not archived

- C0075 (6.5/T18): stays. docs/ops/validation/gen7.md:339 (V7.3-X6) uses it in the record's prose, "(a base
  virtual the slot reaches, no pin or row; C0075 kind)": a citation on a live docs/ops page, not an id list.
  Other hits (gen7.md:333, :434, gen8.md:207, :262) are heading id lists. Leaves cookbook/INDEX.md at 368, not
  under 368.
