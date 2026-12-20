# Matching and readability split from Gen 10 (adopted 2026-12-19)

Developer adopted the deep-thinker's design with all recommended answers (picker, 2026-12-19). Builds on R940 (split,
binding) and R941 (five-step finalization). Sources the thinker read: docs/progress.md:5-10,
docs/evidence/gen8/readability_by_close.md:11-19, docs/evidence/gen8/plateau_8.4.md:37-47,
docs/evidence/gen9/second_pass_9.3.md:30, docs/evidence/gen9/stale_guards_9.2.2.md:4, rules/D144-D147, D150,
docs/matching/readability_standard.md:137-194, BFM-decomp (github.com/Druthulu/BFM-decomp, main, fetched 2026-12-19:
GENERATION_PLAN.md, docs/gen3-standards.md, docs/gen3-handoff.md, docs/PHASE_HISTORY.md, docs/retrospective.md).

## Design
- Sequential, one kind per generation (R1607). One readability generation for the existing units, run once; every
  later match is written in the final form, so no second one.
- Plateau test, run at every recount: floor = 1% of the functions unmatched at phase open (37 at 9.3). A lever is live
  if untried open rows x the last comparable lane's hit rate >= floor, or a scratch pilot shows it. A lever phase that
  closes under the floor is dead until its supply changes. Plateau = no live lever. The call stays the developer's.
- T9 reading expected plateau (supply ~165 rows; 9.2.2 lane hit rate 59/622). If T9 shows a live lever, Gen 10 is
  matching, the test is re-run at each close and a plateau reading ends it at the next checkpoint.
  Settled 2026-12-19: T9 plus T18's pilot read plateau (ambiguous lane ~10 vs floor 37, plateau_9.3.md "Pilot");
  the developer ruled Gen 10 is the readability generation.
- During the readability generation matching is paused, no tail lane. A match that falls out of a readability edit is
  accepted and counted. An edit that changes bytes is restored, never re-matched. Lever removal needing thought stays
  matching work.
- Gen 10 map (12-14 phases, estimate):
  - 10.1 rule and measure: readability_census.py extended to per-unit done-criteria plus a baseline; the one ruling
    sitting (R941 step 1); pilot units chosen.
  - 10.2 pilot: ~10 units, three blind readers, at most 3 rounds, then freeze the standard and the done-criteria.
  - 10.3 whole-tree form conversion by tool; per-unit ratchets on.
  - 10.4 shared headers, engine headers first.
  - 10.5 checkpoint; the per-unit pass is sized from the pilot's rate.
  - 10.6 remaining headers if needed.
  - 10.7 lever and scaffold strip-and-compare trials, tool only.
  - 10.8-10.10 per-unit pass by folder, reviewed batches.
  - 10.11 checkpoint.
  - 10.12 architecture overview, consistency pass, old-form support removed from the tools.
  - 10.13 random-sample outside read, unit fixes only.
  - 10.14 full validation and the exit test.
- Exit test: every unit meets the census criteria with ratchets on; the sample read leaves no serious finding; the
  matched count is no lower than at opening and no NON_MATCHING draft is worse; validation and the boot test pass.
- A cleaned unit touched later:
  - new code follows the frozen form, and after 10.12 the tools refuse the old one;
  - per-unit counts cannot rise;
  - each matching phase ends with one review batch over the units it created or changed;
  - a header change lands in its own commit, gated on every includer;
  - bytes win: a matching task may restore a construct it needs, marked;
  - the standard changes only at a generation boundary, through a small pilot.

## Developer's answers (all as recommended)
1. Adopt the plateau test. T9 prints four numbers: 9.3's gain against the floor, the class table re-run, untried open
   rows, and expected gain per lever (matches per attempted row for the last two lanes).
2. Readability opens no later than Gen 11. Settled: Gen 10 is the readability generation (2026-12-19).
3. Matching is paused during it; free matches are accepted.
4. At the 10.2 freeze, a new rule amends D147 and D145: stage 3 moves from the project's end to the generation's end,
   stage 2's per-folder trigger is retired, and D145's class summary for a new unit is written at the phase-close
   batch.
5. The pilot is capped at 3 reader rounds, then the developer rules on what is left. A finding is "serious" when 2 of
   3 readers raise it, when one shows a false or unsourced statement, or when the memory-off reader cannot say what a
   class does.
6. Amended 2026-12-19 (A1 below): field_ and raw casts are ratcheted together per unit until the unit finishes, then
   field_ becomes a per-unit shrink-only baseline (never a tree-wide ceiling). Was: shrink-only from 10.3, which
   contradicts readability_standard.md:196-197 (stage 2 raises field_ first). "0 NAME tags" becomes "0 same-source
   tags" (D144 keeps tags for other sources).
7. The tool-only trial sweep in 10.7 is allowed (25 of 74 lever removals held).
8. I115: superseded 2026-12-20 by R1705 (developer): every judgement task is effort: high (Fable), incl. rulings,
   the pilot, wide-sweep audits, class-copy truth, reviews, each per-folder batch and its review; only tool-only
   tasks proven by the gate or self-test stay on the default tier; unsure -> high.
9. R1607's long-phase yardstick for this generation: units per day reaching the criteria against the pilot's rate
   (not functions per day); the other two limits are kept.
10. R1572 (runtime readability track) stays parked, for the next matching generation's evidence rulings.
11. The developer's manual Gemini runs: up to 3 in the pilot, 1 for the sample.

## Deferred items
- Settled:
  - I113: batch shape kept for 10.8-10.10; "after that folder's matching" trigger retired.
  - I114: 10.4, 10.6 and 10.12, at the generation's end instead of the project's end.
  - I130: this map.
  - I131: 10.2 and 10.13.
  - I149: a-c in 10.3; d and the "opaque tail" kind at the 10.1 sitting.
  - I158: adopted as the pass's mechanics; its do-not-adopt list stands.
  - I115: answer 8.
- Retired as done: I126 (Gemini read ran 2026-11-15).

## Change signals (proposed thresholds, unmeasured)
- Live lever at T9: about 390 or more untried open rows at a 10% hit rate, or a pilot of 37 or more -> matching first.
- Pilot cannot freeze after 3 rounds and no ruling -> stop after 10.2, return to matching, keep the pilot units.
- An edit kind breaks bytes at more than 1/3 of its pilot sites -> out of the bulk pass, listed as matching work.
- The per-unit pass is sized over 5 phases at 10.5 -> a longer generation (pre-answered 2026-12-20 by R1704: wide
  and deep, matching resumes only after Gen 10's exit test; the planner still states size and order).
- After the switch: more than ~1 in 10 matching tasks trips a ratchet, or more than 2 change proposals per checkpoint
  block -> a sitting at the next boundary.

## Thin evidence and corrections
- Thin:
  - the hit rate rests on one lane;
  - the 165 supply is assembled, not recounted (T9 settles both);
  - the per-unit pass size is unknown until the pilot;
  - the selection of the 25/74 lever-removal sample is unknown;
  - BFM quotes came through a summarizing fetch.
- Corrections:
  - the tail is 54% evidence-bound (1,321 rows with no evidence, 691 needing a new evidence class; plateau_8.4.md),
    with codegen walls 64 + 22 permanent;
  - only 37 of 253 units are in the ruled form;
  - no numeric plateau test existed before this;
  - readability_census.py has no per-close or per-folder done-criteria yet;
  - BFM's Gen 3 is still open after ~3.5 months;
  - DISCUSSION_INDEX paths are phase-ends/phase-<N>/discussions/, not phase-ends/current/phase-<N>/.

## Amendments from the peer comparison (developer: "Add them all, the formatter included", 2026-12-19)
Deep-thinker comparison against 13 decomps (oot, mm, pret, sm64, papermario, melee, tp, isle, devilution, rac1, kfiv,
BFM; JSRF/Halo none), web facts via summarizing fetches 2026-12-19. Finding: no peer has a measurable finish line or
has declared its readability pass finished; ours is the outlier there by design.
- A1: field_ and raw casts are ratcheted together until a unit finishes, then field_ is shrink-only (answer 6 amended).
- A2: formatter. clang-format, pinned version and config, check = format then `git diff --exit-code` (isle format.yml;
  mm, melee). Include sorting and comment reflow off; tools parse annotation lines. Byte risk: `__LINE__` only at
  src/include/decomp.h:7, no `__FILE__` in code. Before adopting, check whether any tool keys on line numbers. Ruled
  at 10.1, trialled on the pilot in 10.2, run tree-wide in 10.3. New-tool note: we have no formatter (no .clang-format
  in the repo, no earlier ruling found in PRE_PA3_INDEX, rules or cookbook); delta = uniform layout with no hand work.
- A3: changed-files lint at commit (kfiv lint_readability --changed; isle ncc). provenance_lint.py and annotations.py
  exist; commit_task.sh runs neither today. "Tools refuse the old form" moves from 10.12 to each unit as it converts
  in 10.3.
- A4: per-function status snapshot (matched set plus NON_MATCHING draft scores) with a comparator, built in 10.1; it
  instruments the exit test's "no draft worse" (361 #ifdef NON_MATCHING lines in 134 files; no comparator today). The
  pilot includes 2-3 header consolidations, and a ruling is made beforehand for a draft that moves in an untouched
  function.
- A5: 10.1 census prints units done, partial and untouched, plus placeholders by kind (pokeemerald calcrom.pl, melee
  cleanup_index.py).
- A6: a 10.1 ruling that a fixed "role not established" class line passes the pilot reader test (D145 allows only
  sourced lines), so the pilot can converge.
- A7: a standing tool-only sweep at each generation boundary after Gen 10, not a second readability generation.
  Replaces "run once, no second one".
- A8: the exit test gates only pattern-checkable items. Comment counts stay information
  (readability_standard.md:198). The 10.13 sample size and seed are fixed at the 10.2 freeze.
- A9: progress prints "matched without a lever" beside the matched count; lever removal gets a named lane in the next
  matching generation (not rac1's "a lever match is not a match").
- A10: the NON_MATCHING "what differs" line is generated from the A4 comparator, not hand-written.
- A11: the 10.5 per-unit pass is ordered shared and engine code first (mm's tiers). If sizing passes 5 phases, the
  carried remainder is the leaf tier. Batch size is capped from the pilot (isle: one class per PR).
- Rejected: interleaving instead of a generation; waiting for 100%; rac1's lever rule; melee's MUST_MATCH twin paths;
  relaxing D108 for naming.
- A12 (developer, 2026-12-19): Astra (Codex, config/astra.json) replaces the memory-off Claude as the third blind
  reader in the 10.2 pilot and the 10.13 sample read, so the readers span three model makers (Gemini 4 Argon, Fable,
  Astra). It needs Astra switched on (`astra_review.py`; off since R1511). If Astra is off when 10.2 opens, the
  memory-off Claude stands in and the gap is stated at the pilot's stop. Astra reads at high (R1512). Its known blind
  spot is facts written into its brief (V9.2.1-E8/E9), so it is briefed with file pointers, never with counts.
  Supersedes R941's reader list for these two phases.
- A13 (developer, 2026-12-19): 10.1 runs a reviewer bake-off, Gemini (Google's best current model; Argon is
  deprecated, so every "Gemini 4 Argon" above means the current model) against Astra, for the stop-reviewer role.
  (a) A blind, isolated Gemini wrapper like astra_review.py: given files only, no writes, its key never handled by
  agents (R1502). Three-line new-tool note at planning. (b) Both models take the same 29 planted-fault cases at each
  effort level (docs/ops/validation/gen9.md V9.2.1-E8/E9; docs/evidence/gen9/astra/effort_9.2.1.jsonl). The bar is
  Astra's scores: rule change 6/6, routine 4/5, waiver 3-5/6. (c) Add the two traps Astra missed at every level (a
  count written into the brief; a replant that broke 2 rows). (d) R1512's waiver repeat test: 10 waiver cases, 3
  runs per level. (e) Real cases scored for false alarms. The better scorer becomes the stop reviewer. Gemini's
  readability-reader calibration: re-read the 2026-11-15 ten files (compare against Argon's 10 findings and Claude's
  checks), plus planted cheat forms in known-good units and the clean showcase units. Gemini stays one of the three
  pilot readers whatever the bake-off says (three makers, A12). The readability standard is not redone before 10.2:
  the new Gemini's read is the pilot's first input.
  Amended 2026-12-20 (developer; Codex resets Tuesday, Gemini sooner): Astra is not re-run for the bake-off. Its side
  is its recorded 2026-12-18 results on the same 29 cases (V9.2.1-E8/E9, effort_9.2.1.jsonl); only Gemini runs (b),
  (c) and (e), on the identical case packets, at gemini-4-neon-high and -xhigh only (developer). (d) runs for Gemini in the
  bake-off; Astra's own waiver repeat test (R1512) stays owed before Astra reviews waivers alone. (a) is built:
  tools/gemini_review.py (docs/ops/gemini_review.md); its plan-mode seal is confirmed on the first bake-off call.
