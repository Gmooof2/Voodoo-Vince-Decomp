# Voodoo Vince Matching Decompilation — Readability Standard & Showcase Audit

> [!NOTE]
> Scope: Full audit of [00_readability_standard.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt) and the five showcase units (`SearchlightBeam`, `Whammy`, `FanHurricane`, `SoundStreamer`, `SwampQuat`, files `01`–`09`). Files referenced by the standard or `#include` lines that were not attached (`CONVENTIONS.md`, `rules/D*.md`, `xdk/dsound.h`, `xdk/tWAVEFORMATEX.h`, `FogZone.h`, `SwampVector.h`, `CritterMain.h`, `config/*`) are marked **not in the kit**.

---

## Findings (Most Important First)

### 1. Amendment (b) ("any PDB enum constant for that value; bytes are identical") will mislabel polymorphic messages/flags and can alter MSVC 7.1 codegen

- **Quoted lines:**
  - [03_Whammy.cpp.txt:63](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L63):
    ```cpp
            MESSAGE_SET_TARGET = 0x14,
    ```
  - [04_Whammy.h.txt:228](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/04_Whammy.h.txt#L228):
    ```cpp
            MESSAGE_SET_WHAMMY_NAME = 0x14,
    ```
  - [06_FanHurricane.h.txt:28](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/06_FanHurricane.h.txt#L28):
    ```cpp
            MESSAGE_TURNOFF = 0x14,
    ```
  - [03_Whammy.cpp.txt:213](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L213) and [03_Whammy.cpp.txt:240](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L240):
    ```cpp
        _parent->Message(this, 0x14, 0);
        ...
        parent->Message(0, 10, 0);
    ```
  - [05_FanHurricane.cpp.txt:20-22](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/05_FanHurricane.cpp.txt#L20-L22) and [05_FanHurricane.cpp.txt:55](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/05_FanHurricane.cpp.txt#L55):
    ```cpp
    enum {
        MESSAGE_WHOSYOURDADDY = 0x7
    };
    ...
            pManager->Find(_switchName)->GetScript()->Message(this, 0x14, 0);
    ```
  - [03_Whammy.cpp.txt:419](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L419), [03_Whammy.cpp.txt:436](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L436), [03_Whammy.cpp.txt:498](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L498):
    ```cpp
            RegisterTimerEvent(0, 1.98f, false);
            ...
            RegisterTimerEvent(1, 1.98f, false);
            ...
            RegisterTimerEvent(TIMER_FINISH, 1.98f, false);
    ```
  - [03_Whammy.cpp.txt:789](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L789) vs [08_SoundStreamer.h.txt:24-28](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/08_SoundStreamer.h.txt#L24-L28):
    ```cpp
                _prop->_animTriggerFlags = 0x100;
    ```
    vs.
    ```cpp
            MUSIC_OVERLAY = 0x100,
            ...
            NOAUTOPAUSE = 0x1000,
            DEFAULT_FLAGS = 0x1004
    ```
  - [07_SoundStreamer.cpp.txt:42](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/07_SoundStreamer.cpp.txt#L42), [07_SoundStreamer.cpp.txt:53](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/07_SoundStreamer.cpp.txt#L53), [07_SoundStreamer.cpp.txt:65](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/07_SoundStreamer.cpp.txt#L65), [07_SoundStreamer.cpp.txt:113](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/07_SoundStreamer.cpp.txt#L113):
    ```cpp
                IDirectSoundStream_Pause(_stream, 1);
                ...
            _stream->SetPosition(pos.x, pos.y, pos.z, 1);
            ...
            IDirectSoundStream_FlushEx(_stream, 0, 1);
            ...
            } while (status & 0x10000);
    ```
- **Whose eyes:** `both`
  - **Experienced C++ developer:** Immediately recognizes that every `SwampScript` subclass starts its own `Messages` enum at `0x14` and its own `Timers` / `States` enum at `0`. Matching a literal by value alone would attach an unrelated class's enumerator to polymorphic calls (`_parent->Message(this, 0x14, 0)` or `Find(_switchName)->GetScript()->Message(this, 0x14, 0)`, whose target script definitions are not in the kit). Also knows that in Visual C++ .NET 2003 an enumerator has type `enum E` rather than `int`, which can change overload resolution, template argument deduction (`0` is a null-pointer constant; an enumerator equal to `0` is not), or signed/unsigned integer promotions — and sees `enum { MESSAGE_WHOSYOURDADDY = 0x7 };` at the top of `FanHurricane.cpp` as an ad-hoc file-local paste hiding which base class owns message `0x7`.
  - **Novice C++ coder:** Currently sees unexplained magic numbers (`0x14`, `10`, `0`, `1`, `0x100`, `0x10000`), yet substituting an unrelated `0x14` enum constant (such as `MESSAGE_SET_WHAMMY_NAME`) on `_parent->Message(...)` would actively mislead them about what message is sent and who receives it.
- **What is wrong:** The current standard **allows** raw literals and ad-hoc anonymous `.cpp` enums; Amendment (b) as drafted (`"A literal uses the PDB's enum constant wherever one exists for that value (bytes are identical)"`) conflicts with §0 and §4 line 1 (D78) unless tightened in four ways:
  1. **Governing enum only:** The PDB `enum` must govern that specific parameter, field, receiver class, or flag family. Where the receiver's concrete script class is unproved (`_parent` at `03_Whammy.cpp:213`, `parent` at `:240`, `_switchName` at `05_FanHurricane.cpp:55`), where the class defines no `Timers` enum in the PDB (`03_Whammy.cpp:419,436,452,482,521,535,549,563`; PDB records not in the kit), or where the constant is an XDK `#define` macro absent from PDB enums (`07_SoundStreamer.cpp:42,53,65,113,140`; `xdk/dsound.h` not in the kit), the literal must stay.
  2. **Bitmasks and composites:** Bitmask values need an explicit precedence rule between exact composite enumerators (`DEFAULT_FLAGS = 0x1004`) and bitwise ORs of single-bit flags (`SoundNode::LOOPED | SoundNode::USE3D` at [05_FanHurricane.cpp.txt:38](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/05_FanHurricane.cpp.txt#L38)).
  3. **Owner scope:** Enumerators must be declared in their PDB owner scope/header (like `VinceMain::MESSAGE_WHAMMY_CLEANUP` at [03_Whammy.cpp.txt:376](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L376)), never pasted into a `.cpp` as an anonymous `enum` (`05_FanHurricane.cpp:20-22`).
  4. **Gate verification:** Every literal-to-enum substitution **needs a byte check** under §0.
- **Question answered:** Question 1 (and Question 2).
- **Concrete fix:** Add **§1.8** to [00_readability_standard.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt) and cite it in **§5** Stage 1:
  ```markdown
  ### 1.8 Enum constants (from 7.1)
  - An integer literal uses a PDB enumerator when, and only when, the PDB records an `enum` that governs that
    specific parameter, field, state, timer, message receiver or flag word, and that `enum` holds an enumerator
    (or, for a flag word, an exact composite enumerator; otherwise a bitwise OR of single-bit enumerators) equal
    to the literal.
  - The `enum` is declared in its PDB owner scope (its class or header), never copied into a `.cpp` as an
    unscoped anonymous `enum`.
  - Where the governing type is unknown or polymorphic (for example `Message(...)` sent to `_parent` or a node
    looked up by runtime name whose concrete script class is unproved, or a class with no PDB `Timers` enum), or
    where the constant is a preprocessor `#define` absent from the PDB, the literal stays (D78).
  - If substituting the enumerator changes overload resolution, template deduction or generated bytes, the
    literal stays (§0).
  ```
  In **§5** ([00_readability_standard.md.txt:136-137](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L136-L137)), replace `"PDB parameter names where the proc exists, and Stands in for: where a plain form exists."` with:
  ```markdown
  PDB parameter names where the proc exists (§3), PDB enum constants where the governing enum exists (§1.8), and
  `Stands in for:` on every hand-expanded `!FAKE` form (§1.5).
  ```

---

### 2. Amendment (a) fixes a live self-contradiction in §1.5, but conflicts with §2 Clause 3 / §6 and leaves "hand-expanded form" open to dispute

- **Quoted lines:**
  - [00_readability_standard.md.txt:59-63](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L59-L63):
    ```markdown
    - Where the construct replaces one plain line the original plausibly had (in practice a hand form of an inline
      call), a second line follows the `!FAKE` line: `// Stands in for: <that line>`. It is a line the code and the
      PDB support (a PDB-recorded operator or method); where the PDB records no such member, the line says so or is
      left out. Never a guess.
    - Not written for a dummy local, a retail string literal or a scaffold: there is no plain line to show.
    ```
  - [00_readability_standard.md.txt:93-94](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L93-L94) and [00_readability_standard.md.txt:157](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L157):
    ```markdown
    3. Every clause of a comment is readable from the code beside it, in the code's own identifiers, or carries a
       `// src` locator. No intent, no hedge, no on-screen behaviour.
    ...
    - The census treats `HEADER:`, `Partial:` and `NAMES:` as annotation lines (T5).
    ```
  - [01_SearchlightBeam.cpp.txt:24-25](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/01_SearchlightBeam.cpp.txt#L24-L25):
    ```cpp
            // !FAKE: inliner; long-hand Quaternion product; no operator* in the PDB, five other forms tried (best 98.61)
            // Stands in for: SetRotation(rot * _baseRotation);   no operator* in the PDB; v0 and v1 are our names.
    ```
  - [03_Whammy.cpp.txt:324-330](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L324-L330), [03_Whammy.cpp.txt:336-337](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L336-L337), [03_Whammy.cpp.txt:343-354](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L343-L354):
    ```cpp
                // !FAKE: inliner; hand form of retail's inlined free Vector3 operators; stand-ins v0-v2 (92.11 with, 66.4 without)
                Vector3 v0(dCoeff[2].x * pct, dCoeff[2].y * pct, dCoeff[2].z * pct);
    ...
                // !FAKE: inliner; hand form of retail's inlined Quaternion(float, float, float); stand-in q; no before/after recorded
                // Stands in for: _node->SetRotation(Quaternion(xr, yr, zr));
    ...
                // !FAKE: inliner; hand form of retail's inlined free Vector3 operators; stand-ins v3-v9 (88.93 -> 92.11 with refs)
                Vector3 v3(_coeff[3].x * pct, _coeff[3].y * pct, _coeff[3].z * pct);
    ```
  - [03_Whammy.cpp.txt:182-194](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L182-L194) (unlabelled component assignments `_coeff[2].x = 3.0f * _p2.x - ...`) and [09_SwampQuat.cpp.txt:63](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/09_SwampQuat.cpp.txt#L63) (`// !FAKE: c2 x87 scheduling; dummy locals; v.Set(...) with ww first computes ww,z,y,x`).
- **Whose eyes:** `both`
  - **Experienced C++ developer:** Sees two opposite decisions under the same rule (`SearchlightBeam.cpp:25` writes `Stands in for:` despite no PDB `operator*`; `Whammy.cpp:324,343` omits it), and sees inconsistent `Stands in for:` formatting (pure C++ at `Whammy.cpp:337` vs C++ mixed with provenance notes at `SearchlightBeam.cpp:25`).
  - **Novice C++ coder:** Hits an opaque 11-line wall of `v3`–`v9` temporaries in `Whammy.cpp:344-354` without realizing it is just evaluating the cubic polynomial `pos = ((_coeff[3] * pct + _coeff[2]) * pct + _coeff[1]) * pct + _coeff[0];`.
- **What is wrong:** Current §1.5 **causes** `Whammy.cpp:324,343` to omit `Stands in for:` via `"the line says so or is left out"`. Amendment (a) fixes that, but needs tightening on three points:
  1. **Conflict with §2 Clause 3 & §6:** Unless `Stands in for:` is listed as an **annotation line** in §6:157, writing `rot * _baseRotation` or `dCoeff[2] * pct + dCoeff[1]` violates §2 Clause 3 (uses operators absent from both the file's identifiers and the PDB, so no `// src` locator exists). Also §1.5's `"plausibly"` conflicts with §2's `"No intent, no hedge"`.
  2. **Trigger boundary:** Without tying `Stands in for:` 1-to-1 to a canonical `!FAKE` `<instrument>` (`hand form`), coders will argue over unlabelled component math (`Whammy.cpp:182-194`) and math-method internals (`SwampQuat.cpp:63-71`).
  3. **Clean code format:** Provenance remarks (`no operator* in the PDB; v0 and v1 are our names`) belong on the `!FAKE` line, leaving `// Stands in for: <C++ statement>` purely C++.
- **Questions answered:** Question 1, Question 2, and Question 3.
- **Concrete fix:**
  1. In [00_readability_standard.md.txt:157](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L157), update the list to: ``The census treats `HEADER:`, `Partial:`, `NAMES:` and `Stands in for:` as annotation lines.``
  2. Add `Stands in for:` lines in [03_Whammy.cpp.txt:324](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L324) and [03_Whammy.cpp.txt:343](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L343) (comment-only; **bytes are identical**):
     - After `:324`: `// Stands in for: forward = (dCoeff[2] * pct + dCoeff[1]) * pct + dCoeff[0];`
     - After `:343`: `// Stands in for: pos = ((_coeff[3] * pct + _coeff[2]) * pct + _coeff[1]) * pct + _coeff[0];`
  3. **Exact replacement wording for §1.5** ([00_readability_standard.md.txt:56-67](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L56-L67)):
     ```markdown
     ### 1.5 `!FAKE`: the label stays; `Stands in for:` on every hand-expanded form (from T7; amended 7.1)
     - The label and its three semicolon-separated fields are unchanged: `// !FAKE: <pass>; <instrument>; <reason>`
       (`CONVENTIONS.md` §4). The word is not renamed.
     - `<instrument>` takes one of five canonical prefixes:
       - `hand form` — a statement or block written out in components or temporaries in place of a collapsed C++
         call, constructor or operator expression (for example `Vector3` component temporaries or a hand-inlined
         `Quaternion` product), excluding the body of the operator or math method that defines that operation itself;
       - `unrecorded local` — an ordinary C++ local variable the PDB omits (for example a cached call result or a
         member saved across a mutating call);
       - `codegen local` — a temporary introduced solely to steer evaluation order, register allocation or x87 stack
         scheduling;
       - `retail string literal` — a hardcoded `__FILE__` string (with `__LINE__`);
       - `scaffold call` — a `pin_emit_` function.
     - Every `!FAKE` line whose `<instrument>` starts with `hand form` is immediately followed by one annotation
       line: `// Stands in for: <plain C++ statement>`, even when the PDB records no operator or overload for that
       expression. The `Stands in for:` line contains only the equivalent C++ statement (comment-only, exempt from
       §2 clause 3, never match or type evidence); PDB absence notes and temporary names go in `<reason>` on the
       `!FAKE` line above it.
     - Never written on `unrecorded local`, `codegen local`, `retail string literal`, `scaffold call`, or code
       without a `!FAKE` label.
     - Text-only edits: an edit that changes only the text of a `!FAKE` line (with its three fields present) and/or
       its `Stands in for:` line, with no code line changed in the same hunk, passes fake-diff. Removing the `!FAKE`
       line still fails.
     ```

---

### 3. Section 9 of the standard is factually false or out of date on four rows — including five active §1.2 violations and an untried §1.6 scaffold in `Whammy.cpp`

- **Quoted lines:**
  - [00_readability_standard.md.txt:217](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L217):
    ```markdown
    | all five | 1.2 NAMES line, no per-name tag | holds; fixed at T10.1: the two `xdk/` headers took the line and lost their struct tags | line 1 of each `.cpp`, line 2 of each own header read; `grep -c "NAME: "`: 0 in all 11 files; the lint's lookup passes (gate) |
    ```
    Contradicted by five lines in [03_Whammy.cpp.txt:38](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L38), [03_Whammy.cpp.txt:66](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L66), [03_Whammy.cpp.txt:386-388](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L386-L388), [03_Whammy.cpp.txt:400](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L400):
    ```cpp
    class FireFlyNode; // NAME: proto-pdb:default.pdb
    ...
        enum Timers { // NAME: proto-pdb:default.pdb
    ...
    class MonsterMain : public CritterMain { // NAME: proto-pdb:default.pdb
    public:
        enum StandardAnimTypes { // NAME: proto-pdb:default.pdb
    ...
        enum StandardModelTypes { // NAME: proto-pdb:default.pdb
    ```
  - [00_readability_standard.md.txt:221](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L221):
    ```markdown
    | Whammy | 1.5 | holds: 28 labels; one `Stands in for:` (the PDB-recorded `Quaternion(xr, yr, zr)` ctor); none on the Vector3 hand forms (no free Vector3 operator in the PDB), the stand-in locals, the 15 retail string literals or the 5 scaffolds | each `!FAKE` line read against §1.5 |
    ```
    Contradicted by [03_Whammy.cpp.txt:414](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L414), `:516`, `:530`, `:544`, `:558` (**33** `!FAKE` labels total, not 28).
  - [00_readability_standard.md.txt:227](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L227):
    ```markdown
    | Whammy | 1.6 | kept, with the reason: its 5 scaffolds are needed. Four emit an implicit dtor no matched function odr-uses (those classes' ctors are not matched rows, Whammy.cpp:99-102); `pin_emit_WhammyResultScript_dtor` makes `??_G` inline `??1` as retail does. T9's removal case (a matched ctor odr-uses the dtor) does not apply; retry when a ctor matches | each scaffold's `!FAKE` text and its `[[emitter]]` reason read; no trial run |
    ```
    Contradicted by [03_Whammy.cpp.txt:501-502](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L501-L502) (`WhammyResultFrozenMain`'s ctor `0x0013469C` is now matched and unguarded!), which also falsifies stale comments at [03_Whammy.cpp.txt:108-109](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L108-L109) and [03_Whammy.cpp.txt:379-380](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L379-L380).
  - [00_readability_standard.md.txt:231](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L231):
    ```markdown
    | all five | 2 comments (D145) | holds; fixed at T10.1: Whammy's two `(_effect; not reached)` comments took their `// src proto-pdb` locator. Each own class has one summary of at most 3 lines (... Whammy's 16 in `Whammy.h` and 2 in the `.cpp` ...). Function comments only on NON_MATCHING or unmatched functions (Whammy.cpp:96-107, :145, :276; SoundStreamer's four drafts) | every free-text comment line listed by grep (annotation lines excluded) and read against the four clauses |
    ```
    Contradicted by [03_Whammy.cpp.txt:83](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L83) (now a declared field, leaving only one `(_effect; not reached)` at [04_Whammy.h.txt:272](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/04_Whammy.h.txt#L272)), [03_Whammy.cpp.txt:386](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L386) (`MonsterMain` has no summary), [03_Whammy.cpp.txt:103](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L103) (comment sits on a *matched* `FUNCTION` row, and cited line numbers shifted), [04_Whammy.h.txt:65-66](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/04_Whammy.h.txt#L65-L66) (and `:84, :103`, citing retail VAs `0x001338F3, 0x00133902` with no `// src` locator), and [07_SoundStreamer.cpp.txt:57](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/07_SoundStreamer.cpp.txt#L57) (`// callees/literals pinned 5.4 T25.c1` sits outside `#ifdef NON_MATCHING`, unexcused by §9:236).
- **Whose eyes:** `developer`
- **What is wrong:** `Whammy.cpp` was updated in `6.5 T11.c2` after §9's `b13719bf6` snapshot. Because `provenance_lint.py` (§1.2) does not reject redundant `// NAME:` tags whose source matches the file's `// NAMES:` line, five §1.2 violations landed with a green gate, and `pin_emit_WhammyResultFrozenMain_dtor` was never retried after `0x0013469C` matched.
- **Questions answered:** Question 3 and Question 1.
- **Concrete fix:**
  1. Remove the five redundant `// NAME: proto-pdb:default.pdb` tags in `03_Whammy.cpp`, add `// src` locators on `04_Whammy.h:65,84,103`, move `07_SoundStreamer.cpp:57` inside `#ifdef NON_MATCHING`, update stale comments at `03_Whammy.cpp:108,379` (all comment-only; **bytes are identical**), and teach `provenance_lint.py` to fail same-source `// NAME:` tags under `// NAMES:`.
  2. Run `matched_set.py remove --emitter` on `pin_emit_WhammyResultFrozenMain_dtor` ([03_Whammy.cpp.txt:379-384](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L379-L384); **needs a byte check**).
  3. **Exact replacement wording for §9** ([00_readability_standard.md.txt:208-237](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L208-L237)):
     ```markdown
     ## 9. The five showcases, checked step by step (updated for 7.1 amendments)
     Files per unit: SearchlightBeam (`.cpp`, `SearchlightBeam.h`), Whammy (`.cpp`, `Whammy.h`), SwampQuat (`.cpp`),
     FanHurricane (`.cpp`, `FanHurricane.h`), SoundStreamer (`.cpp`, `SoundStreamer.h`, `xdk/dsound.h`,
     `xdk/tWAVEFORMATEX.h`). Every row rests on a green gate run at the updating commit.

     | Unit | Step | Result | How it is checked |
     |---|---|---|---|
     | all five | 1.1 no UNIT line | holds | `grep -rl "// UNIT:"` across showcase files: 0 |
     | all five | 1.2 NAMES line, no same-source per-name tag | holds once `Whammy.cpp:38,66,386,388,400` drop `// NAME: proto-pdb:default.pdb` | line 1 of each `.cpp`, line 2 of each header; `provenance_lint.py` rejects `// NAME:` matching `// NAMES:` (`xdk/` headers not in the kit — verify at gate) |
     | all five | 1.3 includes from `src/` | holds | 0 relative quoted includes; `file-macro` passes |
     | all five | 1.4 `PROTOTYPE: PREVIEW` | holds (optional per `FUNCTION`; 1, 32, 6, 6 and 6 lines) | every preview line immediately follows its `// FUNCTION:` line and uses `PROTOTYPE: PREVIEW` |
     | SearchlightBeam | 1.5 `!FAKE`, `Stands in for:` | holds once provenance prose moves onto `!FAKE` (`SearchlightBeam.cpp:24-25`) | 1 `hand form` label, 1 pure-code `Stands in for:` line |
     | Whammy | 1.5 | holds once `Whammy.cpp:324,343` add `Stands in for:` and `<instrument>` prefixes normalize: 33 `!FAKE` labels — 3 `hand form` (each with `Stands in for:`), 5 `unrecorded/codegen local` + 5 `codegen local` in `NON_MATCHING` ctors, 15 `retail string literal`, 5 `scaffold call` (4 if `WhammyResultFrozenMain` emitter removes) | each `!FAKE` line read against §1.5 |
     | SwampQuat, FanHurricane, SoundStreamer | 1.5 | holds once `<instrument>` normalizes: SwampQuat 5 (`codegen local`), FanHurricane 1 (`retail string literal`), SoundStreamer 1 (`unrecorded local`) | each `!FAKE` line read against §1.5 |
     | SearchlightBeam, FanHurricane, SwampQuat, SoundStreamer | 1.6 scaffolds, header FUNCTION lines | holds (`FogZone.h` not in the kit — verify at gate; FanHurricane's two `FUNCTION` lines in `FanHurricane.h:18-19`; SwampQuat and SoundStreamer have 0 scaffolds) | `grep pin_emit_`: 0 |
     | Whammy | 1.6 | 4 scaffolds needed (`WhammyResultScript`, `WhammyProjectileMain`, `VinceWhammyMain`, `WhammyPropMain`); `pin_emit_WhammyResultFrozenMain_dtor` retried via `matched_set.py remove --emitter` now that `0x0013469C` matches (`Whammy.cpp:501`), kept only if trial fails | `matched_set.py` trial + gate |
     | SoundStreamer, Whammy | 1.7 SDK declarations | SoundStreamer DirectSound declarations in `xdk/dsound.h` (not in the kit — verify at gate); CRT declarations (`memset`, `_strnicmp`) follow §1.3/§1.7 | read + gate |
     | all five | 1.8 enum constants | holds where governing PDB enums are in scope (`UI`, `STATE_*`, `MESSAGE_*`, `TIMER_*`, `STANDARD_*`, `LOOPED \| USE3D`, `USE3D`, `NOTIFY`, `PLAYNOW`, `PRELOAD`); cross-script `0x14`/`10`, unenumerated timers `0`/`1` (`Whammy.cpp:213,240,419,436,452,482,521,535,549,563`, `FanHurricane.cpp:55`), `_animTriggerFlags = 0x100` (`Whammy.cpp:789`), and XDK `#define` literals (`SoundStreamer.cpp:42,53,65,113,140`) checked against PDB headers not in the kit and kept literal unless a governing PDB enum exists; `FanHurricane.cpp:20-22` moved to its PDB owner header | each integer literal checked against PDB owner scope + gate |
     | all five | 2 comments (D145) | holds once `Whammy.h:65,84,103` carry `// src` locators, `MonsterMain` moves to `MonsterMain.h`, and `SoundStreamer.cpp:57` moves inside `NON_MATCHING` | free-text comments checked against §2 |
     | all five | 3 parameter names (D146) | holds (`config/provenance_accepted.txt` not in the kit — verify at gate) | `params` check passes (gate) |
     ```

---

### 4. `#ifdef NON_MATCHING` mixes dead mismatch drafts with 100%-matched relink-blocked code, uses opaque ticket codes, and leaves missing class methods completely unnoted

- **Quoted lines:**
  - [03_Whammy.cpp.txt:149-154](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L149-L154) vs [03_Whammy.cpp.txt:409-412](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L409-L412):
    ```cpp
    // FUNCTION: USA 0x0013392E
    // PROTOTYPE: PREVIEW 0x0051DB51 identical
    #ifdef NON_MATCHING
    // best: match_one objdiff 67.72, bytes mismatch; wall: retail's totarget length is inline-asm sqrt
    ```
    vs.
    ```cpp
    // FUNCTION: USA 0x00134299
    #ifdef NON_MATCHING
    // best: match_one PASS 100 (6.5 T11.c2); gate relink REFUSED our ranges overlap at 0x001348F8: the ctor emits ??_7/??_E/??_G, whose retail copies are the ??_GVinceFlat fold (C0012 overlap class)
    ```
  - [07_SoundStreamer.cpp.txt:22-26](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/07_SoundStreamer.cpp.txt#L22-L26) vs [07_SoundStreamer.cpp.txt:57-62](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/07_SoundStreamer.cpp.txt#L57-L62):
    ```cpp
    // callees/literals pinned 5.4 T25.c1
    #ifdef NON_MATCHING
    // 5.5 T7.c5 D115 (R518): callee ?Play@SoundStreamer@@QAEXXZ 0x000D9104 pin disabled; relink cannot resolve the call by name; leaves the matched set
    // FUNCTION: USA 0x000D91A7
    ```
  - [04_Whammy.h.txt:193](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/04_Whammy.h.txt#L193), [04_Whammy.h.txt:235-236](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/04_Whammy.h.txt#L235-L236), [04_Whammy.h.txt:258](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/04_Whammy.h.txt#L258), and [08_SoundStreamer.h.txt:33](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/08_SoundStreamer.h.txt#L33), [08_SoundStreamer.h.txt:65](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/08_SoundStreamer.h.txt#L65): `WhammyResultBurstMain(SwampSceneNode* node);`, `VinceWhammyMain(SwampSceneNode* node);`, `virtual void InvalidateScript();`, `WhammyPropMain(SwampSceneNode* node);`, `void Play();`, `void CancelRequests();` (all declared — and called via `new` in matched `creationFunc`s at `03_Whammy.cpp:248,711,765,811` — with zero definition or comment in the `.cpp`).
- **Whose eyes:** `both`
  - **Experienced C++ developer:** Sees inconsistent `#ifdef NON_MATCHING` placement (below `// FUNCTION:` in `Whammy.cpp` and `SoundStreamer.cpp:22`, above `// FUNCTION:` at `SoundStreamer.cpp:58,100,124`), opaque internal ticket shorthand (`5.5 T7.c5 D115 (R518)`, `C0012 overlap class`, `masked 1`), and normal C++ ODR/linker expectations broken where matched functions construct classes whose constructors and vtable methods have no C++ definition.
  - **Novice C++ coder:** Has no warning in the source that `#ifdef NON_MATCHING` is **disabled** in the matched game build — so editing `1.98f` in `WhammyResultFlattenMain` (`03_Whammy.cpp:419`) or projectile arc height in `InitCurve` (`:165`) silently has no effect in-game while editing `1.98f` 17 lines lower in `WhammyResultCutHorizontalMain` (`:436`) works. Searching `SoundStreamer.cpp` for `Play()` or `Whammy.cpp` for `WhammyPropMain`'s constructor turns up nothing.
- **What is wrong:** The standard **causes** part of this (§2 allows cryptic tracker jargon in `NON_MATCHING` comments, normalized by §9:236) and **fails to prevent** inconsistent `#ifdef NON_MATCHING` nesting and silent omission of unmatched methods.
- **Questions answered:** Question 2 and Question 3.
- **Concrete fix:** (Comment and inactive-preprocessor ordering only; **bytes are identical**.)
  1. Place `// FUNCTION:` (and optional `// PROTOTYPE: PREVIEW`) consistently **above** `#ifdef NON_MATCHING`.
  2. Prefix `NON_MATCHING` notes with plain English before rule/task codes: `// NON_MATCHING (not compiled in matched build — byte mismatch, 67.7%): ...` vs `// NON_MATCHING (not compiled in matched build — body matches 100%, blocked by linker COMDAT overlap at 0x001348F8): ...`.
  3. Require a one-line `// Unmatched (linked from retail XBE): <Class::Method> (USA 0x<VA>)` placeholder in the `.cpp` for every header-declared method without a `.cpp` body.

---

### 5. Mid-`.cpp` definitions of shared engine classes (`MonsterMain`), engine functions (`BeepLib::Random`), and CRT `extern "C"` prototypes look decompiler-generated and create ODR traps

- **Quoted lines:**
  - [03_Whammy.cpp.txt:386-407](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L386-L407):
    ```cpp
    class MonsterMain : public CritterMain { // NAME: proto-pdb:default.pdb
    public:
        enum StandardAnimTypes { // NAME: proto-pdb:default.pdb
    ...
        ResourceHandle<AnimationResource> GetStandardAnimation(int);
        ResourceHandle<ModelResource> GetStandardModel(int);
    };
    ```
  - [03_Whammy.cpp.txt:23](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L23) and [03_Whammy.cpp.txt:31-36](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L31-L36):
    ```cpp
    extern "C" int __cdecl _strnicmp(const char*, const char*, unsigned int);
    ...
    namespace BeepLib {
    unsigned int Random();
    double RandomFloat(float min, float max);
    }

    void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z
    ```
  - Contrast [07_SoundStreamer.cpp.txt:13-16](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/07_SoundStreamer.cpp.txt#L13-L16) (`#include "Libs/BeepLib/include/BeepLib.h"` + `extern "C" void* __cdecl memset(...);`), [09_SwampQuat.cpp.txt:2](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/09_SwampQuat.cpp.txt#L2) and [09_SwampQuat.cpp.txt:7](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/09_SwampQuat.cpp.txt#L7) (`#include <math.h>` + `float FastReciprocalSquareRoot(float val);`), and [05_FanHurricane.cpp.txt:18](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/05_FanHurricane.cpp.txt#L18) (`void* operator new(...);`).
- **Whose eyes:** `both`
  - **Experienced C++ developer:** Defining a core engine class `class MonsterMain : public CritterMain` at line 386 of `Whammy.cpp` (with zero fields) is a severe One Definition Rule (ODR) hazard and a dead giveaway of single-TU decompilation, as are raw `extern "C" memset` / `_strnicmp` lines (while `SwampQuat.cpp:2` uses `#include <math.h>`) and inline `namespace BeepLib` declarations when `Libs/BeepLib/include/BeepLib.h` already exists.
  - **Novice C++ coder:** Cannot find `MonsterMain.h`, or finds `class MonsterMain` buried inside `Whammy.cpp` and assumes `MonsterMain` has no member variables — or edits that local definition and corrupts object layout in `Whammy.obj` alone.
- **What is wrong:** §1.7 bans inline XDK declarations in `.cpp` files, yet the standard **allows** inline CRT `extern "C"` prototypes (§9:229-230), **leaves CRT `<...>` includes unspecified** in §1.3, and **fails to prevent** inline redefinition of another unit's class (`MonsterMain`) inside a `.cpp`. (Note: ALREADY DECIDED defers "merging shared headers"; requiring shared classes not yet in a header to be placed in their own `// Partial:` header at Stage 1 rather than mid-`.cpp` **challenges a decision** only if that deferral was meant to permit mid-`.cpp` class definitions.)
- **Questions answered:** Question 2 and Question 3.
- **Concrete fix:** Specify in §1.3/§1.7 that (1) standard CRT functions use `<math.h>` / `<string.h>` unless the header changes bytes (**needs a byte check**), and (2) another unit's class (`MonsterMain`) or shared engine declarations (`BeepLib::Random`, debug `operator new`) live in `// Partial:` headers (`Apps/Vince/core/MonsterMain.h`, `Libs/BeepLib/include/BeepLib.h`, `include/decomp.h`), never mid-`.cpp` (non-inline declarations produce identical bytes; `#include` additions **need a byte check**).

---

### 6. `// !FAKE:` brands normal, load-bearing C++ local variables with the same warning tag as genuine compiler hacks

- **Quoted lines:**
  - [03_Whammy.cpp.txt:364-367](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L364-L367):
    ```cpp
            // !FAKE: provenance; stand-in local (the PDB lists none); trial 5.2 T14: not removable, cam is a Find call result used twice (test and call), inlining it repeats the call
            GameCam* cam = g_CameraManager->Find(_cameraName);
            if (cam)
                cam->SetShakeFactor(0.0f, -1.0f);
    ```
  - [03_Whammy.cpp.txt:237-240](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L237-L240):
    ```cpp
        // !FAKE: c1xx evaluation order; stand-in local (no PDB local); trial 5.2 T14: without it _parent loads after the InvalidateScript call and esi holds this instead of _parent
        SwampScript* parent = _parent;
        InvalidateScript();
        parent->Message(0, 10, 0);
    ```
  - [07_SoundStreamer.cpp.txt:67-69](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/07_SoundStreamer.cpp.txt#L67-L69):
    ```cpp
                // !FAKE: c2 register allocation; local; retail keeps _node in edi across both GetScript calls;
                // the proto PDB lists no such local
                SwampSceneNode* node = _node;
    ```
  - Contrast [09_SwampQuat.cpp.txt:91-98](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/09_SwampQuat.cpp.txt#L91-L98):
    ```cpp
        // !FAKE: c1xx front end; dummy locals; the PDB records no sin/cos locals (x87-held values)
        float v1 = sin(halfX), v2 = cos(halfX);
        ...
        v.x = v1 * (v6 * v4) - v2 * (v5 * v3);
    ```
- **Whose eyes:** `both`
  - **Experienced C++ developer:** Finds it unnatural to see completely idiomatic, necessary C++ (`GameCam* cam = Find(...); if (cam) cam->...`) stamped `!FAKE` merely because MSVC omitted a register-held local from the PDB, while in `SwampQuat.cpp` neutral names `v1`–`v8` look like raw Hex-Rays variables and visually collide with member `Quaternion::v` (`v.x = v1 * ...`). Also sees four inconsistent `<instrument>` spellings (`stand-in local`, `dummy local`, `dummy locals`, `local`).
  - **Novice C++ coder:** Interprets `!FAKE` as "fake compiler filler safe to clean up when modding." Rewriting `SwampScript* parent = _parent; InvalidateScript(); parent->Message(...)` to `InvalidateScript(); _parent->Message(...)` or inlining `cam` risks a use-after-invalidate crash or duplicate `Find()` call.
- **What is wrong:** Keeping `!FAKE` is a FIXED CONSTRAINT and deferring inferred names for register-only locals (`v1`–`v8`) is ALREADY DECIDED (so Stage 1 **causes** `v1`–`v8`), *but* §1.5 **fails to prevent** conflating semantically load-bearing locals (`cam`, `parent`) with pure register/scheduling levers (`MonsterMain* p` at `03_Whammy.cpp:415`).
- **Question answered:** Question 2.
- **Concrete fix:** Without renaming `!FAKE` or `v1`–`v8`, use the distinct `<instrument>` prefixes in Finding 2's §1.5 replacement — `unrecorded local` (with `(load-bearing)` noted in `<reason>` where inlining changes program semantics) vs `codegen local` — via text-only `!FAKE` updates (**bytes are identical**).

---

### 7. Rule D145 (§2 Comments) forces zero-value AST-parroting class summaries while banning high-value lifecycle, math, and unit explanations

- **Quoted lines:**
  - [00_readability_standard.md.txt:90-95](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L90-L95):
    ```markdown
    1. One summary of at most three lines on each of a unit's own classes, in its header, written at stage 2.
    2. A function gets a comment only when it is NON_MATCHING (what differs) or when a condition spread over several
       lines is not visible at a glance. Stage 1 requires none.
    3. Every clause of a comment is readable from the code beside it, in the code's own identifiers, or carries a
       `// src` locator. No intent, no hedge, no on-screen behaviour.
    ```
  - [04_Whammy.h.txt:26](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/04_Whammy.h.txt#L26) (and `:145, :160, :175, :190`):
    ```cpp
    // No override of its own; beyond WhammyResultScript it holds _animFlatten.
    ```
  - [05_FanHurricane.cpp.txt:39](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/05_FanHurricane.cpp.txt#L39) (`_loopSound->SetPitch(-2.0f);`), [01_SearchlightBeam.cpp.txt:13](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/01_SearchlightBeam.cpp.txt#L13) (`_Type = UI;`), and [09_SwampQuat.cpp.txt:56](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/09_SwampQuat.cpp.txt#L56), [09_SwampQuat.cpp.txt:86](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/09_SwampQuat.cpp.txt#L86) (`mtx.row[3].w = v4 + v3 + v2 + v1;` and `void Quaternion::Set(float xr, float yr, float zr)`).
- **Whose eyes:** `both`
  - **Experienced C++ developer:** Sees boilerplate noise comments in `Whammy.h` restating a 1-field class's sole field two lines above it, while genuinely non-obvious domain math — `UpdateCoefficients`'s cubic Hermite power-basis coefficients (`03_Whammy.cpp:182-194`), `Quaternion::Matrix`'s row-vector convention with `row[3].w = |q|^2` (`09_SwampQuat.cpp:56`), and `Quaternion::Set`'s Euler rotation order (`:86-99`) — goes undocumented.
  - **Novice C++ coder:** Lacks a file-level overview in `Whammy.h` showing how `VinceWhammyMain` -> `WhammyPropMain` -> `WhammyProjectileMain` -> `WhammyResult*Main` chain together, and gets no explanation of surprising domain values like negative audio pitch `-2.0f`..`-1.0f` (`SetPitch`'s unit scale is not in the kit), `_Type = UI` on a 3D sewer searchlight beam, or the `1.98f` fallback timer when `!_anim*.IsValid()`.
- **What is wrong:** The standard (§2, rule D145) directly **causes** both defects: mandating a comment on *every* class while forbidding anything not literally visible in adjacent identifiers makes every legal class summary redundant on trivial classes and bans mathematical or multi-class lifecycle notes.
- **Question answered:** Question 2.
- **Concrete fix:** Amend §2 (comment-only, **bytes are identical**; **challenges a decision** only if D145 is frozen):
  ```markdown
  1. At stage 2, a header carries one top-of-file overview (at most five lines) when a unit defines cooperating
     classes, plus at most three lines on any class whose matched methods have non-trivial state flow; trivial
     data-only or single-ctor subclasses need no class comment.
  2. A matched function gets a comment only for a multi-line condition or a closed-form mathematical identity
     (for example Hermite basis or Euler rotation order) provable directly from the expression.
  3. Every factual claim is verifiable from the unit's code, mathematical equivalence, or a `// src` locator.
     No guessed intent, no hedge, no unverified on-screen claim.
  ```

---

### 8. Orphan `// FUNCTION:` lines on redundant forward declarations and unlabelled multi-`FUNCTION` class headers obscure implicit destructors

- **Quoted lines:**
  - [03_Whammy.cpp.txt:97-105](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L97-L105):
    ```cpp
    // FUNCTION: USA 0x00133D9D
    // PROTOTYPE: PREVIEW 0x0051DFC0 identical
    class WhammyResultScript;

    // FUNCTION: USA 0x001349D9
    // PROTOTYPE: PREVIEW 0x0051E7EA identical
    // ??1WhammyResultFrozenMain: compiler-generated (implicit, no vptr store); emitted by pin_emit_WhammyResultFrozenMain_dtor
    class WhammyResultFrozenMain;
    ```
  - Contrast [03_Whammy.cpp.txt:135-141](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L135-L141) (no `// FUNCTION:` on `pin_emit_WhammyResultScript_dtor`) vs [03_Whammy.cpp.txt:282-289](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L282-L289) (`// FUNCTION: USA 0x00133F59` directly on `pin_emit_WhammyProjectileMain_dtor`), and [06_FanHurricane.h.txt:18-21](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/06_FanHurricane.h.txt#L18-L21):
    ```cpp
    // FUNCTION: USA 0x0002B4E8
    // FUNCTION: USA 0x0002B504
    // PROTOTYPE: PREVIEW 0x0041A028 identical
    class FanHurricaneMain : public CritterMain {
    ```
- **Whose eyes:** `both`
  - **Experienced C++ developer:** Sees pointless forward declarations `class WhammyResultScript;` and `class WhammyResultFrozenMain;` *after* `Whammy.h` has already defined both classes, two conflicting conventions inside `Whammy.cpp` for attaching `// FUNCTION:` to `pin_emit_` dtors, and no label at `:97-99` or `FanHurricane.h:18-19` identifying `??1` (`~Class`) vs `??_G` (scalar deleting destructor).
  - **Novice C++ coder:** Cannot tell what function `0x00133D9D` or `0x0002B4E8` is, and seeing `p->WhammyResultScript::~WhammyResultScript();` in `pin_emit_*` may mistake dead emitter scaffolds for runtime destructor hooks.
- **What is wrong:** §1.6 ([00_readability_standard.md.txt:70-77](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L70-L77)) **allows and fails to prevent** this: it defines where `// FUNCTION:` moves *after* a scaffold is removed, not while it stays, and never requires naming implicit symbols on class-attached `FUNCTION` lines.
- **Questions answered:** Question 2 and Question 3.
- **Concrete fix:** Specify in §1.6 that while a `pin_emit_` scaffold remains, its `// FUNCTION:` line sits directly on the `pin_emit_` function, never on a dummy forward declaration (delete `Whammy.cpp:97-105` and move `0x00133D9D` onto `:135` — **bytes are identical**), and when implicit-destructor `// FUNCTION:` lines sit on a class in a header (`FanHurricane.h:18-20`), require a one-line comment naming each VA (`~Class` vs scalar deleting dtor; **bytes are identical**).

---

### 9. Sixteen `static RegisterMe registerMe;` declarations lack out-of-class definitions, creating a silent startup-registration trap for modders

- **Quoted lines:**
  - [06_FanHurricane.h.txt:36-39](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/06_FanHurricane.h.txt#L36-L39) and [05_FanHurricane.cpp.txt:101-109](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/05_FanHurricane.cpp.txt#L101-L109):
    ```cpp
        struct RegisterMe {
            RegisterMe();
        };
        static RegisterMe registerMe;
    ...
        // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
        return new("d:\\beep\\apps\\vince\\scripts\\bayou\\hurricanehanna\\FanHurricane.h", 6) FanHurricaneMain(node);
    }

    // FUNCTION: USA 0x0002B7F4
    FanHurricaneMain::RegisterMe::RegisterMe()
    {
        SwampScriptManager::Instance().Add("FanHurricaneMain", creationFunc);
    }
    ```
  - Repeated 15 times across [03_Whammy.cpp.txt:569-579](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L569-L579) (and `:245-255, :270-280, :583-718, :762-772, :808-818`).
- **Whose eyes:** `both`
  - **Experienced C++ developer:** Recognizes an unrolled `DECLARE_SCRIPT` / `IMPLEMENT_SCRIPT` macro pair plus debug `new(__FILE__, __LINE__)`, and immediately spots that **none** of the 16 classes defines `Class::RegisterMe Class::registerMe;` out of class — so in standard C++, no static object is instantiated, no `.CRT$XCU` dynamic initializer (`_$E`) is emitted, and `RegisterMe()` never runs at startup unless retail's initializer table is preserved by relink.
  - **Novice C++ coder:** Copies `FanHurricaneMain` as a template for a new custom script: it compiles and links cleanly, **never registers at game startup**, and silently fails to spawn, while `"d:\\beep\\..."` and line numbers (`6`, `98`) look like fragile paths they must keep synchronized by hand.
- **What is wrong:** Deferring a registration macro is ALREADY DECIDED and §1.3 keeps retail `__FILE__` strings under `!FAKE` (so Stage 1 **causes** the unrolled boilerplate), *but* the standard **fails to prevent** confusion over the absent `Class::RegisterMe Class::registerMe;` static definition.
- **Question answered:** Question 2.
- **Concrete fix:** Add a one-line `// Unmatched: <Class>::registerMe static instance and dynamic initializer (linked from retail)` note (or `#ifdef NON_MATCHING` definition) until the unit's `_$E` dynamic initializer matches (an unguarded static definition emits `.CRT$XCU` code and **needs a byte check**; a comment or `NON_MATCHING` guard keeps matched **bytes identical**).

---

### 10. `Partial:` headers omit `DECOMP_SIZE_ASSERT` on `SoundStreamer` and use `char field_78[...]` in `WhammyPropMain` despite a proven PDB pointer field

- **Quoted lines:**
  - [08_SoundStreamer.h.txt:57](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/08_SoundStreamer.h.txt#L57) and [08_SoundStreamer.h.txt:63-66](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/08_SoundStreamer.h.txt#L63-L66):
    ```cpp
        char field_38[0xDC - 0x38];        // 0x38
    ...
        unsigned int _syncPacket;          // 0x134
    private:
        void CancelRequests();
    };
    ```
  - [04_Whammy.h.txt:272](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/04_Whammy.h.txt#L272) vs [03_Whammy.cpp.txt:38](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L38) and [03_Whammy.cpp.txt:83](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L83):
    ```cpp
        char field_78[0x7C - 0x78];        // 0x78 (_effect; not reached) // src proto-pdb:default.pdb WhammyPropMain::_effect
    ```
    vs.
    ```cpp
    class FireFlyNode;
    ...
        FireFlyNode* _effect;              // 0x4C
    ```
  - [00_readability_standard.md.txt:124](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L124):
    ```markdown
    5. With none of these, a placeholder from the retail address or offset (`function_`, `global_`, `field_`,
    ```
- **Whose eyes:** `both`
  - **Experienced C++ developer:** Sees Ghidra-style `char field_78[0x7C - 0x78]` padding for a member whose exact PDB name and 4-byte pointer type (`FireFlyNode* _effect`) are cited on the very same line — contradicting §4 line 5 ("With none of these...") — and notices `SoundStreamer.h` omits `DECOMP_SIZE_ASSERT` (present in `SearchlightBeam.h:23`, `Whammy.h:24`, `FanHurricane.h:48`).
  - **Novice C++ coder:** Adding or reordering a field on `SoundStreamer` triggers no compile-time `DECOMP_SIZE_ASSERT` error, allowing silent memory corruption when unmatched retail methods (`SoundStreamer::Play()`) access fixed offsets (`0xDC`, `0x134`).
- **What is wrong:** The standard **fails to require** `DECOMP_SIZE_ASSERT` on every own class of known size, and **contradicts itself** between §4 line 5 (`field_` used only when no evidence exists) and §6:154 / §9:231 (`field_78` used despite a PDB pointer field).
- **Questions answered:** Question 2 and Question 3.
- **Concrete fix:**
  1. Require `DECOMP_SIZE_ASSERT` in §1 on every own class of known PDB/retail size; add `#include "include/decomp.h"` and `DECOMP_SIZE_ASSERT(SoundStreamer, <PDB size>);` to `08_SoundStreamer.h` (compile-time check only, **bytes are identical**; exact PDB size ≥ `0x138` is not in the kit).
  2. Replace `04_Whammy.h:272` with forward-declared `class FireFlyNode;` and `FireFlyNode* _effect; // 0x78` (trivially destructible pointer; **bytes are identical**), reserving `char field_XX[...]` for unreached spans whose types are unknown or non-trivially constructed/destructed (`SoundStreamer.h:57` types at `0x38..0xDC` are not in the kit and would **need a byte check** on `~SoundStreamer()`).

---

### 11. §1.4 (`// PROTOTYPE: PREVIEW`) implies every matched function carries a second annotation line and leaves stacked `// FUNCTION:` headers ambiguous

- **Quoted lines:**
  - [00_readability_standard.md.txt:53-54](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L53-L54) and [00_readability_standard.md.txt:219](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L219):
    ```markdown
    The second annotation line stays `// PROTOTYPE: PREVIEW 0x<protoVA> <class>` (`CONVENTIONS.md` §1).
    ...
    | all five | 1.4 `PROTOTYPE: PREVIEW` | holds | every second annotation line reads `// PROTOTYPE: PREVIEW` (1, 32, 6, 6 and 6 lines); annotations layer (gate) |
    ```
  - [01_SearchlightBeam.cpp.txt:7-8](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/01_SearchlightBeam.cpp.txt#L7-L8), [03_Whammy.cpp.txt:651-652](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L651-L652) (28 of 67 `// FUNCTION:` sites across the five units omit `PROTOTYPE: PREVIEW`), and [06_FanHurricane.h.txt:18-20](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/06_FanHurricane.h.txt#L18-L20):
    ```cpp
    // FUNCTION: USA 0x0002B4E8
    // FUNCTION: USA 0x0002B504
    // PROTOTYPE: PREVIEW 0x0041A028 identical
    ```
- **Whose eyes:** `developer`
- **What is wrong:** §1.4 phrases the keyword rule as if every `// FUNCTION:` block has a second annotation line (`CONVENTIONS.md` §1 is not in the kit), and when multiple `// FUNCTION:` lines stack on one class (`FanHurricane.h:18-20`), line 19 is literally a second `FUNCTION` line and leaves ambiguous which VA `0x0041A028` previews.
- **Question answered:** Question 3.
- **Concrete fix:** Replace §1.4 ([00_readability_standard.md.txt:53-54](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L53-L54)) with:
  ```markdown
  Where a `// FUNCTION:` line carries an optional prototype-comparison line immediately below it (`CONVENTIONS.md`
  §1), that line stays `// PROTOTYPE: PREVIEW 0x<protoVA> <class>`. The keyword is never `FUNCTION`, and when
  multiple `// FUNCTION:` lines stack on one class declaration, any `PROTOTYPE: PREVIEW` line immediately follows
  the specific `// FUNCTION:` line it previews.
  ```

---

### 12. `#ifdef NON_MATCHING` defines invented free `Vector3` operators in `Whammy.cpp:25-29` (one unused) while `FrameTick` in the same file cites D78 to ban them

- **Quoted lines:**
  - [03_Whammy.cpp.txt:25-29](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L25-L29):
    ```cpp
    #ifdef NON_MATCHING // D78, D117: default.pdb records no free Vector3 operator (5.2 T20)
    inline Vector3 operator+(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
    inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
    inline Vector3 operator*(float f, const Vector3& v) { return Vector3(v.x * f, v.y * f, v.z * f); }
    #endif
    ```
  - [03_Whammy.cpp.txt:163-165](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L163-L165) (`InitCurve`, `NON_MATCHING`: uses `operator-` and `operator*`) vs [03_Whammy.cpp.txt:293-295](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/03_Whammy.cpp.txt#L293-L295) (`FrameTick`, also `NON_MATCHING`: `retail inlines nested free Vector3 operator+/operator* (no PDB record, D78) that our /O1 keeps out of line; hand forms below`).
  - [00_readability_standard.md.txt:110](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/readability_kit/00_readability_standard.md.txt#L110):
    ```markdown
    (D42); nothing absent from the prototype PDB, the retail disassembly or retail strings is introduced (D78); a
    ```
- **Whose eyes:** `both`
  - **Experienced C++ developer:** Sees `operator+` defined at line 26 and never called anywhere in `Whammy.cpp`, while two `NON_MATCHING` methods of the same class (`InitCurve` and `FrameTick`) follow opposite policies on unrecorded `Vector3` operators.
  - **Novice C++ coder:** Sees clean `4.0f * totarget` in `InitCurve` and 19 lines of manual `.x`/`.y`/`.z` temporaries in `FrameTick` right below it, with no explanation of why vector operators work in one method and not the next (or why `totarget * 4.0f` fails to compile).
- **What is wrong:** The standard (§0 / §4 line 1; rules `D78` and `D117` themselves are not in the kit) **fails to state** how D78 applies inside `#ifdef NON_MATCHING` drafts and leaves dead unreferenced helper code (`operator+` at `:26`) behind.
- **Questions answered:** Question 3 and Question 2.
- **Concrete fix:** Delete unused `inline Vector3 operator+` at `03_Whammy.cpp:26` (inside `#ifdef NON_MATCHING`; matched **bytes are identical**), and state in §0 that `#ifdef NON_MATCHING` blocks hold the highest-scoring match draft without unreferenced helpers (while `FrameTick`'s hand-expanded blocks carry `// Stands in for:` under Finding 2).

---

## Verdict on the Two Amendments

**Adopt both amendments with the replacement wording above, not as drafted.** Amendment (a) rightly eliminates the self-contradictory optionality in §1.5 that left `Whammy.cpp`'s cubic-curve evaluations unreadable while `SearchlightBeam.cpp` got a `Stands in for:` line, but it must explicitly classify `// Stands in for:` as an annotation line exempt from §2 Clause 3, tie the trigger deterministically to `!FAKE` lines with `<instrument>` `hand form` (excluding math-method bodies and unlabelled component assignments), and keep provenance prose on the `!FAKE` line so `Stands in for:` holds pure C++. Amendment (b) is right in aim, but `"wherever one exists for that value (bytes are identical)"` is unsafe as written because dozens of unrelated `SwampScript` subclasses share enumerator values `0`, `1`, `0x14`, and `0x100`, XDK macros lack PDB enums, and C++ enum types can change overload resolution or signedness in Visual C++ .NET 2003 — so the rule must restrict replacements to the specific PDB `enum` proven to govern that site (declared in its PDB owner scope, never an anonymous `.cpp` enum) and remain subject to §0's green-gate byte check.

---

## How the Units Read

- **Experienced C++ developer:** Small, self-contained matched functions (`SearchlightBeam`, `FanHurricane`, `SoundStreamer::Pause` and `UpdatePosition`) already read remarkably like authentic 2003 studio C++, with clean member names and idiomatic control flow. That authenticity breaks down in `Whammy.cpp` and `SwampQuat.cpp`, where mid-`.cpp` class redefinitions (`MonsterMain`), raw `extern "C"` CRT prototypes, uninstantiated `static RegisterMe` declarations, redundant forward-declaration `FUNCTION` anchors, parroted header comments, and `v1`–`v9` temporaries expose translation-unit isolation and matching scaffolding.
- **Novice C++ coder:** Straightforward gameplay values in matched scripts (such as `SearchlightBeam`'s RGB color, `FanHurricane`'s ramp logic, or `VinceWhammyMain::CreateProp`'s model/animation suffixes) are easy to locate and tweak, provided they stay inside matched functions. However, a novice can easily get burned by silent traps the files never explain: `#ifdef NON_MATCHING` blocks whose edits do nothing in the built game, completely absent methods (`SoundStreamer::Play`, `WhammyPropMain`'s constructor), `!FAKE` tags placed on load-bearing locals that are unsafe to inline, missing `DECOMP_SIZE_ASSERT` protection in `SoundStreamer.h`, and `RegisterMe` boilerplate that silently fails to self-register if copied for a new script.
