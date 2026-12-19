# 9.2.1 T7.c3 — cut_relink fixes (thinker/cut_relink.md)
PY = the card's Python. Counts and paths only (D46).

## First steps (verdicts.md:101)
- `delink one` on today's snapshot: `PY tools/delink.py one 0x00011000` rc 0, wall 7 s; obj sections 2 symbols 3 relocs 0; objdiff rc 0 match_percent 100.0. It runs.
- R3 pin-row check wall time: `pin_rows.state(None).row_fail_lines()` on the live tree 4.4 s (import 0.1 s); 0 fail lines (0 after dropping units-text). Under the thinker's 1-minute bar (:63): R3 kept.

## delink :7 (pick deleted, ingest --fresh help)
- `PY tools/delink.py pick` rc 2 `invalid choice: 'pick' (choose from 'ingest', 'relocscan', 'one')`.
- `PY tools/delink.py ingest --help` rc 0, help reads "ingest only: delete and recreate the Ghidra project, no cut (...)".
- `PY tools/delink.py --help` rc 0, 32 lines; `PY tools/delink.py --snapshot-control` rc 0 `ok (0 of 16 cases wrong)`.

## manifest :14
- red (HEAD): `PY tools/manifest.py --help` rc 2.
- new: `--help` rc 0 (13 lines, the docstring); no argument rc 2; `bogus` rc 2 (unchanged).

## gen_stl :17
- red (HEAD copy): `--out` on one std:: row of BeepFile.obj: 246 bytes, CRLF 4.
- new: 242 bytes, CRLF 0, LF 4; text equal to HEAD's with CR dropped.

## registerme/litpins :19
- red (HEAD): `--help` rc 1 (sys.exit(doc)); a dir outside .run/ (`t7c3_bad_out`) rc 0, dir created with 4 files (deleted).
- new: `--help`/`-h` rc 0 (3 lines); `t7c3_bad_out` rc 2 `litpins: REFUSED: t7c3_bad_out is not under <repo>\.run`, no dir; known-good scratch out dir (scratch, deleted) rc 0, pin_try.txt LF only (CR 0).
- Today's run: candidates 0, pins 0, refused 0 (empty pins.txt / refused.txt): the thinker's "would change my mind" (:65, retire) condition holds; left for the expert.

## recut :10, :23-28 (R1-R3, failed cut kept, --control)
- red: `PY tools/recut.py --control --tool <HEAD copy>` rc 1: bad cases held 11/16, good 1/1; the 5 new cases DID NOT HOLD (failed cut NOT kept; R1, R2, R3 pin-row, R3 Refuse rc 0, not refused).
- green: `PY tools/recut.py --control` rc 0: bad cases held 16/16, good case 1/1; good-case outputs sha256 e7ce4b8bea57 equal on HEAD and new (a successful cut unchanged).
- R2 calls recut_proof's own `binding()` (HEAD delink_cut + HEAD proof, its `head-proof-stale` reason only); recut_proof.py unedited, so R2 is not a T9.1 item.
- Live tree (scratch wrapper: real main(), REPO, pin, delink_cut, stamp; the pre copy and cut() replaced by a stop; one predicate planted per case), `--tag t7c3_live`:
  - none planted: reached the pre copy (stopped), 5 s: R1-R3 pass on today's tree (HEAD proof current, 0 pin-row fails).
  - R1 (tools_changed planted `tools/recut_cmp.py`): rc 2 `recut: REFUSED: tool-changed: tools/recut_cmp.py differ from HEAD; commit or revert them, then re-run`; no run folder.
  - R2 (HEAD proof planted binding 0*64): rc 2 `recut: REFUSED: head-proof-stale: HEAD proof binds 000000000000 != HEAD delink_cut a0aa5152e418; ... run recut_proof.py rebind`; no run folder.
  - R3 (pin_rows replant of a pin copy plus one bogus `??_C@` row): 2 FAIL lines printed, rc 2 `recut: REFUSED: 2 pin-row fails that a re-cut does not clear; ...`, 7 s; no run folder.
- `PY tools/recut.py --help` rc 0, 40 lines.
- Size of the kept failed cut today: derived/delink/retail-<pin8> 6.5 MB, relink cut 7.8 MB (moved, same drive).
- C0569: trap sentence of line 7 (trial pin_rows before recut.py) trimmed; line 9 corrected (rc 1 now undoes the cut, failed cut kept).

## Retire and doc lines (one commit, last)
- registerme/classify :18: file deleted; tools.md row dropped; C0416 line 7 trimmed of its classify clause. Live refs left only in historical validation records (gen5.md:791) and evidence. `PY tools/cited_ids.py` rc 0.
- relink doc :9: HOW_WE_WORK.md Relink `census|cut|link|check`. recut card :71 `[--tag NAME]`; tools.md recut row `[--adds OBJ ...] [--tag NAME]`, R1-R3, failed/ kept, control 16 bad 1 good. Index :115 (recut_cmp) left for T9.1.
- xbe_write doc :13: tools.md row adds `--self-test`. gen_creationfunc doc :15: row adds `[--out DIR]`, `--self-test`, overwrite note.
- DelinkRanges/RenameDuplicates doc :21: tools.md relink `cut` bullet gains the stamp/key sentence. delink section: `pick` removed note.
- litpins row: `<dir under .run/>`.
- `PY tools/card.py check` rc 0 (chars 9960, cap 10000).
