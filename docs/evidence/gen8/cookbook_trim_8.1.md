# Phase 8.1 T3: cookbook trim (T3.c3, 2026-12-15)

Result: cookbook/INDEX.md 484 -> 382 lines, 105,213 -> 85,687 bytes committed; 475 -> 373 entries. 113 live entries
left the index for cookbook/gen7/ (`PY tools/curate.py cookbook --demote ... --gen 7`): 67 technique entries merged
into 11 topical entries C0479-C0489, 46 other entries archived only. Each vacated path, and C0100, C0308, C0383,
holds a one-line stub that only reserves the id for `tools/cookbook_add.sh`. Commits b9f9c17fd (stubs C0100/C0308/C0383),
b5cfd6a90 (merged entries), 4b4242ee6 (demote + stubs), 1b9955026 (citations, index header, C0020 title).

## Leave rule

A live entry leaves when nothing a worker reads cites it. It stays when cited by HOW_WE_WORK.md,
docs/matching/START_HERE.md, docs/matching/CONVENTIONS.md, GENERATION_PLAN.md, phase-ends/current/PHASE_PLAN.md, a
top-level rules/*.md or rules/INDEX.md, any tools/** file, a src/** comment, a docs/ops/** or docs/matching/** page
other than docs/ops/validation.md, CLAUDE.md, or a task summary of a Gen 6, 7 or 8 phase. Citations from other
cookbook entries, cookbook/INDEX.md titles and docs/ops/validation.md do not keep an entry; those tokens were
gen-qualified. Never in the set: an id cited in a verifier_lock LISTED file, an export/release_list.txt file, a
generated docs/matching report or config/.

Set: cite_table (cited_ids token rules) classes `soft` + `soft+val` = 124 ids, less 11 found by a `git grep -w`
cross-check over every tracked file, which cited_ids' token rules miss (config/ is outside its scan set; a token
next to `/` as in `C0236/C0240` is not counted):
- C0062 stays: config/retail/units.toml
- C0087 stays: config/retail/units.toml
- C0206 stays: config/retail/symbols_pin.txt
- C0317 stays: config/retail/symbols_pin.txt
- C0375 stays: config/retail/symbols_pin.txt
- C0426 stays: config/retail/symbols_pin.txt
- C0327 stays: config/pool_notes.toml:136 (range C0327-C0357)
- C0357 stays: config/pool_notes.toml:136 (range C0327-C0357)
- C0273 stays: config/pool_notes.toml:78-79, docs/matching/needs.md:1235,1237 (`C0233/C0273`)
- C0240 stays: phase-ends/phase-6.5/tasks/T13.md:23 (`C0236/C0240`)
- C0411 stays: phase-ends/phase-6.4/tasks/T12.md:22 (`C0410/C0411`)

Hand check against the rule (git grep -w, all tracked files): leaving C0088 C0146 C0343 C0425 C0447 are cited only by
Gen 1-5 phase files, journals, docs/evidence, docs/carry, validation.md and the index; staying C0026 (docs/ops/tools.md),
C0141 (docs/matching, config/), C0325 (src/), C0021 and C0306 (Gen 6/7 task summaries).

Class: TECHNIQUE = compiler behaviour or a source form that produces retail bytes (merged, stays live); OTHER = tool,
pipeline, git, control, audit or process note (archived only). C0055, C0168 and C0363 (compile-trial and scratch
compare methods) were read as process notes.

## Merged entries

Body per absorbed entry: heading `## gen7/C<nnnn>: <old title> (<date>, <phase>/<task>)`, then the entry body
byte-for-byte from its committed blob, with only bare citation tokens of ids demoted here rewritten to
`cookbook/gen7/C<nnnn>` (cited_ids token rules). Index origin cell: `merge of gen7/C<nnnn> ...` (same cell form as the
other rows, no `origin:` label).

- C0479 x87 and float codegen forms (cl 13.10 /O1): C0088 C0156 C0157 C0230 C0281 C0283 C0336 C0340 C0349 C0356
- C0480 Stack slots, frame layout and temporaries (cl 13.10 /O1): C0328 C0333 C0334 C0342 C0344 C0346 C0350 C0355
- C0481 Register stand-ins and live ranges (cl 13.10 /O1): C0228 C0246 C0278 C0352
- C0482 Call-argument, load and store scheduling (cl 13.10 /O1): C0149 C0208 C0210 C0279 C0332 C0361
- C0483 Bool, branch, switch and block order (cl 13.10 /O1): C0119 C0127 C0146 C0204 C0205 C0207
- C0484 Loops: induction variables and strength reduction (cl 13.10 /O1): C0180 C0224 C0276 C0343 C0360
- C0485 STL and opaque std forms: C0239 C0242 C0243 C0271 C0274 C0280
- C0486 Dtors, ??_G, implicit members, virtuals and inlining: C0091 C0117 C0124 C0151 C0209 C0337 C0339 C0351 C0396
- C0487 Relink, fold-VA, COMDAT and .rdata walls: C0238 C0269 C0362 C0373 C0401 C0413
- C0488 Message overrides, creationFunc and generated RegisterMe units: C0202 C0258 C0408
- C0489 Struct layout, copies and intrinsics (/Oi, memcmp, rep movsd): C0046 C0094 C0229 C0313

Containment proof (scratch script; demoted-id tokens normalised to one form in both texts, each absorbed body
searched in its merged file): misses: 0 of 67. Negative control: one line deleted from a copy of C0484 gives 1 miss (C0276).
No absorbed entry had a `transfers when` line.

## Leaving ids

id | class | where its facts went | was cited by
---|---|---|---
C0022 | OTHER | cookbook/gen7/C0022.md | cookbook only
C0045 | OTHER | cookbook/gen7/C0045.md | cookbook only
C0046 | TECHNIQUE | C0489 (Struct layout, copies and intrinsics) + cookbook/gen7/C0046.md | cookbook only
C0055 | OTHER | cookbook/gen7/C0055.md | cookbook only
C0056 | OTHER | cookbook/gen7/C0056.md | validation.md, cookbook only
C0086 | OTHER | cookbook/gen7/C0086.md | validation.md, cookbook only
C0088 | TECHNIQUE | C0479 (x87 and float codegen forms) + cookbook/gen7/C0088.md | cookbook only
C0091 | TECHNIQUE | C0486 (Dtors, ??_G, implicit members, virtuals and inlining) + cookbook/gen7/C0091.md | cookbook only
C0094 | TECHNIQUE | C0489 (Struct layout, copies and intrinsics) + cookbook/gen7/C0094.md | cookbook only
C0097 | OTHER | cookbook/gen7/C0097.md | validation.md, cookbook only
C0109 | OTHER | cookbook/gen7/C0109.md | cookbook only
C0111 | OTHER | cookbook/gen7/C0111.md | validation.md, cookbook only
C0117 | TECHNIQUE | C0486 (Dtors, ??_G, implicit members, virtuals and inlining) + cookbook/gen7/C0117.md | validation.md, cookbook only
C0118 | OTHER | cookbook/gen7/C0118.md | cookbook only
C0119 | TECHNIQUE | C0483 (Bool, branch, switch and block order) + cookbook/gen7/C0119.md | cookbook only
C0120 | OTHER | cookbook/gen7/C0120.md | cookbook only
C0124 | TECHNIQUE | C0486 (Dtors, ??_G, implicit members, virtuals and inlining) + cookbook/gen7/C0124.md | cookbook only
C0127 | TECHNIQUE | C0483 (Bool, branch, switch and block order) + cookbook/gen7/C0127.md | cookbook only
C0138 | OTHER | cookbook/gen7/C0138.md | cookbook only
C0146 | TECHNIQUE | C0483 (Bool, branch, switch and block order) + cookbook/gen7/C0146.md | cookbook only
C0148 | OTHER | cookbook/gen7/C0148.md | cookbook only
C0149 | TECHNIQUE | C0482 (Call-argument, load and store scheduling) + cookbook/gen7/C0149.md | cookbook only
C0151 | TECHNIQUE | C0486 (Dtors, ??_G, implicit members, virtuals and inlining) + cookbook/gen7/C0151.md | validation.md, cookbook only
C0156 | TECHNIQUE | C0479 (x87 and float codegen forms) + cookbook/gen7/C0156.md | cookbook only
C0157 | TECHNIQUE | C0479 (x87 and float codegen forms) + cookbook/gen7/C0157.md | cookbook only
C0168 | OTHER | cookbook/gen7/C0168.md | validation.md, cookbook only
C0169 | OTHER | cookbook/gen7/C0169.md | cookbook only
C0172 | OTHER | cookbook/gen7/C0172.md | cookbook only
C0176 | OTHER | cookbook/gen7/C0176.md | validation.md, cookbook only
C0179 | OTHER | cookbook/gen7/C0179.md | validation.md, cookbook only
C0180 | TECHNIQUE | C0484 (Loops: induction variables and strength reduction) + cookbook/gen7/C0180.md | cookbook only
C0202 | TECHNIQUE | C0488 (Message overrides, creationFunc and generated RegisterMe units) + cookbook/gen7/C0202.md | cookbook only
C0204 | TECHNIQUE | C0483 (Bool, branch, switch and block order) + cookbook/gen7/C0204.md | cookbook only
C0205 | TECHNIQUE | C0483 (Bool, branch, switch and block order) + cookbook/gen7/C0205.md | cookbook only
C0207 | TECHNIQUE | C0483 (Bool, branch, switch and block order) + cookbook/gen7/C0207.md | cookbook only
C0208 | TECHNIQUE | C0482 (Call-argument, load and store scheduling) + cookbook/gen7/C0208.md | cookbook only
C0209 | TECHNIQUE | C0486 (Dtors, ??_G, implicit members, virtuals and inlining) + cookbook/gen7/C0209.md | cookbook only
C0210 | TECHNIQUE | C0482 (Call-argument, load and store scheduling) + cookbook/gen7/C0210.md | cookbook only
C0224 | TECHNIQUE | C0484 (Loops: induction variables and strength reduction) + cookbook/gen7/C0224.md | cookbook only
C0228 | TECHNIQUE | C0481 (Register stand-ins and live ranges) + cookbook/gen7/C0228.md | cookbook only
C0229 | TECHNIQUE | C0489 (Struct layout, copies and intrinsics) + cookbook/gen7/C0229.md | cookbook only
C0230 | TECHNIQUE | C0479 (x87 and float codegen forms) + cookbook/gen7/C0230.md | validation.md, cookbook only
C0238 | TECHNIQUE | C0487 (Relink, fold-VA, COMDAT and .rdata walls) + cookbook/gen7/C0238.md | cookbook only
C0239 | TECHNIQUE | C0485 (STL and opaque std forms) + cookbook/gen7/C0239.md | cookbook only
C0242 | TECHNIQUE | C0485 (STL and opaque std forms) + cookbook/gen7/C0242.md | validation.md, cookbook only
C0243 | TECHNIQUE | C0485 (STL and opaque std forms) + cookbook/gen7/C0243.md | cookbook only
C0246 | TECHNIQUE | C0481 (Register stand-ins and live ranges) + cookbook/gen7/C0246.md | cookbook only
C0248 | OTHER | cookbook/gen7/C0248.md | cookbook only
C0252 | OTHER | cookbook/gen7/C0252.md | validation.md, cookbook only
C0258 | TECHNIQUE | C0488 (Message overrides, creationFunc and generated RegisterMe units) + cookbook/gen7/C0258.md | validation.md, cookbook only
C0260 | OTHER | cookbook/gen7/C0260.md | validation.md, cookbook only
C0262 | OTHER | cookbook/gen7/C0262.md | validation.md, cookbook only
C0263 | OTHER | cookbook/gen7/C0263.md | cookbook only
C0265 | OTHER | cookbook/gen7/C0265.md | validation.md, cookbook only
C0269 | TECHNIQUE | C0487 (Relink, fold-VA, COMDAT and .rdata walls) + cookbook/gen7/C0269.md | cookbook only
C0271 | TECHNIQUE | C0485 (STL and opaque std forms) + cookbook/gen7/C0271.md | cookbook only
C0272 | OTHER | cookbook/gen7/C0272.md | cookbook only
C0274 | TECHNIQUE | C0485 (STL and opaque std forms) + cookbook/gen7/C0274.md | cookbook only
C0276 | TECHNIQUE | C0484 (Loops: induction variables and strength reduction) + cookbook/gen7/C0276.md | cookbook only
C0278 | TECHNIQUE | C0481 (Register stand-ins and live ranges) + cookbook/gen7/C0278.md | cookbook only
C0279 | TECHNIQUE | C0482 (Call-argument, load and store scheduling) + cookbook/gen7/C0279.md | cookbook only
C0280 | TECHNIQUE | C0485 (STL and opaque std forms) + cookbook/gen7/C0280.md | cookbook only
C0281 | TECHNIQUE | C0479 (x87 and float codegen forms) + cookbook/gen7/C0281.md | cookbook only
C0283 | TECHNIQUE | C0479 (x87 and float codegen forms) + cookbook/gen7/C0283.md | validation.md, cookbook only
C0289 | OTHER | cookbook/gen7/C0289.md | validation.md, cookbook only
C0299 | OTHER | cookbook/gen7/C0299.md | validation.md, cookbook only
C0301 | OTHER | cookbook/gen7/C0301.md | cookbook only
C0307 | OTHER | cookbook/gen7/C0307.md | cookbook only
C0313 | TECHNIQUE | C0489 (Struct layout, copies and intrinsics) + cookbook/gen7/C0313.md | validation.md, cookbook only
C0328 | TECHNIQUE | C0480 (Stack slots, frame layout and temporaries) + cookbook/gen7/C0328.md | cookbook only
C0332 | TECHNIQUE | C0482 (Call-argument, load and store scheduling) + cookbook/gen7/C0332.md | validation.md, cookbook only
C0333 | TECHNIQUE | C0480 (Stack slots, frame layout and temporaries) + cookbook/gen7/C0333.md | cookbook only
C0334 | TECHNIQUE | C0480 (Stack slots, frame layout and temporaries) + cookbook/gen7/C0334.md | cookbook only
C0336 | TECHNIQUE | C0479 (x87 and float codegen forms) + cookbook/gen7/C0336.md | cookbook only
C0337 | TECHNIQUE | C0486 (Dtors, ??_G, implicit members, virtuals and inlining) + cookbook/gen7/C0337.md | cookbook only
C0339 | TECHNIQUE | C0486 (Dtors, ??_G, implicit members, virtuals and inlining) + cookbook/gen7/C0339.md | validation.md, cookbook only
C0340 | TECHNIQUE | C0479 (x87 and float codegen forms) + cookbook/gen7/C0340.md | cookbook only
C0342 | TECHNIQUE | C0480 (Stack slots, frame layout and temporaries) + cookbook/gen7/C0342.md | cookbook only
C0343 | TECHNIQUE | C0484 (Loops: induction variables and strength reduction) + cookbook/gen7/C0343.md | cookbook only
C0344 | TECHNIQUE | C0480 (Stack slots, frame layout and temporaries) + cookbook/gen7/C0344.md | cookbook only
C0346 | TECHNIQUE | C0480 (Stack slots, frame layout and temporaries) + cookbook/gen7/C0346.md | validation.md, cookbook only
C0349 | TECHNIQUE | C0479 (x87 and float codegen forms) + cookbook/gen7/C0349.md | cookbook only
C0350 | TECHNIQUE | C0480 (Stack slots, frame layout and temporaries) + cookbook/gen7/C0350.md | cookbook only
C0351 | TECHNIQUE | C0486 (Dtors, ??_G, implicit members, virtuals and inlining) + cookbook/gen7/C0351.md | cookbook only
C0352 | TECHNIQUE | C0481 (Register stand-ins and live ranges) + cookbook/gen7/C0352.md | validation.md, cookbook only
C0355 | TECHNIQUE | C0480 (Stack slots, frame layout and temporaries) + cookbook/gen7/C0355.md | validation.md, cookbook only
C0356 | TECHNIQUE | C0479 (x87 and float codegen forms) + cookbook/gen7/C0356.md | validation.md, cookbook only
C0358 | OTHER | cookbook/gen7/C0358.md | cookbook only
C0360 | TECHNIQUE | C0484 (Loops: induction variables and strength reduction) + cookbook/gen7/C0360.md | cookbook only
C0361 | TECHNIQUE | C0482 (Call-argument, load and store scheduling) + cookbook/gen7/C0361.md | validation.md, cookbook only
C0362 | TECHNIQUE | C0487 (Relink, fold-VA, COMDAT and .rdata walls) + cookbook/gen7/C0362.md | cookbook only
C0363 | OTHER | cookbook/gen7/C0363.md | validation.md, cookbook only
C0373 | TECHNIQUE | C0487 (Relink, fold-VA, COMDAT and .rdata walls) + cookbook/gen7/C0373.md | validation.md, cookbook only
C0374 | OTHER | cookbook/gen7/C0374.md | validation.md, cookbook only
C0389 | OTHER | cookbook/gen7/C0389.md | cookbook only
C0396 | TECHNIQUE | C0486 (Dtors, ??_G, implicit members, virtuals and inlining) + cookbook/gen7/C0396.md | validation.md, cookbook only
C0397 | OTHER | cookbook/gen7/C0397.md | validation.md, cookbook only
C0401 | TECHNIQUE | C0487 (Relink, fold-VA, COMDAT and .rdata walls) + cookbook/gen7/C0401.md | validation.md, cookbook only
C0402 | OTHER | cookbook/gen7/C0402.md | validation.md, cookbook only
C0403 | OTHER | cookbook/gen7/C0403.md | validation.md, cookbook only
C0405 | OTHER | cookbook/gen7/C0405.md | validation.md, cookbook only
C0408 | TECHNIQUE | C0488 (Message overrides, creationFunc and generated RegisterMe units) + cookbook/gen7/C0408.md | cookbook only
C0413 | TECHNIQUE | C0487 (Relink, fold-VA, COMDAT and .rdata walls) + cookbook/gen7/C0413.md | validation.md, cookbook only
C0417 | OTHER | cookbook/gen7/C0417.md | validation.md, cookbook only
C0423 | OTHER | cookbook/gen7/C0423.md | validation.md, cookbook only
C0424 | OTHER | cookbook/gen7/C0424.md | cookbook only
C0425 | OTHER | cookbook/gen7/C0425.md | validation.md, cookbook only
C0437 | OTHER | cookbook/gen7/C0437.md | validation.md, cookbook only
C0438 | OTHER | cookbook/gen7/C0438.md | cookbook only
C0440 | OTHER | cookbook/gen7/C0440.md | validation.md, cookbook only
C0444 | OTHER | cookbook/gen7/C0444.md | cookbook only
C0446 | OTHER | cookbook/gen7/C0446.md | validation.md, cookbook only
C0447 | OTHER | cookbook/gen7/C0447.md | validation.md, cookbook only

## Citations

- Step 5 rewrote 122 bare tokens of demoted ids in 37 files (docs/ops/validation.md 77, 36 live cookbook entries);
  token-only, line counts and line endings unchanged; validation.md 5,084 lines; its name_sites marks untouched.
- After: `PY tools/cited_ids.py` exit 0, dangling 0, next id C0490 held by none; 0 bare citations of a demoted id in
  the scan set. Bare citations of multi-row cookbook ids: 838 = T3.c2's 839 less the C0020 index title (now
  cookbook/gen4/C0256); per id identical otherwise.
- Cited by the card, START_HERE.md, CONVENTIONS.md, GENERATION_PLAN.md, PHASE_PLAN.md or a top-level rule: 57 live
  cookbook ids, all with a live row (PHASE_PLAN.md also names C0100, C0308, C0383 and C9999 in prose; none had a
  live row before T3).
