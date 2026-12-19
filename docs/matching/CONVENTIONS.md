# Matching conventions: annotations, provenance, asserts, markers, method (1.6 T4)

The forms every matched function copies. Minimal and greppable: each form has one spelling, and `grep -rn '<marker>' src`
finds every use. Process: `docs/matching/START_HERE.md`. Rules cited by id (`rules/<id>.md`).

Readability standard (ruled 2026-11-12): `readability_standard.md`; this page agrees with it. "From T<n>" = ruled,
waiting for that 6.2 task's tool: until it is done, write the form in force here; after, both forms pass (standard §5).

## 1. Annotation lines (D77's two lines, reccmp grammar, LEGO Island LEGO1/BETA10 manner)
No `// UNIT:` line (standard §1.1; dropped from all 219 src files at 6.2 T5 in one commit; `tools/unit_header.py`
retired to `docs/retired/`). `config/retail/units.toml` is the one place a unit's object and flags are written.

From 6.2 T6 (standard §1.2; annotations side in force, the PDB name lookup from T7) the file line is the names line:
line 1 of a `.c`/`.cpp`, after `// HEADER:` in a header; one per file, `annotations.py` fails a second or misplaced one:
```
// NAMES: proto-pdb:default.pdb
```
Under it no function has line 3 below and no type or global a `NAME` tag, unless its source differs from the file
line.

Above each function:
```
// FUNCTION: USA 0x00140B98
// PROTOTYPE: PREVIEW 0x0052A466 identical
// NAME: proto-pdb:default.pdb
int LocString_GetStringID(...)
```
- Line 1, the target, always: `// FUNCTION: <target id> 0x<VA>`. VA = retail XBE VA in `0x%08X` form (the matched_set
  `va` spelling, so `grep 'FUNCTION: USA 0x00140B98' src` joins an annotation to its `config/matched_set.toml` row).
- Target ids: `USA` = the retail USA `default.xbe` whose sha1 is `config/check.retail_xbe.sha`
  (`2953b78229018a34e7f53e85bd34f124d51ef210`). The only target (X3). Another build, another id; never reuse `USA`.
- Line 2, prototype provenance, where the 1.2 map has a row: `// PROTOTYPE: PREVIEW 0x<protoVA> <class>`. `PREVIEW` =
  the prototype `default.exe` (+ `default.pdb`) of the Jul 15 2003 preview (`prototype_dir`, sha in
  `config/inputs.manifest.jsonl`); protoVA and class from `derived/proto_map/retail-xbe/functions.jsonl` (`protoVA`,
  `class`: identical | near-identical | ambiguous). The class is the confidence (the map has no other). Never a target:
  the marker word is `PROTOTYPE`, never `FUNCTION`, so no reccmp-style parser reads it as one; never match evidence (D81),
  unverified (D42). No map row: no line 2.
- Line 3, the name's source (D42), §2; omitted under a NAMES line (from 6.2 T6; a NAME line under it still passes).
- Functions in a unit file run in ascending VA where declarations allow; never restructure a unit to reach it (D111,
  was D77). `annotations.py --check` prints order problems as `ORDER` lines with their count and does not fail on them.
- FOLDED (D111; reccmp docs/annotations.md "Code folding", R0-025, R2.2-005): the linker's identical-code folding
  (`/OPT:ICF`) gives several functions one VA. Each such function carries the shared VA with `FOLDED` as the last
  token, after the address; every copy is marked, none left bare (the reccmp example marks both):
  ```
  // FUNCTION: USA 0x<VA> FOLDED
  ```
  Lines 2-3 as above, per function. `annotations.py --check` agrees (4.1 T4): more than one line for a VA passes only if
  every line is FOLDED; a bare duplicate fails. The matched set lists one row per VA (`add_function` refuses a second);
  the other copies are never rows. First case: `src/Apps/Vince/scripts/french_quarter/Blender.cpp` 0x00077A04.
- Compiler-generated function (implicit dtor, no body in source; 2.2 T3 `??1FlourSackMain@@UAE@XZ`): the three lines
  sit directly above the class declaration that implies it (src/Apps/Vince/scripts/french_quarter/FlourSack.cpp).
- A FUNCTION line in a header (legal from 6.2 T6, standard §1.6): on an inline body or an implicit dtor's class when
  a matched row holds its VA and that row's unit includes the header (transitive quoted includes); it counts for the
  row with the `.cpp` lines; no row, or not included, fails.
- A `pin_emit_` scaffold (D127) goes only by `matched_set.py remove --emitter` (from T9), in a stage-2 pass, where a
  trial shows the function emitted and matched without it; a needed one stays where it is.
- GLOBAL, VTABLE, STRING, TEMPLATE, SYNTHETIC: not used yet; a task that needs one writes its form here first.

## 2. Provenance tags (D42) and placeholders (D78)
- Every identifier (function, type, global, field) taken from the prototype PDB or exe carries its source, spelled as
  the `source` column of `config/retail/symbols.txt` / `units.toml`: `proto-pdb:default.pdb` (PDB names, types,
  layouts), `proto-exe:default.exe` (a fact read only from prototype exe bytes). Other sources: `xbsymdb`, `ghidra`
  (those columns' values), `retail` (read from retail disassembly or strings).
- Spelling: `// NAME: <source>`. Function: annotation line 3. Type or global: a trailing comment on its declaration
  line (`struct Vector3 { // NAME: proto-pdb:default.pdb`; `extern int g_swamp; // NAME: proto-pdb:default.pdb`).
  Field: covered by its struct's tag; a field from another source carries its own (`// 0x1C NAME: retail`).
- Binding (provenance_lint `func_ident`): an own-line `// NAME:` tag, like a FUNCTION line, binds to the first code line
  within the 7 lines after it; blank, `//` and `#` lines are skipped but count toward the 7. No code line in the window
  fails `proto-pdb ... no identifier found`. A trailing tag binds the code on its own line.
- Under a file's `// NAMES:` line (annotations from 6.2 T6, the name check from T7) (§1; D144, which amends D42 and D108) only a name from another
  source carries `NAME:`; a name the PDB does not hold fails unless tagged or a placeholder. The lint (`proto-pdb`)
  looks up each untagged FUNCTION definition and each namespace-scope class/struct/union/enum, global and function
  declaration as a `NAME: proto-pdb` tag is; members, typedefs and enumerators stay with `members`; a NAMES source
  other than `proto-pdb:default.pdb` fails. Which source wins:
  standard §4.
- No tag, no PDB name: an identifier without a `NAME:` comment is a placeholder or a C/C++ keyword-level name.
- Placeholders for unnamed things (retail address or offset, never a guess; D78): function `function_<VA %08X>`
  (`function_00140B98`), global `global_<VA %08X>`, field `field_<offset %X>` (`field_1C`), unnamed type
  `struct_<VA %08X of the first function using it>`. A value of unknown type keeps a sized integer and says so:
  `int field_1C; // 0x1C undefined4`. A placeholder is renamed only with evidence (PDB, retail string), and the new
  name gets its `NAME:` tag.
- A file-scope static the prototype PDB holds only as a non-public record (D162, 8.3): declared `static` under the
  record's name N; its pin and gate name is the emitted `_N`, never the record name as written. Not for shared names,
  `$S` guards, function-local statics or C++ static functions (D78). Its source form (M46, 8.4 K40): no `NAME:` tag
  (the lint holds no S_LDATA32 names); a plain trailing comment `// proto-pdb:default.pdb S_LDATA32 <N>` (or the same
  comment above it); its unit stays off stage-1 `// NAMES:`. The name rests on pin_rows' hand check and the gate's bytes.
- A gate function row needs the retail symbol name (`config/retail/symbols.txt`), so a matched function's name is that
  row's name and its tag is that row's source column.
- No renaming of PDB names while the repository is private (D42). Decided for release (D108, developer 2026-10-30):
  prototype-PDB names are kept, no rename; tags stay in the public source; position (b) disclosure applies.
- Every declared member (data, method, typedef, enumerator) resolves in default.pdb as a member of its owner or a
  base class (`members`, 5.5 T13); every free function in a matched unit or its quoted headers has a PDB, public or
  symbols name, or is a marked `pin_emit_` scaffold (`untagged`). Parameters: `params` (below). Existing sites: a
  shrink-only baseline in `config/provenance_accepted.txt` (`<check>	<path>	<line>	<reason>`; an unused entry fails).
- Parameters, from T7 (standard §3; D146): where the PDB has the function's proc, each takes the PDB's name
  (`PY tools/pdb_types.py locals <proc>`) or a neutral form; existing sites on a shrink-only baseline; no proc, no check.
  Lint `params` (6.2 T7): declarations and definitions in every file; procs named as the function (overloads merged),
  only those holding at least as many non-`this` names as the function's named params; 535 baseline entries at T7.

## 3. Struct layout: size assert and offset comments (`src/include/decomp.h`)
- cl 13.10 has no `static_assert`. `DECOMP_SIZE_ASSERT(type, size);` (Halo 2 typedef form
  `typedef char x[(cond) ? 1 : -1]`) right after every PDB-derived struct a matched function uses, size from the PDB
  TPI (C0023). A wrong size fails the compile (C2118); a right one emits no symbol (1.6 T4 control, C0042). In a C
  unit name the tag (`DECOMP_SIZE_ASSERT(struct S, 0xC);`) unless the struct is typedef'd; C++ takes `S`.
- Every member of such a struct carries its offset: `float x; // 0x00`. Virtual methods: `// vtable+0x18`.
- Include from `src/` (standard §1.3; 6.2 T8, in force): every compile of a src unit (build.py, match_one --listing,
  the lint's /Z7 locals compile, matched_set's preprocess, probe_form) appends one fixed `/I<src root>` after the
  unit flags; quoted includes are written from `src/`, in full even in the same folder
  (`#include "Libs/Swamp/include/Swamp.h"`). Relative paths (`#include "../../../../include/decomp.h"`) keep
  resolving (beside the includer first, as cl does). provenance_lint `file-macro`: a `__FILE__` token in code under
  `src` fails (its expansion is the build path).
- SDK declarations: `src/include/xdk/`, one stand-in per SDK header, line 1 `// HEADER: SDK stand-in;
  proto-pdb:default.pdb file <SDK path in the PDB>`; never the real XDK headers (D46).
- Only what a function uses; a struct is written out to the members the function reaches, the rest stay
  `field_<offset>` (D78), the size assert still holds the PDB size.

## 4. `!FAKE` marker (D66, D33) and the forbidden list (D116, was D79)
- Spelling, on the line above the construct: `// !FAKE: <compiler pass>; <instrument>; <reason>`.
  pass = what cl 13.10 does that the construct steers (c1xx front end, c2 register allocation, c2 block layout,
  inliner, EH state); instrument = the source construct used (dummy local, temporary, reordered statement, cast,
  split expression, duplicated statement); reason = the evidence (the attempt, the before/after `match_one` lines).
- D164 (8.4 K41): a duplicated, behaviour-neutral statement (a call or store written again on a path that already
  makes it) only in a function that then matches at 100 with equal bytes:
  `// !FAKE: c2 block layout; duplicated statement; <before> -> 100` (0x0002A9F6, precedent 0x000D1A27).
  `// !FAKE: c2 register allocation; dummy local; esi/edi swapped without it (match_one 97.1 -> 100.0)`
- Attribution fields (D33; 4.5 gate review C2, defined 5.1 T6, R5.1-023): every `!FAKE` line carries all three,
  non-empty, `;`-separated, on one line. Field 1 (kind) is a compiler pass (`c1xx ...`, `c2 ...`, `inliner`,
  `EH state`, `linker ...`, `preprocessor`), or `retail string literal` (text copied from retail's strings, not a lever;
  instrument e.g. `__FILE__/__LINE__ text`), or `provenance` (a neutral name stand-in, the construct itself plausibly
  original). A reason with no evidence recorded reads `no before/after recorded`; a cookbook id is never the whole reason.
- `Stands in for:` (from T7, standard §1.5; amended 7.1 T1, D150): every new `!FAKE` hand form (component
  temporaries, a hand-inlined call) has `// Stands in for: <plain form>` as its next line: the hand form's own operands
  and order; the PDB's call where it records the operator or method, else operator notation with `no <operator> in the
  PDB` on the same line. A comment only: it invents no code and is never evidence. Never for a dummy local, a retail
  string literal or a scaffold, nor on code without a `!FAKE` line.
- Text-only edits (from T7): an edit changing only a `!FAKE` line's text, three fields still present, no code line
  changed in its hunk, passes fake-diff; removal still fails (a removed and an added label in one hunk or function
  pair, 4.1 T4; control `prov-fake-reword-stands`, 6.2 T7).
- Stand-in locals take the neutral form ("Locals", section 7: `v<N>`, `tmp`, `i`, `p`), never a purpose name.
- Marks every match-only construct the original author would not have written (D66: dummy locals, volatile locals).
  A `!FAKE` names a lever; it is never a cookbook reference (D33).
- Forbidden, `!FAKE` or not (D116, was D79; Halo 2 "Do not" list): `__declspec(noinline)`, `__forceinline` or any attribute the
  original lacks; `#pragma` inside a function body (`#pragma optimize` included); `volatile` on a global; global address
  or offset tricks; volatile function pointers; `__asm`/`_asm` (also refused by the gate's `asm` verdict); per-function
  flags (build.py has none: a unit has one `opt`).
- D138 (amends D116): `#pragma intrinsic` only at a file's head, before its first FUNCTION line (`pragma-scope`);
  `__declspec(noreturn)` only under a `!FAKE` line whose reason records a before/after (`->`) (`attr`). The
  three fields are checked on the `!FAKE` line itself (`fake-fields`, 5.5 T13).
- A call retail inlined that /O1 keeps out of line (D117): no `__forceinline`, no helper the prototype PDB does not
  record. Allowed: a pointer local to the call (`const T* p = &f();`) or hand forms of the body (C0191), each stand-in
  local neutral ("Locals" below) and marked `!FAKE`. A row no allowed form matches is a question for the developer.
  D157 (amends D117): a unit-local free `inline` Vector3 operator under `// !FAKE: inliner; ...; <row> 0x<VA> <before> -> 100`,
  only for a live row of the same .cpp at 100 with equal bytes (`untagged`); `__forceinline` and every other helper stay barred.

## 5. NON_MATCHING (D127, was D41/D124; G4)
```
// FUNCTION: USA 0x<VA>
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 96.4, bytes mismatch (ebx/esi swapped)
...
#endif
```
- Annotation lines stay outside the `#ifdef` (grep still finds the function); one comment line inside says the best
  result. The gate never defines `NON_MATCHING`; such a function is never a matched_set row (its `defined` verdict
  fails on absence). The only mechanism for unmatched code.
- An undrafted row (a screened wall, C0524): the same form; inside the `#ifdef` the `best:`/`need:` lines, then the
  function head with a comment-only body (`// not drafted`), the head within the NAME line's 7-line window (§2). A guard
  with no head fails either way: without the `// NAME:` line annotations fails; with it, `proto-pdb` finds no identifier.
- The one unmarked extra is a marked `pin_emit_` scaffold (D127); it leaves only by `matched_set.py remove --emitter` (§1).

## 6. Method notes (CK2, CK5, CK18, CK25; adapted under D62)
Source: BFM cookbook C0003, C0006, C0133, C0294 (gcc 2.7.2, MIPS; R1.6-004, R1.6-005, R0-012). Kept only where
generic or where 1.4/1.5 cl 13.10 evidence supports it; the rest waits for a reproducer (D62).
- Work-loop rules: gate the raw XBE bytes before any transform (CK18): the claim is the gate's byte compare on retail
  bytes (D123, was D40), never a disassembly listing, a decompiler view or a normalised diff; keep an attempt journal in the task
  log (each edit, its `match_one` line, undo to the last best). Judge in the destination unit (CK25): a draft is judged
  in its unit file, built with the unit's `opt` (`match_one.py` builds the whole unit file); a standalone scratch compile
  can refuse a standalone claim, never a unit claim.
- Adopted, generic: integer width and sign follow the asm loads (`movzx`/`movsx` byte/word -> `unsigned char`/`char`/
  `unsigned short`/`short`; mask or cast where the asm masks) (C0003 T3).
- Adapted, cl 13.10 evidence: block order. `/O1` lays basic blocks in source order; shape `if`/`else` and early
  returns to the retail branch order and fall-through (C0028; BFM C0003 T4 was gcc branch selection).
- cl 13.10 classes seen in 1.4/1.5 (residual taxonomy):
  - dtor without vptr store = no declared dtor in the class; out-of-line emission forced; `/Ob0` control (C0029).
  - `/EHa` try-exit state store; `__ehhandler$`, `__EH_prolog`, `__except_list` relocations; `/EH` per unit (C0030).
  - switch: inline accessor tell, jump-table statics, `$L<n>` labels (C0031).
  - COMDAT Selection 2 = an inline copy, not a function row (C0032).
  - target-side: objdiff below 100 on a byte-matched function (Ghidra caseD labels C0033; no code relocs C0034;
    same-section rel32 never relocated cookbook/gen2/C0035). A `blocked` finding about the delinked target, never a gate tuning;
    pick candidates with zero such sites (`docs/matching/next_candidates.md`).
- Class roll-call (2.2 T11; verdicts from 2.2 task summaries T4-T10; no class reached a wall, D55):
  - float/x87: match, 4 rows first attempt (Swamp::MarkSceneRenderingStartTime, DoorStorageRoomMain::TimerEvent,
    LoadScreen::RenderPersisted, SwampInput::SetGameTime); `/O2` control discriminates (2.2 T4; C0064, C0065).
  - vcall: match, 4 rows; slots from PDB intro vbaseoff (2.2 T5; C0066).
  - bit test: match, 6 rows; `test byte` from plain-int flags + LF_ENUM masks, no `bt` (2.2 T6; C0067, C0068).
  - inlined callee: match, proven by control on 2 matched rows (FlourSackMain dtor 0x00079868, MoviePlayer::
    GetRenderTexture 0x000DA005): `/Ob0` fails, `/Ob1` identical (2.2 T7; C0069).
  - switch: match, VinceDropsInCutscene::SetState 0x000A871D first attempt; jump table past Ghidra bodyMax (2.2 T8;
    C0070, C0031, C0033, C0034).
  - EH: match, `main` 0x000E0BB0 (SEH scope table); targets pinned, body holes filled in delink (2.2 T9; C0071, C0072,
    C0030).
  - library source (not a class; size-bucket fill): `_adler32` zlib 1.1.x at `/O1 /Oy`, `/O2` control (2.2 T10; C0073).
- Pending a reproducer (D62; next generation's first wave, each needs a five-line cl 13.10 repro before it is a lever):
  - CK14 (C0023) compiler-quirk wall toolkit: gcc global allocation order, rematerialisation; MSVC analogue unknown.
  - CK21 (C0190) declaration form as a lever (gcc sched1 hoist, alias.c array decl).
  - CK24 (C0293) `(void)`-declaration and empty-call wall (gcc front-end prototype checks).
  - C0003 T1 (constant folding of pre-loop pointer init), T2 (scheduling follows source order).
  - C0006 classes: hoisted invariant vs induction-variable init order; gcc phantom 16-byte frame; cross-jump tail
    merge (gcc jump.c).

## 7. Readability (developer decisions 2026-10-27, 2026-11-12; `readability_standard.md`)
Readability ranks below every rule and every section above; it relaxes none of them (most at risk: D123, D127, D42, D66,
D78, D116, D81) and is never match evidence (D81). It acts only where the gate is blind (meaning without bytes), so
every point below is evidence-bound.
- Stages (standard §5): stage 1 at match time, from 6.4 (START_HERE §3); stage 2, the per-unit pass, in reviewed
  batches by folder from 6.5; stage 3 at the project's end.
- When more than one source form has passed the gate, keep the one closest to ordinary code: plain control flow, no
  cast or temporary the gate shows can be removed.
- Struct members over pointer arithmetic only where the pointer's type is on record (the PDB type of the parameter,
  local, global or field it was read from, under its `NAME:` tag); the field by PDB name, else `field_<offset>`. A
  pointer with no type on record keeps its cast or takes `struct_<VA>` (§2). A PDB struct is never chosen because an
  offset fits.
- A readability edit to a matched function is a new attempt under §6: journaled; `PY tools/gate.py` green
  (`N passed, 0 failed of N`, exit 0) before `commit_task.sh`; on anything else the agent first reverts the file to
  its committed form. `match_one.py` is not the gate.
- A construct needed for the match stays and carries its `!FAKE` line (D66): an edit adds a missing marker, never
  removes one whose construct stays; its text may be corrected from T7 (§4).
- Comments (standard §2; rule D145). Where: one summary of at
  most three lines on each of a unit's own classes, at stage 2; a function gets one only when NON_MATCHING (what
  differs) or when a condition spread over several lines is not visible at a glance; stage 1 requires none. What:
  every clause is readable from the code beside it in the code's identifiers, or cites its source in §2's vocabulary
  with a locator: `// src proto-pdb:default.pdb Swamp::m_timer`, `// src retail 0x<VA> "LoadScreen"`. No intent, no
  hedge ("probably", "likely", "seems"), no invented name (D78), no behaviour on screen, no restating the lines
  below. A comment marking an unknown as unknown needs no source (D78).
- A comment is never evidence for a name, type or match. A string a function references shows that it references the
  string, never its name or purpose; a `retail` name needs a string that is the name (RTTI descriptor, assert or log
  text naming the function or class), and that rename is a matching task with its §2 tag, never a readability edit.
- Checked by `PY tools/provenance_lint.py` (§2 tags and placeholders, `// src` locators, hedges, `!FAKE` removal
  and D66 constructs; `docs/ops/tools.md` "provenance_lint").
- Locals: the prototype PDB's local name where `PY tools/pdb_types.py locals` has the function (covered by the
  function's `NAME:` tag), else a neutral form (`v<N>`, `tmp`, `i`, `p`); never a name stating purpose or meaning (D78).
  Where the PDB proc has locals, a neutral local outside them needs a `!FAKE` line on or above it (`neutral`,
  5.5 T13; R5.5-003 S5). Parameters: §2.
- Enum constants (standard §3.1; D150): a literal takes a PDB enumerator only from the enum that governs the site;
  a value alone never picks one; in doubt the literal stays.
- No rename for readability: placeholders change only with evidence (§2); PDB names stay, in the public release too (D108,
  developer 2026-10-30). D42's "no renaming while private" is unchanged; D108 amends nothing.
- What a later rename would need, none being planned; it takes a new developer decision reversing D108, plus a
  developer-ratified D42 amendment if the repository is still private: the developer supplies each new name or a
  mechanical rule; each renamed identifier is tagged `NAME: rename:<decision ref>`, and this repository's symbol file
  keeps its original name in its own column (`renamed_from`), the source column unchanged; whether that column is
  exported is decided with that decision. Renames land in this repository in one task after the decision and before
  any export carrying them, gate green.
