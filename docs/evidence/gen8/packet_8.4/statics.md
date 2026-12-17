# K39 zero statics in retail .data, K40 the D162 static's provenance form (8.4 T12.c2)

Script: `PY docs/evidence/gen8/packet_8.4/statics.py --scratch <scratch dir>` (read-only; prints a, b, e). Parts c, d, f
measured on scratch copies in the task scratch folder (deleted); their figures below are from those runs. Names, VAs,
counts only (D46).

## Premise correction
The two statics are NOT in the file-stored part of retail .data: both lie in its uninitialized tail, which is where
LINK puts .bss (the XBE has no `.bss` section). The prototype holds both in uninitialized (0x80) contributions of their
own units. So no source form is missing; the refusal is relink's section-name rule. Agrees with the expert's reading.

## a. Placement
- retail .data 0x002039E0, raw size 0x2165C (raw end 0x0022503C), vsize end 0x00241E8C; XBE sections named `.bss`: 0.
- 0x00238C20 `_searchMe` w4: .data+0x35240, zero tail, no file bytes (zero-fill at load). Proto 0x00621638 S_LDATA32
  `searchMe` SwampHottie.obj: contribution SwampHottie.obj chars 0xC0302080 (uninit), size 0x4.
- 0x00239964 `_g_CurrentFont` w4: .data+0x35F84, zero tail. Proto 0x0062237C S_LDATA32 `g_CurrentFont` xbfont.obj:
  contribution xbfont.obj chars 0xC0302080 (uninit), size 0xC.
- Retail neighbours (3 each side): all zero tail, all other units' globals (`?_pool@BundleWrapper`, `?_currIndex@`/
  `?_objectPool@BSPResultManager`; `?_font@UINode`, `?_effect@HealthUIMain`, `?_self@HUDUI`; `?pManager`, `?gSettings`,
  `?_letterbox@AnimCam`; `?m_dwFontVertexShader@`/`?m_dwFontPixelShader@CXBFont`, `?_stream@CutsceneDriver`).
- Proto neighbours: all zero, all uninit contributions of other modules (`$S11` SwampSky, `numReadErrors` Main, ...).
- Proto .data raw end 0x0062A7E0 >= vsize end 0x0062A7CC: the debug exe stores its .bss in the file, so "file-stored"
  there is not a source fact; the contribution kind is. Proto .data contributions: init 348, uninit 325.
- Verdict: same placement in the prototype (uninit contribution, merged into .data) = a link effect, not a source form.
- relink's boundary: census marks [raw end, vsize end) `uninitialized tail` (relink.py:230-231); `_link` pads the last
  cut to the PE vsize (:1155-1161), so the tail is part of .data; `_placed` (:812-820) takes `_sec_at`'s .data entry
  (spans to vsize) and refuses because `MERGED` (:795) maps only `.xdata`, so our `.bss` != retail `.data` (:819).
  Nothing is misplaced by a boundary: `.bss` has no mapping at all.

## b. Class
- Briefed class (file-stored part, all-zero): D162 `_N` 14 in stored .data, 0 all-zero; other non-public 1, 0. Class 0.
- Class by the mechanism (non-public statics whose home is the .data tail, i.e. any `.bss` contribution):
  - D162 4: `_s_noteSequence` 0x002364C0 w36 (rows 0x00060E03, 0x00061041, 0x00062170: never attempted);
    `_searchMe` (0x000DF1C5, 0x000DF2B5: both held); `_VOL_INCREMENT` 0x00238C4C (0x000E4764, 0x000E4A2E,
    0x001532B2: never); `_g_CurrentFont` (0x000FFE20 held, 0x000FFE41 never). Rows 10: matched 0, held 3, never 7.
  - other non-public 2 (XDK/CRT, not our source): `_tls_index`, `g_XapiCurrentTopLevelFilter`; rows 5, all never.
  - context: public data pins in the tail 124; their referring rows 1415 (matched 745, held 140, never 530). A row
    is affected only if its unit DEFINES the global; over HEAD's matched set `.bss` placements are 0 (part d).
- No matched row defines a member (matched 0 in every class): no working form exists in the matched set.
- D162 data pins by section: .rdata stored 26, .data stored 14 (all initialized non-zero), .data tail 4.
- "held" = noted in pool_notes or attempted in a ledger, not matched; rows = pinned functions with an absolute operand
  inside [VA, VA + width) (pin_rows.mask_proc).

## c. Source forms (row 0x000DF1C5, unit flags /O1 /Oy /Oi; minimal file first, cap 14)
Minimal-file section of the static (cl 13.10): no init .bss; `= 0` .bss; `= {0}` .bss; non-zero control .data;
`#pragma data_seg(".data")` + `= 0` .data; `#pragma bss_seg(".data")` .data; `__declspec(allocate(".data"))` .data
with warning C4325 (attribute on a standard section ignored; compile_one fails on the code); `volatile` .bss; member of an
initialized aggregate .data; C compile `= 0` .bss; C no init .bss; own: `/Od /Zi` `= 0` .bss; own: `(T*)0` .bss;
own: `T* const p = 0` folded (no symbol).
Real row (scratch src copy, match_one T12.2, relink, provenance_lint):
- no init (the src form): match_one 100 + bytes; relink (tools/) refused `.bss at 0x00238C20 lies in retail .data`;
  with the admit copy: C0520 co-referrer wall (below); lint pass. Breaches nothing; section agrees with the prototype.
- `#pragma data_seg(".data")` + `= 0`: 100 + bytes; relink (tools/) clears placement, then the C0520 wall
  (`reference to _searchMe 0x00238C20 inside our .data data with no external symbol to retarget to`); lint pass (the
  lint's pragma check does not see a file-scope pragma). Breaches D116 (steering absent from the original: the
  prototype contribution is uninit).
- `#pragma bss_seg(".data")`: as data_seg, same relink wall, lint pass, D116.
- non-zero control: 100 + bytes; same wall; lint pass; puts a non-zero value into a zero tail (a data-byte fail if
  the wall clears) and invents a constant (D78).
- Not run on the row: aggregate (D78; retail neighbours are other units' globals, no one object), declspec (fails the
  compile), volatile (D116), C compile (unit is C++), `/Gy` (not in either unit's opt).
- Works by the brief's definition: none. Every form that reaches relink stops at the co-referrer wall; the right
  section is the plain `.bss` form, blocked only by relink.

## d. Relink admit (scratch copy of relink.py)
- Change: 5 added lines in `_placed` (+2 lines changed so the copy runs outside tools/): our `.bss`, retail `.data`,
  VA at or past the .data raw end, end within vsize -> placed as .data. The brief's literal form (file-stored, bytes
  zero) clears none of the 3 rows (none is stored) and would admit a `.bss` where LINK never puts one: not kept.
- 0x000DF1C5 alone: `_placed` clears; then `Xbox__Official_Release__SwampHottie.obj_000DF1C5_p000DF2B5.obj: reference
  to _searchMe 0x00238C20 inside our .data data with no external symbol to retarget to` (co-referrer 0x000DF2B5, C0520).
- 0x000FFE20 alone: `_placed` clears; same wall from 0x000FFE41 `?DrawText@CXBFont` (never attempted).
- Both rows: `.data 0x00238C24..0x00239964: retail bytes between two of our .bss sections (one LINK group cannot
  interleave with them)`: two units' .bss need per-VA grouping as .data holes get; a second change, not measured.
- 0x000DF2B5: not drafted (8.4 T6 screened it), not run; it reads the same `_searchMe`.
- Cleared: 0 of 3. Pairing 0x000DF1C5 with 0x000DF2B5 in one batch is the expected clear for `_searchMe` (C0520 note),
  unmeasured.
- Planted cases (direct `_placed` calls): tracked relink refuses all 7. Copy: admits the two tail VAs; refuses stored
  zero w8, stored non-zero w4, zero then non-zero w8, straddling the raw end, past the vsize end. A one-line
  `MERGED[".bss"] = ".data"` admits 6 of 7 (all but past-vsize): stored zero, stored non-zero, zero then non-zero
  and the raw-end straddle included: rejected.
- HEAD's matched set through the copy: gate_check rc 0, digests 16/16 OK; `.bss` `_placed` calls 0: the new path takes
  0 symbols today.

## e. D162 statics in src (K40)
- D162 pins: 46 bullets (`### Hand pins (8.3 T10)`), data 44 (+2 C procs). Declared in src: 31; no declaration 13.
- Tag forms: `NAME: proto-pdb:default.pdb` 0; plain trailing comment 11; comment above 14; nothing 6.
- Referring rows by form: comment above matched 6, held 10; nothing matched 0, held 5; plain comment matched 7, held 3.
- Guarded declarations (under `#ifdef NON_MATCHING`): 13 of 31.
- Units with a stage-1 `// NAMES:` line holding a D162 static: 0 (crc32.c, inftrees.c use comments).

## f. Option "lint" (scratch copy of provenance_lint.py)
- Change: 14 added lines (+2 changed to run the copy; +1 measuring line): file-scope S_LDATA32 names of every module
  stream (outside any proc or block) into the proto-pdb name set.
- Names added: 393 (389 new to the simple-name set); the 44 D162 names all among them, 0 present today.
- D162 statics tagged per CONVENTIONS :79-80 (31 declarations, scratch src copy): tracked lint FAIL 31 (proto-pdb
  `not in default.pdb names`); copy PASS 0 failures.
- Current src: tracked and copy both PASS 0: no file's verdict changes.
- Loosening: src identifiers (token level) newly resolving 42 = D162 32 + other 10 (`DELAY`, `Manager`,
  `RANGE_TEST_FACTOR`, `border`, `dist`, `elev`, `over`, `ret`, `stats`, `under`). Plant in xbfont.cpp:
  `static int Manager; // NAME: proto-pdb:default.pdb` (an S_LDATA32 of Critter.obj and Locator.obj) fails tracked,
  passes the copy; `DELAY` already passes tracked; `searchMe2` fails both. The set is global, not per module.
- Copy `--self-test`: controls 22 failed as expected of 22.

## g. Option "convention"
- Form that passes today: no `NAME:`, a plain trailing comment naming the record (`// proto-pdb:default.pdb S_LDATA32
  record searchMe ...; pin _searchMe`) or a comment above. Nothing reads it: tracked lint passes src with the 31
  untagged statics (its untagged lookup runs only under `// NAMES:`, CONVENTIONS :70-73, and no such unit holds one).
  The name is then verified only by pin_rows' hand check (bullet names VA and `_N`) and the gate's byte layer.
- CONVENTIONS :79-80 would have to say: a D162 static carries no `NAME:` tag; a trailing comment `// proto-pdb:default.pdb
  S_LDATA32 <N>` records the source; a unit holding one stays off stage-1 `// NAMES:` (8.3: such a unit fails every
  D162 static; not re-measured here).

## h. Rows affected, what each leaves unchecked
- Lint: retag 31 declarations (13 matched rows, 18 held rows reference them, per-form sums); no current verdict
  changes. Leaves unchecked: which module the name belongs to (any of 393 names passes in any file; `Manager` plant).
- Convention: no tool change, no row changes; the text at :79-80 changes. Leaves the name unchecked by the lint;
  a wrong N whose bytes fit passes (W2's accepted risk).
- K39 is independent of K40: the relink admit changes no tag, and every K39 form passed the lint.

## i. 8.4 T15 scratch clear
- Rows: 0x000DF1C5 `??M@YA_NABUHottieFile@@0@Z` and 0x000DF2B5 `?GetFileInfo@HottieBundle` (T15.c3 draft, match_one 100 +
  bytes, 4 att, ledger T15.3), both unguarded in a scratch src copy (task scratch, deleted); both added to a list copy.
- Relink copy: the 5-line tail admit of part d in `_placed` (+2 harness lines), tools/relink.py unchanged.
- Both rows through the copy: `_placed` clears; no C0520 co-referrer refusal (both writers of `_searchMe` ours); grouping
  prints `.data piece 0x00238C24 -> .bss~`; then the link refuses: `relink: write_section .text: section map: .data
  vsize 0x35244 does not give XBE 0x3E4AC`. gate_check rc 2. Cleared: no.
- Reading: our `.bss` (4 B at .data+0x35240) pulls the retail .data tail after it (cut piece 0x00238C24..) into the
  `.bss~` group, and the linked .data ends at our static (0x35240 + 4 = 0x35244) instead of retail's vsize 0x3E4AC.
  Next wall: relink's grouping/vsize of the cut tail after an own `.bss`, a second change (with part d's two-unit
  interleave note), unmeasured.
- Same rows through tracked relink: first refusal `relink: swamphottie.obj: .bss at 0x00238C20 lies in retail .data`.
- HEAD's matched set (tracked src) through the copy: gate_check rc 0, digests 16/16 OK, relinked sha1 = pin: unchanged.
