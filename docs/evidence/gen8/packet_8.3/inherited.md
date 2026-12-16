# 8.3 packet: inherited pins (T2.c4)

Read-only evidence for the 8.3 ruling. Nothing is applied: no config/ or src/ write, no recut, no gate (R1145).
Script: `PY docs/evidence/gen8/packet_8.3/inherited.py` (scratch copies under .run/8.3/t2/c4/, deleted at exit;
name_sites runs in-process with its outputs redirected to scratch, so derived/ is untouched). It exits 0 only when
its printed verdict lines equal the `verdicts` block below. Names, VAs and counts only (D46).

## 1. ??0ActivatorMain 0x00107F5C (symbols_pin.txt:5526, site-corr)

No existing route raises it (V1.1-V1.5):
- `--promote-corr`: route near, `route-near:no-agreeing-site` (as 8.2 T12 saw).
- `--promote-class`, `--promote-data`: no entry (data rows only).
- `--near`: reason `already` (sim 92.86, 3 agreeing sites in near_check); a sized site-corr line is never rewritten,
  so no near-corr line is written.
- Retag on a copy: `+site-corr+callee-bytes` and `+proto-neighbour+retail-bytes` -> `route-func:callee-bytes-differ`
  (proto proc length 53, retail size 60); `+anchor-window+caller-xref` -> `route-near:no-agreeing-site`;
  `+retail-xref` and `+retail-disasm` -> `hand-row-not-listed` (both need a pin_hand line).
- Why no site: pin_rows' site index is built from symbols.txt functions only. The one corresponding caller,
  ?creationFunc@ActivatorMain 0x00107F98, is a pin row (disasm-verified, fail-free) masked-equal to proto 0x004F292B;
  its rel32 at +0x1F reaches proto 0x004F28F6 (1 public, the ctor's name) and retail 0x00107F5C (V1.6).

Proposed hand line (V1.8-V1.11), replanted: passes, other rows moved 0:
- symbols_pin.txt:5526 retag in place: `0x00107F5C func 0x3C ??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z proto-pdb-public+retail-disasm disasm-verified`
- pin_hand.txt: `0x00107F5C<TAB>??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z<TAB>func<TAB>proto-pdb-public+retail-disasm<TAB>evidence-found<TAB>compiler_pin.md:866 ### Hand pins (8.3 T2)`
- compiler_pin.md: a new `### Hand pins (8.3 T2)` heading after line 862 (line 864), one intro line, then the
  bullet at line 866, as V1.11 prints it. The line numbers hold only if compiler_pin.md still ends at line 862
  when this is applied.
- It would be wrong if 0x00107F5C were another class's ctor that the creationFunc call reaches through a fold or
  thunk. The evidence makes that unlikely: the caller is masked-equal and its proto call has a single public, and
  both ctors store the vptr at the same offset. pin_rows checks only that the name and VA appear in the bullet
  (`hand-va-not-in-evidence`), so it would not catch a wrong name. Only the D123 gate on a draft of the ctor
  would (objdiff and bytes against retail).

## 2. ??_7ActivatorMain@@6B@ 0x001EF888 (in no pin file)

Storer: the ctor's vptr store at +0x12 (proto stores 0x005D8468 at the same offset); 28 slots in both (V2.0).
Class V (a site-corr row planted on a copy, then `--promote-class` dry and the vptr retag replanted):
- Before item 1: `route-vptr:storer-unnamed` (the ctor is site-corr, so not accepted) (V2.1).
- After item 1's hand line: passes. No hand line is needed (V2.2).
- Proposed row (V2.3): `0x001EF888 data - ??_7ActivatorMain@@6B@ proto-pdb-public+site-corr+vptr-store corr-verified`.
  `--promote-class` only retags existing site-corr rows, so the row is added as written (or first as site-corr,
  then `--promote-class --apply`). pin_rows' class V route is the check that admits or refuses it.
- Order: item 1 before item 2. The class V route needs an accepted storer.

## 3. Alias order (C0199) and the replant of items 1-3 together

- Scratch order: ??_GActivatorMain swapped below ??_GCrossBowMain (0x00107FBF), and ??_GDigitalClockHud moved
  below ??_EDigitalClockHud (0x000841A6). ApplySymbols uses the last line at a VA, so these two become the cut
  names (V3.0-V3.1).
- pin_rows replant: all 7 lines of interest pass. Rows with fails: 0 in the real file, 0 in the scenario (V3.2-V3.3).
- candidates.compute (C0511), real file -> scenario (V3.4-V3.5):
  - 0x00107F5C: not a lane row -> pass.
  - 0x00107F98: held (1 provisional target) -> pass.
  - 0x00107FBF and 0x000841A6: pass -> pass. Their wall is the cut label (objdiff None). Only a re-cut changes the
    label (C0199, C0511: `--check-cut` cannot show it), so this replant cannot confirm the change. Expected after
    the re-cut: the cut names ??_GActivatorMain and ??_GDigitalClockHud.
  - One other row moves: 0x00019FEC stays held, its provisional targets 2 -> 1.

## 4. The 7 IV_UNCOMPUTABLE lines

Base tables, with each one's storer and verdict (V4.0-V4.3):
- SwampSceneNode: 0x001EAFDC, stored by ??0SwampSceneNode@@QAE@H@Z 0x000B4376 (symbols.txt) at +0xC; 9 slots.
  - Class V passes. Proposed row: `0x001EAFDC data - ??_7SwampSceneNode@@6B@ proto-pdb-public+site-corr+vptr-store corr-verified`.
  - Side effect: it also turns the class V candidate ??_7CollidableCylinder@@6B@ 0x001EAFAC from
    `route-vptr:slot-count-differs` to pass.
- ZipFileHandler: 0x001CDCBC, already accepted (symbols_pin.txt:514, corr-verified). No pin is needed.
- BasicDoorMain: 0x001EF788, stored by ??0BasicDoorMain 0x00107C33 at +0x12; 29 slots.
  - Class V gives `route-vptr:storer-unnamed`: that storer is site-corr, and its `--promote-corr` verdict is
    `route-func:callee-bytes-differ` (V1.1b).
  - Proposed hand line, replanted: passes.
    - symbols_pin.txt: `0x001EF788 data - ??_7BasicDoorMain@@6B@ proto-pdb-public+retail-disasm disasm-verified`
    - pin_hand.txt: `0x001EF788<TAB>??_7BasicDoorMain@@6B@<TAB>data<TAB>proto-pdb-public+retail-disasm<TAB>evidence-found<TAB>compiler_pin.md:867 ### Hand pins (8.3 T2)`
    - compiler_pin.md: the V4.7 bullet.
  - It would be wrong if 0x00107C33 were not BasicDoorMain's ctor. Its own name is only site-corr, so this line
    rests on an unaccepted storer, and no check catches that: pin_rows checks only the name and VA in the bullet.
  - Alternative: a ctor hand line like item 1's, after which class V could admit the table. Not tested here.
- ActivatorMain: 0x001EF888, item 2.

D140 (iv) with these pins on the copy, IV_UNCOMPUTABLE emptied (V4.4-V4.6):
- Six lines become computable and hold:
  - ?Render, ?UpdateAnimation and ?Update@SwampSceneNode (every cited pair holds once SwampSceneNode's table is
    accepted; the cited derived tables were already accepted).
  - ?GetDefaultState@BasicDoorMain (6 pairs).
  - ?FrameTick and ?Message@ActivatorMain (4 pairs each).
- One line stays uncomputable: ?Write@ZipFileHandler 0x00037178, `base-proto-slot-other-public`. Its bullet cites
  ??_7MemoryFileHandler@@6B@ slot 0, a fold slot. In the row name's own class, ZipFileHandler's proto slot 0 holds
  another public (V4.9). ZipFileHandler's table is already accepted, so no pin can close this line.
  - Without that one citation the bullet's line holds (V4.9). That fix is a rewrite of compiler_pin.md:429, not a
    pin, and is not proposed here.
- Scenario rows with fails: 1 when the waiver is emptied (that line), 0 with IV_UNCOMPUTABLE as listed (V4.8).
- So with the pins, the R1345 waiver can shrink to the one ZipFileHandler key. The six others would then be proved
  by (iv).

## 5. AsyncFileHandler ReadAsync 0x00037213 / WriteAsync 0x00037237: arity facts

- Retail: both bodies `ret 12`, with no table name. They sit in ??_7AsyncFileHandler@@6B@ 0x001CDCF4 slots 11 and
  12 (V5.1, V5.3).
- PDB: ?ReadAsync@AsyncFileHandler@@UAEXIPAXI0@Z and ?WriteAsync@AsyncFileHandler@@UAEXIPBXIPAX@Z, 4 args = 16
  bytes each. Their proto bodies (0x0042591B, 0x00425942; 1 public each) are `ret 16` (V5.1).
- Base slot: they override FileHandler::ReadAsync/WriteAsync (slots 11 and 12 of ??_7FileHandler@@6B@ 0x001CDC3C).
  - PDB base: 4 args = 16 bytes. The proto base body 0x004070AB folds 3 publics and is `ret 16`.
  - Retail base slot 11 and slot 12 both hold 0x00017E4D, `ret 12`, whose 3 table names are SwampScript members.
  - So the retail base's arity is also 12 bytes (V5.2-V5.3).
- Held callers 0x000371D5 (?Read@AsyncFileHandler) and 0x000371F4 (?Write@AsyncFileHandler): each makes 3 argument
  pushes, then an indirect call through slot 11 or slot 12 (V5.4).
- Options:
  - (a) Keep held. Writes nothing and frees 0 rows.
  - (b) Pin the PDB names at 0x00037213/0x00037237 (hand lines `?ReadAsync@AsyncFileHandler@@UAEXIPAXI0@Z`,
    `?WriteAsync@AsyncFileHandler@@UAEXIPBXIPAX@Z`).
    - The callee-pop hold-check refuses them: retail ret 12 is not the 16 decorated argument bytes (C0387; held as
      `callee-pop` in naming_levers K13, :1536-1537).
    - With the 4-argument declaration, the callers push 4 arguments where retail pushes 3, and the bodies would end
      in `ret 16`, not retail's `ret 12`. Frees 0 matched rows. The best caller draft on record is 88.21 (7.4 T19
      note, pool_notes.toml:403; not re-run here).
  - (c) Declare the retail arity (3 args) in source. The PDB shows 4, so this conflicts with D78, which 7.4 T19
    declined. Per the pool_notes notes (not re-run): 0x000371D5 reaches 100; 0x000371F4's bytes are equal but objdiff
    is 38.89, which is not matched under D123. The callee bodies are not drafted.
  - The 16 wall-vtable-relink rows that cite these VAs also need other pins, such as the fold aliases at 0x00017E4D
    and ?IsOperationComplete@FileHandler 0x000A5460 (V5.5). No option frees them alone.

## Verdicts

```verdicts
V1.0 row symbols_pin.txt:5526 0x00107F5C ??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z status site-corr
V1.1b name_sites --promote-corr, same run, ??0BasicDoorMain 0x00107C33 (item 4's storer): route func verdict fail reason route-func:callee-bytes-differ
V1.1 name_sites --promote-corr (rc 0): route near verdict fail reason route-near:no-agreeing-site
V1.2 name_sites --promote-class (rc 0): no candidate entry for 0x00107F5C (the route takes data rows only; 335 candidate(s); pass 2, fail 333)
V1.3 name_sites --promote-data (rc 0): no candidate entry for 0x00107F5C (the route takes data rows only; 37 site-corr data pin(s); pass 0, fail 37)
V1.4 name_sites --near (rc 0): reason already (sim 92.86, agree 3); near_pins line written: no (only new/upgrade lines are written; a sized site-corr line is `already`)
V1.5 retag +site-corr+callee-bytes -> route-func:callee-bytes-differ
V1.5 retag +proto-neighbour+retail-bytes -> route-func:callee-bytes-differ
V1.5 retag +anchor-window+caller-xref -> route-near:no-agreeing-site
V1.5 retag +retail-xref -> hand-row-not-listed
V1.5 retag +retail-disasm -> hand-row-not-listed
V1.6 facts: proto ??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z 0x004F28F6 (1 public, proc length 53; retail size 60; callee bytes callee-bytes-differ); caller ?creationFunc@ActivatorMain@@CAPAVSwampScript@@PAVSwampSceneNode@@@Z 0x00107F98 disasm-verified fail-free, masked-equal to proto 0x004F292B (yes), rel32 at +0x1F proto 0x004F28F6 retail 0x00107F5C; pin_rows site index entries for retail 0x00107F5C: 0 (built from symbols.txt functions only)
V1.7 facts: vptr stores proto +0x12 0x005D8468 (??_7ActivatorMain@@6B@), retail +0x12 0x001EF888
V1.8 proposed symbols_pin line 5526 (retag in place): 0x00107F5C func 0x3C ??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z proto-pdb-public+retail-disasm disasm-verified
V1.9 proposed pin_hand line: 0x00107F5C <TAB> ??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z <TAB> func <TAB> proto-pdb-public+retail-disasm <TAB> evidence-found <TAB> compiler_pin.md:866 ### Hand pins (8.3 T2)
V1.10 replant ctor hand line: disasm-verified passes; other rows moved 0
V2.0 ??_7ActivatorMain@@6B@ 0x001EF888: stored by ??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z 0x00107F5C at +0x12; proto 0x005D8468; slots proto 28 retail 28; names at the VA 0
V2.1 class V before item 1 (ctor site-corr): --promote-class (rc 0) count line without the row `name_sites --promote-class: 335 candidate(s); pass 2, fail 333`, with it `name_sites --promote-class: 336 candidate(s); pass 2, fail 334`, reason lines only in the second `reason vptr: route-vptr:storer-unnamed 1`; direct +site-corr+vptr-store replant -> route-vptr:storer-unnamed; other class V candidates whose verdict the new row changes: 0
V2.2 class V after item 1 (ctor hand line): --promote-class (rc 0) count line without the row `name_sites --promote-class: 335 candidate(s); pass 2, fail 333`, with it `name_sites --promote-class: 336 candidate(s); pass 3, fail 333`, reason lines only in the second none; direct +site-corr+vptr-store replant -> passes; other class V candidates whose verdict the new row changes: 0
V2.3 proposed symbols_pin line (new row, route class V; no hand line): 0x001EF888 data - ??_7ActivatorMain@@6B@ proto-pdb-public+site-corr+vptr-store corr-verified
V3.0 real order: ??_GActivatorMain :9105 before ??_GCrossBowMain :9106; ??_GDigitalClockHud :9102 before ??_EDigitalClockHud :9142
V3.1 scratch order: last name at 0x00107FBF ??_GActivatorMain@@UAEPAXI@Z, at 0x000841A6 ??_GDigitalClockHud@@UAEPAXI@Z (ApplySymbols: the last line at a VA names the cut symbol, C0199/C0130)
V3.2 replant 0x00107F5C ??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z: disasm-verified passes
V3.2 replant 0x001EF888 ??_7ActivatorMain@@6B@: corr-verified passes
V3.2 replant 0x00107FBF ??_GActivatorMain@@UAEPAXI@Z: disasm-verified passes
V3.2 replant 0x00107FBF ??_GCrossBowMain@@UAEPAXI@Z: disasm-verified passes
V3.2 replant 0x000841A6 ??_GDigitalClockHud@@UAEPAXI@Z: disasm-verified passes
V3.2 replant 0x000841A6 ??_EDigitalClockHud@@UAEPAXI@Z: disasm-verified passes
V3.2 replant 0x00107F98 ?creationFunc@ActivatorMain@@CAPAVSwampScript@@PAVSwampSceneNode@@@Z: disasm-verified passes
V3.3 replant rows with fails: real file 0, scenario 0
V3.4 candidates row 0x00107F5C: real not a lane row -> scenario pass
V3.4 candidates row 0x00107F98: real held (reloc: provisional: 1 target(s) with status outside STATUSES) -> scenario pass
V3.4 candidates row 0x00107FBF: real pass -> scenario pass
V3.4 candidates row 0x000841A6: real pass -> scenario pass
V3.5 other candidates rows changed: 1 (0x00019FEC: held (reloc: provisional: 2 target(s) with status outside STATUSES) -> held (reloc: provisional: 1 target(s) with status outside STATUSES))
V4.0 ??_7SwampSceneNode@@6B@ 0x001EAFDC: storer ??0SwampSceneNode@@QAE@H@Z 0x000B4376 store +0xC; slots proto 9 retail 9; real-file accepted retail VA(s) none
V4.0 ??_7ZipFileHandler@@6B@ 0x001CDCBC: storer ??0ZipFileHandler@@QAE@PAX@Z 0x00037090 store +0xC; slots proto 14 retail 14; real-file accepted retail VA(s) 0x001CDCBC
V4.0 ??_7BasicDoorMain@@6B@ 0x001EF788: storer ??0BasicDoorMain@@QAE@PAVSwampSceneNode@@@Z 0x00107C33 store +0x12; slots proto 29 retail 29; real-file accepted retail VA(s) none
V4.0 ??_7ActivatorMain@@6B@ 0x001EF888: storer ??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z 0x00107F5C store +0x12; slots proto 28 retail 28; real-file accepted retail VA(s) none
V4.1 ??_7SwampSceneNode@@6B@ class V (with items 1-3): --promote-class (rc 0) count line without the row `name_sites --promote-class: 335 candidate(s); pass 2, fail 333`, with it `name_sites --promote-class: 336 candidate(s); pass 4, fail 332`, reason lines only in the second `reason vptr: route-vptr:slot-count-differs 12`; direct +site-corr+vptr-store replant -> passes; other class V candidates whose verdict the new row changes: 1 (0x001EAFAC ??_7CollidableCylinder@@6B@: route-vptr:slot-count-differs -> passes)
V4.2 proposed symbols_pin line (new row, route class V): 0x001EAFDC data - ??_7SwampSceneNode@@6B@ proto-pdb-public+site-corr+vptr-store corr-verified
V4.1 ??_7BasicDoorMain@@6B@ class V (with items 1-3): --promote-class (rc 0) count line without the row `name_sites --promote-class: 335 candidate(s); pass 3, fail 332`, with it `name_sites --promote-class: 336 candidate(s); pass 3, fail 333`, reason lines only in the second `reason vptr: route-vptr:storer-unnamed 1`; direct +site-corr+vptr-store replant -> route-vptr:storer-unnamed; other class V candidates whose verdict the new row changes: 0
V4.2 proposed symbols_pin line (new row, hand): 0x001EF788 data - ??_7BasicDoorMain@@6B@ proto-pdb-public+retail-disasm disasm-verified; pin_hand: 0x001EF788 <TAB> ??_7BasicDoorMain@@6B@ <TAB> data <TAB> proto-pdb-public+retail-disasm <TAB> evidence-found <TAB> compiler_pin.md:867 ### Hand pins (8.3 T2)
V4.3 replant 0x001EAFDC ??_7SwampSceneNode@@6B@: corr-verified passes
V4.3 replant 0x001EF788 ??_7BasicDoorMain@@6B@: disasm-verified passes
V4.4 real: 0x000946F7 ?Render@SwampSceneNode@@MBEXABUMatrix@@@Z: line uncomputable:no-accepted-retail-vt; pairs uncomputable:no-accepted-retail-vt x3 (AmbientSound slot 8, GameCam slot 8, RegionTrigger slot 8); row fails without the waiver: hand-va-base-uncomputable:no-accepted-retail-vt
V4.5 pinned: 0x000946F7 ?Render@SwampSceneNode@@MBEXABUMatrix@@@Z: line holds; pairs holds x3 (AmbientSound slot 8, GameCam slot 8, RegionTrigger slot 8); row fails without the waiver: none
V4.4 real: 0x000946F7 ?UpdateAnimation@SwampSceneNode@@MAEXI@Z: line uncomputable:no-accepted-retail-vt; pairs uncomputable:no-accepted-retail-vt x5 (AmbientSound slot 6, EyeUI slot 6, FrontEndUI slot 6 +2); row fails without the waiver: hand-va-base-uncomputable:no-accepted-retail-vt
V4.5 pinned: 0x000946F7 ?UpdateAnimation@SwampSceneNode@@MAEXI@Z: line holds; pairs holds x5 (AmbientSound slot 6, EyeUI slot 6, FrontEndUI slot 6 +2); row fails without the waiver: none
V4.4 real: 0x0011C7BC ?Update@SwampSceneNode@@MAEXXZ: line uncomputable:no-accepted-retail-vt; pairs uncomputable:no-accepted-retail-vt x1 (RegionTrigger slot 7); row fails without the waiver: hand-va-base-uncomputable:no-accepted-retail-vt
V4.5 pinned: 0x0011C7BC ?Update@SwampSceneNode@@MAEXXZ: line holds; pairs holds x1 (RegionTrigger slot 7); row fails without the waiver: none
V4.4 real: 0x00037178 ?Write@ZipFileHandler@@UAE_NPBXI@Z: line uncomputable:base-proto-slot-other-public; pairs holds x2 (ZipFileHandler slot 3, MemoryFileHandler slot 3); uncomputable:base-proto-slot-other-public x1 (MemoryFileHandler slot 0); row fails without the waiver: hand-va-base-uncomputable:base-proto-slot-other-public
V4.5 pinned: 0x00037178 ?Write@ZipFileHandler@@UAE_NPBXI@Z: line uncomputable:base-proto-slot-other-public; pairs holds x2 (ZipFileHandler slot 3, MemoryFileHandler slot 3); uncomputable:base-proto-slot-other-public x1 (MemoryFileHandler slot 0); row fails without the waiver: hand-va-base-uncomputable:base-proto-slot-other-public
V4.4 real: 0x00138E4E ?GetDefaultState@BasicDoorMain@@UBEHXZ: line uncomputable:no-accepted-retail-vt; pairs uncomputable:no-accepted-retail-vt x6 (GateSmallMain slot 28, CrawdadTrapMain slot 28, DockSubMain slot 28 +3); row fails without the waiver: hand-va-base-uncomputable:no-accepted-retail-vt
V4.5 pinned: 0x00138E4E ?GetDefaultState@BasicDoorMain@@UBEHXZ: line holds; pairs holds x6 (GateSmallMain slot 28, CrawdadTrapMain slot 28, DockSubMain slot 28 +3); row fails without the waiver: none
V4.4 real: 0x001080C6 ?FrameTick@ActivatorMain@@UAEXXZ: line uncomputable:no-accepted-retail-vt; pairs uncomputable:no-accepted-retail-vt x4 (Activator_FanBoatAMain slot 4, Activator_FanBoatBMain slot 4, Activator_FanBoatCMain slot 4 +1); row fails without the waiver: hand-va-base-uncomputable:no-accepted-retail-vt
V4.5 pinned: 0x001080C6 ?FrameTick@ActivatorMain@@UAEXXZ: line holds; pairs holds x4 (Activator_FanBoatAMain slot 4, Activator_FanBoatBMain slot 4, Activator_FanBoatCMain slot 4 +1); row fails without the waiver: none
V4.4 real: 0x001083E6 ?Message@ActivatorMain@@UAEXPAVSwampScript@@HPAX@Z: line uncomputable:no-accepted-retail-vt; pairs uncomputable:no-accepted-retail-vt x4 (Activator_FanBoatAMain slot 13, Activator_FanBoatBMain slot 13, Activator_FanBoatCMain slot 13 +1); row fails without the waiver: hand-va-base-uncomputable:no-accepted-retail-vt
V4.5 pinned: 0x001083E6 ?Message@ActivatorMain@@UAEXPAVSwampScript@@HPAX@Z: line holds; pairs holds x4 (Activator_FanBoatAMain slot 13, Activator_FanBoatBMain slot 13, Activator_FanBoatCMain slot 13 +1); row fails without the waiver: none
V4.6 pinned scenario (IV_UNCOMPUTABLE emptied) rows with fails: 1 (0x00037178 ?Write@ZipFileHandler@@UAE_NPBXI@Z: hand-va-base-uncomputable:base-proto-slot-other-public)
V4.8 pinned scenario (IV_UNCOMPUTABLE as listed) rows with fails: 0
V4.9 ?Write@ZipFileHandler@@UAE_NPBXI@Z: ZipFileHandler proto slot 0 holds 1 public(s), not the row name; bullet compiler_pin.md:429 without `??_7MemoryFileHandler@@6B@ slot 0` -> line holds (not proposed: a bullet rewrite, no pin)
V4.7 proposed compiler_pin.md bullet: - `??_7BasicDoorMain@@6B@` 0x001EF788: vptr store by `??0BasicDoorMain@@QAE@PAVSwampSceneNode@@@Z` 0x00107C33 at +0x12 (the proto storer's store at the same offset writes proto ??_7BasicDoorMain@@6B@ 0x005D8368); slot counts proto 29 = retail 29; no other name at the VA.
V1.11 proposed compiler_pin.md heading `### Hand pins (8.3 T2)` after line 862, bullet line 866: - `??0ActivatorMain@@QAE@PAVSwampSceneNode@@@Z` 0x00107F5C (size 0x3C, as its site-corr row; D140 not involved): caller-xref from `?creationFunc@ActivatorMain@@CAPAVSwampScript@@PAVSwampSceneNode@@@Z` 0x00107F98 (disasm-verified, fail-free row), masked-equal to proto 0x004F292B, whose rel32 at +0x1F reaches proto 0x004F28F6 (1 public, this name) and retail 0x00107F5C; vptr store at +0x12 in both, proto ??_7ActivatorMain@@6B@ 0x005D8468, retail 0x001EF888; slot counts proto 28 = retail 28; body differs (proto proc length 53, retail 60: pin_rows route-func:callee-bytes-differ); pin_rows' site index omits the caller (a pin row, not a symbols.txt function), so route-near:no-agreeing-site.
V5.1 0x00037213 retail ret 12 (at 0x00037234); no table name (0); PDB ?ReadAsync@AsyncFileHandler@@UAEXIPAXI0@Z at proto 0x0042591B (1 public, proc length 39): 4 args = 16 bytes, proto ret 16
V5.2 base ?ReadAsync@FileHandler@@UAEXIPAXI0@Z: 4 args = 16 bytes; proto body 0x004070AB (3 publics, proc length 3) ret 16
V5.1 0x00037237 retail ret 12 (at 0x00037258); no table name (0); PDB ?WriteAsync@AsyncFileHandler@@UAEXIPBXIPAX@Z at proto 0x00425942 (1 public, proc length 39): 4 args = 16 bytes, proto ret 16
V5.2 base ?WriteAsync@FileHandler@@UAEXIPBXIPAX@Z: 4 args = 16 bytes; proto body 0x004070AB (3 publics, proc length 3) ret 16
V5.3 ??_7AsyncFileHandler@@6B@ 0x001CDCF4 slot 11 (+0x2C): retail 0x00037213 ret 12, 0 table name(s); proto slot 0x0042591B 1 public(s) incl. ?ReadAsync@AsyncFileHandler@@UAEXIPAXI0@Z
V5.3 ??_7AsyncFileHandler@@6B@ 0x001CDCF4 slot 12 (+0x30): retail 0x00037237 ret 12, 0 table name(s); proto slot 0x00425942 1 public(s) incl. ?WriteAsync@AsyncFileHandler@@UAEXIPBXIPAX@Z
V5.3 ??_7FileHandler@@6B@ 0x001CDC3C slot 11 (+0x2C): retail 0x00017E4D ret 12, 3 table name(s); proto slot 0x004070AB 3 public(s) incl. ?ReadAsync@FileHandler@@UAEXIPAXI0@Z, ?WriteAsync@FileHandler@@UAEXIPBXIPAX@Z
V5.3 ??_7FileHandler@@6B@ 0x001CDC3C slot 12 (+0x30): retail 0x00017E4D ret 12, 3 table name(s); proto slot 0x004070AB 3 public(s) incl. ?ReadAsync@FileHandler@@UAEXIPAXI0@Z, ?WriteAsync@FileHandler@@UAEXIPBXIPAX@Z
V5.4 caller 0x000371D5 ?Read@AsyncFileHandler@@UAE_NPAXI@Z: 5 pushes before its call, 2 pops after it (saved registers), so 3 argument pushes; indirect call through vtable slot 11 (+0x2C); caller ret 8
V5.4 caller 0x000371F4 ?Write@AsyncFileHandler@@UAE_NPBXI@Z: 5 pushes before its call, 2 pops after it (saved registers), so 3 argument pushes; indirect call through vtable slot 12 (+0x30); caller ret 8
V5.5 pool_notes rows citing 0x00037213/0x00037237: 18; wall-thinker (the arity wall): 0x000371D5, 0x000371F4; others 16 (buckets wall-vtable-relink 16), e.g. 0x00037459, 0x000374B7, 0x000374D3
```
