# Slot pins at 8.2: D140 (iv) per slot hand line, and K13's holds (8.2 T4)

For T6 (the pin_rows check and the rulings) and T8 (the lines written with the re-cut). Rules: D140 (which absorbed
D158 at 8.2 T1; rules/gen8/D158.md keeps the 7.4 text). Names, addresses, counts and `ret` values only (D46).
Nothing here is written into config/ (LISTED): every proposed line waits for T6's ruling.

- Record (generated, one line per pair): `slot_pins_8.2_rows.md`, `slot_pins_8.2_rows.tsv`.
- Script (kept, D88): `PY docs/evidence/gen8/slot_pins_8.2.py` (about 15 s, exit 0, two runs byte-equal);
  `--control` plants ShootingCam +0x28 (must read `fails`) and VinceInWind/VinceMain +0x28 (must read
  `holds (inherited)`), exit 0; with the (iv) comparison inverted it exits 1 (T4.c1, T4.c3).
- Inputs: the ones pin_rows reads, through `tools/pin_rows.State` (default.pdb publics, symbols.txt,
  symbols_pin.txt, the retail image, compiler_pin.md, pin_hand.txt, matched_set.toml). No derived/ input.

## Method

(iv) asks: when the slot's prototype public belongs to a base class X and not to the table's class Y, does X's
retail table hold the same address at that slot? It is read per pair (hand line, table its compiler_pin.md bullet
cites as `retail ??_7Y@@6B@ ... slot k`), because one bullet cites several tables.

- `holds (own)`: the public's class is Y; (iv) does not apply.
- `holds (inherited)`: X's accepted retail table holds the line's VA at slot k.
- `fails`: X's accepted retail table holds another VA there (a retail override where the prototype inherited).
- `uncomputable: <why>`: X has no accepted retail `??_7` (`no-accepted-retail-vt`), or X's prototype slot k holds
  another public (`base-proto-slot-other-public`). Never counted as holding.
- A line's verdict: fails if any pair fails, else uncomputable if any pair is, else holds.
- X's retail table is the accepted `??_7X@@6B@` VA (symbols.txt, or a fail-free accepted pin row), as 7.4's
  slots.py read it; X's prototype table must have slot k holding the same public.
- Tables a bullet does not cite (23 bullets end `(+N more)`) are read from the image only where the prototype slot
  holds one public: 298 more pairs. On a fold slot the same reading gives 42,460 pairs (about 1,900 tables per
  name at 0x000946F7 and 0x0011C7BC) and "the class that defines it" is a linker fold, not inheritance; those are
  counted per VA in the record and not judged (C0505).
- `single` = every pair's prototype slot holds one public (D140 (iii) can hold); `fold` = several publics: the
  line rests on its own fold evidence (K15 short stubs, the 4.4 and 5.2 fold sections) and (iv) is information.

## ShootingCam, the worked failing case

- `??_7ShootingCam@@6B@` 0x001D5FAC slot 10 (+0x28) holds 0x000573CD. The prototype slot has one public,
  `?GetViewMatrix@SwampCamera@@UBE?AUMatrix@@XZ`: inherited from SwampCamera.
- `??_7SwampCamera@@6B@` 0x001EBDE8 slot 10 (+0x28) holds 0x000CB0D1, where that public is already accepted.
- 0x000573CD is not 0x000CB0D1: (iv) fails. Retail gave ShootingCam its own override; the slot position would
  have put SwampCamera's name on it. (iii) fails too (the public is held at 0x000CB0D1); i/ii/iii/iv 1/1/0/0,
  as docs/evidence/gen7/naming_7.4/slots.md:75-82 recorded. 0x000573CD carries
  `?GetViewMatrix@AirplaneCam@@UBE?AUMatrix@@XZ` (symbols.txt:830, D152). No pin_hand line exists for it; none
  is proposed.

## Counts

- pin_hand.txt: 345 data rows = 171 (group A: the bullet matches pin_rows' slot form, pin_rows.py:1095)
  + 50 (group B: slot lines without that form, which pin_rows' slot check skips) + 124 (group C: not slot lines).
- The 178 bullet lines of compiler_pin.md: 171 are cited by group A rows, 7 only by group B rows (the bullet's
  first retail table is another class's, e.g. `??_7VinceInWind` for a VinceMain member). None is uncited.
- Group A: 171 hold, 0 fail, 0 uncomputable.
- Group B: 43 hold, 0 fail, 7 uncomputable.
- Cited pairs: 195 `holds (own)`, 157 `holds (inherited)`, 24 uncomputable (23 `no-accepted-retail-vt`,
  1 `base-proto-slot-other-public`), 0 fails. Uncited single pairs: 298, all hold (291 inherited, 7 own); they
  change no line's verdict.
- By kind: 172 single lines hold, 42 fold lines hold, 2 single lines and 5 fold lines are uncomputable.
- Converse, information only: one own public whose name another accepted table's prototype slot also holds while
  retail holds another VA there: 0x0011C7BC `?Update@LoadScreen@@UAEXXZ` against `??_7Switch_diningRoomMain`
  0x001E6810 slot 4 (retail 0x0009BD29). That prototype slot is a 22-public fold; not an override finding.

## Checked by hand (expert, `va_dis.py vt`)

- ShootingCam: 0x001D5FAC +28 reads 0x000573CD; 0x001EBDE8 +28 reads 0x000CB0D1. Fails, as computed.
- `?AnimationTrigger@VinceMain@@...` 0x000F77EC (pin_hand:186): `??_7VinceInWind` 0x001CC658 +28 and
  `??_7VinceMain` 0x001EEA70 +28 both read 0x000F77EC. Holds (inherited), as computed.
- 0x000946F7 in `??_7CarnivalLevelMain` 0x001CE688 +48 and `??_7SwampScript` 0x001EAE38 +48: both read
  0x000946F7. Holds (inherited), as computed.
- One false `fails` was removed before the record was written: a bullet's `proto ??_7... 0x005E0250 slot 15`
  citation is a prototype address and was first read as retail (0x0012AC83; T4.c1).

## Failing existing lines

None. No existing pin_hand line fails (iv); nothing is proposed for rename or drop.

## Uncomputable lines (7, all group B): recommended keep

Each keeps its line; none is matched except the fourth. The check T6 adds should list these seven by VA and name
as `uncomputable`, never pass them silently and never fail the gate on them; a later pin of the base table makes
each computable.

- 0x000946F7 `?Render@SwampSceneNode@@MBEXABUMatrix@@@Z` (pin_hand:57) and
  0x000946F7 `?UpdateAnimation@SwampSceneNode@@MAEXI@Z` (pin_hand:62): fold (28 publics); SwampSceneNode has no
  accepted retail `??_7`. Not matched. Keep: 4.4 fold-stub lines, every cited derived table reads the VA.
- 0x0011C7BC `?Update@SwampSceneNode@@MAEXXZ` (pin_hand:73): fold (22 publics); same reason. Not matched. Keep.
- 0x00037178 `?Write@ZipFileHandler@@UAE_NPBXI@Z` (pin_hand:87): fold (3 publics) at MemoryFileHandler slot 0;
  ZipFileHandler's prototype slot 0 holds another public, so the two classes share a folded body, not a base
  slot. Matched (matched_set.toml): the gate's bytes hold the name (D123). Keep.
- 0x00138E4E `?GetDefaultState@BasicDoorMain@@UBEHXZ` (pin_hand:98): fold (4 publics); BasicDoorMain has no
  accepted retail `??_7`; six derived tables read the VA at slot 28. Not matched. Keep.
- 0x001080C6 `?FrameTick@ActivatorMain@@UAEXXZ` (pin_hand:187) and
  0x001083E6 `?Message@ActivatorMain@@UAEXPAVSwampScript@@HPAX@Z` (pin_hand:188): single; ActivatorMain has no
  accepted retail `??_7`, and the four `Activator_FanBoat*` tables the bullets cite are not accepted either
  (their VAs come from the bullet; all four read the VA). Not matched. Keep. These two are the only single-public
  lines (iv) cannot read; an accepted `??_7ActivatorMain` settles them, and T8's `??_GActivatorMain` work
  (pool_notes.toml:414) is the place it could arrive.

## For T6's check

- The record to equal is `slot_pins_8.2_rows.tsv` (per pair; last column the line's verdict): 221 slot lines,
  214 hold, 7 uncomputable, 0 fail.
- pin_rows' slot form (:1095) sees only the table of the name's own class, which is always `holds (own)`. An
  inherited pair is visible only by reading every `retail ??_7Y@@6B@ ... slot k` citation of the bullet, group B
  included. Skip `proto ??_7...` citations.
- A control that fails (iv) alone cannot be ShootingCam's line (it fails (iii) too). A suggestion, not tested
  here: keep a line that holds (inherited) today unchanged and replant its base class's `??_7` pin at a table
  whose slot k reads another VA, so only the base-table comparison changes.

## K13's holds, by hand

History: R8.2-006. R1220 held a line when retail's callee-pop disagrees with the decorated name's argument
bytes, or when another prototype public of the class fits the retail body better; R1226 left the three
better-fit holds for a by-hand look at this pin pass and kept the two callee-pop holds.

What "better fit" measured at 7.4 (t16_pins.md:11-13, :84, :101, :134): the count of differing instructions
between the retail body and each prototype public of the class. In all three cases retail's body is not the
prototype's (27 against 44 instructions, 43 against 6, 62 against 9), so the count mostly follows body length
and says little about identity. The by-hand reading uses what a rewrite cannot change: the bytes the callee
pops, the arguments it reads, what it returns, and where each rival already lives.

### 0x0005FD88: recommend the line

- Slot: `??_7GateMoleMain@@6B@` 0x001D8800 slot 13 (+0x34); one prototype public,
  `?Message@GateMoleMain@@UAEXPAVSwampScript@@HPAX@Z`, own class; i/ii/iii/iv 1/1/1/1.
- Retail body (0x5E): `ret 0xC`; reads three stack arguments and compares the second, an int, with a constant.
  The decorated name has three arguments, 12 bytes. Prototype body: `ret 0xC`.
- The rival R1220 held, `??0GateMoleMain@@QAE@PAVSwampSceneNode@@@Z` (22 differing against the slot public's 23):
  a constructor with one argument pops 4 bytes, not 12, and is pinned at 0x0005FEED (symbols_pin.txt:2851). It
  cannot be this body.
- No other GateMoleMain prototype public pops 12 bytes. Slot +0x34 is Message in the sibling tables
  (`?Message@CymbalsMain` at 0x001DF248 +34, `?Message@TrainMain` at 0x001E4F98 +34).
- (iv): own public, `holds (own)`.

### 0x0007DF60: recommend the line

- Slot: `??_7CymbalsMain@@6B@` 0x001DF248 slot 1 (+0x04); one prototype public,
  `?TestActivate@CymbalsMain@@UBE_NXZ`, own class; i/ii/iii/iv 1/1/1/1.
- Retail body (0x70): plain `ret`, no stack argument read, and both exits set the byte return register (1 on one
  path, 0 on the other): a no-argument function returning bool.
- The rival R1220 held, `?AnimationTrigger@CymbalsMain@@UAEXABV...@std@@MMI@Z` (28 differing against 40): four
  arguments, 16 bytes popped, and accepted at 0x0007DFD0, which is the same table's slot +0x28
  (symbols.txt:1299). It cannot be this body.
- The other CymbalsMain publics with a plain `ret`: `?Activate@CymbalsMain@@UAEXXZ` (accepted 0x0007DE31, slot
  +0x08), `?FrameTick@CymbalsMain@@UAEXXZ` (accepted 0x0007DE6D, slot +0x10), both void and each in its own
  slot; `?creationFunc@CymbalsMain` (static, accepted 0x0007E22A, reads an argument).
- Slot +0x04 is TestActivate in the sibling tables (`?TestActivate@SwampScript` at GateMoleMain +04 and
  TrainMain +04).
- (iv): own public, `holds (own)`.

### 0x00094DD2: recommend the line

- Slot: `??_7TrainMain@@6B@` 0x001E4F98 slot 6 (+0x18); one prototype public,
  `?AnimationFinished@TrainMain@@UAEXXZ`, own class; i/ii/iii/iv 1/1/1/1.
- Retail body (0xA7): plain `ret`, no stack argument read. The decorated name: no arguments, void.
- The rival R1220 held, `?Save@TrainMain@@UAE?AV?$basic_string@...@std@@XZ` (51 differing against 60): returns
  a string by hidden pointer, so it pops 4 bytes, and it is pinned at 0x00123C87, the same table's slot +0x58
  (symbols_pin.txt:9088, K14). 7.4's "held at no retail VA" (t16_pins.md:134) was measured before K14's pin
  landed in the same re-cut; the conflict R8.2-006 notes is settled by the pin.
- Every other TrainMain member public already has its retail address: Message 0x00094721, SetState 0x00094E79,
  Load 0x000946F7, AnimationTrigger 0x000949DE, Save 0x00123C87. AnimationFinished is the one left, and slot
  +0x18 is AnimationFinished in the sibling tables (`?AnimationFinished@MondoMoleMain` at GateMoleMain +18,
  `?AnimationFinished@CarriedObjectMain` at CymbalsMain +18).
- (iv): own public, `holds (own)`.

### 0x00037213 and 0x00037237: stay held

- Slots: `??_7AsyncFileHandler@@6B@` 0x001CDCF4 slot 11 (+0x2C) `?ReadAsync@AsyncFileHandler@@UAEXIPAXI0@Z` and
  slot 12 (+0x30) `?WriteAsync@AsyncFileHandler@@UAEXIPBXIPAX@Z`; each i/ii/iii/iv 1/1/1/1, own class.
- Each retail body (0x24): `ret 0xC`, three stack arguments read. Each decorated name: four arguments, 16 bytes;
  each prototype body: `ret 0x10`. Retail dropped an argument.
- Evidence newer than R1226 (2026-12-12 21:13): none that releases. 7.4 T19 afterwards tried the callers
  0x000371D5 and 0x000371F4, reached equal bytes only with a three-argument declaration, and declined it under
  D78 (pool_notes.toml:406-407); no arity ruling and no D78 ruling has been recorded since (R8.2-006).
- A line under the four-argument name would name a function whose source, written to that name, cannot produce
  retail's `ret 0xC`; a three-argument name is not a prototype public (D78). Held until the developer rules
  on the arity; that ruling belongs to 8.3's sitting, not to this pin pass.

## Proposed lines for T6 (not written; `<NNN>` is the bullet's line once T8 adds it)

pin_hand.txt lines (TAB-separated; tag and class as 7.4 T16's K13 lines, pin_hand.txt:216-245):

```
0x0005FD88	?Message@GateMoleMain@@UAEXPAVSwampScript@@HPAX@Z	func	proto-pdb-public+retail-disasm	evidence-found	compiler_pin.md:<NNN> ### Hand pins (8.2 T8)
0x0007DF60	?TestActivate@CymbalsMain@@UBE_NXZ	func	proto-pdb-public+retail-disasm	evidence-found	compiler_pin.md:<NNN> ### Hand pins (8.2 T8)
0x00094DD2	?AnimationFinished@TrainMain@@UAEXXZ	func	proto-pdb-public+retail-disasm	evidence-found	compiler_pin.md:<NNN> ### Hand pins (8.2 T8)
```

compiler_pin.md section and bullets (C0116; the form of compiler_pin.md:715, which pin_rows' slot check reads):

```
### Hand pins (8.2 T8)
Hand lines for 8.2 (K13's three better-fit holds, released by hand at 8.2 T4, docs/evidence/gen8/slot_pins_8.2.md; D140). Addresses, names and counts only, no bytes (D46).
- `?Message@GateMoleMain@@UAEXPAVSwampScript@@HPAX@Z` 0x0005FD88 (size 0x5E, pin_size; D140): retail ??_7GateMoleMain@@6B@ 0x001D8800 slot 13 (+0x34); slot counts proto 33 retail 33; vptr store by ??0GateMoleMain@@QAE@PAVSwampSceneNode@@@Z 0x0005FEED; body differs: 23 differing instructions (proto 44, retail 27); callee-pop ret 12 = args 12; (iv) own public, holds; rival ??0GateMoleMain pops 4 and is held at 0x0005FEED.
- `?TestActivate@CymbalsMain@@UBE_NXZ` 0x0007DF60 (size 0x70, pin_size; D140): retail ??_7CymbalsMain@@6B@ 0x001DF248 slot 1 (+0x04); slot counts proto 28 retail 28; vptr store by ??0CymbalsMain@@QAE@PAVSwampSceneNode@@@Z 0x0007E082; body differs: 40 differing instructions (proto 6, retail 43); callee-pop ret 0 = args 0, bool returned on both exits; (iv) own public, holds; rival ?AnimationTrigger@CymbalsMain pops 16 and is held at 0x0007DFD0 (slot 10).
- `?AnimationFinished@TrainMain@@UAEXXZ` 0x00094DD2 (size 0xA7, pin_size; D140): retail ??_7TrainMain@@6B@ 0x001E4F98 slot 6 (+0x18); slot counts proto 28 retail 28; vptr store by ??0TrainMain@@QAE@PAVSwampSceneNode@@@Z 0x000948A6; body differs: 60 differing instructions (proto 9, retail 62); callee-pop ret 0 = args 0; (iv) own public, holds; rival ?Save@TrainMain pops 4 and is held at 0x00123C87 (slot 22).
```

Limits of these three, for the ruling:

- The names rest on slot position plus calling shape; nothing ties a body to its name until the row that needs
  it matches (D140's waiver W1, D151). The rows waiting are 0x0005FEED, 0x0007E082 and 0x000948A6
  (pool_notes.toml:362, :378, :391); 7.4 T19's flip rule withdraws a name that fails for a name or signature
  reason.
- The "vptr store by" constructors are the script's own-store reading ((i) = 1 in the record's K13 section);
  `??0GateMoleMain` and `??0CymbalsMain` are `near-corr` pins and `??0TrainMain` a symbols.txt `unverified`
  row, so T8 runs `pin_rows` on a scratch copy first (C0095) and drops any line it refuses.
- 0x0007E082 also needs slot +0x34's and the fold's names (pool_notes.toml:378): this line alone does not free
  that row. 0x000948A6 also needs `??_GTrainMain` (pool_notes.toml:391).
