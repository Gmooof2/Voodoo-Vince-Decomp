# Phase 8.2 T1.c2: live cookbook rows that may leave today

Rule: docs/evidence/gen8/cookbook_trim_8.1.md:9-40 (8.1 T3), applied to the working tree of tracked files.
Script: docs/evidence/gen8/tidy_8.2_leave_set.py (all tracked files, `git grep -n -I -w -E C[0-9]{4}`; so config/, `Cx/Cy` pairs and range ends are seen directly).

## Counts
- index rows: 383 (distinct ids 383; ids with 2+ rows: none)
- stub rows (one-line reservation file): 0 
- rows with no top-level file: 0 
- live rows: 383
- live ids with an archived namesake (cookbook/gen*/INDEX.md): 132
- candidates (may leave): 0
  - TECHNIQUE 0, OTHER 0, unclassed 0
- stay: 383

## Candidates

id | class | title | cited only by (non-keepers; excluding cookbook/INDEX.md row and own file)
---|---|---|---

Candidates inside a keeper's `Cx-Cy` range (interior, not an end; T3 counted ends only, left in the set): none

## Stayers by weakest keeper

weakest keeper | count | ids
---|---|---
gen6 summary | 124 | C0001 C0002 C0004 C0005 C0007 C0008 C0009 C0010 C0011 C0012 C0013 C0014 C0015 C0016 C0017 C0018 C0019 C0020 C0021 C0024 C0025 C0027 C0035 C0037 C0038 C0039 C0040 C0041 C0043 C0044 C0047 C0048 C0049 C0050 C0051 C0052 C0053 C0054 C0057 C0058 C0060 C0061 C0073 C0074 C0075 C0076 C0077 C0078 C0079 C0080 C0081 C0083 C0085 C0090 C0096 C0103 C0115 C0122 C0139 C0143 C0147 C0153 C0158 C0159 C0163 C0164 C0165 C0173 C0174 C0184 C0187 C0236 C0240 C0253 C0256 C0259 C0261 C0304 C0309 C0312 C0320 C0366 C0376 C0377 C0391 C0407 C0410 C0411 C0415 C0416 C0418 C0428 C0432 C0433 C0435 C0436 C0441 C0451 C0453 C0454 C0455 C0456 C0457 C0458 C0459 C0460 C0461 C0462 C0463 C0464 C0465 C0466 C0467 C0468 C0469 C0470 C0471 C0472 C0473 C0474 C0475 C0476 C0477 C0478
gen7 summary | 98 | C0028 C0036 C0095 C0099 C0102 C0105 C0106 C0107 C0108 C0110 C0112 C0113 C0114 C0116 C0121 C0126 C0131 C0134 C0155 C0160 C0161 C0166 C0167 C0170 C0171 C0175 C0178 C0182 C0183 C0185 C0186 C0188 C0189 C0193 C0194 C0195 C0196 C0197 C0198 C0199 C0200 C0227 C0254 C0255 C0286 C0287 C0290 C0291 C0292 C0295 C0297 C0298 C0300 C0302 C0303 C0305 C0306 C0310 C0311 C0315 C0316 C0318 C0319 C0329 C0335 C0338 C0364 C0367 C0368 C0371 C0378 C0382 C0384 C0385 C0386 C0387 C0388 C0390 C0392 C0393 C0394 C0395 C0398 C0399 C0400 C0404 C0409 C0419 C0420 C0422 C0427 C0429 C0431 C0434 C0442 C0443 C0448 C0449
gen8 summary | 23 | C0327 C0357 C0479 C0480 C0481 C0482 C0483 C0484 C0485 C0486 C0487 C0488 C0489 C0490 C0491 C0492 C0493 C0494 C0495 C0496 C0497 C0498 C0499
generated docs/matching report | 40 | -
docs/ops|matching page | 16 | -
src comment | 40 | -
tool | 26 | -
config | 7 | -
rule | 1 | -
card-level | 8 | -

Three weakest classes present (ids listed above): gen6 summary, gen7 summary, gen8 summary

## Stayers by strongest keeper (the row leaves only if this class and every weaker one stop keeping)

strongest keeper | count | ids
---|---|---
gen6 summary | 52 | C0001 C0004 C0007 C0009 C0013 C0015 C0018 C0021 C0035 C0038 C0044 C0047 C0050 C0051 C0074 C0077 C0078 C0079 C0122 C0139 C0143 C0163 C0174 C0240 C0304 C0309 C0312 C0407 C0411 C0432 C0454 C0455 C0456 C0457 C0458 C0459 C0460 C0462 C0463 C0464 C0465 C0466 C0467 C0469 C0470 C0471 C0472 C0473 C0474 C0475 C0476 C0477
gen7 summary | 53 | C0016 C0027 C0040 C0057 C0058 C0102 C0105 C0106 C0110 C0112 C0113 C0114 C0170 C0171 C0175 C0178 C0182 C0185 C0188 C0194 C0196 C0198 C0200 C0254 C0286 C0287 C0290 C0291 C0292 C0295 C0302 C0306 C0310 C0311 C0315 C0338 C0367 C0368 C0371 C0382 C0385 C0386 C0388 C0392 C0393 C0398 C0404 C0409 C0415 C0419 C0431 C0441 C0461
gen8 summary | 18 | C0017 C0020 C0318 C0420 C0449 C0479 C0480 C0481 C0482 C0483 C0484 C0485 C0486 C0487 C0488 C0489 C0497 C0499
docs/ops|matching page | 14 | -
src comment | 46 | -
tool | 38 | -
config | 77 | -
rule | 7 | -
plan | 37 | -
card-level | 41 | -

src tokens outside comments (not counted as keepers): none
listed exceptions applied (archived meaning, neither keep nor block): C0012 tools/curate.py, C0012 tools/status.py, C0035 docs/ops/pa3_issues.md, C0037 tools/gate_controls.py, C0043 tools/run.sh, C0044 tools/pdb_types.py, C0047 tools/audit_public.py, C0099 tools/public_walk.py, C0112 tools/provenance_lint.py, C0139 docs/ops/pa3_issues.md, C0164 docs/ops/pa3_issues.md, C0178 tools/gate.py, C0178 tools/timing.py, C0198 tools/gate_controls.py, C0255 tools/gate_controls.py, C0255 tools/relink.py, C0256 cookbook/C0318.md, C0256 cookbook/INDEX.md, C0286 tools/pin_rows.py, C0298 tools/provenance_lint.py, C0302 tools/gate_controls.py, C0302 tools/relink.py, C0304 tools/gate_controls.py, C0304 tools/relink.py, C0305 tools/gate_controls.py, C0305 tools/relink.py, C0309 tools/gate_controls.py, C0309 tools/relink.py, C0393 tools/provenance_lint.py, C0398 tools/gate_controls.py

## Determinism
`PY leave_set.py run1.md`, `PY leave_set.py run2.md`: `cmp` same (live 383, candidates 0, stay 383).

## Hand check (git grep -w, all tracked files)
No candidate exists, so the five "candidate" checks are the five rows nearest to leaving (strongest keeper = a Gen 6 summary):
- C0001: only keepers phase-ends/phase-6.3/tasks/T15.md, phase-6.4/tasks/T4.md T6.md T8.md (rest: gen6 logs/research, gen1-5, journal, evidence, cookbook)
- C0021: only keeper phase-ends/phase-6.5/tasks/T6.md; tools/ghidra_scripts/RenameDuplicates.java:4 cites `cookbook/gen1/C0021` (gen-qualified, archived, correctly not a keeper); rest phase plans 7.1/7.4, logs, research, docs/retired
- C0240: only keeper phase-ends/phase-6.5/tasks/T13.md (`C0236/C0240`); rest logs
- C0411: only keeper phase-ends/phase-6.4/tasks/T12.md (`C0410/C0411`); rest logs
- C0477: only keeper phase-ends/phase-6.4/tasks/T4.md; rest logs
Stayers:
- C0491: HOW_WE_WORK.md:46 (card-level)
- C0493: phase-ends/current/PHASE_PLAN.md:36 (plan)
- C0125: rules/D116.md:10 (rule)
- C0062: config/retail/units.toml (config; also never-in-set)
- C0325: src/Apps/Vince/core/LevelLoader.cpp:1686 `// ... (C0237, C0325` (src comment)

## Interpretations
- "Weakest keeper" taken literally: the least-binding keeper class that cites the row (any one keeper class alone keeps it). A second table lists rows by strongest keeper: these are the rows that would leave if that class and every weaker class stopped keeping. Read that table to see what a tighter rule would free (dropping Gen 6 summaries frees 52, plus Gen 7 frees 105, plus Gen 8 frees 123).
- A token right after `gen<G>/` means the archived entry. It neither keeps nor blocks a live row (cited_ids form).
- citations_8.1.md:248-306 rows, both "Cannot edit" and "Unsettled", are matched on (id, path), ignoring line numbers because lines may have drifted. Their tokens neither keep nor block. Counting them instead would only add keepers, so the empty set does not depend on this choice.
- A phase task summary is phase-ends/phase-{6,7,8}.x/tasks/T*.md or phase-ends/current/tasks/T*.md. A tasks/INDEX.md, a phase PHASE_PLAN.md (other than current), RECAP, INBOX and AUDIT are phase files and do not keep a row.
- A generated docs/matching report is a .md file whose lines 2-5 say "Generated by" (13 files, provisional_start.md included). docs/matching/*.jsonl attempt logs count as docs/matching pages.
- In a src .c/.cpp/.h file only tokens inside comments count. Other src files count whole. No src token outside a comment was found.
- `Cx-Cy` range interiors are reported, not counted (T3 counted ends only). No candidate is affected.
