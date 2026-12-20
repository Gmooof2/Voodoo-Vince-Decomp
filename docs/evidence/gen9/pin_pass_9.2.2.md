# 9.2.2 T8.c2 pin pass: slot-names class, provisional re-check, held near lines, StartFallOfDoom, units 344/346

HEAD at start dad4c3163. No re-cut in this pass (T8.c3 does it). Counts quoted from tool output; PY = the project Python.
Commits: 2e8de659a (a), 1143addfe (d), e589c95dd (b), eeb7f1db5 (c); (e) and this doc in the T8.c2 (e) commit.

## 1. (a) Slot-names class in `name_sites.py --promote-class`

Change: a `??_7` site-corr row is retagged `proto-pdb-public+site-corr+slot-names corr-verified` first (pin_rows
route slotnames, `slot_names` :841-860, gate :1410-1418); a fail goes on to class V as before; the passing set is
replanted alone (strict). New control `--control slotnames-planted` (tools/name_sites_controls.py): a passing
slot-names table whose slot's only accepted name is one pin row; that row retagged site-corr in a copy; the table must
be refused.

Commands: `PY tools/name_sites.py --promote-class` (dry), `--control slotnames-planted`, `--promote-class --apply --task T8`.

- Dry: 341 candidates; pass 11, fail 330; classes slotnames pass 11 fail 0, vptr pass 0 fail 290, single pass 0 fail 40.
- Slot-names: qualify 11, not 290. Not, by reason: `route-slotnames:slot-unnamed` 140, `slot-not-independent` 103,
  `slot-site-corr` 26, `slot-name-differs` 19, `slot-count-differs` 2.
- Class V after slot-names (the 290): `route-vptr:storer-sibling` 252, `no-own-store` 26, `slot-count-differs` 12.
  Class S (40): `route-single:proto-callers-2` 20, `not-bss` 10, `proto-callers-3` 6, `proto-callers-3+` 3, `retail-other-ref` 1.
- Control: 84 passing slot-names tables (301 site-corr ??_7 retagged); planted slot 0x00017E42
  `?TestActivate@SwampScript@@UBE_NXZ` under table 0x001F85C8 `??_7VinceExitTrolley@@6B@` -> `route-slotnames:slot-site-corr`; PASS (rc 0).
- Applied: 11 lines retagged: 0x001D2448 OnBotRegionMain, 0x001D4548 VinceListeningToKosmoLOR, 0x001D8AB4
  GatekeeperTryAgainMenu, 0x001DAF18 DoorExitMain, 0x001E3C00 CaptainsRoomRegionMain, 0x001E7550 RocketLabRegionMain,
  0x001E8330 VinceListeningToKosmoMT, 0x001E84F4 BasketCaseTryAgainMenu, 0x001ECCA8 UIBagIconMain, 0x001ECEB8
  UIHeartIconMain, 0x001F85C8 VinceExitTrolley (each `??_7<Class>@@6B@`).
- Re-dry after apply (rounds 2 and 3, after (d) and (b)): 330 candidates, pass 0; no new pass, loop stopped.

## 2. (d) The 140 provisional rows (pin_pass_9.1.md §3: 160 target pins, 216 row-target pairs)

Commands: `--promote-corr` and `--promote-corr --bss` (dry), `--near` (dry), `--promote-class` (dry), then
`--promote-corr --apply --task T8`; re-dry of all three after; scratch tally over §3's target list against today's pin
file, corr.jsonl, near.jsonl and an in-memory class replant.

- `--promote-corr`: 538 candidates, pass 1 (func 0x00111E6B
  `?push_back@?$vector@VParam@@V?$allocator@VParam@@@std@@@std@@QAEXABVParam@@@Z`), applied (+site-corr+callee-bytes
  disasm-verified, size 0x40). It is not one of the 160 targets. `--bss`: 568 candidates, the same 1 pass.
- Round 2 `--promote-corr --bss`: 567 candidates, pass 0. `--near`: 1260 rows, admitted 274 (new 0, upgrade 0); pins 0.
- Of the 160 targets: promoted 0; held 160. Held by blocker (target VAs):
- `--promote-corr` route-func:callee-bytes-differ (68): 0x00018110, 0x000221EA, 0x00022C0F, 0x00027B29, 0x00032F86, 0x000419F4, 0x00046622, 0x00047D19, 0x000480A8, 0x0004A82A, 0x0004B218, 0x0004DDAF, 0x000500A7, 0x00057A33, 0x00057A4F, 0x00057A6B, 0x0005B859, 0x0005E2E4, 0x00060EF7, 0x00067FE7, 0x00069DE8, 0x0007919E, 0x0007B1CB, 0x0007CD20, 0x00084131, 0x00086122, 0x00087C32, 0x0008FDEE, 0x0009BEA5, 0x0009CCAD, 0x0009CEA3, 0x000B8EBE, 0x000B960E, 0x000BABE2, 0x000E6C83, 0x000EDA8A, 0x000F213A, 0x000F21D6, 0x000F52C3, 0x000F52E2, 0x000F57E2, 0x000F58CA, 0x000F69A7, 0x000F6BBC, 0x000F76E6, 0x000FA27A, 0x000FB0D6, 0x000FB412, 0x000FB4E0, 0x000FBB5F, 0x000FC462, 0x000FCBC3, 0x000FFD8C, 0x00107C33, 0x0010EFA5, 0x00118EFE, 0x0011D25E, 0x001222E5, 0x00122751, 0x00122821, 0x00128D9D, 0x0012C49A, 0x0012EC47, 0x00132CFB, 0x00136A80, 0x00136BC5, 0x001373B4, 0x0014FFE3
- vtable: slot-bytes-differ; slotnames slot-site-corr; vptr no-own-store (15): 0x001CCE78, 0x001D0010, 0x001D38E8, 0x001D3930, 0x001D3978, 0x001D39C0, 0x001D6178, 0x001D61C0, 0x001D6208, 0x001D62E0, 0x001D6328, 0x001D6370, 0x001D63B8, 0x001E0960, 0x001E09A8
- vtable: slot-bytes-differ; slotnames slot-unnamed; vptr no-own-store (11): 0x001CF808, 0x001D75E0, 0x001DCC58, 0x001DCCA8, 0x001DCE00, 0x001DF1A8, 0x001DFCE0, 0x001E06F8, 0x001E12F8, 0x001E6E38, 0x001EECB0
- vtable: slot-bytes-differ; slotnames slot-site-corr; vptr slot-count-differs (2): 0x001D6250, 0x001D6400
- vtable: slot-bytes-differ; slotnames slot-unnamed; vptr slot-count-differs (2): 0x001E08D0, 0x001E2610
- vtable: slot-count-differs on all three routes (2): 0x001D6080, 0x001EB4D0
- vtable: slot-bytes-differ; slotnames slot-name-differs; vptr slot-count-differs (1): 0x001EB4A8
- near-corr pin, no route raises it (`--near` already) (12): 0x0003772F, 0x000C88CB, 0x000E0D84, 0x000E30ED, 0x000ED9D1, 0x000EF1B7, 0x000EF31C, 0x000F0EA9, 0x000F151C, 0x000F5020, 0x000F52B7, 0x00115E52
- near-corr pin, no route raises it (not a `--near` row) (4): 0x00075945, 0x000D2C3A, 0x000D95CC, 0x00111EAB
- no pin row, no route examines it (10): 0x002069B4, 0x00206C24, 0x00236418, 0x002386AC, 0x002386B0, 0x00238738, 0x0023873C, 0x00238740, 0x002388B8, 0x002388BC
- data: bundle callers-below-2; single proto-callers-2 (7): 0x0022573C, 0x00225740, 0x002363E0, 0x0023668C, 0x00236A1C, 0x002388B0, 0x00238C30
- data: bundle callers-below-2; single proto-callers-3 (6): 0x00236408, 0x002364F8, 0x00236504, 0x00236A2C, 0x002388B4, 0x002399A0
- data: bundle callers-below-2; single proto-callers-3+ (3): 0x002363F8, 0x00236684, 0x00236998
- data: bundle callers-below-2; single not-bss (3): 0x00206600, 0x002069C0, 0x0021EF88
- data: bundle callers-below-2; single retail-other-ref (1): 0x002386A8
- `--promote-corr` route-func:no-proc-length (6): 0x00141C60, 0x001422E0, 0x00142C70, 0x00142DC4, 0x00143540, 0x00143880
- `??_C@` literal site-corr, no named route examines it (9.1: --promote-data literal-differs) (4): 0x001D03A8, 0x001D4258, 0x001D42C8, 0x001F02BC
- `--promote-corr` route-near:no-agreeing-site (2): 0x0005DBE0, 0x000EECFA (C0515 shape: a hand line is the route left; not in this brief)
- `--promote-corr` route-func:callee-short (1): 0x0011C7BC

## 3. (b) The 8 held near lines (phase-9.1 T4.md:16)

Commands: `--near` dry (pin_rows refuses all 8 `route-near:no-agreeing-site`; also 0x000DAA98, not in the 8);
scratch near_check per line with its agreeing caller (name_sites.near_ctx).

- Route: none passes (`--promote-corr` cannot see them: no pin row; `--near` refused by pin_rows, C0515).
- Retail disasm evidence (D78): for each, near_check passes (window, similarity, 1 agreeing caller site, 0 conflicts);
  the caller is a disasm-verified pin row masked-equal to its proto public, whose rel32 call at the same offset reaches
  the proto function (1 public, this name) and the retail VA; size = proto proc length = Ghidra size.
- In: 8, as C0515 hand lines (`proto-pdb-public+retail-disasm disasm-verified`, config/pin_hand.txt rows,
  compiler_pin.md ### Hand pins (9.2.2 T8) :938-945): 0x00041790 ??0ScareHouseMonsterMain (0xAD), 0x00062C09
  ?Init@GatekeeperJamWelcomeCutscene (0x21B), 0x00075DDF ??0TrainingFrogMain (0xDD), 0x00091464
  ?Init@DollGivesMissionCutscene (0x148), 0x00093E4A ??0ChicoryMain (0x234), 0x000943CC
  ?Init@VinceArrivalFrontPorchCutscene (0x62), 0x00130F4B ??0MysteryBoxMain (0x73), 0x00131537 ??0CharmPageMain (0x6B).
  Held: 0.
- After: `--near` admitted 282 (already 282; was 274). `--promote-class` re-dry: pass 0 (the ctors' tables stay
  `storer-sibling` / other class V reasons; C0515's ctor-then-table unlock did not fire here).

## 4. (c) 0x000F82DF ?StartFallOfDoom@Vince

- Route: `--near` no-xref (sim 98.82; the callers' bodies are not masked-equal to proto, so the caller-xref index
  holds none). No pin row for `--promote-corr`.
- Hand evidence (caller correspondence, scratch decode with iced over both bodies): in ?FrameTick@VinceSpring@@UAEXXZ
  0x0005D0CB (disasm-verified) the call at +0x2A8 is call 16 of 26 in both bodies, the proto caller 0x00449523 calling
  proto 0x004E357F there, 24 other calls agree, 0 disagree, 1 unnamed; in ?SetState@RodeoRatMain@@UAEXH@Z 0x000654AE
  (disasm-verified) +0x27F is call 23 of 63 in both, 62 agree, 0 disagree; ?SetState@VinceMain@@UAEXH@Z 0x000F9513
  (near-corr) not compared (calls 109 retail, 107 proto). Proc length 0xE4 = Ghidra size.
- In: hand line `0x000F82DF func 0xE4 ... proto-pdb-public+retail-disasm disasm-verified`, pin_hand row,
  compiler_pin.md:946. The 3 t91pending ACCEPTED_SITES keys dropped as STALE (name_sites.py, dated comment, was 8
  accepted sites, now 5; C0305). check-cut names the 3 sites only after the T8.c3 re-cut.

## 5. (e) Units 344 and 346

- `units_seed --route --class near-identical --unit 344` (dry): RELEASE CaptainsRoomCutscenes.obj#344
  0x00091464-0x0009248D near-pin/pin; `--unit 346`: RELEASE FrontPorchCutscenes.obj#346 0x000943CC-0x000946C3
  near-pin/pin. Not applied: a release moves the range (C0570); the re-cut applies it.
- The two delink_reason texts (units.toml, unit 344 and 346 blocks) edited by hand: `present pin ... status near-corr`
  -> `status disasm-verified (9.2.2 T8.c2 hand line ...): form (a) met; units_seed --route ... dry: RELEASE ..., not
  applied`; old text kept as `# was:` lines. `units_seed --check`: ok.

## 6. Re-cut t922p (T8.c3)

- Baseline (1e38ca0d4): `candidates.py --write` EXPECT bumped for the T8.c2 pins (stale since t91r3; `was` kept);
  `pool_buckets.py`.
- Route (0786c5b53): `units_seed --route --class near-identical --unit 344|346` dry matched §5; `--apply` both:
  344 CaptainsRoomCutscenes 0x000923C4-0x000923EB -> 0x00091464-0x0009248D, 346 FrontPorchCutscenes
  0x00094451-0x000945DE -> 0x000943CC-0x000946C3, near-pin/pin, delink = true. `units_seed --check`: ok.
- Cut (130c44b3a): `recut.py --adds CaptainsRoomCutscenes FrontPorchCutscenes --tag t922p --review T8`: every step
  rc 0; delink pair rc 0 (identical 247, name-only 4, OTHER 0, relocs-added 2, new 2 = adds); `cut/.text` rc 1
  (identical 499, name-only 11, OTHER 2, gone 4, new 2); `recut_proof: a pair is not clean`, kept for review T8.
  delink_cut.sha256 7db88e15fce2 -> 42d5296c0232; units_text.txt (2 ranges), verifier.sha256.
- OTHER classified (C0478 unit-range, C0569): `gap@00091347` and `gap@000940DC` (bytes, relocs, defsyms) are the
  gaps in front of 344 and 346, which now end at the units' new text_start (0x00091464, 0x000943CC). gone 4 / new 2:
  the two unit objects renamed by their new start VA, and the old tail gaps `gap@000923EB`, `gap@000945DE` absorbed.
- check-cut after `candidates --write` (EXPECT bumped), `pool_buckets`, bare `name_sites`: FAIL 12, STALE 0. All 12
  are new sites: 8 in the 344/346 bodies (targets 0x001E44B0-0x001E4EC8), 3 calls to 0x000F7625 (StartFallOfDoom
  0x000F82DF +0x72, ThrottleUpAirplaneMain::Message 0x000AADCA +0x59, VinceLaundryCar::Message 0x000A3179 +0x1C2),
  push_back<Param> 0x00111E6B +0x36 -> 0x00111E0A. Each target has a proposal in derived/name_sites/pins.txt;
  applying them is a pin edit needing a further re-cut, so 12 `t922pending` ACCEPTED_SITES keys (was 5, now 17).
  check-cut rc 0: `accepted 17, FAIL 0`.
- Proof: `recut_proof.py check` runs only as `check --staged` (the hook's admission); the not-clean verdict is
  recut_proof write's in the cut. `recut_proof.py rebind` rc 0 (gate `4250 passed, 0 failed of 4250`, PASS relink):
  rebind record bound to 130c44b3a, pairs 11 (ddd1747df), as 9.1 T4 (0cb82f1a9). OTHER list: the 2 gaps above.
- Freed tier-0 rows (`LIM=999 pilot_9.1_select.py` pre vs post, rows by family, VA and source tag): none. 73 tier-0
  rows before and after, the same set in every family. Only change: `other ctor` unmatched 65 rows / 3104 B -> 70 /
  3364 B (the cut units' ctors; eligible 60 both).
- The 39 T7.c3 i10-held rows (logs/T7.c3.md "Held, pin_rows i10 site-corr"): 0 pass `precheck.py`. 37 still relocate
  through a `site-corr`-status pin (I10 refuses). 2 had targets promoted to `corr-verified` by §1 (??_7OnBotRegionMain
  0x001D2448, ??_7BasketCaseTryAgainMenu 0x001E84F4). Unguarded in a scratch run (re-guarded, not committed), each
  precheck alone gives pin_rows rc 0 but relink `our ranges overlap`: 0x00049BD5 ??0OnBotRegionMain at 0x00025012
  (SwampScript ??_G/??_E fold), 0x000A179C ??0BasketCaseTryAgainMenu at 0x00025128 (SwampSceneNode ??_G fold); the
  C0039 fold-overlap class of the T7.c3 relink-held rows.
- Verification: `candidates.py --check` rc 0; `name_sites.py --check-cut` rc 0; `gate.py` rc 0, `4250 passed, 0 failed
  of 4250`, PASS relink; `gate.py --self-test` rc 0, `controls: 295 failed as expected of 295`; `verifier_lock.py
  check` pass.

## Verification

- After each part: `PY tools/build.py --src src --out .run/<phase>/build` 251 units, then `pin_rows --build`: 9189 ->
  9189 -> 9197 -> 9198 rows, all pass, fails 0.
- `tools/verifier_lock.py write` after the pin_hand.txt rows (LISTED): 37 files.
- `PY tools/gate.py`: exit 0, `4250 passed, 0 failed of 4250`, PASS relink.
- `PY tools/gate.py --self-test`: `controls: 292 failed as expected of 295`, which is RED. pin-slotnames-unnamed,
  -site-corr and -count fail with `control error StopIteration`: gate_controls._pin_slotnames (:3319-3323) needs a
  `??_7` row still tagged `+site-corr` that passes slot-names; (a) promoted all 11 such rows. Open (question to the expert).

## 7. T8.1 checks (T8.1.c1, read-only; no pin/unit/units.toml/re-cut change)

Scratch scripts (not kept in the repo): item1/item2/item4/item5.py; kept tool `tools/call_align.py` (item 3).

### 7.1 Retail 0x00091448-0x00091464 vs unit 344 start (units.toml:2845 stray route)
- iced decode: 2 complete functions, 0x00091448 and 0x00091456, 14 B each, 4 instructions each ending in ret, 1 rel32
  call each (same callee 0x00108628), 0 decode errors; 0x00091456 is an instruction boundary.
- masked_equal (name_sites.Images, proto_map.mask_proc): 0x00091456 = proto 0x00483D06 (publics
  ?AnimationFinished@DollThanksVinceCutscene / DollyPreludeCutscene / VinceMeetsJimmyCutscene @@UAEXI@Z; modules
  JimmyCutscenes, BoltroidCutscenes, CaptainsRoomCutscenes.obj): yes. 0x00091448 = proto 0x004620C1
  (?AnimationFinished@DollGivesMissionCutscene / VinceMeetsKosmoCutscene; modules VinceMeetsKosmoCutscene,
  CaptainsRoomCutscenes.obj): yes. Cross pairs: no.
- CaptainsRoomCutscenes.obj proto procs (functions.jsonl modules): 17; 14-byte: 2, exactly 0x004620C1 and 0x00483D06
  (both shared COMDAT copies, placed in proto away from the obj's own procs; the obj's lowest own proc is
  ?Init@DollGivesMissionCutscene 0x0047CB2E, retail 0x00091464 = unit 344 text_start).
- Retail .rdata slots: -> 0x00091448: 0x001E44B0 slot 25 (unnamed table; pins.txt proposal
  ??_7DollGivesMissionCutscene, site-corr), 0x001DDCA0 slot 25 (unnamed; 30 slots after ??_7FirstVoodooIconCutscene
  0x001DDC28, the proto layout puts ??_7VinceMeetsKosmoCutscene there). -> 0x00091456: 0x001E4528 slot 25 (unnamed;
  30 slots after 0x001E44B0, the proto layout puts ??_7DollThanksVinceCutscene there), ??_7VinceMeetsJimmyCutscene
  0x001C8DD8 slot 25, ??_7DollyPreludeCutscene 0x001E61F0 slot 25. Proto tables of the five classes: 30 slots,
  AnimationFinished at slot 25 in each.
- Unit 301 (VinceMeetsKosmoCutscene.obj) is 0x000760BA-0x000775B1, far from 0x00091448.
- Conclusion: yes on layout evidence. The 28 bytes are the obj's two 14-byte procs (CaptainsRoomCutscenes classes,
  slot 25 of both its tables), in class order, directly in front of its first own proc. Which obj gave the linker its
  copy cannot be proven from bytes (both are shared COMDATs), so the 301-stray route at units.toml:2845 is the weaker
  reading.

### 7.2 gap@00091347 / gap@000940DC, new cut vs t922p pre cut truncated at 0x00091464 / 0x000943CC
- gap@00091347: new 0x11D B; bytes differing 0 of 0x11D; relocs in range 10 vs 10, only-new 0, only-old 0; defsyms
  in range 15 vs 15, 0 differences (old has 66 more beyond the end: the 344 body).
- gap@000940DC: new 0x2F0 B; bytes differing 0; relocs in range 71 vs 71, 1 difference: +0x1F REL32 target
  `FUN_00093e4a` (old) -> `??0ChicoryMain@@QAE@PAVSwampSceneNode@@@Z` (new; T8 hand line 0x00093E4A); defsyms 18 vs 18,
  0 differences (old 2 beyond: FUN_000943cc, ??0VinceArrivalFrontPorchCutscene).
- Conclusion: each new gap equals its old prefix; the only difference is the rename from the new pin.

### 7.3 tools/call_align.py
- `PY tools/call_align.py --va HEX [--proto HEX] [--target HEX --proto-target HEX]`; reference in `--help`.
  Bad input rc 2 (checked: unknown VA, lone --target). Known-bad control: 0x0005D0CB with --proto-target 0x0046B10E
  -> `target aligns: no`.

### 7.4 call_align runs
- 0x000F9513 ?SetState@VinceMain: calls 109/107, aligned 104, agree 101, disagree 0, unnamed 2, target 1; retail-only 5,
  proto-only 3; call r42 +0x5B9 -> p39 +0x565 0x004E357F: aligns yes.
- 0x0005D0CB ?FrameTick@VinceSpring: 26/26, agree 24, disagree 0, unnamed 1; r15 +0x2A8 -> p15: yes (matches §4).
- 0x000654AE ?SetState@RodeoRatMain: 63/63, agree 62, disagree 0; r22 +0x27F -> p22: yes (matches §4).
- 8 near lines, 1 agreeing caller each (near_ctx by_pd): 0x000419CA->0x00041790, 0x00063B67->0x00062C09,
  0x00075F34->0x00075DDF, 0x00092364->0x00091464, 0x000940DC->0x00093E4A, 0x0009442E->0x000943CC,
  0x00130FBE->0x00130F4B, 0x001315A2->0x00131537: each calls equal count both sides (1 or 2), disagree 0, unnamed 0,
  `target aligns: yes` 8/8.

### 7.5 The 11 retagged ??_7 tables: retail VA order vs proto public order
- Each has 1 proto public in .rdata. Retail order: OnBotRegionMain 0x001D2448, VinceListeningToKosmoLOR 0x001D4548,
  GatekeeperTryAgainMenu 0x001D8AB4, DoorExitMain 0x001DAF18, CaptainsRoomRegionMain 0x001E3C00, RocketLabRegionMain
  0x001E7550, VinceListeningToKosmoMT 0x001E8330, BasketCaseTryAgainMenu 0x001E84F4, UIBagIconMain 0x001ECCA8,
  UIHeartIconMain 0x001ECEB8, VinceExitTrolley 0x001F85C8.
- Proto order: 0x005BB5C8, 0x005BD5D8, 0x005C1A84, 0x005C3EB0, 0x005CC9B0, 0x005D0288, 0x005D1068, 0x005D122C,
  0x005D58A8, 0x005D5AB8, 0x005E0BE0: the same classes in the same order. Identical: yes.
