# K38: the asm sqrt form (8.4 T12.c1)

Measurement only; nothing applied. Counts rebuilt by `PY docs/evidence/gen8/packet_8.4/asm_sqrt.py [--shapes]`
(exit 0). Names, VAs, mnemonics, counts only (D46). Ledger: attempts-8.4.jsonl, task T12.1, GetBoundingSphere.

## a. Site scan (retail .text 0x00011000+0x14515C)
- raw `rsqrtss` opcode hits 90 = decoded sites 90, 0 undecoded; in 54 containers: 36 named (symbols.txt), 15 Ghidra-only
  (`FUN_*`, no name), 3 unattributed code gaps (no symbol, no Ghidra function: after 0x0002C2AF, 0x0005955B, 0x00092961).
- masked templates (10 instr from `rsqrtss`, slots/regs/imm masked): 12, collapsing to 3 asm cores:
  - core A (the 8 rows' template, T1): `rsqrtss X,[slot]; fld [slot]; movss [slot],X; fld [slot]; fmul st(1); fldz;
    fxch st(2); fcompi st(2); fcmovbe st(0),st(1); ffree st(1)`: 71 sites.
  - core B: `rsqrtss X,X; movss [slot],X` then compiler multiplies (10 windows T2-T11): 18 sites.
  - core C: FastReciprocalSquareRoot's SSE Newton step (maxss/rsqrtss/mulss/subss): 1 site (0x000DCE88).
- containers by core set: A only 38, A+B 7, B only 8, C 1. Of the 8: 7 A only; BubbaGatorMain::FrameTick A+B (4 A, 1 B).
- frames: ebp frame 28, `and esp,-16` 1 (0x000CFF70 HeatShimmer::Render, core B: the intrinsic's frame), unknown 3.
- matched rows holding `rsqrtss`: 0. Matched sqrt users call FastReciprocalSquareRoot out of line (e.g. 0x000B1E83
  CollidableCylinder::RecalculateSphereRadius, `tmp * FastReciprocalSquareRoot(tmp)`); raw E8 calls to 0x000DCE88: 113.
- per bucket (containers / sites): wall-d45 21/32, reloc-data 7/14, reloc-code 2/5, wall-d78 1/5, wall-thinker 1/1,
  off-pool 19/27, off-pool no symbol 3/6. Lanes: identical 21, near 11, none 22.

| VA | name | size | lane | bucket | sites | core |
|---|---|---|---|---|---|---|
| 0x0002C5F2 | unattributed | ? | - | off-pool | 1 | B |
| 0x0002E169 | FanBoatMain::CollidedWith | 381 | - | off-pool | 1 | A |
| 0x0002E5EE | FUN_0002e5ee | 216 | - | off-pool | 1 | A |
| 0x0002EEE8 | FUN_0002eee8 | 3238 | - | off-pool | 2 | A |
| 0x00030F8E | FanBoatMain::FrameTick | 5650 | near | reloc-data | 3 | A |
| 0x00046EFB | FUN_00046efb | 292 | - | off-pool | 1 | A |
| 0x00047C1F | FUN_00047c1f | 250 | - | off-pool | 1 | A |
| 0x00047E01 | BumperSwitchMain::FrameTick | 284 | identical | reloc-data | 1 | A |
| 0x00048DDC | BumperCarMain::FrameTick | 2879 | near | reloc-data | 4 | A |
| 0x0004A82A | ClownMissileMain::Explode | 348 | - | off-pool | 1 | A |
| 0x0004C546 | FUN_0004c546 | 410 | - | off-pool | 1 | A |
| 0x0004D2FE | KosmoBotMidriffMain::AnimationTrigger | 739 | identical | wall-d45 | 3 | A |
| 0x00059B22 | unattributed | ? | - | off-pool | 3 | A |
| 0x00066D5B | RockChunkMain::FrameTick | 309 | identical | wall-d45 | 1 | A |
| 0x0007A228 | GingerDeadManMain::FrameTick | 367 | identical | wall-d45 | 1 | A |
| 0x0007CD20 | BigPigMain::SetState | 2042 | - | off-pool | 2 | A |
| 0x0007F27D | GasPumpMain::FrameTick | 277 | near | wall-thinker | 1 | A |
| 0x000883E0 | FUN_000883e0 | 658 | - | off-pool | 1 | A |
| 0x000900E6 | FUN_000900e6 | 286 | - | off-pool | 1 | A |
| 0x00092C45 | unattributed | ? | - | off-pool | 2 | A |
| 0x0009738A | FUN_0009738a | 485 | - | off-pool | 1 | A |
| 0x0009DB91 | LiftMain::IsVinceInTheWay | 306 | identical | wall-d45 | 1 | A |
| 0x0009DFC9 | FlamePipesMain::FrameTick (8) | 856 | near | wall-d45 | 2 | A |
| 0x0009E321 | FlameWallMain::FrameTick (8) | 665 | near | wall-d45 | 2 | A |
| 0x000AE936 | GatorNode::CalcBounds | 528 | identical | wall-d45 | 1 | A |
| 0x000B1003 | GatorNode::Render | 3208 | identical | wall-d45 | 3 | A+B |
| 0x000B1D39 | GetBoundingSphere (8) | 256 | identical | wall-d45 | 1 | A |
| 0x000B2963 | SwampCollide::CheckLine | 2756 | identical | reloc-code | 1 | A |
| 0x000B5C6E | SwampSceneNode::SceneRender | 1002 | - | off-pool | 2 | A |
| 0x000C28FB | ZoneNode::ChunkRenderSetup (8) | 1613 | identical | wall-d45 | 1 | A |
| 0x000CB7AC | PotentialLights::ConsiderLight | 259 | identical | wall-d45 | 1 | A |
| 0x000CBF57 | LightNode::GenerateShadowBuffer (8) | 926 | identical | wall-d45 | 1 | A |
| 0x000CFF70 | HeatShimmer::Render | 1525 | identical | reloc-data | 1 | B |
| 0x000D701B | SwampShadow::RenderNow | 710 | identical | wall-d45 | 1 | B |
| 0x000D72E1 | ProjectModelShadow::Render | 2195 | identical | wall-d78 | 5 | A+B |
| 0x000DCE88 | FastReciprocalSquareRoot | 81 | identical | wall-d45 | 1 | C |
| 0x000DE394 | Frustum::IsVisible | 253 | identical | wall-d45 | 1 | A |
| 0x000F3905 | MonsterMain::CheckAttackDir | 420 | identical | wall-d45 | 1 | B |
| 0x0010BBB8 | VinceCam::Update | 9148 | near | reloc-data | 2 | A+B |
| 0x0010FE2A | BubbaGatorMain::FrameTick (8) | 1772 | near | wall-d45 | 5 | A+B |
| 0x00116013 | PitFrogMain::TimerEvent (8) | 732 | near | wall-d45 | 1 | A |
| 0x001162EF | PitFrogMain::FrameTick (8) | 1304 | near | wall-d45 | 2 | A |
| 0x00118338 | FUN_00118338 | 1573 | - | off-pool | 4 | A |
| 0x00119AAA | FUN_00119aaa | 1219 | - | off-pool | 1 | A |
| 0x0011B071 | FUN_0011b071 | 587 | - | off-pool | 1 | B |
| 0x0011B2BC | FUN_0011b2bc | 246 | - | off-pool | 1 | B |
| 0x0011CC08 | FUN_0011cc08 | 1622 | - | off-pool | 1 | A |
| 0x0011DBA6 | FUN_0011dba6 | 918 | - | off-pool | 1 | B |
| 0x00123632 | KillerDilloMain::FrameTick | 1172 | near | reloc-data | 2 | A+B |
| 0x00126709 | BeadMain::FrameTick | 1251 | near | reloc-code | 4 | A+B |
| 0x0012C72A | FUN_0012c72a | 1003 | - | off-pool | 3 | A+B |
| 0x0013392E | WhammyProjectileMain::InitCurve | 345 | identical | wall-d45 | 1 | A |
| 0x00133BB5 | WaitForWhammyProjectileMain ctor | 331 | identical | reloc-data | 1 | B |
| 0x00136828 | TrainingSignMain::FrameTick | 223 | identical | wall-d45 | 1 | A |

Ruling reach (core A only, beyond the 8): 31 containers. In a lane 14: wall-d45 9 (asm is their filed wall; drafts of
some show other residue too, e.g. GingerDM frame, TrainingSign eax reads per their notes), other bucket blockers 5
(reloc-data 3, reloc-code 1, wall-thinker 1). Off-pool 17 (15 off-pool incl. 11 unnamed, 2 unattributed gaps).
Mixed A+B 7 (BubbaGator among them) and B-only 8 need a second asm text; C (1) is an out-of-line asm body.

## b. Prototype (July 2003 default.exe/.pdb)
- prototype procs: 88 `rsqrtss` sites in 54 PDB procs; cores A 69, B 18, C 1. Every core-A site is inline in its caller.
- the 8 rows' prototype counterparts (publics VA; S_GPROC32): FlamePipesMain::FrameTick 0x004890A5 (2 sites, A),
  FlameWallMain::FrameTick 0x004893FD (2, A), GetBoundingSphere 0x0049CAED (len 0x100 = retail; 1, A),
  ZoneNode::ChunkRenderSetup 0x004ADBBC (1, A), LightNode::GenerateShadowBuffer 0x004B8B55 (1, A),
  BubbaGatorMain::FrameTick 0x004FA6AB (5, A+B), PitFrogMain::TimerEvent 0x00500857 (1, A), PitFrogMain::FrameTick
  0x00500B33 (2, A). Same site count and core per row as retail; no call at the sqrt point in any of them.
- recorded: no S_GPROC32 and no public for any core-A helper. The only small proc holding `rsqrtss` is
  FastReciprocalSquareRoot: public `?FastReciprocalSquareRoot@@YAMM@Z`, S_GPROC32 len 81, module
  `Xbox\Official_Release\SwampMath.obj` (objname `d:\beep\Libs\SwampShared\Xbox\Official_Release\SwampMath.obj`);
  its body is core C (SSE Newton step), NOT the core-A template. Retail copy 0x000DCE88 (identical lane, wall-d45);
  retail Vector3::Normalize 0x0001CB6B and Normalize(const Vector3&) 0x0002DEA0 call it.
- recorded in TPI (`PY tools/pdb_types.py class Vector3|Vector2|Vector4`): LF_ONEMETHOD `Length`, `ApproxLength`,
  `LengthSquared`, `Normalize`, `ApproxNormalize` (float() const / void()) on Vector2, Vector3, Vector4; also Vector3
  `Zero`, `operator+=`, `operator*=`. No bodies, no inline flag, no source line/file records in the dumps we hold
  (derived/pdb_info: header, modules, publics, contributions; module objnames only).
- inferred, not recorded: that core A is the body of an always-inlined `ApproxLength` (Normalize/Length use the
  Newton helper, so the raw `rsqrtss` forms are the Approx pair: core A ~ ApproxLength, core B ~ ApproxNormalize);
  that it is `__asm` (from bytes: fcompi/fcmovbe/ffree, see e).

## c. Scratch compile: 0x000B1D39 GetBoundingSphere
- match_one (scratch src, workdir t12c1, 1 of 3 attempts): `PASS objdiff: 100.0` / `PASS bytes: match (masked 0)`
  (flags /O1 /Oy); `va_dis.py obj` on the probe: `no difference (101 lines, 5 relocs, 5 targets checked, 0 masked)`.
- form that matched: in-class `Vector3::ApproxLength() const { float f = x*x+y*y+z*z; float r; __asm { core A } }`
  (no return; value left in st0), marked `// !FAKE:`; BUT inlined only as `__forceinline`; plus `__forceinline` free
  `operator+`/`operator*(float)` for `(bounds.low + bounds.high) * 0.5f`, `ci.sphere.center.Zero()` (TPI Zero, hand
  body), stand-ins `CollidableInfo& ci`, `node`, and `static const float SPHERE_ERROR_FACTOR = 1.2f` (D162 static).
- what each piece buys (probe_form, 10 runs / 17 forms on the row):
  - helper in-class or `inline`, unit flags /O1 /Oy: stays out of line (`call ?ApproxLength@Vector3@@QBEMXZ`); also on a
    minimal file and with /Ob2; /O2 inlines but drops the ebp frame. Only `__forceinline` inlines it (D116/D117 bar).
  - `LengthSquared()` called inside the forced helper stays out of line: hand dot product needed.
  - asm in the row body: needs `fstp r; fld r` to hand the value back, so slot order and the trailing fmul differ.
  - with forced helper + hand-form center: normdiff 4, only the y/z `fadd` operand order; source operand order is
    ignored by cl; only the forced free operators gave retail's order (plain `inline` operators: out of line).
- controls (minimal file, /O1 /Oy): `sqrtf` -> `call _sqrt` (double CRT), no rsqrtss, frameless;
  `_mm_rsqrt_ss` -> `and esp,-16` frame, `movaps` spill, `rsqrtss X,X`, compiler `fcom/fnstsw/test/jp` instead of
  fcompi/fcmovbe.

## d. Gate asm layer today
- `matched_set._asm_verdict` (tools/matched_set.py:396-408) on the scratch tree: `fail: __asm/_asm in preprocessed
  source at line(s) [181]`; on tracked src: `pass`. It is per unit (source, flags): any `__asm` in the preprocessed TU
  fails every matched row of that unit, not only the helper's callers (a shared header helper fails every includer).
- narrow alternative (scratch only): strip exactly one pinned helper text (whitespace-normalized regex of the matched
  ApproxLength) from the preprocessed text, then the same ASM regex: scratch tree pass (1 removed, 0 left); negative
  control with one extra `nop` in the block: fail (0 removed, 1 left).
- reach of one pinned core-A text: 38 containers use only it (7 of the 8 + 31 others, of which 14 in a lane, 9 of those
  wall-d45). Need another
  text: 15 (core B 8 + A+B 7, incl. BubbaGator) plus FastReciprocalSquareRoot (core C, out-of-line asm body = D45
  proper). A text pin per asm block, not per helper, also covers a Vector2 x-z ApproxLength (same block); not measured.
- D66 lint (provenance_lint.py:166) matches `__asm`; marker requirement unchanged; lint not run on scratch.
- the matched form also needs `__forceinline` (D116/CONVENTIONS §4) and two free operators the PDB does not record
  (D78/D117); an asm exemption alone does not land this row.

## e. "The original developers wrote this asm": evidence
- for: fcompi/fcmovbe/ffree never come from cl 13.10 (its controls emit fcom/fnstsw/test); three `fstp st(0)` empty the
  x87 stack right before the block (cl's flush before `__asm`); no `and esp,-16` (the intrinsic adds it); the value
  stays in st0 across the block (only a no-return asm function does that); identical template at the same points in
  the July 2003 prototype (69 core-A sites; 8 of 8 rows equal); the codebase has a PDB-recorded hand-SSE function
  (FastReciprocalSquareRoot, SwampMath.obj); scratch reproduces the bytes with exactly that block.
- against / open: no PDB record of the helper's name or body (TPI names only; core A ~ ApproxLength is inferred);
  under the pinned /O1 /Oy only `__forceinline` inlines it, so the original either forced it (barred for us) or built
  with flags/pragmas we do not see; not checked whether the block came from an XDK or D3DX header rather than game
  code; the 15 Ghidra-only and 3 gap containers are unnamed.

## f. 8.4 T15 scratch drafts
Ruling V8.4-R1: the forced helper alone. Scratch sources only; ledger task T15.2 (match_one takes numeric ids).
- helper: in-class `__forceinline float Vector3::ApproxLength() const`, hand dot product + the core-A block (§c form;
  cl's inline-asm mnemonic is `fcomip` for capstone's `fcompi`), `// !FAKE:`. No forced operators and no other forced
  helper; vector sums and differences are hand forms (pointer to the call result for the inline operator's reference,
  C0538; the PDB-recorded inline `Vector4::operator Vector3` with the FanCeiling/Cannon hand body).
- 0x0009E321 FlameWallMain::FrameTick (665 B, 2 sites): 3 att, best objdiff 98.02 (att 3), bytes differ at +0x7
  (frame 0x94 vs 0xac). Both asm sites emit retail's sequence, including the three `fstp st(0)` flushes. Still differs:
  the frame and temp slots (two Vector3 temps that the inline operators would create are missing); the dot product's
  y term is `fld m32; faddp` in retail and `fadd m32` in ours (both sites; about 25 source forms tried; cl factors
  `x*0+z*0` unless the z term is parenthesized); dist/radius slot order. Needs the inline operator/Dot temps (forced
  operators, declined) or a stack-layout lever.
- 0x00116013 PitFrogMain::TimerEvent (732 B, 1 site): 3 att, best objdiff 98.34 (att 1, bytes +0x7); att 3 97.83 with
  retail's length (732 B) and bytes first differing at +0x40. Still differs: 11 frame-slot rows (the five SwampString
  temps and two Vector3 temps are permuted) and one node-spill/movsd schedule swap. The asm site, the switch and all
  control flow match. Inner-case order and branch-order probes did not move the temp slots. Needs a stack-layout lever
  (temp slot order, M41 class stack layout).
- reading: with the forced helper alone, neither row reaches `PASS objdiff: 100.0` and bytes. In both, the core-A sites
  match exactly; what is left is outside the asm (temp slots, and operator-shaped x87 forms in FlameWall).
- scratch declarations the drafts needed (from the TPI and retail field use): RocketLab Globals 0x97C-0x988
  (`_rocketLabPipeFlameDist/Radius`, `_rocketLabFlameWallDist/Radius`), `Vince::SetOnFire`; PitFrog `Quaternion`,
  `Matrix`, `Vector4`, `SwampSceneNode::_Rotation`/`GetRotation`, `GatorNode::_posBone` (0xD4) and
  `GetBoneOrientation`, `Critter::PlaySound`, `BeepLib::Random`, `RegisterTimerEvent`, Globals `_pitFrogAlertRange`
  (0x49C), `PitFrogMain::Timers`.
- draft bodies (8.4 T18, moved from T15.c2 scratch): `t15_drafts/0009E321_FlameWallMain_FrameTick.cpp.txt` (best,
  98.02) and `t15_drafts/00116013_PitFrogMain_TimerEvent.cpp.txt` (att 3, retail length). Function bodies only: the
  ApproxLength helper and the scratch declarations above are not in them.
