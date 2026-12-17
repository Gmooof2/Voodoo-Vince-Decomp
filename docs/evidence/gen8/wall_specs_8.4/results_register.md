# T11.c1 register-choice levers: results (8.4)

Probes: `tools/probe_form.py` (free, D89); specs beside this file (`<VA>_<lever>.spec`). Columns: normdiff / hidden / size
(ours vs retail). "moved" = normdiff below base, or equal with fewer hidden, size no farther (brief). `= base` means the
tag's disassembly (ours column) is identical to base. Thinker tags: wall_classes_8.4.md:149-240 (2A9F6), :474-560 (406CC).
Base tags: each non-`--all` spec's `base` carries only the row's helper-guard flips (pack: Hannah.cpp:1496;
ScareHouse.cpp:1007, :1195; SwampFireFlyNode.cpp:396): no lever pairs; `--all` specs have `"base": []`.
normdiff floor: 2A9F6 counts 3 `push <string>` rows (ours `push 0` + reloc, normalized differently) in every tag, base
included; va_dis reports them equal ("no difference ... 24 relocs ... 0 masked" for the matched tag).

## 0x0002A9F6 HannahMain::TimerEvent (base 19 / 0 / 333 vs 333; zero ebx, script edi)
- tu_all (Opus L1, `--all`): base 19/0/333; off1420 19/0/333; off1409 19/0/333; off693_1173 19/0/333; all = base;
  moved n; 0 attempts; probe-only (batch dependency, none found).
- bodies (Opus L2 trial 1; SubRef + RandomFloat bodies from matched Onion.cpp:1300-1306, :994-997, dtor decl as
  Onion's class): 19/0/333 = base (both calls stay out of line); moved n; 0 attempts; probe-only.
- dup (Fable L1): dup_tail 39/7(target)/330; dup_head 30/1(target)/333; dup_both 39/7/330; dup_end 39/7/330
  (all four flip zero to edi; merged arm laid out off retail's place); dup_head_else (5th trial, coder: head null arm
  as the else of the vinceswing test) 3(floor)/0/333, va_dis no difference; moved y.
  match_one: 1 run (dup_head_else) -> objdiff 100.0, bytes match (masked 0), ledger task T11.1.
  Keep: needs T12 ruling (duplicated `RegisterTimerEvent(TIMER_TIMESUP, 1.0f, false)` arm; Claude's read :146).
- eqform (Fable L2): eq_member COMPILE FAIL C2676 (`SwampString` has no `operator==` in Hannah.cpp); eq_getname
  COMPILE FAIL C2676; cmp_member 19/0/333 = base; best = cmp_member; cmp_member_dup_tail 39/7/330, cmp_member_dup_both
  39/7/330 (= dup_tail/dup_both); moved n; 0 attempts; probe-only.
- noscript (expert-derived from the PDB locals: only `this`, `id`; GetVince()->GetScript() re-called, no local):
  106/1/356; moved n; 0 attempts; probe-only.

## 0x000406CC CarRideMain::Message (base 110 / 5 target / 469 vs 477)
- split (Opus L1): split, split_swap, split_chain 110/5/469 = base (copy folded: no `[ebp+0x78]` store, START keeps
  `push 1`); split_err COMPILE FAIL C1189 (control fired as intended); moved n; 0 attempts.
- split_kill (Opus L2; run since every split tag = base): 110/5/469 = base (copy still folded); further kill variants
  not run (same fold); moved n; 0 attempts; would need T12 ruling (dead store) had it moved.
- tu_all (`--all`): 110/5/469 = base; moved n; 0 attempts.

## Siblings (free probes, thinker runs 0)
Shapes: bodies needs a body-less `SubRef();`/`RandomFloat(float, float);` declaration in the unit (none of the 8 has
one); dup needs a null-test path joining a shared call whose argument is the competing constant; eqform needs
`.compare(...) == 0`; split needs a pointer/ref local def with two uses spanning a call.

- 0x000BD9A2 ResourceCache::ResourceCache (base 4/0/152 vs 152): tu_all 4/0/152 = base, moved n.
  bodies n/a: no body-less SubRef/RandomFloat in SwampResourceManager.cpp. dup n/a: constant call args only in
  straight-line calls, no exit arm. eqform n/a: no name test. split n/a: no pointer local (`_blocks` is a member).
- 0x000B8EDE SwampSound_GetWaveData (base 20/0/133 vs 133): tu_all 20/0/133 = base, moved n.
  bodies n/a: no calls. dup n/a: no calls. eqform n/a: no name test. split n/a: no calls for uses to span.
- 0x000DF42A Bog::SortGeometry (base 6/0/359 vs 359): tu_all 6/0/359 = base, moved n.
  bodies n/a: none declared. dup n/a: no call in an exit arm. eqform n/a: no name test. split n/a: pointer locals'
  uses span only inline getters and `_alloca`, no out-of-line call.
- 0x000408A9 CarRideMain::AnimationTrigger (base 61/4 target/613 vs 619): tu_all 61/4/613 = base, moved n.
  split (v0 copied for the GetScript use across PlaySound) 61/4/613 = base (folded), moved n.
  bodies n/a: none declared in ScareHouse.cpp. dup n/a: the zero args sit in single-copy arms; the null paths
  (`if (v0)`, `v2 && v2->_script`) call nothing to duplicate. eqform n/a: name tests are strncmp/strcmp on c_str.
- 0x000C7BC4 ParticleRenderer::Render (base 115/0/387 vs 386): tu_all 115/0/387 = base, moved n.
  split (`renderer` ref copied, SetEmptyTexture(3) on the copy) 115/0/387 = base (folded), moved n.
  bodies n/a: none declared. dup n/a: constant-argument calls sit in joining if/else arms, no null-test exit.
  eqform n/a: no name test.
- 0x0009CBA1 LeverTNTMain::Message (base 70/4 (ebp 1, target 3)/267 vs 268): tu_all 70/4/267 = base, moved n.
  bodies n/a: none declared. dup n/a: no literal constant call argument (retail wants the zero as an immediate, the
  opposite direction). eqform n/a: no name test. split n/a: `p`'s two uses have no call between them.
- 0x00136A17 EyeCam::LosingControl (base 11/1 target/49 vs 51): tu_all 11/1/49 = base, moved n.
  bodies n/a: none declared. dup n/a: no null-test path joining a shared call. eqform n/a: no name test.
  split n/a: no local (GetCarriedObject re-called).
- 0x0006A615 LanternMain::LanternMain (base 23/11 ebp/314 vs 314): tu_all 23/11/314 = base, moved n.
  bodies n/a: none declared. dup n/a: no exit arm. eqform n/a: no name test. split n/a: each pointer local has one use.

## Barred, for T12 (not tried)
- 0x000406CC: Fable refarg, chk, outp (D117 new helper); box (D78 type); ones3 (D78).
- 0x0002A9F6: Fable ctl_drop_null (D78); Opus CreateSound `true`->`false` diagnostic (D78); Opus bodies trials 2-3
  (GetScript/Fetch bodies not in matched code, D78).

Counts: rows tried 10 (2 exemplars, 8 siblings); match_one attempts 1; matched 1 (0x0002A9F6 dup_head_else, needs T12
ruling); thinker runs 0 for siblings.
