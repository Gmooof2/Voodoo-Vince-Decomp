# Phase 8.4 T1: tidy-up, before and after (2026-12-16)

Before = the tree at the 8.4 approval (10151ef87, T1 promoted 39683db1f). Commands: docs/ops/INDEX.md "Tidy-up".
PY = the project Python. Staged set at start: `docs/PHASE_HISTORY.md` (the 8.3 close's leftover, R1151), committed
first as c0434313b; empty after it.

## The checks

- `PY tools/cited_ids.py`: exit 0, `dangling ids: 0`, `dangling citations: 0`, `next cookbook id held by: none`.
- `wc -l rules/INDEX.md cookbook/INDEX.md`: 192 and 378 (the plan's drafting figure for rules was 188). Both under
  the 400 cap; the cookbook is over the 375 demote line.
- Cookbook demote (T1.c2, docs/evidence/gen8/tidy_8.4_trim.md): M44 narrowed to Gen 8 summaries (developer's choice
  A, 2026-12-16; 85bd4e9ad). Leave set `live 369 candidates 48 stay 321` (docs/evidence/gen8/tidy_8.4_leave_set.md);
  C0259 stays (the plan's Changes line :150 now cites it). 11 TECHNIQUE folded verbatim into C0482 C0486 C0487
  C0488 C0249 (a387ee31c), 37 OTHER archived; 48 demoted to cookbook/gen7/ with stubs, 94 tokens gen-qualified
  (d0b3024e6). Proof `misses: 0 of 11`, negative control exit 1. cookbook/INDEX.md 378 -> 330 lines; re-run 0
  candidates.
- `PY tools/eol_fix.py` (dry run): `6 to rewrite (crlf 6, mixed 0); 0 differ beyond line endings`:
  docs/evidence/gen8/packet_8.3/name_form.md, name_form.py, src/Apps/Vince/scripts/Carnival/WheelOfMystery.cpp,
  src/Libs/BeepLib/Xbox/Official_Release/crc32.c, inftrees.c, src/Libs/Swamp/Xbox/Official_Release/SwampLight.cpp
  (index LF, working copy CRLF; none touched by this task). `--apply` is the developer's (R1293); he ran it (Claude's note, 2026-12-16). After: `0 to rewrite (crlf 0, mixed 0)`, the expert's re-run.
- `ls -d derived/relink/retail-*/link/all=pre_*`: none.
- `PY tools/card.py check`: exit 0, 9,855 of 10,000 before and after; the card's gate line now says 4146 rows (H7;
  same length as 4075).
- `PY tools/run_cleanup.py --cites`: 505 "(missing)" lines at the start (8.3 ended at 506); 507 after the empty
  `.run/8.2/public_walk/walk` tree was removed (made 2026-12-16 12:40, before this task; its maker was not found: no
  tool names that path). `95 files cite 469 distinct paths under .run/`. No closed phase folder with content
  remained; `.run/1.1` is the kept exception (tidy_8.3.md).

## Tool tidy (T1.c1, 285eb1cd9)

- naming_levers.py and pool_sizing.py name no `stdsig` / `stdsig-reloc` key (8.3 T17 folded them, D163).
  `PY tools/naming_levers.py --census-control`: exit 0, `census-control: 7 failed as expected of 7`, before and
  after. pool_sizing has no command line (pool_buckets calls it): `pool_buckets.py --out <scratch>` before and after
  differs in one line, the dropped "(stdsig-reloc rows also need the std route)" tail; counts unchanged (the dead
  key counted 0).
- run_cleanup.py: argparse; `--help` exit 0 with usage `run_cleanup.py [-h] [--check] [--cites] [--all] [list]`;
  `--bogus` refused, exit 2; `--cites` and `--check` output byte-equal to before.
- census_8.2_demo.py, packet_8.3/literals.py, packet_8.3/statics.py: `--scratch DIR` required, refused unless under
  the repo's `.run/`; no fixed `.run/8.2` or `.run/8.3` path left in them. None completes a run today: each stops
  at its own check against the frozen census_8.3_keys.md (`REFUSED census sub-classes ... != keys doc`), before
  any scratch folder is made; the wiring was read, not run to the end.
- Neither gate.py nor gate_controls.py names naming_levers, pool_sizing, run_cleanup or pool_buckets (grep), so no
  self-test was owed (R1276).
- Not in this task's scope, seen: packet_8.3/hand_pins.py and inherited.py still use fixed `.run/8.3/t2/c3|c4`
  (they do not import the demo); tools/public_walk.py's PHASE constant says 8.3.

## Open

- The cookbook demote: done (T1.c2), cookbook/INDEX.md 330 lines, under 360.
- The six CRLF working copies: done, `0 to rewrite` after the developer's `--apply`.
