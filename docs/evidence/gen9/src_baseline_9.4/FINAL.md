# Source honesty and readability baseline for Gen 10 (2026-12-20, HEAD 9a8401c1c)

Inputs: exact census `docs/evidence/gen9/src_baseline_9.4/REPORT.md` (pa-coder, read-only, 12/12 patterns reconciled 3 ways);
first pass research R9.4-007..021; judgement pass by pa-thinker [effort deep]; partner checks below.
Status: routed to the Gen 10 inbox on the developer's "go as recommended" (2026-12-20, 7df4a7cad), with his two rulings (E7 volatile original; VC 7.1 library text replaced, not published).

## Partner checks (Claude, first-hand, this session)

- PDB `Quaternion` (tools/pdb_types.py class Quaternion): size 0x10, members `v: Vector3` at 0x0, `w: float` at 0xC.
  `src/Apps/Vince/core/Music.cpp:182-184` declares `float x; float y; float z;`. Invented names: confirmed.
- PDB `Vector2` members include `u`, `v`; `AABox` members include `low`, `high` (provenance_lint.Pdb.mem). The census's
  x/y and min/max are invented: confirmed.
- **Correction to C2a / G1 / F8 of the thinker's report:** the members lint works. `Pdb.has_member` and `resolves`
  both return False for `Quaternion::x`, `Vector2::x`, `AABox::min` (`docs/evidence/gen9/src_baseline_9.4/quat_lint.py`). The four
  invented names pass because `config/provenance_accepted.txt:251-253` (and siblings) waive them:
  `members src/Apps/Vince/core/Music.cpp float x; ... 5.5 T13 baseline (V5.5-C1)`. The thinker's "none of the four
  files has a members waiver" is wrong. Consequence: the 5.5 T13 baseline wholesale-waived existing D78 breaches, and
  the 214 `members` waivers need a per-row truth check (about 20 are plain-typed data members by a rough regex).
  C2a becomes: "a waiver may not bless a D78 breach; members waivers get the class-truth check and a deadline".
- VinceWalkIn.cpp:100 vs SwampGatorNode.h:31 (wrong base) and FanBoat.cpp:978 ("fable: 20 probes"): confirmed.
- gate.py:853-870 compares each matched function's object bytes against the retail XBE (per-function D123 leg).

## Accumulation (partner, git history; docs/evidence/gen9/src_baseline_9.4/growth.py)

- 8.1 -> 9.3 close: +205 functions, +222 !FAKE labels (1.08/new fn vs 0.57 avg), +91 casts, +175 placeholders,
  +479 uncited comments (2.3/new fn). docs/evidence/gen8/readability_by_close.md:13-20.
- provenance_accepted.txt 1,067 at 6.2 -> 1,025. 26 accepted limits with no review date. Rulings audit carried 4x.
  19 rows deferred:gen10, 2 deferred:gen11; stale deferred:gen9 rows (I161 and two more, GENERATION_PLAN.md:106-108).
- Cookbook index 355 -> 542 lines in 3 days (cap dropped on purpose). Flat: audit_private (224-228), address (23).

## Thinker's report (verbatim)

Source tags: S = census script, REPORT.md:line. R = retriever count or lookup. J = thinker's reading.

### A. Verdict
1. Recommendation: accept this as the baseline. Enforce it with one counting engine wired into the gate once (per-file ceilings that only fall, a deadline per metric), plus two slow checks at phase close (draft re-score, lever ablation). Do the comment-only debt first because it cannot move bytes; leave class bases to the shared-header work.
2. The words are honest: no hedge or narrator line in the random 150, the 333 Swamp lines, or the 181 lines of Q02 that no one had read. The structure is not: class copies misstate members and bases, three checks enforce less than their rule says, levers and draft claims are never re-measured, and about a third of free comment text is a work log.
3. The first pass's "73% matching history" was a definition effect. Counting only what was tried, when and by whom, it is about 35%; most of the rest are sourced lever reasons.
4. Confidence: script counts high (12 of 12 patterns reconciled three ways). Comment split medium: about 7 points either way, three readings within 10 points of each other, 13 of 16 spot-checked labels right. Class-copy counts high; which flagged copies are wrong rather than un-noted is medium. Draft scores high as measured. Enforcement plan medium until C2a is traced (partner: traced, see above).

### B. Baseline
1. Scope: 285 files, 142,763 lines, 4,276 matched functions. S:7-10
2. Free own-line comments: 1,548 (338 in drafts, 456 on matched functions, 754 other); 723 continue a record, 825 stand alone. S:49-52
3. Split, J, random 150 (95% interval): history or status 537 (430-655), of it outside drafts 258 (180-365), on matched functions 52 (22-117); sourced fact 939 (815-1,055), about 410 reason lines under a !FAKE; unsourced claim about retail or the compiler 95-150 (6-10%), strict reading 134 (80-221); restatement 10-70; class summary 41 (16-103); narrator, hedge or AI voice 0.
4. Cross-check, R, partitions read in full. Swamp Decal..World, 333 lines: 186 sourced, 100 history, 32 unsourced, 15 restatement, 0 narrator. Q02, 181 lines: 91 sourced, 68 history, 15 unsourced, 5 restatement, 2 class summary, 0 narrator. Together 33% history, 54% sourced, 9% unsourced (5% if a mangled name or a before/after score counts as a source).
5. First pass 978/222/95/27/18/0 (sums to 1,340, not 1,345): unsourced agrees (7.1%); history does not.
6. Standalone free comments on matched functions (D145.2 forbids by its letter): about 175 (110-270), J. Exact figure derivable from comment_lines.csv (regenerate with census.py).
7. Process ids in comments: 1,328 lines. Task ids 608 (276 outside drafts), cookbook ids 716, rule ids 214, probe or run counts 85 (19 outside drafts), commit hashes 13, model names 18 (16 in drafts). S:19-32
8. Status words that can go stale: 103 hits (not matched yet 23, unmatched 49, still unpinned 3, not drafted 11, no draft 17). R. Of 6 VAs checked, 1 stale.
9. Levers: !FAKE 2,542; "no before/after recorded" 161 (108 on matched functions); hand forms 530, 348 with no Stands in for (undated); 39 Stands in for lines not under a !FAKE. S:55-58
10. Drafts: 361 #ifdef, 38 #ifndef, 8 #else frames. S:59
11. Draft claims of 100 or bytes: 180. In drafts 166: 124 hold alone, 32 only unit-wide, 9 lower, 1 unscorable. Outside drafts 14 (13 on matched functions). S:177-218. Of the 9 lower, J: 2 hold unit-wide, 2 are folded VAs that can never score objdiff 100 (bytes pass), 2 bytes unproven, 3 wrong today (SwampGeometry.cpp:156 and :168, SignTrolley.cpp:2201).
12. Class copies: 4,884 of 317 names. 1,054 agree, 2,394 partial, 459 flagged, 977 templates not compared. S:152-153
13. The 459, R: 162 only omit the base on a copy with no data; 86 differ only by offset or size (72 noted on the line); 211 candidate misstatements (collapsed base 84, missing base on a copy with data 90, offset with no note 37, invented names 4; a copy can have two kinds).
14. Offsets noted nowhere: 32 members in 14 copies (HUDUI.cpp:1052 has 11, all +4). S:157, R
15. Invented member names: 7 in 4 copies (Quaternion x/y/z Music.cpp:182-184 and DoorPulleyBucket.cpp:37-39, Vector2 x/y scripts/Sewers/BasketCase.cpp:89-90, AABox min/max SwampWorld.cpp:955-956), 10 declarations. R
16. Waivers: 1,025 (params 535, members 214, neutral 136, untagged 79, fake-fields 57, hedge 4). S:234
17. Form: field_<hex> 2,749; pads 136; namespace std openers 234; relative includes 209; static or inline helpers 455. S:62-66
18. Unsourced claims checked, R, 10: true 4; false 1 (MoleGatePuzzle.cpp:706 "not matched yet", 0x0005F06C is config/matched_set.toml:32562); partly supported 2 (C0024 ??_G notes; Vince.cpp:894 stale "_Name"); no support 3 (init.cpp:372 cites C0650, which does not say it; CrawdadJimmys.cpp:114; the "+96 register" line at Hannah.cpp:1206, FogZone.cpp:513, Decal.cpp:263).

### C. Findings by harm
Engine for all: promote the census (census.py, lex.py, classes.py, extent_check.py and fixtures) to tools/src_census.py with config/src_baseline.tsv (metric, file, ceiling, deadline phase). --check runs in the gate's provenance lane (tools/gate.py:654-722), fails when a file's count rises or a metric passes its deadline above zero without a dated developer line. --tighten only lowers. gate.py, gate_controls.py, provenance_lint.py and provenance_accepted.txt are locked (tools/verifier_lock.py:39-61): wiring, lint changes and controls are one review: yes task; add the ceiling file to the lock. Phases: P1 tooling, P2 comment-only pass, P3 lever and draft evidence, P4 class truth with shared headers.

C1. Class copies misstate structure. D78 (rules/D78.md:6) broken by the 7 invented names; nothing covers bases or per-unit copies; CONVENTIONS:100-104 ("size from the PDB") is wrong where retail grew. New rule: "A class definition may omit: unreached members stay field_<off>, and a copy with no data member may drop the base list if it carries `// Partial: methods only`. It may differ from the prototype PDB only where retail differs, and says so: `proto 0x<off>` on the member line, or one `// Retail layout:` line on the class naming the evidence. It never gives a member name, member type, direct base, offset or size that is neither. A deliberate stand-in is a !FAKE on the declaration with Stands in for." Check: class-truth metric (classes.py vs tools/pdb_types.py) in the gate; blocks any new flagged copy; counts the old by kind. Controls bad: Quaternion `float x;` (Music.cpp:177); `GatorNode : SwampSceneNode` unnoted (VinceWalkIn.cpp:100); member at 0xF0 where PDB says 0xEC unnoted (HUDUI.cpp:1052). Good: SwampVector.h:36; partial SwampGatorNode.h:31; `// 0x2C8 proto 0x2B8`. Plan: fix now in P2 the 4 invented-name copies and notes for the 32 + 40 offsets; ratchet the 84 collapsed and 90 missing bases to zero by end of P4. Notes byte-neutral; renames gate-proven; restoring `Vector3 v` and base/type/header merges byte-risky, one unit per commit.

C2. Checks that enforce less than their rule. (a) [partner: the lint is correct; the names are waived at provenance_accepted.txt:251-253 under the 5.5 T13 baseline: a waiver blessed a D78 breach.] (b) "Shrink-only" (D146) enforced only against stale rows (provenance_lint.py:1133-1134); new rows pass, no count kept. (c) fake_diff_step (provenance_lint.py:1213-1227) checks only a removed !FAKE; an added unevidenced label passes. Check: (a) a gate_controls control; (b) a max per tag in the waiver header, lint fails above it (model pin_rows.py:1709), date per tag; (c) an added !FAKE needs `<before> -> <after>` and, for a hand form, Stands in for (D150). Controls: (a) bad = that Quaternion copy without its waiver must FAIL members; (b) bad = one added row, good = one row deleted and max lowered; (c) bad = added `no before/after recorded`, good = added `(87.6 -> 100)`. Plan: P1, byte-neutral. Dates: hedge 4, untagged 79, fake-fields 57 by P3; members 214, params 535 by P4.

C3. Levers without evidence or with stale reasons. New rule: "No new !FAKE reads `no before/after recorded`. Each old one is re-measured by ablation: it gets its number, or, if the function still scores 100 with equal bytes without it, the lever is deleted. A reason stating a status is false once its VA is a matched row." Check: tools/lever_ablate.py (planned pass, not a gate step); stale-status metric in the gate. Controls bad: MoleGatePuzzle.cpp:706; a dead fixture lever. Good: FontManager.cpp:692; DoorPulleyBucket.cpp:161 (87.6 -> 100). Plan: ratchet 161 to 0 by P3.

C4. Draft claims nobody re-scores. New rule: "A `// best:` claiming objdiff 100 or bytes says where it holds (`alone`, or `with: <VAs>`) and names the wall that keeps the row out. A folded VA claims `bytes match, objdiff None`. A unit-wide-only score is not claimed. best: and need: stand only inside a NON_MATCHING region; an unmatched compiler-generated function uses `// Generated: <symbol>; <state>`." Check: tools/draft_claims.py (close check, blocks on a claim scoring below what is written); claim-place metric in the gate. Controls bad: SwampGeometry.cpp:156 (claims 100, scores 3.8); init.cpp:399; FanBoat.cpp:754; perturbed body (97.06, bytes FAIL). Good: an alone hold; guarded-source refusal (rc 2). Plan: P2, comment edits only.

C5. Work log in comments. CONVENTIONS:164 and :176-177 broken by about 540 lines; H5 (rules/H5.md:10, no AI attribution in code) by the 18 model-name lines; readability_standard:283 permits task ids and must change. New rule: "A source comment carries no task id, probe or run count, commit hash, model name or score trail. A draft keeps one best: and one need: line; history goes to a draft ledger, one file per unit, keyed by VA. Every own-line comment is a record of a listed kind (!FAKE and reason, Stands in for, best:, need:, Retail layout:, Generated:) or a class summary under D145.1." Check: history metric in the gate; blocks model names outright and any per-file rise. Controls bad: Roach.cpp:453; BeepLib.cpp:339; SwampWorld.cpp:2691. Good: `// string dtor (C0267; 87.6 -> 100)`. Plan: model names now (18); task-id lines outside drafts 276 -> 0, inside 332 -> 0 once the ledger exists, by end of P2. Byte-neutral except __LINE__ shifts (gate per batch).

C6. Unsourced claims and citations that don't support them. New rule: "A claim about retail or the compiler names its source: a VA, the PDB, a cookbook or rule id, or a measured before -> after. The id resolves to a file." Check: cite-resolves metric in the gate (blocks); a 20-citation sampled read at each close, miss count in the close row. Controls bad `(C9999)`, good `(C0024)`. Plan: about 110 lines, P2.

C7. Form debt (B17, the 38/8 odd draft frames, 39 loose Stands in for): ceilings that only fall, dated to P4.

Rejected: one total per metric; waiver rows per comment line; a cap on !FAKE labels; editing all 4,884 copies to the full PDB class.

### D. Accumulating numbers and caps
1. Per new matched function (binding when matching resumes; self-tested now): blocks a free comment outside the record kinds, a history token, an unevidenced !FAKE, a hand form without Stands in for, a new waiver row, a new flagged class copy. Trip-wire counts for labels, casts, placeholders per new function vs the 8.1-9.3 rates (1.08, 0.44, 0.85); above 1.5x needs an accepted limit with a review date to close.
2. Waivers 1,025: max in the file, falls only, a date per tag.
3. Accepted limits (26, docs/ops/validation/gen9.md:421 and gen8): each gets `review-by: <phase>`; the close check fails on missing or passed dates.
4. Deferred rows: at generation start each maps to a plan task or a dated developer line; a lint fails any `deferred:gen<M>` once generation M is closed (GENERATION_PLAN.md:106-108 has three deferred:gen9 lines).
5. Carried work: a carry count on the row; the third carry fails the close without a developer line.
6. Cookbook index: count only; cite-resolves and its reverse keep it true.
7. Printed at every close: class copies 4,884, draft frames 407, process-id lines 1,328, free lines 1,548, status hits 103; also 192 comment lines in 56 files saying a body is VC 7.1's (24 say verbatim).

### E. Rule texts to fix
1. D127: name or ban #ifndef NON_MATCHING and #else frames (rules/D127.md:6).
2. D145 and CONVENTIONS §5: one home for multi-step history (the ledger); strike readability_standard:283; D145.2 exceptions by record kind.
3. CONVENTIONS:77-80 and D78: a placeholder for a retail data word in no symbol file (`data_<VA>`; LevelLoader.cpp:1406).
4. CONVENTIONS:100-104, :114-115: size from retail where retail evidence differs, proto size noted.
5. D37 vs reference_unit.md:34-36: per-unit partial copies allowed until shared headers, under C1's rule.
6. readability_standard:185 vs :281: one stage for shared headers (:281, R757, is later).
7. D66 vs sunset M21 (rules/gen7/M21.md:6): is a PDB-recorded volatile original? Thinker: yes, cite the PDB, no !FAKE; D116 still bars volatile globals. Developer's call.
8. D146: count ceiling and a date per tag; and (partner) a waiver may not bless a D78 breach.
9. CONVENTIONS:130: retire "no before/after recorded" for new labels; D150: put its start (7.1 T1.1, 2026-12-08) in the body.
10. D78 cited on 55 lines, at least once for something it does not say; same for C0650 at init.cpp:372.

### F. For an outside reviewer
1. Is "omit, noted retail difference, labelled stand-in, nothing else" the right honesty line for per-unit class copies, or must public source have one definition per class? (REPORT.md:149-174, docs/evidence/gen9/src_baseline_9.4/class_contradictions.csv, Music.cpp:170-215, SwampVector.h:30-50, VinceWalkIn.cpp:95-105, rules/D78.md, CONVENTIONS:95-120)
2. Which numbers are safe to cap and which only to count? (readability_by_close.md, section D, provenance_accepted.txt header)
3. Is a 100 that holds only unit-wide a claim at all? (REPORT.md:176-219, docs/evidence/gen9/src_baseline_9.4/drafts_results_final.csv, tools/match_one.py head, CONVENTIONS:155-180)
4. Blind re-label of the 150 sample with the six classes. (docs/evidence/gen9/src_baseline_9.4/sample150_free.tsv)
5. Should task, cookbook and rule ids appear in public source? (readability_standard:275-290, export/release_list.txt)
6. Is hand-copied VC 7.1 library code fit to publish? (CameraManager.cpp:795-805, CrawdadJimmys.cpp:110-120, cookbook/C0231.md) Developer's decision.
7. Is ablation a valid "before" when levers interact? (CONVENTIONS:115-145, rules/D66.md, D150.md, D164.md)
8. [partner-revised] Should a baseline waiver ever bless a D78 breach? (provenance_accepted.txt:251-253, tools/provenance_lint.py:1242-1264)

### G. Still uncertain, and the step that settles each
1. [settled by partner: the lint is correct; waivers bless the names.] Remaining: per-row truth check of the 214 members waivers.
2. Whether the 32 un-noted offsets are byte-proven: join with matched extents.
3. The 211: 35 mixed-kind rows not partitioned exactly; collapsed-base notes searched by one phrase only.
4. Member types never compared ("partial" can hide a stand-in: SwampResource.h:14 vs AmbientSound.cpp:64); 977 templates uncompared.
5. The 348 hand forms: date each by git blame against 2026-12-08.
6. The 32 unit-wide holds: re-score with only named companion guards on; JaniceCutscenes.cpp:494 unscorable.
7. Claims outside best: form (Whammy.cpp:173, MuseumWalkWay.cpp:318, HUDUI.cpp:1395, LevelLoader.cpp:1890, Main.cpp:89): 180 is a floor; widen the regex.
8. Stale status: join all 103 hits against matched_set.toml and symbols_pin.txt.
9. Comment split labels: 1 of 16 spot-checked wrong, 2 borderline; F4 settles it.
10. Not covered: "our/we" voice; readability_census row names; the +96 register claim has no repo source; 0x0003DA72 searched upper case only; P1-P4 need mapping to GENERATION_PLAN.md phases.

11. [partner] Not measured: integer literals in older matches that a PDB enumerator could replace under D150 (readability_standard.md §3.1; R1697). Count at the census tool's first run.

### Partner evidence for the two developer calls
- E7 volatile: PDB `PlayMovie::__l2::KeyExitThread` (pdb_types class) records `pressed: volatile`, `pleaseFinish: volatile`, `startTime: volatile` at 0x0/0x1/0x8, exactly as MoviePlayer.cpp:392-396 declares. A PDB-recorded volatile is original.
- F6 library code: export/allowlist.txt:21 ships all of `src/`; the public tree's src/NOTICE.md covers zlib 1.1.4 only, not the VC 7.1 STL bodies marked "verbatim" (e.g. CameraManager.cpp:763, :801; Critter.cpp:1345; from 5.2 T13.c1), so they are already in published cuts. zlib's licence requires altered versions to be plainly marked; project notes sit inside zlib text (inftrees.c:75-76, crc32.c:18).

Retriever tables: docs/evidence/gen9/src_baseline_9.4/swamp_free_classified_A.tsv, docs/evidence/gen9/src_baseline_9.4/swamp_free_classified_B.tsv, docs/evidence/gen9/src_baseline_9.4/q02_free_classified.tsv.
