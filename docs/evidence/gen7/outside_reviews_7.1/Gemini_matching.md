# Voodoo Vince (Xbox, VC 7.1) — "What's Left" Matching Opportunity Report

**Target Toolchain:** Microsoft Visual C++ .NET 2003 (`cl 13.10.3077` / `link 7.10.3077`), Xbox XDK (2003)  
**Baseline ([00_progress.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/00_progress.md.txt#L5-L12)):** `3,784 / 7,888` functions matched (`47.97%`), `351,472 / 1,177,060` bytes (`29.86%`); remainder `4,104` functions (`825,588` bytes).  
**Pool Snapshot ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L30-L33), [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L16-L19)):**
- **Identical lane:** `3,051` pool = `2,433` matched + `618` unmatched (`ready: 0`; `473` additional proto-identical rows remain `uncut` in non-delinked game units).
- **Near lane:** `440` lane = `228` matched + `212` unmatched (`820` additional near-identical rows sit outside the lane).
- **Ambiguous class:** `3,643` rows (`1,733` ambiguous-lane pool rows, `1,077` matched; `1,423` settled by current ruled classes, `1,128` settled only by unweighted candidate classes).

> [!IMPORTANT]
> Every suggestion below strictly respects project rules **D45** (no inline `__asm`), **D78 / D116 / D117** (no invented structs, fields, callees, guards, constants, `volatile` casts, or `__forceinline`), and **D127** (no unmatched helper emission). Every claim is tied directly to quoted function names, bucket names, VAs, and line numbers in the three attached files.

---

## Summary Matrix (Ordered by Functions Freed per Unit Effort)

| # | Kind | Primary Target Bucket / Family | Est. Rows Freed / Unblocked | Effort | Confidence |
| :-: | :--- | :--- | :--- | :---: | :---: |
| **1** | 2. One Fix, Many Functions | `registerme`, `abs-site`, `bracket` + `creationFunc` | **1,151** ambiguous settled (`767` `RegisterMe`, `70` `creationFunc`, `303` `bracket`) | Low | High |
| **2** | 1. Borrowed Code | VC 7.1 Dinkumware STL v3.13 + `__ehhandler$` auto-pins (`callee-unnamed`, `stl-reloc`) | **10** instant (`callee-unnamed`) + **69** `stl-reloc` (**96** pool / **163** total `std::`) | Low | High |
| **3** | 2. One Fix, Many Functions | Top 6 `site-corr` game callees (`Vince::PlayHint`, `SwampParticleManager::Create`, etc.) | **49+** identical-pool rows (`>11 KB`), incl. `DoProgressHint` & `WhammyResultScript` ctors | Very Low | High |
| **4** | 1. Borrowed Code | 7 VC 7.1 `libcmt.lib` CRT symbols (`_memmove`, `__chkstk`, `__CIfmod`, `__CIacos`, etc.) | **30** single-target rows (`25` identical pool + `4` uncut + `1` near, `>8.4 KB`) | Very Low | High |
| **5** | 2. One Fix, Many Functions | `<ctor>` + `??_7` vtable (`site-corr`) + slot-0 folded `??_G` cycle | **80–95** rows (`~40–45` `<ctor>` + `??_G` class pairs + `4` byte-equal ctors) | Low–Med | High |
| **6** | 2. One Fix, Many Functions | `.rdata` x87 `__real@` literal auto-pins, `0x001CBB8C` (`va-two-names`), PDB `S_LDATA32` mangling | **20+** immediate single-target rows; opens major slice of `155` `reloc-data` + `6` `wall-data-name` | Low–Med | High |
| **7** | 4. Anything Else Cheap | Cut 3 settled M27 ICF-edge units (`FrontPorch`, `ManorHouse`, `VinceHang`) + lift `stdsig` policy | **41** rows admitted (`27` identical + `14` near) + **2** ready `stdsig` (**+39** `stdsig-reloc`) | Low | High |
| **8** | 4. Anything Else Cheap | `relink.py` COMDAT folding, 10 tail-cut pins, 8 fold-alias renames, 17 pre-sized `[site-corr]` pins | **38+** rows (**22+** already byte-identical; **17** admitted to Near lane) | Low | High |
| **9** | 1. Borrowed Code | Xbox XDK `xbfont.cpp`, `d3d8.h` (`_D3D__TextureState`), `dsound.h`, `xbox.h` | **15+** rows matched or unblocked (incl. `SetTextureStageState` out of `wall-data-name`) | Low | High |
| **10** | 4. Anything Else Cheap | Pin shared unnamed code helpers `0x0002DF55` and `0x0002DE9D` | **14** rows (`7` constructors + `7` companion `??_G` destructors across 7 units) | Very Low | High |
| **11** | 3. Doubtful Walls | `wall-d45: 21` — `<xmmintrin.h>` scalar `_mm_rsqrt_ss` on `float` locals (no `and esp, -16`) | Up to **13–18** SSE/`rsqrtss` rows (separating true `rdtsc`/`fsincos` asm) | Low–Med | Medium |
| **12** | 3. Doubtful Walls | Near `wall-vtable-relink: 12` (`C0412`) — constructor vptr-store provenance | **8–9** Near-lane rows (**7** already at `objdiff 100` + `??_GVinceLaundryCar`) | Low | High |
| **13** | 3. Doubtful Walls | `wall-dir32: 9` — filter false `DIR32` immediates (`0x80000000`, `0x10014`) + `sym + addend` | **9** `wall-dir32` rows (several already `bytes match`) + interior array relocs | Low | High |
| **14** | 3. Doubtful Walls | `wall-d78` (`C0076` `/O1` inliner wall via `/O2 /Oy-`, `Matrix[4]` `??_H`, `SetMute`) + `DollyMain` | Up to **10** wall rows (`6` Identical `wall-d78` + `2` Near `wall-d78` + `RockChunkMain` + `DollyMain`) | Med | Medium |
| **15** | 1. Borrowed Code | `unzip.obj` from Gilles Vollant's `minizip 0.15` (`zlib 1.1.4/contrib/minizip/unzip.c`) | **4–5** `unzip.obj` rows (`unzGetCurrentFileInfo`, `0x000388BB`, `0x00038B65`, `0x0387E3`, `0x038CC6`) | Low | High |

---

## Bottleneck Unlock Cascade

```mermaid
flowchart LR
    subgraph PinAndCut[" Tooling, Pin & Cut Unlocks "]
        EHH["Auto-pin ehhandler funclets<br/>from __EH_prolog (#2)"]
        CRT["Verify 7 VC 7.1 libcmt.lib<br/>CRT pins (#4)"]
        SC["Verify 6 top site-corr<br/>game callees (#3)"]
        VT["Promote site-corr vtables +<br/>slot-0 ??_G fold-aliases (#5, #12)"]
        AMB["Write registerme, abs-site<br/>& bracket resolvers (#1)"]
        XDK["Pin XDK d3d8.lib / xbfont /<br/>dsound symbols (#9)"]
    end

    subgraph Pools[" Freed Function Groups "]
        CU["10 byte-exact rows in<br/>callee-unnamed"]
        STL["69 stl-reloc / 96 pool std::<br/>via VC 7.1 headers"]
        FAM["~80 reloc-provisional rows<br/>(DoProgressHint, _Uninit_copy, WhammyResult)"]
        CTOR["~85-95 Constructor +<br/>??_G Destructor pairs"]
        CF["767 RegisterMe ctors +<br/>70 creationFunc via gen_creationfunc.py"]
        D3D["SetTextureStageState +<br/>10+ Render / FinishRender rows"]
    end

    EHH --> CU
    EHH --> STL
    CRT --> STL
    CRT --> FAM
    SC --> FAM
    VT --> CTOR
    AMB --> CF
    XDK --> D3D
```

---

## Detailed Findings & Action Plan

### 1. Write emitters for the already-validated `registerme`, `abs-site`, and `bracket` ambiguous-lane resolvers
- **Kind:** 2. ONE FIX, MANY FUNCTIONS
- **Covered Buckets & Functions:**
  - `registerme (candidate, no writer)`: `rows 767, not settled by a ruled class 767` (all `??0RegisterMe@X@@QAE@XZ`, `<=64` B; `delinked game unit named 542 + delinked unnamed 46 + kept game unit 77 + outside every game unit 102`) in [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L44), [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L691), and [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L728-L739).
  - `abs-site (candidate, no writer)`: `rows 84, not settled by a ruled class 81` (`70` of them `creationFunc`) in [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L692) and [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L730-L735).
  - `bracket (candidate, no writer)`: `rows 822, not settled by a ruled class 303` (`ctor 142`, `creationFunc 25`, `dtor 21`; `not yet named 76`, `13080` B across `38` units) in [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L689) and [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L724-L725).
  - `creationFunc` family (`65` rows: `1` pool, `64` uncut; `54` with shape `operator new > self::<ctor>`, sizes `36-42` B) and existing generator `tools/gen_creationfunc.py` in [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L42), [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L88-L90), [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L113), and [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L285).
- **Why It Is Cheap:**
  - The matching and validation predicates are *already implemented* for sizing in `tools/pool_buckets.py`: all 22 negative test plants are refused (`plants 22 = refused 22`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L36), [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L757-L780)), and cross-checks against ruled classes show **100% agreement** (`bracket`: `519 agree, 0 disagree`; `abs-site`: `3 agree, 0 disagree`; `registerme`: `bodies settled by 2+ rows 0`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L699-L702), [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L734)).
  - `creationFunc` callbacks are never `call`ed directly (`caller site 0, vtable slot 0, data pointer 0; code immediate 78`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L733)) because they are `push`ed as function-pointer immediates inside `RegisterMe`. Promoting `registerme` + `abs-site` is the only route that admits them, and `tools/gen_creationfunc.py` already generates their C++ bodies.
- **What to Try First:** Promote `registerme`, `abs-site`, and `bracket` from sizing-only candidates to active pin/lane writers; validate on one delinked unit's `??0RegisterMe@X@@QAE@XZ` + `X::creationFunc` pair via `tools/gen_creationfunc.py`, then run across all `1,151` net-new rows.
- **Confidence:** **High**

---

### 2. Auto-derive `__ehhandler$` funclet pins + instantiate VC 7.1 Dinkumware STL v3.13 templates
- **Kind:** 1. BORROWED CODE (paired with 2. ONE FIX, MANY FUNCTIONS)
- **Covered Buckets & Functions:**
  - `callee-unnamed: 16` (`tags eh 10`, example `std::_Uninit_fill_n<_XGAME_FIND_DATA *,unsigned int,_XGAME_FIND_DATA,std::allocator<_XGAME_FIND_DATA> >` in `LevelLoader.obj`, plus 10 unnamed `__ehhandler$` funclets `0x0015323A`, `0x00153244`, `0x0015324E`, `0x00153262`, `0x0015326C`, `0x0015328A`, `0x00153294`, `0x0015329E`, `0x001532A8`, `0x001532B2`, plus `vector<Slot>::_Buy 0x001030F8` and `_Ucopy 0x00100BDC`) in [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L106-L112).
  - `stl-reloc: 69` (`tags eh 61`, example `std::char_traits<char>::find`, rank 324, 25 B, `BeepTDF.obj`) in [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L211-L216), `std::list<SwampScriptManager::ScriptTimerEvent,...>::_Buynode` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L632)), and `0x0380F3` `?insert@?$_Tree@...` in `BeepFileSystem.obj` (`match_one 100 + bytes`, which also unblocks `??0WhammyPropMain` and `??_GWhammyPropMain` in `Whammy.obj`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1069), [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1124)).
  - All 12 `std::` template stems in [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L166-L184) (**`163` rows: `96` pool, `67` uncut; `27,326` bytes**): `_Insert_n` (`24` rows, `12,671` B), `_Uninit_copy` (`21`), `_Buynode` (`18`), `_Uninit_fill_n` (`18`), `_Copy_backward_opt` (`7`), `erase` (`5`), `_Copy` (`4`), `reserve` (`3`) ([02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L48-L78)).
- **Borrowed Library, Version & File Mapping:**
  - **Dinkumware C++ Standard Library v3.13 (`_CPPLIB_VER == 313`)**, as shipped verbatim with **Visual C++ .NET 2003 (`cl 13.10.3077`)** under `Vc7\include\`:
    - `Vc7\include\memory` -> `std::_Uninit_copy`, `std::_Uninit_fill_n`
    - `Vc7\include\xutility` -> `std::_Copy_backward_opt` (a VC 7.1-specific `_Ptr_cat` helper), `std::_Copy`
    - `Vc7\include\vector` -> `std::vector::_Insert_n`, `_Buy`, `_Ucopy`, `_Ufill`, `_Tidy`, `reserve`, `_Incsize`
    - `Vc7\include\list` -> `std::list::_Buynode`, `std::_List_nod::_Node`
    - `Vc7\include\xtree` -> `std::_Tree::_Buynode`, `insert`, `erase`, `_Erase`, `_Tidy`
    - `Vc7\include\xstring` & `Vc7\include\iosfwd` -> `std::basic_string`, `std::char_traits<char>::find`
    - `Vc7\include\deque` & `Vc7\include\xmemory` -> `std::deque`, `std::allocator`
- **Why It Is Cheap:**
  - Notice that every `__ehhandler$` address listed in `callee-unnamed` (`0x0015323A` through `0x001532B2`) sits **exactly `0x0A` (10) bytes apart** (`mov eax, offset FuncInfo; jmp ___CxxFrameHandler` in `.text$x`). When T12 instantiated STL templates with EH frames, the bodies compiled **byte-identically** and shifted out of `stl-reloc` into `callee-unnamed` solely because PDBs do not publish `S_PUB32` symbols for compiler-generated `__ehhandler$<mangled_fn>` thunks.
  - Because `61` of the `69` rows in `stl-reloc` also carry the `eh` tag ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L216)), they share this exact hidden reloc blocker. Every named function `F` starting with `mov eax, <imm32>; call __EH_prolog` deterministically identifies `<imm32>` as `__ehhandler$<decorated_name_of_F>` with zero symbol invention.
- **What to Try First:** Run a disassembly script over all named functions calling `__EH_prolog` to auto-emit sized `disasm-verified` pins for their `.text$x` `__ehhandler$<decorated_name>` thunks; immediately finish the 10 `callee-unnamed` rows (`T12.c1`/`c16`), then instantiate `stl-reloc` rows directly from `Vc7\include\` headers (the `T10.1` route noted at [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L248)).
- **Confidence:** **High**

---

### 3. Disasm-verify 6 high-fanout `site-corr` game callees to unblock ~50 pool rows and 2 clone families
- **Kind:** 2. ONE FIX, MANY FUNCTIONS
- **Covered Buckets & Functions:**
  - `reloc-provisional: 215` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L225-L230)) and `site-corr` single-target blockers in [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L191-L227):
    1. `0x000F8CEF` `?PlayHint@Vince@@QAEXABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@0@Z` -> sole blocker for **`20` pool + `1` uncut rows (`4,577` B)**, top family `DoProgressHint` ([02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L203)).
    2. `0x000B8AFF` `?Create@SwampParticleManager@@QAEPAVFireFlyNode@@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@0_N@Z` -> sole blocker for **`14` pool rows (`4,285` B)**, top family `Add` ([02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L204)), plus multi-blocker ctors `??0MrsGMain` and `??0BlenderMain` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1048), [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1055)).
    3. `0x000F52DA` `?DoCelebration@Vince@@QAEXXZ` -> sole blocker for **`5` pool rows (`1,056` B)**, top family `AnimationFinished` ([02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L208)).
    4. `0x000F5A06` `?DropObjectNow@Vince@@QAEX_N@Z` -> sole blocker for **`3` pool rows (`222` B)**, top family `InvalidateScript` ([02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L214)).
    5. `0x000F69A7` `?PutOutFire@Vince@@QAEXXZ` -> sole blocker for **`2` pool rows (`315` B)**, top family `EnteringRegion` ([02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L222)).
    6. `0x000F4B90` `?GetStandardAnimation@MonsterMain` (`site-corr`) -> blocks `??0WhammyResultFrozenMain` + `??_GWhammyResultFrozenMain` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1093)) and the **5 identical 112-byte `<ctor>` clones** with call shape `WhammyResultScript::<ctor> > SwampSceneNode::GetScript > MonsterMain::GetStandardAnimation > ??4?$ResourceHandle@VVertexShaderResource > GatorNode::StartAnimation > SwampScript::RegisterTimerEvent` ([02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L117)).
- **Why It Is Cheap:** Six pin promotions (pure disassembly verification, zero C++ trial-and-error) directly free **49+ pool rows (`>11 KB`)** — averaging `>8` functions freed per pin — and unlock two cookie-cutter clone families (`11` `DoProgressHint` rows across just 2 call shapes at [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L60), [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L116), [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L121), plus the `5` 112-byte `WhammyResult*` ctors).
- **What to Try First:** Promote `0x000F8CEF` (`Vince::PlayHint`) and `0x000B8AFF` (`SwampParticleManager::Create`) to `disasm-verified`, match one `DoProgressHint` implementation, and stamp it across the remaining `DoProgressHint` rows.
- **Confidence:** **High**

---

### 4. Verify 7 VC 7.1 `libcmt.lib` CRT symbols (`_memmove`, `__chkstk`, `__CIfmod`, `__CIacos`, `_strncmp`, `_strstr`, `__ftol2`)
- **Kind:** 1. BORROWED CODE
- **Covered Buckets & Functions:**
  - Single-target CRT blockers in [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L205-L221):
    - `0x00140E20` `_memmove` (`site-corr`: **`7` pool + `3` uncut rows, `3,486` B**, top family `_Uninit_copy`)
    - `0x0014205E` `__CIfmod` (`site-corr`: **`5` pool + `1` uncut rows, `1,780` B**, `Evaluate`)
    - `0x00142078` `__CIacos` (`site-corr`: **`4` pool rows, `990` B**, `SetDirectionFixed`)
    - `0x00142220` `_strncmp` (`site-corr`: **`3` pool rows, `1,089` B**, `AnimationTrigger`)
    - `0x00141C10` `__chkstk` (`none`, `multi-public,proto-mismatch`: **`3` pool rows, `727` B**, `SortGeometry` at [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L213); **`1` `callee-unnamed` row** at [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L111); **`1` Near-lane single-target row** at [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L540))
    - `0x00142C70` `_strstr` (`site-corr`: **`2` pool rows, `371` B**, `SetPresentationParameters`)
  - Plus `0x00141F74` `__ftol2` (`site-corr`, blocking `??0ChaptersMenu` and `??_GChaptersMenu` at [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1073)).
- **Borrowed Library, Version & File Mapping:**
  - **Microsoft Visual C++ .NET 2003 C Runtime (`Vc7\crt\src\intel\` / Xbox XDK `libcmt.lib`, v7.10.3077)**:
    - `Vc7\crt\src\intel\MEMMOVE.ASM` (`_memmove`)
    - `Vc7\crt\src\intel\CHKSTK.ASM` (`__chkstk` / `__alloca_probe`)
    - `Vc7\crt\src\intel\STRNCMP.ASM` (`_strncmp`)
    - `Vc7\crt\src\intel\STRSTR.ASM` (`_strstr`)
    - `libcmt.lib` (`ftol2.obj` -> `__ftol2`; pentium4 x87 math wrappers `_CIfmod` -> `__CIfmod`, `_CIacos` -> `__CIacos`).
- **Why It Is Cheap:** Notice *why* `0x00141C10` failed automated naming with `multi-public,proto-mismatch`: Microsoft's `CHKSTK.ASM` declares **both** `PUBLIC __chkstk` and `PUBLIC __alloca_probe` at byte offset `0` of the same function! Comparing retail bytes at `0x00140E20..0x00142C70` directly against XDK / VC 7.1 `libcmt.lib` object members verifies exact names and extents in minutes, freeing **30 single-target functions (`>8.4 KB`)**.
- **What to Try First:** Byte-verify `0x00140E20` (`_memmove`) and `0x00141C10` (`__chkstk`) against `libcmt.lib` and promote both pins to `disasm-verified` to immediately unblock 15 functions.
- **Confidence:** **High**

---

### 5. Break the Constructor + `??_7` Vtable (`site-corr`) + Folded `??_G` Deadlock
- **Kind:** 2. ONE FIX, MANY FUNCTIONS
- **Covered Buckets & Functions:**
  - `??_G rows: 78` (`wall-vtable-relink 52`; `identical lane reloc-provisional: 44`, `near lane reloc-provisional: 11`) in [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1023-L1085) — e.g., all 5 `BeepFile.obj` handlers (`FileHandler`, `MemoryFileHandler`, `StandardFileHandler`, `ZipFileHandler`, `AsyncFileHandler`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1032-L1036)) and all 3 `FrontEndUI.obj` menus (`FrontEndMenu`, `ExtrasMenu`, `ChaptersMenu`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1071-L1073)).
  - `wall-vtable-relink: 15` in Identical ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L94-L100): `MuseumStartBattleRegionMain::MuseumStartBattleRegionMain` [bytes equal], `??0BubbaTrapRegionMain` [bytes equal], `??0KosmoEnter`, `??0MuseumUpperDeckRegionMain`, `??0LiftMain`, `??0ClockFigureMain`).
  - `<ctor>` (`134` name-blocked pool rows, `34,347` B) in [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L263).
- **Why It Is Cheap:** Under `/OPT:ICF`, `link 7.10` folds identical `??_GX@@UAEPAXI@Z` COMDATs across sibling subclasses onto one shared VA (e.g., `0x00025012` or `0x000223AC`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L99)). Without a `??_GX` fold-alias pin at vtable slot 0, `??_7X@@6B@` stays `site-corr` or triggers a slot-0 relink overlap (`C0430`), blocking `??0X`, which in turn blocks `??_GX` (`C0320`). Resolving each `??_7X@@6B@` + slot-0 `??_GX` fold-alias pin yields **2 matched functions per class** (`~80–95` functions across `~40–45` explicitly listed classes).
- **What to Try First:** Emit the 4 missing slot-0 `??_G` fold-alias pins at `0x00025012` and `0x000223AC` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L99)) to claim the already-byte-equal `wall-vtable-relink` ctors, then promote the 5 `??_7*FileHandler@@6B@` vtables (`0x001CDC3C`..`0x001CDD2C`) in `BeepFile.obj` for 10 immediate wins (`5` ctors + `5` `??_G`s).
- **Confidence:** **High**

---

### 6. Auto-pin `.rdata` `__real@` float literals by x87 opcode, resolve `va-two-names` (`0x001CBB8C`), and mangle PDB `S_LDATA32`/`S_GDATA32` records
- **Kind:** 2. ONE FIX, MANY FUNCTIONS (also breaks `wall-data-name` under 3. DOUBTFUL WALLS)
- **Covered Buckets & Functions:**
  - `reloc-data: 112` Identical (`float 83`, `one unresolved target 68`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L239-L244)) and `reloc-data: 43` Near (`float 39`, `one unresolved target 11`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L496-L501)).
  - Single-target `abs` `none` blockers in [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L275-L284) and [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L209-L225): `0x001CBB8C` (`va-two-names`, `4` pool + `1` uncut, `1,001` B, `Message`), `0x001EAFA8` (`no-public`, `3` rows, `CheckLine`), `0x001EBE30` (`2`, `CreateDefinedLight`), `0x001EBE3C` (`2`, `Render`), `0x001FCB9C` (`2`, `Apply`), `0x001ED924` (`2`, `CanChaseTo`), `0x001ED858` (`2`, `TimerEvent`), `0x00238C20` (`2`, `GetFileInfo`).
  - `wall-data-name: 4` Identical (`LevelLoader::RequestVoodooShop`, `0x0021EEF0`..`FC`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L87-L92)) and `wall-data-name: 2` Near (`GetBeadDest` + `UIBeadMain`, `0x0021EE68`, and `ReadErrorHalt`, `0x00238C28`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L111), [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L354-L360)).
- **Why It Is Cheap:**
  1. `name_sites --promote-data` currently requires *one* PDB `S_PUB32` public at the proto VA ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1018)). Yet `74%`–`91%` of `reloc-data` functions are `float`-tagged, and `link 7.10` routinely omits or merges `S_PUB32` records for `.rdata` float constants (`0x001C8xxx`..`0x001FCxxx`). Whenever a retail x87 `dword ptr` / `qword ptr` opcode reads `.rdata` with no named `S_GDATA32`/`S_LDATA32` symbol there, `cl 13.10` **deterministically** names the COMDAT symbol `__real@<8-or-16-big-endian-hex>` from the retail IEEE-754 bytes themselves (cf. manual pin `__real@3f8ccccd (1.1f) -> 0x001F9EC0` at [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L92)).
  2. `wall-data-name` states `a data target's only name is undecorated (PDB data records, C0129)` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L88)), and `.data` `no-public` items (`0x0021xxxx`..`0x0023xxxx`) are file/function-scope `static`s stored as `S_LDATA32` in per-module PDB streams. Combining a PDB `S_LDATA32`/`S_GDATA32` record's undecorated name with its CodeView `type_index` (`pdb_types`) deterministically reconstructs VC 7.1's mangled COFF symbol `?<name>@@3<mangled_type>A` without inventing anything.
  3. `0x001CBB8C` (#1 single-target gap: 5 rows) has two folded publics (`va-two-names`) and needs only a fold-alias data pin.
- **What to Try First:** Pin `0x001CBB8C` (`5` `Message` rows freed), then run an x87-opcode `.rdata` pass to auto-emit `__real@<hex>` pins starting with `0x001EAFA8`, `0x001EBE30`, `0x001EBE3C`, `0x001ED858`, `0x001ED924`, and `0x001FCB9C`.
- **Confidence:** **High**

---

### 7. Cut the 3 settled M27 edge units (`FrontPorch.obj`, `ManorHouse.obj`, `VinceHang.obj`) and lift the `stdsig` policy filter
- **Kind:** 4. ANYTHING ELSE CHEAP (with 2. ONE FIX, MANY FUNCTIONS)
- **Covered Buckets & Functions:**
  - `Edge proposal (no cut)` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L742-L749)) and `Outside, unit not delink` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L51), [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1138), [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1149)):
    - `FrontPorch.obj#345` (`0x09248D-0x0940DC`): start `RagDollMain::AnimationFinished` -> `k1 0x03F9AB`; frees **`20` identical + `11` near = `31` rows**.
    - `VinceHang.obj#491` (`0x127B51-0x1286DB`): end `VinceHang::'scalar deleting destructor'` -> `D113 0x1349BD`; frees **`4` identical + `3` near = `7` rows**.
    - `ManorHouse.obj#338` (`0x08C7E3-0x08CAAB`): end `ManorHouseLevelMain::'scalar deleting destructor'` -> `D113 0x0244CE`; frees **`3` identical rows**.
  - `stdsig: 2` in Near (`CritterManager::FindAllMatching`, rank 300, 143 B, `Critter.obj`, + rank 347; [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L508-L514), [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L582)), plus `stdsig-reloc: 34` Identical (`BeepFile::SetReadErrorHandler`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L218-L224)) and `stdsig-reloc: 5` Near (`GetLocalizedDateString`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L475-L480)).
- **Why It Is Cheap:** Those 3 units were held back only because their start/end COMDAT methods (`RagDollMain::AnimationFinished`, `ManorHouseLevelMain::'scalar deleting destructor'`, `VinceHang::'scalar deleting destructor'`) were **ICF-folded into other units' `.text` ranges** (`0x03F9AB` in `ScareHouse.obj` [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1125), `0x0244CE`, and `0x1349BD` in `Whammy.obj` [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1093)). Cutting the 3 units without their folded-away edge COMDATs immediately admits **41 rows**. Meanwhile, `stdsig` explicitly notes `the library filter is policy, not a wall` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L253)).
- **What to Try First:** Delink `FrontPorch.obj#345` (`31` rows admitted) and enable VC 7.1 `<string>`/`<vector>` headers on `CritterManager::FindAllMatching`.
- **Confidence:** **High**

---

### 8. Bank 38+ already-byte-equal or pre-sized rows blocked by `relink.py` COMDAT folding, cut-neighbour extents, fold-alias names, and missing pin sizes
- **Kind:** 4. ANYTHING ELSE CHEAP
- **Covered Buckets & Functions:**
  - `relink-refused: 16` (`objdiff 100 and bytes equal`, e.g., `SwampNodeManager::SwampNodeManager` in `Onion.obj`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L163-L169)).
  - `cut-wall-attempted` (**4 rows already `bytes equal`/`bytes match`**: `JimmyEvilPlanCutscene::AnimationFinished` + rank 2352 at [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L151-L156); `Crawdaddy::creationFunc` at [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L414-L419); `??1VinceCarRide@@UAE@XZ` at `0x042737` needing `FUN_00042BFD` pinned at [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1126)), plus `cut-extent` (`6` rows: `WalkWayIntactMain::WalkWayIntactMain`, `HoldText::HoldText`, etc., [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L199-L205), [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L458-L464)) and `cut-nosym: 1` (`PropellerMain::~PropellerMain`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L192-L198)).
  - `refused-by-tool: 1` (`BoatgateRegionMain::'scalar deleting destructor'`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L75-L81)), 4 `matched already` fold-name `??_G` rows (`??_GWheelPlatformAMain`, `??_GAreaLoadRegionMain`, `??_GVoodooShopVinceMain`, `??_GVinceFlat`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1089-L1092)), and 3 `pin-only-alias` rows (`?EnteringRegion@FireRegionMain`, `?AnimationFinished@RagDollMain` [bytes match], `??0Subtitle@HUDUI` [bytes match], [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1123-L1128)).
  - `17` named `[site-corr]` functions in `Name not admitted, size -: 98` whose exact `ghidra-extent` sizes are already computed on [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L914-L1006) (12 cutscene `Init` methods such as `?Init@VinceMeetsJimmyCutscene@@MAEXXZ` + 5 constructors such as `??0ZapHatMain@@QAE@PAVSwampSceneNode@@@Z`).
- **Why It Is Cheap:** `22+` of these functions **already compile to identical bytes**. Teaching `tools/relink.py` to deduplicate identical `IMAGE_SCN_LNK_COMDAT` copies at `retail_folds.jsonl` VAs (matching `link.exe /OPT:ICF`), adding 10 tail-neighbour boundary pins, renaming 8 fold-alias rows to their own TU's class, and applying the 17 pre-computed `ghidra-extent` sizes harvests immediate matches without writing new C++.
- **What to Try First:** Pin the 4 `cut-wall-attempted` tail neighbours + `PropellerMain::~PropellerMain` for 5 instant wins, then add ICF COMDAT deduplication to `tools/relink.py` for the 16 `relink-refused` rows.
- **Confidence:** **High**

---

### 9. Match `xbfont.obj` and pin official Xbox XDK `d3d8.h` / `dsound.h` / `xbox.h` symbols
- **Kind:** 1. BORROWED CODE (also frees 1 `wall-data-name` row under 3. DOUBTFUL WALLS)
- **Covered Buckets & Functions:**
  - `WordWrapCallback` (`rank 540, 33 B, xbfont.obj`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L242)), `CXBFont::Create` (`0x000FFC12`, blocking `ReadErrorHalt`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L359)), and `0x000FFE41` `?DrawText@CXBFont@@QAEJMMKPBGKM@Z` (`site-corr`, blocking **`5` pool rows, `2,049` B** in `Render`, [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L206)).
  - `SetTextureStageState` in `wall-data-name` (`byte-equal`, `needs _D3D__TextureState at 0x001672E0`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L92)), plus single-target reloc gaps `0x001672E4` (**`2` pool rows, `1,818` B**, `FinishRender`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L279), [02_family_census.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/02_family_census.md.txt#L215)) and `0x1676B8` (**`3` pool rows**, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L277)).
  - `0x0D8BD2` `?SetPosition@IDirectSoundStream@@QAGJMMMK@Z` (`SoundStreamer.obj`, already `100`, needs `_IDirectSoundStream_SetPosition@20` at `0x0017A28A`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1127)), plus `_GetTickCount@0` (`0x0014A4D9`, `code identical`) and `_XPhysicalFree@4` (`0x0001785A`) in `callee-unnamed` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L111)).
- **Borrowed Library, Version & File Mapping:**
  - **Microsoft Xbox SDK (XDK ~5455–5659, mid-2003)**:
    - `Samples\Xbox\Common\Src\xbfont.cpp` & `Include\xbfont.h` -> `CXBFont::Create`, `CXBFont::DrawText`, `WordWrapCallback`
    - `Include\d3d8.h` & `Lib\d3d8.lib` -> inline `IDirect3DDevice8::SetTextureStageState` and exported C arrays `extern "C" DWORD D3D__TextureState[4][D3DTSS_MAX]` (`_D3D__TextureState`) and `extern "C" DWORD D3D__RenderState[...]` (`_D3D__RenderState`)
    - `Include\dsound.h` & `Lib\dsound.lib` -> inline `IDirectSoundStream::SetPosition` calling `_IDirectSoundStream_SetPosition@20`
    - `Include\xbox.h` & `Lib\xapilib.lib` -> `_GetTickCount@0`, `_XPhysicalFree@4`
- **Why It Is Cheap:**
  - [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L92) treats `_D3D__TextureState` as an unverified `xbsymdb` guess (`D3D_g_DeferredTextureState`), when in fact `_D3D__TextureState` and `_D3D__RenderState` are **official `extern "C"` symbols in Microsoft's XDK `d3d8.h` header and `d3d8.lib` library**!
  - Furthermore, `0x001672E4` (`no-public`, blocking 2 `FinishRender` rows) is **`0x001672E0 + 4` (`D3D__TextureState[0][1]`)**, and `0x001676B8` (`+0x3D8`, blocking 3 rows) falls inside the adjacent `_D3D__RenderState` table (`sizeof(D3D__TextureState) == 4 * 32 * 4 == 0x200`).
- **What to Try First:** Pin `_D3D__TextureState` (`0x001672E0`, size `0x200`) and `_D3D__RenderState` from XDK `d3d8.lib`, pin `_GetTickCount@0` (`0x0014A4D9`) and `_IDirectSoundStream_SetPosition@20` (`0x0017A28A`), and disasm-verify `CXBFont::DrawText` (`0x000FFE41`) against XDK `xbfont.cpp` to free 5 `Render` rows.
- **Confidence:** **High**

---

### 10. Identify and pin the two shared unnamed code helpers `0x0002DF55` and `0x0002DE9D`
- **Kind:** 4. ANYTHING ELSE CHEAP
- **Covered Buckets & Functions:**
  - `0x0002DF55 (unnamed code)` blocking 4 ctor + `??_G` pairs (**8 rows**): `??0HannahMain`/`??_GHannahMain` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1030)), `??0PitFrogMain`/`??_GPitFrogMain` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1039)), `??0HealthUI`/`??_GHealthUI` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1065)), and `??0VinceSwing`/`??_GVinceSwing` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1083)).
  - `0x0002DE9D (unnamed code)` blocking 3 ctor + `??_G` pairs (**6 rows**): `??0FanBoatWake`/`??_GFanBoatWake` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1087)), `??0WhammyProjectileMain`/`??_GWhammyProjectileMain` (`attempted-open`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1109)), and `??0SwampCamera`/`??_GSwampCamera` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1113)).
- **Why It Is Cheap:** Two adjacent VAs (`0xB8` bytes apart, called from 7 unrelated constructors — characteristic of folded COMDAT member helpers) gate **14 functions**.
- **What to Try First:** Compare the call sites to `0x0002DE9D` in `??0WhammyProjectileMain` and `0x0002DF55` in `??0HannahMain` against their prototype PDB twins and pin both callees.
- **Confidence:** **High**

---

### 11. Doubt `wall-d45: 21` — use `<xmmintrin.h>` scalar `_mm_rsqrt_ss` on `float` locals (no `and esp, -16`)
- **Kind:** 3. DOUBTFUL WALLS
- **Covered Buckets & Functions:**
  - `wall-d45: 21` (`float 13`; `BeepState::GetTSC`, `InitCurve`, `CheckAttackDir`, `TrainingSignMain::FrameTick` [`1 attempt`], plus `AABox` and `C0219`/`C0324` `rsqrtss` rows) in [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L61-L67).
- **Why the Wall Verdict Is Doubtful:**
  - The headline verdict (`cl 13.10 has no __rdtsc intrinsic (C0084); permanent wall`) is final for `BeepState::GetTSC` (`rdtsc`) and `fsincos`, **not** for `rsqrtss`.
  - Rows such as `CheckAttackDir` (`rsqrtss inline asm via ebp slots, no and esp`) and `TrainingSignMain::FrameTick` (`1 attempt`) were classified as inline-asm walls because `<xmmintrin.h>` `__m128` variables often trigger `and esp, -16`. However, in `cl 13.10.3077`, `and esp, 0FFFFFFF0h` is emitted **only when a 16-byte-aligned `__m128` local or temporary spills to the stack**. Chaining VC 7.1 `<xmmintrin.h>` scalar `_ss` intrinsics (`_mm_load_ss(&f)`, `_mm_rsqrt_ss(...)`, `_mm_mul_ss(...)`, `_mm_store_ss(&out, ...)`) on 4-byte `float` locals keeps `__m128` values strictly in `xmm` registers, addresses `[ebp - disp]` without `and esp, -16` (or frameless `[esp + disp]` under `/Oy`), uses no `__asm` (D45-compliant), and leaves no PDB symbol records (D78-compliant).
- **What to Try First:** Test register-only `<xmmintrin.h>` `_mm_load_ss` / `_mm_rsqrt_ss` / `_mm_mul_ss` / `_mm_store_ss` expressions (declaring **zero** `__m128` locals) on `CheckAttackDir` and `TrainingSignMain::FrameTick`, with and without `/arch:SSE`.
- **Confidence:** **Medium**

---

### 12. Doubt Near-lane `wall-vtable-relink: 12` (`C0412`) — admit constructor vptr-store provenance
- **Kind:** 3. DOUBTFUL WALLS
- **Covered Buckets & Functions:**
  - `wall-vtable-relink: 12` in Near ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L361-L367)): 7 rows already at **`objdiff 100, only the vptr store masked`** (`ChuteKillerDilloMain`, `FrogOfMysteryMain`, `GateFrogMain`, `MrsGCollapsedMain`, `TrailerFrogMain`, `VinceLaundryCar` + `??_GVinceLaundryCar` at [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L1117), and `VinceWalkOut`), plus the `0x000E2D89` slot-0 fold overlap row.
- **Why the Wall Verdict Is Doubtful:** `pin_rows` rejected all 7 vtables (`C0412`) because `vtable-slots` requires exact prototype vtable layout (`vtable-differs` fails whenever a base class gained/lost a virtual slot between proto and retail — expected in the Near lane!) and `slot-names` fails on inherited/folded/`site-corr` slot entries. Yet in VC 7.1 single inheritance, a verified constructor (`objdiff 100`) writing `mov dword ptr [this], <rdata_va>` immediately after `Base::Base()` **uniquely proves** from retail disassembly that `<rdata_va>` is `??_7<Class>@@6B@`.
- **What to Try First:** Add a `ctor-vptr` rule to `pin_rows.py` for `objdiff 100` single-inheritance constructors and claim all 7 rows + `??_GVinceLaundryCar`.
- **Confidence:** **High**

---

### 13. Doubt `wall-dir32: 9` — suppress false `DIR32` synthesis on non-pointer immediates and support `symbol + addend`
- **Kind:** 3. DOUBTFUL WALLS
- **Covered Buckets & Functions:**
  - `wall-dir32: 9` (`BeepSetMemoryCheckpoint` in `BeepAlloc.obj`, `??0AllocationTracker`, false `DIR32 DAT_80000000` on `0x80000000` x2, false `DIR32` on `0x10000/0x50000` tag immediates [`bytes match`], false `DIR32` on displacements `0x10014/0x10018`, local label in `push imm32` [`bytes match`]) in [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L68-L74).
- **Why the Wall Verdict Is Doubtful:** Because `.xbe` images load at `0x00010000` without `.reloc` tables, the delinker inferred false `DIR32` relocations on integer/bitmask constants (`0x80000000`, `0x10000`, `0x50000`) and large struct displacements (`[reg + 0x10014]`, `[reg + 0x10018]`) simply because `0x10000..0x50018` falls inside the XBE VA range and `0x80000000` hit a bogus Ghidra `DAT_80000000`. And for true `global_struct.field` accesses (`C0155`), COFF `IMAGE_REL_I386_DIR32` natively encodes `symbol + offset` via the in-place 32-bit addend.
- **What to Try First:** Filter out `DIR32` candidates outside loaded XBE section bounds (removing `0x80000000`), exclude unscaled `[base_reg + disp32]` struct displacements, and emit `sym + addend` COFF `DIR32` relocs when an immediate points inside `[sym_va, sym_va + sym_size)`.
- **Confidence:** **High**

---

### 14. Doubt `wall-d78` (`C0076` `/O1` inliner wall + `CutsceneDriver::Cleanup`) and `wall-thinker` (`DollyMain::SetState`)
- **Kind:** 3. DOUBTFUL WALLS
- **Covered Buckets & Functions:**
  - `6` of `7` rows in Identical `wall-d78: 7` (`C0076`: `Frustum::Frustum`, `FFlyData` ctor, `SwampCamera` ctor, `FFlyEmitter` ctor, `ZoneNode` ctor, `ProjectModelShadow::Render`) in [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L120-L126).
  - Both rows in Near `wall-d78: 2` (`CutsceneDriver::Cleanup` + companion calling `SoundManager::SetMute` `0x000B9E3C` in `Cutscene.obj`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L385-L391)), `RockChunkMain::RockChunkMain` (`RatRaceRodeo.obj`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L378-L384)), and `DollyMain` `SetState` in Near `wall-thinker` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L402)).
- **Why the Wall Verdicts Are Doubtful & What to Try Instead:**
  1. **`C0076` `/O1` inliner wall (5 rows):** [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L125) notes: `FFlyEmitter ctor +0x10: /O1 keeps Matrix() and Matrix::Identity() out of line; __forceinline byte-equal but barred (D116/D117); /Ot /O2 change the prologue`. In `cl 13.10`, `/O1` (`= /Og /Os /Oy /Ob2 /Gs /GF /Gy`) keeps `push ebp; mov ebp, esp` to save 1 SIB byte per stack access *and* throttles the `/Os` inliner budget; adding `/Ot` or `/O2` while `/Oy` stays active omits `ebp` and changes the prologue! Compiling with **`/O2 /Oy-`** (standard VS.NET 2003 Release with `Omit Frame Pointers = No`) unlocks `/Ot` inlining of `Matrix()`, `Matrix::Identity()`, and `AABox()` **without `__forceinline`** while keeping the `ebp` prologue intact. (Conversely, re-checking `RatRaceRodeo.obj` under `/O1 /Oy /Ob1` already gives `100, bytes, masked 0` on `RockChunkMain::RockChunkMain`, [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L383).)
  2. **`ProjectModelShadow::Render` (`??_H` for 4 `Matrix` locals):** Separate variables `Matrix m0, m1, m2, m3;` never emit `??_H` (matching `SwampShadow::Render`), whereas declaring a **C array `Matrix m[4];`** in `ProjectModelShadow::Render` makes `cl 13.10` emit `call ??_H(m, sizeof(Matrix), 4, &Matrix::Matrix)` with zero change to `Vector4` or `SwampShadow::Render`.
  3. **`CutsceneDriver::Cleanup` (`2` Near rows):** `0x000B9E3C` (`SoundManager::SetMute`)'s own retail disassembly (`ret 8`) directly attests the 2-argument retail signature under your fixed evidence rules.
  4. **`DollyMain::SetState`:** Binding an lvalue reference local (`const ResourceHandle<T>& tmp = Fetch(...); ResourceHandle<T> ah(tmp);`, permitted by D117 at [01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L83)) prevents `c1xx.dll` RVO copy-elision so `Fetch`'s return temporary stays in dead arg slot `[ebp+8]` and copy-constructs `ah` at `[ebp-4]`.
- **What to Try First:** Test `Matrix m[4];` on `ProjectModelShadow::Render` and `/O2 /Oy-` on `FFlyEmitter` / `SwampWorld.obj` (`Frustum::Frustum`), checking all already-matched rows in each TU.
- **Confidence:** **Medium**

---

### 15. Match `unzip.obj` directly from Gilles Vollant's `minizip 0.15` (`zlib 1.1.4/contrib/minizip/unzip.c`)
- **Kind:** 1. BORROWED CODE
- **Covered Buckets & Functions:**
  - `unzGetCurrentFileInfo` (`rank 743, 39 B, unzip.obj`), `0x00038B65`, and `static unzlocal_GetCurrentFileInfoInternal 0x000388BB` in `unit-coupled: 9` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L113-L118)), plus `unzip.obj`-range single-target reloc gaps `0x0387E3` and `0x038CC6` ([01_pool_buckets.md.txt](file:///j:/Projects/Voodoo%20Vince%20Decompile/.run/7.1/partner/whats_left_kit/01_pool_buckets.md.txt#L286-L287)).
- **Borrowed Library, Version & File Mapping:**
  - **minizip 0.15** by Gilles Vollant (`contrib/minizip/unzip.c` and `unzip.h`, distributed in **zlib 1.1.3 / 1.1.4**, March 2002 — before zlib 1.2.0 / minizip 1.00 added `unzOpenCurrentFilePassword`/crypt).
- **Why It Is Cheap:** T12.c16 observed `static unzlocal_GetCurrentFileInfoInternal 0x000388BB must match first (custom eax convention, same-unit only; D127)`. Under `/O1`/`/O2`, `cl 13.10` automatically assigns an intra-module `eax` register parameter to non-address-taken `static` (`#define local static`) C functions when compiled alongside their callers in `unzip.c`. Compiling verbatim `zlib-1.1.4/contrib/minizip/unzip.c` matches the `static` internal function and its public callers in one batch.
- **What to Try First:** Drop `zlib-1.1.4/contrib/minizip/unzip.c` into `unzip.obj`'s TU and verify `0x000388BB` (`unzlocal_GetCurrentFileInfoInternal`), `unzGetCurrentFileInfo`, and `0x00038B65` together.
- **Confidence:** **High**

---

## Recommended Starting Trio (Do These Three First)

> [!TIP]
> Running **#3**, **#2**, and **#1** first (folding **#4**'s 7 CRT pins into **#3**'s quick pin pass) maximizes immediate gate velocity before touching any per-function codegen puzzles.

1. **Do #3 first (promote the 6 top `site-corr` game callees — and verify #4's 7 `libcmt.lib` CRT pins in the same sitting):** Pure symbol verification with zero compiler guesswork, immediately unblocking **49+ pool rows** (`~80` rows combined with the 7 CRT pins) and opening the cookie-cutter `DoProgressHint` (`11` rows) and 112-byte `WhammyResultScript` ctor (`5` rows) families.
2. **Do #2 second (auto-pin `__ehhandler$<decorated_name>` thunks from `__EH_prolog` setups + instantiate VC 7.1 `Vc7\include\` STL headers):** Immediately claims **10 already-byte-exact `callee-unnamed` rows** and unlocks **`69` `stl-reloc` / `96` pool `std::` rows** from verbatim Microsoft/Dinkumware headers on disk.
3. **Do #1 third (enable writers for `registerme`, `abs-site`, and `bracket` + run `tools/gen_creationfunc.py`):** Turns already-tested, zero-conflict `pool_buckets.py` logic into **`1,151` settled ambiguous-lane rows** (`767` boilerplate `RegisterMe` constructors, `70` `creationFunc`s ready for `tools/gen_creationfunc.py`, and `303` `bracket` rows).
