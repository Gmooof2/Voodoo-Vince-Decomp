# Ruling packet 8.3 (K27-K37)

8.3 T2, 2026-12-16, for the sitting (T3). Names, VAs and counts only (D46). Nothing is applied: every trial ran on
scratch copies under `.run/8.3/t2/`, since deleted; `config/` is unchanged (R1145). D151 at this stop.

- Each item is at most 10 lines (D151 cl.7-8): settles and rows; evidence; could be wrong; rule, tool, task, control;
  Caught by; options by effect; recommendation and confidence last. A waiver item (W) names what accepting records
  and how a wrong accept shows.
- The long form, every measurement and each waiver block (D151 cl.4-5): `docs/evidence/gen8/packet_8.3/detail.md`.
  Part pages and their scripts, same folder: literals, name_form, statics, routes, hand_pins, inherited.
- Blind briefs verbatim: `phase-ends/current/logs/T2.blind.md` (B1 slot lines, B2 literal class, B3 static class).
- "Freed" = held rows whose every need the item settles, by replanting its lines on one scratch pin copy (pin_rows
  replant + candidates.compute, C0511). Not a match count: no relink, re-cut or gate ran.

## The items

- K27 (a) C1 literals by content · W1 · 348 keys: a string or float constant in retail .rdata named by the one
  prototype `??_C@`/`__real@` public with byte-equal content (318 have one; 5 conflicts; 313 plantable) · measured:
  313 of 313 lines admitted, 62 rows 27,810 B freed alone, 133 rows with co-blockers (the census's 74 counted 30
  unnamed keys) · could be wrong (B2): equal bytes need not be the literal: a look-alike read as data, a second
  retail copy, an unnamed prototype copy, an unfixed length · checks A-D refuse those (310 pass; all 5 conflict keys
  fail B and C, so they stay needs, no exception) · rule: new "literal by content" (next free D id), beside D102;
  tool: a name_sites route, T9, one planted control per condition; no pin_rows change · Caught by: pin_rows'
  literal() at the pin; the gate's bytes at each row's match; nothing for a retail-only `static const` · options:
  strings and floats under A-D (62 rows) / strings only (290 keys, 59 rows) / T9's dry run first / decline ·
  Recommended: strings only. Confidence high on names (B2: 6 of 6), medium on yield (no row yet attempted).
- K28 (b) C2, C3 name form · W2 · a static the prototype PDB holds only as a non-public record · scratch compile
  (M6): our object emits `_g_CurrentFont` and `_huft_build`; cl 13.10 names a file-scope static `_N`, C or C++; the
  record name as written never clears the gate's byte layer, `_N` does · U = 47 keys nameable so (45 data, 2 C
  procs), each screened (one record, same unit, exact start, width fits); 38 shared-name keys, 5 `$S` guards, 31
  function-local and 15 C++ static functions are not nameable (D78) · measured: 47 of 47 lines admitted by the
  existing hand tags (7.1 precedent, C0106), 30 rows 9,366 B freed · could be wrong (B3): a guard or local taken for
  a file-scope static (screened out); 25 keys rest on one site; objdiff's view before a re-cut not established ·
  D78, D108, D119 met, D113 not (hand route) · task: 47 pin_hand lines at T10 · Caught by: hand checks at the pin;
  the gate's byte layer at each match · options: pin U at the re-cut / one row through a re-cut first / a route
  (T5-T6) / the record name (shown not to work) / decline · Recommended: pin U. Confidence medium. Not in the floor.
- K29 (c) C6 library data · 5 keys, 10 rows · none needs a name: all 5 lie inside `_D3D__RenderState` (0x001674E0,
  record size 664) and our object refers to them as table plus offset, which the byte layer resolves · what blocks
  them: unsized `xbsymdb unverified` label rows of config/retail/symbols.txt inside the table · measured: deleting
  the 11 label rows 0x00167650..0x00167738 resolves all 5; 9 rows 4,961 B freed; 0 passing rows fail; 3 matched rows
  cite a removed label and keep their resolution · could be wrong: how the re-cut's objects and objdiff treat the
  dropped labels is not established · rule: none new (V7.2-P8 removed a label the same way) · symbols.txt is LISTED:
  in T10's re-cut with T11's review, or its own review and landing pair · Caught by: the gate on the 3 matched rows,
  the re-cut proof · options: delete the 11 rows / delete all 23 (same figures) / 5 hand lines (no name has
  evidence, D78) / decline · Recommended: delete the 11 with the re-cut. Confidence medium-high. Not in the floor.
- K30 (d) C4, C5 · 72 keys in .text (10 rows alone), 17 in .data (1 row) · the only evidence for C4, bytes
  masked-equal to one prototype proc, names 1 target of 71 (51 have no twin); C5 has no prototype target on any row
  · re-run equals the census · Caught by: nothing admitted · options: no ruling / rule a class with no evidence ·
  Recommended: no ruling. Confidence high.
- K31 (e) C8 and K20 · class V refuses 261 `??_7` pins `storer-sibling`; only 2 are a need of a held row (0 rows
  alone, 4 with co-blockers) · K20's storer distinction holds for 7 of 261 and neither live key · a ruling would
  amend D153 in pin_rows (LISTED) for 0 rows · options: defer again / rule it now · Recommended: defer; K19 stands
  (`??_7FFlyController` never a hand pin). Confidence high.
- K32 (f) route groups no re-run settles · callee-bytes bytes-differ 77 keys (50 rows): the callee's body changed
  since the prototype; settled by matching the callee, not by a ruling · class V no-own-store 26 (0 rows) and
  slot-count-differs 8 (6 rows): the route's own identity checks · class S 22 (12 rows): the rule needs exactly one
  prototype caller; a multi-caller form is the one ruling with yield (31 rows with co-blockers), no evidence prepared
  · class V passes 2: no ruling, T10 runs `--promote-class` · 0x000FEF28: a name over Ghidra's 2,000 characters, a
  tool fix outside LISTED · 0x001672D4: a site-only pin with no byte evidence · Caught by: nothing admitted ·
  options: no ruling / ask for class S multi-caller evidence next pass · Recommended: no ruling; class S multi-caller
  and the 0x000FEF28 ingest fix go to the next plan. Confidence high.
- K33 (g) the 14 ruling keys · relink-refused 11 (11 rows 1,745 B) is five mechanisms, not one (C0512): only
  0x00030F6F and 0x00032622 fit a rule for out-of-line copies of folded COMDATs; 4 keys need matching first, 3 need
  pins, 2 a section-size cause not yet known · a relink change is a gate change (D149, T7-T8) · Recommended: no
  relink rule this phase (2 rows). Confidence high · stdsig 2 keys: 22 rows 4,567 B (and 23 more waiting on names)
  are game functions with a std type in their signature; all trip the library filter on `@std@@` alone · letting
  them in means opaque std declarations from the VC 7.1 headers (C0096); a wrong one fails at objdiff, no false pass
  · tool: candidates.py, pool_buckets.py (not LISTED), a plain task · Caught by: the gate on every row ·
  Recommended: let the 22 into the lane. Confidence medium on yield · held-d78 1 key (13 B): keep held (the 4.3
  ruling, D78).
- K34 (h) walls needing a ruling · AsyncFileHandler ReadAsync 0x00037213, WriteAsync 0x00037237: retail pops 12
  (and so does the base at slots 11, 12); the PDB names carry 16; callers push 3 · options: keep held / pin the PDB
  names (refused by the callee-pop hold-check, frees no row) / declare the 3-argument form (no PDB name for it, D78,
  D108) · no option frees a row alone · Recommended: keep held. Confidence high · rule-wall notes filed in 8.2: 2;
  0x00107FBF is K36; 0x0007E082 CymbalsMain is a fold VA two classes' `??_G` claim (C0390), K33's relink family:
  stays a wall.
- K35 (i) hand pins · W3 · 13 of the 15 callee-unnamed notes are stale: their callees are already named; retire the
  notes (C0514) · 7 lines proposed, all admitted together on scratch (3 planted wrong lines refused): slot lines
  under D140 (i)-(iv) 0x0007BAF2, 0x00075A65, 0x000E383B, 0x0002C057, 0x0011FFDC; caller-correspondence lines
  0x0005FD07 and 0x001030F8 (`_Buy`: a prototype fold of two names, chosen by the caller's class) · 0x0011FFDC and
  0x0005FD07 are R1350's FUN_ targets: naming them closes 8.2 T9 D1's waiver · no name has evidence 5 (0x00071473,
  0x0021EE68, 0x000AAC14, 0x0001B125, 0x000E1418) · rows freed at pin level 0 · Caught by: pin_rows' hand and (iv)
  checks for the 5 slot lines; nothing for the 2 caller lines; the gate's bytes at each match · no blind reading
  was run for this item · options: all 7 / hold `_Buy` / a blind reading of the 2 caller lines first / none ·
  Recommended: all 7 and retire the 13 notes. Confidence high on 6, medium on `_Buy`.
- K36 (j) inherited pins · W4 · the 4 rows the floor counts · `??0ActivatorMain` 0x00107F5C: no route raises it
  (`route-near:no-agreeing-site`: its one corresponding caller is a pin row; C0515); proposed hand retag with its
  bullet · then `??_7ActivatorMain` 0x001EF888 passes class V (a route row) · reorder so `??_GActivatorMain` and
  `??_GDigitalClockHud` are the cut labels (C0199) · replant of all three: 0 fails; ctor and creationFunc pass; the
  two `??_G` rows wait only on the cut label · could be wrong: another class's ctor behind a fold; B1 found the same
  table by this ctor · Caught by: the gate's bytes on the ctor's draft (objdiff 100 at 8.2 T12) · options: all /
  decline the hand line (the trio stays held, floor 4,076) · Recommended: all. Confidence high.
- K37 (k) the IV_UNCOMPUTABLE waiver (R1345) · W5 · blind reading B1, quoted: "In six of them the VA sits at the
  same slot in the base class's own retail table. Line 4 does not: there the base slot is pure." · it found the
  tables itself: SwampSceneNode 0x001EAFDC, BasicDoorMain 0x001EF788, ActivatorMain 0x001EF888; no difference from
  the measuring run · pins: SwampSceneNode's table passes class V today, ActivatorMain's after K36; BasicDoorMain's
  needs a hand line resting on a site-corr storer · then 6 of 7 lines are checked and hold; `?Write@ZipFileHandler`
  (matched) stays waived: its base slot is pure, so (iv) has nothing to compare · Caught by: the (iv) check for the
  6; B1 alone for the BasicDoorMain table · options: both tables / route rows only (5 lines) / leave the waiver ·
  Recommended: both. Confidence high, medium on BasicDoorMain's line.

## Item-to-task map (for Claude at the sitting, R1224, R1268)

- T5-T6 (pin_rows): not needed under the recommendations (K27 uses a tag pin_rows already admits; K28 uses the
  existing hand tags). Needed only if K28 is ruled "a route", K31 is ruled now, or a conflict key gets an exception.
- T7-T8 (relink): not needed if K33's relink rule is declined (recommended).
- T9 (class routes): needed if K27 is admitted; not needed if no class is admitted.
- T14's class part: needed if K28 or K29 is a yes; its hand-pin part stays for K35.
- T10 carries what is ruled: K27's lines from T9, K28's 47 lines, K29's 11 deleted rows, K35's 7 lines and 13
  retired notes, K36's retag, table row and reorders, K37's table rows, class V passes 2, the 12 t82rpending keys
  and 0x0007002F's 3 keys (R1348, R1349).
- New for Claude to add: a review and landing pair for config/retail/symbols.txt if K29 is ruled outside the re-cut,
  the landing set `next`; a plain task for K33's stdsig filter if ruled yes.
- T4 files: K27's rule, K28's `_N` form if ruled, K33's filter wording, and each declined item with its pick.

## Floor (D8), restated from the C1 measurement

- Start 4,075; the four inherited rows (K36) give 4,079.
- C1 measured: 62 rows freed alone by the 313 plantable keys (the plan estimated about 65 at 318); 59 under the
  recommended strings-only ruling. None was ever attempted, so "about half match" stays an estimate.
- Floor 4,108 if K27 is ruled strings only (4,079 + 29); 4,110 with floats (the plan's figure); 4,079 if declined.
  The recommended ruling is 2 under the plan's 4,110: a Changes line with the developer's word (R1356).
- Not in the floor: K28 (30 rows freed), K29 (9), K33's stdsig (22 rows enter the lane), K35.

## Picks (8.3 sitting 2026-12-16; filed by T4)

The developer: "Yes, rule as revised (recommended)" on every item; full filing `docs/ops/validation/gen8.md` "8.3 Rulings"
(V8.3-R1..R17).
- K27: strings only under A-D, conditional on T9's controls (one plant per condition plus a 4-aligned mid-string
  target, all refused; keys passing A only by alignment and preceded by printable text held); floats held. D161.
- K28: the 47 `_N` hand lines at T10 except 0x001C8330 (held); initial-bytes scan first; one writable-static row first
  in the batch. D162.
- K29: delete the 11 label rows with T10's re-cut; restore and re-run under a new tag if a matched row drops.
- K30, K32: no ruling. K31: defer, K19 stands. K33a: no relink rule. K33b: yes (T17), D163. K33c, K34: keep held.
- K35: 5 slot lines and the 13 note retirements at T10; the 2 caller lines only after T18's blind reading agrees.
- K36: all, plus the ctor's vptr store count in its bullet (T18).
- K37: route rows only (SwampSceneNode); BasicDoorMain's hand table not pinned; pin_hand:98 and :87 stay waived.
- Floor 4,108; 4,079 if T9's controls fail. Superseded: T5-T8.
