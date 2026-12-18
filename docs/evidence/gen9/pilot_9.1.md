# Family pilot (9.1 T6): what each kind of off-lane function yields, and what 9.2 should do first

Task 9.1 T6, 2026-12-18. Start: gate 4,187 rows (T5). End: gate 4,194 passed, 0 failed of 4,194 (2ad665b64).
Commits: c162215ff + 4d450a857 (wave 1, under T6); 0c408a7c0, b29fbd14f, 2ad665b64 (wave 2, under T12, the review
task added for the locked change).

## Words used here

- **Row**: one function in `derived/candidates/candidates.jsonl`, the list the matching loop works from.
- **Lane**: why a row is on that list. The **named lane** (9.1 T3) holds functions we have a pinned name for but no
  prototype match. The **ambiguous lane** holds functions whose prototype body matches several places. R1473 puts both
  lanes into 9.2's batches, so the pilot took a family's rows from the ambiguous lane when the named lane had none it
  could use.
- **Family**: the shape of a function's name, as `named_lane_9.1.py` sorts it. The seven families are template copy
  (a member of a template such as `std::vector`), game method, generated XMain ctor
  (`XMain::XMain(SwampSceneNode*)`), `??_G/??_E` (the compiler-made deleting destructor), other ctor, dtor, and zlib
  (the compression library's `_inflate`).
- **Screen**: a check made on the retail bytes before any draft, which costs no attempt. The pilot used six:
  1. Cut extent (C0093): the delinked piece is exactly the row's size.
  2. Vtable slots (C0300): every slot is named.
  3. File statics (C0520, C0522).
  4. The `rsqrtss` inline-asm tell (C0524).
  5. Callee pin status (C0571): every relocation target is an accepted pin, not `site-corr`.
  6. The row's own earlier guard notes.
- **Tried**: a row was drafted and run through `match_one` at least once. **Screened out**: the row failed a screen
  and was filed without a draft.
- **Matched**: the gate passes the row (D123). A `match_one` pass alone is not a match.
- **Attempt**: one ledger row in `docs/matching/attempts-9.1.jsonl`.
- **Site-corr pin**: a name accepted only on caller-site evidence. The gate's `pin_rows` layer (i10) refuses a matched
  function that relocates through one.

## Selection rule (stated before drafting; `PY docs/evidence/gen9/pilot_9.1_select.py`)

For each family the rule works like this:
- It takes the family's unmatched rows from the named lane, or from the ambiguous lane when the named lane has no
  eligible row.
- **Tier 0**: every candidates check passes. For a template copy, a failed `library` check alone is ignored, because
  D163 lists such rows as not ready but they are matched by hand.
- **Tier 1**: the reloc check fails only on provisional targets.
- **Tier 2**: an unresolved target. These rows are not taken.
- Rows in the named `cut-extent` bucket are dropped.
- A row's unit must have a known opt and a source file by src/README.md's rule.
- Rows are ordered by tier, then size, then VA.
- A `??_G` row is taken only when its maker ctor is already matched (C0145, C0320, C0377).
- The coder screens rows in that order and drafts the first that passes. A family's second and third rows (the
  smallest next, from another unit) were sent only after its first row reached the batch finish.
- zlib has one row (`_inflate`). It failed the rule (cut-extent, unresolved target) and was taken anyway as the
  family's only row.

## Per family

Each family's figures are given in this order:
- **Supply**: the family's unmatched rows and bytes before T6.
- **Tried**: the rows drafted, with their attempts.
- **Screened out**: the rows filed without a draft.
- **Matched**: the rows the gate passed.
- **Rate**: matched over tried, then matched over rows looked at (tried plus screened out).

### Game method
- Supply: named lane 81 rows, 50,998 B; ambiguous lane 35 rows, 2,364 B.
- Tried 2:
  - 0x000B8E8F `SoundManager::AddBundle` (5 B, 1 attempt). Its body is a tail jump to the pinned
    `ResourceManager<SoundResource>::AddBundle`.
  - 0x000F52DA `Vince::DoCelebration` (8 B, 1 attempt). It reads the PDB field `_readyToCelebrate` at the file's
    recorded +0x10 retail offset.
- Screened out 1: 0x000F36DE `VinceBlowBack::InvalidateScript`. Its guard has recorded a fold-name wall since 6.5: the
  cut names the VA by another unit's alias.
- Matched 2. Rate 2 of 2 tried; 2 of 3 looked at.
- Sources: the PDB class records and locals, the callee's mangled name, the retail disassembly.

### Template copy
- Supply: named lane 2 rows, 97 B (both `stl`); ambiguous lane 245 rows, 23,800 B.
- Tried 3:
  - 0x00100618 `vector<LevelLoader::Slot>::capacity` (24 B, 1 attempt). It needed two corrections:
    - `struct Slot`, not `class Slot`: the mangled name has `USlot`.
    - Element size 0xA4: retail divides by 0xA4 here, and `_Buy` multiplies by 0xA4 with limit 0x18F9C18, so a
      trailing `field_8C` placeholder was added. The PDB record says 0x8C; LevelLoader.obj holds its own 0xA4 copy,
      and the prototype's 0x8C fold maps to MapInfo.
  - 0x000B9F2D `list<IDirectSoundBuffer*>::list()` and 0x000D326C `list<DiskArbitrator::MirrorRequest*>::list()`
    (19 B each, 1 attempt each). Retail mangles `_Buynode`'s return type as `_List_nod<..>::_Node*`, so `_Node`
    moved into a minimal `_List_nod<T,A>` base. That left 6 baseline lines in the locked
    config/provenance_accepted.txt stale; they were removed under review task T12 (M47).
- Screened out 0. Matched 3. Rate 3 of 3 tried; 3 of 3 looked at.
- Sources: the PDB records, the mangled names (C0096), the retail disassembly, the VC 7.1 header body shapes.

### ??_G/??_E (deleting destructors)
- Supply: ambiguous lane 68 rows, 1,933 B. The named lane has none. 29 of the 68 had a matched maker ctor.
- Tried 2, both annotation only (our build already emitted the symbol from the matched ctor), 1 attempt each:
  0x00032F2E `??_GFanBoatMain` and 0x0005C6DD `??_GVinceSpring`.
- Screened out 3, all fold-name walls (the folded class lives in another unit): 0x0003DA72, 0x0005011F, 0x00051E95.
- Matched 2. Rate 2 of 2 tried; 2 of 5 looked at.
- Sources: symbols.txt and symbols_pin.txt, the retail vtable (`va_dis vt`), the delinked object.

### Generated XMain ctor
- Supply: named lane 3 rows, 1,982 B (all tier 2); ambiguous lane 205 rows, 9,536 B (204 tier 1).
- Tried 1: 0x00017FF8 `OnionTrapRegionMain::OnionTrapRegionMain` (24 B, 1 attempt; match_one 100 + bytes).
  - First diff: none in the bytes.
  - Cause: the gate's pin_rows i10 refuses its `??_7OnionTrapRegionMain` 0x001C7F50 (site-corr). A ??_G fold overlap
    at 0x00025012 is also predicted (C0377).
  - Class: rule wall. Levers: none.
- Screened out 5:
  - 0x00019FEC: vtable slot +00 unnamed.
  - 0x00022898: cut 0x4C against a 0x18 row.
  - 0x0001A004, 0x00028CCB, 0x0003B6C1: their own `??_7` is site-corr.
- Matched 0. Rate 0 of 1 tried; 0 of 6 looked at.
- Sources: the PDB locals and class (`SwampScript(SwampSceneNode*)` protected), the retail disassembly and vtable.

### Other ctor
- Supply: named lane 1 row, 1,392 B (cut-extent); ambiguous lane 65 rows, 3,104 B (58 tier 1).
- Tried 1: 0x0002DE9D `Decal::DecalVertex::DecalVertex` (3 B, 1 attempt; match_one 100 + bytes).
  - First diff: none in the bytes.
  - Cause: relink `our ranges overlap at 0x0002DE9D`, a 12-name ctor fold. The same refusal was recorded in 6.5 and
    7.3; the screen of earlier guard notes was added after this row.
  - Class: rule wall. Levers: none.
- Screened out 4:
  - 0x00138EA1 `HUDUI::Subtitle` copy ctor: a recorded fold-name wall.
  - 0x000792C9, 0x00083F68, 0x0012346F: their `??_7` and base ctor are site-corr.
- Matched 0. Rate 0 of 1 tried; 0 of 5 looked at.

### Dtor
- Supply: ambiguous lane 5 rows, 87 B. The named lane's one dtor was already matched.
- Tried 0.
- Screened out 4:
  - 0x00037475, 0x0003748B, 0x000374A1 (the three BeepFile file-handler dtors): unnamed vtable slots 0x000A5460,
    0x00037213 and 0x00037237, plus a SwampScript-only alias at 0x00017E4D.
  - 0x0013E10E `AttractMode::~AttractMode`: its `??_7` is site-corr.
- Matched 0. Rate: no row tried; 0 of 4 looked at. The family's first row is a recorded blocker.

### zlib
- Supply: named lane 1 row, 815 B.
- Tried 1: 0x0003932A `_inflate` (1 attempt; zlib 1.1.4 `inflate()` verbatim at `/O1 /Oy`; match_one 100 + bytes;
  control `/O2 /Oy` 44.01).
  - Cause: the gate's bytes layer refuses (extent 0x367 against a listed size of 0x32F). The 56-byte switch jump table
    at 0x00039659 lies inside the cut symbol. Relink also refuses, and `_inflate_blocks` 0x00039878 is site-corr.
  - Class: rule wall. Levers: none.
- Matched 0. Rate 0 of 1.
- Sources: the upstream zlib 1.1.4 source, the PDB locals, the retail relocations.

## Totals (D9: each rate has its denominator)
- Rows tried 10, under the cap of 19. Rows screened out 17. Rows looked at 27.
- Matched 7 of 10 tried (70%), and 7 of 27 looked at (26%).
- Every one of the 10 tried rows reached `match_one` 100 + bytes on its first attempt.
- The three that failed the gate, and 14 of the 17 screened out, are blocked by naming or cut rules (pins, folds, cut
  extents), not by code generation. The other 3 are fold-name walls the screens also caught.
- No row reached the 20-attempt stop, so nothing went to `wall-thinker` and no stop pack was needed (C0053).
- Attempts: 10 ledger attempts for 7 matches.
- Gate against the phase floor: 4,194 against 4,195. That is a measured shortfall of 1 (D8), not a waiver.

## Stage-1 rules (D150) and !FAKE levers (R914)
- !FAKE levers by kind: 0 in every kind, across all 10 tried rows. No hand form was written, so no `// Stands in
  for:` line was needed.
- Enumerators: no new literal in the 7 matched rows has a governing PDB enum. They hold no state, timer or message
  literal: AddBundle and DoCelebration are a jump and a field read, and the list ctors and ??_G rows have no literal.
- Parameter names came from `pdb_types locals` where the PDB has the proc (OnionTrapRegionMain `node`, AddBundle
  `bundle`, `dontDiscard`, inflate `z`, `f`).

## Recommended order and floor for 9.2

Supply by family after T6 (unmatched rows; tier as in the rule above; `pilot_9.1_select.py` and the tier count in
the T6 log):

1. **??_G/??_E with a matched maker**: 27 rows left of 29. The pilot screen passed 2 of 5, and the passing rows took
   annotation only. Estimate 27 x 0.4 = 10.8, so **10**.
2. **Template copy, tier 0**: 35 rows (34 ambiguous, 1 named `_Buy` 0x001030F8, which the 0xA4 stride may now help).
   The pilot matched 3 of 3. For a floor, use R0-004's 50% on screened ready rows rather than 3 of 3 on so small a
   sample: 35 x 0.5 = 17.5, so **17**.
3. **Game method, ready**: the named `ready` bucket has 13 rows, and the ambiguous lane's tier 0 has 10. The pilot
   matched 2 of 3 looked at; 8.4 T6 matched 52.6% on screened ready rows. Estimate 23 x 0.5 = 11.5, so **11**.
4. **A pin pass that retags site-corr `??_7` pins as `+slot-names`** (tools/pin_rows.py:28-34, 174). This frees the
   tier-1 ctor families: XMain 204 rows, other ctor 58, dtor 1, ??_G 4. Every tier-1 ctor the pilot looked at was
   blocked by its own `??_7`, and the one drafted matched at match_one on its first attempt. This is not counted in
   the floor until the pass shows how many `??_7` pins qualify (every slot named).
5. Then the rest: tier-2 game methods (named lane 54 rows, 47,375 B, mostly `reloc-data`) and template copies with
   unnamed targets (119 rows).

Floor arithmetic: 4,194 + 10 + 17 + 11 = **4,232** from the measured families without the pin pass. That is below
GENERATION_PLAN.md's 4,280 for 9.2. R1473 says that floor is re-sized from this pilot. 4,280 needs about 48 more rows,
which only step 4 can supply: 48 of the 263 tier-1 ctor rows, about 18%. Recommendation: set 9.2's floor at **4,232**,
plus whatever the pin pass shows it frees, measured at the pin pass and stated then (D8).
