# Pin pass 9.3 (T2.c2): pins (a)-(d) before one re-cut
No re-cut here; check-cut stays FAIL on the 12 t922pending sites until the re-cut (pins in, cut not yet). Addresses and
names only, no bytes (D46). Inputs: `PY tools/name_sites.py` (bare; derived/name_sites/pins.txt, 14 proposals at start).

## 1 (a)+(b) The 12 t922pending keys' targets (tools/name_sites.py:961-970)
- Route: name_sites bare-run proposals, copied verbatim (no `--apply` scope covers 9 VAs over several units) under
  `# 9.3 T2.c2 name_sites proposals` at the end of config/retail/symbols_pin.txt. 9 lines:
  0x000F7625 ?DoCommonDeathStuff@Vince (site-corr), 0x00111E0A ?insert@?$vector@VParam (site-corr),
  0x001E44B0 ??_7DollGivesMissionCutscene (site-corr), 0x001E4E10 ??_7VinceArrivalFrontPorchCutscene (site-corr),
  0x001E45A0, 0x001E45C8, 0x001E4E88, 0x001E4EAC, 0x001E4EC8 (??_C literals, literal-bytes disasm-verified).
- Status: 4 lines stay site-corr. `--promote-class` dry: 0 retags (route reasons: vptr storer-sibling etc.);
  `--promote-corr` dry: 0x000F7625 route-func:callee-bytes-differ, 0x00111E0A route-near:no-agreeing-site,
  0x001E44B0 / 0x001E4E10 route-slots:slot-bytes-differ. pin_rows all pass (I10 not tripped: no matched row relocates
  through them).
- Untouched proposals (5): 0x000DAA98 ??1BundleBackgroundLoader (DISABLED 5.3 T4), 0x000FEF28 FontManager map insert
  (DISABLED, name over 2000 chars, C0375), 0x001672D4 _D3D__IndexData (accepted not applied, 4.4 T7.1), 0x000C1C27 x2
  _Buynode fold pair (DISABLED 5.3 T4): not in the brief's set; all five are check-cut ACCEPTED_SITES.

## 2 (a) 0x001E4528 ??_7DollThanksVinceCutscene
- Route: none proposes it (no pins.txt line, no residue site, `--ambiguous D113` 0 candidates). Hand row:
  symbols_pin.txt `0x001E4528 data - ??_7DollThanksVinceCutscene@@6B@ proto-pdb-public+retail-data disasm-verified`;
  config/pin_hand.txt row -> compiler_pin.md:950 `### Hand pins (9.3 T2)`.
- Evidence: layout, docs/evidence/gen9/pin_pass_9.2.2.md:150-172 (30 dwords after 0x001E44B0; slot 25 0x00091456 =
  proto 0x00483D06 holding ?AnimationFinished@DollThanksVinceCutscene).
- Gate does not check: that the table is DollThanksVince's (slot 25's proc is a COMDAT fold shared with VinceMeetsJimmy
  and DollyPrelude, both tables named elsewhere). If wrong: drop the line and its pin_hand.txt row.
- D140 (iv): the slot facts sit in the section's intro line; a `??_7Y slot k` citation checks dword T+4k == row VA,
  meaningful for func slot rows, not for a table row (first try with the facts in the bullet failed hand-va-iv-unparsed).
- 0x001DDCA0 not named.

## 3 (c) Fold-alias ??_G for the 7 ctors walled on slot 0
- Route: no tool writes the `# pass vtable; evidence fold` blocks (retriever: not found under tools/ or docs/evidence);
  `--ambiguous fold-alias` proposes only 0x000C1C27. Lines written in the existing blocks' form
  (`proto-pdb-public+fold-alias+callee-bytes disasm-verified`, size 0x1C), each group above the VA's last line (C0008),
  checked by pin_rows' fold route.
- Slot 0 of each class's pinned ??_7 (retail dword, address only) and the ctor at the brief's VA:
  0x0008F7B7 ??0CaptainsRoomRegionMain: ??_7 0x001E3C00 slot 0 -> 0x000244CE: ??_GCaptainsRoomRegionMain
  0x0009EC00 ??0RocketLabRegionMain: ??_7 0x001E7550 -> 0x000244CE: ??_GRocketLabRegionMain
  0x0006C614 ??0DoorExitMain: ??_7 0x001DAF18 -> 0x0006C681: ??_GDoorExitMain
  0x000E3DB9 ??0UIBagIconMain: ??_7 0x001ECCA8 -> 0x000E2D89: ??_GUIBagIconMain
  0x000E43A7 ??0UIHeartIconMain: ??_7 0x001ECEB8 -> 0x000E2D89: ??_GUIHeartIconMain
  0x00130426 ??0VinceExitTrolley: ??_7 0x001F85C8 -> 0x00025012: ??_GVinceExitTrolley
  0x00060A56 ??0GatekeeperTryAgainMenu: ??_7 0x001D8AB4 -> 0x00025128: ??_GGatekeeperTryAgainMenu
- Proto: each class's scalar deleting destructor is a public of an ambiguous proto proc (proto_map functions.jsonl):
  0x004785B8 (CaptainsRoom, RocketLab), 0x0044BE81 (DoorExit), 0x0043F7C7 (UIBag, UIHeart), 0x00491467
  (VinceExitTrolley), 0x00529486 (GatekeeperTryAgainMenu); none listed as no-public.
- Control: a scratch copy swapping ??_GRocketLabRegionMain for ??_GLightBeam (public of proto 0x00457450) replants with
  12 fails; the unchanged copy 0.

## 4 (d) Generator rows (T9)
- 0x000923C4, 0x00092415, 0x00094451, 0x00094687: targets pinned by §1; residue sites now 0 (derived/name_sites
  residue.jsonl after the bare re-run). Confirmed.
- 0x000923EB ?creationFunc@DollThanksVinceCutscene: its literal 0x001E45A0 pinned; 1 residue site left, rel to the
  ctor 0x00092391 (proto-mismatch); §2's table pin is that ctor's need, the re-cut shows whether it frees.
- 0x000774D6 ?creationFunc@VinceMeetsKosmoCutscene: listed. Blocker: its only residue site is rel +0x1F to the ctor
  0x00077455, proto-mismatch, no proposal; no literal key (`--literal-content` dry: 3 proposals, none in this unit).
  The ctor's own table would be 0x001DDCA0, not to be named (brief).

## 5 (e) The 39 (corrected T2.1: was 37) i10 site-corr rows (T2.c3; list phase-ends/phase-9.2.2/logs/T7.c3.md:23-55)
- Routes, dry: `--promote-corr` (and `--bss`) pass 0 of 541 (571); `--promote-class` pass 0 of 332; `--near` new 0,
  upgrade 0. Promoted lines: 0 (none outside the 39 (corrected T2.1: was 37) either). Per-blocker class reasons from a scratch wrapper over
  run_promote_class's replants (.run only).
- Fold-alias lines (c2's form, size 0x1C, above each VA's last line; slot 0 of the class's pinned ??_7; proto fold proc
  holds the ??_G public): ??_GOnBotRegionMain 0x00025012 (??_7 0x001D2448, proto 0x00491467); ??_GBasketCaseTryAgainMenu
  0x00025128 (??_7 0x001E84F4, proto 0x00529486); ??_GTheBogWallowRegionMain, ??_GHouseOMirrorsRegionMain 0x000244CE
  (??_7 0x001CD510 / 0x001D1158, proto 0x004785B8). pin_rows: all pass.
- Expected freed at i10 (blockers now all accepted; no precheck run): 0x00049BD5 ??0OnBotRegionMain,
  0x000A179C ??0BasketCaseTryAgainMenu. Rows below: blocker, route verdicts (corr / class); all need a C0515 hand line or none.
- 0x00011DEC ScriptTree clear: _Erase 0x00011DB1 corr route-near:no-agreeing-site
- 0x00018E1A TexRemap _Erase: ??_G_Node 0x000186CC corr route-near:no-agreeing-site
- 0x00022CB5 DoorOuthouseMain cf: ctor 0x00022C0F corr route-func:callee-bytes-differ
- 0x00028CCB ??0HannahStartBattleRegionMain: ??_7 0x001CC718 corr route-slots:no-agreeing-site; class
  route-slotnames:slot-not-independent, route-vptr:storer-sibling
- 0x0002C027 Crawdaddy cf: ??_7 0x001CCE78 corr route-slots:slot-bytes-differ, class slot-site-corr/no-own-store;
  ??0Critter 0x000EDA8A corr route-func:callee-bytes-differ
- 0x0002D9BC ??0TheBogWallowRegionMain: ??_7 0x001CD510 corr route-slots:no-agreeing-site; class slot-not-independent,
  storer-sibling (fold line in)
- 0x000303EA ??0FanBoatExitArea: ??_7 0x001CD7C0 corr route-slots:no-agreeing-site; class slot-unnamed, storer-sibling
- 0x00033B8D FanBoat cf: ??0FanBoat 0x00032F86 corr route-func:callee-bytes-differ; near no-xref
- 0x00043A1F ??0Switch_GeneratorMain: ??_7 0x001D0F68 corr route-slots:slot-bytes-differ; class slot-not-independent,
  storer-sibling
- 0x00043F41 ??0HouseOMirrorsRegionMain: ??_7 0x001D1158 corr route-slots:slot-bytes-differ; class slot-unnamed,
  route-vptr:slot-count-differs (fold line in)
- 0x00047B78 ??0BumperCarExitArea: ??_7 0x001D1F20 corr route-slots:no-agreeing-site; class slot-unnamed, storer-sibling
- 0x00048C09 BumperSwitchMain cf: ctor 0x00047D19 corr route-func:callee-bytes-differ
- 0x00049BD5 ??0OnBotRegionMain: freed expected (??_7 corr-verified + fold line)
- 0x000501E3 ShrimpBoatMain cf: ctor 0x000500A7 corr route-func:callee-bytes-differ
- 0x0005E363 VinceCannon cf: ctor 0x0005E2E4 corr route-func:callee-bytes-differ; near no-xref
- 0x00069E08 Net cf: ??0Net 0x00069DE8 corr route-func:callee-bytes-differ; near no-xref
- 0x000743F5 Money / 0x00074425 Popcorn / 0x0007447F MasqueradeMask cf: ??_7 0x001DCC58 / 0x001DCCA8 / 0x001DCE00 corr
  route-slots:slot-bytes-differ, class slot-unnamed/no-own-store; ??0CarriedObject 0x0010EFA5 corr callee-bytes-differ
- 0x00088B66 DinoBossMain cf: 0x00087C32 corr route-func:callee-bytes-differ; near no-xref
- 0x0008FEFB PathHidden cf: 0x0008FDEE corr route-func:callee-bytes-differ; near no-xref
- 0x0009C097 Switch_bathroomMain cf: 0x0009BEA5 corr route-func:callee-bytes-differ; near no-xref
- 0x0009CE79 DynamiteMain cf: 0x0009CCAD corr route-func:callee-bytes-differ; near no-xref
- 0x0009CF0B VinceCrossBow cf: 0x0009CEA3 corr route-func:callee-bytes-differ; near no-xref
- 0x000A052A ??0DoorRockBlockHintRegionMain: ??_7 0x001E7F38 corr route-slots:no-agreeing-site; class
  slot-not-independent, storer-sibling
- 0x000A179C ??0BasketCaseTryAgainMenu: freed expected (??_7 corr-verified + fold line)
- 0x000A26B8 ??0VinceLaundryCar: bss 0x00236998 corr (--bss) route-bundle:callers-below-2; class
  route-single:proto-callers-3+
- 0x000A83B8 ??0LeavingRoachfortCutscene: ??_7 0x001EA008 corr route-slots:slot-bytes-differ, class slot-unnamed,
  storer-sibling; ?Init 0x000A82C5 corr route-near:no-agreeing-site
- 0x000AA499 ??0JaniceDefeatCutscene: ??_7 0x001EA830 corr route-slots:slot-bytes-differ, class slot-name-differs,
  storer-sibling; ?Init 0x000A9A43 corr route-near:no-agreeing-site
- 0x000EC988 _Uninitialized_fill_n<ProgressHint>: 0x000EC901 corr route-near:no-agreeing-site
- 0x000F2C1B Vince cf: 0x000FC462; 0x000F2C3D VinceMain cf: 0x000FCBC3; 0x000F2F2B DustMote cf: 0x0012C49A: corr
  route-func:callee-bytes-differ; near no-xref
- 0x000F594A VinceCelebrate cf: 0x000F57E2; 0x000F5974 VinceFallOfDoom cf: 0x000F58CA: corr callee-bytes-differ; near no-xref
- 0x001331C5 RoachBombMain cf: 0x00132CFB corr route-func:callee-bytes-differ; near no-xref
- 0x00136386 ??0VinceWalkOut: ?PutOutFire@Vince 0x000F69A7 corr route-func:callee-bytes-differ
- 0x0013D3E8 VinceCredits cf: 0x0013CF48 corr route-func:callee-bytes-differ
- 0x0013E10E ??1AttractMode: ??_7 0x001FB1D8 corr route-slots:no-agreeing-site; class slot-unnamed, storer-sibling
- Dropped: `--ambiguous caller-xref` dry proposes only 0x000C1C27 x2 (DISABLED, C0372).

## 6 (f) T12.md:51 items
- 0x000D8C2D ?SetVolume@SoundStreamer: pinned 0x00179AD0 func 0x5 _IDirectSoundStream_SetVolume@8
  `proto-pdb-public+site-corr+callee-bytes disasm-verified` (6.4 T14.c2 import-name class; pin_rows func route pass).
  Near route tried first: route-near:no-agreeing-site. Not a hand pin (pin_hand.txt untouched).
- T5's 4 cut-name rows 0x0007823D, 0x0003DA72, 0x000857EE, 0x001348F8: after the re-cut (cut names the VA by
  another fold alias; pins already present; a pin does not rename the cut).
- 0x0007548C: 3 .rdata bytes not located (relink digest): after the re-cut / source; its slot-0 fold alias
  ??_GMuseumUpperDeckRegionMain 0x000223AC already pinned.
- 0x0010489C HUDUI overlap (??0LevelStats 0x000E9769 in HUDUI): source ownership edit then re-cut; no pin route.
- 0x0006E8D0: after the re-cut (LAB_0006e8ed +0x1D not an objdiff boundary).
- FlourSack pin_emit removal (FlourSack.cpp pin_emit_FlourSackMain_vtable/_dtor, matched_set emitter row): source +
  matched_set edit, no pin route; out of this task (no src edits).

## 7 Route 344 (T2.c4, 0e77ae282)
- Pre: `git diff --cached` empty; `recut_proof.py rebind` rc 0 `already bound` (C0131).
- `units_seed --route --class near-identical --unit 344` dry: RELEASE 0x00091448-0x0009248D near-pin/pin; start
  slot-owned 0x00091448 by ??_7DollGivesMissionCutscene 0x001E44B0 slot 25, 0x00091456 by ??_7DollThanksVinceCutscene
  0x001E4528 slot 25 (pin_pass_9.2.2.md §7.1). `--apply --unit 344` only: text_start 0x00091464 -> 0x00091448
  (1 unit block). #292/#460/#340 not applied. `--check` ok.
- Dry, recorded, not applied: #301 VinceMeetsKosmoCutscene (class near-edge) RELEASE 0x000760BA-0x000775B1, unchanged
  (units.toml already); its stray proc 0x00091448 now slot-owned by #344. #336 BusyButler (class near-identical and
  near-edge): RELEASE 0x0009027C-0x00091448 pin/neighbour-fixed (end = 344's new start), delink false -> would be true;
  out of scope.

## 8 Re-cut t93p (T2.c4, c7d686121; rebind e3cfba6be)
- `pa_guard -- recut.py --tag t93p --review T2` (no --adds: no object added; recut.py --help), 2m 51s: every step rc 0,
  `recut_proof: a pair is not clean`, kept for review T2 (rc 1). delink_cut.sha256 42d5296c0232 -> c56d66921ce7;
  units_text.txt (1 range), verifier.sha256 (37 files). Pre copy .run/9.3/recut/t93p/pre (kept for the review).
- delink pair rc 1: identical 247, name-only 7, OTHER 1 (CaptainsRoomCutscenes: bytes, relocs, defsyms). `cut/.text`
  rc 1: identical 505, name-only 7, OTHER 1 (gap@00091347), gone 1 / new 1 (CaptainsRoomCutscenes.obj_00091464 ->
  _00091448). `.rdata`, `DSOUND` rc 0 name-only 1 each; other 7 cut pairs identical.
- OTHER classified (C0478 gap compare, scratch objcmp over coff_info.parse; C0008 renames):
  - gap@00091347 vs pre/ gap truncated at 0x00091448 (0x101 B): bytes differing 0; relocs 10 vs 10, 0 differences;
    defsyms 12 vs 12, 0 differences (pre has 2 more beyond: LAB_00091448, LAB_00091456, now in 344). Verdict: truncated gap.
  - CaptainsRoomCutscenes (delink and cut) vs pre/ shifted +0x1C: bytes differing 0 of 0x1029; relocs 190/187 vs same,
    5 renamed targets, each a T2.c2/c3 pin (in symbols_pin.txt, not in symbols_pin.pre.txt, VA = old label suffix):
    0x001E44B0 ??_7DollGivesMissionCutscene, 0x001E4528 ??_7DollThanksVinceCutscene, 0x001E45A0 (2 sites) and
    0x001E45C8 ??_C literals; defsyms 72 vs 72, 0 differences; new prefix 0x1C B = LAB_00091448, LAB_00091456 (static),
    no relocations in the prefix (pre gap had none there either). Verdict: unit grown at start by the 2 slot-owned procs.
  - gone/new: the 344 cut object renamed by its new start VA. Verdict: re-route.
  - name-only 7 (reloc target / defsym renames to new pins, bytes 0 differing): BasketCase, ScareHouse, ThrottleUp, Vince
    (FUN_000f7625 -> ?DoCommonDeathStuff@Vince), FrontPorchCutscenes (4: ??_7VinceArrivalFrontPorchCutscene, 3 ??_C),
    SoundStreamer (_IDirectSoundStream_SetVolume@8), Settings (FUN_00111e0a -> vector<Param>::insert).
- Not checked by the gate (D151 note): that the 2 procs 0x00091448/0x00091456 belong to 344 rests on slot ownership
  (§7.1 of pin_pass_9.2.2.md); if wrong, #301 owns 0x00091448 and the 344 start is 14 B early.
- Follow-up: cut committed under T2.c4 (c7d686121), gate rc 0 `4253 passed, 0 failed of 4253`, PASS relink;
  `recut_proof.py rebind` rc 0 (cut_commit c7d686121, pairs 11), committed e3cfba6be.

## 9 check-cut (T2.c4, 24a9458e8)
- `candidates.py --write`: EXPECT bumped (`was` kept): excluded no unit 73 -> 71, no symbol 50 -> 52 (the 2 procs now
  in 344, unnamed), amb no pin 355 -> 354, amb pin not accepted 99 -> 100, named not accepted 317 -> 319; pools
  unchanged (3072, near 582, amb 1780, named 107). `pool_buckets.py` rc 0: unmatched 412 in 19 buckets (ready 3, new:
  DollGivesMissionCutscene::creationFunc and 2 more, from reloc-data 71 -> 68). Bare `name_sites.py` rc 0.
- `--check-cut` before: accepted 5, FAIL 12 = the 12 t922pending keys STALE (targets pinned by T2.c2/c3); no new FAIL.
  Keys dropped (C0305; comment at tools/name_sites.py ACCEPTED_SITES); after: rc 0 `accepted 5, FAIL 0`.
- `candidates.py --check` rc 0 `check: doc up to date`.

## 10 Freed rows and measured share (T2.c5; D8, C0039, C0430; src and matched_set unchanged, no match claim)
Set (28 rows): (i) candidate rows whose fails changed across the cut; (ii) pool_buckets identical `ready` 839, 840,
1871; (iii) the named leads. Family = named_lane_9.1 `kind_of`.
- (i) method: `pilot_9.1_select.py` at 4f7ebdd8d does not run (derived/candidates/candidates.jsonl untracked, the pre-cut
  delink inputs replaced by the re-cut); used `git diff 4f7ebdd8d HEAD -- docs/matching/next_candidates.md` (the
  committed `candidates.py --write` rendering of the same rows): 12 rows changed, 0x00092364 0x000923C4 0x000923EB
  0x00092415 0x0009442E 0x00094451 0x0009457B 0x00094687 0x000A3179 0x000AADCA 0x000F82DF 0x00111E6B. HEAD's
  `LIM=999 pilot_9.1_select.py` rc 0 lists the ambiguous/named-lane ones (identical/near-lane rows are outside it).
- pin-clear: candidates' reloc check passes on HEAD (every site's target `self`/`constant`/symbols.txt/disasm-verified/
  corr-verified/near-corr callee; site-corr refused, D102). For a drafted row precheck layer 7 (pin_rows + I10 on the
  built object) decides; an undrafted row has no I10 run.
- precheck: each drafted row alone (C0430), `#ifdef NON_MATCHING`/`#endif` removed in the working tree, SYMS = its one
  symbol, `PY tools/precheck.py SYMS <tag>` (no FILE: working src, C0039), then re-guarded; `git diff --stat src` empty.

Verdicts
- pass all 7 layers (rc 0, pin_rows 0 failures): 0x00049BD5 ??0OnBotRegionMain (XMain ctor; vptr pin now accepted, was
  the i10 site-corr hold), 0x000A179C ??0BasketCaseTryAgainMenu (other ctor; same), 0x000D8C2D
  ?SetVolume@SoundStreamer (game method, named lane; the XDK callee pin need is met).
- pin-clear, precheck fails: 0x0006E8D0 ??$_Uninitialized_copy<FFlyCtrlData::Key> (template copy): rc 1, matched_set
  `defined: fail`, relink `is not a COMDAT .text section of 0x1D bytes`, provenance locals `no obj proc`, pin_rows
  `i10-no-symbol ... not defined in fflycontroller.obj`: the draft's explicit instantiation emits no such symbol.
- pin-clear, not drafted (16): game method 0x000923C4 0x00094451 0x0009457B (identical lane, pool_buckets `ready`);
  other ctor 0x00092415 0x00094687 (RegisterMe, literal) 0x00130426 0x00060A56; XMain ctor 0x0008F7B7 0x0009EC00
  0x0006C614 0x000E3DB9 0x000E43A7 (T10's ctors: no definition in src, so C0012's UIBag/UIHeart relink wall untested);
  ??_G/??_E 0x0007823D 0x0003DA72 0x000857EE 0x001348F8 (src notes name cut-name/fold-name walls, not pins).
- held (8), blocker = reloc target:
  - other ctor 0x00092364 (??_7DollGivesMissionCutscene 0x001E44B0 site-corr), 0x0009442E
    (??_7VinceArrivalFrontPorchCutscene 0x001E4E10 site-corr).
  - game method 0x000923EB (0x00092391 unresolved), 0x000774D6 (0x00077455 unresolved), 0x000AADCA (0x0003F9C7
    unresolved; ?DoCommonDeathStuff@Vince 0x000F7625, ?SetHealth@Critter 0x00018110 site-corr), 0x000A3179 (0x0003F9C7,
    0x001E8890 unresolved; ?_tryagainmenu@VinceLaundryCar 0x00236998, SetHealth, DoCommonDeathStuff site-corr),
    0x000F82DF (SetHealth, DoCommonDeathStuff site-corr).
  - template copy 0x00111E6B (?insert@?$vector@VParam 0x00111E0A site-corr).

Share by family (pass pin_rows+precheck / pin-clear undrafted / pin-clear precheck fail / held)
- XMain ctor 1 / 5 / 0 / 0; other ctor 1 / 4 / 0 / 2; game method 1 / 3 / 0 / 5; ??_G/??_E 0 / 4 / 0 / 0;
  template copy 0 / 0 / 1 / 1. Total 3 / 16 / 1 / 8 of 28.

## 11 Checks and corrections (T2.1)
Read-only checks (T2.1.c2; scratch scripts, run.sh logs `t21c2_ac`, `t21c2_b`; rc 0 each).
- A: relocations to `??_7DollThanksVinceCutscene@@6B@` (0x001E4528) in 344's cut object `_00091448.obj`: 1, at retail
  0x000923A3 (obj+0xF5B, DIR32) inside FUN_00092391 (ctor 0x00092391); none in ??0DollGivesMissionCutscene 0x00092364.
  Same 1 in the delink object. ?creationFunc@DollThanksVinceCutscene 0x000923EB holds a rel32 call at 0x0009240C to
  0x00092391 (cut: resolved in-object, no relocation; delink: relocation to FUN_00092391).
- B: Route decide #344 in memory (pattern units_seed_controls.py:175-202; units_seed.py working tree with T2.1.c1's
  uncommitted edit, HEAD 7a0703b10): both pins 0x00091448; without 0x001E4528 0x00091464; without 0x001E44B0
  0x00091456; without both 0x00091464. So the 0x001E4528 line alone carries the 28-byte move (without it, 0x00091448's
  owner 0x001E44B0 is not contiguous to the unit); 0x001E44B0 carries only 0x00091448..0x00091455.
- C: the extra symbol per object is the `.text` section symbol. T2.c6 counted every symbol with section > 0 (344 pre 73 =
  72 + `.text`, new 75 = 72 + `.text` + LAB_00091448 + LAB_00091456; gap pre 15 = 12 + `.text` + the 2 LAB_, new 13 =
  12 + `.text`); T2.c4's objcmp counted `.text`-section symbols not starting with `.`, inside the compared window (72
  vs 72; 12 vs 12, the 2 LAB_ outside the window). Both counts hold; no difference in the objects.
Corrections
- (i) §5 lists 39 rows (34 bullets; Money/Popcorn/MasqueradeMask, Vince/VinceMain/DustMote, VinceCelebrate/
  VinceFallOfDoom carry 3, 3, 2), 2 freed (0x00049BD5, 0x000A179C), so 37 held; T2 said 37 listed, 35 held.
- (ii) The proof waiver's remainder for unit 344 is not "none": the two procs 0x00091448 and 0x00091456 are unnamed in
  the cut (LAB_00091448, LAB_00091456) and their rel32 calls to 0x00108628 (at 0x0009144E, 0x0009145C) carry no
  relocation; the prefix holds 0 relocations (§8; checked t21c2_prefix.log).
- (iii) Provisional until their tables' site-corr status is promoted: the fold-alias lines ??_GTheBogWallowRegionMain
  (??_7 0x001CD510) and ??_GHouseOMirrorsRegionMain (??_7 0x001D1158), 0x000244CE (§5). symbols_pin.txt carries a
  `# provisional (9.3 T2.1)` comment above each; pin_rows (--build of src) 9220/9220 pass and `units_seed --check` ok
  before and after; the VA's last line is unchanged (??_GMainstreetRegionMain, C0008).

## 12 Tightened slot-owner guard (T2.1.c1, 2dbd9c5c7)
- Rule: `Route.slot_owners()` gives an owner for (proto slot proc, retail target) only when (a) the retail target is
  masked-equal to the proto proc over its proto_map length (no row or length: no owner) and (b) the unit is in
  cls_units and its obj is named in the proc's `modules` list. Call sites unchanged (all read slot_owners()).
- Controls (`t21c1_ctl`, rc 0): `controls: 18 failed as expected of 18`. New: slot-owner-bytes (real: #340's
  0x00095DE8 gets 0 owners), slot-owner-module (planted #343 never an owner), slot-owner-end (planted end: positive
  extends to 0x00091464, its twin with the obj off the module list stays), slot-owner-other-range (planted #336 range
  over 0x00091448-0x00091464: #344 start stays 0x00091464). slot-owner-positive and -noncontig unchanged, green.
- Teeth (clause switched off in an in-memory copy, each rc 1): bytes off -> slot-owner-bytes and -end DID NOT FAIL;
  module off -> slot-owner-module and -end DID NOT FAIL; other-range off -> slot-owner-other-range DID NOT FAIL
  (`t21c1_teeth_bytes`, `_module`, `_other-range`).
- Unit 344 dry (`t21c1_r344`): RELEASE 0x00091448-0x0009248D near-pin/pin (units.toml already), both `start
  slot-owned` notes. Unchanged. `--check` ok; `git diff --stat config/` empty.
- Regression, dry `--route` over 8 classes, HEAD vs tightened (`t21c1_regdiff`): 1 difference, BoltroidBattle#340
  RELEASE end 0x00095E9D -> 0x00095DE8 (its `end slot-owned` note gone). Every other range, count and note identical.
- Claims, per moved proc, (a) byte match / (b) module list (`t21c1_diag`); nothing applied:
  - #344 0x00091448 (proto 0x004620C1) yes / yes; 0x00091456 (proto 0x00483D06) yes / yes.
  - #292 FFlyController 0x0006DE98 (proto 0x0045A1D8, 29 B) yes / yes: the start move stands as a claim.
  - #460 Whammy 0x001338E4 (proto 0x0051DB26, 15 B) yes / yes: stands; still slot-owned, so the controls
    o11-own-anchor and explained-va-exact keep running with the guard off (`_no_slots`): accepted (developer,
    2026-12-19).
  - #340 BoltroidBattle 0x00095DE8-0x00095E9D (one proc, proto 0x0048086C, 0xB5 B) no / yes: the claim fails, the
    guard no longer moves the end. Not a carry item any more.
  - #336 BusyButler release 0x0009027C-0x00091448 (neighbour-fixed on 344's start): not a slot claim; unchanged.

## 13 Pin 0x000D9104 ?Play@SoundStreamer@@QAEXXZ retried (T17; DISABLED symbols_pin.txt:6797, D115/R518)
Every route since 5.5, read-only at HEAD ba5856b90; no pin written. Proto 0x004C46F3 (1 public), procLen 0x8F; retail 0xA3.
- callee-bytes (site-corr/unit-bracket/literal +callee-bytes): pin_rows `State.callee` -> `callee-bytes-differ` at
  0x8F and 0xA3 (scratch .run/9.3/t17/callee_check.py). Retail body 20 B longer: no byte route.
- anchor-window + caller-xref (near, D115/D155): `name_sites.py --near` row `sim 81.82, reason no-xref, agree 0,
  conflicts 0`: window and similarity pass, no caller in the xref index (it holds only callers masked-equal to proto).
- retail-xref: residue.jsonl, 7 sites in 6 retail rows reach 0x000D9104, each `proto-mismatch, no xref` (Stop
  0x000D91A7, Set 0x000D9519, SoundStreamer::Update 0x000D95CC, SoundManager::Update 0x000B9A1E, BeginPlayback
  0x0010892C, MusicManager::Resume 0x00112A0B x2).
- `--ambiguous D115`, `--ambiguous caller-xref`: 0x000D9104 absent from both pools (not in the class).
- same_code: not an unmatched candidates row (no index entry).
- call_align (evidence only, no admitting route): Stop r5 +0x66 -> p5 0x004C46F3, 8/8 calls, agree 7, disagree 0; Set
  r9 +0x9A -> p9, 10/10, agree 9; MusicManager::Resume 2 target calls -> 2 proto-target calls, 4/4, agree 2;
  BeginPlayback a tail-jmp (no call). `target aligns: yes` 3 of 3 callers with calls. The callers are near-corr, not
  disasm-verified (cf. §4 of pin_pass_9.2.2.md), and this is the evidence form R518 withdrew.
- Verdict: no route proves it. D115 names this VA blocked; only a new ruling admits a hand line on the call_align
  evidence above. Stop and Set stay walled (config/pool_notes.toml, T17 note).
