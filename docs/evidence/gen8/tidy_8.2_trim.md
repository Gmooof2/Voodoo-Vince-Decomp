# Phase 8.2 T1.c6: cookbook trim under M44 as clarified

## Reading
M44 (rules/M44.md, amended 640e2b70d): live document = card, rules, tools, src, config, docs/ops and docs/matching
pages, live plan, task summaries of the current and previous generation (Gen 8, Gen 7). Gen 6 and older task
summaries do not keep a row; their citations resolve through the stub. Developer, 2026-12-15.
Leave rule otherwise as docs/evidence/gen8/cookbook_trim_8.1.md:9-40.

Script: docs/evidence/gen8/tidy_8.2_leave_set.py (T1.c2's, edited: klass() keeps only gen7/gen8 summaries; a
listed-exception bare token (cookbook_citations_8.1.md:248-306) in a keeper or never-in-set file now blocks, conservative;
CLASS filled). Output before the demote: docs/evidence/gen8/tidy_8.2_leave_set_m44.md (47 candidates = the 46 below +
C0501, the new subject entry added before that run, not leaving).
Cross-check: `git grep -l -w <id>` per candidate over all tracked files; only hits outside non-keeper areas were archived
phase PHASE_PLANs/research/discussions (not live) and two tool lines already gen-qualified (`cookbook/gen1/C0021`
tools/ghidra_scripts/RenameDuplicates.java:4, `cookbook/gen1/C0050` tools/xbdm_probe.py:10).

## Excluded (strongest keeper a Gen 6 summary, but blocked)
- C0044, C0047, C0304, C0309: bare token in a verifier_lock LISTED file (listed exceptions: archived meaning, e.g. C0044
  tools/pdb_types.py, C0047 tools/audit_public.py).
- C0035, C0139: bare token in docs/ops/pa3_issues.md (a keeper class; listed exception, archived meaning).
52 Gen-6-only rows less these 6 = 46 leaving.

## Leaving ids (46): class, destination
TECHNIQUE (16), folded verbatim, then demoted to cookbook/gen7/:
- C0480 <- C0007
- C0481 <- C0051
- C0482 <- C0004
- C0483 <- C0074
- C0485 <- C0050 C0078 C0240
- C0486 <- C0122 C0411
- C0487 <- C0407
- C0488 <- C0001 C0013 C0038
- C0501 (new, "Declaration-level levers: access labels, source order, debug-new line constants, noreturn") <- C0143 C0174 C0474
OTHER (30), archived only (cookbook/gen7/<id>.md): C0009 C0015 C0018 C0021 C0077 C0079 C0163 C0312 C0432 C0454 C0455
C0456 C0457 C0458 C0459 C0460 C0462 C0463 C0464 C0465 C0466 C0467 C0469 C0470 C0471 C0472 C0473 C0475 C0476 C0477.
In doubt read as TECHNIQUE: C0004, C0013, C0038, C0051 (batch notes holding source forms), C0474 (noreturn lever).
Read as OTHER: C0464 (obj compare method), C0463 (lint rule), C0018 (probe_form trial method), as 8.1 read compile-trial methods.
No absorbed entry had a `transfers when` line. In-body tokens rewritten: C0174 `C0163`, C0474 `C0464` -> `cookbook/gen7/...`.

## Containment proof
docs/evidence/gen8/tidy_8.2_trim_proof.py <the 16 TECHNIQUE ids>: `misses: 0 of 16` (before and after the demote).
Negative control: copy of cookbook/ with one line of the C0174 section deleted from C0501 (`--root <copy>`):
`MISS C0174: body not contained in C0501.md`, `misses: 1 of 16`, exit 1.

## Stubs and citations
46 one-line stubs (C0493 form) at the vacated top-level paths. gen7 blobs equal the pre-demote blobs (git rev-parse).
Gen-qualified bare tokens: 12 live cookbook entries (C0049 C0145 C0150 C0171 C0213 C0266 C0291 C0399 C0433 C0468 C0479
C0488), docs/ops/validation/gen5.md 3, gen6.md 13, gen7.md 7; token-only, pair ends (`C0236/C0240`, `C0410/C0411`) and
range end `C0432-C0436` included. Ids with gen1/gen2 namesakes checked by title and date (C0494): all meant the live entry.
cookbook/INDEX.md titles: none. Tokens in Gen 6 and older phase files stay bare.

## Counts
- cookbook/INDEX.md: 393 lines, 384 rows -> 348 lines, 339 rows (-46 +1).
- cookbook/gen7/INDEX.md: 118 -> 164 lines.
- rules/INDEX.md: 185 lines (unchanged).
