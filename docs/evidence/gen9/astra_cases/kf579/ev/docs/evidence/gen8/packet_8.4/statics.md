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
