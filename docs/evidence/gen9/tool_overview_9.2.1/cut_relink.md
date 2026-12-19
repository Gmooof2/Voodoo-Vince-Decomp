# Tool overview 9.2.1 — area: cut / relink / re-cut / generators (T6.c3)
Tools (18): delink, build, relink, recut, recut_cmp, recut_proof, xbe_write, manifest, gen_creationfunc, gen_registerme,
gen_stl, registerme/classify, registerme/litpins; ghidra_scripts ApplySymbols, DelinkRanges, ExportProgram,
RenameDuplicates, TrimAnalyzers (.java). Date 2026-12-18.
How: `PY tools/<t>.py --help` (13 Python tools; parser read first, each one handles it before any work); java: header
comments read, no --help. Callers: grep over tools/ tests/ githooks/ docs/ops/ docs/matching/ HOW_WE_WORK.md
.claude/skills/ (+ cookbook for no-caller tools). Docs: docs/ops/tools.md Index :9-141 and sections; card
`card.py slice expert`. Counts: 15 blocks for 18 tools (java in 2), 17 stale or help-gap findings, 3 traps (C0518, C0569, C0570).

### delink — `tools/delink.py`
- purpose: Ghidra ingest of the pinned retail XBE, symbol apply, per-unit retail object cut (the D123 expected objects).
- in/out: `delink.py --fresh | --repro | --snapshot-control`; `ingest [--fresh]`, `pick`, `relocscan [--unit U]`,
  `one <va>` (all `[--config P]`). Reads retail XBE, config/retail/{symbols.txt,symbols_pin.txt,units.toml}; writes
  derived/ghidra/retail-<sha8>/, derived/delink/retail-<sha8>/ (objs, hashes.txt, cut.complete), Ghidra project +
  snapshot-<sha8>/ (scripts.stamp) outside the repo, logs .run/<phase>/logs/delink_*. Exit 0/1/2 (docstring :9, :17-18, :26).
- callers: tools: recut.py:229-230 (`--snapshot-control`, `--fresh`); relink.py:390, :482 (lazy, mem guard + SCRIPTS);
  candidates.py:80, :478, :512, :521; match_finish_batch.py:498-500 (`_phase_run_dir` only); gate_controls.py:1076
  (control lock-imports: the gate must not import it); docs: tools.md:36, :388-417, setup.md, public_route.md,
  gate_review.md, INDEX.md (+ validation docs, 75 lines).
- overlaps: byte_compare.cut_check is the cut-marker reader (delink re-exports it :115); relink cut uses the same
  Ghidra project and DelinkRanges.
- traps: none in T5's list.
- docs/help: `--help` rc 0. Stale: `pick` help ("apply the T6 selection rule", :1255) points at a rule whose doc is
  retired (tools.md:417 -> docs/retired/tools_history.md); `pick` has no caller (grep). Two `--fresh` flags with
  different jobs: top-level = full cut (:1242), `ingest --fresh` = recreate project (:1253); dispatch :1268-1286.
- lock: neither (deliberately: gate_controls.py:1076-1086).
- spans: `tools/delink.py:1-60` (docstring CLI), `:117-146` (mem guard 6144 MB), `:163-317` (snapshot key, stamp),
  `:382-484` (ingest), `:857-993` (fresh), `:991-1103` (PIN_SET, pin check, repro), `:507-646` (pick, one),
  `:1240-1288` (main).
- notes: `pick`/`one` look like phase-1/2 leftovers (one: byte_compare.py comment and cookbook/gen1/C0016 only).

### build — `tools/build.py`
- purpose: compile every src unit with its units.toml `opt` into one obj per unit; the gate's build step and library.
- in/out: `build.py --src D --out D [--config P]`; reads units.toml, msvc71_dir; writes `<out>` (must be under .run/,
  wiped). Exit 0 built, 1 compile failure, 2 refused (:208-225).
- callers: tools: gate.py:303, :761; gate_controls.py:26 (+8 sites); relink.py:473, :909, :1829 (lazy); matched_set.py:53,
  :401; annotations.py:31; flag_census.py:219; astra_review.py:39 (phase_id only); docs: HOW_WE_WORK.md:66, tools.md:22,
  :231-246, CONVENTIONS.md, reference_unit.md (+ validation docs, 17 lines).
- overlaps: precheck.py and match_one.py build through it or msvc71 (unchecked for match_one).
- traps: none.
- docs/help: `--help` rc 0; help gap: no exit codes and no STEER refusal in --help (docs tools.md:238-246 hold them).
- lock: LISTED.
- spans: `tools/build.py:36-50` (constants, STEER, CAP), `:62-127` (unit map, flags_of, include resolver),
  `:128-183` (build), `:195-228` (main).

### relink — `tools/relink.py`
- purpose: exact-cover census of the retail XBE, whole-image cut, relink with pinned LINK 7.10, XBE compare; its
  `gate_check` is the gate's relink layer.
- in/out: `relink.py census|cut|link|check` (subparser required, :2348); writes derived/relink/retail-<sha8>/
  {census.json, cut/, link/...}. Exit 0 equal, 1 any differ / check failed, 2 refusal (help :21, :52, :62, :76).
- callers: tools: gate.py:309, :888; gate_controls.py:32, :1272; precheck.py:48, :248; recut.py:230 (`cut`);
  public_walk.py:659, :669 (`cut`, `check`); tests/control_only.py:21; docs: HOW_WE_WORK.md:70, tools.md:119, :350-361,
  setup.md, runtime.md, public_route.md, gate_review.md (+ validation docs, 87 lines).
- overlaps: delink (same project, DelinkRanges); xbe_write (relink calls its library, not its CLI).
- traps: none in T5's list (C0575 is public_walk's figures, not relink).
- docs/help: `--help` rc 0 (130 lines). Stale: card HOW_WE_WORK.md:70 `census|cut|check` omits `link`
  (Index :119 and :2357 have it).
- lock: LISTED.
- spans: `tools/relink.py:1-116` (docstring per subcommand), `:306-359` (census), `:385-437` (_do_cut:
  RenameDuplicates then DelinkRanges :413-416), `:470-540` (cut), `:1131-1698` (_link), `:1824-2153` (_all_ours),
  `:2154-2272` (check_whole, gate_check), `:2345-2377` (main).
- notes: 143,783 chars; reaches unlisted delink only lazily in `cut` (:390, :482), documented at :131.

### recut — `tools/recut.py`
- purpose: the one re-cut chain: pre copy, delink --fresh, relink cut, xdk_report, config pins, recut_proof write;
  restores on failure (9.2.1 T4.1).
- in/out: `recut.py [--adds OBJ ...] [--tag NAME]`, `--control [--tool PATH]` (:166-185). Writes
  .run/<phase>/recut/<tag>/{pre/, symbols_pin.pre.txt}, derived/delink + relink cut, config/{delink_cut.sha256,
  units_text.txt, verifier.sha256, recut_proof.json}. Exit 0 proof written, 1 step failed / RESTORE FAILED, 2 usage or
  refusal (help, :187-210, :244).
- callers: tools: none run it (pin_rows.py:8, :421, :1823 and recut_proof.py:310 name it in text); hooks: none;
  docs: HOW_WE_WORK.md:71, tools.md:114, astra_review.md, INDEX.md (+ validation docs, 29 lines).
- overlaps: none (it chains delink, relink, xdk_report, pin_rows, verifier_lock, recut_proof by subprocess, :67-73).
- traps: C0570 (misbehaved, no restore after a refused cut: fixed 9.2.1 T4.1, :89-165); C0569 (misread,
  `recut_proof write rc 1` read as a failed cut: message fixed T4.1, :153).
- docs/help: `--help` rc 0. Stale: (1) PHASE_PLAN.md:70 Interfaces pointers moved: step() now :67-73, pre copies
  :211-215, derived rewrite :229-234, config writes :243-263 (in `cut()` :226-263), and :42 still says "no restore";
  (2) card HOW_WE_WORK.md:71 shows `--tag NAME` required, help/code default `recut` (:14, :176);
  (3) Index tools.md:114 shows bare `PY tools/recut.py`, no `--adds`/`--tag`.
- lock: neither (R9.2-003: not LISTED, not release-listed).
- spans: `tools/recut.py:1-42` (help), `:60-73` (OUTS, step), `:89-165` (save, restore, undo), `:166-224` (main,
  refusals, pre copy), `:226-263` (cut), `:266-410` (control).
- notes: imports recut_cmp only for `hashes` (:57, :83) and recut_proof internals (:58); recut_cmp.py and
  recut_proof.py must be at HEAD (recut_proof refuses tool-changed, R1439/R1438).

### recut_cmp — `tools/recut_cmp.py`
- purpose: R1/D121 account of every delinked object across a re-cut (gone, new, name-only, relocs-added, T17 shared data).
- in/out: `recut_cmp.py PRE_DIR CUR_DIR [--adds OBJ ...] [--pins-pre FILE] [--syms-pin FILE]`; `--control [--tool PATH]`.
  Reads two hashes.txt + objects, symbols files, matched_set.toml. Exit 0 clean, 1 OTHER/gone/new/bad adds,
  2 refusal (help :64).
- callers: tools: recut_proof.py:78, :95 (subprocess per pair), :450-497 (library in its control); recut.py:57, :83;
  registerme/classify.py:14; docs: tools.md:115, gate_review.md, codex_review_kit.md, INDEX.md (+ validation docs, 63 lines).
- overlaps: none.
- traps: C0518 (misbehaved, open): xbsymdb-fallback rename reads "old relocation changed" (:525).
- docs/help: `--help` rc 0 (101 lines); Index :115 control counts "24 bad, 19 good": unchecked (no control run).
- lock: release-list.
- spans: `tools/recut_cmp.py:1-123` (docstring rules), `:147-206` (symbol_vas, shape, targets), `:490-574`
  (relocs_added, C0518 :525), `:575-704` (compare), `:981-1315` (control), `:1316-1368` (main).
- notes: its control writes hashes.txt with `write_text` default newline (:972, :978, :1028): CRLF on Windows, scratch only.

### recut_proof — `tools/recut_proof.py`
- purpose: seal a re-cut's delink_cut.sha256 / verifier.sha256 to clean recut_cmp + gate verdicts; commit-msg admits on it.
- in/out: `write --pair PRE CUR [--adds ...] ... --pins-pre FILE`, `check --staged`, `rebind`, `--control`. Writes
  config/recut_proof.json (LF, :401, :440). Exit 0 / 1 not clean (nothing written) / 2 usage or missing input (help :19-20).
- callers: tools: recut.py:58, :258-263; hooks: githooks/commit-msg:151 (`check --staged`); astra_review.py:496 (path);
  xdk_report.py:23 (text); docs: tools.md:116, INDEX.md, gate_review.md, astra_review.md, setup.md, git_guide.html
  (+ validation docs, 41 lines).
- overlaps: none.
- traps: C0569 (misread: `write rc 1` read as a failed cut).
- docs/help: `--help` rc 0. Stale: Index tools.md:116 `write|check|rebind` omits `--control` (help :12).
- lock: release-list.
- spans: `tools/recut_proof.py:1-83` (docstring), `:151-276` (binding, check), `:309-321` (pins_at_cut, tools_changed),
  `:359-447` (write, rebind), `:448-636` (control), `:637-683` (main).

### xbe_write — `tools/xbe_write.py`
- purpose: XBE from a linked PE plus the pin XBE (imagebld equivalent); library for relink.
- in/out: `xbe_write.py <pe> --xbe P --out P` (`--out` under derived/relink/, :29, :366-367), `--self-test`.
  Exit 0 equal, 1 DIFF, 2 refusal (:375-380).
- callers: tools: relink.py:136, :1741-1777, :2231-2236, :2314-2322 (write, write_section, compare and private
  _pe_fields/_align/_digest/_relocs); gate_controls.py:4451 (planted file); CLI: none; docs: tools.md:140, :363-368.
- overlaps: none.
- traps: none.
- docs/help: `--help` rc 0; help gap: args carry no help text, no exit codes (:354-358). Stale: Index :140 omits
  `--self-test`.
- lock: LISTED.
- spans: `tools/xbe_write.py:1-34` (docstring), `:135-227` (write_section, write), `:228-250` (compare),
  `:309-352` (self_test), `:353-384` (main).
- notes: relink uses 4 private helpers: the real API is wider than the documented one (tools.md:364).

### manifest — `tools/manifest.py`
- purpose: input hash manifest and the retail XBE pin.
- in/out: `manifest.py build|verify [--config P] [--manifest P]`; build writes config/inputs.manifest.jsonl, its .sha1,
  config/check.retail_xbe.sha (bytes, LF, :78-92). Exit 0/1/2 (help).
- callers: tools: proto_map.py:46, :325 (hash_file); public_walk.py:650 (`verify`); audit_public.py:711 and
  vv_inputs.py:94 (remedy text); docs: HOW_WE_WORK.md:88, inputs.md, setup.md, restore.md, contributor.md,
  START_HERE.md, public_route.md (+ validation docs, 17 lines).
- overlaps: check_env.py pins the toolchain, manifest the inputs (separate files).
- traps: none.
- docs/help: no argparse: `--help` prints the docstring, rc 2 (:129-131), a help request read as a usage error.
- lock: neither (its outputs inputs.manifest.jsonl and check.retail_xbe.sha are LISTED).
- spans: `tools/manifest.py:1-32` (docstring), `:58-92` (scan, build), `:93-127` (verify), `:128-140` (main).

### gen_creationfunc — `tools/gen_creationfunc.py`
- purpose: generate a unit's src file of SwampScript creationFunc rows (C0135 form).
- in/out: `<obj> <VA>... [--out DIR]` (default writes src/<path>, :6, :342), `--self-test` (regenerates Spring.cpp at
  963b13ce9 into .run/<phase>/). Needs llvm-objdump. Exit 0/1 (help :22, :36); refuse() exits 1 via sys.exit(str) (:165-166).
- callers: tools: family_census.py:575 (text); gen_registerme.py:17 (text); docs: tools.md:46,
  readability_standard.md, family_census.md (+ validation docs, 14 lines).
- overlaps: gen_registerme (same family, same unit lookup :183).
- traps: none.
- docs/help: `--help` rc 0. Stale: Index :46 omits `--out` and `--self-test`.
- lock: neither.
- spans: `tools/gen_creationfunc.py:1-25` (docstring), `:52-159` (self_test), `:169-347` (main).

### gen_registerme — `tools/gen_registerme.py`
- purpose: RegisterMe ctor merge fragment for a unit (D133, C0377).
- in/out: `<obj> <VA>... [--out DIR]` (DIR under .run/, else rc 2, :50); stdout default; rc 1 a row failed. LF (:147).
- callers: tools: gen_creationfunc.py:18, :183 (text); docs: tools.md:47 (+ validation docs, 5 lines).
- overlaps: gen_creationfunc.
- traps: none.
- docs/help: `--help` rc 0; none found.
- lock: neither.
- spans: `tools/gen_registerme.py:1-19` (docstring), `:41-155` (main).

### gen_stl — `tools/gen_stl.py`
- purpose: explicit-instantiation lines for a unit's std:: rows (C0096 form).
- in/out: `<obj> (--symbol S... | --symbols-from F) [--callees OBJ] [--out FILE]`; refuses rc 2 (:18, :28).
- callers: tools: none; docs: tools.md:48; cookbook 19 entries (C0024, C0212, C0479, C0485, ...).
- overlaps: none.
- traps: none in T5's list. Read, not run: `--out` writes `Path.write_text` with the platform newline (:84): CRLF on
  Windows (C0573 class, not in docs/evidence/gen9/eol_writers_9.1.md); `--out` path unrestricted.
- docs/help: `--help` rc 0; none found.
- lock: neither.
- spans: `tools/gen_stl.py:1-27` (docstring), `:59-88` (main), `:89-157` (callee_block, row_lines).

### registerme/classify — `tools/registerme/classify.py`
- purpose: account a re-cut's `.rdata` OTHER as defsym renames at newly pinned VAs (C0412, 5.4 T27).
- in/out: `classify.py <pre>`; reads PRE/symbols_pin.txt, PRE/relink/cut/.rdata/.rdata.obj (:27, :30) and the current
  cut .rdata.obj (:22). Exit 0/1/2 (help).
- callers: tools: none; docs: tools.md:117; cookbook C0416.
- overlaps: recut_cmp (imports it, :14; T17 shared-data rule since 8.2 covers part of the job: unchecked).
- traps: none.
- docs/help: `--help` rc 0. Stale: the pre layout it reads predates recut.py: recut.py writes
  `<run>/pre/cut/.rdata/` and `<run>/symbols_pin.pre.txt` (recut.py:211-214), so a recut.py run's pre/ is not a valid
  `<pre>` without hand copying.
- lock: neither.
- spans: `tools/registerme/classify.py:1-69` (whole).
- notes: module-level script (parses args at import, :19); no caller since 5.4.

### registerme/litpins — `tools/registerme/litpins.py`
- purpose: RegisterMe class-name literal pin proposals (D133, C0416), validated by pin_rows replant.
- in/out: `litpins.py <dir>`; writes <dir>/{pins.txt, refused.txt, freed.txt} (:96-104).
- callers: tools: none; docs: tools.md:118; cookbook C0416.
- overlaps: name_sites `--literal-content` (8.3 T9, D161) proposes `??_C@` literal pins through pin_rows too (tools.md
  name_sites section): likely superset, unchecked.
- traps: none in T5's list. Read, not run: writes with `write_text` platform newline (:85, :96-104), CRLF on Windows.
- docs/help: no argparse; `--help` prints the docstring, rc 1 (:11-12). Stale: docstring says a dir under
  .run/<phase>/ (:2) but nothing enforces it (:13-14).
- lock: neither.
- spans: `tools/registerme/litpins.py:1-107` (whole).
- notes: module-level script; no caller since 5.4.

### ApplySymbols, ExportProgram, TrimAnalyzers — `tools/ghidra_scripts/{ApplySymbols,ExportProgram,TrimAnalyzers}.java`
- purpose: ApplySymbols applies symbols.txt + symbols_pin.txt names, creates/fills functions (:1-12); ExportProgram
  writes functions/symbols.jsonl + summary.json (:1-3); TrimAnalyzers disables 3 analyzers, throws if one is renamed (:1-5).
- in/out: Ghidra headless script args (symbol files; output dir); no exit code of their own (a throw fails analyzeHeadless).
- callers: tools: delink.py:872 (ApplySymbols postScript, --fresh), :439 (ExportProgram), :182 (TrimAnalyzers
  preScript); recut.py:25 (stamp text); docs: tools.md:50, :143-161, :404-407, setup.md (+ validation).
- overlaps: none.
- traps: none.
- docs/help: no --help: Java headless scripts, not CLIs. None found.
- lock: neither; ApplySymbols + ExportProgram are in the scripts stamp (delink.py:176); TrimAnalyzers is in the snapshot
  key instead (delink.py:170, :223).
- spans: `tools/ghidra_scripts/ApplySymbols.java:1-47` (contract header; file 562 lines),
  `tools/ghidra_scripts/ExportProgram.java:1-176`, `tools/ghidra_scripts/TrimAnalyzers.java:1-31`.

### DelinkRanges, RenameDuplicates — `tools/ghidra_scripts/{DelinkRanges,RenameDuplicates}.java`
- purpose: DelinkRanges calls the extension's DelinkProgram once from an args file (cmd.exe 8191-char cap, :1-6);
  RenameDuplicates renames duplicate function names to `<name>_<va8>` in memory before DelinkProgram (:1-7).
- in/out: headless script args; read-only project for RenameDuplicates (nothing saved).
- callers: tools: delink.py:933 (DelinkRanges, --fresh); relink.py:413-416 (RenameDuplicates then DelinkRanges, cut);
  docs: tools.md:50, :352.
- overlaps: none.
- traps: none.
- docs/help: no --help: Java headless scripts. None found.
- lock: neither; DelinkRanges is in the scripts stamp (delink.py:176); RenameDuplicates is in neither the stamp nor the
  snapshot key.
- spans: `tools/ghidra_scripts/DelinkRanges.java:1-29`, `tools/ghidra_scripts/RenameDuplicates.java:1-41`.
- notes: a RenameDuplicates edit changes the next relink cut with no stamp refusal; only recut_cmp's object compare sees it.

## Observations
- Retire candidates: registerme/classify and registerme/litpins (no caller since 5.4; classify's pre layout no longer
  matches recut.py; litpins likely overtaken by name_sites `--literal-content`, unchecked); delink `pick` (retired rule
  doc, no caller) and possibly `delink one`.
- Merge candidate: gen_creationfunc + gen_registerme share unit lookup and form (gen_registerme.py:17); low value, both small.
- Help gaps: manifest (`--help` rc 2) and litpins (rc 1) treat help as an error; build and xbe_write `--help` lack exit
  codes the docs hold.
- Card/Index drift: HOW_WE_WORK.md:70-71 (relink `link`, recut `--tag`), tools.md:46, :114, :116, :140 short forms.
- PHASE_PLAN.md:42 and :70 (recut Interfaces) describe pre-T4.1 recut.py: line pointers and "no restore" stale.
- Line endings: gen_stl.py:84 and litpins.py:85-104 write CRLF on Windows (not in eol_writers_9.1.md); recut_cmp control too.
- Stamp coverage: RenameDuplicates.java is neither stamped nor keyed (delink.py:170, :176).
- xbe_write's real API includes 4 private helpers used by LISTED relink.py; both are LISTED, so no lock gap.
- Project Architect defects: none seen in this area (tools/outline.py, tools/run.sh used; card.py slice worked).
