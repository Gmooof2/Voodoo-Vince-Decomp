# Ruling packet 8.3, the long form (K27-K37)

The sitting reads `docs/evidence/gen8/packet_8.3.md` (each item in at most 10 lines); this page is the same items in
full, with every measurement and waiver block.

8.3 T2, 2026-12-16. For the sitting (T3). Names, VAs and counts only (D46). Nothing here is applied: every trial ran on
scratch copies under `.run/8.3/t2/` and was deleted; `config/` is unchanged (R1145). Rules in force: D151 (Caught-by on
every decision, waiver blocks, blind readings), D78, D108, D113, D119, D140, D153, M6.

- Part pages and scripts (each figure is a run of its script): `docs/evidence/gen8/packet_8.3/` literals.md + literals.py
  (K27; `--strict` for section 9), name_form.md + .py and statics.md + .py (K28, K29), routes.md + .py (K30-K33, K34's
  notes), hand_pins.md + .py (K35), inherited.md + .py (K34's arity, K36, K37).
- Blind briefs, verbatim: `phase-ends/current/logs/T2.blind.md` (B1 slot lines, B2 literal class, B3 static class);
  readers' notes T2.b1.md, T2.b2.md, T2.b3.md.
- Item form (7.4 T9's): settles; rows and bytes; evidence; could be wrong; rule; tool and task; control; Caught by;
  options by effect; recommendation and confidence last. A waiver block follows its item.
- "Freed alone" = held rows whose every need the item settles, counted by replanting the item's lines on one scratch
  pin copy (pin_rows replant + candidates.compute, C0511). It is not a match count: no relink or gate ran.

## Summary for the sitting

Eleven items. Four ask for a yes that frees rows: K27 literals (59 rows), K28 file-scope statics (30), K29 the D3D
render-state table (9), K33's std-signature rows (22 enter the lane). Three are pins for the re-cut: K35 (7 hand
lines), K36 (ActivatorMain), K37 (the base tables behind the unchecked slot lines). Four recommend no ruling: K30,
K31, K32, K34.

## K27 (a) C1: .rdata literals named by content

- Settles: 348 need keys whose target is a string or float constant in retail .rdata that no site correspondence
  names (the referring rows' bodies differ from the prototype's).
- Evidence: the prototype PDB's `??_C@` / `__real@` public whose content is byte-equal to the retail bytes. The name
  is a function of the content (B2: the `??_C@` hash is a CRC-32 of the bytes, the `__real@` hex is the value; 6,607
  prototype literal publics, no content with two names). 318 of 346 keys have exactly one such public; 28 have none;
  the 2 "other" keys are a wide string (0x001EC730, one public, frees 0 rows) and a data object (0x00202020, outside
  the class).
- Rows and bytes, measured (literals.md:16-44, :220 on): all 348 by the census arithmetic 74 rows 35,518 B (it counts
  30 unnamed keys as settled); the 313 plantable keys 62 rows 27,810 B, 313 of 313 lines admitted by pin_rows, 46
  more rows lose blockers and stay held; with co-blockers 133 rows 97,665 B. Strict set (below) 310 keys: the same 62
  rows. Strings only (290): 59 rows 26,478 B. Floats only (20): 2 rows 771 B.
- Could be wrong (B2, on 7,417 referenced retail .rdata targets): equal content does not prove the target is the
  literal. (A) bytes that only look like a short string, read as data; (B) the same content at two referenced retail
  targets; (C) the same bytes also unnamed in the prototype (the compiler emits a `static const float` unnamed and
  non-COMDAT; one sampled value has 51 unnamed copies and no public); (D) length ambiguity unless the reference fixes
  the length. The census's two risks are inside these: float-in-a-table (12 of 313 by the neighbour test, an upper
  bound; 0 by the indexed-site, inside-a-symbol and inside-a-record tests) and named-const-array (2: 0x001E0C6C,
  0x001E1F30).
- Checks for the risks, built as conditions A-D (literals.md:220 on): on the 313, A fails 1 (0x001E1F30), B fails 1
  (0x001E0C6C), C fails 2 (0x001D99C8, 0x001E0C6C), D fails 1 (0x001E1F30); 310 pass all four. The conditions can
  fail: they refuse all 5 conflict keys and C's string branch fires on 37 of 6,228 prototype strings.
- The 5 conflict keys (literals.md:46-75), all float4, each the same value at two retail VAs in different units with
  one prototype public: 0x001D223C + 0x001EC3A8 share a name; 0x001EB1FC, 0x001EC3AC, 0x001EF988 have their name
  already pinned at 0x001D79AC, 0x001C9B18, 0x001CD644. pin_rows refuses all `dup-name-two-vas` (:1003; the plan
  expected :1007 for three, but those names sit in symbols_pin.txt). Proposed rule for each: the route never proposes
  a name that fails B; the keys stay needs (rows held: 0x000D6EC3 and the 4 other referring rows). No per-key
  exception is proposed: B2 shows the second copy is the unnamed kind.
- Rule: a new D rule (next free id, D161 at writing) "literal by content": a `??_C@`/`__real@` name may be pinned at a
  retail .rdata target from content alone when conditions A-D hold; it amends D102's "site-corr data pins need the
  data-bytes route" by adding this route, and leaves D113 untouched (status disasm-verified, tag
  `site-corr+literal-bytes`, which pin_rows already admits, :155, literal() :880-901).
- Tool and task: a route in tools/name_sites.py (not LISTED; none proposes a literal from content today, R8.3-002) =
  T9; a name_sites change runs `gate.py --self-test` (R1276). No pin_rows change. The lines enter with T10's re-cut.
- Control: T9 plants one case per condition (a data-read look-alike, a duplicate, an unnamed prototype copy, a wrong
  length) and each must be refused; a real strict key must pass.
- Caught by: pin_rows' literal() (name against bytes) at the pin; the gate's bytes (D123) when a referring row is
  matched. Nothing catches a retail-only `static const` that the prototype never had: its bytes would still match.
- Options: admit strings and floats under A-D (310 keys, 62 rows) / admit strings only under A-D (290 keys, 59 rows;
  floats stay needs) / run the check first (T9 builds the route and its controls, the yes waits for the dry run) /
  decline (floor 4,079).
- Recommended: strings only under A-D. Confidence high on the names (B2: 6 of 6 string samples one public, no rival),
  medium on yield (none of the 64 rows was ever attempted). Floats: hold; 2 rows for the class's weakest evidence
  (B2: float neighbours do not confirm, 4/0 and 0/0 on two samples).
- W1 (waiver, tool-rule kind) required: a name by site correspondence (D102, D113). got: a name by content under
  A-D. accepting records: the new rule and about 290 pin lines at the re-cut. if wrong: nothing at the pin; a wrong
  name shows only if a referring row cannot reach bytes under it. carrier: T9 (route, controls), T13 (matches); closes
  per name at its row's match. findings: census risks (closed: inside A-D); B2's four holes (closed: A-D, each shown
  to fail); float unnamed copies (open: why floats are held); retail-only static const (open, no check). blind
  reading B2: agrees on every string sample, found the four holes, "cannot establish" a vendor guarantee.

## K28 (b) C2 and C3: the name form for a non-public prototype record

- Settles: whether a static that the prototype PDB knows only as a non-public record (S_LDATA32, S_LPROC32) may be
  pinned, and under which name. C2 196 keys (a record for 119), C3 83 keys (a proc for 17).
- Shown by a scratch compile (M6; name_form.md:6-27): our object emits `_g_CurrentFont` (static, .bss) for row
  0x000FFE20's datum and `_huft_build` for row 0x0003A975's callee. cl 13.10 gives a C++ file-scope static datum the
  undecorated `_N` whatever its type (control, four types); a function-local static and a C++ static function get
  decorated names the record cannot supply. The record name as written is never the emitted name.
- Which check reads the name (name_form.md:29-46): the reloc check binds by retail VA only; the byte layer (D123's
  masked count) binds by our emitted name at exactly one VA. The record name passes the first and stays masked in the
  second; `_N` clears both. Not established: how objdiff scores `_N` against the cut's `DAT_` label before a re-cut.
- Key sets (statics.md:8-49): U = 47 keys nameable as `_N` (9 C data, 36 C++ file-scope data, 2 C procs), each with
  one record, record module = the referring row's twin module, record starting at the prototype target, access width
  fitting (47 of 47); S = 38 file-scope data keys whose name sits at 2+ prototype VAs; G = 5 `$S<n>` init guards
  (never `_$S<n>`); function-local 31 and C++ procs 15 need a scope ordinal or signature the record lacks (D78).
- Rows and bytes: every record kind, census arithmetic: C2 68 rows 31,686 B, C3 5 rows 5,160 B (literals.md:129-154).
  U measured by replant: 47 of 47 lines admitted (existing hand tags, the 7.1 T7 `_unzlocal_getLong` precedent,
  C0106); 30 held rows freed, 9,366 B; 15 more rows (5,812 B) lose blockers; with co-blockers 47 rows 16,577 B.
- Could be wrong (B3): `$S` guards and function-local statics take a wrong form (excluded: G, and no enclosing
  proc); a same-named static of another unit (EPSILON in 20 units; excluded: S, and the module test); an end-pointer
  site taking the neighbour's name (the start-and-width test; no case seen); 25 of 47 keys rest on a single site.
  One `_N` at two VAs fails `dup-name-two-vas` on both lines, so S cannot be pinned by any form today.
- Rules touched: D78 (the `_` is compiler-emitted, the name N is the PDB's: met); D108 (PDB name kept: met); D43
  (provenance tag: the hand tag `retail-disasm+cl-listing`); D119 (one name per VA, the emitted one: met); D113 (not
  met by any option: a static has no public, so the status comes from the hand route, as for the 7.1 statics).
- Tool and task: option "U as hand lines" needs no tool change: 47 pin_hand lines with their compiler_pin.md bullets
  at T10's re-cut (pin_hand.txt is LISTED; it enters through the re-cut proof or T11's review). Option "a route"
  needs a new pin_rows tag (LISTED): T5-T6.
- Control: none new for hand lines (pin_rows' hand checks: the bullet must name the VA and the name). For a route:
  planted `$S`, function-local and shared-name records must be refused (T5).
- Caught by: nothing at the pin beyond the hand checks; the gate's byte layer when a referring row is matched (a
  wrong `_N` leaves that row's reloc masked or its bytes unequal).
- Options: pin U (47 keys) as `_N` hand lines at the re-cut (30 rows freed) / the same after one row is carried
  through the re-cut first (run the check first: answers the objdiff question; costs one extra re-cut) / build a
  route with a pin_rows tag (T5-T6, covers later statics too) / the record name as written (shown not to clear the
  byte layer) / decline (rows stay held).
- Recommended: pin U as `_N` hand lines at T10's re-cut; S, G, function-local statics and C++ static functions
  declined. Confidence medium: the form is shown twice (T2.c2's compile, B3's own compile) and has a 7.1 precedent;
  the objdiff effect before a re-cut is open, and 25 keys rest on one site. These rows are not in the floor.
- W2 (waiver, hand-pin kind) required: a route-checked name with a PDB public (D113). got: 47 `_N` names from a
  non-public record plus the compiler's form. accepting records: 47 pin_hand lines, bullets and symbols_pin rows.
  if wrong: the referring row cannot reach bytes; nothing shows at the pin. carrier: T10 (lines), T14 (matches);
  closes per name at its row's match. findings: census "an undecorated name is not the link name" (closed: `_N` is
  the emitted form for file-scope statics); B3's six holes (closed by the U screen for 1, 2, 4, 5, 6; hole 3, C++
  static functions, excluded); objdiff before a re-cut (open). blind reading B3: agrees on `_N`, 19 of 19 sites agree
  on the prototype address, found the `$S` guard hole (5 such keys, all outside U).

## K29 (c) C6: five keys inside the D3D render-state table

- Settles: 5 keys (0x00167678, 0x0016767C, 0x001676B8, 0x0016771C, 0x0016773C), 10 carrier rows.
- Finding (name_form.md:87-103, statics.md:100-123): none needs a name. All 5 lie inside `_D3D__RenderState`
  (pinned 0x001674E0, PDB record size 664). Our object refers to such an element as the table symbol plus an addend,
  and the byte layer already resolves that. The reloc check refuses them because 23 unsized `xbsymdb unverified`
  label rows in config/retail/symbols.txt (0x00167650 `D3DRS_FogEnable` onward) sit inside the table and cap its extent.
- Rows and bytes, measured: deleting the 11 label rows up to the highest key resolves all 5 as
  `_D3D__RenderState+0x198` .. `+0x25C`; 9 held rows freed, 4,961 B (the census's 9); 0 passing rows fail; 9 rows
  cite a removed label (3 matched: 0x00150229, 0x000C192C, 0x000C1791) and all go from unverified to corr-verified.
  No label name appears in src/.
- Could be wrong: the labels are XDK symbol-database names for elements of the table; after a re-cut the delinked
  retail objects would name the table, not the labels, and how objdiff scores the 3 matched rows then is not
  established (needs the re-cut).
- Rule: none new; C0192's undecorated-library-name form is unchanged. 7.2's V7.2-P8 removed a D3D label row the same
  way (docs/ops/validation/gen7.md:219).
- Tool and task: 11 rows deleted from config/retail/symbols.txt (LISTED): its own review and landing pair, the
  landing set `next` (R1268), or carried in T10's re-cut and reviewed at T11. `units_seed.py --check` and
  `verifier_lock write` as at V7.2-P8.
- Control: none new. Caught by: the gate (the 3 matched rows fail if a resolution is lost) and the re-cut proof.
- Options: delete the 11 label rows (9 rows freed, no name added) / delete all 23 (same figures, a cleaner table) /
  5 hand lines (no evidence names the VAs: a table name plus an offset is not a name, D78) / decline.
- Recommended: delete the 11 rows, landed with the re-cut. Confidence medium-high: the resolution is shown both ways
  on scratch; the open point is checked by the gate at the re-cut. Not in the floor.

## K30 (d) C4 and C5: no name derivable

- C4 (72 keys in .text; alone 10 rows 3,820 B): the only evidence is the retail function's bytes masked-equal to one
  prototype proc; it names 1 target of 71 (2 with a fold); 51 have no twin, 10 are not function entries, 8 match
  several procs (routes.md:181-190). C5 (17 keys in .data; alone 1 row 47 B): no prototype target on any row, no
  record. Today's figures equal the census's (re-run).
- Could be wrong: masked-equal is shape, not identity. Rule, tool, control: none. Caught by: nothing is admitted.
- Options: no ruling (the 1-2 named C4 targets can come as hand pins in a later pass) / rule a class with no evidence.
- Recommended: no ruling. Confidence high.

## K31 (e) C8: class V's refused tables and K20's storer distinction

- Settles nothing today: 261 `??_7` pins are refused `route-vptr:storer-sibling` (257 at 7.3; R1178, R1219), but only
  2 are a need of a held row (0x001D3AE0 `??_7LandORidesLightsMain`, 0x001DB0AC `??_7FFlyControllerV3`): alone 0
  rows, with co-blockers 4 rows 216 B.
- Evidence (K20: a second storer, or slot-0 `??_E`/`??_G` agreement): holds for 7 of 261 and for neither live key
  (233 have one storer with another class's slot 0; 21 one storer, slot 0 unnamed; 1 + 6 with two storers). Re-run
  equals the census.
- Could be wrong: slot-0 agreement is by name; an inherited or folded `??_E`/`??_G` agrees for the wrong class.
- Rule: would amend D153 (condition c). Tool: pin_rows (LISTED). Caught by: `pin-vptr-sibling` control if built.
- Options: defer again (frees 0 rows) / rule the distinction now (7 tables, 0 rows, a pin_rows change).
- Recommended: defer to the phase where a row needs it. K19 stands: `??_7FFlyController` is never a hand pin.
  Confidence high.

## K32 (f) Route groups no re-run settles

Each line: group, keys, alone rows; why it did not fire; what settles it (routes.md:20-83).
- callee-bytes bytes-differ, 77 keys, 50 rows 9,557 B (142 with co-blockers): the callee's retail body differs from
  the prototype's, so the callee route cannot replay. Settled by matching the callee under its pinned name (work), or
  a ruling admitting a site-corr function name for a changed body. No ruling recommended: it would drop the route's
  byte proof for the largest group at once.
- class V no-own-store, 26 keys, 0 rows: no ctor or dtor of the class stores the table in retail. Only a ruling on
  another storer form would settle it; 0 rows, not recommended.
- class V slot-count-differs, 8 keys, 6 rows 351 B: the class's slot count changed since the prototype; the count is
  the route's identity check. Not recommended.
- class S, 22 keys (2, 3 or more prototype callers 18; not-bss 3; a foreign retail reference 1), 12 rows 3,220 B:
  the rule needs exactly one prototype caller. A multi-caller form (every caller corresponding) is the ruling that
  would free most (31 rows with co-blockers); no evidence was prepared for it. Candidate for the next packet.
- class V passes, 2 keys (inferred 0x001DEF90, 0x001EFFC0), 2 rows 195 B: the dry run passes 2 today. No ruling: T10
  runs `--promote-class --apply`.
- proposal-withheld 0x000FEF28: a 2,094-character name over Ghidra's 2,000 limit (C0261). A tool fix outside LISTED
  (a shortened label at ingest) could settle it; not established that the cut would then carry the full name.
- proposal-withheld 0x001672D4 `_D3D__IndexData`: a site-only pin `--apply` drops because no bytes back it. Only a
  ruling or a hand line with byte evidence settles it; none was prepared.
- Caught by: nothing is admitted here. Options: no ruling on any group / ask for the class S multi-caller evidence
  at the next pass / rule one now without a measurement. Recommended: no ruling; the class S multi-caller form and
  0x000FEF28's ingest fix go to the next plan as candidates. Confidence high.

## K33 (g) The 14 ruling keys

- relink-refused, 11 keys, 11 rows 1,745 B. It is not one mechanism (routes.md:85-142, C0512): COMDAT shape or an
  undefined symbol 5 (relink.py:943), unresolved external 2, overlapping copies 1, section size unequal to retail 2,
  a fold-alias pin not drafted 1. Four keys do not define or match their row today. Only 0x00030F6F and 0x00032622
  (2 rows) fit a rule for out-of-line copies of folded COMDATs: place our copy by symbol when it is not a COMDAT of
  the expected grouping (size and offset tests kept), and keep one of two differing copies at one hole. Risk: a
  dropped copy hides that another unit's copy differs. relink.py is LISTED: a gate change (D149), T7-T8.
  - Options: no relink rule now (2 rows wait; the pins and the matching work go ahead) / build the rule for the 2
    keys (T7-T8, a gate change for 2 rows). Recommended: no relink rule this phase. Confidence high: 2 rows do not
    carry a gate change. Caught by: nothing is admitted.
- stdsig, 2 keys: 22 rows 4,567 B kept out of the lane by the library filter (candidates.py:627-634, not LISTED),
  plus 23 rows (stdsig-reloc) that also wait on names. All 45 trip the filter on `@std@@` in the symbol: game
  functions with a std type in their signature, none a std function, none an XDK path. Admitting them means each
  source file declares the std types it names as opaque declarations from the VC 7.1 headers (C0096; 2.5 T12 did it).
  A wrong declaration mangles a different name and fails at objdiff: no false pass.
  - Rule: a wording of the filter's policy (the `library` check refuses std functions and XDK paths, not game
    functions whose signature names a std type). Tool and task: candidates.py and pool_buckets.py, a plain task Claude
    adds; candidates `--control` re-run. Caught by: the gate (100% and bytes) on every such row.
  - Options: let the 22 into the lane (matching work follows; 23 more when their names land) / keep the filter.
    Recommended: let them in. Confidence medium-high on safety (the gate is the arbiter), medium on yield (opaque
    std forms are slow rows, C0244, C0245, C0485).
- held-d78, 1 key, 13 B (`RELEASE<Direct3D>`): held by the developer's 4.3 ruling (2026-11-02), 100% and bytes equal,
  one constant with no origin. Options: keep held / reverse the ruling. Recommended: keep held (D78 unchanged).

## K34 (h) Walls whose need is a ruling

- AsyncFileHandler ReadAsync 0x00037213, WriteAsync 0x00037237 (inherited.md:94-119): retail bodies end `ret 12`,
  and so does the base FileHandler body at slots 11 and 12 (0x00017E4D); the PDB names carry 4 arguments (16 bytes)
  and the prototype bodies end `ret 16`; the held callers 0x000371D5 and 0x000371F4 push 3. The retail interface
  lost an argument after the prototype. No pin row exists at either VA.
  - Options: (a) keep held: nothing written; (b) pin the PDB names: refused by the callee-pop hold-check
    (naming_levers.py:1536-1537, C0387), and it frees no matched row; (c) declare the 3-argument retail form in
    source: no PDB name exists for it (7.4 T19 declined, D78), and the names would no longer be the PDB's (D108).
  - Rows: no option frees a row alone (the 16 wall-vtable-relink rows citing these VAs need other pins too).
  - Caught by: (a) nothing needed; (b) the hold-check; (c) nothing: it would be an invented signature.
  - Recommended: (a) keep held, and record the three facts as the finding. Confidence high.
- M41 `rule wall` notes filed in 8.2 (routes.md:168-179): 2. 0x00107FBF (ActivatorMain) is K36. 0x0007E082
  (CymbalsMain): slot 0 of its table is fold 0x0003C6C8, already the matched pin of `??_GGasCanisterMain`; one fold VA
  claimed by two classes' `??_G` under relink's one-`??_G`-per-fold limit (C0390). No pin or re-cut item settles it;
  it is the K33 relink family. Recommended: stays a wall with K33's relink answer.

## K35 (i) Hand pins: 22 keys and the two FUN_ targets

- Finding first (hand_pins.md:202 on, C0514): 13 of the 15 `callee-unnamed` notes are stale. Every callee they ask
  for already has an accepted name; the note is the only need left. The fix is retiring the 13 notes in
  config/pool_notes.toml (T10), not a pin.
- Proposed lines, 7, each with its pin_hand line and compiler_pin.md bullet verbatim in hand_pins.md, all 7 admitted
  together on scratch copies (0 existing rows moved; three planted wrong lines refused, so the replant reads the
  copies):
  - D140 slot lines, conditions (i)-(iv) hold: 0x0007BAF2 `?TestActivate@ScaleMain` (slot 1; replaces
    `boundary_0007BAF2` in place), 0x00075A65 `?Message@TrainingFrogBMain` (slot 13; size 0x214 traced from the code,
    the body differs in 94 instructions and its extent crosses a Ghidra function), 0x000E383B `?Message@HealthUIMain`
    (slot 13), 0x0002C057 `?TimerEvent@DockSubMain` (slot 5), 0x0011FFDC `?Message@MondoMoleMain` (slot 13, and call 1
    of 5 in GateMoleMain::Message).
  - Caller-correspondence lines: 0x0005FD07 `?QueuePopup@PopupManager` (call 4 of 5 in GateMoleMain::Message; 2
    differing instructions of 46; callee-pop passes), 0x001030F8 `?_Buy@?$vector@USlot@LevelLoader...` (the only
    retail call, from LevelLoader's ctor; the prototype callee is a fold of two names and the Slot name is chosen by
    the caller's class, not by bytes).
  - 0x0011FFDC and 0x0005FD07 are R1350's two FUN_ targets: naming them closes 8.2 T9 D1's waiver at the re-cut.
- No name has evidence, 5: 0x00071473 (a prototype fold of 2 names, under 7.4 K16's hold), .data 0x0021EE68 (no
  public), 0x000AAC14 (creationFunc of a retail-only class, D78), 0x0001B125 (a fold of 5 names, 14-byte body),
  0x000E1418 (already named; needs the cut-body-merged fix, not a pin). The 2 ActivatorMain keys are K36.
- Rows freed at pin level: 0 (0x00105D47 passes the reloc check and keeps its note; the cut rows show only after a
  re-cut). The value is the re-cut's clean proof and the rows behind the retired notes.
- Rule: none new (D140 for the slot lines). Tool and task: T10 writes the lines with the re-cut. Control: none new.
- Caught by: pin_rows' hand checks and the (iv) check for the 5 slot lines; nothing for the 2 caller lines beyond
  the bullet naming the VA; the gate's bytes when each function is matched.
- Options: all 7 / the 5 slot lines and 0x0005FD07, holding `_Buy` (its name rests on the caller's class) / a blind
  reading of the 2 caller lines first (C0178; none was run: Context names none for this item) / none.
- Recommended: all 7, and retire the 13 notes. Confidence high on the slot lines and 0x0005FD07, medium on `_Buy`
  and on 0x00075A65's size.
- W3 (waiver, hand-pin kind) required: a route-checked name. got: 7 hand lines, 5 checked by D140 (i)-(iv), 2 by
  caller correspondence only. accepting records: 7 pin_hand lines, bullets, one boundary row replaced. if wrong: the
  function fails to reach 100 under the name. carrier: T10 (lines), T14 (matches); closes per name at its match.
  findings: K26's hand-route gap (closed for slot lines by 7.5 T7's check and 8.2 T6's (iv); open for the 2 caller
  lines); C0134 FUN_ targets without a row refuse (closes with the two names). blind reading: none for this item.

## K36 (j) The re-cut's inherited pins: ActivatorMain and the alias order

- Settles: the 4 rows the floor already counts (ActivatorMain's ctor 0x00107F5C, creationFunc 0x00107F98, `??_G`
  0x00107FBF; `??_GDigitalClockHud` 0x000841A6).
- `??0ActivatorMain` 0x00107F5C (site-corr): no existing route raises it (inherited.md:8-32, C0515): promote-corr
  `route-near:no-agreeing-site` (the one corresponding caller, the creationFunc, is a pin row, and pin_rows' site
  index reads symbols.txt functions only); near `already`; a callee-bytes retag `callee-bytes-differ` (prototype 53
  bytes, retail 60: one retail-only byte store). Proposed: retag symbols_pin.txt:5526 to
  `proto-pdb-public+retail-disasm disasm-verified` with a pin_hand line and bullet (the creationFunc is masked-equal
  to its twin and its call reaches the prototype ctor's single public; both ctors store the vptr at +0x12).
- `??_7ActivatorMain@@6B@` 0x001EF888: class V refuses `storer-unnamed` today and passes once the ctor is accepted:
  a route row, no hand line. Order: ctor first.
- Alias order (C0199): `??_GActivatorMain` last at 0x00107FBF, `??_GDigitalClockHud` last at 0x000841A6.
- Replant of all three together: pin_rows 0 fails; 0x00107F5C becomes a passing lane row, 0x00107F98 held to
  passing; the two `??_G` rows already pass the reloc check and wait only on the cut label, which the re-cut shows.
- Could be wrong: 0x00107F5C being another class's ctor reached through a fold. B1 independently identified
  0x001EF888 as ActivatorMain's table by this ctor's shape.
- Rule: none new. Tool and task: T10. Caught by: pin_rows' hand checks (the bullet names the VA); the gate's bytes
  on the ctor's draft (8.2 T12: objdiff 100 already). Control: none new.
- Options: the ctor hand line, the table by route, both reorders / decline the hand line (the trio stays held: floor
  4,076 with `??_GDigitalClockHud` alone).
- Recommended: yes to all. Confidence high (8.2 T12's draft is at 100 under this name).
- W4 (waiver, hand-pin kind) required: a route-raised status (D115, D155). got: a hand retag on caller
  correspondence. accepting records: one pin_hand line and bullet, the retag. if wrong: the ctor's bytes fail at the
  gate. carrier: T10, T13; closes at the ctor's match. findings: 8.2 T12 `route-near:no-agreeing-site` (open as a
  tool limit: the site index omits pin rows; a candidate for a later pin_rows review). blind reading: B1 (table and
  storer), agrees.

## K37 (k) The IV_UNCOMPUTABLE waiver (R1345) and the base tables

- Settles: 8.2 T6 D2's waiver: 7 hand lines pass the D140 (iv) check unchecked because no base table is accepted.
- Blind reading B1 (seven lines, verdicts withheld), quoted: "In six of them the VA sits at the same slot in the base
  class's own retail table. Line 4 does not: there the base slot is pure." Tables it found independently, by storer
  shape and slot count: SwampSceneNode `??_7` 0x001EAFDC (9 slots; slots 6 and 8 hold 0x000946F7, slot 7 holds
  0x0011C7BC), BasicDoorMain `??_7` 0x001EF788 (29 slots; slot 28 holds 0x00138E4E), ActivatorMain `??_7` 0x001EF888
  (28 slots; slot 4 holds 0x001080C6, slot 13 holds 0x001083E6), FileHandler `??_7` 0x001CDC3C (14 slots; slots 0 and
  3 hold the pure-call stub). For 0x001080C6 and 0x001083E6 the declaring root (SwampScript) holds other VAs and the
  owning class holds these: the lines name the owning class, so they hold. Differences from the measuring run
  (inherited.md:59-92): none on any table VA or slot.
- The base tables the re-cut would pin: SwampSceneNode's passes class V today (a route row; it also turns
  `??_7CollidableCylinder` 0x001EAFAC to pass); ActivatorMain's passes after K36; BasicDoorMain's is refused
  `storer-unnamed` (its storer 0x00107C33 is site-corr and fails `callee-bytes-differ`): a hand line passes the
  replant but rests on that unaccepted storer; ZipFileHandler's own table is already accepted.
- With those pins 6 of the 7 lines become computable and hold (pin_hand:57, :62, :73, :98, :187, :188).
  `?Write@ZipFileHandler` (pin_hand:87, matched) stays uncomputable: its bullet cites MemoryFileHandler slot 0, the
  base slot is pure, and the VA is a 3-name fold of each class's own function. No pin fixes that; dropping the one
  citation from the bullet would (a bullet rewrite, not proposed here).
- Rule: none. Tool and task: T10 (the route rows and one hand line); the 7 list entries stay in pin_rows until its
  next change (Context: not planned). Control: none new (`pin-hand-iv-uncomputable` stands).
- Caught by: pin_rows' (iv) check for the lines that become computable; nothing for the BasicDoorMain table's hand
  line beyond B1's agreement.
- Options: pin SwampSceneNode's table by route and BasicDoorMain's by hand line (6 lines checked, 1 stays waived) /
  the route rows only (5 lines checked; pin_hand:98 and :87 stay waived) / leave the waiver as it is.
- Recommended: both tables. Confidence high on SwampSceneNode and ActivatorMain (routes), medium on BasicDoorMain's
  hand line (B1 picked the same table among 43 candidates by ctor shape 22 of 40).
- W5 (waiver, renewed and narrowed) required: every slot hand line proved under (iv). got: 6 of 7 after the pins;
  pin_hand:87 unproved. accepting records: the waiver stays open for one matched line. if wrong: pin_hand:87 is a
  matched function (D123 holds its bytes); a wrong name there changes no count. carrier: the next pin_rows change
  (drops the 6 stale list entries, rewords the 7th). findings: R1345 (open, narrowed to 1); B1 line 4 (open: the
  base slot is pure, so (iv) has nothing to compare). blind reading B1: as quoted.

## Item-to-task map (for Claude at the sitting, R1224, R1268)

- T5-T6 (pin_rows review and landing): not needed if K27 is ruled as recommended or declined (the literal tag is
  already admitted) and K28 is ruled as hand lines or declined. Needed only if K28 is ruled "a route", K31 is ruled
  now, or a conflict key gets a per-key exception.
- T7-T8 (relink review and landing): not needed if K33's relink rule is declined (recommended).
- T9 (class routes): needed if K27 is admitted (the literal route and its four controls). Not needed if no class is
  admitted.
- T14's class part: needed if K28 or K29 is a yes (30 and 9 rows); its hand-pin part stays for K35.
- T10 (re-cut) carries, as ruled: K27's lines (from T9's dry run), K28's 47 hand lines, K29's 11 deleted rows, K35's
  7 lines and the 13 retired notes, K36's retag, table row and reorders, K37's table rows, class V passes 2
  (`--promote-class`), the 12 t82rpending keys and 0x0007002F's 3 keys (R1348, R1349).
- New pairs Claude adds, landing set `next`: K29 if ruled outside the re-cut (config/retail/symbols.txt is LISTED);
  none else under the recommendations. A plain task for K33's stdsig filter (candidates.py, pool_buckets.py; not
  LISTED) if ruled yes.
- T4 files: the literal-by-content rule (K27), the `_N` static form if ruled (K28, a note under D78/D119), the
  filter's policy wording (K33), each declined item with its pick.

## Floor (D8), restated from the C1 measurement

- Start 4,075. The four inherited rows (K36): 4,079.
- C1 measured: 62 rows freed alone by the 313 plantable keys (the plan estimated about 65 at 318); 59 under the
  recommended strings-only ruling. None of these rows was ever attempted, so "about half match" stays an estimate
  (8.2 T12: 4 of 9; 7.3 T20: 23 of 231).
- Floor: 4,079 + 29 = 4,108 if K27 is ruled strings only; 4,079 + 31 = 4,110 if floats are included (the plan's
  figure); 4,079 if K27 is declined. The recommended ruling puts the floor 2 under the plan's 4,110: a change for
  Changes with the developer's word (R1356).
- Not in the floor: K28 (30 rows freed), K29 (9), K33's stdsig (22 rows enter the lane), K35.
