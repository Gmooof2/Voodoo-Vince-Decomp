# 7.4 T9.c3: the S9 singles (??1 fold names, renames, R1182 rows)

Source items: validation.md V7.4-S9; 7.3 T10.md:24, T19.md:27, T20.md:25; symbols.txt:178. Route results:
`singles.py` (beside this file) in a scratch clone at 37349bf8a, one `pin_rows.py --build` per plant, baseline 8458
rows 0 fails. Names, VAs, counts and scores only (D46). D152: every name below was checked in symbols.txt,
symbols_pin.txt, pin_hand.txt and matched_set.toml; "matched" means a matched_set.toml `va =` row.
Proto VAs from derived/pdb_info/default (seg 1, base 0x00400400); retail facts from `va_dis.py dis/vt`.

## 1. ??1 fold names (5 ctors)

Common facts (all 5 ctors): no EH registration in any of the five ctor bodies (0 frame-handler references), so no
ctor unwind names a dtor; the dtor VA comes from the class's ??_7 slot 0 and the ??_G there.

### CannonMain 0x0005D5AE, VinceDrinkjug 0x00129D49, MirrorUrnMain 0x0006B9B0, PipeGasMain 0x000816C8
- PDB: no `??1<class>` public for any of the 4 (publics hold ??_G, ??_E, ??_7 only). Each is a CritterMain child.
- ??_7 slot 0 (CannonMain 0x001D78E8, VinceDrinkjug 0x001F79D0, MirrorUrnMain 0x001DAB78, PipeGasMain 0x001DFDE8)
  = 0x000E2D89, the shared ??_G/??_E fold: 48 pin rows there (24 classes x ??_G/??_E), size 0x1C,
  fold-alias+callee-bytes disasm-verified; all 4 classes' ??_G and ??_E already pinned (symbols_pin.txt:4527-4534).
  Proto fold 0x0043F7C7: 202 publics, proc length 28 (Cannon.obj, VinceDrinkjug.obj, Mirror.obj, PipeGas.obj each
  emit a ??_G proc there).
- The dtor the ??_G calls: retail 0x000186B2 (proto 0x00407909, whose public is ??1CritterMain). 0x000186B2 is
  symbols.txt:178 `??1CritterMain@@UAE@XZ` size 0x1A, matched (matched_set.toml:1563, Onion.obj).
- Settled: the records do not disagree on a VA. 0x000E2D89 is the classes' ??_G fold; 0x000186B2 is the dtor it
  runs, ??1CritterMain, inherited. There is no ??1CannonMain/VinceDrinkjug/MirrorUrnMain/PipeGasMain in the PDB
  (D78: no name to pin). The PDB gives each class `??_G<class>`/`??_E<class>` (compiler-generated scalar/vector
  deleting dtors) and the base `??1CritterMain`.
- Our source declares a dtor the PDB lacks: `virtual ~CannonMain();` (Cannon.cpp:280), `virtual ~VinceDrinkjug();`
  (VinceDrinkjug.cpp:224); MirrorUrnMain (Mirror.cpp:170) and PipeGasMain (PipeGas.cpp:184) declare none.
  Our ??_G of the first two therefore calls a ??1 with no retail VA (C0287's "our ??1X has no VA by name").
- Plants (each class alike): `??1<class>` fold-alias at 0x000186B2 refused (name-not-public,
  fold-other-name-not-alias, route-fold:proto-name); at 0x000E2D89 refused (name-not-public, and it breaks the fold:
  49 fold-other-name-not-alias rows + 15 route-slotnames:slot-site-corr vtables); hand `retail-disasm` at
  0x000186B2 refused (va-two-names: ??1CritterMain is the symbols.txt name there).
- Frees: 0 by any pin. S9's 4 ctor rows stay blocked on relink at 0x000E2D89, not on a missing name: the ??_G pins
  exist. Next lever is source (drop the undeclared-in-PDB dtors at Cannon.cpp:280, VinceDrinkjug.cpp:224) and
  C0297's one ??_G per fold VA per relink; not measured here (no relink run).

### VinceWalkOut 0x00136386
- PDB: no `??1VinceWalkOut` public. Base SwampScript (not CritterMain).
- ??_7VinceWalkOut 0x001F9BB0 slot 0 = 0x00136462: unnamed in both tables, no candidates row. Proto fold 0x0047666A,
  4 publics (??_G/??_E WalkWayIntactMain, ??_G/??_E VinceWalkOut), procs in MuseumWalkWay.obj and VinceWalkOut.obj,
  length 42; proto_map class identical, 1 target (0x00136462); covering unit VinceWalkOut.obj.
- The ??_G body runs the compiler-generated dtor inline: its calls go to 0x000111D6 (basic_string _Tidy, a member at
  +0x50) and 0x000ACEB0 (symbols.txt ??1SwampScript). So VinceWalkOut's dtor has no VA of its own; the PDB's names
  for it are `??_GVinceWalkOut`/`??_EVinceWalkOut` (deleting dtors) and the inherited `??1SwampScript`.
- Our VinceWalkOut.cpp:291 declares `virtual ~VinceWalkOut();` (not in the PDB).
- Plants: `??1VinceWalkOut` fold-alias at 0x00136462 refused (name-not-public, route-fold:proto-name). The 4
  fold-alias rows (??_E/??_G WalkWayIntactMain, ??_E/??_G VinceWalkOut, 0x00136462 size 0x2A, VinceWalkOut last as
  cut label) admitted.
- Frees: S9 counts 1 (the ctor 0x00136386) for this item; the 4 rows also give S9's ??_GWalkWayIntactMain need at
  0x00136462 its pin. Relink not run.

## 2. Renames
pin_rows checks names, not order, so every reorder is admitted. The cut label is the last row at a VA (C0130,
C0171); the label reaches candidates and match_one only after a re-cut.

- 0x00073BE0 (theSquare.obj): 10 rows (5 ??_G + 5 ??_E), last today ??_GZombieCryptMain (:4360), so the pool row is
  ??_GZombieCryptMain. Proto fold 0x00445A85 (38 publics); theSquare.obj's procs there include StoreDoorMain, not
  ZombieCryptMain (ZombieGuidanceCounselor.obj) or ArmorDilloChuteMain (MainTunnel.obj). Change: move :4358
  ??_GStoreDoorMain to after :4360; nothing added or removed. Plant admitted. Frees (S9): itself; the fold also
  blocks 0x00058A18, 0x00061AE6, 0x00061BE3 (own ??_G pins).
- 0x0003F9AB (ScareHouse.obj): rows :4218 ?AnimationFinished@TargetSwitchMain (fold-alias) and :5188
  ?AnimationFinished@RagDollMain (site-corr+callee-bytes), RagDoll last. Proto 0x0047DAF5 holds both publics (procs
  ScareHouse.obj TargetSwitchMain, FrontPorch.obj RagDollMain, length 8 each). proto_map: class ambiguous, 6 retail
  hits (0x000232EB JimmysFanboat, 0x0003F9AB ScareHouse, 0x00060833 GatekeeperJam, 0x0007F399 GasPumps, 0x0009C37D
  TrophyRoom, 0x0011FF2B MondoMole), none in FrontPorch.obj: FrontPorch's body has no copy of its own and folds here.
  Plants: drop RagDoll admitted; drop TargetSwitch admitted; TargetSwitch last (both kept) admitted.
  Bytes support both names (one proto body, both publics); the covering unit supports TargetSwitchMain as the label.
  Recommended change: move :4218 after :5188 (both rows kept). If one row must go: drop :5188 RagDoll, since the
  unit's own proc is TargetSwitch's. Frees (S9): itself.
- 0x000946F7 (BoltroidBattle.obj): 12 rows (:3180-3190, :3192), all hand-tagged (pin_hand.txt:52-62, :157), last :3192 ?UpdateAnimation@SwampSceneNode.
  Proto 0x004FD174 (28 publics) holds ?Load@TrainMain@@UAEXABVBeepTDF@@@Z, BoltroidBattle.obj proc TrainMain::Load
  (length 3); the name is in no table. Change: add `0x000946F7 func 0x3 ?Load@TrainMain@@UAEXABVBeepTDF@@@Z` as the
  last row at the VA. Fold-alias tag refused (route-fold:callee-short: a 3-byte body, as for its 11 siblings);
  hand tag proto-pdb-public+retail-disasm with pin_hand line and compiler_pin bullet admitted (item 5). S9's
  ?AnimationFinished@CutsceneDriver is already pinned there (:3180, pin_hand.txt:157). Frees (S9): itself, and
  TrainMain 0x000948A6's +54 slot.
- 0x000E2D89, the ??_GAirplaneMain row (HUDUI.obj; S8 calls it AirplaneMain::`sdd'): 48 rows, last :4535
  ??_GVoodooShopVinceMain (kept last on purpose, :4526 comment), so the pool row is ??_GVoodooShopVinceMain and
  match_one refuses `not defined` in HUDUI.obj (pool_notes.toml:267). ??_GAirplaneMain's proc is in Airplane.obj
  and our AirplaneMain lives in BumpercarBumpoff.cpp/RocketLab.cpp/ThrottleUp.cpp, not HUDUI.cpp: moving :4507
  ??_GAirplaneMain last (plant admitted) would not clear `not defined`. HUDUI.obj's own ??_G procs at the fold: 9
  (UIHealth, UIBead, UIPage, UIHeart, UIBonusBag, UIBagIcon, UIPageIcon, UIBoxIcon, UIHeartIcon); 5 are pinned there
  and defined in HUDUI.cpp:624-705. Change: move :4522 ??_GUIHealthMain after :4535 (plant admitted); nothing added
  or removed. Risk: ??0VoodooShopVinceMain 0x0013F3E8 is matched and its ??_G relinks onto this fold; whether a
  changed label disturbs it is relink's question (C0297), not measured.

## 3. Plant results (singles.py; 28 plants: 15 refused, 13 admitted)
- refused: dtor-<4 classes>@0x000186B2-fold, @0x000E2D89-fold, @0x000186B2-hand (12);
  dtor-VinceWalkOut@0x00136462-fold; rename-0x000946F7-TrainLoad-fold-last (callee-short);
  r1182-DiaryNew-callee (route-func:callee-bytes-differ, and i10: 1 matched function relocates through it).
- admitted: dtor-VinceWalkOut@0x00136462-hand (see 5); sdd-VinceWalkOut@0x00136462-fold4; the control
  sdd-VinceWalkOut@0x0004BA94-hand-wrong (see 5); rename 0x00073BE0 StoreDoor last; 0x0003F9AB drop RagDoll, drop
  TargetSwitch, TargetSwitch last; 0x000946F7 TrainLoad hand; 0x000E2D89 Airplane last, UIHealth last;
  r1182-DestroyAll-callee; r1182-DestroyAll-hand; r1182-DiaryNew-hand.

## 4. R1182: Diary::New 0x00100280, RegionManager::DestroyAll 0x000C9FDF
Both are near-corr pins (anchor-window+caller-xref), sole name at their VA, sized (0x36, 0x5), passing pin_rows'
near route (D115's two pieces). matched_set `_near_row` (D155) checks in order: one candidates.jsonl row at the
VA; that row the symbol's; its unit the covering unit; no other func name at the VA. Both fail the first (0 rows).
- Diary::New: proto_map row (proto 0x004EAE08, length 45, similarity 88.24) is near-identical with candidateVA
  0x0010027B, the VA of ??1Diary (symbols_pin.txt:1527, size 0x5) just before it. The near lane keys at the
  candidateVA, so candidates.jsonl holds a near row at 0x0010027B under ??1Diary and none at 0x00100280. Conditions
  2-4 would pass (unit Diary.obj covers 0x00100280; one name there). Callee-bytes retag refused
  (callee-bytes-differ; proto 45 bytes vs retail 0x36), so no byte route. Admits it: a candidates row at 0x00100280
  from proto_map's near step (its candidateVA for proto 0x004EAE08, then `candidates.py --write`); otherwise a rule
  change to D155.
- DestroyAll: proto_map row (proto 0x004B5228, length 5) is class excluded, excludeReason thunk, 0 targets; the
  pool takes no excluded row, so no lane holds it. Conditions 2-4 would pass (unit RegionTrigger.obj; one name).
  Admits it: a rule change (D155 or the thunk exclusion), or a byte route. The callee-bytes retag
  (proto-pdb-public+site-corr+callee-bytes disasm-verified) passes pin_rows, and matched_set admits a sole-name
  disasm-verified pin on row_ok (D118) with no candidates row. Which tool step writes that tag on a near-corr row is
  not established here (`name_sites.py --promote-corr` takes site-corr rows per its help).

## 5. Refused routes: the hand line each would need
Form: pin row tag `proto-pdb-public+retail-disasm` (or `retail-disasm` with no public), pin_hand.txt line
`0x<VA8>\t<name>\tfunc\t<tag>\tevidence-found\tcompiler_pin.md:<N> ### Hand pins (7.4 T<n>)`, and a compiler_pin.md
bullet `` - `<name>` 0x<VA8> (size 0x<n>): <evidence> `` (C0116).
- ??1CannonMain/VinceDrinkjug/MirrorUrnMain/PipeGasMain: no hand line; the name is not in the PDB (D78). Planted
  anyway: va-two-names catches it at 0x000186B2.
- ??1VinceWalkOut: no hand line (D78). Planted at 0x00136462 with `retail-disasm`: admitted. Nothing in pin_rows
  catches an invented name at a VA with no other name when the tag claims no public.
- ?Load@TrainMain@@UAEXABVBeepTDF@@@Z 0x000946F7: pin row `0x000946F7 func 0x3 ?Load@TrainMain@@UAEXABVBeepTDF@@@Z
  proto-pdb-public+retail-disasm disasm-verified` (last at the VA); pin_hand `0x000946F7\t?Load@TrainMain@@UAEXABVBeepTDF@@@Z\tfunc\tproto-pdb-public+retail-disasm\tevidence-found\tcompiler_pin.md:<N> ### Hand pins (7.4 T<n>)`;
  bullet: proto 0x004FD174, 28 publics including the name, BoltroidBattle.obj proc TrainMain::Load length 3, retail
  0x000946F7 in BoltroidBattle.obj, the same proto VA as its 11 siblings' bullets (compiler_pin.md:356-366). A wrong name is
  caught: a name not among proto 0x004FD174's publics fails va-two-names against the 12 others.
- Diary::New 0x00100280 (callee route refused): hand retag planted, admitted. Not recommended: the hand route reads
  no bytes, and the body differs from the proto (similarity 88.24), so the D123 bytes at match time are the only
  catcher. The candidates-row route above is the fitting one.
- DestroyAll 0x000C9FDF: the callee route passes; no hand line needed. Hand retag also admitted.
- Control (wrong VA): ??_GVinceWalkOut hand at 0x0004BA94 (an unnamed function) admitted. pin_rows' hand route
  (name public, listed pair, evidence text, section, other names at the VA, site test) did not tie the name to the
  VA. A hand ??_G at a wrong unnamed VA is caught by nothing in pin_rows; relink and byte_compare see it only
  when a matched function relocates through it.
