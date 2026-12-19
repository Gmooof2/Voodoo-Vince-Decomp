## Dry routes first (C0095, C0478, C0511)
- `name_sites.py` (default dry): 5 pins (0x000DAA98, 0x000FEF28, 0x001672D4, 0x000C1C27 x2); none of the 6 VAs; none is a residue target
- `--near`: 9 new pins, one at 0x00108002, `?Update@ActivatorMain@@UAEXXZ` with verdict pass; 0x001270C4, 0x00127088, 0x001274C8 are near rows with verdict fail, reason no-xref (same names as the slot publics below)
- `--ambiguous fold-alias`: 2 candidate lines (0x000C1C27), none of the 6 VAs
- `--literal-content --pins <scratch copy>`: data keys only, none of the 6 VAs
- `--promote-corr --pins <scratch copy>`, `--promote-class --pins <scratch copy>`: retag existing rows only (would retag 0); none of the 6 VAs has a row; scratch copy unchanged
- result: no route proposes a name at 0x001276EA, 0x001270C4, 0x00127088, 0x001274C8, 0x00108002, 0x00051F8C; every line below is a hand line

Replant: rounds 1; baseline FAIL lines 0; existing rows whose fails moved 0; new FAIL lines naming no planted VA 0.

## D140 slot lines
### VinceCarryHeavy +0x10 0x001270C4
- name: `?FrameTick@VinceCarryHeavy@@UAEXXZ` (the slot's single proto public, slots.triple)
- size 0x404 (pin_size); D140 (i)-(iv) hold; body differs: 30 differing instructions over the extent (proto 344, retail 349); better-fit: VinceCarryHeavy publics fitting better 0, equal 0; callee-pop ret 0 = args 0
- pin_hand line: `0x001270C4	?FrameTick@VinceCarryHeavy@@UAEXXZ	func	proto-pdb-public+retail-disasm	evidence-found	compiler_pin.md:923 ### Hand pins (8.4 T3)`
- compiler_pin.md:923:
  - `?FrameTick@VinceCarryHeavy@@UAEXXZ` 0x001270C4 (size 0x404, pin_size; D140): retail ??_7VinceCarryHeavy@@6B@ 0x001F7548 slot 4 (+0x10); slot counts proto 28 retail 28; vptr store by ??0VinceCarryHeavy@@QAE@PAVSwampSceneNode@@@Z 0x00127519; (iv) own public, holds; body differs: 30 differing instructions over the extent (proto 344, retail 349); better-fit: VinceCarryHeavy publics fitting better 0, equal 0; callee-pop ret 0 = args 0.
- symbols_pin row: `0x001270C4 func 0x404 ?FrameTick@VinceCarryHeavy@@UAEXXZ proto-pdb-public+retail-disasm disasm-verified`; appended under the 8.4 T3 comment; the only row at the VA (the cut label, C0199)
