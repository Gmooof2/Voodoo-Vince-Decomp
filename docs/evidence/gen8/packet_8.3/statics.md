# `_N` for file-scope statics (C2, C3) and `_D3D__RenderState+<off>` for C6: what each frees, for the 8.3 ruling

8.3 T2.c6. Script: `PY docs/evidence/gen8/packet_8.3/statics.py` (read-only; scratch copies under .run/8.3/t2/c6/,
deleted; nothing written under config/, src/, derived/). Every figure below is its output. Run 4 is the last one; runs 1
and 2 match it on every block run 4 left unchanged (C6 block diffed: equal). Split rule: name_form.py part C
(name_form.md:48-60). Expert correction applied: `$`-names moved to set G.

## 1. Key sets

- name_form's split reproduced: U 47 = C data 9 + C++ data 36 + C cdecl S_LPROC32 2; S 43. Equal to name_form.md.
- `$`-names (`$S<n>`, local-static init guards; emitted name function-local decorated, so `_$S<n>` is wrong):
  U data 0 of 45; S 5 of 43. Moved to G (not plantable): `$S6` 0x00236640 LightBeam.obj, 0x0023844C
  SwampFireFlyNode.obj; `$S24` 0x00238664 SwampLight.obj; `$S11` 0x00238BF8 SwampSky.obj; `$S17` 0x00239BC8
  SignTrolley.obj. After the move: U 47, S 38, G 5.
- One-record test: name_form.pdb_walk reads the DBI module symbol streams only, not the global stream, so a global
  duplicate is never counted. Per U key: 1 record entry at protoTarget for 47 keys (2+ for 0); distinct
  (address, name) 1 for 47; distinct modules 1 for 47.
- U (retail key VA, `_N`, unit):
  - C procs: 0x00038CC6 `_unzlocal_CheckCurrentFileCoherencyHeader` unzip.obj; 0x0003A5F0 `_huft_build` inftrees.obj.
  - C data: 0x001CDE40 `_crc_table` crc32.obj; 0x001CE368 `_cplens`, 0x001CE3E8 `_cplext`, 0x001CE468 `_cpdist`,
    0x001CE4E0 `_cpdext`, 0x00204D50 `_fixed_bl`, 0x00204D54 `_fixed_bd`, 0x00204D58 `_fixed_tl`, 0x00205D58
    `_fixed_td` inftrees.obj.
  - C++ data: 0x001C8324 `_JIMMY_BURP_MIN`, 0x001C8328 `_JIMMY_BURP_MAX`, 0x001C8330 `_JIMMY_CHECKTIME_MAX`
    CrawdadJimmys.obj; 0x001CC70C `_IDLE_MIN_TIME`, 0x001CC710 `_IDLE_MAX_TIME` Hannah.obj; 0x001CE8B4 `_wheelItems`
    WheelOfMystery.obj; 0x001CFFEC `_DOOR_CLOSE_TIME`, 0x001D0008 `_BLOOD_HAZE_TIME` ScareHouse.obj; 0x001D0C38
    `_CS_GENERATOR_TIME` HouseOfMirrors.obj; 0x001D94B0 `_screamTime`, 0x001D94B4 `_ringSpeed` RatRaceRodeo.obj;
    0x001DB084 `_MAX_TIME_DELTA` FFlyEmitter.obj; 0x001E7924 `_WHEELPLATFORM_RAMP_TIME` MainTunnel.obj; 0x001E8988
    `_PROPELLER_SPEED` PropellerRoom.obj; 0x001EAEB8 `_XBINPUT_DEADZONE` SwampInput.obj; 0x001EAFA4
    `_SPHERE_ERROR_FACTOR` SwampCollide.obj; 0x001EBE30 `_INTENSITY_TO_RANGE`, 0x001EBE38
    `_SHADOW_BUFFER_MAX_STATIC_FOV` SwampLight.obj; 0x001ED858 `_TIME_FACTOR` LevelScript.obj; 0x001F3418
    `_LOADING_STRIP_U_RATE`, 0x001F341C `_SAVING_MESSAGE_DISPLAY_TIME` LoadScreens.obj; 0x001F8A4C `_FLYING_ALPHA`
    GoldJuneBug.obj; 0x00204D4C `_readErrorHandler` BeepFile.obj; 0x00205EC8 `_numClockFigureTimes`
    ClockPlatform.obj; 0x0021EEDC `_SAVE_ROOT`, 0x0021EEE0 `_DIARY_FILENAME` Diary.obj; 0x0021EEF0
    `_VOODOOSHOP_LEVEL`, 0x0021EEF4 `_VOODOOSHOP_AREA`, 0x0021EEF8 `_START_LEVEL`, 0x0021EEFC `_START_AREA`
    LevelLoader.obj; 0x0021EF08 `_CLEARANCE_VECTOR` CameraManager.obj; 0x002231B8 `_g_pwzErrZero` LocString.obj;
    0x002364C0 `_s_noteSequence` GatekeeperJam.obj; 0x00238C20 `_searchMe` SwampHottie.obj; 0x00238C4C
    `_VOL_INCREMENT` HUDUI.obj; 0x00239964 `_g_CurrentFont` xbfont.obj.
- S (38; 9 names): `_ZERO_EPSILON` 23 keys (0x001D1C7C BumperCar, 0x001D5F50 ShootingCam, 0x001D764C VinceSpring,
  0x001D94BC RatRaceRodeo, 0x001DAA10 LightBeam, 0x001DB134 FFlyEmitterSurface, 0x001DF680 GasPumps, 0x001EAFA8
  SwampCollide, 0x001EB208 SwampModelResource, 0x001EB310 SwampWorld, 0x001EB464 SwampFireFlyNode, 0x001EBE3C
  SwampLight, 0x001EC01C HeatShimmer, 0x001EC118 FogZone, 0x001EC608 SwampQuat, 0x001EC660 SwampGeometry, 0x001ED924
  Critter, 0x001EE210 Monster, 0x001F228C MondoMole, 0x001F7C30 WaterRegion, 0x001F90B8 Whammy, 0x001FCB9C FFlyForce,
  0x001FCC14 SwampWater); `_EPSILON` 7 (0x001D23D8 Kosmo, 0x001DB07C FFlyEmitter, 0x001EAEBC SwampInput, 0x001EB460
  SwampFireFlyNode, 0x001EB4F8 RegionTrigger, 0x001EC620 SwampMatrix, 0x001F088C Music); `_LETTERBOX_PERCENT` 2
  (0x001EEF8C AnimCam, 0x001EFB30 Locator); one key each: `_SOLVED_DELAY` 0x001D0C40 HouseOfMirrors, `_KOSMO_ALPHA`
  0x001EF984 Cutscene, `_FADE_RATE` 0x001F8A48 GoldJuneBug, `_GATOR_MIN_TEXCOORD` 0x002065D4 SwampModelResource,
  `_WATER_LIGHT` 0x00224FA4, `_WATER_CONSTANTS` 0x00224FB4 SwampWater (all .obj).
- S keyed by (unit, name): unique 38 of 38 keys; 9 of 9 names have every key unique. No unit holds two records of
  one S name.

## 2. U: lever and replant

Lever (naming_levers.lever over N["held"]):
- U 47 keys: carriers 45; alone 28 rows 8,823 B; with co-blockers 47 rows 16,577 B.
- U data 45: alone 25 rows 8,157 B; with co 46 rows 16,297 B. U procs 2: alone 2 rows 407 B; with co 3 rows 666 B.
- S 38 (for reference): alone 34 rows 21,786 B; with co 49 rows 35,684 B.
- Differs from literals.md:133-142 (C2 unique 68: alone 31 rows 9,401 B) by definition: c1's "unique" covers every
  record kind (function-local and C++ procs too); U is file-scope `_N` only. Not reconciled on purpose.

Replant (one scratch copy each of symbols_pin.txt, pin_hand.txt, compiler_pin.md; pin_rows State copy repointed):
- Tags: func `retail-disasm` (7.1 T7 precedent); data `retail-disasm+cl-listing` (TAGS data hand route; the
  `_RANGE_TEST_FACTOR` 0x001F9EC0 precedent). Control: data `retail-disasm` on 0x001C8324 `_JIMMY_BURP_MIN` fails
  `route-label:label-not-va` (the data `retail-disasm` tag is the `_s_<VA>` label route).
- Control: the scratch copies with no line planted move 0 existing rows' fails.
- Round 1: 47 lines planted, admitted 47, refused 0. Rounds to a fail-free copy 1. Existing rows whose fails moved 0.
- Held rows freed (failing to passing, candidates.compute with SYMS_PIN = the copy): 30 rows 9,366 B. Rows 0x00019DB8,
  0x00019F27, 0x0001AF4C, 0x0002A9F6, 0x0003737A, 0x0003906C, 0x00039691, 0x0003A975, 0x0003A9F4, 0x0003AAF7,
  0x0003BA7A, 0x0003FD45, 0x000406CC, 0x00043A68, 0x000663E4, 0x00066C04, 0x0006DB7C, 0x000A0343, 0x000A4B4E,
  0x000ADDDA, 0x000B1D39, 0x000CBF57, 0x000CC61C, 0x000CDEED, 0x000DF1C5, 0x000EC625, 0x000EC6B1, 0x000FFE20,
  0x00101FF5, 0x00125854.
- Against the lever's 28 alone rows: both 28; lever only 0; replant only 2 (0x0001AF4C needs 0x001C8328, 0x001C8330
  and bucket cut-extent; 0x00101FF5 needs 0x0021EEF0, 0x0021EEF4 and note 0x00101FF5: the note and bucket needs
  are not reloc checks).
- Blockers dropped, row still held: 15 rows 5,812 B. Std:: library name 6 (0x00036F20, 0x000DF2B5, 0x001002B6,
  0x001003C3, 0x001075F7; 0x00037441 also provisional); provisional target 1 (0x001076D9); other unresolved
  targets 8 (0x0002A4ED, 0x00062170, 0x000851E4, 0x000E4764, 0x000E4A2E, 0x00108D6F, 0x001316C2, 0x00140B46).
- Rows passing now that are not held rows: 0.

## 3. S: one shared name

- `_LETTERBOX_PERCENT` planted at 0x001EEF8C (AnimCam.obj) and 0x001EFB30 (Locator.obj); proto VAs of the name 5.
  pin_rows round 1: both lines fail `dup-name-two-vas` (:1003, a pin name at two VAs). Round 2 (both dropped):
  admitted 0. So a second pin of one `_N` is refused, and so is the first.
- byte_compare: `unique_va` of the name with 2 VAs gives none; `resolve` of our static `_LETTERBOX_PERCENT` against a
  table that holds both VAs gives none, so the byte layer masks it. With one VA only it resolves (0x001EEF8C).
- S names with 2+ retail key VAs: 3 names, 32 keys; with one retail key VA: 6 names. The one-VA names (`_SOLVED_DELAY`,
  `_KOSMO_ALPHA`, `_FADE_RATE`, `_GATOR_MIN_TEXCOORD`, `_WATER_LIGHT`, `_WATER_CONSTANTS`): their other proto VAs
  are not S keys; not planted here.

## 4. U evidence strength (census sites per key)

- Sites 89; carrying a protoTarget 75; keys with a site that has no protoTarget 8 (0x001C8328, 0x001C8330, 0x001CC70C,
  0x001CC710, 0x001D94B0, 0x0021EEF0, 0x0021EEF4, 0x00238C4C).
- Every key: 1 protoTarget and 1 record. Keys with a disagreement 0; keys with a single site 25 of 47.
- The record's module equals the PDB module of every referring row's prototype twin: 47 of 47 (other 0, no twin 0).
- The record starts at the protoTarget: 47 of 47. The access width fits the record size (PDB type size): 45 of 45 data
  keys; 6 of them are address-only sites (imm/lea, width 0): 0x001CE368, 0x001CE3E8, 0x001CE468, 0x001CE4E0,
  0x00204D58, 0x00205D58. No site reads past its record.

## 5. C6: `_D3D__RenderState+<off>`

- Table pinned 0x001674E0 (symbols_pin.txt); record size 0x298, so [0x001674E0, 0x00167778). config/retail/symbols.txt
  holds 23 rows inside it, all `xbsymdb unverified`, 0x00167650 `D3DRS_FogEnable` to 0x00167774
  `D3DRS_DoNotCullUncompressed`.
- Control: an unchanged scratch copy keeps all 5 keys at status None and gives the same pass states as the base compute.
- Smallest change: delete 11 symbols.txt rows (LISTED), the label rows up to the highest key:
  0x00167650 D3DRS_FogEnable, 0x00167700 D3DRS_PSTextureModes, 0x0016770C D3DRS_FillMode, 0x00167710
  D3DRS_BackFillMode, 0x00167714 D3DRS_TwoSidedLighting, 0x00167720 D3DRS_StencilEnable, 0x00167724 D3DRS_StencilFail,
  0x00167728 D3DRS_FrontFace, 0x0016772C D3DRS_CullMode, 0x00167734 D3DRS_ZBias, 0x00167738 D3DRS_LogicOp. No size
  edit was made: member_extents (candidates.py:202-222) caps the table at the next pinned VA, 0x00167740 (read, not printed).
  - Keys: corr-verified `_D3D__RenderState+0x198` / `+0x19C` / `+0x1D8` / `+0x23C` / `+0x25C`.
  - Held rows freed: 9 rows 4,961 B (census: 9 alone; equal). Rows 0x00029B3D, 0x000C121F, 0x000C28FB, 0x000C7BC4,
    0x000CA80A, 0x000D3B50, 0x000FF924, 0x001501C2, 0x0015160D.
  - Still held with blockers dropped: 1 (0x001505C2; it still waits on S keys 0x00224FA4 and 0x00224FB4).
  - Rows passing today that fail after: 0.
  - Rows with a site at a removed label VA: 9 (3 matched: 0x00150229, 0x000C192C, 0x000C1791; 6 held). Every such
    site goes from `unverified` to `corr-verified`. Rows that lose a resolution: 0.
- Deleting all 23 rows gives the same figures (keys, 9 rows 4,961 B, 0 lost).
- Label names by name in src/ text: 0 of 23. The byte layer binds ours by `_D3D__RenderState` and is unaffected. Cannot
  establish here what the delinked retail objects would carry after a re-cut (today their relocs name `D3DRS_FogEnable`
  and others, name_form.md:101-102), nor objdiff's scoring of it, because both need a re-cut or gate run (R1145).
