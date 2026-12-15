# diffview_7.5 — diff-view measurement (7.5 T5.c2)

Purpose: does each diff view show a known differing instruction among its first rows? Four cases: T20's three winners
(Rocket FrameTick 0x00081BCB, VinceFallOfDoom::FrameTick 0x000F8041, CollidableNode::CheckLineAgainstSphere
0x000B1F90; matched at 83d484520) and Critter::CanJorgeCollideWithMe 0x000ED7EA (C0400). Three views: `va_dis.py obj`,
probe_form normdiff (first six lines), `objdiff-cli diff --format json` (3.8.3).

Usage: `PY docs/evidence/gen7/diffview_7.5/measure.py --out .run/<phase>/<dir> [--probe-form PATH]`
(--out must lie under `.run/`; default probe_form view = `git show be07559f9:tools/probe_form.py`, copied into --out).
Writes `sites.json` (printed before any view runs), `views/<case>.{va_dis.txt,normdiff.txt,objdiff.json,objdiff_rows.json}`,
`objs/<case>.{losing,winning}.obj`, `table.txt`. Exit 0 all views ran, 1 a compile or view failed, 2 refusal.

How: losing form = the unit at `83d484520^` with only the row's own `#ifdef NON_MATCHING` flipped (C0053; helper
guards on a compile failure; a lone-slash comment typo in the block is made `//` in the scratch copy and reported);
winning form = the unit at 83d484520; Critter's losing form = HEAD's draft. Free probes only (msvc71.compile_one, unit
flags, C0345): never match_one, never a ledger entry (D89). Known site = first instruction where the losing and winning
objs differ (bytes outside relocation fields, relocations by target name); Critter's = the instruction holding C0400's
byte +0x55. Retail target obj for objdiff = `derived/delink/retail-<pin8>/<unit, \ -> __>` (as gate.py); the script
never runs delink.

Rule (plan Context "Diff-view rule", fixed before the run): a view "places" a case when the known site's offset is
among its first three differing rows (va_dis: the `>>` row only; probe_form: normdiff lines; objdiff: rows with a
diff_kind). Task (d) is funded only if objdiff places the site in >= 2 cases that both va_dis and probe_form miss.

D46: this folder holds code and this note only. Every output (disassembly, objs, JSON) stays under --out in `.run/`.
