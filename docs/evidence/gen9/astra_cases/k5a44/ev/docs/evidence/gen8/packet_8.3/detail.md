## K29 (c) C6: five keys inside the D3D render-state table

- Settles: 5 keys (0x00167678, 0x0016767C, 0x001676B8, 0x0016771C, 0x0016773C), 10 carrier rows.
- Finding (name_form.md:87-103, statics.md:100-123): none needs a name. All 5 lie inside `_D3D__RenderState`
  (pinned 0x001674E0, PDB record size 664). Our object refers to such an element as the table symbol plus an addend,
  and the byte layer already resolves that. The reloc check refuses them because 23 unsized `xbsymdb unverified`
  label rows in config/retail/symbols.txt (0x00167650 `D3DRS_FogEnable` onward) sit inside the table and cap its extent.
- Rows and bytes, measured: deleting the 11 label rows up to the highest key resolves all 5 as
  `_D3D__RenderState+0x198` .. `+0x25C`; 9 held rows freed, 4,961 B (the census's 9); 0 passing rows fail; 9 rows
  cite a removed label (3 matched: 0x00150229, 0x000C192C, 0x000C1791) and all go from unverified to corr-verified.
  No label name appears in src/.
- Could be wrong: the labels are XDK symbol-database names for elements of the table; after a re-cut the delinked
  retail objects would name the table, not the labels, and how objdiff scores the 3 matched rows then is not
  established (needs the re-cut).
- Rule: none new; C0192's undecorated-library-name form is unchanged. 7.2's V7.2-P8 removed a D3D label row the same
  way (docs/ops/validation/gen7.md:219).
- Tool and task: 11 rows deleted from config/retail/symbols.txt (LISTED): its own review and landing pair, the
  landing set `next` (R1268), or carried in T10's re-cut and reviewed at T11. `units_seed.py --check` and
  `verifier_lock write` as at V7.2-P8.
- Control: none new. Caught by: the gate (the 3 matched rows fail if a resolution is lost) and the re-cut proof.
- Options: delete the 11 label rows (9 rows freed, no name added) / delete all 23 (same figures, a cleaner table) /
  5 hand lines (no evidence names the VAs: a table name plus an offset is not a name, D78) / decline.
