# Tool overview 9.2.1: pins_naming
Tools (11): pin_rows, pin_size, name_scan, name_sites, name_sites_controls, naming_levers, literal_content, units_seed, units_seed_controls, symbol_statuses, proto_map. 2026-12-18, T6.c2.
Gathered: `PY tools/<t>.py --help` x11 (rc kept); each main() read; callers: word-boundary scan of tools/ tests/ githooks/ docs/ops/ docs/matching/ HOW_WE_WORK.md .claude/; imports by grep; tools.md Index :9-141 + sections; card slice expert; verifier_lock.py:28-64; release_list.txt:5-13; export/allowlist.txt; traps cookbook_sort_9.2.1.md:100-215.
Counts: 11 tools; 7 CLIs `--help` rc 0; 4 non-CLI modules (rc 0, no output); LISTED 1; release-list 0; stale-doc findings 14; trap entries 9. Doc hits = lines, incl. docs/ops/validation/gen*.md.

### pin_rows — `tools/pin_rows.py`
- purpose: the D119 pin-row check over config/retail/symbols_pin.txt (grammar, status vs tag, byte/site/corr/vptr/single routes, I10); the gate's `pin_rows` layer; `row_ok` gates matched_set pin admission (tools.md:326-328).
- in/out: `--build D [--config C]` check, exit 1 any fail, 2 Refuse (pin_rows.py:1833-1852); `--write-units-text` writes config/units_text.txt from units.toml (:1825-1832, :458). Reads symbols_pin.txt, config/pin_accepted.txt, pin_hand.txt, units_text.txt (tools.md:329-331).
- callers: tools: gate.py:307 (layer), precheck.py:47 (layer 7), matched_set.py:177,184 (lazy), name_sites.py:145 (+5 lazy), naming_levers.py:2109, units_seed.py:40, units_seed_controls.py:11, offpool_census.py:30, pool_buckets.py:594, pool_sizing.py:30, registerme/litpins.py:9, recut.py:250 (`--write-units-text` subprocess); gate controls: gate_controls.py:30 import, pin-* controls (e.g. :2792); tests/precheck_controls.py:31; docs: 255 hits in 16 files (tools.md:90,326-348; gate_review.md:21; validation gen4-8).
- overlaps: name_sites --near site rule disagrees with pin_rows' (C0569); candidates.compute accepts a pin pin_rows refuses (C0511, kept-entry trap line).
- traps: C0506 misread, open low value (hand-stale message, pin_rows.py:1716-1719); C0568 both, open (pin_hand line on a fold-alias row); C0569 both, open; C0511 trap line (section 4).
- docs/help: `--help` rc 0; stale: --help prints only docstring line 1 (`__doc__.split("\n")[0]`, :1819), the reference is the docstring :1-223; `--config` has no help text (:1821); otherwise tools.md:90 and :326-348 agree with the code; none found beyond that.
- lock: LISTED (tools/verifier_lock.py:56); ships (export/allowlist.txt:66).
- spans: `tools/pin_rows.py:1-223` (docstring), `:332-413` (Images), `:458-471` (write_units_text), `:474-559` (State init, replant), `:983-1072` (run_rows), `:1318-1458` (route, site_test, corr_route), `:1570-1694` (vptr_why, single_why), `:1694-1795` (row_fail_lines, C0506 :1716; i10), `:1795-1856` (check, row_ok, main).
- notes: 105 KB; one class State holds every route (:471-1795); 14 tools import it.

### pin_size — `tools/pin_size.py`
- purpose: proposes an exact extent for an unsized retail code pin from retail reach + next known start, or refuses (7.1 T3; pin_size.py:1-53).
- in/out: `propose VA...`, `--unsized`, `--backtest` (exit 0 iff exact >= 99% and shorter == 0); no arg -> usage, rc 2 (:272-274); unknown form -> usage rc 2 (:282-283). Reads symbols.txt, symbols_pin.txt, derived/ghidra functions.jsonl, delink cut; writes nothing (help text).
- callers: tools: none (units_seed.py:820,1047 and units_seed_controls.py:112,126 hit an attribute `pin_size`, not this tool); docs: 13 hits in 2 files (tools.md:91; validation/gen7.md:16,26,106).
- overlaps: none found (byte_compare.extent used as cross-check only, help text step 4).
- traps: none.
- docs/help: `--help` rc 0 (hand-rolled, :271-274); stale: none found.
- lock: neither; not shipped (absent from export/allowlist.txt).
- spans: `tools/pin_size.py:1-53` (docstring = help: method, refusal reasons), `:58-68` (sym_rows), `:68-203` (Sizer: descent, table read, padding), `:207-271` (cmd_propose, cmd_unsized, cmd_backtest), `:271-287` (main).
- notes: no tool or gate caller; run by hand in pin passes (gen7 validation). Candidate keep-as-is.

### name_scan — `tools/name_scan.py`
- purpose: finds PDB names in a tree in exact/variant/mangled spellings by class; exit 1 on an unlisted untagged src row (3.6 T11; name_scan.py:1-64).
- in/out: `[--tree DIR] [--label NAME] [--rows FILE] | --self-test` (:673-679); writes rows to `.run/<phase>/name_scan/rows.txt` or --rows; `--label` writes a section of docs/evidence/readability.md (:688-693); exit 0/1/2 (help "Exit").
- callers: tools: public_walk.py:639-641 (`--tree <ctl> --rows`, expects 0); gate controls: none; docs: 50 hits in 10 files (validation gen3-8; codex_review_kit.md:94); card: docs/evidence/name_scan_base.txt "replaced at each matching phase close" (card line 94).
- overlaps: provenance_lint (tagged names resolve in src; help header "existing"); readability_census (owns DOC, name_scan imports it, :690).
- traps: none.
- docs/help: `--help` rc 0 (full docstring, RawDescriptionHelpFormatter :674); stale: tools.md:65 Index says exit 1 "on an unlisted untagged src row" only; help and code (`exit_of`, :402) also exit 1 on an unused LISTED entry and a misbehaved control.
- lock: neither; not shipped.
- spans: `tools/name_scan.py:1-64` (docstring), `:65-332` (_words: LISTED reasons), `:332-410` (key, tagged_set, exit_of, path_class), `:410-541` (contexts, line_hits, scan), `:565-597` (allowlist_tree, dir_tree, write_rows), `:597-673` (controls, self_test), `:673-704` (main).
- notes: none.

### name_sites — `tools/name_sites.py`
- purpose: names unresolved reloc targets of pool rows by prototype site correspondence; also the promote, near, ambiguous, literal-content routes and their controls (name_sites.py:1-165).
- in/out: default run derives and writes derived/name_sites/{names.jsonl,residue.jsonl,pins.txt} (:2258-2271), `--doc` docs/matching/naming_residue.md, `--apply` appends to symbols_pin.txt via apply_write (:2292-2293, :2297); modes `--check-cut`, `--promote-data|--promote-corr|--promote-class [--apply --task]`, `--near [--apply]` (writes near.jsonl, near_pins.txt :1611-1614), `--ambiguous C [--max N]`, `--literal-content`, `--control C` (23 names); `--pins FILE` under .run/ only (:2117-2122); refusals exit 2 (:2111-2204); argparse error -> 2 (:2113-2116).
- callers: tools: candidates.py:83, family_census.py:28, naming_levers.py:27, pool_buckets.py:423,462,525, pool_sizing.py:29,636, units_seed.py:793 (route images), literal_content.py:175, name_sites_controls.py:16; gate controls: gate_controls.py:4986-4992 (`--control positive-planted` subprocess); docs: 233 hits in 25 files (tools.md:66,432-453; matching/offpool_census.md 52; validation gen3-8).
- overlaps: pin_rows (replant, routes; C0569 disagreement), naming_levers (reads residue.jsonl), literal_content (its route body), candidates (reads names).
- traps: C0570 misbehaved, half fixed (replant drops a site-only pin pin_rows passes, name_sites.py:1284-1287; open); C0507 misread, open (scope docstring :93-96); C0567 both, open (stale residue read without check); C0568 both, open (dry run rewrites derived/name_sites/; fixed .run/<phase>/t3|t9 paths); C0569 both, open (--near writes lines pin_rows refuses); C0572 both, open; C0511 trap line (--check-cut cannot show a new pin).
- docs/help: `--help` rc 0; stale: --help shows docstring line 1 only (`splitlines()[0]`, :2071), so the default run's writes (docstring :31) and the controls' meaning are absent from help, yet tools.md:434 sends routes and controls to `--help`; fixed `.run/<phase>/t3|t9` outputs in help text (:2083, :2089) breach the card's scratch-path rule (C0568).
- lock: neither; ships (export/allowlist.txt:83).
- spans: `tools/name_sites.py:1-165` (docstring), `:306-483` (derive, callee, check, resolve), `:557-658` (second_pass), `:895-946` (check_cut), `:1034-1146` (route_one, promote_route, apply_promote), `:1246-1329` (corr_replant, apply_replant; C0570 :1284-1287), `:1554-1674` (run_near), `:1839-1919` (run_ambiguous), `:1961-2069` (controls loader, run_literal_content), `:2069-2294` (main dispatch, default writes :2249-2294), `:2297-2368` (apply_write, disabled_pins).
- notes: 2368 lines, 137 KB, 12 modes in one main; the largest share of open traps in this area (6 entries).

### name_sites_controls — `tools/name_sites_controls.py`
- purpose: the bodies of name_sites' `--control` cases, moved out 6.3 T5 (name_sites_controls.py:1-7).
- in/out: not a CLI; loaded by name_sites.controls() (name_sites.py:1961-1965); prints and exit codes are name_sites'.
- callers: tools: name_sites.py:1965; export_public.py:69 (closure exemption); docs: 5 hits in 3 files (tools.md:67; validation gen6, gen8).
- overlaps: none (split of name_sites).
- traps: none of its own (name_sites' apply).
- docs/help: no --help: not a CLI, no `__main__` (module ends :846); `PY tools/name_sites_controls.py --help` ran, rc 0, no output; stale: none found.
- lock: neither; ships (export/allowlist.txt:84).
- spans: `tools/name_sites_controls.py:1-23` (header, imports from name_sites), `:34-140` (run_positive, run_planted, run_planted_data), `:140-200` (run_planted_corr), `:203-395` (near controls), `:410-653` (amb controls), `:653-704` (run_disabled_control), `:704-846` (run_literal_content_planted).
- notes: imports `name_sites` as the running module (sys.modules registration, :4-6): only valid under name_sites.main.

### naming_levers — `tools/naming_levers.py`
- purpose: measures what each naming evidence class frees; `--needs` every need of each held row (7.5 T4); `--census` each need key by what settles it (8.2 T13) (naming_levers.py:1-9).
- in/out: no flag: computes, prints, writes nothing (:2701-2703); `--write` docs/evidence/naming_levers.md (:34), `--start` docs/matching/provisional_start.md (:35); `--needs --write` docs/matching/needs.md, pins_no_lane.md (:1527-1528, :2625-2626), `--prediction` docs/evidence/gen7/needs_7.5/prediction.{md,json} (:2628-2631); `--census --write` docs/evidence/gen9/census_9.1_keys.md (:2038, :2606); `--needs-control`, `--census-control`; exit 1 on REFUSED or check fail (:2674-2700). Reads derived/name_sites/residue.jsonl, names.jsonl, pins.txt, config/pool_notes.toml (:1530, :2666-2667).
- callers: tools: literal_content.py:58 (Census builds through it); gate controls: none; docs: 32 hits in 11 files (tools.md:68,455-487; matching/needs.md:3; validation gen4-8).
- overlaps: pool_buckets (sums asserted against pool_buckets.md, tools.md:457-458), family_census (blocker test, :349-351), name_sites (consumer of its outputs).
- traps: C0557 both, half fixed (stale residue.jsonl read without a check; fix site :352); C0572 both, open (census writes a fixed path: :2038 hard-codes gen9/census_9.1_keys.md).
- docs/help: `--help` rc 0; stale: (1) help description cut mid-sentence "Run after `PY tools/candidates.py --write` and" (`splitlines()[0]`, :2636; docstring :1-2); (2) tools.md:484 says `--census --write` writes docs/evidence/gen8/census_8.2_keys.md, code :2038 writes docs/evidence/gen9/census_9.1_keys.md; (3) tools.md:463-465 says `--needs --write` writes prediction.md + .json, code writes them only with `--prediction` (:2628); (4) Index tools.md:68 omits `--prediction`; (5) the generated header at :1888 says the prediction comes from `--needs --write` (needs `--prediction`).
- lock: neither; not shipped.
- spans: `tools/naming_levers.py:1-50` (docstring, outputs), `:195-253` (build), `:299-372` (checks, sec_method; C0557 :352), `:1491-1530` (render, write, output paths), `:1579-1600` (load_notes), `:1636-1792` (row_needs, rank, needs_compute), `:1882-1909` (pred_render; :1888), `:1929-2038` (needs_controls), `:2038` (OUT_CENSUS), `:2161-2367` (census_key, census_compute), `:2480-2569` (census_controls), `:2569-2712` (needs_main, main).
- notes: 2712 lines, 153 KB, three tools in one file (levers, needs, census); census output path pinned to one phase.

### literal_content — `tools/literal_content.py`
- purpose: D161 literal-by-content naming route (8.3 T9) behind name_sites `--literal-content` and `--control literal-content-planted` (literal_content.py:1-28).
- in/out: not a CLI; name_sites imports it (name_sites.py:1977) or loads a copy from `--tool PATH` (name_sites_controls.py:705-726); proposals to `.run/<phase>/t9/literal_content_proposals.txt` (tools.md:446); `--apply` through name_sites.apply_write; prints `PROGRESS:` counts (:43-44).
- callers: tools: name_sites.py:1977, name_sites_controls.py:705,719; export_public.py:67-69 (closure exemption: private, not shipped); docs: 8 hits in 4 files (tools.md:440; gate_review.md:75-76; public_route.md:115; validation/gen8.md).
- overlaps: naming_levers census (keys come from it, :58), pin_rows replant (backstop, :301-324).
- traps: none of its own.
- docs/help: no --help: not a CLI, no `__main__` (:1-3); `PY tools/literal_content.py --help` ran, rc 0, no output; stale: absent from docs/ops/tools.md's Index (:9-141; only the name_sites section :440-453 names it).
- lock: neither; not shipped.
- spans: `tools/literal_content.py:1-38` (docstring: conditions A-D, refusals), `:47-86` (line_for, Census), `:86-170` (Refs), `:170-262` (Route, conds A-D marked `# D161 check:` :237-257), `:262-301` (judge: kind, mid, two-vas, other-va), `:301-343` (backstop, effect).
- notes: one-shot route (8.3 T10 applied it, tools.md:447-448); `# D161 check:` markers make the mutant control possible (C0384).

### units_seed — `tools/units_seed.py`
- purpose: seeds and checks config/retail/units.toml and symbols.txt; the unit-edge route (units_seed.py:1-14).
- in/out: one of `--write [--force]` (writes both files, then checks, :1596-1597), `--check` (needs config/check.retail_xbe.sha pin, :1598-1601), `--route --class C [--apply] [--unit N]` (dry unless --apply, edits units.toml per block, :1589-1592, :1513), `--controls` (in memory, :1593-1595); `--config P`; exit 2 via _refuse (:84).
- callers: tools: units_seed_controls.py:12; symbol_statuses.py:2 (moved from here); name_sites.py:55, candidates.py:776 (mentions); recut.py:21 (comment: units_seed edits units.toml); offpool_census.py:389 (text); gate controls: none; docs: 171 hits in 15 files (matching/offpool_census.md 117; tools.md:130-131,335,489-491; validation gen1,4-7).
- overlaps: pin_rows write_units_text (derives units_text.txt from units.toml); recut (re-cut consumes units.toml).
- traps: C0570 misbehaved, first part fixed 9.1 T11 (near-pin edge dropped retail-only procs).
- docs/help: `--help` rc 0; stale: (1) Index tools.md:130 lists `--write|--check` only, help and code have `--route` and `--controls` (:1578-1582); (2) docstring :8 points the T10 rules at "docs/ops/tools.md ## units_seed", but tools.md:491 moved them to docs/retired/tools_history.md; (3) help shows docstring line 1 only (:1577).
- lock: neither; ships (export/allowlist.txt:86).
- spans: `tools/units_seed.py:1-83` (docstring), `:105-147` (load), `:147-410` (build_units), `:462-530` (build_symbols), `:610-712` (check_text, do_check), `:712-769` (do_write), `:789-1429` (Route: decide, near-pin :820-830, :1043-1047), `:1433-1576` (_edit_block, do_route), `:1576-1605` (main).
- notes: `--write` would overwrite hand-edited config/retail/ (card line 44: seeded then edited); `--force` guards it.

### units_seed_controls — `tools/units_seed_controls.py`
- purpose: units_seed `--controls`: the unit-edge route's teeth controls, in memory on one Route (units_seed_controls.py:1-3).
- in/out: not a CLI; units_seed.py:1594-1595 calls do_controls(cfg); never writes a file (:3).
- callers: tools: units_seed.py:1594; docs: 2 hits (tools.md:131; validation/gen6.md:344).
- overlaps: none.
- traps: none.
- docs/help: no --help: not a CLI, no `__main__` (:170-184 ends the file); `--help` ran, rc 0, no output; stale: none found.
- lock: neither; ships (export/allowlist.txt:87).
- spans: `tools/units_seed_controls.py:15-170` (_ctl_* cases, O11, D125, near-pin, explained), `:170-184` (do_controls).
- notes: none.

### symbol_statuses — `tools/symbol_statuses.py`
- purpose: the `STATUSES` tuple of symbols.txt rows (symbol_statuses.py:1-4).
- in/out: library; no I/O.
- callers: tools: candidates.py:86, naming_levers.py:30, name_sites.py:998,1441, name_sites_controls.py:297, offpool_census.py:31, pool_buckets.py:526,595, pool_sizing.py:31,637, units_seed.py:42 (re-export); ghidra_scripts/ApplySymbols.java:31 (comment); docs: 2 hits (tools.md:127; validation/gen6.md:344).
- overlaps: units_seed re-exports it as units_seed.STATUSES (:2).
- traps: none.
- docs/help: no --help: 4-line module, no `__main__`; `--help` ran, rc 0, no output; stale: none found.
- lock: neither; ships (export/allowlist.txt:85).
- spans: `tools/symbol_statuses.py:1-4` (whole file).
- notes: split from units_seed so importers avoid loading it (6.3 T6); keep.

### proto_map — `tools/proto_map.py`
- purpose: prototype-to-XBE function map by masked-byte identity plus the four-class classification (identical, ambiguous, near-identical, absent) (proto_map.py:1-13).
- in/out: `[--target prototype-xbe|retail-xbe | --self-test] [--pair default|qa]` (:763-770); writes functions.jsonl, near_identical.jsonl, absent.jsonl, summary.json under _out_dir (:332, :599-608), docs/evidence/qa_absent.md (QA_DOC, :25, :400); exit 0/1/2 (:11-12).
- callers: tools: candidates.py:85, delink.py:509,773,1107, coff_info.py:145, dup_report.py:33, family_census.py:31, name_sites.py:146, name_sites_controls.py:17, naming_levers.py:29, pool_buckets.py:52, pool_sizing.py:17, units_seed.py:41, public_walk.py:652,682,694 (mentions; role unchecked), gen_creationfunc/gen_registerme/gen_stl (mentions), xdk_report.py:7; docs: 89 hits in 22 files (setup.md:72,147,149; matching/next_candidates.md:4; validation gen1-8).
- overlaps: pin_rows mask_proc/similarity (pin_rows.py:244, :327) duplicate proto_map's (proto_map.py:73, :212) unchecked whether identical.
- traps: none.
- docs/help: `--help` rc 0; stale: help prints docstring line 1 only and the three options carry no help text (:766-768); the CLI forms live in docstring :3-5; tools.md:108 Index agrees.
- lock: neither; ships (export/allowlist.txt:76).
- spans: `tools/proto_map.py:1-67` (docstring, THRESHOLD :57), `:73-134` (mask_proc, segments, find_matches), `:162-300` (tokens, similarity, lis_anchors, best_candidate, assign_gap), `:332-405` (_out_dir, qa_join, QA doc), `:405-652` (run), `:652-763` (self_test), `:763-774` (main).
- notes: base library for 15+ tools; 1.2-era map, still the source of identical/near lanes.

## Observations
- Help gap, systemic: pin_rows, name_sites, naming_levers, units_seed, proto_map print only docstring line 1 as `--help` (`split`/`splitlines()[0]`); their reference sits in the docstring. One fix: `description=__doc__` with RawDescriptionHelpFormatter, as name_scan.py:674 does.
- naming_levers docs drift: tools.md:463-465, :484 and Index :68 disagree with the code (:2038, :2628); census output path is pinned to gen9/9.1 (C0572).
- name_sites carries 6 of the area's open trap entries (C0507, C0567, C0568, C0569, C0570, C0572); the dry default run writes derived/name_sites/ (:2258-2271). Candidate fix list: staleness check on residue.jsonl (C0557/C0567), dry means no write (C0568), --near uses pin_rows' site rule (C0569).
- Merge candidates: proto_map and pin_rows both define mask_proc/similarity (unchecked equality); symbol_statuses stays (import-cost split).
- literal_content: missing from the tools.md Index; a finished one-shot route (8.3 T10) kept for its control; retire candidate only with name_sites `--literal-content` and its control.
- pin_size: no tool caller; keep (hand tool, read-only).
- units_seed: Index row and docstring :8 pointer stale; `--write` over hand-edited config is guarded only by `--force`.
- No Project Architect tool defect seen in this area (card.py slice and outline.py ran clean).
