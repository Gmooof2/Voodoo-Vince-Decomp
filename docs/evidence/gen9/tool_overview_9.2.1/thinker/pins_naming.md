Verdicts for pins_naming.md: 2 keep, 9 fix (2 doc-only), 0 merge, 0 retire. Three departures from T5/T6's suggested fixes are marked DEPARTS and explained in section 5. No source was run; all facts are from reads.

## 1. Verdicts

`pin_rows | fix |` One check-neutral edit, FAIL set unchanged. (a) `hand-stale` text at :1716-1719: keep the tokens `hand-stale` and `unused`, replace the parenthetical. No row: `symbols_pin.txt has no row of that va and name: add the hand/xref row or delete this line`. Row of another class (fold-alias): `that row is routed <cls>, which takes no pin_hand line: delete this line`. (b) `--help` prints the full docstring (:1819, name_scan.py:674 form); `--config` gets help text. `| C0506; C0568 (pin_hand half) | LISTED | T9.1`

`pin_size | keep | none | none | neither | none`

`name_scan | fix (doc only) |` tools.md:65 Index row: exit 1 also on an unused LISTED entry and a misbehaved control. `| none | neither | T7`

`name_sites | fix |` (format stretched: nine sub-changes, six trap entries)
- a. Canonical writes: only a run with none of `--unit --pins --rows --min-rows` writes derived/name_sites/{names.jsonl,residue.jsonl,pins.txt}. Any other bare run writes them to `.run/<phase>/name_sites/` and says so. `--doc` with `--pins` is refused.
- b. Stamp: the canonical run also writes `derived/name_sites/stamp.json` (sha256 of its inputs, the candidates.py:167-198 pattern) and exposes `fresh()`. `--check-cut` refuses when it is absent or stale: `REFUSED derived/name_sites is stale (<input> changed): run PY tools/name_sites.py first`.
- c. `--check-cut` with `--pins` refused: `the cut names a pin only after a re-cut; trial a pin with pin_rows State.replant plus candidates.compute (C0511)`.
- d. `--check-cut`, after any `neither pinned nor residue` FAIL, one line: expected after a new lane until the pin pass; a site deferred past this phase goes in ACCEPTED_SITES as a `t<phase>pending` key.
- e. `--near`: proposed lines pass through the pin_rows replant loop (apply_replant :1295-1325) before near_pins.txt is written and before `--apply` writes (:1637, :1655). A line pin_rows fails is not written and is printed with pin_rows' cause.
- f. DEPARTS. apply_replant's site-only drop (:1293-1294) stays; its message names the route: `not auto-applied (no byte check, 4.2 T10): hand line under a ruling, or a t<phase>pending key`.
- g. `--ambiguous` dry run, one line: lines file and count; `a VA absent from it is not in this class's pool: it needs a ruling, not --apply`.
- h. Scratch: AMB_OUT (:1671) and LIT_OUT (:1969) move from `t3`/`t9` to `.run/<phase>/name_sites/`.
- i. Help: full docstring (:2071); `--near`, `--promote-data`, `--promote-corr` help say they write near.jsonl/near_pins.txt, promote.jsonl, corr.jsonl even when dry. tools.md:434, :446 follow.

`| C0507 (g); C0569 (e); C0567 (b, d, with pool_buckets' part); C0568 (a, h, i, with pin_rows); C0570 (f, with units_seed); C0572 (d, with naming_levers and pool_buckets); C0511 line trimmed (c; candidates' half stays) | neither; ships | T7`

`name_sites_controls | fix |` Run as a script: print `not a CLI: PY tools/name_sites.py --control <name>`, exit 2. Today rc 0 with no output reads as a pass. Preventive, no trap recorded; first to drop if T7 is tight. `| none | neither; ships | T7`

`naming_levers | fix |`
- (1) Loaders at :203-204 and :1617-1622 call `name_sites.fresh()`; stale or absent: `REFUSED derived/name_sites is stale (<cause>): run PY tools/name_sites.py`, exit 1.
- (2) `--census --write` needs `--out PATH`; OUT_CENSUS (:2038) deleted; refusal: `needs --out PATH (this phase's file, never an earlier phase's)`.
- (3) Remove `--prediction`, its NEEDS_DIR writes and pred_render (:1882-1909). It rewrites the closed 7.5 record under a "Gen 8 pin pass" header and nothing reads it.
- (4) Help: full docstring (:2636).
- (5) tools.md:463-465, :484, Index :68 match the code.

`| C0557 (stale half); C0572 (census part) | neither | T7`

`literal_content | fix (doc only) |` tools.md Index row: not a CLI; the D161 route behind `name_sites.py --literal-content` and `--control literal-content-planted`. `| none | neither | T7`

`units_seed | fix |`
- (1) `--write` refusal (:716-717) stops saying `use --force`. It says the file carries hand or `--route --apply` edits that a re-seed discards, names `--route --class C [--apply]` and `--check`, and allows `--force` only on a ruling. `--force` help says what it discards.
- (2) Dry `--route`: a KEEP line marks a unit whose stored delink_reason differs from the route's (`reason text changes with --apply`), as RELEASE already marks `(units.toml already)` (:1543-1549).
- (3) Help: full docstring (:1577); docstring :8 points to docs/retired/tools_history.md; Index tools.md:130 gains `--route --class C [--apply] [--unit N]` and `--controls`.

`| C0570 (delink_reason part) | neither; ships | T7`

`units_seed_controls | fix |` As name_sites_controls: `not a CLI: PY tools/units_seed.py --controls`, exit 2. `| none | neither; ships | T7`

`symbol_statuses | keep | none | none | neither; ships | none`

`proto_map | fix |` `--help` prints the full docstring; the three options (:766-768) get help text. DEPARTS: no merge with pin_rows' mask_proc/similarity copy. `| none | neither; ships | T7`

## 2. Merges across areas
No file merges. Three rule alignments for the owning areas:
- candidates.compute accepts a pin pin_rows refuses (`name-not-public`, `dup-name-two-vas`); it should defer to pin_rows. This is the remaining half of C0511.
- family_census reads residue.jsonl (:38, :524) with a missing-only check; it should call `name_sites.fresh()`.
- recut: a "pin_rows layer green before the cut" precondition would also catch hand-written lines. That is the cut_relink thinker's call.

## 3. Not judged (sub-items; every tool has a verdict)
- name_sites c: does any control, public_walk step or recipe pass `--check-cut` with `--pins`? If yes, print the text as a note instead of refusing.
- units_seed (2): were 9.1's two stale units still in the routed class after the near lines were dropped? If not, the marker does not show them; a unit that leaves class C keeps its old text untouched, and candidates.py:957 and pool_sizing.py:422 read that text.
- naming_levers (3): does needs_controls call pred_render? If yes, keep the function and drop only the flag and writes.

## 4. Order
1. name_sites a and b land before naming_levers (1) and family_census's check.
2. Per tool, behaviour edits before the help change: the docstring becomes the help, so edit it once.
3. pin_rows (T9.1) depends on nothing in T7: name_sites e uses the existing `State.replant`. C0568 closes only when both land.
4. tools.md lines after their code.
5. A trap entry retires only after its known-bad case is shown refused: stale stamp, a near line pin_rows fails, `--census --write` without `--out`, `--check-cut --pins`.

## 5. Why, and what I rejected
- **Bare run keeps writing (DEPARTS from "dry means no write").** The bare run is the derive step; `--check-cut`, naming_levers and family_census read its files. The real hazards are two. A `--unit` or `--pins` run overwrites names.jsonl and pins.txt with partial or trial content (main :2250-2271). No reader checks freshness: C0557's "half-fix" at naming_levers:352 is a doc string only.
- **Site-only drop stays (DEPARTS; T5 called it misbehaved).** apply_replant's docstring (:1280-1281) states it as the 4.2 T10 rule: a caller-xref pin is kept only when its byte check passed. Removing it lowers the evidence bar for auto-applied pins (D140).
- **No mask_proc merge.** pin_rows.py:246 says "not imported: D119"; pin_rows imports only LISTED modules, and verifier_lock's write() refuses an unlisted closure module. Importing proto_map would put a 15-importer library under the lock. The bodies are identical in behaviour today.
- **No copy of pin_rows' rule into near_check.** A second copy drifts again, and pin_rows judging at apply holds whatever the difference is.
- **Not mtime.** Copies and checkouts change mtimes, and candidates' sha stamp already exists.
- **No `--out` option for `--ambiguous`/`--literal-content`.** A tool-named scratch dir needs no option, and nothing else reads those paths.
- **No split** of name_sites or naming_levers; no trap traces to file size.
- **literal_content and pin_size not retired.** One carries the D161 mutant control; the other is a read-only hand tool with a backtest.

## 6. What would change my mind
- A ruling that site-only caller-xref pins may auto-apply when pin_rows passes them: then remove :1293-1294 instead of f.
- The derive taking minutes: readers rebuild instead of refuse.
- A gate control matching the old `hand-stale` parenthetical: keep that text and append.
- A tight T9.1 review budget: drop the pin_rows edit (lowest value here); C0506 stays, C0568 half-open.

## 7. Facts and sources
- Direct reads: name_sites.py:2069-2294 (dispatch, writes); name_sites.py:1278-1303 (apply_replant docstring and pre-drop); pin_rows.py:1706-1723 (hand-stale text).
- retriever-code:
  - No freshness check in any reader of derived/name_sites; candidates.py:167-198 has the stamp pattern (refusal :1381-1383).
  - run_near writes SYMS_PIN directly (:1626-1655) with no pin_rows call.
  - `State.replant(pin)` exists (pin_rows.py:544-556); only `row_ok` is called from matched_set.
  - mask_proc/similarity identical; verifier_lock hashes per file (:85-87), and any change is its own `review: yes` task (:18).
  - units_seed `--route --apply` leaves the header sha stale, so `--write` refuses and `--force` re-seeds from config only (:713-763).
  - naming_levers paths and refusals (:2038, :2593-2664).
  - `.run/<phase>` comes from byte_compare.py:39-44; no other reader of the t3/t9 paths.
  - HOW_WE_WORK.md:56, :62; `.gitignore:27 /derived/`.
- retriever-digest: cookbook C0506-C0572 wrong moves and right forms.

## 8. Thin evidence
- C0569's exact rule gap (pin_rows counts rel32 sites only, pin_rows.py:677; run_near counts all) is the retriever's inference, not checked against the 8 lines. Fix e does not depend on it.
- Stamp input list: candidates.jsonl, matched_set.toml, symbols.txt, symbols_pin.txt, proto_map functions.jsonl, retail_folds.jsonl, ghidra applied functions.jsonl, cut hashes.txt. Completeness is unverified; the coder confirms against load/derive.
- public_walk's check_cut_early (release-listed) depends on derive order (public_walk.py:663). One walk after b would show whether the stamp turns it red.
- Derive runtime is unknown.

Files: <repo>\tools\name_sites.py, pin_rows.py, naming_levers.py, units_seed.py, proto_map.py, name_sites_controls.py, units_seed_controls.py (same folder); <repo>\docs\ops\tools.md.
