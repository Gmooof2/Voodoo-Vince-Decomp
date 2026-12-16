# Phase 8.2 T1.c2: live cookbook rows that may leave today

Rule: docs/evidence/gen8/cookbook_trim_8.1.md:9-40 (8.1 T3), applied to the working tree of tracked files.
Script: docs/evidence/gen8/tidy_8.2_leave_set.py (all tracked files, `git grep -n -I -w -E C[0-9]{4}`; so config/, `Cx/Cy` pairs and range ends are seen directly).

## Counts
- index rows: 385 (distinct ids 385; ids with 2+ rows: none)
- stub rows (one-line reservation file): 0 
- rows with no top-level file: 0 
- live rows: 385
- live ids with an archived namesake (cookbook/gen*/INDEX.md): 132
- candidates (may leave): 47
  - TECHNIQUE 16, OTHER 30, unclassed 1
- stay: 338

## Candidates

id | class | title | cited only by (non-keepers; excluding cookbook/INDEX.md row and own file)
---|---|---|---
C0001 | TECHNIQUE | RegisterMe ctor in an /EHa unit without retail EH frame: explicit local + hand _Tidy(true) | PhaseEnd x2; cookbook x2; discussion x1; evidence x7; gen-qualified (.claude-state/journal/2026-11-13.md) x5; gen-qualified (.claude-state/journal/2026-11-14.md) x3; gen-qualified (.claude-state/journal/TOPICS.md) x1; gen-qualified (cookbook/C0488.md) x2; gen-qualified (docs/ops/validation/gen3.md) x1; gen-qualified (phase-ends/phase-6.3/logs/T15.md) x1; gen-qualified (phase-ends/phase-6.3/logs/T15.progress.md) x1; gen-qualified (phase-ends/phase-6.3/tasks/T15.md) x1; gen1-5 phase x7; gen6 summary (not live, M44) x6; journal x88; log x14; research x2; validation x1
C0004 | TECHNIQUE | Small-row batch after cuts: re-test old guards, row-end LAB_ walls, operator== order, two PDB records | PhaseEnd x3; UNNAMED phase-ends/RESEARCH_INDEX.md x1; cookbook x2; docs/carry x3; evidence x7; gen-qualified (cookbook/C0482.md) x2; gen1-5 phase x4; gen6 summary (not live, M44) x2; gen6-8 non-summary phase file x3; journal x76; log x15; research x12; validation x1
C0007 | TECHNIQUE | Batch 129+: slot packing by first definition, pointer-read inline results, hoisted cvttss2si, x87 scale wall | PhaseEnd x3; cookbook x4; docs/carry x1; evidence x8; gen-qualified (cookbook/C0480.md) x2; gen1-5 phase x5; gen6 summary (not live, M44) x2; gen6-8 non-summary phase file x3; journal x76; log x7; research x3
C0009 | OTHER | Import-time temp dir leaks from killed spawn workers; one owner per tree, lock-guarded sweep | PhaseEnd x2; cookbook x3; docs/carry x1; evidence x5; gen1-5 phase x6; gen6 summary (not live, M44) x2; journal x23; log x6; research x5
C0013 | TECHNIQUE | Generator wave after a pin re-cut: match_one hides cl diagnostics; access in the mangled name; units.toml sed trap | PhaseEnd x3; cookbook x2; evidence x4; gen-qualified (cookbook/C0488.md) x2; gen-qualified (phase-ends/phase-6.4/logs/T4.c1.md) x1; gen1-5 phase x6; gen6 summary (not live, M44) x1; gen6-8 non-summary phase file x6; journal x36; log x15; research x2
C0015 | OTHER | Commit only your own staged paths: git commit --only from a pathspec file; hooks see the temp index | PhaseEnd x2; cookbook x3; discussion x2; docs/carry x1; evidence x5; gen-qualified (docs/ops/validation/gen5.md) x1; gen-qualified (phase-ends/phase-6.4/logs/T4.c1.md) x1; gen1-5 phase x9; gen6 summary (not live, M44) x2; journal x42; log x11; research x2
C0018 | OTHER | Lever removal trial on a matched row: probe_form --flip 0, base and rm tags, diff rm against base | PhaseEnd x2; cookbook x5; docs/carry x1; evidence x7; gen-qualified (phase-ends/phase-6.4/logs/T4.c1.md) x1; gen1-5 phase x7; gen6 summary (not live, M44) x2; gen6-8 non-summary phase file x1; journal x39; log x9; research x2; retired x1; validation x2
C0021 | OTHER | Parallel pin coders: replant against HEAD's pin_hand.txt and symbols_pin.txt, not the tree's | PhaseEnd x3; UNNAMED phase-ends/RESEARCH_INDEX.md x1; cookbook x6; evidence x11; gen-qualified (docs/evidence/gen8/tidy_8.2_leave_set.md) x1; gen-qualified (phase-ends/phase-6.4/logs/T4.c1.md) x1; gen-qualified (tools/ghidra_scripts/RenameDuplicates.java) x1; gen1-5 phase x16; gen6 summary (not live, M44) x2; gen6-8 non-summary phase file x3; journal x47; log x10; research x7; retired x1
C0038 | TECHNIQUE | Generator wave after a re-cut: shells below bases; i10 rows sink a batch via pin_rows | PhaseEnd x3; cookbook x2; evidence x4; gen-qualified (cookbook/C0488.md) x2; gen1-5 phase x4; gen6 summary (not live, M44) x2; journal x23; log x7; research x3
C0050 | TECHNIQUE | Mid-tail wave 2: real xtree _Insert drags string helpers (decl-only, xstring first); /O1 switch and stand-in levers | PhaseEnd x3; cookbook x3; evidence x9; gen-qualified (cookbook/C0485.md) x2; gen-qualified (phase-ends/phase-6.4/logs/T4.c1.md) x1; gen-qualified (tools/xbdm_probe.py) x1; gen1-5 phase x12; gen6 summary (not live, M44) x2; journal x34; log x12; research x6; validation x1
C0051 | TECHNIQUE | 129+ tail rows: screen own-pin size, near-corr lane row, vptr/literal pins before slicing | PhaseEnd x2; cookbook x2; evidence x4; gen-qualified (cookbook/C0481.md) x2; gen1-5 phase x4; gen6 summary (not live, M44) x3; gen6-8 non-summary phase file x3; journal x29; log x6; research x3; validation x2
C0074 | TECHNIQUE | /O1 then-block first: bool flag reverses order; fabs<cos x87 with pragma intrinsic; --paths in git's case | PhaseEnd x3; cookbook x3; evidence x5; gen-qualified (cookbook/C0483.md) x2; gen1-5 phase x3; gen6 summary (not live, M44) x2; journal x20; log x5
C0077 | OTHER | Scratch driver proves a new O13 control entry before the lock write (stub verifier_lock.check in-process) | PhaseEnd x3; cookbook x3; discussion x1; evidence x4; gen1-5 phase x6; gen6 summary (not live, M44) x4; gen6-8 non-summary phase file x2; journal x30; log x7; validation x3
C0078 | TECHNIQUE | Held tree rows with no draft: write from Critter's matched xtree; in-class _Dec fixes regs | PhaseEnd x3; cookbook x2; evidence x6; gen-qualified (cookbook/C0485.md) x2; gen1-5 phase x6; gen6 summary (not live, M44) x2; journal x21; log x7; validation x1
C0079 | OTHER | Inherited pycache prefix: trust only a held owner lock in your own run dir; lazy-import shadows | PhaseEnd x3; cookbook x3; evidence x7; gen1-5 phase x10; gen6 summary (not live, M44) x1; journal x20; log x5; research x1; retired x1
C0122 | TECHNIQUE | Implicit dtors via [[emitter]] row; /O1 call-argument branch forms | PhaseEnd x1; cookbook x8; evidence x3; gen-qualified (cookbook/C0486.md) x2; gen1-5 phase x9; gen6 summary (not live, M44) x1; gen6-8 non-summary phase file x10; journal x54; log x13; research x3
C0143 | TECHNIQUE | Near-lane change class: debug new(file, __LINE__) line constant shifted | PhaseEnd x2; evidence x8; gen1-5 phase x8; gen6 summary (not live, M44) x1; gen6-8 non-summary phase file x5; journal x34; log x11
C0163 | OTHER | Reuse a verifier-locked tool's internals: repoint its scratch constant at import, never edit | PhaseEnd x1; cookbook x2; evidence x3; gen1-5 phase x11; gen6 summary (not live, M44) x3; gen6-8 non-summary phase file x2; journal x35; log x9; research x1
C0174 | TECHNIQUE | Reordering function bodies in a matched unit: what keeps the bytes | PhaseEnd x1; discussion x2; evidence x6; gen1-5 phase x4; gen6 summary (not live, M44) x1; journal x16; log x6; research x4
C0240 | TECHNIQUE | _Tree rows on the VC 7.1 base chain; inline-throw _Insert/erase walled; fold ??_G alias and unnamed _Lbound relink reds | PhaseEnd x1; cookbook x2; evidence x9; gen-qualified (cookbook/C0485.md) x2; gen1-5 phase x1; gen6 summary (not live, M44) x1; journal x18; log x11; research x1; validation x1
C0312 | OTHER | Route-tool controls in memory: one Route, copy.copy per control, teeth by running them before the fix | PhaseEnd x1; cookbook x3; evidence x5; gen1-5 phase x3; gen6 summary (not live, M44) x1; gen6-8 non-summary phase file x10; journal x15; log x6; research x2; validation x3
C0407 | TECHNIQUE | Small amb-lane rows after a re-cut: emitter rows, fold-name probe, both-define definer | PhaseEnd x1; evidence x3; gen-qualified (cookbook/C0487.md) x2; gen1-5 phase x2; gen6 summary (not live, M44) x2; journal x8; log x2
C0411 | TECHNIQUE | Attempted-open rows after later pins: re-run as drafted, vptr-store pin need, small form fixes | PhaseEnd x1; evidence x7; gen-qualified (cookbook/C0486.md) x2; gen1-5 phase x2; gen6 summary (not live, M44) x1; journal x17; log x7; validation x2
C0432 | OTHER | Run one gate control in-process; control_only.py stale; State plant via _STATE copy | PhaseEnd x1; cookbook x1; evidence x3; gen1-5 phase x2; gen6 summary (not live, M44) x1; gen6-8 non-summary phase file x7; journal x40; log x12; research x5; validation x3
C0454 | OTHER | Session-start canary: id subset of the full case list; controls mutate scratch settings | PhaseEnd x1; evidence x3; gen6 summary (not live, M44) x3; gen6-8 non-summary phase file x2; journal x5; log x1; validation x1
C0455 | OTHER | Marker liveness via writer creation FILETIME (pid reuse); splice-HEAD DNF for a tool's own self-test | PhaseEnd x1; evidence x3; gen6 summary (not live, M44) x4; journal x6; log x3; validation x1
C0456 | OTHER | Hook shim with last-known-good fallback: a broken guard never locks out | PhaseEnd x1; evidence x3; gen6 summary (not live, M44) x1; journal x4; log x1
C0457 | OTHER | Deny edits to settings.json: one Edit, last; stage and canary first | PhaseEnd x1; evidence x3; gen6 summary (not live, M44) x1; journal x4; log x1
C0458 | OTHER | Guard-file install from a subagent is denied: stage, canary, developer installs | PhaseEnd x1; evidence x3; gen6 summary (not live, M44) x2; journal x2; log x1
C0459 | OTHER | Shared text with stated hashes: retriever copy, recompute hashes, local notes in unhashed header | PhaseEnd x1; evidence x3; gen6 summary (not live, M44) x1; journal x6
C0460 | OTHER | Per-object memo for a hot decode in a locked tool; prove the store append-only | PhaseEnd x1; evidence x3; gen6 summary (not live, M44) x4; gen6-8 non-summary phase file x4; journal x16; log x2; research x1; validation x1
C0462 | OTHER | Live Edit-tool probe: tool validation runs before hooks and permission rules | PhaseEnd x1; evidence x3; gen6 summary (not live, M44) x3; journal x12; log x10
C0463 | OTHER | Name check merging overloads: drop procs with fewer names than the call's named params | evidence x3; gen6 summary (not live, M44) x1; log x2
C0464 | OTHER | Comparing objs from two src roots: equal-length roots (.file aux shifts reloc indices); ignore .debug$S | cookbook x1; evidence x3; gen6 summary (not live, M44) x1; journal x2; log x2
C0465 | OTHER | Timing runs: wait for idle CPU (<=25% over 8 s); time lanes alone in fresh processes (GIL) | evidence x3; gen6 summary (not live, M44) x1; gen6-8 non-summary phase file x2; journal x6; log x5; research x2; validation x2
C0466 | OTHER | Timing match_one repeatedly on a matched row: scratch src copy with unique comment plus scratch --ledger | evidence x3; gen6 summary (not live, M44) x1; journal x1; log x2
C0467 | OTHER | Two hashlib digests over one file: one chunked read, second digest on a thread | evidence x3; gen6 summary (not live, M44) x1; log x2
C0469 | OTHER | Headless Ghidra: reuse an analysed project copy with -process -noanalysis; check for re-analysis | evidence x3; gen6 summary (not live, M44) x1; journal x1; log x2
C0470 | OTHER | Control a commit-path tool: load it from git show REV:path into a stubbed scratch tree | evidence x3; gen6 summary (not live, M44) x1; log x2
C0471 | OTHER | Verbatim-move check: diff against the pre-move commit, not HEAD | evidence x3; gen6 summary (not live, M44) x1; log x2
C0472 | OTHER | Plant into a child process via scratch sitecustomize.py on PYTHONPATH; no sibling imports at load | evidence x3; gen6 summary (not live, M44) x1; journal x3; log x2
C0473 | OTHER | Marker control: poll the marker folder during the run, redirect TIMING_DIR | evidence x3; gen6 summary (not live, M44) x1; log x2
C0474 | TECHNIQUE | Prove a declaration-only lever (noreturn) by twin compile at one path, .text bytes+relocs, stamp zeroed | evidence x3; gen6 summary (not live, M44) x1; journal x2; log x2
C0475 | OTHER | Per-name memo over a stream scan still rescans: build one index in one walk | evidence x3; gen6 summary (not live, M44) x1; journal x1; log x2
C0476 | OTHER | Plant a fault on one headless-Ghidra route: key on sun.java.command | evidence x3; gen6 summary (not live, M44) x1; journal x3; log x2
C0477 | OTHER | A stamp stored inside a content-digested cache dir must be excluded from the digest | PhaseEnd x1; evidence x4; gen6 summary (not live, M44) x5; journal x9; log x8
C0501 | ? | Declaration-level levers: access labels, source order, debug-new line constants, noreturn | evidence x1

Candidates inside a keeper's `Cx-Cy` range (interior, not an end; T3 counted ends only, left in the set): none

## Stayers by weakest keeper

weakest keeper | count | ids
---|---|---
gen7 summary | 128 | C0008 C0011 C0014 C0016 C0019 C0020 C0027 C0028 C0036 C0040 C0043 C0053 C0057 C0058 C0060 C0075 C0076 C0081 C0083 C0095 C0099 C0102 C0103 C0105 C0106 C0107 C0108 C0110 C0112 C0113 C0114 C0116 C0121 C0126 C0131 C0134 C0155 C0160 C0161 C0164 C0165 C0166 C0167 C0170 C0171 C0175 C0178 C0182 C0183 C0184 C0185 C0186 C0187 C0188 C0189 C0193 C0194 C0195 C0196 C0197 C0198 C0199 C0200 C0227 C0254 C0255 C0256 C0286 C0287 C0290 C0291 C0292 C0295 C0297 C0298 C0300 C0302 C0303 C0305 C0306 C0310 C0311 C0315 C0316 C0318 C0319 C0320 C0329 C0335 C0338 C0364 C0367 C0368 C0371 C0378 C0382 C0384 C0385 C0386 C0387 C0388 C0390 C0392 C0393 C0394 C0395 C0398 C0399 C0400 C0404 C0409 C0415 C0418 C0419 C0420 C0422 C0427 C0429 C0431 C0433 C0434 C0441 C0442 C0443 C0448 C0449 C0461 C0478
gen8 summary | 26 | C0017 C0327 C0357 C0468 C0479 C0480 C0481 C0482 C0483 C0484 C0485 C0486 C0487 C0488 C0489 C0490 C0491 C0492 C0493 C0494 C0495 C0496 C0497 C0498 C0499 C0500
generated docs/matching report | 48 | C0010 C0041 C0059 C0065 C0084 C0085 C0090 C0092 C0093 C0096 C0101 C0123 C0129 C0132 C0135 C0136 C0140 C0141 C0142 C0145 C0154 C0191 C0192 C0203 C0211 C0219 C0225 C0233 C0244 C0249 C0250 C0264 C0273 C0275 C0321 C0324 C0325 C0331 C0345 C0353 C0354 C0359 C0366 C0369 C0377 C0410 C0412 C0430
docs/ops|matching page | 26 | -
src comment | 52 | -
tool | 29 | -
config | 9 | -
rule | 2 | -
plan | 1 | -
card-level | 11 | -
never-in-set only: listed exception in docs/ops|matching page | 2 | C0035 C0139
never-in-set only: listed exception in verifier_lock LISTED | 4 | C0044 C0047 C0304 C0309

Three weakest classes present (ids listed above): gen7 summary, gen8 summary, generated docs/matching report

## Stayers by strongest keeper (the row leaves only if this class and every weaker one stop keeping)

strongest keeper | count | ids
---|---|---
gen7 summary | 53 | C0016 C0027 C0040 C0057 C0058 C0102 C0105 C0106 C0110 C0112 C0113 C0114 C0170 C0171 C0175 C0178 C0182 C0185 C0188 C0194 C0196 C0198 C0200 C0254 C0286 C0287 C0290 C0291 C0292 C0295 C0302 C0306 C0310 C0311 C0315 C0338 C0367 C0368 C0371 C0382 C0385 C0386 C0388 C0392 C0393 C0398 C0404 C0409 C0415 C0419 C0431 C0441 C0461
gen8 summary | 18 | C0017 C0020 C0318 C0420 C0449 C0479 C0480 C0481 C0482 C0483 C0484 C0485 C0486 C0487 C0488 C0489 C0497 C0499
docs/ops|matching page | 14 | C0048 C0173 C0253 C0285 C0303 C0379 C0380 C0391 C0443 C0445 C0453 C0468 C0496 C0498
src comment | 46 | -
tool | 38 | -
config | 77 | -
rule | 7 | -
plan | 38 | -
card-level | 41 | -

src tokens outside comments (not counted as keepers): none
listed exceptions applied (archived meaning, neither keep nor block): C0012 tools/curate.py, C0012 tools/status.py, C0035 docs/ops/pa3_issues.md, C0037 tools/gate_controls.py, C0043 tools/run.sh, C0044 tools/pdb_types.py, C0047 tools/audit_public.py, C0099 tools/public_walk.py, C0112 tools/provenance_lint.py, C0139 docs/ops/pa3_issues.md, C0164 docs/ops/pa3_issues.md, C0178 tools/gate.py, C0178 tools/timing.py, C0198 tools/gate_controls.py, C0255 tools/gate_controls.py, C0255 tools/relink.py, C0256 cookbook/C0318.md, C0256 cookbook/INDEX.md, C0286 tools/pin_rows.py, C0298 tools/provenance_lint.py, C0302 tools/gate_controls.py, C0302 tools/relink.py, C0304 tools/gate_controls.py, C0304 tools/relink.py, C0305 tools/gate_controls.py, C0305 tools/relink.py, C0309 tools/gate_controls.py, C0309 tools/relink.py, C0393 tools/provenance_lint.py, C0398 tools/gate_controls.py
