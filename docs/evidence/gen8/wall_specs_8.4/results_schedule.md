# Schedule/block-layout levers: results (8.4 T11.c4)

Class rows: wall_classes_8.4.md:20-85, class `schedule/block layout` (36 = exemplar + 35 siblings).
Levers: `failfirst` (Opus A: C0244 redundant `_bin &&` tests, failure blocks first), `keepfirst` (Opus B: pass-sense
outer test, cl keeps the first copy), `adjacent` (Fable: both zero-store copies adjacent before `_valid`).
Specs: `<VA>_<lever>.spec` here (probe_form dict, `base` first). Probe: `PY tools/probe_form.py <src> --symbol S --va VA
--at "<def>" --out .run/8.4/t11/c4/<dir> --spec F -n 3|4` on the guarded draft (own guard flipped).
Columns: normdiff / hidden / size B (retail size in the row head). "moved" = normdiff below base, or equal with fewer
hidden, size no farther from retail. Layout read from the `.dis` (normdiff hides branch targets, C0400).

## 0x000D1A27 FireFlyResource::FireFlyResource (exemplar, retail 125 B)
base: 8 / 2 (target 2) / 128. Zero store laid after `_valid`, extra `cmp [esi+0x24],edi; je` (draft :186-191).
- failfirst A1: 5 / 1 / 125; moved y. Layout: `jne Z` at id, `je V` at version, `Z: mov [esi+0x24],edi; jmp end`,
  `V:` dataSize test `jne Z` backward. Opus readout 2 (je at +0x61, zero block right after: cl kept the FIRST copy).
- failfirst A2: 7 / 0 / 125; moved y. First copy kept after the id test (+0x5D), version/dataSize `jne` backward.
- failfirst A3: 7 / 0 / 125; moved y. Same layout as A2.
- keepfirst B1: 3 / 2 / 125; moved y. Three forward `jne` to a zero store laid LAST after `_valid` (+0x72); B fails.
- keepfirst B2: 3 / 2 / 125; moved y. Byte layout equal to B1.
- adjacent g1: 5 / 1 / 125; moved y. Layout equal to A1 (first copy kept, backward `jne`).
- adjacent s1: 0 / 0 / 125, va_dis rc 0; moved y. Layout = retail: three tests (`jne Z; jne Z; je V`), `Z: mov
  [esi+0x24],edi; jmp end; V: mov byte [esi+0x20],1`; every branch target function-relative equal.
  match_one (scratch src copy, guard flipped, s1 applied): 1 run, objdiff 100.0, bytes match (masked 0).
- adjacent s1e (s1 with plain `else`, Fable's clean-up): 3 / 2 / 125; moved y; zero store laid last as B1. No attempt.
- Keep: s1 landable (redundant `else if (_bin)`, duplicated `_bin = 0; return;` are legal `!FAKE` hand forms,
  CONVENTIONS.md:113-137); needs `// !FAKE:` + `Stands in for:` lines on landing. Not landed here (brief). A1-A3, B1-B2,
  g1, s1e probe-only.
- Mechanism readout: with the copies adjacent and `_valid` last (s1), cl lays the merged store between the tests and
  `_valid` with 0 in edi; the `else if (_bin)` redundant test is what keeps that order (s1e without it goes last).

## 0x001138D0 MusicManager::PopOverlay (thinker-named sibling, retail 240 B)
base: 54 / 7 (target 7) / 234 (draft = C0547 lever 2: pop branch with its own tail copy + return).
- failfirst ff1 (Opus: C0244 redundant test on the single-tail form: `if (_overlay.size() && !name.size())`, one shared
  tail): 78 / 2 / 245; moved n. Source order kept (pop, search, tail; pop jumps forward); the redundant test is a
  `size()` call and stays (+11 B); prologue still `push ebx`, 0 in edi from +0x20.
- adjacent adj1 (Fable: two tail copies adjacent, search branch `goto tail2`): 54 / 7 / 234; moved n. Our column
  byte-identical to base (cl folds the adjacent copies to the same placement).
- keepfirst: n/a: the draft already is the keep-first form (C0547 lever 2, T9.c2 81.44).
- match_one: 0 (no byte-equal tag). Keep: probe-only.

## Siblings n/a (all three levers; first diff from .run/8.4/stop/<VA>_*.txt, draft scanned for a repeated constant store)
No other draft has a constant store repeated in a failure arm; no other first diff is a fail-first/success-first order.
- 0x000DE0F6 GetPlaneEquation: n/a: x87 operand schedule (`fld st(1)` vs reload).
- 0x000C54D0 Swamp_LoadWorld: n/a: frame layout first (ebp slot +0x50 vs +0x5c), stack.
- 0x000CA08B RegionManager::Create: n/a: this-load order around two GetZone calls swapped (schedule).
- 0x0006D657 FFlyEmitter::Step: n/a: prologue register; ours holds 0 in a register where retail uses `and [m],0` (zero-register choice, no store arm).
- 0x000B032F GatorNode::UpdateDeformationMatrices: n/a: `cmp [m],0` vs load to eax (register/CSE).
- 0x0013DD41 ChaptersMenu::UpdatePic: n/a: register (edi vs eax for a member load).
- 0x000573CD AirplaneCam::GetViewMatrix: n/a: two-instruction schedule swap before `rep movsd`.
- 0x000BA510 SoundManager::PlaySound: n/a: ours' false paths join at the handle dtor test, retail jumps past it (join/nesting, no constant store; untried note: nest the dtor test under the success arm).
- 0x000DDC1E Matrix::View: n/a: fldz/fstp vs member store schedule.
- 0x00034FE2 BeepTDF::ParseRawData: n/a: frame size first (stack).
- 0x000CD9FE LightManager::GetLights: n/a: local slot first; the draft's repeated line is a loop header.
- 0x0007FDA7 GasPumpMain::TimerEvent: n/a: string-arg load scheduled into an x87 sequence.
- 0x0008F1E9 DollyMain::SetState: n/a: frame size first (stack).
- 0x000ED7EA Critter::CanJorgeCollideWithMe: n/a: normdiff 0, 1 hidden target: retail jumps to a re-test block, ours threads past it (jump threading, no store arm).
- 0x0013F331 VoodooShopVinceMain::AnimationFinished: n/a: no draft built (guard above marker); guard note: load order before `push ebx` (register/schedule).
- 0x000614F6 VinceGatekeeperJam::SetState: n/a: prologue register (ebx vs esi).
- 0x0007DE6D CymbalsMain::FrameTick: n/a: prologue register (esi vs edi).
- 0x000EEACE Critter::Load: n/a: register/slot (`lea edi,[ebx+..]` vs `lea esi,[ebp-..]`).
- 0x0006E30A FFlyLinearCurveCtrlV3::Evaluate: n/a: x87 `fst` schedule; repeated `= 0.0f` are local initializers, not failure-arm stores.
- 0x000A0470 BoxGateHintRegionMain::EnteringRegion: n/a: frame size first (stack).
- 0x0009CBA1 LeverTNTMain::Message: n/a: 0 CSE'd in esi (ours) vs `push 0` imm (retail): zero-register choice in switch cases.
- 0x000E6A70 SkullUIMain::Message: n/a: a constant byte store scheduled later inside one block (instruction schedule, not block order).
- 0x0006E12D FFlyLinearCurveCtrl::Evaluate: n/a: x87 vs integer load form.
- 0x000AF59D GatorNode::Update: n/a: `fstp` scheduled after the loop test (schedule).
- 0x00064515 RodeoRatMain::RodeoRatMain: n/a: call-argument schedule.
- 0x0006A615 LanternMain::LanternMain: n/a: frame size first (stack).
- 0x0002A7C6 HannahMain::FrameTick: n/a: zero register ebx from the inlined Vector3 hand forms (inliner), no store arm.
- 0x00079EC5 FlourSackMain::Load: n/a: int store vs `fadd` schedule.
- 0x00136A17 EyeCam::LosingControl: n/a: load scheduled before `push esi`, register (ecx vs eax).
- 0x000C7BC4 ParticleRenderer::Render: n/a: prologue register (this in ebx vs edi).
- 0x000406CC CarRideMain::Message: n/a: register web (wall_classes_8.4.md:139-141), alignment shift from one store.
- 0x000408A9 CarRideMain::AnimationTrigger: n/a: x87 compare vs string compare schedule.
- 0x0003BA7A WheelOfMysteryMain::FrameTick: n/a: frame slot first (stack).
- 0x00125854 VinceLoadScreen::RenderLoadScene: n/a: string push vs `fstp` schedule.

## Counts
rows tried 2 (exemplar + 0x001138D0), n/a 34 siblings; probes 10 tags (8 exemplar, 2 PopOverlay), free;
match_one attempts 1 (D1A27 s1); matched 1 (D1A27 s1, 100 / bytes match, not landed); thinker runs 0 for siblings.
