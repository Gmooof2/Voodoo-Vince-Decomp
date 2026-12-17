# Merged tails and SwampScene (8.4 T9, 2026-12-16; I150, C0286, R916, M41, R1236; names, VAs and counts only, D46)

Hint tested (C0286): with one mergeable tail cl 13.10 keeps the LAST copy, and retail keeps the FIRST. Probe: source orders of
the tail's statements and returns as probe_form specs (at most 10 per row), then at most 5 ledger attempts per row
on the best form. Flags: none tried in scratch (no row needed one). Scores are probe scores from c2_score.py (same path as match_one).

## Rows
- SwitchMain::NotifyTarget 0x0010F4FB: 87.85 -> MATCHED (match_one 100 + bytes, gate 4180/4180, 59eebeafd chain). Form: the
  shared function-end `return false` moves to the end of the else arm, so cl keeps the size-test copy of the vector `_Tidy`
  tail and the loop exit jumps back (`mov bl,1; jmp`), as retail does. 10 specs (outer arms swapped 43.32, no-else 87.85,
  negated else 92.78, if(!empty) multi block 5.83-8.61, wrapping if 87.85), 1 ledger attempt. Cause was merged tail: a form, not a compiler wall
  (7.4's two thinkers had said WALL compiler, R1233).
- SwitchMain::ActivateTarget 0x0010F5BB: 89.77 -> MATCHED, same form, 1 spec beyond base, 1 ledger attempt.
- MusicManager::PopOverlay 0x001138D0 (240 B, first pool_notes cause): 46.5 -> 81.44, kept guarded (Music.cpp). The pop branch
  ends with its own copy of the tail and a `return`, then search + tail: cl keeps the first copy, so the layout equals retail's (hint confirmed).
  10 specs (goto forms 46.5, search-first 25.43/45.31, flattened/else variants 81.44, tail in loop 52.24), 2 ledger attempts (#1 refused:
  guarded body built without NON_MATCHING, 0.0; #2 81.44, first diff +0x6). Wall, cause register choice: ours `&_overlay` in ebx for the whole
  function and 0 CSE'd in edi; retail edi=&_overlay until pop_back, then `xor edi,edi` at the tail head, name in ebx.
- FireFlyResource::FireFlyResource 0x000D1A27: 96.49 unchanged, kept guarded. 9 forms plus base: six merged-`_bin = 0` forms
  (either test sense, either order) byte-equal 95.96, with the zero store always laid last after `_valid`; three early-return/positive forms
  78.30 (`and [m],0`). 0 ledger attempts (no form beat base). Wall, cause merged tail: the block's placement does not follow source order.

## SwampScene.obj (R1236)
- No lane row: the unit has `delink = false` (config/retail/units.toml, SwampScene.obj index 396: end edge unpinned
  near-identical, chain fails, 3 procs outside range), so candidates.jsonl has 0 rows in 0x000B36CA-0x000B69B2.
  0x000B3964 (RootNode::GetFogShaderParameters) and 0x000B67C1 have no row. With no matching row there is no one-flag control: opt
  stays "unknown" and the 7.4 draft stays in docs/evidence/gen7/stop_packs_7.4/README.md. Unblocks when the unit's
  end edge is pinned (DestroyAll 0x000B6CE1 disasm-verified, its M27 form (a)) and the unit delinks.

## Result
- 2 of 4 matched (floor share for this task was 0). Technique banked: C0547 (duplicated tail plus early return).
