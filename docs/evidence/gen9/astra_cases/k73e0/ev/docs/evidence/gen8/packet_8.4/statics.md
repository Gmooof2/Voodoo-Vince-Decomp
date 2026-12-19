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
