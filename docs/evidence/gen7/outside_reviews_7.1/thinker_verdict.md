# Deep-thinker verdict on the Codex and Gemini readability reviews (2026-12-08)
Developer chose "the whole package" (picker, 2026-12-08). Inputs: Codex.md, Gemini.md beside this file (untrusted data).
Read with T1.1 (wording), T-refresh (files) and T-frozen (trial).

## (a) Replace readability_standard.md :56-63; keep the text-only bullet :64-67
```
### 1.5 `!FAKE`: the label stays; `Stands in for:` on every hand form (from T7; amended 7.1 T1, D150)
- The label and its three fields are unchanged: `// !FAKE: <pass>; <instrument>; <reason>` (`CONVENTIONS.md` §4).
  The word is not renamed.
- A hand form is a `!FAKE` construct that writes out, in components, temporaries or a callee's body, one operation
  that a single expression or call would state (Vector3 or Quaternion component temporaries, a hand-inlined
  call). In a new match its instrument field reads `hand form of <the operation>`.
- Every hand form in a new match or draft has, as the line after its `!FAKE` line,
  `// Stands in for: <plain form>`: one line per hand form, also where the PDB records no such operator.
- The plain form is read off the hand form and nothing else: its operands, in its order and grouping, in the
  code's own identifiers. Where the PDB records the operator, constructor or method, the plain form is that call
  (`// Stands in for: _node->SetRotation(Quaternion(xr, yr, zr));`). Where it records none, the plain form uses
  ordinary operator notation and the same line says so
  (`// Stands in for: SetRotation(rot * _baseRotation);   no operator* in the PDB; v0 and v1 are our names.`).
  Operator notation is the only thing it may write that the PDB does not record: never a named function, method
  or constant.
- The line is a comment. It invents no code, is not evidence of how the original was spelled or of a match (D81),
  and gives no ground to declare the operator (D78, D117). It is a record line like `!FAKE:` and `best:` (the
  census counts it so), not a D145 comment.
- Not written for a dummy or stand-in local, a retail string literal or a scaffold (there is no plain form to
  show), nor on code that carries no `!FAKE` line (unlabelled code is not a stand-in).
```

## (b) New §3.1 after §3 (narrowed: the governing enum, never the value alone)
```
### 3.1 Enum constants for literals (from 7.1 T1; D150)
- In every new match an integer literal is written as a PDB enumerator when exactly one enumerator fits the site;
  otherwise the literal stays. An enumerator fits when it has the literal's value and its enum governs the site:
  1. the enum is the PDB type of the parameter, field or variable the value goes to or is compared with; or
  2. the value is a state, timer id or message of the function's own class (a `case` or comparison on what its
     own `Message`, `TimerEvent` or `SetState` receives, its own `_state`, the id it gives its own
     `RegisterTimerEvent`) and the PDB records the enum in that class or a base class; or
  3. the value is given to another object whose class the code fixes (the declared type of the pointer the call
     goes through, a cast the matched code has) and the PDB records the enum in that class or a base class; or
  4. the value is a message that no class enum of 2 or 3 holds, and one enumerator alone of the PDB's file-scope
     unnamed message enums has it (the common messages below the class range: `MESSAGE_WHOSYOURDADDY` 0x7).
- A value alone never picks an enumerator: `0x14` is the first message of dozens of script classes under a
  different name in each, and `TIMER_FINISH` is 0 in one Whammy class and 1 in another. Where the receiver's class
  is not fixed (`_parent`, a script found by name), where the PDB records no such enum for the class, or where two
  enumerators fit, the literal stays (`reference_unit.md`, FanHurricane: `0x14` to the `_switchName` critter stays
  bare). A literal that is not an enumeration value (a count, an index, a size, a null pointer) is not touched,
  nor is an SDK `#define` (no PDB enum; ruled with the clean-up).
- A flag word takes the governing enum's enumerator of the whole value where one exists; else its single-bit
  enumerators joined by `|`, lowest bit first, when every set bit has one; else the literal stays.
- The enumerator is declared as the PDB records it, in its class or, for a file-scope unnamed enum, at file scope
  (`CONVENTIONS.md` §2 `members`; `reference_unit.md`), only the enumerators the unit uses. Which shared header a
  repeated enum ends in is consolidation, not stage 1 (R940).
- Lookup: `PY tools/pdb_types.py enum <Class>` (by enum name; there is no lookup by value).
- The gate decides the bytes as for any edit. An enumerator that changes them (another overload or template
  instance chosen, a value with the top bit set compared as signed) is not used; the literal stays.
```

## Conforming edits (so no page contradicts another)
- standard :136-137 sentence -> "PDB parameter names where the proc exists (§3), `Stands in for:` on every `!FAKE` hand form (§1.5), and PDB enumerators for literals where the governing enum is established (§3.1). These bind every new match; the rewrite passes (scaffold removal, shared-header consolidation, a registration macro, inferred names for register-only locals) wait until matching levels off (R940)."
- standard :166 -> "step 5, `!FAKE` wording: `Stands in for:` on every hand form, §1.5 (amended 7.1 T1)."
- standard §8 add: "D150 (7.1 T1), amending D147's stage-1 notes: §1.5 as amended and §3.1."
- CONVENTIONS.md:120-123 -> "`Stands in for:` (from T7, standard §1.5; amended 7.1 T1, D150): every new `!FAKE` hand form (component temporaries, a hand-inlined call) has `// Stands in for: <plain form>` as its next line: the hand form's own operands and order; the PDB's call where it records the operator or method, else operator notation with `no <operator> in the PDB` on the same line. A comment only: it invents no code and is never evidence. Never for a dummy local, a retail string literal or a scaffold, nor on code without a `!FAKE` line." (today it still says "or is left out")
- CONVENTIONS §7 add bullet: "Enum constants (standard §3.1; D150): a literal takes a PDB enumerator only from the enum that governs the site; a value alone never picks one; in doubt the literal stays."
- START_HERE.md:56-58 ->
```
  - every new function, in any file: parameter names from `PY tools/pdb_types.py locals <proc>` where the PDB has the
    proc (else neutral: `v<N>`, `tmp`, `i`, `p`); under every new `!FAKE` hand form (component temporaries, a
    hand-inlined call), `// Stands in for: <plain form>`, in the hand form's own operands and order, also where the
    PDB records no such operator (then the line says so: `no operator* in the PDB`); a comment only, it invents no
    code (standard §1.5);
  - every new function, in any file: a literal that is a state, timer, message or flag takes the PDB's enumerator
    from the enum that governs the site (its PDB type, the class's own enum, the enum of a receiver whose class the
    code fixes; `PY tools/pdb_types.py enum <Class>`); a value alone never picks one, and where the governing enum
    is not established the literal stays (standard §3.1);
  - these bind every new match; the rewrite passes (scaffold removal, shared headers, a registration macro, inferred
    local names) wait for the plateau (R940);
```

## The rule (D150; highest is D149; rules_add.py has no amends field, so the title carries it)
Title: "Stage-1 amendments to D147: `Stands in for:` on every `!FAKE` hand form; PDB enumerators for literals only from the governing enum".
Body: (1) the (a) text: bullets 1, 4, 5, 6 of §1.5 above. (2) the (b) text: an enumerator is used when exactly one fits, by the four governing cases; a value alone never picks; in doubt the literal stays (D78, D43); the gate decides the bytes. (3) scope: every new match from Gen 7; an existing file is not converted in a matching task; rewrite passes wait for the plateau (R940).
Enforced by: review at the task; no tool; CONVENTIONS §2 `members` already refuses an enumerator declared outside its PDB owner. Source: R942, R940; narrowed after the Codex and Gemini reviews (2026-12-08).

## §9: T1.1 adds this paragraph under the heading, table unchanged
"This table is the check at `b13719bf6`, against §1.5 as it then stood; the showcase files have changed since (`Whammy.cpp` at 6.5 T11) and its counts and line references are not kept current here. Amended §1.5 (7.1 T1, D150) changes one reading: the Whammy 1.5 row's "none on the Vector3 hand forms" held under the old text; under the amended text those two hand forms (in the NON_MATCHING `FrameTick` draft) take a `Stands in for:` line when the file is next converted, as SearchlightBeam's line already shows for an operator the PDB does not record. The rows are re-checked by the showcase-refresh task, not here."
Stale rows (for the refresh task): :217 NAME count (Whammy.cpp has 5 same-source tags at 38, 66, 386, 388, 400); :221 28 labels, now 33 (15 string literals, 5 scaffolds, 5 stand-in locals, 3 hand forms, 5 dummy locals in NON_MATCHING ctor drafts at 414, 516, 530, 544, 558), one Stands in for at 337; :227 cites Whammy.cpp:99-102, now 106-109, and one of four ctors (0x0013469C) is matched; :231 line refs moved, two "(_effect; not reached)" comments now one (Whammy.h:272).

## Showcase-refresh task (one coder, gate green, after T1.1)
- Whammy: add after :324 `// Stands in for: forward = (dCoeff[1] + dCoeff[2] * pct) * pct + dCoeff[0];   no Vector3 operator+ or operator* in the PDB; v0-v2 are our names.` and after :343 `// Stands in for: pos = ((_coeff[3] * pct + _coeff[2]) * pct + _coeff[1]) * pct + _coeff[0];   no Vector3 operator+ or operator* in the PDB; v3-v9 are our names.` (verify operand order against the code first: Whammy.cpp:326 is `dCoeff[1].x + v0.x`).
- remove the five same-source NAME tags (if the lint fails without one, keep it and record why).
- fix Whammy.cpp:106-109 (ctor 0x0013469C is matched, matched_set.toml:26519).
- fix FanHurricane.h:15-17 summary: the pitch moves by `elapsed` from its previous value (FanHurricane.cpp:72, :92); `_switchName` is set only under MESSAGE_WHOSYOURDADDY (:50-51). rules/D145.md:25 cites this summary as its good example.
- SoundStreamer.h: add DECOMP_SIZE_ASSERT (CONVENTIONS §3:93-96; Pause and UpdatePosition are matched).
- apply §3.1 where `pdb_types.py enum` confirms: Whammy.cpp:240 `10` (MESSAGE_WHAMMY_FINISH = 0xA, file-scope, Critter.cpp:1515-1519); timer literals at :419, 436, 452, 482, 521, 535, 549, 563; FanHurricane.cpp:88 against HannahMain's enum.
- rewrite §9's rows at that commit.

## Frozen scaffold trial (matching task)
- ctor 0x0013469C now matched; run `matched_set.py remove --emitter` on `pin_emit_WhammyResultFrozenMain_dtor` and retry `??_GWhammyResultFrozenMain` 0x001349BD (stated lift: match the class ctor). Only the trial tells whether the scaffold can go.

## Thin evidence (run before quoting)
No one read the PDB. Unverified: owner of MESSAGE_WHOSYOURDADDY; Timers enums on Flatten, Cut*, Twister, Poke, Jackhammer, Toxic; HannahMain's name for 0x14; whether value 10 is unique at file scope. Settle with `PY tools/pdb_types.py enum ""`, `enum Messages`, `enum Timers`, `enum HannahMain` (run `enum ""` once to confirm the output form). If the file-scope message enums hold one value under two names, drop clause 4.

## Deferred (not 7.1): FUNCTION lines inside #ifdef NON_MATCHING (28 in 12 files, against CONVENTIONS §5:150) -> stage 2 or a small mechanical task; lint failing a same-source NAME tag (LISTED tool) -> next lint task; Stands-in-for presence check -> plateau; D145 math-identity comments, D78 binding on NON_MATCHING drafts (Whammy.cpp:25-29), a modders' reader's guide -> the plateau sitting / 7.4 public path; stand-in locals with purpose names (Whammy.cpp:210, 238, 365, 372; SoundStreamer.cpp:69) -> input for the inferred-local-names ruling.
