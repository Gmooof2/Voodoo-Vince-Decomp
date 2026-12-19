Paths are relative to `<repo>\`.

**Recommendation.** Fix 7, retire 1, keep 7 (4 with a doc line), merge 0. This area needs no LISTED file edited. The main finding is outside T5's list: since T4.1, any failure at recut.py's last step undoes a 5-6 minute cut, and the reasons are neither shown nor reproducible afterwards. Three of those late failures can be refused in seconds before the cut.

## 1. Verdicts (15 lines, 18 tools)

- `delink | fix | Delete pick: body :507-569, _game_module :501-504, parser :1255-1256, dispatch entry :1279, docstring line. Help of ingest --fresh (:1253) -> "ingest only: delete and recreate the Ghidra project, no cut (full cut: top-level --fresh; a re-cut: tools/recut.py)". Keep one and relocscan. | none | neither | T7`
- `build | keep | No change. Exit codes and STEER are in the docstring (:12-15) and tools.md:238-246; a refusal already prints "build: REFUSED ..." rc 2. | none | LISTED | none`
- `relink | keep | Tool untouched. HOW_WE_WORK.md:70 "census|cut|check" -> "census|cut|link|check". | none | LISTED | T7 (doc only)`
- `recut | fix | (a) three refusals before the pre copy, rc 2: tool-changed, head-proof-stale, pin-row fails; (b) undo keeps the failed cut in <run>/failed/ and prints the recut_cmp command; (c) card :71 "[--tag NAME]", Index :114 "[--adds OBJ ...] [--tag NAME]". Detail below. | C0569 (its two recut lines), C0570 (recut line, already fixed) | neither | T7`
- `recut_cmp | fix | :525 message names the field, old and new target, "no VA", "field bytes equal"; verdict unchanged. One new bad control case; Index :115 counts taken from that run. | C0518 | release-list | T9.1`
- `recut_proof | fix | gate_run (:353-355): when the gate is not clean, print its "FAIL" and "gate: REFUSED" lines (first 20) and its last line. Index :116 adds --control. No rc change. | C0569 ("write rc 1" line) | release-list | T9.1`
- `xbe_write | keep | Tool untouched. tools.md:140 adds --self-test. | none | LISTED | T7 (doc only)`
- `manifest | fix | :129-131: -h/--help prints the docstring, rc 0; no argument or an unknown word unchanged (rc 2). | none | neither | T7`
- `gen_creationfunc | keep | tools.md:46 adds "[--out DIR]", "--self-test" and "without --out it overwrites src/<unit>.cpp". | none | neither | T7 (doc only)`
- `gen_registerme | keep | None. No merge with gen_creationfunc. | none | neither | none`
- `gen_stl | fix | :84 write_text(text, encoding="utf-8", newline="\n"). | none (C0573 class) | neither | T7`
- `registerme/classify | retire | Delete the file; drop tools.md:117; trim C0416's line naming it (cookbook route). | none | neither | T7`
- `registerme/litpins | fix | -h/--help -> docstring, rc 0 (:11-12); refuse rc 2 a dir not under .run/ (:13-14, as docstring :2 says); newline="\n" on the writes (:85, :96-104). | none | neither | T7`
- `ApplySymbols, ExportProgram, TrimAnalyzers | keep | None. | none | neither (stamp / snapshot key) | none`
- `DelinkRanges, RenameDuplicates | keep | Stamp unchanged. tools.md:352 gains: "RenameDuplicates.java is in neither stamp nor key: an edit shows only as recut_cmp differences at the next recut.py; edit it only in a re-cut task." | none | neither | T7 (doc only)`

**recut.py detail** (all three refusals before :211, so a refused run leaves no run folder):
- R1: `recut: REFUSED: tool-changed: <files> differ from HEAD; commit or revert them, then re-run`. Source: `recut_proof.tools_changed()`.
- R2: `recut: REFUSED: <recut_proof's head-proof-stale text>` (it already ends "run recut_proof.py rebind"). Evaluated by recut_proof's own code (:169-171), not re-implemented in recut.py.
- R3: print the fail lines, then `recut: REFUSED: N pin-row fails that a re-cut does not clear; fix or drop those rows (symbols_pin.txt / pin_hand.txt), then re-run`. Source: pin_rows `row_fail_lines` (:1694), built as `check` (:1801) builds it, without I10, minus lines starting `FAIL pin-row units-text` (step 5 rewrites that file). A pin_rows Refuse is refused the same way.
- Undo: `restore()` moves each derived dir to `<run>/failed/` instead of rmtree (:120-121). The FAILED line adds `failed cut kept: <run>/failed/; reasons: PY tools/recut_cmp.py <run>/pre/delink <run>/failed/delink --pins-pre <run>/symbols_pin.pre.txt`.
- `--control`: one CTL_CASES row per refusal; a step-7 failure must leave `failed/` populated. Docstring Steps and Restore paragraphs updated.

**recut_cmp :525 detail.** `old relocation changed: field 0x<off> target <old> -> <new>`; add `; <new> has no VA in the symbol files` when unresolved; add `; field bytes equal: a rename by delinker fallback if <new> has the old row's VA in derived/xdk/**/crosscheck.jsonl`. With no relocation at that offset: `... target <old> lost`. Keep the prefix and the `; shared-data:` suffix (tag logic :653). It still returns (None, reason).

## 2. Merges across areas
None. litpins into name_sites `--literal-content` is rejected: overlap, not superset. delink / byte_compare.cut_check, build / precheck / match_one, and manifest / check_env are callers or separate pins.

## 3. Not judged
None at tool level. Two sub-items:
- `delink one`: does it still run on today's snapshot?
- gen_creationfunc's default overwrite: is every existing target fully generated? Decide at M6's one-unit proof.

## 4. Order
1. recut.py R1 (T7) lands before T9.1 opens recut_cmp.py or recut_proof.py. Protective, not hard.
2. T9.1's two tool edits are committed before any re-cut, and no re-cut stays uncommitted across them. HEAD's proof then reads "tool hash stale": expected, read only by commit-msg; the next recut.py writes a fresh one.
3. C0518 retires only when both the recut_cmp message (T9.1) and the kept failed cut (T7) are in. Without the latter the message is never seen in the recut.py flow.
4. T7 verifies recut.py with `--control` plus R1-R3 on the live tree; no real re-cut is needed.
5. Doc lines last, in one T7 commit; Index :115 after T9.1's control run. PHASE_PLAN.md:42 and :70 go through plan_edit.py (Claude). C0569.md:9 ("the cut and its hashes are in place") is now false: correct it when trimming.

## Reasoning that decides
- A re-cut with a row-level pin_rows fail cannot succeed: the gate inside `recut_proof write` fails, then undo. R3 only delivers that verdict 5-6 minutes earlier; the real check is untouched.
- R1 and R2 are existing rules moved before the expensive step; the late checks stay.
- Undo deletes the only evidence. recut_proof prints one summary line per pair and no gate FAIL text, and neither can be reproduced on the restored tree.
- classify's job runs in-chain (recut_cmp with `--pins-pre`), and it crashes on recut.py's layout.

## Rejected
- RenameDuplicates into the stamp: costs a `--repro` (two fresh runs) that never runs that script.
- A full gate run before the cut: legitimate re-cuts start red (C0427, C0511).
- Reverting T4.1's undo, or auto-admitting fallback renames in recut_cmp: the second weakens the D121 account.
- Full-docstring `--help` for build and xbe_write: a LISTED edit under review for tools with no trap; xbe_write's CLI has no caller.
- Merging gen_creationfunc with gen_registerme: abstraction with no trap behind it.
- recut_proof REFUSED rc 1 -> 2: moot once recut.py refuses first.
- Removing or restricting gen_stl `--out`: no evidence of misuse.

## Would change my mind
- R3: the row check takes over about a minute, or a non-units-text row class is shown to clear at a re-cut.
- Kept failed cut: a cut is multi-GB. Then print recut_cmp's reason lines from recut_proof instead.
- litpins: a run today gives empty pins.txt and refused.txt. Then retire.
- build / xbe_write: another area's T9.1 work opens those files anyway.
- classify: a reviewed re-cut needs hand accounting that recut_cmp refuses.

## Facts relied on
- I read: `run_cmp` returns only the last `pre ` line (recut_proof.py:99-104); `gate_run` prints rc / count / relink only (:344-355); `write` refuses tool-changed after the cut (:364-367); recut.py's pre-cut refusals (:186-210), undo on any non-zero rc (:223, :263, :111-140), and `--pins-pre` always passed (:262); the recut_cmp refusal site (:515-525).
- Retrievers found:
  - head-proof-stale (:169-171) is decidable from HEAD.
  - Only `units-text` and I10 change across a re-cut; `row_fail_lines` needs no build dir (pin_rows.py:1694, :1721-1725, :1801-1805); the gate runs it at gate.py:912.
  - The gate keeps no per-layer text (last.json fields, gate.py:1037-1041).
  - Proof staleness reddens only commit-msg:151.
  - LISTED is verifier_lock.py:28-64; the release list is export/release_list.txt:13-14; HOW_WE_WORK.md and tools.md are in neither.
  - classify.py:27 and :30 miss the layout recut.py:211-214 writes; recut_cmp covers renames at :287-292 and :442.
  - litpins selects by ctor site (:25-33), name_sites by census key (literal_content.py:7-16); RegisterMe ctor families are still planned (GENERATION_PLAN.md:32, :66; PHASE_PLAN.md:43, :46).
  - The stamp is read only by recut.py:75-78 (delink.py:176, :293-315).
  - `pick` and `_game_module` have no outside reference; relocscan is in six cookbook entries, `one` in C0016.
  - manifest.py:129-131; gen_stl.py:83-84; gen_creationfunc.py:340-342; build.py:12-15, :196.

## Thin
- Nothing here was run; all of it is read from source.
- No wall time is on record for the pin-row check. T7 measures it.
- Calling recut_proof's binding code before the cut without a false refusal is unproven. If it cannot be done, T9.1 exposes :169-171 as a function.
- Decision for the developer: after T4.1, recut.py has no route to land a reviewed not-clean re-cut (the `review: yes` plus `rebind` flow). Such a cut must be chained by hand.
- recut.py:40 says it prints "hashes, counts and paths only (D46)". Confirm gate FAIL lines are allowed in recut_proof's output; if not, print the gate's last line only.
- HOW_WE_WORK.md is neither LISTED nor release-listed; whether it is Project Architect-managed was not checked.

Files: `<repo>\tools\recut.py`, `<repo>\tools\recut_proof.py`, `<repo>\tools\recut_cmp.py`, `<repo>\tools\delink.py`, `<repo>\tools\manifest.py`, `<repo>\tools\gen_stl.py`, `<repo>\tools\registerme\classify.py`, `<repo>\tools\registerme\litpins.py`, `<repo>\docs\ops\tools.md`, `<repo>\HOW_WE_WORK.md`.
