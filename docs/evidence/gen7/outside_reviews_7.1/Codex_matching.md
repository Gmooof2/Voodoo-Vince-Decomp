# Voodoo Vince matching decompilation — ranked opportunities

The first three addresses I would verify are `Vince::PlayHint` at `0x000F8CEF`, `SwampParticleManager::Create` at `0x000B8AFF`, and `_memmove` at `0x00140E20`. In the family census, those three targets were the sole name blockers for **41 distinct pool functions**. The strongest borrowed-source leads are the VC 7.1 Dinkumware headers and MiniZip’s `unzip.c`.

## Evidence and counts

All three supplied files were read in full. Citations below use their numeric prefixes.

| File | What it establishes |
|---|---|
| `00_progress.md.txt` | 3,784 of 7,888 game functions matched, with 4,104 remaining. A match is a gate verdict. Lines 5–12. |
| `01_pool_buckets.md.txt` | The later bucket snapshot has 618 unmatched identical-pool rows. Lines 18–30. |
| `02_family_census.md.txt` | The earlier census has 620 unmatched identical-pool rows and 473 uncut rows. Lines 8–19. |

Counts below retain their source snapshot. “Sole blocker” means that verifying one target clears the row’s recorded naming obstacle. Each caller still needs to compile byte-identically and pass relink. I could verify historical source and header contents, but only the project team can check them against the retail bytes and compiler.

## Ranked suggestions

### 1. Verify `Vince::PlayHint` at `0x000F8CEF`

**One fix, many functions · High confidence · 20 pool rows and one uncut row**

One decorated overload is the sole distinct blocker for all 21 rows. Verify its retail entry and extent against independent callers, promote the pin if they agree, and rerun the blocker count. For the first source draft, intersect the cleared rows with `DoProgressHint`. Six census rows share the ordered sequence through `CritterManager::Find`, `SwampSceneNode::GetScript`, `Vince::PlayHint`, and string cleanup.

Evidence — `02` lines 108–116, 199–203, 275.

### 2. Verify `SwampParticleManager::Create` at `0x000B8AFF`

**One fix, many functions · High confidence · 14 pool rows**

Verify the PDB overload returning `FireFlyNode*` against the retail entry and its callers. `Add` is the leading family among the 14 sole-blocker rows. Two further constructor notes, for `MrsGMain` and `BlenderMain`, name this target alongside separate vtable blockers. Count those constructors only after their vtables verify.

Evidence — `02` lines 199–204, `01` lines 1048, 1055.

### 3. Identify five period Microsoft x86 CRT entries, starting with `_memmove`

**Borrowed code · High confidence in provenance · 21 pool callers across five pins**

| Retail target | Address | Pool rows with this sole blocker |
|---|---|---:|
| `_memmove` | `0x00140E20` | 7 |
| `__CIfmod` | `0x0014205E` | 5 |
| `__CIacos` | `0x00142078` | 4 |
| `_strncmp` | `0x00142220` | 3 |
| `_strstr` | `0x00142C70` | 2 |

The likely source is the Xbox-era Microsoft x86 runtime used with VC 7.1. Check the retail XBE’s library-version records to narrow the archive build where available. Compare `_memmove` first, including entry extent and relocation targets, then compile an `_Uninit_copy` caller whose only blocker was that address. Four additional callers across the five pins are uncut.

Evidence — `02` lines 199–212, 221. [Microsoft CRT function catalog](https://learn.microsoft.com/en-us/cpp/c-runtime-library/internal-crt-globals-and-functions?view=msvc-170) · [XBE library-version records](https://xboxdevwiki.net/Xbe#LibraryVersion_Table)

### 4. Instantiate the exact VC 7.1 Dinkumware helpers

**Borrowed code · High confidence · 70 name-blocked pool rows in four families**

The VC 7.1 headers identify the library as Dinkumware 3.13 (`_CPPLIB_VER 313`). The census counts 20 `_Insert_n`, 18 `_Uninit_copy`, 16 `_Buynode`, and 16 `_Uninit_fill_n` pool rows. Every one had a name blocker. The project already has a successful explicit-instantiation precedent for `_Uninit_fill_n`.

Start after the `_memmove` pin with one `_Uninit_copy` specialization, using its full PDB types and owning translation unit. Both `_Uninit_*` algorithms are in `memory`. For `_Buynode`, five 101-byte bodies call `std::_List_nod::_Node::<ctor>`, which identifies a useful control for the `list` implementation. `xtree` supplies a different `_Buynode`.

Evidence — `01` lines 211–216, 246–249, `02` lines 48–55, 114–118, 259–268. [VC 7.1 `memory`](https://github.com/archaic-msvc/msvc710/blob/master/Vc7/include/memory#L75) · [`list`](https://github.com/archaic-msvc/msvc710/blob/master/Vc7/include/list#L897) · [`xtree`](https://github.com/archaic-msvc/msvc710/blob/master/Vc7/include/xtree#L1104) · [Version definition](https://github.com/archaic-msvc/msvc710/blob/master/Vc7/include/yvals.h#L6)

### 5. Resolve the `__ehhandler$` entries through their owning functions

**One fix, many functions · Medium confidence · Ten distinct handler addresses**

`callee-unnamed` lists ten handler addresses. Start at `0x001532A8`, where the owning function already produces exact code. Follow the parent’s exception-registration reference to the retail handler, compare its exception metadata with the compiler-emitted handler for the same PDB-backed parent, and establish a sized pin. Repeat the procedure per owner. Address spacing alone cannot establish ownership. The row at `0x0015328A` also needs `_Ucopy`.

Evidence — `01` lines 106–111.

### 6. Reopen `wall-vtable-relink` at `0x00025012`

**Doubtful wall · High confidence · Two byte-equal constructors and one follow-on**

`??0MuseumStartBattleRegionMain` and `??0BubbaTrapRegionMain` already produce equal bytes. Both relinks fail at the same slot-zero folded deleting destructor. Verify each class’s PDB deleting-destructor public against its retail vtable slot, pin the evidenced aliases to the shared body, and relink both existing drafts. `??0KosmoEnter` supplies a third test at that address once its constructor is drafted.

Evidence — `01` lines 94–99.

### 7. Compare `CXBFont::DrawText` with the original Xbox XDK’s `xbfont.cpp`

**Borrowed code · Medium confidence · Five pool callers and a separate callback candidate**

`CXBFont::DrawText` at `0x000FFE41` is the sole blocker for five pool callers. The likely source family is the 2003-era original Xbox XDK font sample. Its exact revision is unresolved. Compare the full game decoration, `?DrawText@CXBFont@@QAEJMMKPBGKM@Z`, before compiling a sample. The final `M` requires a trailing `float` after the flags and gives a quick way to reject an incorrect overload.

`WordWrapCallback` is a separate 33-byte candidate in `xbfont.obj`. If the sample agrees, compare the callback and resolve its absolute data operand independently.

Evidence — `02` line 206, `01` lines 239–244, 359. [Period XDK build notes identifying `xbfont.cpp`](https://www.xbins.org/nfo.php?file=xboxnfo157.nfo)

### 8. Correct cut extents for drafts that already have equal bytes

**Anything else cheap · High confidence · Four documented byte-equal cases**

`cut-wall-attempted` contains two identical-lane rows and one near-lane row, including `JimmyEvilPlanCutscene::AnimationFinished` and `Crawdaddy::creationFunc`. A fourth case, `??1VinceCarRide`, identifies the missing neighbouring entry as `0x00042BFD`.

Start with `??1VinceCarRide`. Verify the neighbour from retail control flow, re-cut, and compare the existing draft unchanged. This tests whether the extent alone explains the poor `objdiff` score before anyone spends time changing C++.

Evidence — `01` lines 151–156, 414–419, 1121–1126.

### 9. Resolve the five `BeepFile.obj` constructor/destructor pairs

**One fix, many functions · Medium confidence · Up to five pairs in one translation unit**

`FileHandler`, `MemoryFileHandler`, `StandardFileHandler`, `ZipFileHandler`, and `AsyncFileHandler` each have a companion constructor with one listed vtable dependency. These require five distinct pins, but the same verification procedure applies throughout the unit.

Start with `MemoryFileHandler`, whose deleting-destructor name is already disassembly-verified. Confirm the constructor’s store to `??_7MemoryFileHandler@@6B@` at `0x001CDD2C` against the retail slots. Build the constructor and check its compiler-emitted deleting destructor together.

Evidence — `01` lines 1023–1036.

### 10. Identify the MiniZip revision from `unzlocal_GetCurrentFileInfoInternal`

**Borrowed code · High confidence in MiniZip, medium in the revision · One wrapper and its prerequisite**

MiniZip 0.15 beta, shipped in zlib 1.1.4, contains both `unzGetCurrentFileInfo` and `unzlocal_GetCurrentFileInfoInternal` in `contrib/minizip/unzip.c`. The March 2003 MiniZip 0.21 source has them too. The wrapper name and size do little to distinguish the two versions.

Inspect the internal helper’s first seek at retail `0x000388BB`. Version 0.15 uses direct stdio, while 0.21 uses file-I/O callbacks. Compile the applicable helper as `static` in the same C translation unit as the 39-byte wrapper so VC can choose the recorded private EAX convention. Compare the helper first.

Evidence — `01` lines 113–118. [MiniZip 0.15 source](https://github.com/madler/zlib/blob/v1.1.4/contrib/minizip/unzip.c#L460-L642) · [MiniZip 0.21 source](https://github.com/madler/zlib/blob/v1.2.0.1/contrib/minizip/unzip.c#L519-L700)

### 11. Run the unit-wide `/Ob1` control for `RockChunkMain::RockChunkMain`

**Anything else cheap · High confidence in the emitted body · One immediate candidate**

The 101-byte constructor already has an exact, unmasked result under `/O1 /Oy /Ob1`. Rebuild the matched `RatRaceRodeo.obj` functions with that setting and run the unit gate. If they all pass, the constructor has a path to completion without another source permutation. Its companion `??_GRockChunkMain` still has separate vtable and `_chunkCount` pin dependencies.

Evidence — `01` lines 378–383, 1114–1115.

### 12. Reassess the false relocations inside `wall-dir32`

**Doubtful wall · Medium confidence · Nine rows to classify, with a byte-equal tag case**

The bucket combines missing base-displacement relocations with spurious relocations on literal operands. The notes identify `push 0x80000000` and the `0x10000`/`0x50000` tags. Start with the tag case whose scratch build already has equal bytes. Compare the compiler COFF fixups with the decoded operand and its retail use. Correct the cut where that evidence establishes a literal value.

Use a genuine symbol-plus-displacement case as a control. That preserves the address checks needed by other rows in the bucket, including `BeepSetMemoryCheckpoint`.

Evidence — `01` lines 68–73.

### 13. Verify the `TrolleyScreen` constructor already listed outside the lane

**One fix, many functions · Medium confidence · Up to two functions**

The `??_GTrolleyScreen` note says no companion constructor is in candidates. Elsewhere the report lists `??0TrolleyScreen@@QAE@XZ` at `0x0012EC47` in `SignTrolley.obj`, with a Ghidra extent of `0x397`. Its pin lacks a size and has `site-corr` status. Those facts explain how the constructor can be known yet absent from the lane.

Verify its name, entry, and extent, then test whether compiling it emits the `??_GTrolleyScreen` body at `0x0012F261`. This is also a concrete pilot for the 17 genuinely named unsized pins.

Evidence — `01` lines 909–914, 1006, 1118–1119.

### 14. Compare the five 112-byte constructors beginning with `WhammyResultScript::<ctor>`

**Anything else cheap · Medium confidence · Five pool rows**

All five have the same length and the same six ordered calls, ending in `SwampScript::RegisterTimerEvent`. Compare their bodies with relocation operands normalized. If the differences reduce to class-specific operands supported by the PDB or retail, draft one constructor and transfer the verified common statements to the other four. Check each concrete `ResourceHandle` specialization independently because the report records folded assignment copies.

Evidence — `02` lines 108–117, `01` line 168.

### 15. Test the `rsqrtss` subset of `wall-d45` independently

**Doubtful wall · Low confidence in a full match · One bounded compiler probe**

The bucket’s `rdtsc` diagnosis fits `BeepState::GetTSC`. The same bucket includes `TrainingSignMain::FrameTick`, whose note records `rsqrtss` and one attempt. The actual VC 7.1 `xmmintrin.h` declares `_mm_rsqrt_ss`.

Try the intrinsic on the existing scalar operands and inspect the operand form, XMM transfers, and prologue. `CheckAttackDir` supplies a stopping condition: retail uses EBP slots without stack realignment. If the compiler introduces `and esp` or extra moves absent from the target, stop there. Emitting the opcode is only the first check.

Evidence — `01` lines 61–66. [VC 7.1 intrinsic declaration](https://github.com/archaic-msvc/msvc710/blob/master/Vc7/include/xmmintrin.h#L187)

## The three I would do first

1. **`Vince::PlayHint` at `0x000F8CEF`** — 20 pool callers with one name blocker, plus a repeated `DoProgressHint` body to try immediately.
2. **`SwampParticleManager::Create` at `0x000B8AFF`** — 14 further pool callers behind one decorated overload.
3. **`_memmove` at `0x00140E20`** — seven further pool callers and a direct first test of the VC 7.1 Dinkumware instantiation route.

Together these address 41 distinct sole-blocker pool rows in the census. Evidence — `02` lines 115–116, 199–205.