# Archive review 9.3 (deep-thinker verdicts, 2026-12-19)

Developer ask 2026-12-19: review every archived store now and restore what is still useful in 9.3.
Two deep-thinker reports (pa-thinker [effort deep]), relayed by Claude. Verdicts are claims until a task checks
each at HEAD (§5). No compile was run; the gate stays the only proof (D123).
Path `genN/Cnnnn` = `cookbook/genN/Cnnnn.md`; "live Cnnnn" = bare id in `cookbook/INDEX.md`.
Excluded: gen6/C0054, gen7/C0189, gen7/C0290, gen7/C0422, gen7/C0427 (T14 restores them).

## A. Cookbook archive (364 entries; 359 reviewed)
Rule: the three retirement criteria (R1588 decision) plus "built in": a note on how one of our tools was built,
where the tool at HEAD does the job, counts as retired. Compiler, linker, file-format, git or Ghidra facts,
reusable methods and still-biting tool behaviour are restored.
Counts: RESTORE 116, RESTORE+FIX 32, MERGE 3, KEEP ARCHIVED 208.

Restore mechanics (no restore tool; cookbook_add.sh only mints the next free id):
- top-level `Cnnnn.md` is a stub pointing at this gen copy: restore over it, add the index line, drop the gen index line;
- top-level file absent: write it back under its old id;
- top-level is another live entry or a stub for another gen: add under a new id with cookbook_add.sh (usual for gen1-5);
- numbers restored from two gen folders: the gen7 copy keeps the id (C0018 C0021 C0057 C0077 C0110 C0113 gen1-3 vs
  gen7; C0175 C0182 C0196 C0198 C0287 C0291 gen4 vs gen7; C0315 C0371 C0382 C0383 gen5 vs gen7).

### RESTORE (116)
Compiler / matching loop: gen4/C0183 gen7/C0363 gen7/C0168 gen3/C0167 gen7/C0018 gen7/C0055 gen7/C0464
gen7/C0176 gen7/C0057 gen7/C0415 gen7/C0417 gen7/C0358 (check provenance_lint.py:245-250 first) gen7/C0027
gen7/C0196 gen7/C0198 gen7/C0110 gen8/C0527 gen8/C0519 gen3/C0113 gen1/C0041 gen1/C0025 gen1/C0012 gen1/C0024
gen5/C0393
Ctor / vtable / EH / static pins: gen7/C0431 gen7/C0171 gen7/C0113 gen7/C0106 gen7/C0105 gen8/C0505 gen7/C0291
gen7/C0060 gen7/C0248 gen7/C0138 gen7/C0021 gen5/C0371 gen5/C0427 gen5/C0429 gen8/C0507 gen8/C0567
Relink / linker: gen2/C0075 gen2/C0076 gen2/C0077 gen2/C0078 gen2/C0079 gen2/C0074 gen1/C0020 gen5/C0315
Re-cut / close / units: gen8/C0572 gen8/C0558 gen7/C0175 gen7/C0424 gen3/C0160 gen3/C0110 gen5/C0449 gen9/C0574
PDB / XBE / Ghidra / XBDM: gen1/C0043 gen1/C0044 (corrects live C0023) gen1/C0008 gen1/C0018 gen3/C0112 gen1/C0009
gen1/C0001 gen1/C0014 gen1/C0015 gen1/C0013 gen1/C0021 gen7/C0469 gen1/C0051 gen1/C0050 gen2/C0083 gen4/C0182
gen4/C0186
Controls / verification: gen4/C0297 gen4/C0196 gen4/C0185 gen4/C0286 gen4/C0287 gen4/C0200 gen4/C0175 gen4/C0291
gen4/C0290 gen4/C0295 gen4/C0178 gen7/C0440 gen7/C0423 gen7/C0289 gen7/C0077 gen7/C0056 gen7/C0472 gen7/C0471
gen7/C0470 gen7/C0163 gen7/C0252 gen7/C0383 gen7/C0467 gen7/C0466 gen7/C0465 gen3/C0166 gen3/C0165 gen3/C0161
gen5/C0364 gen5/C0382
Git / harness / process: gen1/C0047 gen2/C0061 gen8/C0499 gen9/C0578 gen7/C0311 gen7/C0444 gen7/C0172 gen7/C0111
gen7/C0425 gen7/C0462 gen7/C0458 gen7/C0315 gen5/C0383

### RESTORE+FIX (32)
- gen1/C0040: replace count "163" with "units without `text_start`"
- gen2/C0058: drop `--rel32` (absent); fix is tools/delink.py:709 `_add_rel32`
- gen2/C0057: readers are tools/byte_compare.py:280,285, not delink.py
- gen3/C0134: new id; add a lift note to live C0126, C0128, C0133 if they still advise the .rdata screen
- gen4/C0255: mark wall lifted (relink sorts .xdata$x by VA, relink.py:1269)
- gen4/C0198: refs same() relink.py:1185, overlap refusal :1238; drop the .run patch path
- gen5/C0434: drop scratch path .run/5.5/t27/census.py
- gen5/C0422: drop the mixed-EOL part if the pin file is LF-only since 8.1 T11; keep D136 anchors
- gen5/C0306: both-define refusal now relink.py:1463
- gen5/C0305: `_our_vas` relink.py:1782, label-unref control :2102
- gen5/C0302: wall 2 lifted (relink.py:1267-1269); wall 1 still refuses at :1463
- gen8/C0570: derived restore automatic since 9.2.1 (tools/recut.py)
- gen7/C0397: pin_rows.py anchors() :741, bracket() :757
- gen7/C0301: drop scratch driver path; API build.py:86 obj_rels
- gen7/C0272: NAME window at provenance_lint.py:1507
- gen7/C0179: match_finish is tools/match_finish_batch.py; refresh line refs
- gen7/C0118: drop the ApplySymbols "inside N" refusal wording (absent at HEAD)
- gen7/C0086: drop MSYS prefix advice for match_one (match_one.py:581,617)
- gen7/C0371, gen7/C0368, gen7/C0367: say slots.py / singles.py / folds.py were scratch, never in tools/
- gen7/C0295: drop the offcut-label part (fixed delink.py:629)
- gen7/C0287: refs same() relink.py:1185, overlap refusal :1238
- gen7/C0182: tools/next_candidates.md -> docs/matching/next_candidates.md
- gen7/C0447: `_hook_tree` at gate_controls.py:1475
- gen7/C0446: drop tools/casecheck.py (absent); keep the manual check and two-step rename
- gen7/C0405: evidence guard at pin_rows.py:1324
- gen7/C0299: sy_func refs pin_rows.py:527,535,660
- gen7/C0432: gate.CONTROLS at gate_controls.py:5082; control_only.py is in tests/
- gen7/C0312: controls live in tools/units_seed_controls.py
- gen7/C0385: gate.py:354 -> :358
- gen7/C0382: matched_set.py:604-608 -> about :606; gate.py:861 unchecked

### MERGE (3)
- gen7/C0411 -> live C0486: match_one refuses a guarded draft with rc 2
- gen7/C0307 -> restored gen7/C0272: fold the stacked-annotation case
- gen4/C0254 -> live C0215, C0217: their walls were lifted (relink.py:1185, :697)

### KEEP ARCHIVED (208)
- Superseded by live merges of 8.1 T3 (93): C0479-C0489, C0249, C0501 cite their sources (cookbook/INDEX.md:273-283).
  C0484 dropped gen7/C0360's comment-length tip; gen7/C0051 (in C0481), C0249 and C0501 merges not compared.
- Superseded by a named entry (22); tool trap fixed at HEAD (29); built into a tool (55); one-off (4); false now (5):
  gen7/C0148, gen7/C0097, gen7/C0438, gen7/C0389, gen7/C0476. Full per-id lists: the thinker's report (journal 2026-12-19).

### Side findings
- docs/matching/CONVENTIONS.md cites cookbook/gen2/C0035 (superseded by C0058): re-point once gen2/C0058 is restored.
- Live merged entries name retired tools: `unit_header --write` (live C0481), `match_finish` (now match_finish_batch.py).

## B. Research, rules, parked items, retired docs
Coverage: 454 archived research reports (49 phases; every index row classed, ~160 bodies opened); 54 demoted rules
(all rows, 14 texts); 169 discussion rows (deferred, now and dropped all read); docs/retired (9); memory gen3.2.md.

### BANK (3 new entries)
- B1 "Peer compiler rules for cl 13.x: the 269-item record, probed and untested". Tags peer,codegen,regalloc,
  stack-frame,x87,wall,probe. Source docs/evidence/gen9/peer_knowledge_9.2.2.md (+ .spec folder); R9.2.1-017,
  R9.2.2-003, R9.2.2-005. Body: 3 reproduced (C0581-C0583); 5 not (H-C18 H-L25 H-L29 H-L31 MG47); untested shortlist
  H-C1 H-C15 H-C16 H-L22 H-L24 MG30 MG34 MG44 MG109; caveat halo2 LTCG, JSRF VC 7.0. Only C0581-C0583 point to the record today.
- B2 "Outside tools checked for cl 13.10 and found unusable: permuter, decomp.me, reccmp, decompdecomp".
  Tags tools,dead-end,permuter,decomp.me,reccmp. Sources phase-1.1 R0-012; phase-5.1 R0-006, R5.1-018, R5.1-024;
  R5.4-004; R6.5-007, R6.5-008; R7.4-011, R7.4-012; R9.2.2-004, R9.2.2-006.
- B3 "Compiler identity: evidence, and what not to re-test (not LTCG, not SP1, not Toolkit 1.0)". Tags toolchain,
  cl-13.10.3077,ltcg,rich-header. Sources R1.2-004..006, R1.4-002, R1.4-004, R1.5-003, docs/retired/tools_history.md:247-254.
  Fold into gen1/C0025 instead, since A restores it.

### FOLD (6)
- C0222: counter-example, PlaySound still called GetScript out of line with a visible body (phase-7.1 R0-007).
- C0540: yield per attempt on near-identical rows 31.2%, 12.5%, 5.9%, none at 4-9 (R6.5-001; docs/ops/validation.md:2972).
- C0429: example probe specs docs/evidence/gen8/wall_specs_8.4/*.spec, docs/evidence/gen9/peer_knowledge_9.2.2/*.spec.
- C0191 or C0125 (grep "enum" first): a method returning an unnamed enumerator matched 20/20 where `return 1` did not (R4.3-003).
- C0032: gate prints an inline-copy report per COMDAT copy (matched_set.py:538, gate.py:825-826). Low priority.
- docs/PRE_PA3_INDEX.md lists 1 of 9 docs/retired files; list the other 8.

### REVIVE RULE: none (each demoted rule is restated live or ended on purpose; rules/D89.md:12 notes nothing
enforces "a probe is never a verdict").

### REOPEN candidates (developer's call; not in the restore task)
- Peer-rule probe round (continues I174): 261 of 269 items unprobed, mostly codegen-wall behaviour.
- I138 relink rule for out-of-line copies of folded COMDATs: never done; walled 28 rows at 6.6, 15 at 7.3; count today first; changes a gate tool.
- Pin 0x000D9104 (SoundStreamer::Play), disabled 5.5 under D115; Stop and Set blocked on it (config/pool_notes.toml:475,477).
- Feed B2's permuter reports to the 9.3 T3 expert.

### Not verified
gen1 (19) and most gen4 entries had no HEAD checks; fix-at-HEAD from entry text or one grep for gen1/C0054,
gen1/C0011, gen2/C0060, gen3/C0102, gen4/C0195, gen5/C0304, gen5/C0316, gen5/C0404, gen7/C0463, gen7/C0169,
gen7/C0100, gen7/C0265, gen7/C0455 (a still-biting trap flips to RESTORE). Unopened research: R2.4-003, R2.4-004,
gen2 R0-004, R5.5-012, R5.5-013, R7.2-003, R8.5-006, R8.5-007. About 20 gate false-green claims in four review
reports not checked. Parked items of unknown state: I53, I146, I109, I79, I83, I85; now rows I4, I27, I28, I152.

## C. T15 restore table
Slice gen1+gen2+gen3 (9.3 T15.c1). HEAD check per entry against the tree at 2026-12-19. Origin form in the live index:
`restored 9.3 T15 from cookbook/gen<G>, was C<old>` (a `gen<G>/C<old>` path would read as a dangling cite once the
copy is gone; c1's first form `from gen<G> C<old>` normalised to this at T15.c2).
Archived copy kept in place for gen1/C0044, gen1/C0047, gen3/C0112: verifier-locked files cite them by path
(tools/pdb_types.py:4; tools/audit_public.py:938,1128,1221; tools/provenance_lint.py:94,828), not editable here.
Same for gen1/C0050: cited at tools/xbdm_probe.py:10, a release-list file (changes only under a `review: yes` task).

| archived id | verdict in review | outcome | live id | fix applied or reason kept |
|---|---|---|---|---|
| gen1/C0001 | RESTORE | restored | C0595 | none needed |
| gen1/C0008 | RESTORE | restored | C0596 | none needed |
| gen1/C0009 | RESTORE | restored | C0597 | none needed |
| gen1/C0012 | RESTORE | restored | C0598 | none needed |
| gen1/C0013 | RESTORE | restored | C0599 | none needed |
| gen1/C0014 | RESTORE | restored | C0600 | none needed |
| gen1/C0015 | RESTORE | restored | C0601 | none needed |
| gen1/C0018 | RESTORE | restored | C0602 | cross-ref C0012 -> C0598 |
| gen1/C0020 | RESTORE | restored | C0603 | cross-refs C0018 -> C0602, C0011 -> gen1/C0011 + tools/proto_map.py lis_anchors |
| gen1/C0021 | RESTORE | restored | C0604 | none needed |
| gen1/C0024 | RESTORE | restored | C0605 | none needed |
| gen1/C0025 | RESTORE | restored | C0606 | B3 folded (what not to re-test, report ids); C0007 -> gen1/C0007 |
| gen1/C0040 | RESTORE+FIX | restored | C0607 | "163" -> units without `text_start`; path config/retail/units.toml |
| gen1/C0041 | RESTORE | restored | C0608 | none needed |
| gen1/C0043 | RESTORE | restored | C0609 | C0039 -> gen1/C0039 |
| gen1/C0044 | RESTORE | restored (archive copy kept) | C0610 | `.run/1.6/T6/tpi.py` -> scratch, not kept |
| gen1/C0047 | RESTORE | restored (archive copy kept) | C0611 | none needed |
| gen1/C0050 | RESTORE | restored (archive copy kept) | C0612 | none needed |
| gen1/C0051 | RESTORE | restored | C0613 | C0050 -> C0612 |
| gen2/C0057 | RESTORE+FIX | restored | C0614 | readers at tools/byte_compare.py:280,285; delink.py imports them (delink.py:112) |
| gen2/C0058 | RESTORE+FIX | restored | C0615 | `--rel32` gone; `_add_rel32` tools/delink.py:709, runs in --fresh (:880); C0035 -> gen2/C0035 |
| gen2/C0061 | RESTORE | restored | C0616 | none needed |
| gen2/C0074 | RESTORE | restored | C0617 | C0009 -> C0597 |
| gen2/C0075 | RESTORE | restored | C0618 | C0074 -> C0617 |
| gen2/C0076 | RESTORE | restored | C0619 | C0021 -> C0604 |
| gen2/C0077 | RESTORE | restored | C0620 | C0076 -> C0619 |
| gen2/C0078 | RESTORE | restored | C0621 | none needed |
| gen2/C0079 | RESTORE | restored | C0622 | C0077 -> C0620 |
| gen2/C0083 | RESTORE | restored | C0623 | none needed |
| gen3/C0110 | RESTORE | restored | C0624 | `.run/<phase>/<T>/sN` -> scratch; setup.md step ref -> steps 3-4 |
| gen3/C0112 | RESTORE | restored (archive copy kept) | C0625 | none needed |
| gen3/C0113 | RESTORE | restored | C0626 | obj cache now per-run scratch (tools/provenance_lint.py:84-88) |
| gen3/C0134 | RESTORE+FIX | restored | C0627 | lift notes added to C0126, C0128, C0133 |
| gen3/C0160 | RESTORE | restored | C0628 | cut path -> derived/delink/retail-<sha8>/; C0053 -> gen1/C0053 |
| gen3/C0161 | RESTORE | restored | C0629 | none needed |
| gen3/C0165 | RESTORE | restored | C0630 | none needed |
| gen3/C0166 | RESTORE | restored | C0631 | C0165 -> C0630 |
| gen3/C0167 | RESTORE | restored | C0632 | readability_census --label/dirty-src wording per tools/readability_census.py:13-17 |
| gen1/C0054 | not verified | kept | - | fix at HEAD: tools/ghidra_scripts/ApplySymbols.java:35,96; tools/delink.py:570,805 |
| gen1/C0011 | not verified | kept | - | implemented at HEAD: tools/proto_map.py:58 (decoy), :226 (LIS), :275 (one-to-one greedy) |
| gen2/C0060 | not verified | kept | - | fix at HEAD: tools/candidates.py:543,708 (c0035 reads the cut objects) |
| gen3/C0102 | not verified | kept | - | fix at HEAD: tools/name_sites.py:402 (constant residue); tools/pool_buckets.py:215 (empty unres -> reloc-provisional) |

Slice gen4+gen5 (9.3 T15.c2), same check and origin form. Line numbers the review gave for tools/relink.py had moved
by about +9 at HEAD; the rows give HEAD's. Archived copy kept in place (verifier-locked files cite it by path):
gen4/C0178 (tools/gate.py:1081, tools/timing.py:282), gen4/C0198 (tools/gate_controls.py:1158), gen4/C0255
(gate_controls.py:1182,1187; relink.py:1214,1274,2068,2088), gen4/C0286 (tools/pin_rows.py:200), gen5/C0302
(gate_controls.py:1197; relink.py:1275,2111), gen5/C0305 (gate_controls.py:1207; relink.py:89,1808,2136), gen5/C0393
(tools/provenance_lint.py:1704). Gen-folder copies still naming a removed path (not scanned; re-point when restored):
cookbook/gen7/C0058.md:6 (gen5 C0422 -> C0660), cookbook/gen7/C0447.md:6 (gen5 C0382 -> C0657).

| archived id | verdict in review | outcome | live id | fix applied or reason kept |
|---|---|---|---|---|
| gen4/C0175 | RESTORE | restored | C0634 | C0164 -> gen4/C0164; refs tools/audit_public.py:865-867, :1453 |
| gen4/C0178 | RESTORE | restored (archive copy kept) | C0635 | refs match_one.py:519 (`_append_row`), :79; timing.py:280; gate.py:324 |
| gen4/C0182 | RESTORE | restored | C0636 | refs proto_map.py:73, family_census.py:266-268 |
| gen4/C0183 | RESTORE | restored | C0637 | ref match_one.py:596 (`--listing`) |
| gen4/C0185 | RESTORE | restored | C0638 | C0053, C0054 -> gen1/C0053, gen1/C0054; validation.md -> docs/ops/validation/gen4.md:697 |
| gen4/C0186 | RESTORE | restored | C0639 | `run_near_callee_planted` moved to tools/name_sites_controls.py:344 |
| gen4/C0196 | RESTORE | restored | C0640 | `--provisional`, prov controls retired 6.3 T5 (name_sites.py:46-48); provisional_residue.md gone; method kept |
| gen4/C0198 | RESTORE+FIX | restored (archive copy kept) | C0641 | `same()` relink.py:1194, overlap :1247 (review :1185, :1238); fold control :1224, :1970; patch path -> scratch |
| gen4/C0200 | RESTORE | restored | C0642 | `_c_relink_fold` now gate_controls.py:1158 (was gate.py); relink.py:1970; .run obj path -> scratch |
| gen4/C0255 | RESTORE+FIX | restored (archive copy kept) | C0643 | both limits lifted 5.1 T4: relink.py:1214, :1274-1278; C0240 -> gen7/C0240; src/Apps/Vince/core/HUDUI.cpp:830, SignTrolley.cpp:12 |
| gen4/C0286 | RESTORE | restored (archive copy kept) | C0644 | ACCEPTED_REASONS name_sites.py:831; pointer is path + mark since 5.5 T5 |
| gen4/C0287 | RESTORE | restored | C0645 | refs naming_levers.py:40, :346, :2619; match_one.py:355; .run path -> scratch |
| gen4/C0290 | RESTORE | restored | C0646 | none needed (bare C0168 kept: gen7/C0168 restores at that id) |
| gen4/C0291 | RESTORE | restored | C0647 | `whole_read_chars` source .claude/pa.json named |
| gen4/C0295 | RESTORE | restored | C0648 | refs provenance_lint.py:1040, :1046, :49 |
| gen4/C0297 | RESTORE | restored | C0649 | harness .run path -> scratch; `want` public_walk.py:263 |
| gen5/C0302 | RESTORE+FIX | restored (archive copy kept) | C0650 | wall 2 lifted 5.1 T13 (relink.py:1275-1278, control :2111); wall 1 refusal relink.py:1472 (review :1463), cause removed at source (C0652); C0255 -> C0643, C0300 -> gen5/C0300; .run script -> scratch |
| gen5/C0305 | RESTORE+FIX | restored (archive copy kept) | C0651 | `_our_vas` relink.py:1794 (review :1782); label-unref control :2136 (review :2102); fold-alias `$L` wall lifted 5.1 T14 (relink.py:1808) |
| gen5/C0306 | RESTORE+FIX | restored | C0652 | both-define refusal relink.py:1472 (review :1463); `our_und` :1466; C0302 -> C0650 |
| gen5/C0315 | RESTORE | restored | C0653 | ref recut_cmp.py:3,7 (`--adds`) |
| gen5/C0364 | RESTORE | restored | C0655 | C0310 -> gen5/C0310; `lane_sizing` function gone, section docs/matching/pool_buckets.md:884 |
| gen5/C0371 | RESTORE | restored | C0656 | refs name_sites.py:105, candidates.py:323, pool_buckets.py:632 |
| gen5/C0382 | RESTORE | restored | C0657 | gate.py:520-522 -> gate.py:691-692 |
| gen5/C0383 | RESTORE | restored | C0658 | refs public_walk.py:30, :46-47, :594; top-level stub C0383 drops its gen5 path |
| gen5/C0393 | RESTORE | restored (archive copy kept) | C0659 | ref build.py:171 |
| gen5/C0422 | RESTORE+FIX | restored | C0660 | mixed-EOL part dropped: symbols_pin.txt LF-only (`git ls-files --eol` i/lf w/lf, 0 CR); D136 kept (pin_rows.py:741); `--recheck bracket` retired 6.3 T5 |
| gen5/C0427 | RESTORE | restored | C0661 | matched_set.py `remove` exists for `[[emitter]]` only (:5-7); .run census -> scratch; check-cut cap name_sites.py:1014 |
| gen5/C0429 | RESTORE | restored | C0662 | refs gate_controls.py:3988, :4017 |
| gen5/C0434 | RESTORE+FIX | restored | C0663 | .run/5.5/t27/census.py -> scratch; gen_creationfunc.py `--out` |
| gen5/C0449 | RESTORE | restored | C0664 | C0053 -> gen1/C0053; refs xdk_report.py:302, :307 |
| gen4/C0254 | MERGE | merged (copy stays archived) | C0215, C0217 | lift notes added: `same()` relink.py:1194, :1200-1201, overlap :1247; `_weak_tag` :698, kept walk :962, `refd` :969-970 (review :1185, :697) |
| gen4/C0195 | not verified | kept | - | fix at HEAD: tools/name_sites.py:32-36 (`--min-rows` runs write scratch; `--check-cut` refuses a stale derived/name_sites) |
| gen5/C0304 | not verified | kept | - | fix at HEAD: tools/relink.py:41, :913-923 (units by full name, stem only when unique); control unit-key :1875-1877 |
| gen5/C0316 | not verified | restored (trap still bites) | C0654 | `--promote-data` comment always `# 3.3 T8`, no `--task` (name_sites.py:65, :2222); `??_7` trap fixed :54; POINTER line shift fixed :829-830 |
| gen5/C0404 | not verified | kept | - | built in at HEAD: env refused name_sites.py:41, :2228; `--pins` :168; push opcode check :1838; push-start control re-opens settled pairs name_sites_controls.py:698 |

Slice gen7 below C0300 (9.3 T15.c3), same check. Each keeps its old id over its stub (`git mv` of the gen7 copy);
origin form `restored 9.3 T15 from cookbook/gen7; <old origin>`. No archived copy pinned: no tools/, src/ or
release-list file cites any of these ids. Cites re-pointed to the bare id in cookbook/ (12 entries) and
docs/ops/validation*.md; gen4.md:1272's range now reads `C0265-C0275`. Review line numbers for relink.py were stale
again (same() :1194, overlap :1247 at HEAD).

| archived id | verdict in review | outcome | live id | fix applied or reason kept |
|---|---|---|---|---|
| gen7/C0018 | RESTORE | restored | C0018 | refusal now names the working forms (probe_form.py:14-17); `apply()` :155-168; .run drivers -> scratch |
| gen7/C0021 | RESTORE | restored | C0021 | replant re-reads hand_path (pin_rows.py:544-550); derived-rewrite part fixed 9.2.1 (name_sites.py:34-36); ambiguous path -> .run/<phase>/name_sites/ |
| gen7/C0027 | RESTORE | restored | C0027 | none needed |
| gen7/C0055 | RESTORE | restored | C0055 | log path -> phase-ends/phase-1.8/logs/T6.c1.md |
| gen7/C0056 | RESTORE | restored | C0056 | progress.py rewrites docs/progress.md only when the body differs (progress.py:24-25); log path phase-1.8 |
| gen7/C0057 | RESTORE | restored | C0057 | func_ident provenance_lint.py:318-328, FAIL text :1507-1510; precheck.py:10-17; `--task T15.c3` trap gone (match_one.py:3) |
| gen7/C0060 | RESTORE | restored | C0060 | recut refusal recut.py:20, :289; pre/ is recut's run folder (scratch) |
| gen7/C0077 | RESTORE | restored | C0077 | refs gate.py:574, :609; gate_controls.py:44, :528, :552 |
| gen7/C0086 | RESTORE+FIX | restored | C0086 | MSYS bullet replaced: match_one refuses a rewritten `--control` rc 2, no row (match_one.py:580-581, :616-619); matched_set.py:635-658 |
| gen7/C0105 | RESTORE | restored | C0105 | none needed (byte_compare.py:55, relink.py:1584-1591 hold) |
| gen7/C0106 | RESTORE | restored | C0106 | recut.py:289; recut restores itself only after its own failed run (:34-37) |
| gen7/C0110 | RESTORE | restored | C0110 | none needed |
| gen7/C0111 | RESTORE | restored | C0111 | ref run.sh:77-86 |
| gen7/C0113 | RESTORE | restored | C0113 | none needed |
| gen7/C0118 | RESTORE+FIX | restored | C0118 | "inside" refusal wording dropped: a summary count (ApplySymbols.java:198, :314), split rule :25-27 |
| gen7/C0138 | RESTORE | restored | C0138 | delink/relink now run inside recut.py (timings :32-33) |
| gen7/C0163 | RESTORE | restored | C0163 | example -> readability_census.py:51; lint default per phase (provenance_lint.py:138) |
| gen7/C0168 | RESTORE | restored | C0168 | CAST regex provenance_lint.py:177 now matches `struct x *`; `const unsigned int*` still skipped |
| gen7/C0171 | RESTORE | restored | C0171 | gen7/C0021 -> C0021 |
| gen7/C0172 | RESTORE | restored | C0172 | none needed |
| gen7/C0175 | RESTORE | restored | C0175 | refs recut.py:11, :20, :289; pre/ scratch |
| gen7/C0176 | RESTORE | restored | C0176 | control anchors by exact label text gate_controls.py:2655-2658, lines by `_line_of` :2662 |
| gen7/C0179 | RESTORE+FIX | restored | C0179 | match_finish -> match_finish_batch.py (tag too); matched_set.py:590, :635-658; relink.py:950; last.json trap fixed (gate.py:177-178); source -> docs/ops/validation/gen4.md:613 |
| gen7/C0182 | RESTORE+FIX | restored | C0182 | next_candidates.md -> docs/matching/; tail_account -> docs/evidence/; flag_census.py:14-15 |
| gen7/C0196 | RESTORE | restored | C0196 | precheck runs pin_rows since 7.5 T3.c1 (precheck.py:24-27); FanBoat.cpp:341-354, LevelLoader.cpp:652-655 |
| gen7/C0198 | RESTORE | restored | C0198 | refs relink.py:915, :1182-1192; match_one.py:95; pin_rows.py:1738, :1009-1013, TAGS :184-185 |
| gen7/C0248 | RESTORE | restored | C0248 | `--provisional` retired 6.3 T5 (name_sites.py:47) dropped; compiler_pin.md:318-320 |
| gen7/C0252 | RESTORE | restored | C0252 | hot spots fixed at HEAD (relink.py:1615), method kept |
| gen7/C0272 | RESTORE+FIX | restored | C0272 | NAME window provenance_lint.py:318-328, :1507-1510 (review :1507); SignTrolley.cpp:1675; gen7/C0307 merged |
| gen7/C0287 | RESTORE+FIX | restored | C0287 | refs same() relink.py:1194, overlap :1247 |
| gen7/C0289 | RESTORE | restored | C0289 | audit_public.py:850; .run log -> scratch; log -> phase-ends/phase-4.5/logs/T5.c1.md |
| gen7/C0291 | RESTORE | restored | C0291 | none needed (gen7/C0312 stays archived, c4's slice) |
| gen7/C0295 | RESTORE+FIX | restored | C0295 | offcut mechanism part dropped (built in, delink.py:629, :879); recut_cmp defsyms consequence kept |
| gen7/C0299 | RESTORE+FIX | restored | C0299 | sy_func pin_rows.py:527, :535, :660; .run script -> scratch |
| gen7/C0307 | MERGE | merged (copy stays archived) | C0272 | stacked-annotation case folded; func_ident ref :233-243 -> :318-328 |
| gen7/C0169 | not verified | kept | - | fix at HEAD: reworded `!FAKE` and NAME-in-namespace pass, controls prov-fake-reword, prov-name-ns (gate_controls.py:5172; gate.py:106-109); rest is in C0057, C0272 |
| gen7/C0100 | not verified | kept | - | fix at HEAD: rows sized in place count as sized (recut_cmp.py:622-624, 7.1 T20); live C0134 covers the rest |
| gen7/C0265 | not verified | restored (trap still bites) | C0265 | lint scope still matched-set files only (provenance_lint.py:11); matched_set.py:3 |

Slice gen7 C0300 and above (9.3 T15.c4), same check and origin form; each restored id keeps its old id over its stub.
No archived copy pinned: no tools/, src/ or release-list file cites any of these ids. Cites re-pointed to the bare id in
cookbook/ (C0107, C0291, C0441, C0448, C0468, C0482, C0497, C0501) and docs/ops/validation/gen5-gen7.md; gen5.md:847's
range now reads `C0432-C0436` (C0433-C0436 are live). Kept-archived ids stay cited by path where they were
(cookbook/C0369.md:4,12 gen7/C0358; validation gen5.md:631 gen7/C0397). Line numbers the review gave were stale again
(gate_controls `_hook_tree` :1514 not :1475; gate.CONTROLS :5127 not :5082; gate.py bytes call :867 not :861).

| archived id | verdict in review | outcome | live id | fix applied or reason kept |
|---|---|---|---|---|
| gen7/C0301 | RESTORE+FIX | restored | C0301 | scratch driver path dropped; obj_rels build.py:86, refusal :154; users relink.py:917, :1863, pin_rows.py:1742; control gate_controls.py:5199 |
| gen7/C0311 | RESTORE | restored | C0311 | hook reads via `git ls-tree` (githooks/commit-msg:52-54, was cat-file -e); control public_walk.py:1310-1312 |
| gen7/C0312 | RESTORE+FIX | restored | C0312 | controls in tools/units_seed_controls.py (CONTROLS :244), run by `units_seed.py --controls` (:22) |
| gen7/C0315 | RESTORE | restored | C0315 | precheck `layers i/7` (was 6; pin_rows layer 7.5 T3.c1; precheck.py:184-187) |
| gen7/C0358 | RESTORE (check first) | kept | - | lifted at HEAD: CALL_NAME keeps outer classes (provenance_lint.py:174-176), declarator cut :245-250, control prov-nested-op (gate_controls.py:5202); live C0369 records the lift |
| gen7/C0363 | RESTORE | restored | C0363 | `/D` refusal build.py:14; C0045 -> cookbook/gen7/C0045 |
| gen7/C0367 | RESTORE+FIX | restored | C0367 | folds.py named a scratch driver, never in tools/ |
| gen7/C0368 | RESTORE+FIX | restored | C0368 | singles.py named a scratch driver, never in tools/ |
| gen7/C0371 | RESTORE+FIX | restored | C0371 | slots.py named a scratch driver, never in tools/; C0364 is the D140 entry (kept bare) |
| gen7/C0382 | RESTORE+FIX | restored | C0382 | gate.py:861 -> :867-868 (passes list `f["size"]`, checked); matched_set.check :590, message :618-619; byte_compare.py:121; control gate_controls.py:3071-3083 |
| gen7/C0383 | RESTORE | restored | C0383 | C0461 -> cookbook/gen7/C0461; pool audit_public.py:23, :481-495; old id kept (stub named gen7 only; gen5 twin live as C0658) |
| gen7/C0385 | RESTORE+FIX | restored | C0385 | gate.py:354 -> :358; control text gate_controls.py:278-286 (was :249-255); audit_public.py:476-477 |
| gen7/C0397 | RESTORE+FIX | kept | - | fix at HEAD: anchors() keeps only in-unit anchors (D136, pin_rows.py:741-755, 5.5 T4.c2); precheck runs pin_rows since 7.5 T3.c1 (precheck.py:22-24); live C0660 carries D136 |
| gen7/C0405 | RESTORE+FIX | restored | C0405 | evidence guard pin_rows.py:1324 (was :736); ACCEPTED_REASONS pointer shift and promote-data `??_7` trap fixed 5.5 T5 (name_sites.py:826-831, :54), marked fixed; title narrowed; `--task` form :2298 |
| gen7/C0415 | RESTORE | restored | C0415 | refusal text match_one.py:467 |
| gen7/C0417 | RESTORE | restored | C0417 | workdir race now refused `workdir busy` rc 2, not counted (match_one.py:549-559, :578-579); gen_registerme traps hold (:115, :138) |
| gen7/C0423 | RESTORE | restored | C0423 | none needed (recut_proof.py:54, :202, :574-579 hold) |
| gen7/C0424 | RESTORE | restored | C0424 | gen2/C0057 -> C0614; delink.py:22 |
| gen7/C0425 | RESTORE | restored | C0425 | none needed |
| gen7/C0431 | RESTORE | restored | C0431 | none needed (pin_rows.py:703, :1098, :1214 hold) |
| gen7/C0432 | RESTORE+FIX | restored | C0432 | tests/control_only.py works since 5.5 T12.c4 (reads gate_controls.CONTROLS, :5127); `_bind` :44, `_one` :5343; title changed |
| gen7/C0440 | RESTORE | restored | C0440 | .run runner -> scratch, not kept; pin_rows.py:114 `__file__`; validation.md -> its head says where results go |
| gen7/C0444 | RESTORE | restored | C0444 | ref public_walk.py:276-279 |
| gen7/C0446 | RESTORE+FIX | restored | C0446 | no tools/casecheck.py: script kept as a manual scratch check; rglob provenance_lint.py:1084 (was :933); two-step rename kept |
| gen7/C0447 | RESTORE+FIX | restored | C0447 | both causes fixed 5.5 T32 (HOOK_VALUES gate_controls.py:1504, :1541; commit-msg leg skip :1509-1511, :1582-1585), marked fixed; fix pattern kept; gen5 C0382 -> C0657; allowlist :14 |
| gen7/C0458 | RESTORE | restored | C0458 | none needed (docs/ops/INDEX.md:75; peer_canary `--cases --root`) |
| gen7/C0462 | RESTORE | restored | C0462 | none needed |
| gen7/C0464 | RESTORE | restored | C0464 | none needed |
| gen7/C0465 | RESTORE | restored | C0465 | none needed |
| gen7/C0466 | RESTORE | restored | C0466 | none needed (match_one `--ledger` :593) |
| gen7/C0467 | RESTORE | restored | C0467 | none needed |
| gen7/C0469 | RESTORE | restored | C0469 | none needed (delink.py:11-30 uses -process -noanalysis) |
| gen7/C0470 | RESTORE | restored | C0470 | none needed |
| gen7/C0471 | RESTORE | restored | C0471 | none needed |
| gen7/C0472 | RESTORE | restored | C0472 | none needed (gate_controls.py:4663 `_lane_site`) |
| gen7/C0411 | MERGE | merged (copy stays archived) | C0486 | guarded-draft rc 2 bullet added to C0486's gen7/C0411 section (match_one.py:309-312, :578-580); rest was merged at 8.1 T3 |
| gen7/C0463 | not verified | kept | - | fix at HEAD: overload procs with fewer named locals dropped (provenance_lint.py:1270-1271, :1284, 6.2 T7.c4) |
| gen7/C0455 | not verified | kept | - | fix at HEAD: marker `created` FILETIME and `_pid_info` (tools/timing.py:151-222), controls :916-978; the splice-HEAD DNF method is close to C0470, C0440 |

Slice gen8+gen9 (9.3 T15.c5), same check and origin form (`restored 9.3 T15 from cookbook/gen<G>; <old origin>`),
old ids over their stubs. Archived copy kept in place, gen index line kept, live text written beside it, where a tool
comment cites the gen path (tool sources are not edited in this task): gen8/C0499 (tools/eol_fix.py:26, :34, :155, :235,
:262), gen8/C0519 (tools/match_one.py:262), gen8/C0567 (tools/name_sites.py:1016, :2342; tools/pool_buckets.py:33, :689),
gen8/C0570 (tools/recut.py:238; tools/name_sites.py:1373; tools/units_seed.py:1652). None of these is LISTED or on
the release list; a task that may edit those tools can re-point them and drop the copies. The three kept ids are cited
by tools too (name_sites.py:1987; match_one.py:469; name_sites.py:1016, naming_levers.py:2594, :2644). Cites
re-pointed: cookbook/C0538.md:7 (C0527), docs/ops/tools.md:29 (C0499). Review line numbers stale again: V5.4-P7 is
docs/ops/validation/gen5.md:701 (review validation.md:2972).
T15.c6: comment and docstring cites re-pointed to the bare id (eol_fix.py:155, :235; match_one.py:262; name_sites.py:1016,
:1373, :2342; pool_buckets.py:33, :689; units_seed.py:1652); gen8/C0519 and gen8/C0567 copies and gen index lines
removed. Still pinned by a printed string: gen8/C0499 (eol_fix.py:26, :34 in HELP, the --help epilog; :262 a printed
control label), gen8/C0570 (recut.py:238, the RESTORE FAILED message).

| archived id | verdict in review | outcome | live id | fix applied or reason kept |
|---|---|---|---|---|
| gen8/C0499 | RESTORE | restored (archive copy kept) | C0499 | eol_fix `--apply` renormalizes its own paths (eol_fix.py:155, control :262); git fact kept for any other rewrite |
| gen8/C0505 | RESTORE | restored | C0505 | stale pin_rows.py:1095 sentence -> (iv) built in 8.2 T6: every slot citation pin_rows.py:1204-1228, regexes :131-138, waiver key :139; fold-slot and uncomputable method kept |
| gen8/C0507 | RESTORE | kept | - | fix at HEAD: `--ambiguous` dry run names its out file and says an absent VA needs a ruling (name_sites.py:1987-1989, doc :110); the entry held only that trap |
| gen8/C0519 | RESTORE | restored | C0519 | refs match_one.py:19, :26, :576; failed build prints cl output (match_one.py:262) |
| gen8/C0527 | RESTORE | restored | C0527 | open string-temp item lifted 8.4 T7 (C0538); guarded-row line -> rc 2 + hint (match_one.py:309-310, C0486) |
| gen8/C0558 | RESTORE | kept | - | fix at HEAD: flag_census `--out` required, refused outside .run (flag_census.py:147, :153); pool_buckets refusal names the census command (pool_buckets.py:693-696); docs/ops/tools.md states both |
| gen8/C0567 | RESTORE | restored | C0567 | run prints the new-lane hint (name_sites.py:1016-1018); stale residue refused (:2342); trace-by-target method kept |
| gen8/C0570 | RESTORE+FIX | restored (archive copy kept) | C0570 | recut.py restores itself (recut.py:241); hand restore only on RESTORE FAILED (:236-238); recut_proof.py:211, :428; strand guard C0574 |
| gen8/C0572 | RESTORE | kept | - | fix at HEAD: `public_walk.py figures` checks SETUP's relink_cut promise (public_walk.py:1489-1499, 9.2.1 T9.1); live C0575 carries the `relink_objects` fact |
| gen9/C0574 | RESTORE | restored | C0574 | refs units_seed.py:1142, :1147; controls units_seed_controls.py:146, :153, :248 |
| gen9/C0578 | RESTORE | restored | C0578 | refs commit-msg :106, :126; public_walk.py:1314-1315; pin_rows.py:593 holds |

Bank and fold (9.3 T15.c5; B3 by T15.c1):

| item | verdict in review | outcome | live id | fix applied or reason kept |
|---|---|---|---|---|
| B1 peer rules record | BANK | banked | C0665 | peer_knowledge_9.2.2.md; 3 reproduced, 5 not, 4 contradicted, 9 untested shortlisted; LTCG / VC 7.0 caveat |
| B2 outside tools | BANK | banked | C0666 | 11 report ids; decomp.me, permuter, reccmp, decompdecomp findings |
| B3 compiler identity | BANK (fold) | folded | C0606 | by T15.c1 into restored gen1/C0025 |
| FOLD C0222 | FOLD | folded | C0222 | PlaySound counter-example (phase-7.1 R0-007:26) |
| FOLD C0540 | FOLD | folded | C0540 | attempt yield curve (R6.5-001; validation/gen5.md:701) |
| FOLD C0429 | FOLD | folded | C0429 | example spec folders (74 + 13 files) |
| FOLD C0191 or C0125 | FOLD | folded | C0096 | neither names an enumerator; C0096 holds the RELEASE<Direct3D> case. R4.3-003 says any constant passed bytes, the enumerator 20/20; the review's "return 1 did not" is a ruling, not bytes |
| FOLD C0032 | FOLD | folded | C0032 | inline-copy report (matched_set.py:552, :660, :743; gate.py:825) |
| FOLD PRE_PA3_INDEX | FOLD | folded | - | docs/PRE_PA3_INDEX.md lists all 9 docs/retired files |
| side: retired tools | side finding | fixed | C0481, C0104, C0479, C0483, C0132, C0137, C0150 | unit_header trap marked gone (C0481); match_finish -> "(retired; today tools/match_finish_batch.py)" |

Closing counts, all slices: archived-id rows 164 (= review RESTORE 116 + RESTORE+FIX 32 + MERGE 3 + not verified
13) = restored 130 + restored (archive copy kept) 13 + restored (trap still bites) 2 + merged (copy stays archived) 3
+ kept 16. Bank and fold rows: banked 2, folded 7 (B3 and six folds), fixed 1 (side finding).

### Kept archived: per-reason list
Source: the review's KEEP classes (§A); the thinker's per-id lists were not found in .claude-state/journal/2026-12-19/
(only its thinking stream, which itemises one-offs and summarises the rest). Classes here are what the tree and the
review back. Ids restored, merged or pinned by T15 are not in this list.
- Superseded by a live 8.1 T3 merge (93; the live entry carries a `## gen7/C<id>` section): C0249: gen7/C0102.
  C0479: gen7/C0088 C0156 C0157 C0230 C0281 C0283 C0336 C0340 C0349 C0356. C0480: gen7/C0007 C0328 C0333 C0334 C0342
  C0344 C0346 C0350 C0355. C0481: gen7/C0051 C0228 C0246 C0278 C0352. C0482: gen7/C0004 C0149 C0208 C0210 C0279 C0302
  C0332 C0338 C0361 C0409. C0483: gen7/C0074 C0119 C0127 C0146 C0204 C0205 C0207. C0484: gen7/C0180 C0224 C0276 C0343
  C0360. C0485: gen7/C0050 C0078 C0239 C0240 C0242 C0243 C0271 C0274 C0280. C0486: gen7/C0091 C0112 C0117 C0122 C0124
  C0151 C0194 C0209 C0337 C0339 C0351 C0396. C0487: gen7/C0040 C0238 C0254 C0269 C0362 C0373 C0392 C0398 C0401 C0407
  C0413. C0488: gen7/C0001 C0013 C0038 C0202 C0258 C0393 C0408. C0489: gen7/C0046 C0094 C0229 C0313. C0501: gen7/C0143
  C0174 C0474.
- One-off (4): gen5/C0385 gen5/C0420 gen6/C0016 gen7/C0457.
- False now (5): gen7/C0097 gen7/C0148 gen7/C0389 gen7/C0438 gen7/C0476.
- Kept at a T15 HEAD check, file:line in its table row (16): gen1/C0011 gen1/C0054 gen2/C0060 gen3/C0102 gen4/C0195
  gen5/C0304 gen5/C0404 gen7/C0100 gen7/C0169 gen7/C0358 gen7/C0397 gen7/C0455 gen7/C0463 gen8/C0507 gen8/C0558
  gen8/C0572.
- Kept: reason class not itemised in the review (93; one of superseded by a named entry 22, tool trap fixed at HEAD
  29, built into a tool 55, less the 13 "not verified" ids checked above): gen1/C0004 C0005 C0007 C0016 C0017 C0019
  C0037 C0038 C0039 C0049 C0053; gen2/C0035 C0080 C0081 C0095 C0099 C0100; gen3/C0105 C0106 C0107 C0108 C0114 C0116
  C0131 C0139 C0164 C0171; gen4/C0164 C0188 C0189 C0193 C0194 C0253 C0256 C0292; gen5/C0298 C0300 C0303 C0308 C0309
  C0310 C0311 C0318 C0367 C0368 C0387 C0388 C0390 C0392 C0394 C0398 C0399 C0419 C0431 C0433 C0442 C0443; gen6/C0083;
  gen7/C0009 C0015 C0016 C0022 C0045 C0058 C0079 C0099 C0109 C0114 C0120 C0160 C0185 C0188 C0200 C0260 C0262 C0263
  C0292 C0306 C0308 C0310 C0374 C0386 C0402 C0403 C0437 C0454 C0456 C0459 C0460 C0461 C0473 C0475 C0477.
- Review arithmetic: KEEP 208 = 93 merged-superseded + 4 + 5 + 93 not itemised + 13 not verified (11 kept above,
  gen5/C0316 and gen7/C0265 restored, trap still bites).
- Gen indexes today: 227 rows = this list 211 (93 + 4 + 5 + 16 + 93) + merged 3 + pinned copies 13.
