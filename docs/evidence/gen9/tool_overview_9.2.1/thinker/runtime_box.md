All paths are under `<repo>\`. Nothing was run or edited; facts come from the pointers and seven retriever-code answers.

## 1. Verdicts
No T5 trap names any of these 15 tools (runtime_box.md:4), so every trap cell is "none" and no cookbook entry retires from this area.

- xbdm_probe | fix | `_configured_host` (:402-405) refuses unless `xbox_ip` is null, one address, or a list of at most two: "xbox_ip must be null, one address, or two candidates for --identify"; add one self-test case. `--help` prints the full docstring (check_env.py:122 form). D75 becomes D83 at :1, tools.md:137, inputs.md:49. | none | neither; add to export/release_list.txt | T9.1
- xbdm_deploy | fix | Guard logic unchanged. `--help` full docstring. Replace the `OPEN (T3)` comments (:43, :48-49, :227) with the runtime.md:38-46 result, only where that record answers them. tools.md:136 `<verb>` becomes `[--rehearse] preflight|deploy [<xbe>]|status|restore | --self-test`. | none | neither; add to export/release_list.txt | T9.1
- check_env | keep | No code change. tools.md:26 gains `[--pins FILE] [--msvc-dir DIR] [--config P]`. No capstone check. | none | LISTED | T7 (doc line only)
- xbe_pristine | retire | Run it once, record the result in validation/gen9.md, then delete the file. Remove tools.md:139; keep inputs.md:102-113 as a dated record marked "retired 9.2.1, last at <commit>"; fix the inputs.md:85 cross-reference (to :116-118); drop the pubkey lines at setup.md:109-110 and restore.md:31. | none | neither | T7
- compiler_pin | keep, fix | Run plain, `--control` and `--self-test` once and record in validation/gen9.md (last run 2026-10-26). `--help` full docstring. tools.md:32 gains `[--control] [--only NAME] [--self-test]` and "manual proof, no caller". If the run fails, stop and report; no repair in T7. | none | neither | T7
- msvc71 | keep | No change. | none | LISTED | none
- msvc_fixtures | keep, fix | tools.md:64 gains `[--out DIR]`. `_default_out` (:25-33) becomes `vv_inputs.phase_run_dir()/"fixtures"` once that helper exists. | none | neither | T7 for the doc line; the helper switch rides T9.1
- byte_compare | fix | `--help` full docstring (verdicts, exit 0/1/2). The `_phase_run_dir` body moves to `vv_inputs.phase_run_dir()`; the name stays as an alias, because gate.py:489 patches it and gate, gate_controls and compiler_pin call it. | none | LISTED | T9.1
- va_dis | fix | Any uncaught error (capstone missing, unparseable obj) prints its traceback and exits 2, never 1; the capstone message names `PY -m pip install --require-hashes -r requirements.txt`. Docstring gains: "`obj` is a view (names from symbols.txt, no static labels); the match verdict is byte_compare's". | none | neither | T7
- pe_info | fix | Self-test scratch `.run/1.2/pe_selftest` (:363) becomes `vv_inputs.phase_run_dir()/"pe_selftest"`. | none | LISTED | T9.1
- pdb_info | fix | Self-test scratch (:537, :582) moves to the same helper. tools.md:192-196: one exit line per tool (pdb_info.py:6-7, pe_info.py:5, pdb_types.py:19-20). | none | LISTED | T9.1 for code; T7 for the doc
- pdb_types | fix | `--help` full docstring. tools.md:194-195: delete the importer names (four import it; the list goes stale). The module-global `recs` stays. | none | LISTED | T9.1 for code; T7 for the doc
- xbe_info | fix | Self-test scratch `.run/1.1/xbe_selftest` (:318) moves to the helper. | none | LISTED | T9.1
- coff_info | fix | A missing or unreadable obj (:262) prints `coff_info: REFUSED obj not found: <path>` and exits 2. `--help` full docstring. | none | LISTED | T9.1
- vv_inputs | fix | CLI only (:108-113). `-h/--help` prints the docstring and exits 0 before any load. Any argument other than `--config P` exits 2 with `vv_inputs: unknown argument <a>; usage: vv_inputs.py [--config PATH]`. Output is `key: ok|null`, never a value. Add `phase_run_dir()`. Update the docstring (:5), setup.md:111 and tools.md:134. | none | LISTED | T9.1

## 2. Merges across areas
- **Phase scratch dir:** one home, `vv_inputs.phase_run_dir()`. gate.py:258-263 keeps its inline copy, which must exist before tools import. The copies at delink.py:80-88, build.py:185-192 and astra_review.py:113-114 belong to their own areas' verdicts. This comes from the byte_compare notes line and README:33-34, not an overlap line.
- **byte_compare.setup and matched_set._xbe:** no merge. Both check sha1 against the pin through the same two primitives (`coff_info.pinned_sha`, `vv_inputs.input_path`). `setup` also loads the T5 tables and takes `--xbe`; `_xbe` needs neither, which the box tools rely on.
- **xbe_pristine and manifest.py verify / xbe_info run_checks:** no code moves. manifest verify carries the pin after the retirement.
- **compiler_pin and match_one / precheck / build:** no merge. It is a fixed five-function proof with a known-bad control.
- **va_dis and match_one / objdiff:** no merge; view against verdict.
- **Three reloc resolvers (all in this area):** no merge.
  - byte_compare judges a whole function, with a provisional verdict.
  - `coff_info --check-xbe` checks every reloc field in the obj.
  - va_dis diffs instructions with names from symbols.txt.
  - The first two are LISTED and independent, which is worth more than shared code for the verdict tool.

## 3. Not judged
None. Two verdicts carry a check: compiler_pin (does it still pass today?) and xbe_pristine (its final run).

## 4. Order
1. T7 deletes xbe_pristine before any task sweeps `--help` across tools. No sweep touches `vv_inputs.py --help` until T9.1 lands: it prints config values today.
2. In T9.1, `vv_inputs.phase_run_dir()` lands first, then the byte_compare alias, the three self-tests and the msvc_fixtures switch.
3. After T9.1's LISTED edits: one `verifier_lock.py write` re-pin, then refresh the public walk's `vv_inputs` step (public_walk.py:649 keeps its output hash; public_route.md:239).
4. xbdm: check what astra_review.py:516 does with the release list first. Then make the edits and add both files to the list in T9.1, with both `--self-test`s passing before and after.
5. xbe_pristine: run, record, then delete. compiler_pin: run before its help edit.

## Reasoning that decides
- **xbdm lock:** D83 requires `review: yes` to deploy, but an edit to ALLOWED or FORMS needs no review today. The release list is the fitting lock: its header covers private-only, never-shipped files and has no re-cut fallback. LISTED is wrong because listed files ship and xbdm_deploy is excluded from the export on purpose.
- **identify:** `check_host(host, cands)` at xbdm_probe.py:189 can never refuse, and `_configured_host` dials every list entry. The cap makes the tool enforce the contract stated at vv_inputs.py:18.
- **vv_inputs:** inputs.md:49 and :60-61 say values never reach logs, and inputs.md:62-63 already says "prints keys"; the code prints values. audit_public does not check private values, so the tool is the only guard.
- **va_dis:** flag_census.py:130-142 treats only rc 2 as special and discards stderr, so a crash (rc 1) becomes a "same" or "worse" census row. The crash paths are uncaught at va_dis.py:54-58 and :107.
- **xbe_pristine:** no caller, not a setup or restore step, and the manifest pin carries its job. Keeping it means four fixes: `--help` runs the full check, the ISO check cannot be skipped, the REDUMP line is stale, and flipped retail copies go to `.run/1.1`.
- **compiler_pin:** deleting it orphans tests/pin and toml fields that candidates.py:494 hashes and gate_controls.py:96 reads. It is also the only source-tree-independent known-good and known-bad proof of the compiler.
- **Scratch:** HOW_WE_WORK.md:56-58 puts all scratch under `.run/<phase>/`; the fixed `.run/1.x` self-test paths breach it.

## Rejected
- capstone in check_env: the gate runs check_env (gate.py:617) and never uses capstone, so the gate would go red for a non-gate dependency.
- Self-tests importing `byte_compare._phase_run_dir` with no helper move: a private name imported from three more files, and xbe_info would load twice.
- Rewording `load_config` refusals to drop paths: 40 importers and public_route.md:73 cite the text. This remainder stays: refusals still print the offending path.
- A refusal for unknown arguments in msvc_fixtures: no trap, and it writes scratch only.
- Fixing xbe_pristine, or retiring compiler_pin: reasons above.

## Would change my mind
- astra_review turns release-list membership into paid reviews: use a two-line commit-msg rule instead (hooks verdict).
- A recorded disagreement between two resolvers on one obj: merge them under review.
- compiler_pin fails today: reopen, and retire the script, tests/pin and the toml sources together.
- A new input dump or revision is planned: keep and fix xbe_pristine.
- The reviewer refuses the helper move into vv_inputs: fall back to the lazy import.

## Facts and sources
- Read directly: runtime_box.md; vv_inputs.py:1-117; xbdm_probe.py:40-97, :184-203, :396-416, :526-568; xbdm_deploy.py:38-121; xbe_pristine.py:146-165.
- Lock: LISTED is tools/verifier_lock.py:28-64 and lists itself; githooks/commit-msg:140-155 requires a `review: yes` task; docs/ops/*.md are in neither list; export/release_list.txt:1-4 and :8; allowlist.txt:10 and :101; rules/D83.md:6.
- va_dis and coff_info: flag_census.py:124-142; requirements.txt pins capstone 5.0.9 with a hash; coff_info.py:262 is uncaught, and nothing reads coff_info's rc by subprocess.
- compiler_pin: last run in validation/gen1.md:140-144; its five VAs are also matched_set.toml rows; tools.md:32 is the only doc naming the script.
- Scratch: byte_compare.py:39-47 reads the `# Phase` line of PHASE_PLAN.md; the self-test dirs hold synthetic files and are deleted in `finally`.
- xbe_pristine and vv_inputs docs: setup.md:109-111; restore.md:30-31; validation/gen1.md:63-64; inputs.md:85 and :116-118.

## Thin evidence
- That a LISTED file missing from the export breaks it is the retriever's inference. byte_compare.py and coff_info.py look LISTED yet unmatched in the allowlist; the release list sidesteps the question.
- astra_review.py:516's use of the release list was not read. One retriever-code question settles it.
- The signature record conflicts: inputs.md:106-112 says "ok", gen1.md:64 says "not checked". The final xbe_pristine run settles it.
- Whether a va_dis crash row ever reached a tracked census doc was not checked; the fix holds either way.
- Whether the public walk compares the stored hash of the `vv_inputs` step is from a docstring only.
