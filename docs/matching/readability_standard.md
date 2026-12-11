# The readability standard (ruled 2026-11-12 at the 6.2 T3 design sitting; written by 6.2 T4.1)

Status: ruled. The developer ruled all 13 points of the draft as recommended; none is carried. This page states the
result, with no options left. The draft (options, evidence, the ruling sheet) is this file at `0d05caaf9`; the
showcases are `docs/matching/reference_unit.md`.

How to read it:
- "from T<n>" = the form is ruled but a tool must land first (6.2 T5-T9); until that task is done, the form
  `CONVENTIONS.md` gives as in force is the one the tools accept, and nobody writes the ruled form by hand.
- "Both forms" = from the task that lands a form until stage 3 (§5), every tool accepts the old spelling and the
  ruled one, so unconverted files keep passing. A mixed tree is the expected state, never an error.
- The rules behind this page were filed at the phase close (6.2 T10.1), after the tools that enforce them: D144-D147
  (§8). T5-T9 have all landed, so every "from T<n>" form below is in force; §9 checks the five showcases against it.

## 0. Rank and limits
- Readability ranks below every rule and relaxes none (D123, D127, D42, D66, D78, D116, D81); it is never match
  evidence. Every edit to a matched function lands with the gate green (`CONVENTIONS.md` §7).
- No PDB name is renamed (D108). Nothing here changes what counts as matched (D123) or the NON_MATCHING mechanism
  (D127).

## 1. The form of a file

### 1.1 No `// UNIT:` line (from T5)
A unit file carries no `// UNIT:` line. `config/retail/units.toml` is the one place a unit's object and flags are
written. T5 removes the line from all 219 files in one commit with one gate run, retires `tools/unit_header.py`, and
stops `gen_creationfunc.py` and the census from writing or counting it. Never removed file by file.

### 1.2 One `// NAMES:` line per file (from T6 and T7; amends D42 and D108, §8)
- Each `.c`, `.cpp` and header carries one file line naming where its names come from:
  `// NAMES: proto-pdb:default.pdb`. In a `.cpp` it is line 1; in a header it follows the `// HEADER:` line and
  precedes `// Partial:`.
- Under a NAMES line, a function has no `// NAME:` line, and class, enum, typedef and global lines carry no `NAME`
  tag. A `// NAME: <source>` tag is written only on a name whose source differs from the file line (`retail`,
  `xbsymdb`, `ghidra`, `proto-exe:default.exe`).
- The lint proves each name by lookup under the file line. A name under a NAMES line that the PDB does not hold
  fails unless it carries its own tag or is a placeholder (§4 line 5): stricter than the old presence check.
- A file without a NAMES line keeps the old checks: a `// NAME:` line under every FUNCTION line, a tag on every
  type and global (both forms).
- T6 teaches `annotations.py` the file line; T7 teaches `provenance_lint.py` the lookup. The showcases take the
  line in T7.

### 1.3 Includes from `src/` (from T8)
- `build.py` itself passes one fixed `/I src`. Includes are written from `src/`, the full path even for a header
  in the same folder: `#include "Libs/Swamp/include/Swamp.h"`, `#include "include/decomp.h"`. One spelling.
- A unit's own `opt` still may not carry `/I` (`STEER` stays).
- Relative includes keep resolving (both forms); a file converts when it is next touched at stage 2, or is written
  src-rooted when new.
- The `__FILE__` question is closed by a standing check: a `__FILE__` token in code under `src` fails (T8). None
  exists today (0 outside whole-line comments, 0 in headers, at `4ec670e65`); retail's `__FILE__` strings stay
  literals under `!FAKE: retail string literal`.

### 1.4 `// PROTOTYPE: PREVIEW` kept
The second annotation line stays `// PROTOTYPE: PREVIEW 0x<protoVA> <class>` (`CONVENTIONS.md` §1). The word is
never `FUNCTION`, so no reccmp-style parser reads a prototype address as a match target. No tool changes.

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
- Text-only edits: an edit that changes only the text of a `!FAKE` line, with its three fields still present and
  no code line changed in the same hunk, passes fake-diff. Removing the line still fails. (Corrected at T10.1, R757:
  the lint has paired a removed and an added label in one hunk since 4.1 T4, `fake_pairs`, so a reword never was
  refused; T7 added the control `prov-fake-reword-stands` and the `Stands in for:` line. `CONVENTIONS.md` §4.)

### 1.6 Scaffolds and FUNCTION lines in headers (from T6 and T9)
- A `pin_emit_` scaffold is removed only where a trial shows the function is still emitted and matched without it
  (`matched_set.py remove --emitter`, T9). A scaffold that is needed stays where it is, marked as now (D127); it
  is not moved to the file's end.
- When a scaffold goes, its `// FUNCTION:` line moves to the inline body, or for an implicit destructor to the
  class declaration (the `CONVENTIONS.md` §1 form).
- A `// FUNCTION:` line is legal in a header when exactly one matched row holds its VA and that row's unit
  includes the header: the row, not the file, names the object (T6 proves it with a control). If T6 cannot prove
  it, the line stays in the `.cpp` above the include and the rest of this point holds.
- Removal is stage-2 work per unit, never a bulk edit: of 109 emitter rows at the sitting, the two known removable
  are gone (`pin_emit_FogZone_dtor` at T9, `pin_emit_FanHurricaneMain_dtor` at T10.1; 107 rows left); the others
  are unknown until tried.

### 1.7 SDK declarations
SDK stand-ins live in `src/include/xdk/`, one file per SDK header, line 1
`// HEADER: SDK stand-in; proto-pdb:default.pdb file <the SDK path the PDB records>`. They declare only what
matched units use. Never inside an engine header, never the real XDK headers (D46). SoundStreamer's `extern "C"`
DirectSound declarations are in `xdk/dsound.h` (moved at T10.1).

## 2. Comments
The ruled text is rule D145 (`rules/D145.md`, four clauses; filed at T10.1). In short:
1. One summary of at most three lines on each of a unit's own classes, in its header, written at stage 2.
2. A function gets a comment only when it is NON_MATCHING (what differs) or when a condition spread over several
   lines is not visible at a glance. Stage 1 requires none.
3. Every clause of a comment is readable from the code beside it, in the code's own identifiers, or carries a
   `// src` locator. No intent, no hedge, no on-screen behaviour.
4. A comment is never evidence.
The census's uncited-comment count is not a target; fewer comments is the aim.

## 3. Parameter names (from T7)
- Where the prototype PDB has the function's proc, each parameter takes the PDB's name (`PY tools/pdb_types.py
  locals <proc>`; it lists parameters and locals together, so read them against the signature) or a neutral form
  (`v<N>`, `tmp`, `i`, `p`). A function with no PDB proc is not checked.
- Existing sites that differ go on a shrink-only accepted list, in the `members` form. Where the prototype's
  parameter list differs from retail's, the site is an accepted entry with its reason, never a forced name.
- T7 recounts before it writes the list. If its count is far from the 490 the 5.5 gate review recorded, T7 returns
  the figure as a question and writes no list.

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
     unnamed message enums has it (the common messages below the class range, values 0x0-0x13:
     `MESSAGE_WHOSYOURDADDY` 0x7). The file-scope enum's 0x14 `MESSAGE_USERDEFINED` opens the class range and is
     never written for a class message.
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

## 4. Name sources: which wins
Text only: each line restates rules in force and adds none. Checked against the rule bodies in T4.1.
1. Retail decides what exists and where. An imported address or name is never assumed valid for another build
   (D42); nothing absent from the prototype PDB, the retail disassembly or retail strings is introduced (D78); a
   function's expected bytes come only from the retail XBE (D123).
2. A name rests only on recorded evidence: the prototype PDB, a printed string, a cross-reference chain, a live
   read, a sourced community label; a model proposes a name, never asserts one (D43). A prototype-PDB name is kept
   as the PDB spells it, never renamed (D108).
3. Which retail thing a PDB name belongs to is decided by its pin's status. Accepted: `disasm-verified` (the
   retail target's own bytes were checked, D114; the data-bytes route D102; the registerme and abs-site routes
   D133, D134), `corr-verified` (no byte route of its own; the site-bundle and slot routes D113, M30, and the
   registerme-twin route D137), `near-corr` for called functions only, never a data or vtable-slot row (D115).
   Refused: `site-corr` alone, which names nothing (D102, D114). Between two candidates the routes do not rank:
   each needs no conflicting site and one name per VA, so a conflict leaves the pin refused (D113, D115, D134).
   The pin-row check holds every row to its status and evidence (D119).
4. A retail string names something only when the string is the name: an RTTI descriptor, or an assert or log text
   naming the function or class (`CONVENTIONS.md` §7; D43's "printed string").
5. With none of these, a placeholder from the retail address or offset (`function_`, `global_`, `field_`,
   `struct_`), never a guess (D78; D43: "otherwise the address placeholder stays").
6. Every reader of names reads `symbols.txt`, then `symbols_pin.txt` (D86).

Not in the order, because no rule states them:
- A "strongest first" ranking of the accepted statuses. D113 places `corr-verified` beside `disasm-verified`, and
  D115 says only that `near-corr` is accepted and not promoted.
- "Where the PDB holds two records for one name, the one retail's bytes or mangled name fit wins." It is the note
  on SearchlightBeam's class (`SearchlightBeam.h`), one case under line 1; if it recurs, a rule is proposed then.

## 5. The rollout
- Stage 1, at match time, from 6.4. A coder writes the ruled form in every file it creates: a NAMES line, no UNIT
  line, src-rooted includes, no doc comment required. In every new match, whatever the file's form: PDB parameter
  names where the proc exists (§3), `Stands in for:` on every `!FAKE` hand form (§1.5), and PDB enumerators for
  literals where the governing enum is established (§3.1). These bind every new match; the rewrite passes (scaffold
  removal, shared-header consolidation, a registration macro, inferred names for register-only locals) wait until
  matching levels off (R940). An existing file is not converted
  in a matching task; a function added to it follows that file's form.
- Stage 2, the per-unit pass, no earlier than 6.5: batches by folder, after the matching waves of that folder,
  each batch one review task (a pass can move declarations into headers, which stales LISTED accepted entries,
  and can change a mangled name that only relink catches).
- Stage 3, at the project's end: the architecture overview, shared headers, the final consistency pass, and the
  removal of old-form support from the tools.
- Coexistence: every tool accepts both forms until stage 3; the census counts files in each form.
- Generators: `gen_creationfunc.py` writes the ruled form at once in new output (T5). It is never re-run on an
  existing file (it writes in place).

## 6. Counts
- `PY tools/progress.py` prints one readability line beside both denominators, three figures (T5; first values at
  T10.1): units in the ruled form (of 219 unit files), `!FAKE` levers (labels that are neither retail string
  literals nor scaffolds; 1,039 at 6.2-BEFORE, of which the census's `other` class is the 1,010 the sitting quoted,
  T5), `field_` placeholders (2,075 at 6.2-BEFORE).
- The placeholder figure is information with no floor: stage 2 raises it before it lowers it, because members
  hidden behind casts become declared `field_` members.
- No figure on the line gates anything (D123: the gate's line is the only match claim). Casts and comment counts
  are not printed.
- The census treats `HEADER:`, `Partial:` and `NAMES:` as annotation lines (T5).

## 7. The target form's open points, answered
`reference_unit_target.md` is retired (`docs/retired/reference_unit_target.md`). Its seven steps and three open
points:
- step 1, the UNIT line: dropped, §1.1.
- steps 2 and 7, the NAMES line and class-line tags: adopted, §1.2.
- step 3, includes: adopted, §1.3. Open point `__FILE__`: no site today; a standing check, §1.3.
- step 4, `PROTOTYPE: PREVIEW`: kept, §1.4.
- step 5, `!FAKE` wording: `Stands in for:` on every hand form, §1.5 (amended 7.1 T1). Open point text-only edits: allowed
  from T7, §1.5.
- step 6, scaffold removal: only where proved unneeded, §1.6. Open point a header FUNCTION line: legal through
  its matched row, §1.6.

A unit in the ruled form (SearchlightBeam; compiles only once T6-T9 have landed):
```cpp
// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Apps/Vince/scripts/Sewers/SearchlightBeam.h"
#include "Libs/Swamp/include/Swamp.h"

// FUNCTION: USA 0x000AB463
// PROTOTYPE: PREVIEW 0x00496285 identical
void SearchlightBeam::Update()
{
    ...
        // !FAKE: inliner; long-hand Quaternion product; no operator* in the PDB, five other forms tried (best 98.61)
        // Stands in for: SetRotation(rot * _baseRotation);   no operator* in the PDB; v0 and v1 are our names.
        Quaternion v1;
```
```cpp
// HEADER: proto-pdb:default.pdb file libs\swamp\include\fogzone.h
// NAMES: proto-pdb:default.pdb
// Partial: declares only what matched units use so far.
class FogZone : public SwampSceneNode {
public:
    FogZone(const ResourceHandle<ModelResource>& volume, const Vector3& color, float visibilityDistance);
    // FUNCTION: USA 0x000AB4C7
    virtual ~FogZone() {}                                          // vtable+0x00
```

## 8. Rules, filed at T10.1
- D144, the amendment of D42 and D108 (point 1.2): "D42's source tag is carried once per file, by a `// NAMES: <source>`
  line, and per name only where a name's source differs from the file line. D108's 'tags stay in the public
  source' is met by the file line. Nothing is renamed; D42's 'no renaming while the repository is private' is
  unchanged."
- D145, doc comments (point 2): the draft's four clauses as ruled; `rules/DRAFT-doc-comments.md` is deleted.
- D146, the parameter floor (point 3): worded from T7's `params` check (535 baseline entries, shrink-only).
- D147, this page as the form of a source file: points 1.1, 1.3-1.7 and 4-8 of the sitting, each with the tool or
  `CONVENTIONS.md` section that holds it, and the three rollout stages. It adds no form beyond this page.
- D150 (7.1 T1), amending D147's stage-1 notes: §1.5 as amended and §3.1.

## 9. The five showcases, checked step by step (refreshed 7.1 T14, at `bf0690b21`)
Files per unit: the `.cpp` and its own headers. SearchlightBeam: `.cpp`, `SearchlightBeam.h`. Whammy: `.cpp`,
`Whammy.h`. SwampQuat: `.cpp` (no own header). FanHurricane: `.cpp`, `FanHurricane.h`. SoundStreamer: `.cpp`,
`SoundStreamer.h`, `xdk/dsound.h`, `xdk/tWAVEFORMATEX.h`. Every row also rests on the gate at that commit
(`3801 passed, 0 failed of 3801`, PASS relink; its annotations and provenance layers read these files).

Every row re-checked at `bf0690b21` (7.1 T14) against §1.5 and §3.1 as amended (D150).

| Unit | Step | Result | How it was checked |
|---|---|---|---|
| all five | 1.1 no UNIT line | holds | `grep -rl "// UNIT:" src`: 0 files |
| all five | 1.2 NAMES line, no per-name tag | holds; fixed at T10.1: the two `xdk/` headers took the line and lost their struct tags; T14 dropped the 5 tags `Whammy.cpp` had gained since | line 1 of each `.cpp`, line 2 of each own header read; `grep -c "NAME: "`: 0 in all 11 files; the lint's lookup passes (gate) |
| all five | 1.3 includes from `src/` | holds | grep for a quoted include with `../` or without a folder: 0 in all 11 files; `file-macro` passes (gate) |
| all five | 1.4 `PROTOTYPE: PREVIEW` | holds | every second annotation line reads `// PROTOTYPE: PREVIEW` (1, 32, 6, 6 and 6 lines); annotations layer (gate) |
| SearchlightBeam | 1.5 `!FAKE`, `Stands in for:` | fixed at T10.1: the line now carries its trial (five forms, best 98.61) and a `Stands in for:` line saying no `operator*` is in the PDB | text-only edit, fake-diff passes; match_one Update 100.0 |
| Whammy | 1.5 | holds: 33 labels: 15 retail string literals, 5 scaffolds, 5 stand-in locals, 3 hand forms, 5 dummy locals; three `Stands in for:` lines, one per hand form (`Quaternion(xr, yr, zr)`; the two Vector3 expressions, no Vector3 operator in the PDB, added at T14); none on the locals, literals or scaffolds | each `!FAKE` line read against amended §1.5 |
| SwampQuat | 1.5 | holds: 5 labels, all dummy locals (no plain line to show) | each line read |
| FanHurricane | 1.5 | holds: 1 label, a retail string literal | read |
| SoundStreamer | 1.5 | holds: 1 label, a stand-in local | read |
| SearchlightBeam | 1.6 scaffolds, header FUNCTION lines | holds: `pin_emit_FogZone_dtor` removed at T9, `~FogZone`'s FUNCTION line in `FogZone.h` | `grep pin_emit_`: 0 |
| FanHurricane | 1.6 | fixed at T10.1: `pin_emit_FanHurricaneMain_dtor` removed by `matched_set.py remove --emitter`; the `??_G`/`??1` FUNCTION lines sit on the class in `FanHurricane.h` | match_one `??1` and `??_G` 100.0; matched_set.toml diff is the one emitter row |
| Whammy | 1.6 | kept, with the reason: its 5 scaffolds are needed. Four emit an implicit dtor no matched function odr-uses (Whammy.cpp:111-115: the ProjectileMain, VinceWhammyMain, WhammyPropMain ctors are not passing rows); `pin_emit_WhammyResultScript_dtor` makes `??_G` inline `??1` as retail does. Ctor 0x0013469C (`??0WhammyResultFrozenMain`) is matched since (`matched_set.toml:26518-26522`), so T9's removal case may now apply to `pin_emit_WhammyResultFrozenMain_dtor`; `??_GWhammyResultFrozenMain` 0x001349BD not retried | each scaffold's `!FAKE` text and its `[[emitter]]` reason read; no trial run |
| SwampQuat, SoundStreamer | 1.6 | holds: no scaffold | `grep pin_emit_`: 0 |
| SoundStreamer | 1.7 SDK declarations | fixed at T10.1: the four `extern "C"` DirectSound declarations moved from the `.cpp` into `xdk/dsound.h` | match_one Pause 100.0; only the CRT `memset` declaration stays in the `.cpp` |
| Whammy | 1.7 | holds: its one `extern "C"` is the CRT's `_strnicmp`, not an SDK declaration | read |
| all five | 2 comments (D145) | holds; fixed at T10.1: Whammy's `(_effect; not reached)` comment (now 1, `Whammy.h:296`) carries its `// src proto-pdb` locator. Each own class has one summary of at most 3 lines (SearchlightBeam 2 plus a 2-line sourced note on the PDB's two class records; Whammy's 14 in `Whammy.h` and 2 in the `.cpp`; FanHurricaneMain 3; SoundStreamer 2, plus a 2-line retail-layout note on its size assert (`SoundStreamer.h:68-70`, 0x138, T14). Function comments only on NON_MATCHING or unmatched functions (Whammy.cpp:108-120, :158-159, :297-298, the five NON_MATCHING ctors' notes :414-565; SoundStreamer's four drafts) | every free-text comment line listed by grep (annotation lines excluded) and read against the four clauses |
| all five | 3 parameter names (D146) | holds: no `params` baseline entry names a showcase file | grep of `config/provenance_accepted.txt`; the `params` check passes (gate) |
| all five | 3.1 enumerators | applied at T14: `Whammy.h` declares `Timers {TIMER_FINISH}` (PDB value per class) in the 8 classes that lacked it, and the 8 `RegisterTimerEvent` literals use it; file-scope `MESSAGE_WHAMMY_FINISH = 0xA` replaces `10` (Whammy.cpp:246); FanHurricane.cpp:88 back to `0x14` (`MESSAGE_TURNOFF` is FanHurricaneMain's own; the "hannah" receiver is not fixed). Literal by reason, receiver not fixed: `0x14` to `_parent` (Whammy.cpp:219), to the `_switchName` critter (FanHurricane.cpp:55) | PDB enums (`pdb_types.py`); gate bytes unchanged |

Left for stage 2, by R757 (shared headers convert with their folder, §5): the engine headers these units include
(`FogZone.h`, `SwampVector.h`, `Matrix.h`, `Swamp.h` and the others) keep per-name tags and relative includes.
`Whammy.cpp`'s notes on its unmatched `??_G` rows carry task ids (5.3 T6.c15, 5.4 T6.c4): they are CONVENTIONS §5
status notes on unmatched code, kept until those rows match.
