# Ruling packet 8.4 (K38-K45)

8.4 T12, 2026-12-17, for the sitting (T13). Names, VAs and counts only (D46). Nothing is applied: every trial ran on
scratch copies in the task scratch folder (since deleted); `config/`, `src/` and `tools/` are unchanged (R1145). D151 at this stop.

- Each item is at most 10 lines (D151 cl.7-8): settles and rows; evidence; could be wrong; rule, tool, task, control;
  Caught by; options by effect; recommendation and confidence last. A waiver item (W) names what accepting records
  and how a wrong accept shows.
- Part pages and their scripts: `docs/evidence/gen8/packet_8.4/` asm_sqrt (K38), statics (K39, K40), held (K41-K45).
- Blind briefs verbatim: `phase-ends/current/logs/T12.blind.md` (B1 the square-root sequence, B2 two data addresses,
  B3 four code addresses); answers logs/T12.b1.md, T12.b2.md, T12.b3.md.
- "Freed" is stated per item by what was measured: a scratch match_one, a scratch relink, or a pin-level replant
  (C0511). No gate, re-cut or relink of the tracked tree ran.
- A LISTED tool changed by a yes (matched_set.py, relink.py, provenance_lint.py, pin_rows.py, config/pin_hand.txt)
  needs a review and landing pair, the landing set `next` (R1268), and is then inside 8.5's D149 gate review.

## Two corrections to the plan's premises (measured here)

- K38 is not only an `__asm` question. The retail sequence is reproduced only by a `__forceinline` function with an
  `__asm` body (B1 and the measuring run agree); the one row compiled to 100 also needed two forced operators.
- K39's statics are not "zero statics in retail .data". Both lie in .data's zero-filled tail, where the linker put
  `.bss` (B2 and the measuring run agree). The plain source form is right; relink has no placement for our `.bss`.
- The 8 rows of K38: 0x000CBF57, 0x000C28FB, 0x00116013, 0x001162EF, 0x0010FE2A, 0x0009DFC9, 0x0009E321, 0x000B1D39.

## The items

- K38 the square-root form · W1 (tool rule; lifts a bar) · the 8 rows · retail holds 90 `rsqrtss` sites in 54
  functions: core A (the rows' template) 71 sites, B 18, C 1; functions A only 38, A+B 7, B only 8; buckets wall-d45
  21, reloc-data 7, reloc-code 2, wall-d78 1, wall-thinker 1, off-pool 22; no matched row holds one · original, not
  compiler output: cl 13.10 never emits fcompi/fcmovbe/ffree; 69 inline prototype sites; B1: "only `__forceinline` +
  `__asm` reproduces it with the preceding flush" · the PDB names ApproxLength (name only); that core A is its
  body is inferred (D78, D117) · M6 row 0x000B1D39 on scratch: `PASS objdiff: 100.0`, `PASS bytes: match (masked
  0)`, but only with forced `operator+`/`operator*` too (barred, D116, R1172) · open: B1 counted 49 core-A sites,
  the run 71 · amends D45, D66, D116, D117; matched_set.py:406 (LISTED) exempts one pinned text (control: one extra
  `nop` fails) · Caught by: the gate's bytes; nothing for the helper's name · options: core A now / A and B / forced
  operators too / two scratch drafts first / decline · Recommended: scratch drafts first. Confidence: low on yield.
- K39 statics in .data's tail (the plan's "zero statics in .data") · 3 held rows: 0x000DF1C5, 0x000DF2B5
  (`_searchMe` 0x00238C20), 0x000FFE20 (`_g_CurrentFont` 0x00239964) · both lie past .data's raw end (VA 0x002039E0,
  raw 0x2165C, virtual 0x3E4AC), where the linker put `.bss`; B2: "each is a file-scope `static` pointer without
  a non-zero initializer in its unit" · class: stored-and-zero 0; by mechanism 4 D162 statics, 10 rows
  (held 3, never tried 7) · 14 source forms: each that lands in .data breaches D116 or D78; the plain form reaches
  100 and bytes and is refused only at relink.py:819 (LISTED) · scratch admit, 5 lines (our `.bss` at or past the
  raw end, within the virtual size): 2 real cases admitted, 5 planted wrong refused, HEAD's set 0 symbols on the new
  path; rows cleared 0 of 3: each then meets its co-referrer (C0520), and two units need a second change (grouping,
  unmeasured) · no rule amended · Caught by: relink digest, bytes, the plants · options: admit and grouping as a pair
  after a scratch clear / admit now (0 rows) / decline · Recommended: scratch clear first. Confidence medium.
- K40 the D162 static provenance form (M46) · 31 of 44 D162 statics are declared in src; none carries the
  `NAME: proto-pdb` tag CONVENTIONS :79-80 prescribes, because the lint's name set has no S_LDATA32 records (11 a
  trailing comment, 14 a comment above, 6 nothing); 13 matched and 18 held rows reference them · option lint
  (provenance_lint.py, LISTED, 14 lines on scratch): 393 names added, the 31 pass when tagged, no current verdict
  changes, self-test 22 of 22; but the set is global, not per module: 10 other identifiers newly resolve and a
  planted cross-module static passes · option convention: record the plain-comment form; nothing reads it, so the
  name rests on pin_rows' hand check and the gate's byte layer (W2 of 8.3, already accepted) · could be wrong: a
  per-module lint may close the loosening (not measured) · Caught by: lint, its own controls; convention, nothing
  new · options: convention text only / the lint as measured (global) / a per-module lint, measured first / leave
  M46 open · Recommended: convention text only. Confidence medium-high.
- K41 the duplicated else arm · 0x0002A9F6 HannahMain::TimerEvent (333 B) · the call the later else arm makes for
  a null script is written again as the else of the null test; behaviour unchanged; byte-equal at HEAD (probe `no
  difference`; ledger T11.1) · retail has one such call: the duplicate is compiler steering, not seen in retail ·
  not on CONVENTIONS §4 (dummy locals, temporaries, reordered statements, casts, split expressions) · precedent
  landed in 8.4 T11 without a ruling: 0x000D1A27 (duplicated zero stores, redundant test, `!FAKE: c2 block layout`)
  · a yes frees 0x0002A9F6 and lifts 0x0002A4ED's co-referrer wall (undrafted) · adds no helper, type or callee
  (D78, D117 met); D116's list does not name it · Caught by: the gate's bytes · options: add "duplicated statement,
  behaviour-neutral, only in a function that then matches" to §4 (both rows) / decline and re-guard 0x000D1A27
  (4,180) / decline this one only (inconsistent) · Recommended: add the §4 line. Confidence medium-high.
  0x000BD419 `reuse` and 0x000406CC `split_kill` did not match: nothing to rule.
- K42 levers a rule barred in T11 · 11, none tried: D117 new helper 3 and D78 invented type 1 (0x000406CC); D78
  diagnostics never kept 3 (0x000406CC, 0x0002A9F6 x2); D78 callee bodies not from matched code 1 (0x0002A9F6);
  `__forceinline` operators 2 (0x000DE552, 0x000DE0F6) and one helper guard (0x000DDC1E), D116/D117 · none has a
  measured figure, so no ruling has evidence · K38's row shows the same forced-operator bar from another side ·
  Caught by: nothing admitted · options: keep barred / probe the two forced-operator rows as diagnostics (D89,
  never kept) to size a later ruling · Recommended: keep barred. Confidence high.
- K43 held pin lines · W2 (hand-pin kind) · admitted on scratch by a ruled form, 3 planted wrong lines refused:
  0x001276EA as D156 rows `??_E`/`??_G` VinceCarryHeavy (our `??_E` is a weak external defaulting to `??_G`);
  `?TestActivate@ActivatorMain` at 0x00051F8C (D103 alias, T3's form); vector<LevelLoader::Slot> capacity 0x00100618
  (caller line) · refused: Slot size 0x001005BE `site-conflict-only` (the fold's sites land on the MapInfo copy) ·
  B3 agrees on all four ("Both equally good by evidence; no rival class"; Activator its weakest class) · no evidence: slot +0x24
  of ??_7FireFlyNodeClone (B3: proto table 9 slots, "+0x24 is non-code data") · rows freed at pin level 0; carriers
  0x00127519, 0x00107F5C, 0x00107FBF wait on relink of these slots · if wrong: a class swap on the 3-byte fold or
  an `??_E`/`??_G` swap is never caught (R1365) · pin_hand.txt, symbols_pin.txt (LISTED), recut.py, a pair ·
  options: the three now, with a re-cut / at the next pin pass / plus a pin_rows exemption for Slot size (LISTED) ·
  Recommended: the three at the next pin pass; hold Slot size. Confidence high on names, medium on Activator.
- K44 the M41 extension (I156) · text: a wall note's class is assigned mechanically by RULE v2
  (docs/evidence/gen8/wall_classes_8.4.md:12-14) from probe_form's rows; `merged tail` and `rule wall` are
  recorded-cause refinements; `build failed` is a tooling flag, never a class; each note records its class and the
  levers tried; a class lever is tried on a sibling only where its draft has the lever's source shape · evidence:
  65 notes carry it; class alone predicted no transfer (0 of about 28 siblings, T11; C0551) · changes no gate ·
  Caught by: nothing (a recording rule) · options: adopt / adopt without the source-shape clause / leave M41 as is
  · Recommended: adopt. Confidence high.
- K45 the AsyncFileHandler arity (R1345) · no new evidence: retail `ret 0xC`, the PDB names 16 bytes, callers push
  3, all as at 8.3 · Recommended: stays held; no ruling. Confidence high.

Not decisions, recorded for the sitting: the PipeGas "floats" are gSettings fields and need no pin (T3);
0x001C8330 needs its D162 initial-bytes bullet, not a ruling; rule walls counted 74 by note keywords (a heuristic;
held.md "Rule walls"), one note stale (0x0011740E, its `??_E`/`??_G` now pinned; relink not re-run).

## Item-to-task map (for Claude at the sitting, R1224, R1268)

- T13 presents K38-K45; W1 (K38) and W2 (K43) in D151 cl.7 order with B1 and B3; K39 quotes B2.
- T14 files: K41's §4 line and K44's M41 text if ruled; K40's CONVENTIONS :79-80 wording (closes M46); each
  declined or deferred item with its pick; K38 and K39 as "ruled in principle, tool change conditional" if so ruled.
- T15's part under the recommendations: land 0x0002A9F6 with the duplicated arm and draft 0x0002A4ED (K41); on
  scratch only, draft two more K38 rows with the forced helper alone, and draft 0x000DF2B5 to run it with
  0x000DF1C5 through the scratch relink admit (K39). T15 changes no LISTED tool.
- Pairs a yes needs, added by Claude at the sitting with the landing `next`: matched_set.py (K38, only if ruled
  "change the gate now" or after T15's scratch rows reach bytes); relink.py (K39, same condition; the grouping
  change is part of it); provenance_lint.py (K40, only if ruled "lint"); pin_hand.txt and symbols_pin.txt with one
  re-cut (K43, only if ruled "now"); pin_rows.py (K43, only if the Slot size exemption is ruled).
- Under the recommendations no LISTED tool changes in 8.4: no pair is added, and 8.5's D149 review has no new gate
  change from this packet. Any pair that is added puts its tool inside that review.
- If K41 is declined: a plain task re-guards 0x000D1A27 and the count returns to 4,180 (a Changes line).
- Supersede at the sitting, right after the rulings (R1224): nothing in T13-T18 is conditional on a yes here.

## Floor (D8)

- Gate at T11's finish 4,181 against the 4,180 floor. The ruled rows were never in the floor (plan Context).
- Under the recommendations T15 can add 0x0002A9F6 and, if drafted to bytes, 0x0002A4ED: 4,182 to 4,183. K38's 8
  and K39's 3 add nothing in 8.4 unless their scratch conditions are met and a pair lands.

## Picks (8.4 sitting 2026-12-16, filed T14)

Developer: "Rule all eight as recommended". K38 two scratch drafts first (in principle, tool change conditional);
K39 scratch clear first (same); K40 convention text only (M46 amended); K41 add the §4 line (D164); K42 keep barred;
K43 the three at the next pin pass, Slot size held; K44 adopt (M41 amended); K45 stays held. W1 and W2 not accepted.
No task superseded or added. Record: docs/ops/validation/gen8.md "8.4 Rulings" V8.4-R1..R12.
