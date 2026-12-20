# 9.3 T3.c1: hand-written ordinary-form variant trial on 8 codegen-walled rows

Tool: `tools/probe_form.py` (no ledger). Specs: `docs/evidence/gen9/variants_9.3/<VA8>.spec`. Figures only, no disassembly (D46).
Result: 0 of 8 rows reached normdiff 0 with no hidden diff; nothing went to `match_one`; src/ untouched.

## Metric caveat
- `normdiff` (nd) hides lines that differ only in an ebp displacement (`ebp`), a branch target (`target`), imm, disp or reloc;
  probe_form prints those as `hidden N: ... ebp E, target T`. Each row below gives `nd / ebp / target`.
- So nd 0 is not a match: 0x000DF873 base is nd 0 with 32 ebp-only lines (its stack-layout wall), 0x000ED7EA base is
  nd 0 with 1 target line (its block-layout wall). A landing needs nd 0, ebp 0 and target 0; no tag got there.
- `ebp` changing against base is the sign a lever moved a stack slot; those tags carry `T4:`.

## Selection rule
1. config/pool_notes.toml `[NOTES_VA]` rows whose last `cause:` starts with register choice, stack layout, schedule or
   x87 (57 rows); K38 VAs excluded (none of them passed this filter); row still unmatched (candidates.jsonl
   `done` false); guarded draft (`#ifdef NON_MATCHING` under its `// FUNCTION: USA` marker).
2. Base per row: `probe_form` without `--spec`, `--flip 1`. Rows whose own guard sits outside the --at block (probe_form
   refuses) or whose draft needs helper guards (Vector3 operators, constants, `fmod`: build fails under --flip 1)
   re-measured with `--all` (/DNON_MATCHING, every guard on), marked `(--all)`.
3. Pick the 8 lowest base nd, ties by lowest VA.

## Candidates, base nd (flip 1 unless marked)
- 0x000DF873 SwampBSP2node.cpp (stack layout): nd 0 (ebp 32) PICKED
- 0x000ED7EA Critter.cpp (schedule/block layout): nd 0 (target 1) PICKED
- 0x00132414 Roach.cpp (stack layout): nd 1 PICKED
- 0x000BA510 SwampSoundResource.cpp (schedule/block layout): nd 2 PICKED
- 0x000DE552 SwampGeometry.cpp (x87 order): nd 2 PICKED
- 0x000ED493 Critter.cpp (stack layout): nd 2 (--all) PICKED
- 0x000573CD ShootingCam.cpp (schedule/block layout): nd 3 PICKED
- 0x00079EC5 FlourSack.cpp (schedule/block layout): nd 3 PICKED
- 0x000BD9A2 SwampResourceManager.cpp (register choice): nd 4
- 0x000CA08B RegionTrigger.cpp (schedule/block layout): nd 5
- 0x000DDC1E SwampMatrix.cpp (schedule/block layout): nd 5 (--all)
- 0x000AF59D SwampGatorNode.cpp (schedule/block layout): nd 6 (--all)
- 0x000BD419 SwampModelResource.cpp (stack layout): nd 6
- 0x000DF42A SwampBog.cpp (register choice): nd 6
- 0x0004AE71 Kosmo.cpp (stack layout): nd 8 (--all)
- 0x000ED200 Critter.cpp (stack layout): nd 9
- 0x00125854 LoadScreens.cpp (schedule/block layout): nd 9 (--all)
- 0x000DE0F6 SwampGeometry.cpp (schedule/block layout): nd 11
- 0x00136A17 Eyecam.cpp (schedule/block layout): nd 11
- 0x000DE1FC SwampGeometry.cpp (stack layout): nd 13
- 0x000E6A70 HUDUI.cpp (schedule/block layout): nd 13
- 0x00029B3D Hannah.cpp (stack layout): nd 14
- 0x0006E12D FFlyController.cpp (schedule/block layout): nd 14
- 0x000C9AE6 RegionTrigger.cpp (stack layout): nd 14
- 0x000EEACE Critter.cpp (schedule/block layout): nd 14
- 0x0010A0EA CameraManager.cpp (x87 order): nd 15
- 0x000B8EDE SwampSoundResource.cpp (register choice): nd 20
- 0x000D1C32 RumbleResource.cpp (stack layout): nd 20
- 0x0006A615 Lantern.cpp (schedule/block layout): nd 23
- 0x000DF5B7 SwampBSP2node.cpp (x87 order): nd 24
- 0x00137D6F DebugCam.cpp (stack layout): nd 28
- 0x0010EB1A CarriedObject.cpp (stack layout): nd 30
- 0x0002E831 FanBoat.cpp (x87 order): nd 33 (--all)
- 0x00064515 RatRaceRodeo.cpp (schedule/block layout): nd 36
- 0x000DD4A5 SwampMatrix.cpp (x87 order): nd 36
- 0x000DDD76 SwampMatrix.cpp (x87 order): nd 39
- 0x000A0470 MainTunnel.cpp (schedule/block layout): nd 51
- 0x001138D0 Music.cpp (schedule/block layout): nd 54
- 0x00094DD2 BoltroidBattle.cpp (register choice): nd 58
- 0x000408A9 ScareHouse.cpp (schedule/block layout): nd 61
- 0x0009CBA1 TrophyRoom.cpp (schedule/block layout): nd 70
- 0x00034FE2 BeepTDF.cpp (schedule/block layout): nd 74
- 0x000614F6 GatekeeperJam.cpp (schedule/block layout): nd 75
- 0x0007DE6D Cymbals.cpp (schedule/block layout): nd 87
- 0x0007FDA7 GasPumps.cpp (schedule/block layout): nd 93
- 0x000B032F SwampGatorNode.cpp (schedule/block layout): nd 103
- 0x000406CC ScareHouse.cpp (schedule/block layout): nd 110 (--all)
- 0x0008F1E9 CaptainsRoom.cpp (schedule/block layout): nd 114
- 0x000C7BC4 SwampFireFlyNode.cpp (schedule/block layout): nd 115 (--all)
- 0x0013DD41 FrontEndUI.cpp (schedule/block layout): nd 118
- 0x000CD9FE SwampLight.cpp (schedule/block layout): nd 128
- 0x0006E30A FFlyController.cpp (schedule/block layout): nd 144
- 0x0002A7C6 Hannah.cpp (schedule/block layout): nd 164 (--all)
- 0x0003BA7A WheelOfMystery.cpp (schedule/block layout): nd 347 (--all)
- 0x0006D657 FFlyEmitter.cpp (schedule/block layout): nd 415
- 0x000C54D0 SwampWorld.cpp (schedule/block layout): dropped, --flip 1 refused (guard outside block) and --all fails to compile
- 0x0013F331 VoodooShopVince.cpp (schedule/block layout): dropped, no guarded draft

## Per row: tag nd / ebp / target

### 0x000DF873 BSPnode::SphereHitTag (stack layout; slots 0x44-0x67)
- base 0 / 32 / 0
- decl_HL27_pct_first 10 / 31 / 0 (T4:)
- decl_bInside_first 2 / 30 / 0 (T4:)
- stmt_HL34_tag_early 22 / 29 / 0 (T4:)
- stmt_HL34_v_after_pct 342 / 12 / 2 (T4:)
- decl_pctEdge_top 0 / 32 / 0 (inert)
- decl_t_top 0 / 32 / 0 (inert)
- split_D39_tail_block 0 / 32 / 0 (inert)
- loop_C0581 46 / 31 / 24 (T4:)
- best: base (0 / 32); four levers moved slots (ebp 29-31) at an nd cost; none reached ebp 0.

### 0x000ED7EA Critter::CanJorgeCollideWithMe (block layout; one jne target)
- base 0 / 0 / 1
- operand_dust_first 15 / 0 / 9
- operand_v1_or_v2 2 / 0 / 2
- operand_delta_last 46 / 0 / 2
- operand_not_v1_first 2 / 0 / 2
- merge_v2_inline 42 / 0 / 2
- stmt_HL34_v2_first 30 / 0 / 1
- best: base; every operand order and the v2 merge worsen; no slot moves.

### 0x00132414 RoachMain::FrameTick (stack layout; frame 0x24 vs 0x30)
- base 1 / 2 / 0
- decl_v1_first 57 / 0 / 2 (T4:)
- decl_value_locals 55 / 1 / 2 (T4:)
- decl_value_locals_v1_first 57 / 0 / 2 (T4:)
- operand_xz_order 5 / 2 / 0
- split_cond_nested 1 / 2 / 0 (inert)
- best: base; the position-temp declaration levers move slots (ebp 2 -> 0/1) but shrink the body 177 -> 175 B.

### 0x000BA510 SoundManager::PlaySound (block layout; false paths join the dtor test)
- base 2 / 0 / 2
- stmt_early_return 2 / 0 / 2 (inert)
- split_nested_return 2 / 0 / 2 (inert)
- operand_flags_first 9 / 0 / 1
- operand_bAttach_first 4 / 0 / 2
- operand_alt_first 10 / 0 / 1
- operand_flags_ne0 2 / 0 / 2 (inert)
- best: base; early-return and nested forms compile identically.

### 0x000DE552 Frustum::TrimFrustum (x87 order; rotVec.x first product)
- base 2 / 0 / 0
- operand_D34_rotx_first 2 / 0 / 0 (inert)
- operand_D34_rotx_both 2 / 0 / 0 (inert)
- operand_D34_rotx_second 2 / 0 / 0 (inert)
- decl_C0399_v7_first 78 / 7 / 3 (T4:)
- decl_C0399_v7_before_projPt 80 / 0 / 3
- stmt_v3_after_v4 111 / 1 / 2 (T4:)
- loop_C0581 96 / 1 / 3 (T4:)
- best: base; the three commutative product swaps give base's figures (cl likely canonicalises them; bytes not compared).

### 0x000ED493 CritterMain::CollidedWith (stack layout; dir in vel's slot), base under --all
- base 2 / 3 / 0
- stmt_HL34_turnadj_first 4 / 3 / 0
- operand_vel_dot_swap 2 / 3 / 0 (inert)
- split_dir_scalar_group 52 / 1 / 5 (T4:)
- operand_dir_dot_first 55 / 1 / 5 (T4:)
- operand_wandermode_swap 4 / 3 / 0
- best: base; regrouping the dir scale moves the slot (ebp 3 -> 1) but reorders the x87 body.

### 0x000573CD AirplaneCam::GetViewMatrix (schedule; return-copy lea/mov order)
- base 3 / 0 / 0
- decl_row3_first 3 / 0 / 0 (inert)
- decl_matView_last 3 / 0 / 0 (inert)
- decl_q_first 3 / 0 / 0 (inert)
- split_D39_block1_merged 3 / 0 / 0 (inert)
- split_D39_block2_merged 3 / 0 / 0 (inert)
- stmt_HL34_matrix_late 42 / 1 / 0 (T4:)
- best: base; declaration order and block scopes inert (as C0548, H-L34).

### 0x00079EC5 FlourSackMain::Load (schedule; z store vs y fadd)
- base 3 / 0 / 0
- merge_plain_ctor 9 / 3 / 0 (T4:) (the plain `SetLocation(Vector3(...))` form, no stand-ins)
- merge_y_after_z 6 / 0 / 0
- merge_y_before_z 8 / 0 / 0
- split_y_add 3 / 0 / 0 (inert)
- split_D39_no_block 5 / 5 / 0 (T4:)
- case_onscale_first 3 / 0 / 0 (inert)
- best: base.

## Reading
- No ordinary-form lever of the six classes closed any of the 8 rows; best figure = base on every row.
- Inert classes this round: declaration order (573CD, DF873 partly), commutative operand swap of x87 products (DE552),
  early return vs enclosing if (BA510), block-scope removal (573CD, DF873).
- Slot movers (T4:): declaration/statement order of locals with a stack home (DF873, 132414, DE552), dir scale grouping
  (ED493), block scope and the plain ctor form (79EC5). All moved slots at an nd cost.
- C0581 loop guard tried where a counted loop exists (DF873, DE552): both worse.
