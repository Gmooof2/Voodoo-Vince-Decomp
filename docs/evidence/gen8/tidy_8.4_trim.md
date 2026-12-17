# Phase 8.4 T1.c2: cookbook trim under M44 as narrowed

## Reading
M44 (rules/M44.md, amended 85bd4e9ad): live document = card, rules, tools, src, config, docs/ops and docs/matching
pages, live plan, task summaries of the current generation only (Gen 8). Gen 7 and older task summaries do not keep a
row; their citations resolve through the stub. Developer's choice A, 2026-12-16 (plan Changes line, 8.4 T1 question).
Leave rule otherwise as docs/evidence/gen8/cookbook_trim_8.1.md:9-40; method as docs/evidence/gen8/tidy_8.2_trim.md.

Script: docs/evidence/gen8/tidy_8.2_leave_set.py (edited: klass() keeps only gen8 summaries; Gen 7 summaries named as
non-keepers; 8.4 CLASS filled). Output before the demote: docs/evidence/gen8/tidy_8.4_leave_set.md,
`live 369 candidates 48 stay 321`.
Expected 49 (C0259 + 48); C0259 stays: since the old run (`live 369 candidates 1`), router 3f6cdcd0a added the plan
Changes line phase-ends/current/PHASE_PLAN.md:150 naming it bare, so the live plan keeps it (its only keeper; every other
hit is a journal, an old phase file, validation or a cookbook entry).
C0338 is an interior id of `C0327-C0357` (config/pool_notes.toml:136 comment); range interiors are not citations
(8.1 T3 summary :67), so it leaves; the token resolves through its stub and the C0482 fold.
No candidate had a bare token in a verifier_lock LISTED file or another blocking keeper: none excluded.
No candidate is cited by the live plan's Cookbook section.

## Leaving ids (48): class, destination
TECHNIQUE (11), folded verbatim, then demoted to cookbook/gen7/:
- C0482 <- C0302 C0338 C0409
- C0486 <- C0112 C0194
- C0487 <- C0040 C0254 C0392 C0398
- C0488 <- C0393
- C0249 <- C0102 (static callee entry; C0102 cites it)
OTHER (37), archived only (cookbook/gen7/<id>.md): C0016 C0027 C0057 C0058 C0060 C0099 C0105 C0106 C0110 C0113 C0114
C0160 C0171 C0175 C0182 C0185 C0188 C0196 C0198 C0200 C0287 C0291 C0292 C0295 C0306 C0310 C0311 C0315 C0367 C0368
C0371 C0382 C0385 C0386 C0415 C0431 C0461.
In doubt read as TECHNIQUE: C0102 (cl drops an unreferenced static), C0254 (/OPT:REF link behaviour), C0392 and
C0393 (batch notes holding source forms).
Read as OTHER: C0105, C0106 (tool widening and pin pass for statics), C0057 (provenance lint traps), C0196 (re-count
method), C0368 (pin needs), as 8.1 read compile-trial and process methods.
No folded entry had a `transfers when` line. In-body tokens rewritten: C0302 and C0398 `C0040` -> `cookbook/gen7/C0040`.
Fold commit a387ee31c (sections `## gen7/<id>: <title> (<date>, <phase/task>)`, header and index tags and origin merged);
no new subject entry.

## Containment proof
docs/evidence/gen8/tidy_8.2_trim_proof.py <the 11 TECHNIQUE ids>: `misses: 0 of 11` (before and after the demote).
Negative control: copy of cookbook/ with the line "- LINK default is /OPT:REF ..." of the C0254 section deleted from
C0487 (`--root <copy>`): `MISS C0254: body not contained in C0487.md`, `misses: 1 of 11`, exit 1.

## Stubs and citations
Demote `curate.py cookbook --demote <48> --gen 7` (dry run first: 48 rows -> cookbook/gen7/; gen7 holds no namesake of
any of them). Each file in gen7, one gen7 index row per id, gen7 blobs equal the pre-demote blobs (git hash-object).
48 one-line stubs (C0493 form) at the vacated top-level paths. Commit d0b3024e6.
Gen-qualified bare tokens (94, `cookbook/gen7/<id>`): 19 live cookbook entries (C0065 C0083 C0107 C0189 C0193 C0255
C0297 C0298 C0300 C0316 C0390 C0419 C0420 C0482 C0486 C0497 C0509 C0513 C0520), docs/ops/validation/gen6.md 7,
gen7.md 63. Method C0494 (`git blame -w -M -C -C` per line): no line more than 24 h older than its gen7 row; ids with
older namesakes (C0040 C0057 C0060 C0102 C0106 C0291 C0311 C0393 C0398) read by title: all meant the demoted entry.
Token-only; line counts kept. cookbook/INDEX.md titles: none. Tokens in Gen 7 and older phase files, PhaseEnds, logs,
journals, phase-ends/*_INDEX.md and docs/evidence stay bare. tools/, src/, docs/ops pages: already gen-qualified.

## Counts
- cookbook/INDEX.md: 378 lines, 369 rows -> 330 lines, 321 rows (-48).
- cookbook/gen7/INDEX.md: 164 -> 212 lines.
- rules/INDEX.md: 192 lines (unchanged).
- Leave set re-run after the demote: `live 321 candidates 0 stay 321`.
