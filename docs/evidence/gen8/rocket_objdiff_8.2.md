# Rocket objdiff oddity: RocketMain::FrameTick +0x64 and +0xE4 (8.2 T5)

Question (7.5 T5 Findings; C0429): objdiff-cli `diff` flags DIFF_ARG_MISMATCH at RocketMain::FrameTick 0x00081BCB
(src/Apps/Vince/scripts/french_quarter/Rocket.cpp:275) +0x64 and +0xE4, where va_dis finds bytes and targets equal.
Verdict: explained. Not objdiff's bug, and not a code difference. Nothing to file upstream.

## Cause
- objdiff `diff` compares a relocated operand by its relocation's target symbol name and addend (setting
  `functionRelocDiffs`, default `name_address`). The two sides name the same address two different ways:
  - retail target obj (derived/delink/retail-2953b782/Xbox__OfficialRelease__Rocket.obj): DIR32 to undefined
    externals `DAT_002390ec` (+0x64) and `DAT_002390f0` (+0xE4), addend 0;
  - ours: DIR32 to `?gSettings@@3VGlobals@@A`, addend 0x254 (+0x64) and 0x258 (+0xE4).
- Same address: gSettings is pinned at 0x00238E98 (config/retail/symbols_pin.txt:2151); 0x00238E98 + 0x254 =
  0x002390EC, + 0x258 = 0x002390F0. va_dis resolves both sides to these VAs and finds the bytes equal.
- Why the retail side says `DAT_`: the gSettings pin is unsized (`data -`, like 3,708 symbols_pin lines against one `data 0x<size>` line), so the
  delinker cannot tell that 0x002390EC lies inside gSettings and labels the referenced address itself. The delinked
  Rocket.obj does not reference gSettings at all. C0409 records the same identity for a draft (DAT_00238F24 =
  gSettings + 0x8C).
- The gate's objdiff layer is unaffected: gate.py `_objdiff` (:534-555) runs `objdiff-cli report generate` and reads
  `fuzzy_match_percent`. That path scores the matched obj 100.0, the same score as `diff -c functionRelocDiffs=none`.
  Relocation targets are judged by the gate's bytes and relink layers (D123), not by objdiff's names.
- Source, objdiff v3.8.3 (R8.2-007; the line numbers are a fetch summary's, not checked against a clone):
  - `report generate` sets `function_reloc_diffs: None` (objdiff-cli/src/cmd/report.rs ~:85), so it compares only
    the relocation flags.
  - `diff` starts from `DiffObjConfig::default()` (diff.rs ~:245), and the schema default is `name_address`.
  - `reloc_eq` (objdiff-core/src/diff/code.rs ~:292-351) passes a relocation only when the flags match and either the
    target name and addend are equal, or `address_eq` holds. `address_eq` needs equal symbol addresses and equal
    addends. It adds address and addend together only when the base side's symbol has size 0 and the target side's
    does not. Here both sides are undefined externals of size 0, so that branch does not apply.

## What each view compares (objdiff 3.8.3, va_dis at HEAD 2a4db82f9)
| site | instruction | retail target obj | ours | va_dis |
|---|---|---|---|---|
| +0x64 | `mov eax, [abs32]`, 5 B | DIR32 `DAT_002390ec` +0 | DIR32 `?gSettings@@3VGlobals@@A` +0x254 | equal, VA 0x002390EC |
| +0xE4 | `fadd dword ptr [abs32]`, 6 B | DIR32 `DAT_002390f0` +0 | DIR32 `?gSettings@@3VGlobals@@A` +0x258 | equal, VA 0x002390F0 |
Opcode and register operands are equal. objdiff's `arg_diff` marks only the relocated operand. Relocation type is
IMAGE_REL_I386_DIR32 on both sides.

## Hypotheses
- H1 the bytes differ: ruled out. The winning obj's va_dis rc is 0; the losing obj's only va_dis difference is +0x111.
- H2 the relocation type or field offset differs: ruled out. Both sides are DIR32 at the same offset.
- H3 objdiff compares the target name and addend: confirmed. The winning obj's FrameTick score by setting:
  `name_address` (the default), `data_value` and `all` give 99.91071 with both rows flagged; `none` gives 100.0
  with no row flagged.
- H4 objdiff bug: ruled out. With no size on the pin, an undefined `DAT_` external carries no address that objdiff
  could resolve, so the mismatch is a fair report on how the two objs are labelled. The behaviour is objdiff's
  documented `name_address` rule (R8.2-007). No upstream draft.

## Shown again: VinceFallOfDoom::FrameTick 0x000F8041 +0x38 (Vince.cpp)
Same shape. The retail side has DIR32 `DAT_00238f24` +0. Ours has DIR32 `?gSettings@@3VGlobals@@A` +0x8C, and
0x00238E98 + 0x8C = 0x00238F24. Its winning obj scores 99.97143 under `name_address` with +0x38 flagged, and 100.0
under `none`. The gate's `report generate` path gives 100.0. In 7.5's measurement this row was objdiff's first
flagged row for FallOfDoom (table: objdiff `+0x38, +0x162, +0x164`).

## Reading objdiff `diff` rows (consequence)
A DIFF_ARG_MISMATCH whose retail operand is a `DAT_<va>` reloc may only be a naming difference. If `<va>` equals a
pinned global's VA plus our addend, the row is not a code difference. To filter these rows, run
`diff -c functionRelocDiffs=none` (it matches the gate's score), or check against va_dis.
This affected 7.5's view counts: objdiff's "first three rows" for Rocket and FallOfDoom held naming rows ahead of the
real site. The task (d) verdict (0 cases) is unchanged.

## Reproduce (outputs under .run/, D46)
- `PY docs/evidence/gen7/diffview_7.5/measure.py --out .run/8.2/t5/m1` (exit 0; table row Rocket: va_dis +0x111,
  objdiff +0x64, +0xE4, +0x111).
- `<objdiff_cli> diff -1 derived/delink/retail-2953b782/Xbox__OfficialRelease__Rocket.obj -2
  .run/8.2/t5/m1/objs/Rocket.winning.obj "?FrameTick@RocketMain@@UAEXXZ" -c functionRelocDiffs=<none|name_address>
  -o <json> --format json`. Each row's `instruction.relocation` holds `target_symbol` and `addend`. The left side's
  symbol names are in the JSON's `left.symbols`.
- Gate path: gate.py `_objdiff(bdir, {unit: (target, obj)}, cfg)` on the same pair gives 100.0 (winning) and
  99.97619 (losing).
