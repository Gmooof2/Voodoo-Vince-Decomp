# 8.3 packet: C1 literals named by content; C2, C3, C6 row counts

Source: `docs/evidence/gen8/packet_8.3/literals.py` (8.3 T2.c1). Run: `PY docs/evidence/gen8/packet_8.3/literals.py`,
exit 0; every figure below is printed by that run unless marked "census" (docs/evidence/gen8/census_8.2.md). Nothing
applied: trials are scratch copies of `config/retail/symbols_pin.txt` under `.run/8.3/t2/c1/`, deleted by the script.
D46: `??_C@` and `__real@` names masked; no string text, no bytes.

## 1. C1 key set

- Keys 348: string 299 (unique 291, none 8), float4 42 (unique 22, none 20), float8 5 (unique 5), other 2 (not
  measured). Several 0. Unique 318 of 346 measured. Same as the census.
- Conflict keys 5 (census: 5). Usable = unique minus conflict = 313.
- Unique per key = census_8.2_demo `Ctx.m_rdata`'s measure kept per key; the script refuses to run if its unique set
  differs from the VAs `m_rdata` names.

## 2. Rows and bytes freed

Lever = `naming_levers.lever` over `N["held"]`, the census's arithmetic: alone means every need of the row is in the set.

- All 348 (lever): carriers 120; alone 74 rows 35,518 B; with co-blockers 146 rows 104,399 B. Same as the census.
- Unique 318 (lever): carriers 112; alone 63 rows 28,154 B; with co-blockers 136 rows 98,258 B.
- Usable 313 (lever): carriers 110; alone 62 rows 27,810 B; with co-blockers 133 rows 97,665 B.
- The census's 74 counts the 30 keys with no name (28 none, 2 other) as resolved. A replant can only plant named keys,
  so for "all 348" the replant plants the 318 unique keys.

Replant: one scratch copy, one line per key in census_8.2_demo `line_for`'s form (`proto-pdb-public+site-corr+literal-bytes`
/ `+real-bytes`, `disasm-verified`). `pin_rows` `State.replant` gives each line's fails. Refused lines are dropped and
the copy is replanted again. Then `candidates.compute` runs with `SYMS_PIN` = that copy and is compared with the base pin.

- Unique 318 planted: round 1 admitted 313, refused 5 (`dup-name-two-vas` 2; `dup-name-two-vas;site-conflict-only` 3).
  Round 2: 313 admitted, fail-free. Existing rows whose fails moved 0.
- Usable 313 planted: round 1 admitted 313, refused 0. Existing rows whose fails moved 0.
- Both final copies (the same 313 lines) give:
  - Held rows that go from failing to passing: 64 rows, 29,088 B. Of these, 62 rows (27,810 B) have no need left, and
    2 rows (1,278 B) still carry a need that is not a key: `0x0008533C` (note) and `0x000E34AC` (bucket cut-extent).
    candidates' pass does not read notes or buckets.
  - Freed alone, measured: 62 rows, 27,810 B. This equals the usable set's lever figure, row for row (both 62, lever
    only 0).
  - Rows whose blocking targets drop but that still fail: 46 rows, 56,675 B.
  - Rows passing that are not held rows: 0.
- Unique 318, lever against replant: the lever has 63 rows, the replant frees 62 of them. The one lever-only row is
  `0x000D6EC3`. Its keys `0x001EC3A8` and `0x001EC3AC` are both conflict keys that pin_rows refuses.
- Census 318 / 74 / 146 against this run: 318 and 5 agree. 74 / 146 are the all-348 lever, which this run reproduces.
  Planted named keys free 62 rows.

## 3. Conflict keys (5, all float4)

pin_rows' finding is round 1 of the unique-318 replant. No conflict reaches `dup-symbols-txt-other-va` (:1007): the
three other-VA names sit in `symbols_pin.txt`, not `symbols.txt`, so the duplicate shows as `dup-name-two-vas` (:1003)
between pin lines. Each name has 1 proto public. "Same literal" means the retail bytes at the other VA equal the key's
content.

- `0x001D223C` and `0x001EC3A8`, `__real@ (float literal)`, one name (proto public `0x005BB3B8`), two class keys.
  pin_rows: `dup-name-two-vas` on both. Both in .rdata, same literal.
  - `0x001D223C` referring lane rows: `0x00048511` BumperCar.obj, `0x00123632` KillerDillo.obj.
  - `0x001EC3A8` referring lane rows: `0x000D6EC3` SwampShadow.obj.
  - Different units: yes.
- `0x001EB1FC`, `__real@ (float literal)` (proto `0x005C097C`); the other VA is `0x001D79AC` in symbols_pin.txt
  (disasm-verified). pin_rows: `dup-name-two-vas;site-conflict-only`. Both in .rdata, same literal.
  - Key rows: `0x000BBE8E` SwampModelResource.obj.
  - Other-VA rows: `0x00061041` GatekeeperJam.obj.
  - Different units: yes.
- `0x001EC3AC`, `__real@ (float literal)` (proto `0x005B30B8`); the other VA is `0x001C9B18` in symbols_pin.txt
  (disasm-verified). pin_rows: `dup-name-two-vas;site-conflict-only`. Both in .rdata, same literal.
  - Key rows: `0x000D6EC3` SwampShadow.obj.
  - Other-VA rows: 13 lane rows in 13 units (`0x0002A9F6` Hannah.obj … `0x001291BE` VinceSwing.obj; full list in the
    run's output).
  - Different units: yes.
- `0x001EF988`, `__real@ (float literal)` (proto `0x005B6C04`); the other VA is `0x001CD644` in symbols_pin.txt
  (disasm-verified). pin_rows: `dup-name-two-vas;site-conflict-only`. Both in .rdata, same literal.
  - Key rows: `0x001086CE` Cutscene.obj.
  - Other-VA rows: `0x00048CA6` BumperCar.obj, `0x0010FE2A` BubbaGator.obj, `0x001291BE` VinceSwing.obj.
  - Different units: yes.
- Fact for a rule: in all 5, the same float content sits at two retail .rdata VAs referred to from different units,
  while the prototype has one public for it. One name cannot be pinned at both VAs.

## 4. Risks over the usable set (313: float 22, string 291)

Sites are the census's (the held rows' sites, `C["info"]`). They are decoded with iced_x86 from the retail row bytes.

Inputs:
- 325 float-read .rdata targets (lane rows' abs sites read by an x87/SSE float read, plus `__real@` table entries).
- 9,705 sized table entries in symbols.txt and symbols_pin.txt.
- 4,502 proto data-record extents; 86 records had an unknown type size and were skipped.

Site forms: float `float-read` 28; string `imm` 328, string `mem-read` 1.

(a) float-in-a-table, any check: 12 (all float).
- a1, another float-read target within 8 bytes: 12. `0x001CC254`, `0x001CD898`, `0x001DD1FC`, `0x001E0C5C`,
  `0x001E0C60`, `0x001ED9F8`, `0x001ED9FC`, `0x001EFD30`, `0x001EFD34`, `0x001EFD38`, `0x001FB168`, `0x001FB170`.
- a2, a site reaching the target through a base or index register: 0.
- a3, target strictly inside a sized table entry: 0.
- a4, the literal's proto public inside a proto data record extent: 0.

(b) named-const-array, any check: 2.
- b1, a proto data record start with the same bytes: 1 (float `0x001E0C6C`). A non-literal, non-exec proto public with
  the same bytes: 0.
- b2, a site that is not a literal operand: 1. String `0x001E1F30`, whose site is a plain memory read, not an imm32
  or lea.

Either risk: 14 of 313.

Limits:
- a1 is adjacency only. A run of literals packed in .rdata also triggers it, so 12 is an upper bound for "element of a
  table".
- b2 sees only the held rows' sites, not the sites of passing or matched rows.

## 5. Keys with no public (28) and other (2)

All are in .rdata, each referred to by 1 held row (`0x001EE41C`: 2 rows).

- float4 none, 20: `0x001CC06C`, `0x001CC650`, `0x001CD638`, `0x001D5F54`, `0x001D5F58`, `0x001D5F5C`, `0x001D5F60`,
  `0x001D5F64`, `0x001D5F68`, `0x001D5F6C`, `0x001D94AC`, `0x001DA164`, `0x001EB0BC`, `0x001EC840`, `0x001ED920`,
  `0x001EE41C`, `0x001EFC68`, `0x001F2144`, `0x001F2F10`, `0x001F78D4`.
  - Every site is a float read.
  - The name form `__real@<8 lowercase hex of the 32-bit value>` is computable from the content alone. For all 20 the
    computed name is in neither the proto publics nor any symbols table: the prototype has no such literal.
  - Seven are consecutive dwords (`0x001D5F54`..`0x001D5F6C`).
- string none, 8: `0x001DCCF8`, `0x001E1F34`, `0x001EC094`, `0x001EC7FC`, `0x001EEE38`, `0x001F00A0`, `0x001FAD5C`,
  `0x001FAD7C`.
  - Site form `imm`, except `0x001E1F34`, which is a memory read (next to usable key `0x001E1F30`, b2 above).
  - A `??_C@` name carries a compiler hash of the content; no tool here computes it, and this run computed none.
- other, 2:
  - `0x001EC730`: 16-aligned; 1 printable byte, then a non-printable byte (not a ≥2-character string); its one site is
    an `imm` operand, not a float read; its first dword is not a VA in any section; not inside a sized table entry.
  - `0x00202020`: 16-aligned; printable prefix 0; same site, dword and table facts as `0x001EC730`.
  - Neither is a string, a float or a vtable by the census's `reloc_type` tests.

## 6. C2, C3, C6: rows on keys with a record

Lever over `N["held"]`, keys classified with census_8.2_demo `name_measure`'s rule kept per key.

C2 no-public/data-name (196 keys: none 77, unique 68, shared 51, several 0):
- With a record (119): alone 68 rows 31,686 B; with co-blockers 108 rows 58,488 B.
- Unique (68): alone 31 rows 9,401 B; with co-blockers 58 rows 23,375 B.
- Shared (51): alone 35 rows 21,876 B; with co-blockers 57 rows 41,233 B.
- All 196: alone 79 rows 38,804 B; with co-blockers 114 rows 69,971 B (census, same).

C3 no-public/static-func (83 keys: none 66, unique 8, shared 9):
- With a proc (17): alone 5 rows 5,160 B; with co-blockers 11 rows 8,388 B.
- Unique (8): alone 5 rows 5,160 B; with co-blockers 7 rows 5,483 B.
- Shared (9): alone 0 rows; with co-blockers 4 rows 2,905 B.
- All 83: alone 5 rows 5,160 B; with co-blockers 80 rows 24,278 B (census, same).

C6 no-public/lib-data (5 keys; no XDK label at any, per the census): alone 9 rows 4,961 B; with co-blockers 11 rows 6,153 B
(census, same).

| Key | Carriers | Alone (rows, B) | With co-blockers (rows) |
|---|---|---|---|
| `0x00167678` | 2 | 2, 471 | 2 |
| `0x0016767C` | 4 | 3, 1,906 | 5 |
| `0x001676B8` | 3 | 3, 2,254 | 3 |
| `0x0016771C` | 1 | 0, 0 | 1 |
| `0x0016773C` | 1 | 0, 0 | 1 |

## 7. Floor input

The 64 rows that pass after the usable replant (62 freed alone, plus `0x0008533C` and `0x000E34AC`) were looked up in
`match_one.load_ledger()` by VA and by symbol:
- byte-equal: 0
- objdiff 100: 0
- attempted below 100: 0
- never attempted: 64

A separate scratch probe confirmed that lookup by symbol and by VA finds no rows for sampled freed rows, while other
symbols of the same classes do have ledger rows. Freed rows (VA, name, size in bytes):

`0x00018F31` ?FrameTick@TrapOnionMain 311; `0x0001A9C6` ?Activate@CrawdadJimmyMain 536; `0x0001ABDE`
?Message@CrawdadJimmyMain 878; `0x00028091` ?AnimationFinished@VinceInWindmill 336; `0x0002CC1E`
?FrameTick@CrawdadTrapMain 462; `0x0002CDEC` ?SetState@CrawdadTrapMain 386; `0x0002DD80`
?TimerEvent@CrawdadTrapMain 219; `0x00032A6A` ??0FanBoatMain 970; `0x0003B301` ?SetState@GeneratorMain 441;
`0x000433ED` ?EnteringRegion@EvilVinceBeginRegionMain 331; `0x00043689` ?TimerEvent@EvilVinceBeginRegionMain 151;
`0x0004708D` ??0BumperCarMain 1035; `0x0004EF87` ?Cleanup@KosmobotPreludeCutscene 586; `0x00057F45`
?TestActivate@ZombieCryptMain 41; `0x000586AC` ?TimerEvent@GbcmlMain 299; `0x00058C59` ?Activate@ZombieCryptMain 258;
`0x00058E2D` ?Update@ZombieGuidanceCounselorHud 290; `0x0005E09D` ?HitBy@CannonMain 344; `0x0005E77D`
?AnimationFinished@SwitchCryptMain 322; `0x00068370` ?Message@MrsGMain 1098; `0x0006A9F4` ?TimerEvent@LanternMain 316;
`0x0006FEC3` ?EnteringRegion@BakeryRegionMain 181; `0x0006FF78` ?LeavingRegion@BakeryRegionMain 183; `0x00071D5A`
?AnimationFinished@VinceLeaveTheater 447; `0x00072ACA` ?AnimationFinished@VinceLeaveBurlesque 191; `0x00073E4A`
?AnimationFinished@VinceKickedOut 209; `0x00075142` ?Update@MuseumUpperDeckCam 241; `0x000782F9`
?Message@BlenderMain 379; `0x0007870F` ?TimerEvent@BlenderMain 393; `0x00079887` ?AnimationFinished@FlourSackMain 103;
`0x00079B36` ?Message@FlourSackMain 911; `0x0007B761` ?Message@OvenMain 638; `0x0007BCC4` ?Activate@ScaleMain 315;
`0x0007BDFF` ?HitBy@ScaleMain 373; `0x0007C27B` ?Activate@WallSwitchMain 222; `0x0008043C` ?CollidedWith@WrenchMain 248;
`0x00081950` ?FrameTick@PipeGasMain 552; `0x0008533C` ?SetActive@ClockPlatformMain 367 (note need left); `0x0008B523`
?Activate@SwitchMuseumMain 277; `0x0008B638` ?TimerEvent@SwitchMuseumMain 150; `0x0008BD46`
?FrameTick@TeslaCoilLowerMain 54; `0x0008FCA6` ?Activate@DollyMain 188; `0x0009BE04` ??0Switch_diningRoomMain 161;
`0x0009DD47` ?GoBoom@GasCanisterMain 415; `0x0009DFC9` ?FrameTick@FlamePipesMain 856; `0x0009E321`
?FrameTick@FlameWallMain 665; `0x000A2332` ?CollidedWith@LaundryCarMain 603; `0x000A2939` ?Message@LaundryCarMain 562;
`0x000B0D66` ??0SwampGatorNodeRegisterProfileBarCategories 111; `0x000D828B` ??0ProfileBar 493; `0x000E34AC`
?Update@HealthUI 911 (bucket need left); `0x000F6814` ?SetState@VinceShared 255; `0x000FA9AA` ?SetOnFire@Vince 644;
`0x0010FE2A` ?FrameTick@BubbaGatorMain 1772; `0x00115E52` ?Message@PitFrogMain 449; `0x00116013`
?TimerEvent@PitFrogMain 732; `0x001162EF` ?FrameTick@PitFrogMain 1304; `0x00127519` ??0VinceCarryHeavy 465;
`0x001318F9` ?Activate@GoldenJuneBugMain 316; `0x00132B6F` ?DoExplosion@RoachBombMain 293; `0x00135708`
?FrameTick@WhammyPropMain 561; `0x00136DC1` ?Activate@EyeCam 187; `0x0013D718` ?Render@FrontEndMenu 530;
`0x0013E60B` ?Update@ExtrasMenu 571. Names are shortened to `?member@class`; the run prints them in full.

## 8. The route a "yes" needs (facts)

No tool proposes a literal from content alone today:
- `tools/name_sites.py` `SRC_CHECK` (:151) maps the string and float kinds to `literal-bytes` / `real-bytes`, but only
  for names that site correspondence derived.
- `promote` skips `??_C@` / `__real@` names (`continue` at :1216-1217).

What `census_8.2_demo` `m_rdata` does, and what a route would have to do:
1. Index every proto `??_C@` public by its bytes (`str_len` through the NUL, via `name_sites.str_len`) and every
   `__real@` public by 4 or 8 bytes (the hex width).
2. Read the retail content at the target: a string through its NUL; a float by the width the referring sites read
   (`naming_levers.reloc_type` / `read_width`).
3. Take the name when exactly one public matches.
4. Refuse when the name is chosen for a second target, or already sits in symbols.txt / symbols_pin.txt at another VA.
5. Emit the line in the `TAGS` form `pin_rows` already holds:
   - `proto-pdb-public+site-corr+literal-bytes` (:155) and `+real-bytes` (:156), status `disasm-verified`.
   - `pin_rows` `literal()` (:880-901) re-checks the bytes: proto bytes through the NUL equal retail for a string; the
     retail bytes equal the `__real@` hex for a float.
   - Its dup checks (:1003, :1005, :1007) refuse the conflicts (3 above).

Where it would live: `tools/name_sites.py`, the proposer of pin lines. `name_sites.py` and `naming_levers.py` are not
on `config/verifier.sha256`'s list; `tools/pin_rows.py` is. The checker side needs no change: the replant above admits
all 313 usable lines as they are.

## 9. Strict conditions (T2.c7)

Source: `PY docs/evidence/gen8/packet_8.3/literals.py --strict` (8.3 T2.c7), exit 0. It prints only this section;
every figure below is from that run. Scratch: `.run/8.3/t2/c7/`, deleted by the script. Nothing applied. The plain
run's figures (sections 1-8) are unchanged. The conditions are the ones an independent blind reading (T2.b2) found
that the content-only key needs.

References come from a whole-image scan. Every 4-byte window of every retail code section whose value is an .rdata
VA is checked. A code section is a retail section with the name of a proto exec section: `.text`, `D3D`, `D3DX`,
`XGRPH`, `DSOUND`, `XMV`, `XPP`. The XBE header flags every section executable, so the flag cannot be used. The
instruction covering the window is decoded with iced_x86: 24 linear decodes start at window-48 .. window-25, and the
majority vote wins. A decode that meets an invalid opcode at or before the window has no vote. A window is a
reference only when it is that instruction's imm32 or disp32 field. Data pointers are 4-aligned dwords of `.rdata`,
`.data` and `DOLBY` (the proto non-exec names). Scan totals: 14,767 code windows hold an .rdata VA; 2,029 .rdata VAs
are held by a data pointer. The measured keys have 460 windows, all of them operands.

Conditions, as the script tests them. Each is pass, fail or undecided, and undecided never counts as pass.
- A: every code reference fits the kind (string: an imm32, or a lea with no base or index; float4 / float8: an
  absolute float32 / float64 memory read), and a string's byte before is NUL or the target is 4-aligned. Undecided
  when there are 0 references.
- B: no other .rdata VA holding the same content has a reference (a code reference or a data pointer).
- C: the proto `.rdata`/`.data` holds no copy of the content outside every literal public's extent at an item
  boundary. An item boundary is: for a string, a NUL byte before it or a 4-aligned start; for float4, 4-aligned; for
  float8, 8-aligned.
- D: the references fix one length: all address uses give the string through its first NUL; all 4-byte reads give
  4; all 8-byte reads give 8; anything else is undecided. Then exactly one proto literal public (`??_C@` or
  `__real@`, each at its own length) has those bytes. It is a `??_C@` for an address use and a `__real@` for a read,
  and it is the key's name.

### Counts failing each condition (usable 313: string 291, float4 17, float8 5)

- A fails 1, undecided 0: string `0x001E1F30`, whose one reference is an absolute dword integer read (`abs-UINT32-read`),
  not an address use (b2 in section 4). No string failed the start test.
- B fails 1: float4 `0x001E0C6C` (the same bytes sit at the referenced .rdata VA `0x001ED858`).
- C fails 2: float4 `0x001D99C8` and `0x001E0C6C`. No string failed.
- D fails 1, undecided 0: string `0x001E1F30` (its read fixes 4 bytes, and the one public at that length is not its
  string name).
- Float8 keys fail no condition.
- Strict set (pass on all four): 310 (string 290, float4 15, float8 5). Excluded: `0x001E1F30`, `0x001E0C6C`,
  `0x001D99C8`.

### Conflict keys (5, all float4), reported separately

- A passes all 5, and D passes all 5.
- B fails all 5. Each has other referenced .rdata VAs with the same content:
  - `0x001D223C`: `0x001EC3A8`.
  - `0x001EC3A8`: `0x001D223C`.
  - `0x001EB1FC`: `0x001D79AC`, `0x001D94B4`.
  - `0x001EC3AC`: `0x001C9B18`, `0x001D0000`.
  - `0x001EF988`: `0x001CD644`, `0x001D8A10`, `0x001EEF8C`, `0x001EFB30`, `0x001FAF7C`.
- C fails all 5.
- Strict: 0. B and C catch every conflict that pin_rows' dup checks refuse (section 3), and they find more twins than
  the symbols tables do.

### Rows and bytes (lever as in section 2; replant on one scratch pin copy)

| Set | Keys | Lever alone | Lever with co-blockers | Replant admitted | Held -> passing | No need left (freed alone) | Lose blockers, stay held |
|---|---|---|---|---|---|---|---|
| Strict | 310 | 62 rows 27,810 B | 133 rows 97,665 B | 310 of 310, round 1 | 64 rows 29,088 B | 62 rows 27,810 B | 46 rows 56,675 B |
| Strings only | 290 | 59 rows 26,478 B | 122 rows 75,467 B | 290 of 290, round 1 | 61 rows 27,756 B | 59 rows 26,478 B | 43 rows 40,450 B |
| Floats only | 20 | 2 rows 771 B | 22 rows 35,165 B | 20 of 20, round 1 | 2 rows 771 B | 2 rows 771 B | 11 rows 28,910 B |

- In all three replants, existing rows whose fails moved: 0, and rows passing that are not held rows: 0. The lever's
  alone rows and the replant's no-need rows are the same rows (lever only 0, replant only 0).
- The rows freed alone by the strict set are the same 62 rows (27,810 B) that the usable 313 freed (section 2). The 3
  excluded keys free no row alone. Held -> passing again includes `0x0008533C` (note) and `0x000E34AC` (bucket
  cut-extent).
- Strings only frees 59 rows alone and floats only frees 2. The other 1 of the 62 needs both a string and a float key.

### Neighbour agreement (reported only; strict 310; cap 64)

Neighbour agreement counts the equal bytes before and after the item, retail target against its proto public. Each
name has one public VA.

- string 290: 0 on both sides 0; 0 on one side 2; at least 1 on both sides 288; 64 on both sides 97.
- float4 15: 0 on both sides 1; 0 on one side 2; at least 1 on both sides 12; 64 on both sides 4.
- float8 5: 0 on both sides 0; 0 on one side 1; at least 1 on both sides 4; 64 on both sides 0.
- 0 on both sides, 1 key: `0x001EE7D4` (float4).

### `0x001EC730` and `0x00202020`

- `0x001EC730` (census `other`) is a wide string. Read through its 2-byte NUL, it is 152 B long, and exactly 1 proto
  literal public has those bytes, a `??_C@_1` (`??_C@ (string literal)`).
  - As a wide string it passes A, B, C and D. Its one reference is an imm32.
  - Neighbours: 64 equal bytes before, 53 after.
  - pin_rows' `literal()` admits the one-line replant in round 1 (it takes the `??_C@_1` 2-byte step). Existing rows
    whose fails moved: 0.
  - Rows it frees: 0. Lever alone 0 rows; with co-blockers 1 row. The replant shows 1 held row that loses this
    blocker but stays held, and 0 rows that newly pass.
- `0x00202020` (census `other`) is outside the class. Its code windows hold 1 imm32 and no float read, and a data
  pointer also holds its VA. It is a data object (T2.b2), not a literal.
