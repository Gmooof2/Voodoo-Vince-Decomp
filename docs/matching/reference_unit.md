# Reference unit: SearchlightBeam (readability pilot, 5.5 T17, updated T17.1; R133 stage 2, R142)

The first unit taken through readability stage 2: headers, evidence names, `!FAKE` trials, doc comments. Bytes
unchanged (gate `2797 passed, 0 failed of 2797`, PASS relink, at 20dc15570; T17.1 again, see Counts). Read it as the
proposed form for every finished unit; the open points at the end are for the developer. The form we aim for once
the tools allow it, with what each step needs: `docs/matching/reference_unit_target.md` (not compiled). Terms: Glossary.

## The unit
- `src/Apps/Vince/scripts/Sewers/SearchlightBeam.cpp`, obj `Xbox\OfficialRelease\SearchlightBeam.obj`, `/O1 /Oy`.
- 3 functions, 312 bytes, all matched: the SearchlightBeam ctor 0x000AB4F9, `SearchlightBeam::Update` 0x000AB463,
  the inline `FogZone::~FogZone` 0x000AB4C7. No open candidate row; no other task touches it.
- Picked from the 16 game units whose every function is matched: small, and carrying the debt the pilot needs to show
  (placeholders, two `!FAKE` lines, neutral locals, a scaffold).

## Headers
Where a header lives and what it is called comes from evidence, in this order:
1. A path the prototype PDB records in its C11 line info (cookbook C0445), when a proc of that type is attributed to
   it: `libs\swamp\include\fogzone.h` (FogZone's inline dtor, line 23), `libs\swampshared\swampresource.h`
   (`ResourceHandle<>::operator=`, line 68), `libs\swampshared\swampvector.h`, `libs\swamp\include\swampgatornode.h`.
   Mapped under `src/` by the recorded directory: `d:\beep\libs\swamp\include\` -> `src/Libs/Swamp/include/`,
   `d:\beep\libs\swampshared\` -> `src/Libs/SwampShared/`.
2. Else a header named for the PDB class it declares, saying no file is recorded (`SwampSceneNode.h`, `Swamp.h`,
   `SwampString.h`, and the unit's own `SearchlightBeam.h`: the PDB records `searchlightbeam.cpp`, no `.h`).
Every header's first line states which: `// HEADER: proto-pdb:default.pdb file <recorded path>` or
`// HEADER: named for PDB class <Name>; no file recorded`. One include guard, relative includes (build.py passes no
`/I`), no `#pragma`.

Contents: declarations, plus only the inline bodies the unit already had (PDB-recorded inlines: `~FogZone`,
`ResourceHandle<>::~ResourceHandle`, accessors). No new inline, helper or callee (D78, D117). Members follow §3:
the unit's own classes take PDB members where their type is declared (FogZone gained `_points[8]`,
`_visibilityDistance`, `_noiseSpeed`, `_noiseScale`; `_color` stays `field_108` because `Vector4` is not declared);
engine bases keep `field_<off>` for members the unit never reaches.

These headers are this unit's view of each class, partial by design. Stage 3 (shared headers) merges them across
units; until then no other unit includes them. Since T17.1 each of the 8 says so on line 2:
`// Partial: declares only what matched units use so far.`

## `!FAKE` trials (D66, D123)
- Update's Quaternion product (hand form of an inline `operator*`): `operator*` is not in the PDB (no method, public or
  proc), so the natural `rot * _baseRotation` needs a helper D117 forbids. Five forms using only the PDB locals
  `pos`, `rot` were tried (best 98.61, `SetRotation(Quaternion(Quaternion(rot) *= _baseRotation))`); none matched.
  The hand form and its `!FAKE` line stay. The PDB line info puts the product and `SetRotation` on one source line
  (38), which agrees with an inline `operator*` call in the original.
- The `pin_emit_FogZone_dtor` scaffold: without it `~FogZone` is still emitted at 100.0 (the matched ctor odr-uses it),
  so the construct is no longer needed. It stays for now: the gate fails when it is removed because (a) the
  `[[emitter]]` row in `config/matched_set.toml` goes stale and only a tool may remove it, which no tool does, and
  (b) the dtor's `FUNCTION:` line would have to sit in `FogZone.h`, and annotations.py and provenance_lint read
  annotations only in a unit's `.cpp`. Its `!FAKE` text ("the ctor is unmatched") is now out of date; the fake-diff
  check blocks editing it in place.
- The scaffold's annotation block (`SearchlightBeam.cpp`, the lines above `pin_emit_FogZone_dtor`) is mislabelled three
  ways, all left in place because no annotation or `!FAKE` line may change here: (1) `// FUNCTION: USA 0x000AB4C7` is
  the address of `FogZone::~FogZone`, not of the scaffold function beneath it; (2) its `// NAME: proto-pdb:default.pdb`
  vouches for `pin_emit_FogZone_dtor`, a name we made up; (3) its `!FAKE` text calls the SearchlightBeam ctor
  unmatched, and it is matched. The fix is the scaffold's removal (target doc, difference 6).

## PDB lookups (T17.1, `pdb_types.py enum SwampSceneNodeTypes`, `class SwampSceneNode`, `locals FogZone::FogZone`)
- `_Type = 9`: `SwampSceneNode::SwampSceneNodeTypes` has `0x9 UI` (0 Unknown .. 0xe Water); `_Type` is a plain `int`.
  The ctor now writes `_Type = UI;`, the enum declared in `SwampSceneNode.h` with only that enumerator, as other units
  do (`Zone`, `Sound`, `Region`). The PDB gives the name only; why a searchlight beam has type UI is not recorded.
- FogZone's ctor `FogZone(const ResourceHandle<ModelResource>&, const Vector3&, float)`: the PDB's locals for it name
  the parameters `volume`, `color`, `visibilityDistance`; `FogZone.h` now declares them. So the call in
  SearchlightBeam's ctor passes the model as `volume`, `Vector3(0.8f, 1.0f, 0.5f)` as `color` and `1.25f` as
  `visibilityDistance`. (A second FogZone ctor in the PDB takes `const BeepTDF* def`; not used here.)

## Doc comments
T17 put one line above each `// FUNCTION:`; each restated the code below it. T17.1 replaced the three with one
fact-only summary on the class in `SearchlightBeam.h`, and the doc-comment rule (D145 since the 6.2 close) says
never restate what the code below shows, with the class summary as its good example.

## Counts (the .cpp before T17; the .cpp plus its 8 headers after T17, then after T17.1)
- `field_` lines 9 -> 8 -> 8 (`field_108` now names its PDB member); `!FAKE` lines 2 -> 2 -> 2; casts 1 -> 1 -> 1
  (`static_cast<GatorNode*>(GetParent())`, the PDB types `_Parent` as `SwampSceneNode*`); locals outside the PDB
  2 -> 2 -> 2 (`v0`, `v1`, the hand form); doc comments 0 -> 3 per function -> 1 class summary; bare type number
  `_Type = 9` -> `_Type = UI`; unnamed FogZone ctor parameters 3 -> 3 -> 0; headers saying they are partial 0 -> 0 -> 8.
  The .cpp went from 194 lines to 48, then 45. Gate after T17.1: `2797 passed, 0 failed of 2797`, PASS relink, listed_dirty 0 (T17.1.c1, 93b2ae881).

## Glossary
- prototype: an earlier build of the game, the Jul 15 2003 preview disc (`docs/ops/inputs.md`). Its `default.exe` came
  with its debug database, which holds the original developers' own names. Reference only, never a match target.
- default.pdb: that debug database (class layouts, member, parameter and local names, source line info).
- proto-pdb: the evidence label for "taken from the prototype's PDB"; `proto-pdb:default.pdb` names the file too.
- PREVIEW: the id of the prototype build in `// PROTOTYPE: PREVIEW 0x<VA> <class>`: the same function's address in the
  prototype `default.exe` and how alike the two are (identical, near-identical, ambiguous). The word `PROTOTYPE`, not
  `FUNCTION`, keeps it from being read as a match target (CONVENTIONS §1). prototype, PREVIEW, proto-pdb and
  default.pdb all point at the one preview build.
- NAME: `// NAME: <source>` under a `FUNCTION:` line or beside a declaration says where that name comes from (D42); here
  always `proto-pdb:default.pdb`. A name without it (`v0`, `v1`, `field_108`, `pin_emit_...`) is ours.
- !FAKE: marks code written in a form the original most likely did not have, kept because it gives the same bytes as
  retail (D66, CONVENTIONS §4): `// !FAKE: <compiler pass>; <instrument>; <reason>`. The bytes are still retail's; the
  marker says the shape is ours.
- size assert: `DECOMP_SIZE_ASSERT(Class, 0x<size>)` (`src/include/decomp.h`), a compile-time check that the class is
  the size the PDB records; a wrong member layout stops the build.

## Open points (the developer's review)
1. The header placement order (recorded path, else class name) as the stage-2 standard.
2. Tool support so the scaffold can go: a `matched_set.py remove --emitter`, and annotations and provenance_lint
   reading a `FUNCTION:` line in a unit's quoted header.
3. The doc-comment rule draft (T17.1: no restating, class summary).
4. The target form and its Gen 6 steps (`reference_unit_target.md`).

## Second unit: Whammy (5.5 T30)
- `src/Apps/Vince/core/Whammy.cpp`, obj `core\XBox\OfficialRelease\Whammy.obj`, `/O1 /Oy`; 16 own classes, the
  matched functions and 2 NON_MATCHING ones (InitCurve, FrameTick; untouched). Bytes unchanged: gate
  `2797 passed, 0 failed of 2797`, PASS relink, listed_dirty 0 (T30.c1, e975f6070).
- Headers by the same order: recorded `apps\vince\core\{whammy,critter,vince,gamecam,cameramanager}.h` -> `src/Apps/
  Vince/core/`; class-named `SwampScript.h`, `SwampInput.h` (the PDB's file list names both under
  `libs\swamp\include\`, no proc attributed), `SoundNode.h`, `SwampScriptManager.h`, `Matrix.h`, `CritterMain.h`,
  `CritterManager.h`, `Globals.h`. T17's 6 engine headers extended in place (no second declaration of a class);
  SearchlightBeam unchanged.
- New case: WaitForWhammyProjectileMain and WhammyProjectileMain stay in the .cpp. The PDB attributes their procs only
  to `whammy.cpp` and their `__FILE__` literal is `core\Whammy.cpp`, so the original declared them there.
- New case: a `FUNCTION:` block on a class (implicit `??_G`/`??1`) stays in the .cpp at its place, over a forward
  declaration of the class (annotations are read only in a unit's .cpp).
- Free declarations with no class (`_strnicmp`, the debug `operator new`, `BeepLib::RandomFloat`) stay in the .cpp.
- Counts (.cpp before; .cpp + 19 headers after): `field_` declarations 28 -> 29 (T17's SwampSceneNode split);
  `!FAKE` 28 -> 28; casts 8 -> 8; locals outside the PDB 18 -> 18; undocumented own classes 16 -> 0; .cpp lines
  1167 -> 667 (1410 with headers). Trial: KillMonsterNow without its stand-in `critter`, 2 forms, objdiff 61.46; kept.
- PDB names: declaration parameters from the PDB locals (e.g. `StartAnimation(anim, looped, reverse)`); `0x100`
  (`_animTriggerFlags`), `0x14` and `10` (messages to `_parent`) stay bare: no PDB enumerator, or the receiver unknown.
- Open: the PDB names the members behind the 8 shell classes' `field_50` (e.g. `_animFlatten`); a `ResourceHandle`
  member changes the implicit dtors, so naming them is a matching task, not this pass.

## Third unit: SwampQuat (6.2 T2)
- `src/Libs/SwampShared/Xbox/Official_Release/SwampQuat.cpp`, obj `Xbox\Official_Release\SwampQuat.obj`,
  `/O1 /Oy /Oi`; an engine math unit: 6 functions, all matched (Quaternion::Apply, ::Matrix, ::operator*=, the two
  ::Set, the free `Normalize(const Vector4&)`). Bytes unchanged: gate `2797 passed, 0 failed of 2797`, PASS relink,
  listed_dirty 0 (T2.c1, 9df4ec99e).
- Headers: no new file. `SwampVector.h` (recorded `libs\swampshared\swampvector.h`; C11 puts `Vector4::Vector4`,
  `Vector3::Normalize` and the free `Normalize` there) gains Vector4, the free `Normalize` and Quaternion's
  `Set(axis, angle)`, `Apply`, `Matrix`; `Matrix.h` (class-named: every Matrix proc is in `swampmatrix.cpp`) turns
  T30's `char field_0[0x40]` into the PDB member `Vector4 row[4]`. `FastReciprocalSquareRoot` stays in the .cpp (the
  PDB records it only in `swampmath.cpp`); its parameter is now the PDB's `val`.
- New case: an engine header extended with a default ctor (`Vector4() {}`, PDB-recorded) that every Matrix user now
  sees; the only other `Matrix m;` (Whammy.cpp:314) is NON_MATCHING, so no matched byte could move; the gate agrees.
- `!FAKE` trials (match_one, then the gate): 2 of 7 removed, both "inliner; dummy local" lines whose natural form now
  matches: Normalize's w,z,y,x preload (old text recorded 50.73; `vec.x * vec.x + ...` gives 100.0) and
  `Set(axis, angle)`'s `v1 = sin(halfangle)` (`v.x *= sin(halfangle)` three times gives 100.0, `/Oi` folds the
  repeats). Kept: Apply (Quaternion temp 28.72, all inline 0.0), Matrix (only the PDB locals xy, wz, xz, yz, y2:
  0.0), `operator*=` (`v.Set(...)` order 73.81), Normalize's scale local (28.05), `Set(xr, yr, zr)` sin/cos (59.16).
- Doc comment: one class summary on Quaternion. Counts (census, the .cpp before; the .cpp plus its 2 headers after):
  `!FAKE` 7 -> 5; casts 0 -> 0; `field_` 0 -> 0; free-text comments 0 -> 6 (the census counts each header's `HEADER:`
  and `Partial:` lines as uncited comments: 4 of the 6); .cpp lines 157 -> 118.

```cpp
// SwampQuat.cpp (target, not compiled): no UNIT line, one NAMES line, src-rooted includes
// NAMES: proto-pdb:default.pdb
#include <math.h>
#include "include/decomp.h"
#include "Libs/SwampShared/SwampVector.h"
#include "Libs/SwampShared/Matrix.h"

float FastReciprocalSquareRoot(float val);

// FUNCTION: USA 0x000DC7CE
// PROTOTYPE: PREVIEW 0x004C8A33 identical
Vector4 Normalize(const Vector4& vec)
{
    // !FAKE: c2 register allocation; scale held on the x87 stack across four products (call in each: 28.05)
    // Stands in for: return Vector4(vec.x * s, ...) with s = FastReciprocalSquareRoot(LengthSquared(vec)); v5 is ours.
    float v5 = FastReciprocalSquareRoot(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z + vec.w * vec.w);
    return Vector4(vec.x * v5, vec.y * v5, vec.z * v5, vec.w * v5);
}
```

## Fourth unit: FanHurricane (6.2 T2)
- `src/Apps/Vince/scripts/Bayou/FanHurricane.cpp`, obj `Xbox\OfficialRelease\FanHurricane.obj`, `/O1 /Oy`; a
  script unit (one CritterMain subclass, its RegisterMe and creationFunc); 8 annotated functions, the matched set's
  `pin_emit_FanHurricaneMain_dtor` emitter. Bytes unchanged: gate `2797 passed, 0 failed of 2797`, PASS relink,
  listed_dirty 0 (T2.c2, 8c26ca7d3 and fc7202a03).
- Headers: new `FanHurricane.h` (recorded `apps\vince\scripts\bayou\hurricanehanna\fanhurricane.h`, where C11 puts
  creationFunc and RegisterMe; it sits beside the .cpp because this tree flattens `hurricanehanna\` into
  `scripts/Bayou/`) and `SwampSoundResource.h` (recorded `libs\swamp\include\swampsoundresource.h`, SoundManager's
  inlines); 8 existing headers extended (SwampString, SwampResource, SwampSceneNode `_Name`, SwampScript, SwampGatorNode,
  SoundNode `_pitch`, SwampInput, CritterMain's ctor and overrides). Stay in the .cpp: the debug `operator new`, the
  file-scope message enum (`MESSAGE_WHOSYOURDADDY`, as HurricaneHannah.cpp and BasicDoor.cpp declare it), the
  `??_G`/`??1` annotation block over `class FanHurricaneMain;` (Whammy's case).
- LISTED pair: the SwampString typedef now comes from SwampString.h (its own accepted entry), so FanHurricane.cpp's
  `members` entry (provenance_accepted.txt:297) was dropped and the lock rewritten (8c26ca7d3).
- New case: member access is in the mangled name. The extended CritterMain.h had `SetState` public; match_one passed
  and the gate's relink refused `?SetState@CritterMain@@UAEXH@Z` (retail's is protected): fixed in fc7202a03.
- Casts 6 -> 1: the five `((GatorNode*)_node)->` became `GetCritter()->`, the PDB-recorded CritterMain inline (all 8
  symbols 100.0, gate green). Kept: `*(bool*)data` (`data` is `void*` in the PDB; dropping it needs an unrecorded local).
- `!FAKE` trials: creationFunc's literal kept (`new(__FILE__, __LINE__)`: 99.92, bytes differ at +0x1). The scaffold:
  without it `??1`, `??_G` and the ctor all stay 100.0, bytes match (expert's match_one trial on a scratch tree);
  it stays because the `[[emitter]]` row would go stale and no tool removes one (as SearchlightBeam's).
- PDB names: `case 7` -> `MESSAGE_WHOSYOURDADDY`; `0x14` sent to the `_switchName` critter stays bare (the receiver's
  class is unknown; SwitchMain and WallSwitchMain give 0x14 different names); CreateSound's `9` is the PDB's
  `SoundNode::LOOPED | USE3D`, written so by T2.c4 (a567c4455).
- Doc comment: one class summary on FanHurricaneMain. Counts (census; the .cpp before; the .cpp plus the 16 headers it
  includes after at a567c4455, so shared headers carry other units' members): `!FAKE` 2 -> 2; casts 6 -> 2 (1 in the .cpp, 1 a header
  inline); `field_` 11 -> 18 (in the .cpp 11 -> 0); free-text comments 1 -> 57 (2 per header are `HEADER:`/`Partial:`
  lines); .cpp lines 349 -> 129.

```cpp
// FanHurricane.cpp (target, not compiled)
// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Apps/Vince/scripts/Bayou/FanHurricane.h"
#include "Apps/Vince/core/CritterManager.h"
#include "Libs/Swamp/include/Swamp.h"
#include "Libs/Swamp/include/SwampScriptManager.h"
#include "Libs/Swamp/include/SwampSoundResource.h"

// FUNCTION: USA 0x0002B7CD
// PROTOTYPE: PREVIEW 0x0041A2F1 identical
SwampScript* FanHurricaneMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; the original's __FILE__/__LINE__ (its header path, line 6); ours would differ
    // Stands in for: return new(__FILE__, __LINE__) FanHurricaneMain(node);
    return new("d:\beep\apps\vince\scripts\bayou\hurricanehanna\FanHurricane.h", 6) FanHurricaneMain(node);
}
// no pin_emit_FanHurricaneMain_dtor: the ??_G/??1 FUNCTION lines sit on the class in FanHurricane.h
```

## Fifth unit: SoundStreamer (6.2 T2)
- `src/Libs/Swamp/Xbox/Official_Release/SoundStreamer.cpp`, obj `Xbox\Official_Release\SoundStreamer.obj`, `/O1 /Oy`;
  an engine unit with 3 matched functions (`RELEASE<IDirectSoundStream>` 0x000D8BBC, Pause, UpdatePosition) and 4
  NON_MATCHING drafts (`IDirectSoundStream::SetPosition`, Stop, `~SoundStreamer`, Set), untouched in form (CONVENTIONS
  §5). Bytes unchanged: gate `2797 passed, 0 failed of 2797`, PASS relink, listed_dirty 0 (T2.c3 b2988924d, T2.c4
  a567c4455).
- New case: the unit used the real `<string>` (with a `#pragma warning(disable: 4530)` and a block of declaration-only
  `basic_string` specializations, both `!FAKE`), which clashes with T17's hand-declared `SwampString.h`. It now uses
  `SwampString` (the same mangled type, cookbook C0090's opaque-string move), so the shared engine headers include
  cleanly, and both `!FAKE` constructs went with `<string>`: matched rows 100.0, the drafts as before (objdiff 100.0,
  masked 1). A `memset` declaration replaces what `<string>` supplied, as FrontEndUI and MoviePlayer do.
- Headers: recorded `SwampD3D.h` (`libs\swamp\include\swampd3d.h`, template `RELEASE`) and `BeepLib.h`
  (`libs\beeplib\include\beeplib.h`; C11 puts `BeepLib::Random`/`RandomFloat` there) -> `src/Libs/BeepLib/include/`;
  class-named `SoundStreamer.h`, `BeepFile.h` (all 19 BeepFile procs in `beepfile.cpp`), `ResourceCache.h`,
  `BundleWrapper.h`; extended `Swamp.h` (`_soundManager`), `SwampSoundResource.h` (`Stopped`, friend SoundStreamer),
  `SwampScript.h`, `SoundNode.h` (`LOOPED`, `USE3D`, so FanHurricane's `9` now reads `SoundNode::LOOPED | SoundNode::USE3D`).
- New case, SDK types: `IDirectSoundStream` (the PDB puts its `SetPosition` in the SDK's `xbox\include\dsound.h`) and
  `tWAVEFORMATEX` (no file recorded) have no project home; SoundStreamer holds a `tWAVEFORMATEX` by value, so its header
  needs one. They went to SDK stand-ins `src/include/xdk/dsound.h` and `src/include/xdk/tWAVEFORMATEX.h`, line 1
  `// HEADER: SDK stand-in; ...`. The `extern "C"` `IDirectSoundStream_*` and `DirectSoundDoWork` stay in the .cpp: the
  PDB puts them in the SDK's `dsapi.cpp`, not a header. Where SDK declarations live is an open point for the sitting.
- `!FAKE` trials: 3 -> 1; Stop's `node` local kept (without it 95.44, mismatch at +0xC). No raw casts. Constants named
  from the PDB enum: Stop's `0x20` -> `NOTIFY`, Set's `4`, `0x40` -> `PLAYNOW`, `PRELOAD`; `0x10000` stays bare (no
  enumerator). `field_38` stays: retail's layout differs from the PDB's record there (PDB `_file` at 0x64, retail 0xDC).
- Doc comment: one class summary on SoundStreamer. Counts (census; the .cpp before; the .cpp plus the 15 headers it
  includes after): `!FAKE` 3 -> 1; casts 0 -> 0; `field_` 3 -> 13 in shared headers (in the .cpp 3 -> 0: all moved with
  their classes); free-text comments 13 -> 54 (the `HEADER:`/`Partial:` lines again); .cpp lines 327 -> 169.

```cpp
// SoundStreamer.cpp (target, not compiled): a NON_MATCHING draft with the prose R5.5-018 keeps for unmatched code
// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SoundStreamer.h"
#include "Libs/BeepLib/include/BeepLib.h"

#ifdef NON_MATCHING
// Why not matched: objdiff 100.0, but Play (0x000D9104) is not in the matched set (its pin is off, D115, R518),
// so relink cannot resolve this call by name. Matches once Play's pin can be lifted.
// FUNCTION: USA 0x000D9519
// PROTOTYPE: PREVIEW 0x004C4ACE near-identical
bool SoundStreamer::Set(const SwampString& fname, unsigned int flags)
{
    ...
    if (flags & PLAYNOW) {
        Play();
    } else if (flags & PRELOAD) {
        _active = true;
    }
    return true;
}
#endif
```
The matched functions carry no prose: the `FUNCTION:`/`PROTOTYPE:` lines and the gate say all there is (R5.5-018).

## What the T2 units showed on the target's open points (for the 6.2 sitting, T3)
1. `UNIT` line: all three copy units.toml exactly; nothing in the pass read or needed them.
2. One `NAMES` line: the .cpp files keep 7 (SwampQuat), 9 (FanHurricane) and 11 (SoundStreamer) `NAME:` tags; every
   one says `proto-pdb:default.pdb`, plus SoundStreamer's one `src proto-pdb` comment tag. A file line would carry all.
3. src-rooted includes: the .cpp files now have 4 (SwampQuat), 15 (FanHurricane) and 12 (SoundStreamer) `#include` lines, through
   `../` ladders up to four deep; `../../../include/xdk/` shows the ladder at its worst. No header added here uses
   `__FILE__`, so a `/I src` switch moves no string in these units (FanHurricane's `__FILE__` text is a literal).
4. `PROTOTYPE: PREVIEW`: unchanged; nothing in the pass argued for `FUNCTION: PREVIEW`.
5. `!FAKE` rewording: 4 of 13 constructs left by trial (SwampQuat 2, SoundStreamer 2); the 9 kept are 6 dummy-local
   x87 forms, a stand-in local, a retail `__FILE__` literal and a scaffold. Each kept line's text could not be
   touched (fake-diff); Normalize's now-stale score (50.73) shows why a text-only edit path is wanted.
6. Scaffold removal: FanHurricane's `pin_emit_FanHurricaneMain_dtor` is not needed for emission (`??1`, `??_G`, ctor
   100.0 without it), as SearchlightBeam's; same blockers (emitter row, header `FUNCTION:` lines).
7. `NAME` on class lines: the new headers carry 1 per class or enum; covered by item 2.
New for the sitting: where SDK declarations live (`src/include/xdk/` here); the census counts `HEADER:` and
`Partial:` lines as uncited free-text comments (2 per header), which swamps the comment figure; header extension can
change a class's member access in the mangled name (FanHurricane's `SetState`), caught only at relink.

## The 6.2 close (T10.1): all five against the ruled standard
The step-by-step check is the table in `readability_standard.md` §9. The sections above are the record of each pass
as it was made; where they describe an older state, the code and this list are current:
- No unit has a `// UNIT:` line; each `.cpp` and own header has one `// NAMES:` line and src-rooted includes (T5-T8).
- SearchlightBeam: the scaffold is gone and `~FogZone`'s FUNCTION line is in `FogZone.h` (T9); the `!FAKE` line on
  Update's Quaternion product carries its trial and a `Stands in for:` line (T10.1).
- FanHurricane: `pin_emit_FanHurricaneMain_dtor` is gone; the `??_G`/`??1` FUNCTION lines sit on the class in
  `FanHurricane.h`, as its target snippet above shows (T10.1).
- SoundStreamer: the `extern "C"` DirectSound declarations are in `src/include/xdk/dsound.h`; both `xdk/` headers
  carry a NAMES line (T10.1).
- Whammy: its 5 scaffolds stay (needed: no matched ctor odr-uses those dtors); `_effect` comments cite the PDB.
- Rules: D144 (NAMES line), D145 (comments), D146 (parameter names), D147 (the standard and its rollout).
