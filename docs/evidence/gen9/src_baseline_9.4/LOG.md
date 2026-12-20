# partner.src-baseline log (coder, 9.4; read-only audit, no commit)

## What was built (all in .run/9.4/src_baseline/)
- lex.py: line lexer (// vs /* */ vs strings; NON_MATCHING draft regions incl. nested #if, #ifndef else-branch).
- common.py: src file list (285), matched VAs from config/matched_set.toml [[function]] (4,276), matched-function extents.
- census.py (item 1) -> out/per_file.csv, totals.json, comment_lines.csv, helpers.csv, classdefs.csv.
- classes.py (item 2) -> out/class_copies.csv, class_contradictions.csv (ranked), class_names.csv, class_summary.json; pdb/ = cached `pdb_types.py class` dumps (PDB-derived, scratch only, D46).
- drafts.py list/run/clean + drafts_b.py (mode-B for mode-A build failures) + drafts_c.py (folded VAs, each symbol) + drafts_d.py (mode B for mode-A lower rows, info only) (item 3) -> out/drafts*.csv, drafts_logs/, drafts_ledger.jsonl.
- samples.py (item 4) -> out/sample150_free.tsv, out/swamp_decal_to_world_free.tsv.
- partitions.py (cross-check vs R9.4-007..021), reconcile.sh, reconcile_classes.py, matched_check.py, extent_check.py, spot.py, contra_view.py.
- report.py -> REPORT.md.

## Verification
- test_fixtures.py: 60/60 (fixture with nested #if in a draft, trailing !FAKE, string `//`, block comment, #ifndef else-branch).
- test_classes.py: all pass (collapsed base, size assert, oversize end, offset, unknown member, template, not in PDB, local class skipped, copy-vs-copy).
- reconcile.sh: 12/12 patterns grep == census == per-file sum.
- reconcile_classes.py: census col0 4659 vs tracker 6198; 4579 common; 80 census-only all template-anchored.
- matched_check.py: 4,276/4,276 matched VAs on a FUNCTION line outside drafts; 2 FOLDED pairs.
- drafts_control.py: guarded -> rc 2 refused; perturbed -> 97.06/FAIL. It caught a bug: match_one prints `FAIL objdiff: 0.0` on a refusal, so refusal is detected by rc 2, not by the objdiff line.

## Fixes during the run (each re-verified)
- hash regex took float literals (`3.402823466e`, `__real@7f7fffff`): lookbehind now excludes `.` and `@`.
- count regex took scores (`probe 53.45`): no decimal after the number.
- include regex read blanked string bodies: reads the raw line.
- classes: method with fn-pointer param parsed as member; nested forward decls as members; several PDB records per name (BellMain size 0x1 stub first) now each compared; nested class start line was the `public:` line.
- drafts: build failure is rc 1 `FAIL build:` (not rc 2), so drafts_b.py reran those 11 in mode B.

## Outside scratch
- match_one wrote .run/9.4/match_one.srcbaseline(+.lock) and 211 kept-source files in .run/9.4/match_one_src/; `drafts.py clean` deleted the workdir, lock and exactly those 211 (folder back to 25 files). No tracked file changed (git status: only pre-existing edits). No gate, recut, relink, Ghidra, gate lock.
- The earlier reports were renamed by the partner during the run (src_audit_Q* -> R9.4-007..021); read by range/grep only.

## Deleted / left
- Deleted: srccopy/ (src tree copy), match_one workdir + lock, 211 kept-source copies, __pycache__.
- Left: scripts, fixtures/, out/ (CSV/JSON/TSV/logs, ~6.8 MB), pdb/ (~0.9 MB, PDB-derived), REPORT.md, LOG.md.
