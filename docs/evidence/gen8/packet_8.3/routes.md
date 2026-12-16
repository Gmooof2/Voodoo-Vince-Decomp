# 8.3 ruling packet: route groups, ruling keys, rule-wall notes, C4/C5/C8

8.3 T2.c5. Read-only: nothing applied, no pin, config or tool changed (R1145). Names, VAs and counts only (D46).
Sources: census `docs/evidence/gen8/census_8.2.md`, `census_8.2_keys.md` "Sub-classes"; re-runs on 2026-12-15 (below).
Verdict letters: (a) a ruling, (b) a tool fix in a non-LISTED tool, (c) matching work, (d) nothing known.
"inferred" = mechanism read from code or notes, not shown by a run. LISTED = `tools/verifier_lock.py:28-56`
(pin_rows.py :56, relink.py); naming_levers.py, name_sites.py, candidates.py, pool_buckets.py not LISTED.

## Re-runs (scratch, nothing written)

- `PY tools/naming_levers.py --census` (no `--write`): `census: keys 1121 = route 172 + new-class 726 + ruling 14 +
  hand-pin 22 + wall 187; unsorted 0`; every sub-class line quoted below equals census_8.2_keys.md:66-120.
- `PY docs/evidence/gen8/census_8.2_demo.py`: ends `demo: 2 shown, 3 failed, 3 no name derivable of 8` (= census).
- `PY tools/name_sites.py --promote-class --pins .run/8.3/t2/c5/symbols_pin.txt` (dry, copy of symbols_pin.txt; copy
  byte-equal after): 335 candidates; pass 2, fail 333; vptr pass 2 fail 300 (no-own-store 26, slot-count-differs 13,
  storer-sibling 261); single pass 0 fail 33 (proto-callers-2 20, -3 6, -3+ 3, not-bss 3, retail-other-ref 1);
  `would retag (dry run) 2 line(s)`. Counts are per pin; census counts need keys (a pin no held row needs is no key).
- `PY docs/evidence/gen8/packet_8.3/routes.py`: stdsig / stdsig-reloc counts (item 3).

## 1. Route groups no re-run settles

Rule texts: pin_rows.py vptr_why :1538-1557, single_why :1598-1658 (D153 class V, D154 class S); naming_levers
callee_split :668-682.

### callee-bytes bytes-differ: 77 keys
- carriers 133; alone 50 rows 9,557 B; with co 142 rows 32,294 B.
- Stops: the provisional site-corr func pin's prototype proc bytes are not masked-equal to the retail bytes at the
  target (naming_levers.py:673-674), so the callee route (name_sites.callee) is never replayed; pin stays site-corr.
- e.g. 0x00018110 `?SetHealth@Critter`, 0x000221EA `??0SwitchBoatMain`, 0x00022C0F `??0DoorOuthouseMain`.
- Verdict: (c) matching work: the callee matched under its pinned name backs the name by bytes (inferred); else (a) a
  ruling admitting a site-corr func name whose body changed since the prototype. No tool bug: the refusal is the
  rule's own condition.

### class V no-own-store: 26 keys
- carriers 26; alone 0; with co 30 rows 1,490 B.
- Stops: no `??0`/`??1`/`??_G`/`??_E` of the table's class stores the table (`mov [reg+d], imm32`) in retail
  (pin_rows.py:1556-1557; LISTED).
- e.g. 0x001CCE78 `??_7Crawdaddy`, 0x001D38E8 `??_7CannonB`, 0x001DF1A8 `??_7Cymbals`.
- Verdict: (a) a ruling on another storer form (e.g. a store inlined into another class's function), inferred; the
  rule lives in LISTED pin_rows. Frees 0 rows alone: low value.

### class V slot-count-differs: 8 keys
- carriers 10; alone 6 rows 351 B; with co 12 rows 642 B. Pin level today 13 (dry run).
- Stops: retail slot count != prototype vtable slot count (pin_rows.py:1550-1552): the class's layout changed
  between prototype and retail.
- e.g. 0x001D6080 `??_7CryptCityLevelMain`, 0x001E2610 `??_7ZapHat`, 0x001EB4A8 `??_7FireFlyNode`.
- Verdict: (a) a ruling on a changed-layout vtable, inferred; a count mismatch is the rule's identity check, so
  admitting it is a weaker proof. Else (d).

### class V passes: 2 keys
- 0x001DEF90 `??_7BigPigMain`, 0x001EFFC0 `??_7CarriedObjectMain`; carriers 3; alone 2 rows 195 B; with co 3 rows
  1,214 B.
- Dry `--promote-class` today: vptr pass 2 (would retag 2 lines). That the 2 are these 2 VAs is inferred from the
  count and the census's in-memory verdict (same vptr_why); the dry run prints no VAs.
- Verdict: no ruling: a `--promote-class --apply` run settles them (after 8.3 allows applying).

### class S: 22 keys
Rule: exactly one prototype function references the static (pin_rows.py:1636-1637); `-2`/`-3`/`-3+` are labels for
2, 3, >3 callers, not thresholds; VA in a retail zero-fill tail (:1612-1613); no retail dword into it outside the
accepted caller (:1657-1658). LISTED.
- proto-callers-2: 9 keys; carriers 9; alone 3 rows 787 B; with co 10 rows 5,773 B. e.g. 0x0022573C
  `?_vertexShader@FanBoatWake`, 0x002363E0 `?_numFrogs@TrailerFrogMain`, 0x002388B0 `?_useDrivenCache@AnimationResource`.
- proto-callers-3: 6 keys; carriers 9; alone 4 rows 411 B; with co 9 rows 4,638 B. e.g. 0x002364F8
  `?s_startPos@RodeoRatMain`, 0x002388B4 `?_drivenCache@AnimationResource`, 0x002399A0 `?_cutsceneStart@CutsceneDriver`.
- proto-callers-3+: 3 keys; carriers 9; alone 3 rows 1,742 B; with co 12 rows 4,676 B. 0x002363F8
  `?_tryagainmenu@VinceCarRide`, 0x00236684 `?_staticScript@MuseumRegionMain`, 0x00236998 `?_tryagainmenu@VinceLaundryCar`.
- not-bss: 3 keys; carriers 3; alone 1 row 62 B; with co 3 rows 373 B. 0x00206600 `?vertexShaderInfo`, 0x002069C0
  `?pixelShaderInfo`, 0x0021EF88 `?GlobalParams`.
- retail-other-ref: 1 key; carrier 1; alone 1 row 218 B. 0x002386A8 `?_vaf@HeatShimmer`.
- Verdict, all five: (a) a ruling (a multi-caller class S needing every proto caller to correspond; an initialized
  .data class; an explained foreign ref), inferred. Data-driven refusals: no tool bug to fix. The multi-caller form
  frees the most (with co 10 + 9 + 12 rows across the three).

### proposal-withheld: 2 keys (alone 2 rows 645 B together)
- 0x000FEF28 `?insert@?$_Tree@V?$_Tmap_traits@V?$basic_string...` (FontManager nested-map insert; site 0x000FF37C
  +0xF0). Stops: name 2,094 chars > Ghidra's 2,000-char symbol limit, aborts the delink ingest (C0261);
  name_sites.py:839 ACCEPTED_SITES `font`, reason :763 (DISABLED in symbols_pin.txt). Verdict: (b) a non-LISTED
  tool fix, inferred: the delink ingest giving Ghidra a shortened label while the pin keeps the full name; else (d).
  Cannot establish from here that the cut's object would then carry the full name.
- 0x001672D4 `_D3D__IndexData` (site 0x000D3ABA +0x15). Stops: a caller-xref site-only pin with evidence !=
  `checked` is dropped by `--apply` as `site-only (no byte check)` (name_sites.py:1287-1288); ACCEPTED_SITES
  `indexdata` :838, reason :767. Verdict: (a) a ruling to admit one site-only D3D data pin (or a hand pin with byte
  evidence); a tool change would only bypass the byte check.

## 2. Relink-refused: 11 keys (alone 11 rows 1,745 B; census 9 + 1 + 1)

Rule (relink.py:91-98): a kept plain `.text` COMDAT copy of a folded member takes its hole's slot by its COMDAT symbol
(`slotted()` :1311-1313); our external naming another public at offset 0 -> weak alias; any other external in a hole
refused; identical duplicate holes merged, any other overlap refused. :941-943 refuses `<sym> is not a COMDAT .text
section of 0x<size> bytes at 0` when the row's symbol is undefined in our object, not COMDAT, not at offset 0, of
another size, or not in `.text`. Refusal texts below are the notes' (last re-check 7.3 T1.c1 unless said); no relink
ran here (a gate run is out of scope).

Other refusals the notes cite: our external `does not resolve by name` (relink.py:1478: no unique VA by name in
symbols or pins); `our ranges overlap at` (relink.py:1236-1238: non-identical holes overlap, identical ones merged
first); `section map: <sec> vsize ... does not give XBE` (xbe_write.py:96-100: linked section size != retail XBE
section); `pin has no size` (matched_set.py:175, add).

Per key (row = the note VA; rows freed: notes 9 rows 1,551 B, name 1 row 96 B, mixed 1 row 98 B alone):
- `??1BundleBackgroundLoader` (name key; note 0x000DAA38, pool_notes.toml:179): external `??1BundleBackgroundLoader`
  does not resolve by name; needs a dtor pin. Mechanism: unresolved external (:1478), not COMDAT placement. -> pin.
- 0x00018696 (:174): add REFUSED pin has no size; relink section map `.text` vsize does not give XBE; 5.2: both
  objects define `??1Record@BeepTDF`. -> sized pin + section size (xbe_write).
- 0x000196B3 (:175): external `?_Tidy@?$_Tree...SwampSceneNode...` does not resolve by name (C0126). -> that `_Tidy`
  pinned, or a relink tolerance for an unreferenced inline COMDAT (note's own words).
- 0x00030F6F (:78): 100 + bytes; callee `_Erase` (FanBoat `_Node`) is not a COMDAT .text section (:943).
- 0x0003289B (:79): now not defined: FanBoat.cpp:317 decl-only `_Erase` specialization suppresses the instantiation
  (:943 via undefined). -> source/matching work first.
- 0x00032622 (:87): `_Tree::erase` 100 + bytes; `out_of_range` throw emits `logic_error` -> `basic_string` copy ctor;
  our ranges overlap at 0x00011753 (two objects' non-identical copies). -> overlap rule.
- 0x000BE048 (:180): 100 + bytes; section map `.text` vsize does not give XBE (5.2: placement FAILs at fold callers,
  C0233).
- 0x000F0EA9 (:317): not a COMDAT .text section (:943); match_one 91.73 with the HEAD draft (100 was a lever trial).
  -> matching work first.
- 0x000F0F38 (:318): as 0x000F0EA9; 90.69 with HEAD. -> matching work first.
- 0x001044A9 (:153): not defined: LevelLoader.cpp:658 decl-only `operator=` specialization; :943; 5.2: second copy of
  HUDUI `_Buy<AreaStats>` 0x000E84B1 overlaps. -> source/matching work first.
- 0x000618F1 `?Save@BarMain...` (accepted pin; carriers: note 0x000618F1 relink-refused, pool_notes.toml:305, and
  0x00061953 wall-vtable-relink, :362): pin names `?Save@GeneratorMain` (Generator unit), body in GatekeeperJam; needs
  a fold-alias `?Save@BarMain` at 0x000618F1; not drafted. -> fold-alias pin + draft; no relink refusal recorded.
- Not a key but same bucket: 0x0008BFB5 (:176), relink PASS at 7.3 T19; needs a pin_emit scaffold and a site-corr pin.

One mechanism? No. Five: :943 COMDAT shape or undefined 5 (0x00030F6F, 0x0003289B, 0x000F0EA9, 0x000F0F38,
0x001044A9); unresolved external 2 (`??1BundleBackgroundLoader`, 0x000196B3); overlap 1 (0x00032622); section size 2
(0x00018696, 0x000BE048); fold-alias pin not drafted 1 (0x000618F1). The bucket label (pool_buckets.py:110-112, "out-
of-line COMDAT copy of a folded member, C0136") fits at most the :943 and overlap groups. 4 of 11 (0x0003289B,
0x000F0EA9, 0x000F0F38, 0x001044A9) do not even define or match the row today: matching work comes before any rule.

A rule that would admit the C0136 core (plain terms; build nothing, relink.py is LISTED: a gate change, D149;
precedent 4.4 T3 relink change under the D117 ruling, pool_notes.toml:19):
- Place our out-of-line copy of a folded member in its hole by symbol even when our compiler emits it as a non-COMDAT
  or differently grouped `.text` section, provided its size and offset still equal the row's (relax :941-942's COMDAT
  and name tests only).
- When two of our objects emit different copies at one hole, keep the row's own object's copy and drop the other
  (overlap rule), checking the kept copy's bytes against retail.
- What could go wrong: dropping a copy hides that the other object's copy differs, so a caller unit links against
  bytes it did not produce; keep-one-of-two makes the image depend on a choice rule; relaxing the size or offset test
  (:941) would let wrong bytes pass and must stay. The unresolved-name, section-size and no-size refusals are
  integrity checks: a rule should not relax them; pins (sized, with evidence) settle those.
- Verdict: (a) a ruling for 0x00030F6F and 0x00032622 (2 keys, inferred); pins for `??1BundleBackgroundLoader`,
  0x000196B3, 0x000618F1; (c) matching work for 0x0003289B, 0x000F0EA9, 0x000F0F38, 0x001044A9; 0x00018696,
  0x000BE048: cannot establish (a section-size mismatch's cause is not in the notes).

## 3. stdsig, stdsig-reloc, held-d78

### stdsig: 1 bucket key; 22 rows, 4,567 B alone (identical lane 19, near 3)
- Filter: candidates.py:627-634 fails `library` on a `std::` demangled name, `@std@@` in the symbol, or an XDK module
  path; pool_buckets.py:212-213 puts a relocs-clean library fail whose first name is not `std::` in `stdsig`.
- routes.py: all 22 trip on `@std@@` in the symbol only (a std type in a game function's signature); `std::` name 0,
  XDK path 0 (the reason string reads `std:: name` for all 22: one string covers both std tests).
- e.g. `BellCMain::Save` (KillerDillo.obj, 50 B).
- Admitting them: the plan lets these rows into the matching lane; each source file declares the std types its
  signatures name as opaque declarations from the VC 7.1 headers (C0096; 2.5 T12 BeepFile did it), so the mangled
  name carries `@std@@`. Risk: an opaque decl that differs from the header (e.g. allocator template args) mangles a
  different name and the row fails at objdiff; no false pass (the gate still needs 100% + bytes).
- Verdict: (a) a ruling (the filter is policy, pool_buckets.py:141 needs text), then (c) matching work.

### stdsig-reloc: 1 bucket key; 23 carriers (identical 16, near 7), 5,749 B; with co 30 rows 6,544 B
- pool_buckets.py:204-205: library fail and reloc fail together. routes.py: all 23 `@std@@` only; reloc pass 0 of 23.
- Verdict: (a) the same ruling, plus the reloc targets named (route/new-class keys of those rows), then (c).

### held-d78: 1 note key `??$RELEASE@UDirect3D...` (row `RELEASE<Direct3D>`, SwampRenderer.obj, 13 B)
- Held: objdiff 100 and bytes equal, kept under NON_MATCHING by D78: the inlined callee's constant has no
  PDB/disasm/string origin (pool_buckets.md:145-150).
- Decision: 4.3 T3, ruled by the developer 2026-11-02: stays held under D78, no `unknown01` enumerator, no D78
  exception (pool_notes.toml:8). Verdict: (a) only a developer ruling reverses it; 1 row, 13 B.

## 4. M41 `rule wall` notes (pool_notes.toml, 2 notes)

- 0x0007E082 (CymbalsMain; bucket wall-vtable-relink; pool_notes.toml:376). Need: slot +00 of vt 0x001DF248 is fold
  0x0003C6C8, still held by matched `??_GGasCanisterMain` (C0390 caveat); +04, +34 now named (8.2 T12); 0 att.
  Cause named: rule wall (relink two-claimant fold). Kind: a ruling (one fold VA claimed by two classes' `??_G`;
  C0390's K18 per-class fold alias is the existing form, here blocked because the fold is already another class's
  matched pin), inferred. Not a re-cut item; not a plain pin.
- 0x00107FBF (ActivatorMain; bucket cut-nosym; pool_notes.toml:411; another coder's). Need: K18 per-class fold-alias
  `??_GActivatorMain` at 0x00107FBF, ctor `??0ActivatorMain` 0x00107F5C pin (disasm-verified or near-corr), and
  `??_7ActivatorMain@@6B@` pin 0x001EF888, then an 8.3 re-cut (cut label is `??_GCrossBowMain`). Kind: pins + a re-cut
  item (the note's own `8.3 re-cut`); the ctor pin was refused by `promote-corr route-near:no-agreeing-site`, so the
  ctor pin needs a ruling or hand pin with evidence. Census lists 0x001EF888 as `note-unpinned/cut-nosym` hand-pin.

## 5. C4, C5, C8 (today's figures = census's)

- C4 reloc-target/.text: 72 keys; 52 carriers; alone 10 rows 3,820 B; with co 68 rows 50,973 B; unpinned 71, inside
  pin 1 (census re-run, = census_8.2.md:112). Evidence (masked-equal to one prototype proc of the same length), demo
  re-run: no proc 51, not a function entry 10, several procs 8, one proc one public 1, one fold 1; names 1 of 71 (2
  with the fold); 0 derived names already in a table elsewhere. Tried 0x00077455, 0x00126562, 0x000D3895: no name
  derivable. Same as census. Verdict: (d) for 69 of 71; the 1-2 named are a hand pin each, not a class.
- C5 reloc-target/.data: 17 keys; 11 carriers; alone 1 row 47 B; with co 20 rows 24,639 B (= census_8.2.md:122).
  Demo: protoTarget present 0 of 17, record 0; tried 0x0021EE68 (row 0x000E1053 `?GetBeadDest`): no name derivable.
  Verdict: (d).
- C8 vt-storer-sibling: 2 live keys 0x001D3AE0 `??_7LandORidesLightsMain`, 0x001DB0AC `??_7FFlyControllerV3`;
  carriers 2; alone 0; with co 4 rows 216 B. Pin level today: storer-sibling 261 (dry `--promote-class` and demo
  both). Demo: storers 1 + slot0 other class 233, storers 1 + slot0 unnamed 21, 2+ other class 1, 2+ unnamed 6; K20
  distinction holds 7 of 261, live keys 0 of 2; trial on row 0x0004FE2D refused `route-vptr:storer-sibling`. All =
  census_8.2.md:147-158. Verdict: (a) possible but frees 0 rows today; leave unruled. Demo prints 0x001DB0AC as
  `??_7FFlyController@@6B@`; the keys file (:675) has `??_7FFlyControllerV3@@6B@`: cannot establish which here.
