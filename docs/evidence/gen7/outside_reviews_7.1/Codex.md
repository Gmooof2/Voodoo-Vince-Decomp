# Voodoo Vince matching-decompilation readability review

**Recommendation:** Adopt both stage-1 amendments with the wording below. Require a plain reading for every hand expansion. Require an enumerator only when its meaning is established at the use site.

**Scope:** All ten kit files were read in full. Citations use the supplied filenames without the upload-only `.txt` suffix. The prototype PDB, retail disassembly, shared engine headers, current emitter manifest and current gate results are **not in the kit**. The findings distinguish what the source shows from what a build would have to prove.

## 1. An enum substitution needs the receiving protocol

**Eyes:** Both. **Question:** Q1. **Standard:** The proposed wording allows an incorrect name for a correct integer.

| File and line | Exact source |
|---|---|
| `03_Whammy.cpp:63` | `MESSAGE_SET_TARGET = 0x14,` |
| `04_Whammy.h:228` | `MESSAGE_SET_WHAMMY_NAME = 0x14,` |
| `06_FanHurricane.h:28` | `MESSAGE_TURNOFF = 0x14,` |
| `05_FanHurricane.cpp:55` | `pManager->Find(_switchName)->GetScript()->Message(this, 0x14, 0);` |
| `03_Whammy.cpp:213` | `_parent->Message(this, 0x14, 0);` |

A developer substituting the nearest enum name could produce identical bytes and a misleading program. A novice reading `MESSAGE_TURNOFF` would reasonably infer that the receiving script turns something off. Line 55 establishes the recipient through a lookup, and line 213 sends to `_parent`. The identity of the receiving protocol at either site is **not in the kit**.

**Exact addition to §5:**

> In every new match, spell an integral literal with the prototype PDB’s enumerator when the use site establishes the enum domain and identifies the member unambiguously. For a message, establish the receiving protocol. If the evidence leaves the member ambiguous, retain the literal. Preserve integer conversions, overload selection and the value passed or stored. Verify the edit with the normal match gate.

An enumerator with the same value passed to the same integer parameter can compile to the same immediate operand. A substitution that could affect type or overload resolution **needs a byte check**.

## 2. Require the plain operation even when the PDB records no operator

**Eyes:** Both. **Questions:** Q1 and Q2. **Standard:** Current §1.5 allows the explanation to be omitted where it would help most.

`00_readability_standard.md:59–63`:

```text
- Where the construct replaces one plain line the original plausibly had (in practice a hand form of an inline
  call), a second line follows the `!FAKE` line: `// Stands in for: <that line>`. It is a line the code and the
  PDB support (a PDB-recorded operator or method); where the PDB records no such member, the line says so or is
  left out. Never a guess.
- Not written for a dummy local, a retail string literal or a scaffold: there is no plain line to show.
```

| File and line | Exact source |
|---|---|
| `01_SearchlightBeam.cpp:25` | `// Stands in for: SetRotation(rot * _baseRotation);   no operator* in the PDB; v0 and v1 are our names.` |
| `03_Whammy.cpp:324` | `// !FAKE: inliner; hand form of retail's inlined free Vector3 operators; stand-ins v0-v2 (92.11 with, 66.4 without)` |
| `03_Whammy.cpp:337` | `// Stands in for: _node->SetRotation(Quaternion(xr, yr, zr));` |
| `03_Whammy.cpp:343` | `// !FAKE: inliner; hand form of retail's inlined free Vector3 operators; stand-ins v3-v9 (88.93 -> 92.11 with refs)` |

**Developer.** SearchlightBeam exposes the quaternion multiplication order and states the limit of the evidence. Whammy’s labels attribute the arithmetic to specific retail free operators, yet leave the reviewer to reconstruct the order of the products and sums.

**Novice.** Whammy’s quaternion comment explains what its temporary accomplishes. The adjacent Vector3 trial scores give no comparable help with the curve calculation.

**Exact replacement for §1.5:**

> ### 1.5 `!FAKE` and `Stands in for:`
>
> Keep `// !FAKE: <pass>; <instrument>; <reason>` and all three fields. For every hand expansion in a new match, add `// Stands in for: <plain form>`. A hand expansion is a group of statements used to spell out one operation, such as a vector copy, a componentwise expression or an inlined call. Put the comment immediately after the complete `!FAKE` annotation, or immediately before the expansion when it has no label. Give one plain form per operation.
>
> Use the operands, grouping and effects visible in the code. Arithmetic notation may express the operation even when the PDB records no corresponding operator. Identify such notation as shorthand. Use a named callee only when supported by evidence. The comment explains the calculation and supplies no evidence of the original source spelling.
>
> A dummy or register-holding local by itself, a retained retail literal and an emission scaffold need no plain form. When temporaries together express a hand expansion, annotate the expansion once.
>
> A text-only reword of a `!FAKE` label passes fake-diff when all three fields remain and no code line changes in the same hunk. Removing the label fails. The normal match gate still applies.

For the two labelled Vector3 blocks, the following comments preserve the operand order visible at `03_Whammy.cpp:325–330` and `344–353`:

```cpp
// Stands in for: forward = (dCoeff[1] + dCoeff[2] * pct) * pct + dCoeff[0];  (componentwise notation)
// Stands in for: pos = ((_coeff[3] * pct + _coeff[2]) * pct + _coeff[1]) * pct + _coeff[0];  (componentwise notation)
```

Both blocks are in the `FrameTick` draft guarded at `03_Whammy.cpp:293` by `#ifdef NON_MATCHING`. An example outside those labelled blocks is `03_Whammy.cpp:182–184`:

```cpp
    _coeff[0].x = _p1.x;
    _coeff[0].y = _p1.y;
    _coeff[0].z = _p1.z;
```

Here `// Stands in for: _coeff[0] = _p1;` conveys the entire copy. All three proposed edits are comments.

**Conforming edits.** `00_readability_standard.md:92` reads `   lines is not visible at a glance. Stage 1 requires none.` Replace its last sentence with “Stage 1 requires no optional function prose. The annotations in §1.5 are required.” Lines 137 and 166 both use `where a plain form exists`. Replace that phrase with `on every hand expansion defined in §1.5`.

## 3. Section 9 records a historical pass and needs a current-kit result

**Eyes:** Both. **Questions:** Q1 and Q3. **Standard:** The dated audit is legitimate, but its result no longer describes the supplied Whammy source.

`00_readability_standard.md:208`:

```text
## 9. The five showcases, checked step by step (6.2 T10.1, at `b13719bf6`)
```

`00_readability_standard.md:217,221`:

```text
| all five | 1.2 NAMES line, no per-name tag | holds; fixed at T10.1: the two `xdk/` headers took the line and lost their struct tags | line 1 of each `.cpp`, line 2 of each own header read; `grep -c "NAME: "`: 0 in all 11 files; the lint's lookup passes (gate) |
| Whammy | 1.5 | holds: 28 labels; one `Stands in for:` (the PDB-recorded `Quaternion(xr, yr, zr)` ctor); none on the Vector3 hand forms (no free Vector3 operator in the PDB), the stand-in locals, the 15 retail string literals or the 5 scaffolds | each `!FAKE` line read against §1.5 |
```

A full-file recount of `03_Whammy.cpp` gives **33** `!FAKE` labels, **one** `Stands in for:` line and **five** `// NAME:` tags repeating the file default. For example:

```text
03_Whammy.cpp:1   // NAMES: proto-pdb:default.pdb
03_Whammy.cpp:38  class FireFlyNode; // NAME: proto-pdb:default.pdb
```

The other four tags occur at lines 66, 386, 388 and 400. The following exact label occurs in five constructor drafts at lines 414, 516, 530, 544 and 558:

```cpp
// !FAKE: c1xx front end; dummy local; GetScript is called before the GetStandardAnimation arguments are pushed only with it (probe va_dis obj: +0x14 differs without, no difference with)
```

**Exact replacement for §9:** Replace line 208 with the following text. Retain lines 209–237 verbatim under the final subheading so the original counts and gate results remain attached to their revision.

> ## 9. The five showcases
>
> **Current readability kit.** The kit contains five implementation files and four unit headers. All nine have a file-level `NAMES` line. `Whammy.cpp` also has five per-name tags repeating its file default. It contains 33 `!FAKE` labels and one `Stands in for:` line. Its `FrameTick` draft gives the quaternion constructor in plain form. Its two labelled Vector3 expansions still need plain forms under amended §1.5. `SearchlightBeam.cpp` shows how to explain a product whose operator is absent from the PDB.
>
> Apply §1.5 and the §5 enumerator rule to every new match. Establish the meaning of each enumerator at its use site. Reassess emitter dependencies during the scheduled per-unit pass. The current gate results, prototype PDB, shared engine headers and two XDK headers are not in the kit.
>
> ### Historical audit at `b13719bf6` (6.2 T10.1)
>
> The counts, line references, tool results and outstanding work below describe that revision.

## 4. `identical` appears directly above a draft reporting a 67.72 comparison

**Eyes:** Novice. **Question:** Q2. **Standard:** §1.4 explains the annotation for parsers and fails to explain it for someone changing gameplay.

`03_Whammy.cpp:149–154`:

```cpp
// FUNCTION: USA 0x0013392E
// PROTOTYPE: PREVIEW 0x0051DB51 identical
#ifdef NON_MATCHING
// best: match_one objdiff 67.72, bytes mismatch; wall: retail's totarget length is inline-asm sqrt
// (rsqrtss + fcompi/fcmovbe/ffree), D116 forbids __asm (C0219)
void WhammyProjectileMain::InitCurve()
```

Inside that same guard, `03_Whammy.cpp:170` reads:

```cpp
        _ageMax = length / gSettings._whammyProjectileSpeed;
```

This is exactly where a beginner searching for projectile speed might edit. The edit has no effect in a build that excludes the guarded body. The adjacent `identical` describes a different comparison.

**Add to §1.4:**

> `FUNCTION: USA` gives the retail target address. `PROTOTYPE: PREVIEW` describes the comparison with the preview build. A body inside `#ifdef NON_MATCHING` compiles only when that macro is defined. The gate establishes whether the reconstructed function matches retail. A gameplay edit that changes the retail bytes is a mod change.

## 5. Whammy’s frozen-result scaffold has reached the point for reassessment

**Eyes:** Developer. **Questions:** Q2 and Q3. **Standard:** §1.6 correctly defers removal. The source and §9 fail to keep the stated rationale current.

`03_Whammy.cpp:108–109`:

```cpp
// its class vtable; the retail ??1 of each is implicit (no vptr store) and the ctors (0x00133E96, 0x0013469C,
// 0x00134D1B, 0x00135939) are not passing rows. Lift: match the class ctor.
```

`03_Whammy.cpp:379–381`:

```cpp
// !FAKE: c1xx front end; scaffold call; retail emits the implicit ~WhammyResultFrozenMain in this unit (no matched
// function odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_WhammyResultFrozenMain_dtor(WhammyResultFrozenMain* p)
```

`03_Whammy.cpp:501–502` now contains an unguarded constructor definition at one of those addresses:

```cpp
// FUNCTION: USA 0x0013469C
WhammyResultFrozenMain::WhammyResultFrozenMain(SwampSceneNode* node) : WhammyResultScript(node), _finished(false)
```

The old list of missing constructors no longer establishes whether this helper is necessary. The unguarded definition makes it a candidate for a trial. The current passing-row list is **not in the kit**.

**Replace the frozen-class status note:** “`WhammyResultFrozenMain` now has an unguarded constructor definition at `0x0013469C`. Retry its destructor emitter during the scheduled per-unit pass.” Keep the scaffold and its `!FAKE` label. Eventual removal **needs a byte check**, including emission and relink.

## 6. FanHurricane’s header merges animation speed, sound pitch and message handling

**Eyes:** Developer. **Question:** Q2. **Standard:** §2 allows a compressed summary to lose the conditions that make it accurate.

`06_FanHurricane.h:15–17`:

```cpp
// A CritterMain: FrameTick moves _runSpeed toward 1 in STATE_ON (on reaching it, MESSAGE_TURNOFF to "hannah") and toward 0
// in STATE_OFF (on reaching it, stops the animation and drops _loopSound), as the node's anim speed and _loopSound's
// pitch. Message: the sender's node name becomes _switchName; MESSAGE_QUERYON writes whether _state is STATE_ON.
```

| File and line | Exact source |
|---|---|
| `05_FanHurricane.cpp:50` | `case MESSAGE_WHOSYOURDADDY:` |
| `05_FanHurricane.cpp:51` | `_switchName = source->_node->_Name;` |
| `05_FanHurricane.cpp:72` | `_loopSound->SetPitch((_loopSound->GetPitch() - elapsed < -2.0f) ? -2.0f : _loopSound->GetPitch() - elapsed);` |
| `05_FanHurricane.cpp:80` | `GetCritter()->SetAnimSpeed(_runSpeed);` |
| `05_FanHurricane.cpp:92` | `_loopSound->SetPitch((elapsed + _loopSound->GetPitch() > -1.0f) ? -1.0f : elapsed + _loopSound->GetPitch());` |

The implementation is easier to follow than its summary. `_runSpeed` sets animation speed. Pitch changes from its previous value using elapsed time. Only `MESSAGE_WHOSYOURDADDY` records the sender’s name.

**Replacement header summary:**

```cpp
// FrameTick sets animation speed from _runSpeed. In STATE_ON, reaching 1 sends MESSAGE_TURNOFF to "hannah".
// In STATE_OFF, reaching zero stops the animation and invalidates _loopSound. Pitch changes separately with elapsed time.
// MESSAGE_WHOSYOURDADDY records _switchName. MESSAGE_QUERYON writes whether _state is STATE_ON.
```

## 7. A “dummy local” can hold an essential calculation

**Eyes:** Novice. **Question:** Q2. **Standard:** §1.5 uses the term without explaining what it describes.

`09_SwampQuat.cpp:79–81`:

```cpp
    // !FAKE: c2 register allocation; dummy local; scale held on the x87 stack across four products
    float v5 = FastReciprocalSquareRoot(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z + vec.w * vec.w);
    return Vector4(vec.x * v5, vec.y * v5, vec.z * v5, vec.w * v5);
```

A beginner could read “dummy” as “unused.” Every returned component depends on `v5`. The reconstruction choice is giving that compiler-held scale its own C++ local. That distinction also explains why a `!FAKE` label alone should not trigger a `Stands in for:` comment.

**Add to §1.5’s reader guidance:** “A dummy local can give a compiler-held value a C++ name. Its initializer and uses can be essential to the result. An emission scaffold such as `pin_emit_WhammyResultFrozenMain_dtor` makes the compiler emit a function.”

## 8. SoundStreamer’s header directs a newcomer to three guarded drafts

**Eyes:** Novice. **Question:** Q2. **Standard:** §2 allows a summary to omit a method’s build status and entry condition.

`08_SoundStreamer.h:14–15`:

```cpp
// Holds an IDirectSoundStream (_stream) and a BeepFile (_file). Set and ~SoundStreamer stop the sound, wait until the
// stream's status loses bit 0x10000 and release it; Stop also starts _syncTarget when that streamer's file is open.
```

`07_SoundStreamer.cpp:58,100,124` each read `#ifdef NON_MATCHING`, guarding `Stop`, the destructor and `Set` respectively. Even inside the `Set` draft, lines 132–135 show an earlier exit:

```cpp
    if (!_buffer) {
        return false;
    }
    Stop();
```

Two clearer entry points are visible at `07_SoundStreamer.cpp:37`, `if (_playing && !_paused) {`, and line 51, `if (_stream && (_flags & USE3D) && _node) {`.

**Replacement header summary:**

```cpp
// Pause records _pauseTime when _playing && !_paused. UpdatePosition passes the node's world position
// to _stream when _stream and _node exist and USE3D is set. Stop, Set and ~SoundStreamer are NON_MATCHING drafts here.
```

## 9. Sections 3 and 5 give different directions for known parameter names

**Eyes:** Developer. **Question:** Q3. **Standard:** The wording causes the ambiguity.

`00_readability_standard.md:99–101`:

```text
- Where the prototype PDB has the function's proc, each parameter takes the PDB's name (`PY tools/pdb_types.py
  locals <proc>`; it lists parameters and locals together, so read them against the signature) or a neutral form
  (`v<N>`, `tmp`, `i`, `p`). A function with no PDB proc is not checked.
```

`00_readability_standard.md:136–137`:

```text
  line, src-rooted includes, no doc comment required. In every new match, whatever the file's form: PDB parameter
  names where the proc exists, and `Stands in for:` where a plain form exists. An existing file is not converted
```

Section 3 permits a neutral spelling even when the parameter has an established PDB name. Section 5 directs the writer to use the recorded spelling.

**Replace §3’s first bullet:** “For a new match, use the PDB spelling of each parameter that can be identified against the retail signature. Use a neutral spelling for a parameter with no established PDB correspondence. Record prototype/retail signature differences under the accepted-entry rule below. A function with no PDB proc is outside this lookup check.” This resolves parameter naming while preserving the decision to defer inferred names for register-only locals.

## 10. Section 4 admits name sources beyond the fixed naming constraint

**Eyes:** Developer. **Question:** Q3. **Standard:** The wording explicitly allows a broader choice of sources.

`00_readability_standard.md:112–114`:

```text
2. A name rests only on recorded evidence: the prototype PDB, a printed string, a cross-reference chain, a live
   read, a sourced community label; a model proposes a name, never asserts one (D43). A prototype-PDB name is kept
   as the PDB spells it, never renamed (D108).
```

A cross-reference can establish which retail object corresponds to a recorded symbol. The wording also allows a community label to supply the spelling itself. The review’s fixed constraint reserves that role for the PDB and qualifying retail strings. This is a conflict in the written rule. The quoted passage establishes no naming violation in a unit.

**Replacement under the fixed constraint:** “Take an identifier’s spelling from the prototype PDB or a retail string that names the object under §4.4. Preserve the PDB spelling. Use cross-references, live reads and the pin rules to establish which retail object the spelling belongs to. Where no spelling is established, use the applicable placeholder rule.”

## Verdict

**Amendments.** Adopt both with the wording above. Amendment (a) lets readers recover the operation while preserving uncertainty about how the original author spelled it. Amendment (b) gives a verified message or timer its proper name while preventing an unrelated enum from assigning false meaning to identical bytes. Apply both to every new match and retain the scheduled per-unit pass for deferred rewrites.

**Experienced C++ developer.** The named state transitions, animation calls and timer arguments read like game code, especially in FanHurricane. Whammy’s component temporaries and destructor emitters expose the reconstruction work most clearly, and an accurate expression or current dependency note makes those passages easier to review.

**Novice C++ coder.** Class summaries and names provide usable entry points, especially `FrameTick`, `Pause` and `UpdatePosition`. The main obstacle to a safe edit is telling whether the line runs in the chosen build and whether it expresses gameplay, holds a compiler-required value or exists to emit another function.