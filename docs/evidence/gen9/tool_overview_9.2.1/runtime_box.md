# Tool overview 9.2.1 — area runtime_box (T6.c5, 2026-12-18)
Tools (15): the blocks below, in brief order.
How: parsers read first; `PY tools/<t>.py --help` run for 10 (all rc 0; xbdm_* only after :539/:525 showed argparse exits before any socket); not run: compiler_pin, msvc_fixtures (brief), xbe_pristine, vv_inputs (no handler), msvc71 (library).
Callers: `git grep -n -w` over tools tests githooks docs/ops docs/matching HOW_WE_WORK.md .claude/skills (rg not on PATH; tracked files); code callers = import/subprocess lines. Traps: none of the 15 is in docs/evidence/gen9/cookbook_sort_9.2.1.md (grepped whole). Card: `card.py slice expert`.
Counts: 15 blocks; LISTED 9; release-list 0; stale-doc findings 10; no PA3 tool is a caller.

### xbdm_probe — `tools/xbdm_probe.py`
- purpose: read-only XBDM checks of the running retail game on the box vs the pinned XBE; D83 read side.
- in/out: `--identify | --known-true | --sections | --verify SYM [--va HEX] [--module NAME] [--rehearse] | --self-test` (:528-538); reads config/local_paths.json `xbox_ip` (:402-405), config/matched_set.toml + retail XBE via matched_set._xbe (:408-415); writes nothing; TCP 731; exit 0 pass, 1 check/socket fail, 2 refusal (:20, :566-568).
- callers: tools: xbdm_deploy.py:37 (wire helpers); hooks: none; gate controls: none (own `--self-test`, not in the gate); docs: runtime.md:3-23, setup.md:207, validation.md:288-289, HOW_WE_WORK.md:42, INDEX.md:275 (+ tools.md, 7 validation/gen*.md).
- overlaps: xbdm_deploy (second client: own guard, Mock, serve, self_test); both load retail via matched_set._xbe.
- traps: none
- docs/help: `--help` rc 0, argparse line 1 only, no exit codes (docstring :1-20 has them). stale: D75 cited at xbdm_probe.py:1, tools.md:137, inputs.md:49; D75 is superseded (rules/gen3/D75.md:2 `superseded-by:D82`), the active rule is D83.
- lock: neither
- spans: `tools/xbdm_probe.py:1-58` (doc, ALLOWED :49, DENY :50), `:82-97` (check_host, guard), `:129-144` (Probe.send), `:184-203` (identify: connects outside send; check_host vs its own cands), `:313-383` (live), `:439-525` (self_test; DENY used only here :500), `:528-568` (main).
- notes: identify's host safety rests on `_configured_host` (:402) alone; DENY is test data, the guard is the allow list.

### xbdm_deploy — `tools/xbdm_deploy.py`
- purpose: attended writer of `F:\Games\<boot_folder>\default.xbe`; the only D83 write exception, no launch verb.
- in/out: `[--rehearse] preflight|deploy [<xbe>]|status|restore`, `--self-test` (:519-524); reads config `boot_folder`, `original_install`, `xbox_ip`; source XBE = pin or `derived/relink/**/relinked.xbe` (:106-121); writes only the boot path on the box; exit 0/1/2, stderr `xbdm_deploy: REFUSED` (:20, :398-403).
- callers: tools: none in code; docs: runtime.md:25-47, setup.md:209, restore.md:48, inputs.md:57-61, HOW_WE_WORK.md:40 (card Tools row), .claude/skills/project-architect/SKILL.md:174 (D83) (+ tools.md, 8 validation/gen*.md).
- overlaps: xbdm_probe (wire layer imported :37-38; post-deploy check is the probe's `--verify`, runtime.md:34).
- traps: none
- docs/help: `--help` rc 0, flows and `--rehearse` shown, no exit codes. stale: tools.md:136 `<verb>` but the CLI takes a flow `preflight|deploy|status|restore` (:521; verbs are ALLOWED :45); `OPEN (T3)` comments on number form and drivelist shape (:43, :48-49, :227) though runtime.md:38-46 records live T4/T5.1 passes.
- lock: neither
- spans: `tools/xbdm_deploy.py:1-57` (doc, ALLOWED, FORMS), `:64-86` (boot_path refusals), `:89-103` (guard_deploy), `:106-121` (source_ok), `:128-215` (Client, send), `:225-264` (preflight, deploy, status), `:267-370` (run), `:406-506` (self_test), `:519-547` (main).
- notes: the box-write guard is unlocked: an ALLOWED or FORMS change needs no review task.

### check_env — `tools/check_env.py`
- purpose: toolchain env checks (python, hooksPath, config, msvc71 + include sha256 pins, iced_x86, objdiff_cli); `--pin` writes the pins.
- in/out: `[--pin] [--pins FILE] [--msvc-dir DIR] [--config P]` (:121-127); reads config, config/toolchain.sha256, config/objdiff_cli.sha256; `--pin` writes the pins file (:52-62); one `ok|FAIL <check>` line each, 10 lines (setup.md:127); exit 0 all ok, 1 any FAIL (:188).
- callers: tools: gate.py:617 (subprocess via `_tool`, gate config), compiler_pin.py:40, public_walk.py:651; gate controls: gate_controls.py:411, :420, :906, :1321 (toolchain-hash/-header/-split, last-red-global; 23 hits); docs: setup.md:27, :96, :127, :202, HOW_WE_WORK.md:88, validation.md:274, codex_review_kit.md:22, :50, :53, restore.md:24 (+ 11 more doc files).
- overlaps: none (manifest.py pins inputs, check_env tools).
- traps: none
- docs/help: `--help` rc 0, full docstring (RawDescription). stale: tools.md:26 Index `[--pin]` omits `--pins`, `--msvc-dir`, `--config` (usage at :3).
- lock: LISTED
- spans: `tools/check_env.py:1-35` (doc, consts), `:45-87` (headers, write_pins, check_pins), `:90-118` (objdiff, iced), `:121-188` (main).
- notes: relative `--pins` resolves against cwd (:175); capstone (requirements.txt:4, va_dis) is not checked.

### xbe_pristine — `tools/xbe_pristine.py`
- purpose: one-off retail input check: per-section digests (raw or size-prefixed), RSA header signature, ISO layout.
- in/out: `[<xbe>] [--config P] [--manifest P] [--iso [P]] | --self-test` (:3-4, :148-164); reads config, manifest, XBE, ISO, gitignored config/xbox_retail_pubkey.json (:28); exit 0 pristine yes, 1 no, 2 refusal (:6).
- callers: tools: none in code (audit_public.py:117 comment); docs: inputs.md:102-113, setup.md:109, INDEX.md:182 (+ tools.md:139, validation/gen1.md).
- overlaps: manifest.py verify (sha1 pin of the same inputs), xbe_info run_checks (header checks).
- traps: none
- docs/help: no --help: main (:148-164) has no handler; `--help` runs the full check. stale: REDUMP = None and output `redump: not compared (no redump record available)` (:22, :140) vs inputs.md:85, :116-118 (redump match done 1.3 T3).
- lock: neither
- spans: `tools/xbe_pristine.py:1-33` (doc, layouts, key), `:36-93` (digests, signature, ISO), `:94-145` (run), `:148-164` (main), `:167-201` (self_test).
- notes: ISO check cannot be skipped (`iso` never None at :163); self-test scratch fixed at `.run/1.1/` (:27); no caller since gen1.

### compiler_pin — `tools/compiler_pin.py`
- purpose: compiles each `config/compiler_pin.toml` [[function]] source with cl 13.10 and byte-compares to retail (toolchain pin proof).
- in/out: `[--control] [--only NAME] [--self-test]` (:123-128); runs check_env first (:39-44), msvc71.compile_one, byte_compare by subprocess (:47-55); writes `.run/<phase>/pin/` and deletes it (:32, :134-136); exit 0/1/2 (:12-14).
- callers: tools: none in code (candidates.py:97, gate_controls.py:55, pin_rows.py:119 read the toml or docs/evidence/compiler_pin.md); sources tests/pin/*.cpp (5); docs: tools.md:32 (+ 10 more files, most citing the toml or evidence doc).
- overlaps: match_one.py and precheck.py (compile + compare one function); build.py (compile).
- traps: none
- docs/help: not run (brief); argparse (:124) line 1 only, so no exit codes in `--help`. stale: tools.md:32 Index omits `--control`, `--only`, `--self-test`.
- lock: neither
- spans: `tools/compiler_pin.py:1-140` (whole tool).
- notes: last run unchecked; the toml and evidence doc share its name, hiding that the script has no caller.

### msvc71 — `tools/msvc71.py`
- purpose: library: cl 13.10 per-call env, `compile_one`, `preprocess`, `CODE_RE` (D4002 by message code, C0026).
- in/out: library only (no main); `compile_one(bindir, src, flags, obj, scratch=None)`, `preprocess(...)` -> `(ok, codes, text)` (:29-48); writes obj / preprocessed file; no exit codes.
- callers: tools: build.py:32, compiler_pin.py:26, flag_census.py:34, match_one.py:64, matched_set.py:56, probe_form.py:41, provenance_lint.py:124, relink.py:132; gate controls: gate_controls.py:427-445; docs: tools.md:63, :223-229, inputs.md:50-52, setup.md (+ 5 validation/gen*.md).
- overlaps: none
- traps: none
- docs/help: no --help: library, no `__main__`; docstring :1-8 is the contract. stale: none found (tools.md:224-229 == code).
- lock: LISTED
- spans: `tools/msvc71.py:1-48` (whole).
- notes: none

### msvc_fixtures — `tools/msvc_fixtures.py`
- purpose: builds the fixture exes (plain, /LTCG) with modern VS Build Tools for pe_info/pdb_info self-tests; never the matching compiler.
- in/out: `[--out DIR]` default `.run/<phase>/fixtures` (:3, :25-36); vswhere, vcvarsall, cmd /c .bat (:79-117); writes exes, logs, versions.json under DIR; exit 0 built, 1 build failed, 2 no toolset (:10).
- callers: tools: pe_info.py:281, :340, pdb_info.py:575 (self-tests); docs: setup.md:61, tools.md:64.
- overlaps: none
- traps: none
- docs/help: not run (brief); parser :121-123 prints the docstring and returns 0 before any work. stale: tools.md:64 Index omits `[--out DIR]`.
- lock: neither
- spans: `tools/msvc_fixtures.py:1-141` (whole).
- notes: modern-compiler fixtures only; used only by two self-tests.

### byte_compare — `tools/byte_compare.py`
- purpose: one delinked obj function vs retail XBE bytes with reloc patching (match/provisional/mismatch); `--self-check` over the whole cut; also the shared retail loader (`setup`) and cut marker check (`cut_check`).
- in/out: `--obj O --symbol S --va HEX [--symbols T...] [--xbe P] [--config P]`, `--self-check` (:3-4, :362-370); reads obj, T5 jsonl or symbols.txt, retail XBE (sha1 == pin); self-check scratch `.run/<phase>/byte_compare_selfcheck/` deleted (:50, :351); exit 0/1/2 (:19-21).
- callers: tools: gate.py:640, :850-867, :323-325 (`_phase_run_dir`), candidates.py:477, delink.py:1110, match_one.py:293-297, matched_set.py:558, name_sites.py:236, compiler_pin.py:49 (32 import/call lines); tests: control_only.py:18, precheck_controls.py:27; gate controls: gate_controls.py:663, :1310, :4794 (32 hits); docs: tools.md:202-211, validation.md:286-287, :324, codex_review_kit.md:50 (+ 8 more files).
- overlaps: coff_info `--check-xbe` and va_dis `obj` resolve the same relocs vs retail (three resolvers); `setup` (:163-196) duplicates matched_set._xbe (matched_set.py:234).
- traps: none
- docs/help: `--help` rc 0, argparse description line 1: no verdicts or exit codes (docstring :1-22 has them). stale: none found.
- lock: LISTED
- spans: `tools/byte_compare.py:1-52` (doc, `_phase_run_dir`), `:81-160` (resolve, extent, compare), `:163-196` (setup), `:213-283` (controls), `:286-308` (cut_dir, cut_check), `:311-359` (self_check), `:362-386` (main).
- notes: private `_phase_run_dir` is a de facto shared helper (gate.py:259 copies it, gate.py:489 monkeypatches it).

### va_dis — `tools/va_dis.py`
- purpose: retail/prototype disassembly by VA (capstone), prototype PDB public by VA, our COFF function beside retail with reloc targets (`obj`), vtable slots (`vt`).
- in/out: `dis RVA SIZE [PVA [PSIZE]] | sym PVA... | obj OBJ SYM [RVA] | vt RVA N` (:3-7); reads retail XBE, prototype exe, derived/pdb_info/default/publics.json (from `pdb_info --dump`), config/retail/symbols.txt + symbols_pin.txt; writes nothing; exit 0 same, 1 difference, 2 usage/not found (:19).
- callers: tools: flag_census.py:39, :124 (subprocess `obj`), probe_form.py:244; tests: probe_form_controls.py; docs: START_HERE.md:93, wave_coder_rules.md:9, pool_buckets.md:109, :147, needs.md:83, setup.md:72, INDEX.md:337 (+ 7 more files).
- overlaps: byte_compare (verdict) and match_one/objdiff (diff) on one function; va_dis is the human-readable view.
- traps: none
- docs/help: `--help` rc 0, full docstring (:195-196). stale: none found.
- lock: neither
- spans: `tools/va_dis.py:1-35` (doc), `:54-60` (the capstone printer), `:71-103` (dis, sym), `:104-165` (cmd_obj reloc compare), `:166-196` (vt, main).
- notes: flag_census relies on its rc 0/1/2 as a verdict while it is unlocked; capstone not pinned by check_env.

### pe_info — `tools/pe_info.py`
- purpose: PE reader: headers, sections, .reloc, CodeView RSDS, decoded Rich header; importable `parse_pe`.
- in/out: `<exe> [--json] | --self-test` (:3-4, :195-219); reads the exe; self-test builds fixtures via msvc_fixtures, scratch `.run/1.2/pe_selftest` (:363); exit 0 parsed, 1 self-test fail, 2 refusal (:5).
- callers: tools: relink.py:133, xbe_write.py:23, pdb_info.py:335, candidates.py:84, name_sites.py:144, pin_rows.py:109, proto_map.py:48, provenance_lint.py:127, units_seed.py:39 (13 import lines); gate controls: none direct; docs: tools.md:84, :192-196.
- overlaps: none
- traps: none
- docs/help: `--help` rc 0, full docstring. stale: see pdb_info (tools.md:196 exit line).
- lock: LISTED
- spans: `tools/pe_info.py:1-49` (doc, PRODUCTS), `:64-169` (rich, parse_pe), `:195-219` (main), `:339-390` (self_test).
- notes: self-test scratch fixed at `.run/1.2/` (:363).

### pdb_info — `tools/pdb_info.py`
- purpose: PDB 7.00 reader (MSF, info, DBI, modules, procs, publics, section contributions) + exe/pdb pair check; `--dump` feeds va_dis `sym`.
- in/out: `<pdb> [--exe EXE] [--json] [--dump DIR under derived/] | --self-test [--fallback]` (:4-5, :292-348); writes 4 json under DIR (:323-333); self-test scratch `.run/1.2/pdb_selftest`, `pdb_fallback` (:537, :582); exit 0/1/2 (:6-7).
- callers: tools: pdb_types.py:30, candidates.py:82, name_sites.py:143, pin_rows.py:107, proto_map.py:47, provenance_lint.py:125, units_seed.py:38 (11 import lines); gate controls: none direct; docs: tools.md:82, :192-196.
- overlaps: pdb_types (TPI side of the same PDB; imports read_streams).
- traps: none
- docs/help: `--help` rc 0, full docstring. stale: tools.md:196 `Exit 0 found, 1 not found, 2 refusal` sits under the shared heading `## pe_info, pdb_info, pdb_types` (:192) but holds only for pdb_types; pdb_info.py:6-7 (1 = pair mismatch) and pe_info.py:5 differ.
- lock: LISTED
- spans: `tools/pdb_info.py:1-50` (doc, consts), `:70-199` (read_streams, parse_pdb), `:200-247` (validate, contrib_stats), `:292-348` (main), `:574-607` (self_test).
- notes: file 31.7k chars: outline before range reads.

### pdb_types — `tools/pdb_types.py`
- purpose: VC 7.1 TPI reader (llvm-pdbutil refuses it, C0023): class, enum, locals, names; importable `load_tpi`, `tsize`, `locals`, `scope_locals`, `names`.
- in/out: `[--pdb P] [--config P] class NAME [--methods] | enum NAME | locals PROC | names` (:382-394); default PDB prototype_dir/default.pdb; writes nothing; exit 0 found, 1 not found, 2 refusal (:19-20).
- callers: tools: provenance_lint.py:126, name_sites.py:966, :1018, pin_rows.py:108, gen_creationfunc.py:211; gate controls: gate_controls.py:2601, :4488-4510 (lane-recs-shared); docs: CONVENTIONS.md:93, :235, START_HERE.md:56, :63, readability_standard.md:111, :143, :279, wave_coder_rules.md:19, gate_review.md:59 (+ 6 more files).
- overlaps: pdb_info (MSF/DBI side).
- traps: none
- docs/help: `--help` rc 0, argparse line 1 + subcommands; exit codes only in docstring. stale: tools.md:194-195 names importers "provenance_lint and name_sites"; pin_rows.py:108 and gen_creationfunc.py:211 import it too.
- lock: LISTED
- spans: `tools/pdb_types.py:1-46` (doc, recs, load_tpi), `:95-135` (tsize), `:206-255` (class, enum), `:256-305` (scope_locals, locals), `:363-379` (names), `:382-425` (main).
- notes: module-global `recs` (:33): gate.py:180, :657 build it on the main thread; the lane-recs-shared control guards that.

### xbe_info — `tools/xbe_info.py`
- purpose: XBE reader: header, certificate, sections, libraries, InitFlags, known-true checks; importable `parse_xbe`, `va_to_off`, `run_checks`.
- in/out: `<xbe> [--json] [--config P] [--manifest P] | --self-test` (:3-4, :242-279); reads config + manifest (refuses without them); self-test scratch `.run/1.1/xbe_selftest` (:318); exit 0/1/2 (:5-6).
- callers: tools: byte_compare.py:36, coff_info.py:146, delink.py:510, relink.py:135, xbe_write.py:25, xbdm_probe.py, xbdm_deploy.py, xbe_pristine.py:20, va_dis.py:33, matched_set.py:58 (24 import lines); gate controls: gate_controls.py:316, :795-797; docs: inputs.md:90-100, tools.md:188-190, validation.md:278, INDEX.md:269.
- overlaps: xbe_pristine (checks on the same header).
- traps: none
- docs/help: `--help` rc 0, docstring (:243-245). stale: none found (inputs.md:91-95 == code).
- lock: LISTED
- spans: `tools/xbe_info.py:1-44` (doc, layout tables), `:75-152` (va_to_off, parse_xbe), `:153-192` (run_checks, manifest_status), `:242-279` (main), `:316-365` (self_test).
- notes: self-test scratch fixed at `.run/1.1/` (:318).

### coff_info — `tools/coff_info.py`
- purpose: i386 COFF inspector; `--check-xbe` checks every reloc against the retail XBE; importable `pinned_sha`, `load_names`, `parse`.
- in/out: `<obj> [--check-xbe] [--config P]` (:256-260); reads obj, T5 export under derived/ghidra/retail-<sha8>/, retail XBE; writes nothing; exit 0 ok, 1 parse error or any mismatch/unresolved/off-field, 2 refusal (:12-13).
- callers: tools: byte_compare.py:35, matched_set.py:55, gate.py:305, :638 (`pinned_sha`), delink.py:581-789, relink.py:389, recut_proof.py:142, recut_cmp.py:114 (31 import lines); gate controls: gate_controls.py:28, :115, :135, :633; docs: tools.md:29, :198-200.
- overlaps: byte_compare and va_dis `obj` (same reloc S+A resolution, separate code: coff_info.py:171-240 vs byte_compare.py:81-100).
- traps: none
- docs/help: `--help` rc 0, argparse line 1, no exit codes. stale: none found.
- lock: LISTED
- spans: `tools/coff_info.py:1-35` (doc), `:51-105` (parse, show), `:108-141` (pinned_sha, load_names), `:144-253` (check_xbe), `:256-271` (main).
- notes: a missing obj raises an uncaught FileNotFoundError (:262), a traceback, not the documented refusal path.

### vv_inputs — `tools/vv_inputs.py`
- purpose: the one loader of config/local_paths.json (path keys resolved and existing) and of the inputs manifest (sidecar-checked).
- in/out: `[--config P]` prints every key and value (:108-113); importable `load_config`, `input_path`, `load_manifest`, `REPO`; exit 2 on any refusal (:23-25).
- callers: tools: 40 tool files name it (git grep), incl. gate.py, gate_controls.py (17 hits), build.py, delink.py, relink.py, manifest.py (uses MANIFEST_SHA1 :82), xbdm_probe.py, xbdm_deploy.py, audit_public.py; docs: inputs.md:62-63, HOW_WE_WORK.md:53, setup.md:111, public_route.md:73, :232, :239, codex_review_kit.md:19, :53, restore.md:30 (+ 11 more files).
- overlaps: none
- traps: none
- docs/help: no --help: main (:108-113) has no handler; `--help` loads the config and prints all values. stale: tools.md:134 Index omits `[--config P]` (inputs.md:63 has it).
- lock: LISTED
- spans: `tools/vv_inputs.py:1-117` (whole).
- notes: the CLI prints `xbox_ip` and local paths to stdout, values inputs.md:49, :60 say never appear in logs; deploy keys `boot_folder`, `original_install` are not validated here (inputs.md:57).

## Observations
- Help gap: six argparse tools show docstring line 1 only (xbdm_probe:529, xbdm_deploy:520, byte_compare:363, coff_info:257, compiler_pin:124, pdb_types:383), no exit codes; check_env:122's form fixes it.
- Missing `--help`: xbe_pristine (:148) and vv_inputs (:108) run on `--help`; vv_inputs then prints the config values.
- Merge candidates: three reloc resolvers (byte_compare.py:81-160, coff_info.py:144-253, va_dis.py:104-165), two pinned-XBE loaders (byte_compare.py:163, matched_set.py:234); LISTED ones need review tasks.
- Fixed `.run/1.x/` scratch in self-tests: xbe_info:318, xbe_pristine:27, pe_info:363, pdb_info:537, :582; byte_compare `_phase_run_dir` already exists for this.
- Retire candidates: xbe_pristine (no caller since gen1), compiler_pin.py (no caller).
- D75 is superseded but still cited (xbdm_probe.py:1, tools.md:137, inputs.md:49).
- Safety lock gap: xbdm_deploy and xbdm_probe hold the D83 guards but are neither LISTED nor release-listed.
- check_env pins iced_x86 only; capstone (va_dis) is unpinned at run time.
- No Project Architect tool defect seen (card.py slice ran clean).
