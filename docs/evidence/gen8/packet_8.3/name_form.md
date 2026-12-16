# Name form for non-public prototype records (C2, C3) and XDK table offsets (C6), for the 8.3 ruling

8.3 T2.c2. Script: `PY docs/evidence/gen8/packet_8.3/name_form.py` (read-only; trial compiles on scratch copies, deleted;
nothing written under config/ or src/). Every quoted line below is its output. Classes: census_8.2.md:86-136.

## 1. What our object emits vs what retail carries

Trial compiles (cl 13.10, msvc71.compile_one, unit flags + /I<src>). Neither row is written in src/; the trial adds
only the PDB-typed static and a stand-in caller (body: one data ref / one call).

- C2 row 0x000FFE20 `?WordWrapCallback@@YAMG@Z`, key 0x00239964, record `g_CurrentFont` (S_LDATA32, xbfont.obj, C++,
  file scope, type `const CXBFont*`). Scratch xbfont.cpp, `/O1 /Oy`:
  - ours: `reloc +0x2 DIR32 -> sym _g_CurrentFont class 3 (static) section 30 (.bss) type 0x0 addend 0x0`
  - retail delinked: `reloc +0x9 DIR32 -> sym DAT_00239964 class 2 (external) section 0 (UNDEF) type 0x20 addend 0x0`
- C3 row 0x0003A975 `_inflate_trees_bits`, key 0x0003A5F0, record `huft_build` (S_LPROC32, inftrees.obj, C, cdecl,
  LF_PROCEDURE 0xaaa6). Scratch inftrees.c, `/O1 /Oy` (inftrees opt is `unknown`: sibling inflate.obj flags;
  `#pragma auto_inline(off)`: without it /O1 inlined the stand-in and no reloc was emitted):
  - ours: `sym _huft_build class 3 (static) section 3 (.text) type 0x20`;
    `reloc +0x19 REL32 -> sym _huft_build class 3 (static) section 3 (.text) type 0x20`
  - retail delinked: `reloc +0x40 REL32 -> sym FUN_0003a5f0 class 2 (external) section 1 (.text) type 0x20`
- Control (synthetic names, no game structure), C++ `/O1 /Oy`:
  - file-scope static data of 4 types (int, ptr, const ptr, double[4]): `_ctl_int`, `_ctl_ptr`, `_ctl_cptr`, `_ctl_arr`,
    all class 3 (.bss). cl 13.10 does NOT decorate a C++ file-scope static datum: `_N`, type-independent.
  - function-local static: `?ctl_local@?1??ctl_f@@YAHH@Z@4HA` class 3 (scope ordinal + enclosing decoration + type).
  - static function: `?ctl_sf@@YAHH@Z` class 3 (full signature decoration).
- Reading: the record name as written (`g_CurrentFont`, `huft_build`) is never the emitted name; the emitted name is
  the record name with `_` for file-scope data (C and C++) and C cdecl procs.

## 2. Binding: by name, by VA, or not at all

Two independent consumers; neither reads the retail-side name (`DAT_`/`FUN_`).
- Reloc check (candidates.resolve_target :225-235; census, lanes): by retail target VA against an accepted
  symbols.txt/symbols_pin.txt row; the name is not read.
  `candidates.resolve_target(0x00239964) today: status None -> unresolved`;
  `with any row at 0x00239964 (in memory, name not read): status disasm-verified`. Same for 0x0003A5F0.
- Byte layer (byte_compare.resolve :81-98; D123's unresolved = masked): by OUR reloc symbol's exact name, one VA in the
  T5 applied tables (names from symbols.txt + symbols_pin.txt after a re-cut; ApplySymbols).
  `byte_compare.resolve today - -> masked (provisional)` for both rows;
  `with a table name 'g_CurrentFont' at 0x00239964 (in memory): - -> masked`;
  `with a table name '_g_CurrentFont' at 0x00239964 (in memory): 0x00239964 -> resolved`;
  `huft_build` masked, `_huft_build` resolved, same form.
- objdiff (gate.py:534-555): pairs functions by name, no reloc relax option in the repo config. Whether objdiff scores
  `_g_CurrentFont` vs `DAT_00239964` as a reloc diff: cannot establish from repo code (objdiff-cli source not here;
  a gate/objdiff run is outside this task, R1145).
- Name that resolves both: `_g_CurrentFont` at 0x00239964, `_huft_build` at 0x0003A5F0 (the emitted name). The record
  name resolves the VA check only and leaves the byte layer masked.

## 3. Split of the records (census keys with a module record at protoTarget)

Data, 119 keys (census 119), all S_LDATA32 (0 S_GDATA32):
- C file scope 9 (unique 9): `_N`.
- C++ file scope 79 (shared 43, unique 36): `_N` (trial + control).
- C++ function-local 31 (shared 8, unique 23): `?N@?<scope>??<func>@4<type>A`; the scope ordinal is not in the record:
  not determined from the record alone.
- Same emitted form as the trial row (`_N`): 88, of them name shared across proto VAs 43.
Procs, 17 keys (census 17), all S_LPROC32, type index present in the TPI for 17:
- C cdecl 2 (unique 2): `_N`, same form as the trial row: 2.
- C++ 15 (shared 9, unique 6): `?N@@<signature>` class 3 (control); needs the LF_PROCEDURE signature and any scope;
  derivation not attempted here.
Shared totals match census_8.2.md: data 51 (43 + 8), procs 9.

## 4. The three options

pin_rows today: a tag claiming a PDB public with no public of that name fails `name-not-public` (:1012-1013); a func
route with no proto proc public fails `route-func:proto-name` (:1299-1300). Precedent: C statics `_unzlocal_getLong`
0x0003877D, `_strcmpcasenosensitive_internal` 0x000387E3 pinned as `_N`, tag retail-disasm, pin_hand rows (7.1 T7,
cookbook C0106); pin_hand holds data rows too (16).
- Decline: nothing changes; 119 data + 17 proc keys stay `no-public`. Meets D43, D78, D108, D119; carries no risk.
  Cost: the rows these keys carry stay held (census C2/C3 row counts).
- Record name as written (`g_CurrentFont`): refused today, `name-not-public` (census demo, 0x00239964). What would
  have to change: pin_rows accepting an undecorated non-public record. What could be wrong: it is never the emitted
  symbol (section 1), so the byte layer stays masked (section 2) while the VA check passes, a pass the gate does not
  confirm; 51 data / 9 proc names sit at 2+ proto VAs. Meets D43 and D108 (PDB name kept); breaks D119 (its
  PDB-public check is the refusal) and leaves D123's byte layer masked.
- Derived decoration: C and C++ file-scope data and C cdecl procs (88 + 2 keys) get `_N`, the emitted name, by the
  existing hand route (tag retail-disasm, pin_hand row per key, LISTED: review). Not refused as `name-not-public`
  (the tag claims no public). What would have to change: hand rows per key with a compiler_pin.md evidence line, or a
  route that derives `_N` from an S_LDATA32/S_LPROC32 record in a C or file-scope C++ unit. What could be wrong: a
  shared name gives `_N` at 2+ VAs, then byte_compare.unique_va finds no one VA and masks both (43 data names; 0 C
  procs); whether pin_rows refuses a second pin of one name: not established (`dup-symbols-txt-other-va` :1006-1007
  covers a symbols.txt name); function-local (31) and C++ procs (15) need a scope ordinal or a
  signature the record lacks, and a guessed ordinal breaks D78. Meets D43 (PDB name + compiler rule shown by the
  trial), D78 (the `_` is compiler-emitted), D108 (name kept), D119 (one name, the emitted one). D113: not met by
  either naming option: corr-verified routes need a unique PDB public, which a static never has; the status comes
  from the hand route (disasm-verified), as for the 7.1 statics.

## 5. C6: XDK table keys (10 carrier rows)

Table: `_D3D__RenderState`, pinned 0x001674E0 (symbols_pin.txt, corr-verified); PDB record size 664 (0x298), so
[0x001674E0, 0x00167778). All 5 keys lie inside it. Gate extent today `[0x001674E0, 0x00167650)`: member_extents caps
the row at the next pinned VA (`D3DRS_FogEnable`, an xbsymdb row in symbols.txt).
- 0x00167678 = `_D3D__RenderState+0x198`; below `D3DRS_FogEnable`/`D3D_g_DeferredRenderState` -0x28; rows 0x000CA80A,
  0x000D3B50.
- 0x0016767C = +0x19C; same label -0x2C; rows 0x000C121F, 0x000C28FB, 0x001501C2, 0x001505C2.
- 0x001676B8 = +0x1D8; same label -0x68; rows 0x00029B3D, 0x000C7BC4, 0x0015160D.
- 0x0016771C = +0x23C; `D3DRS_TwoSidedLighting` -0x8; row 0x000FF924.
- 0x0016773C = +0x25C; `D3DRS_LogicOp` -0x4; row 0x000FF924.
- Retail sites: all 17 are a direct absolute operand (`mov`/`and` mem disp32, no base, no index). No T5 name at any key
  VA; the delinked SwampWater obj carries them as `DAT_0016767c`, `DAT_001676b8` (class 2, UNDEF).
- Our object, same source form (SwampWater.cpp `D3D__RenderState[0x5C]`, row 0x00150229, written):
  `reloc +0x46 DIR32 -> sym _D3D__RenderState class 2 (external) section 0 (UNDEF) type 0x0 addend 0x170`; retail:
  `reloc +0x46 DIR32 -> sym D3DRS_FogEnable ...`. The carrier rows are not written; a written
  `D3D__RenderState[<i>]` emits the table symbol + addend, no symbol of its own.
- Byte layer: resolves `_D3D__RenderState` by name to 0x001674E0, field = S + addend (`resolved` for 0x00150229).
  `<table>+<offset>` needs no new name at the VA there.
- Reloc check: refuses. Today every key `status None`. In memory: the table row sized to the record with the 23 label
  rows inside it kept: still `None` for all 5 (the nearest row start below is a 1-byte label row); with those 23 rows
  dropped: `corr-verified/_D3D__RenderState+0x198` ... `+0x25C` for all 5.
- So: yes, each site could resolve as `_D3D__RenderState+<off>` with no new name. What refuses it: the census reason
  `no-public` (no proto public at the target, D3D section) and, in the gate, the unsized xbsymdb label rows inside the
  table, which cap the extent and shadow it (C0192: xbsymdb labels are undecorated library names). A ruling needs either
  sized table extent over member labels, or a hand pin per VA (5).
