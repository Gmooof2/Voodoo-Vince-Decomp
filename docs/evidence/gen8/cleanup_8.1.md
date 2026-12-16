# Phase 8.1 cleanup: baseline (T1, 2026-12-15)

Gate, self-test, lock and cited ids measured at head 424d2f2d4 (T1's two commits: 756cf84d1 the staged leftovers,
424d2f2d4 tools/cited_ids.py); sizes and line endings at 756cf84d1, before the tool and this page were added.
Sizes: `PY docs/evidence/gen8/cleanup_8.1_measure.py --relink` (read-only; committed bytes are the HEAD blob, LF).
Cited ids: `PY tools/cited_ids.py`. The close re-runs the same commands and adds an "after" column.

After 8.1 (T12, 2026-12-15): every table's last column holds this task's own runs at head 178269ccd, tree clean.
8.1 makes no cut: nothing matched changed (4,071 of 7,939, cut 11), and the rules and cookbook changes ship with
8.2's cut 12. `git diff --name-only 424d2f2d4..HEAD` (434 files; 435 from 756cf84d1) names none of the 35 LISTED
files and so no gate control; tests/precheck_controls.py, precheck's own controls, is the one test file in it.
Trial export: `PY tools/export_public.py --commit HEAD --out .run/<phase>/export --author "x <x@example.invalid>"` exit 0,
1,511 files, no closure refusal; the folder was deleted. `PY tools/eol_fix.py`: `0 to rewrite`.

## Gate, self-test, controls, lock

| What | Result | Exit | After 8.1 (T12, 178269ccd) |
|---|---|---| --- |
| `PY tools/gate.py` | `4071 passed, 0 failed of 4071`; `PASS relink: pass`; 60.26 s (first run at 756cf84d1: same line, 65.74 s) | 0 | `4071 passed, 0 failed of 4071`; `PASS relink: pass`; 80.76 s; exit 0 |
| `PY tools/gate.py --self-test` | `controls: 287 failed as expected of 287` (same line at 756cf84d1) | 0 | `controls: 287 failed as expected of 287`; exit 0 |
| `PY tests/precheck_controls.py` | 13 of 13 cases: `controls: 11 failed as expected of 11; known-good 2 ok of 2` | 0 | 14 of 14 cases (T6 added link-cleanup): `controls: 11 failed as expected of 11; known-good 3 ok of 3`; exit 0 |
| `PY tools/verifier_lock.py check` | `verifier_lock: pass` | 0 | `verifier_lock: pass`; exit 0 |
| sha256 of config/verifier.sha256 | f1f3ad28308365d8a69d1a8b228bf96c303fa015cb059f7e130b742b8d41b8e4 (3,071 bytes; the gate's `fp f1f3ad283083`) | | equal: f1f3ad28308365d8a69d1a8b228bf96c303fa015cb059f7e130b742b8d41b8e4 (3,071 bytes; the gate's `fp f1f3ad283083`, `listed_dirty 0`) |

## Rules and cookbook indexes

| What | Value | After T2 (9aa1c50e9 + 47e0c797d) | After T3 (b9f9c17fd..1b9955026) | After 8.1 (T12, 178269ccd) |
|---|---|---|---| --- |
| rules/INDEX.md | 418 lines (195 blank), 45,872 bytes committed, 46,285 on disk (CRLF) | 194 lines (0 blank), 38,898 bytes committed, 39,088 on disk | unchanged | 194 lines (0 blank), 38,898 bytes committed and on disk (LF) |
| rule rows | 218, plus 3 gen link lines: active 179, superseded-by 22, rewritten 10, sunset 5, candidate 2 | 189, plus 3 gen link lines: active 177 (T28 added by the approval), rewritten 10, candidate 2, superseded-by 0, sunset 0 | unchanged | 189, plus 3 gen link lines: active 177, rewritten 10, candidate 2 |
| top-level rule files | 215 | 189 | unchanged | 189 |
| rules/gen2, gen3, gen7 indexes | 3, 7, 1 rows | 3, 7, 28 rows | unchanged | 3, 7, 28 rows |
| rule ids with more than one row | 4: T6 and T12 (live line marked `demoted:gen2` + rules/gen2), X5 (live `demoted:gen3` + rules/gen3), M16 (rules/gen2 and rules/gen3, two texts, no live row) | 1: M16 (rules/gen2 and rules/gen3, two texts; its one citation, rules/D94.md:10, now names rules/gen2/M16.md); the live lines of T6, T12 and X5 are removed | unchanged | 1: M16 (rules/gen2 and rules/gen3; not cited bare) |
| cookbook/INDEX.md | 484 lines, 105,213 bytes committed, 105,694 on disk; 475 entries, 7 gen link lines; 475 top-level entry files, highest C0478 | | 388 lines, 86,900 bytes committed, 87,268 on disk; 379 entries (362 kept, 11 merged: C0479-C0489, 6 banked at the task end: C0490-C0495; 382 lines and 85,687 bytes before the banking), 7 gen link lines; 379 top-level entry files, highest C0495, and 116 one-line stubs that only reserve ids (the 113 demoted by T3, C0100, C0308, C0383) | 392 lines, 87,766 bytes committed and on disk (LF); 383 entries (C0496-C0499 banked after T3), 7 gen link lines; 383 top-level entry files, highest C0499, and 116 one-line stubs |
| cookbook/gen1-gen7 indexes | 32, 17, 20, 26, 41, 2, 3 rows: 141 rows, 135 distinct ids | | 32, 17, 20, 26, 41, 2, 116 rows: 254 rows, 248 distinct ids (gen7 +113) | 32, 17, 20, 26, 41, 2, 116 rows: 254 rows, 248 distinct ids |
| cookbook ids with more than one row | 135: 132 reused (a live row and an archived row with a different entry), and C0100, C0308, C0383 (two archives each, no live row); C0016, C0083, C0164 sit in the live index and two archives | | 135, unchanged: 132 reused, and C0100, C0308, C0383 (two archives, no live row; now a stub each); no id has two rows in one index | 135: 132 reused, and C0100, C0308, C0383 (two archives, a stub each) |
| next id cookbook_add.sh would take | C0100, already held by cookbook/gen2/INDEX.md:4 and cookbook/gen7/INDEX.md:5 | | C0496, held by none (C0490 after the trim; C0479 when the stubs landed; C0479-C0489 went to the merged entries) | C0500, held by none |

The planner's draft counted 414 lines, 213 rows (active 177, superseded-by 19) and 135 reused ids; the Gen 8 curate and
the 7.5 rule filings landed between the draft and this run (three of the 135 lost their live row in 756cf84d1).

Reused cookbook ids (132, live index and an archive): C0001 C0004 C0005 C0007 C0008 C0009 C0011 C0012 C0013 C0014
C0015 C0016 C0017 C0018 C0019 C0020 C0021 C0024 C0025 C0035 C0037 C0038 C0039 C0040 C0041 C0043 C0044 C0047 C0049
C0050 C0051 C0053 C0054 C0057 C0058 C0060 C0061 C0074 C0075 C0076 C0077 C0078 C0079 C0080 C0081 C0083 C0095 C0099
C0102 C0105 C0106 C0107 C0108 C0110 C0112 C0113 C0114 C0116 C0131 C0134 C0139 C0160 C0161 C0164 C0165 C0166 C0167
C0171 C0175 C0178 C0182 C0183 C0185 C0186 C0188 C0189 C0193 C0194 C0195 C0196 C0198 C0200 C0253 C0254 C0255 C0256
C0286 C0287 C0290 C0291 C0292 C0295 C0297 C0298 C0300 C0302 C0303 C0304 C0305 C0306 C0309 C0310 C0311 C0315 C0316
C0318 C0364 C0367 C0368 C0371 C0382 C0385 C0387 C0388 C0390 C0392 C0393 C0394 C0398 C0399 C0404 C0419 C0420 C0422
C0427 C0429 C0431 C0433 C0434 C0442 C0443 C0449

## Cited ids (`PY tools/cited_ids.py`, exit 1)

| What | Value | After T2 (9aa1c50e9 + 47e0c797d) | After T3 (b9f9c17fd..1b9955026) | After 8.1 (T12, 178269ccd) |
|---|---|---|---| --- |
| files scanned | 1,158 (0 binary skipped) | 1,132 | 1,146 | 1,165 (0 binary skipped) |
| citations total | 11,097 | 11,000 | 11,138 | 11,164 |
| cited rule ids | 164 | 164 | 160 | 160 |
| cited cookbook ids | 401 | | 425 | 431 |
| dangling ids | 5, in 10 citations | 5, in 10 citations (unchanged; exit 1) | 0 (exit 0) | 0 (exit 0); not-a-citation skipped 8, in 6 entries (T15's form) |
| multi-row ids cited bare | 123: 122 cookbook ids and rule M16 (rules/D94.md:10) | 122 cookbook ids; M16 is listed as multi-row but no longer cited bare | 123 (tool line); bare citations of multi-row cookbook ids 838 = 791 live + 39 cannot-edit + 8 unsettled (T3.c2's 839 less the C0020 index title, now cookbook/gen4/C0256); 0 bare citations of an id T3 demoted | 124 (tool line `multi-row ids cited`); multi-row totals: rules 1, cookbook 135 |
| `validation.md:<n>` pointers | 9 | | 9 | 9 |

Dangling, as the tool prints them:
- D11 tools/run.sh:2: a seed rule with no row and no file. A true dangling citation.
- D80 docs/matching/START_HERE.md:48: the page itself says it was never filed. A true dangling citation.
- C9999 tools/cookbook_add.sh:79: the upper bound in a refusal message, not a reference.
- D4 docs/ops/validation.md:2176, 2197, 4111, 4148, 4788: local labels inside validation records, not our rule.
- P12 rules/D139.md:2, rules/INDEX.md:358: another project's rule, named as such.

Limit of the count: a bare T, I, P or X token is never counted as a rule citation, because those letters are also task
ids, inbox items and local labels (the first run counted 2,498 "citations" of T12, all task ids). A rule of those
families counts only as `rule <id>`, `rules/<id>.md` or `superseded-by:<id>`; `PY tools/cited_ids.py --help` has the forms.

## Documents

| File | Lines | Bytes committed | Bytes on disk | After 8.1 (T12, 178269ccd) |
|---|---|---|---| --- |
| docs/ops/validation.md | 5,084 | 1,319,842 | 1,324,900 | 343 lines, 15,947 bytes (T4's head; docs/ops/validation/gen1.md-gen8.md hold 5,102 lines, 1,324,337 bytes) |
| docs/ops/tools.md (484 lines, 46,908 bytes with T1's cited_ids row) | 483 | 46,635 | 47,118 | 483 lines, 47,595 bytes |
| docs/evidence/naming_levers.md | 1,518 | 195,477 | 195,477 | 1,666 lines, 220,661 bytes (regenerated by T5 from today's inputs; larger, not trimmed) |
| CLAUDE.md | 17 | 1,229 (1,223 characters) | 1,229 | 17 lines, 1,229 bytes (1,223 characters); unchanged, the cap is a PA3 issue |
| HOW_WE_WORK.md (the card) | 101 | 9,717 | 9,818 | 101 lines, 9,759 bytes |
| .claude/skills/project-architect/SKILL.md | 177 | 17,165 | 17,342 | 177 lines, 17,165 bytes; unchanged, PA3-owned |

`PY tools/card.py check`: `chars=9802 own=5559 cap=10000 placeholders=0 standing=0`, exit 0.
After 8.1 (T12): `chars=9743 own=5551 cap=10000 placeholders=0 standing=0`, exit 0.

## derived/relink

| What | Folders | Size | After 8.1 (T12, 178269ccd) |
|---|---|---| --- |
| derived/relink (all) | | 71,485,919,560 bytes (66.58 GiB) | 1,859,306,647 bytes (1.73 GiB; `du -sb` after the precheck controls finished) |
| retail-2953b782/link/all=pre_* | 126 | 68,974,656,456 bytes (64.24 GiB) | 0 folders (1 while the precheck controls ran, removed at their end) |
| link/all | 1 | 14,953,462 bytes | 14,953,462 bytes |
| link/all=gate | 1 | 15,455,550 bytes | 15,455,550 bytes |
| link/all=gate-* and all=gate.* | 10 | 157,346,874 bytes | 10, 157,346,874 bytes |
| link/ other names | 12 | 1,657,604,516 bytes (1.54 GiB) | 12, 1,657,604,516 bytes |

Measured while the precheck controls ran; the count of `all=pre_*` was 126 again after they finished.

After 8.1 T6 (2026-12-15; `cleanup_8.1_measure.py --relink` before and after the deletion; `du -sb` after: 1,859,306,647):

| What | Before T6 | After T6 |
|---|---|---|
| derived/relink (all) | 70,833,963,103 bytes (65.97 GiB) | 1,859,306,647 bytes (1.73 GiB) |
| retail-2953b782/link/all=pre_* | 126 folders, 68,974,656,456 bytes (64.24 GiB) | 0 folders |
| link/all | 14,953,462 bytes | 14,953,462 bytes |
| link/all=gate | 15,455,550 bytes | 15,455,550 bytes |
| link/all=gate-* and all=gate.* | 10, 157,346,874 bytes | 10, 157,346,874 bytes |
| link/ other names | 12, 1,657,604,516 bytes | 12, 1,657,604,516 bytes |

The names in link/ other than `all=pre_*` (19) and the entries of retail-2953b782/ were listed before and after and
are equal; cut/ holds 10 entries both times. Free space on the drive went from 87.3 GB to 157.4 GB (bytes / 1e9).
Since T6.c1 (a697366e3) precheck removes its own `link/all=pre_<TAG>/` at the end of a run unless PRECHECK_KEEP=1.

## Bare `!FAKE` stand-in lines (T9, 2026-12-15, src at a9ec6800a; I148 (c))

The form R1072 means comes from its source, the 5.1 T6 summary (phase-ends/phase-5.1/tasks/T6.md:21): a stand-in
line given the kind `c2 register allocation` with no register named. As a grep (REG is case-insensitive):

    REG='\b(e?[abcd]x|[abcd][lh]|e?[sd]i|e?[sb]p|st(\([0-7]\))?|xmm[0-7])\b'
    grep -rnE '!FAKE: *c2 register allocation;[^;]*stand-in' src | grep -viE "$REG"

| Count | Lines | Files | What it counts |
|---|---|---|---|
| R1072 (2026-11-16 digest of the 5.1 close) | 11 | 3 (Whammy, MoleGatePuzzle, SwampLight) | the form above, on the 5.1 tree; settled by compile trial at 5.2 T14 (I42, C0363) |
| I148 and V7.4-S13: `!FAKE:[^;]*stand-in` | 6, 5 naming no register | 4 | "stand-in" inside the kind field, where the three-field form never puts it; reproduced today: 6 and 5 |
| broad (R0-001): `!FAKE` and (`stand-in` or `Stands in for`), any case | 810, 606 naming no register | 137 | every stand-in of every kind (inliner 251, register allocation 185, c1xx front end 161, provenance 77, others); reproduced today: 810, 606, 137 |
| the form, register named or not | 185 | | kind `c2 register allocation`, "stand-in" in the instrument field |
| the form, no register on the line | 60 | 36 | the re-count |
| less 3 whose continuation line names the register (Roach.cpp:602, Hannah.cpp:1216, SwampModelResource.cpp:880) | 57 | 34 | the re-count, read with its continuation lines |

Why they differ: the 11 were one fixed set in three files, already re-kinded or given a register at 5.2 T14 (two of
them remain in the form, MoleGatePuzzle.cpp:403 and SwampLight.cpp:902, each with a `match_one` before/after); the 6
come from a grep that looks for "stand-in" in the wrong field; the 810 count every stand-in of any kind.

Of the 57: 21 carry a trial or a before/after figure; 19 describe what retail does without a figure; 3 read
`no before/after recorded` (SwampGeometry.cpp:195, :205, :268); 14 have a reason that is neither evidence nor that
phrase: Critter.cpp:1009 (two fields only), :1719, :1721; xbfont.cpp:156, :158; Hannah.cpp:1248;
ZombieGuidanceCounselor.cpp:1025, :1034; BasketCase.cpp:918, :1202; MainTunnelCutscenes.cpp:228;
FFlyController.cpp:399; SwampShapes.cpp:192; SwampWater.cpp:746. The split of the 36 without a figure is a keyword
sort read by eye, not a tool's verdict. `provenance_lint.py` was not run on Critter.cpp:1009.

The 60, under src/: Apps/Vince/core/ AmbientBird.cpp:410, :415; AnimCam.cpp:231; Critter.cpp:1007, :1009, :1719,
:1721, :1867; HUDUI.cpp:1696, :1848, :2512; Roach.cpp:602; VinceCutScene.cpp:152; xbfont.cpp:156, :158.
Apps/Vince/scripts/ Bayou/FanBoat.cpp:764; Bayou/Hannah.cpp:1216, :1248; Bayou/Onion.cpp:1335, :1398;
Bayou/Outhouse.cpp:216; Carnival/Kosmo.cpp:755, :774, :841; Crypt_city/Lantern.cpp:287;
Crypt_city/MoleGatePuzzle.cpp:403; Crypt_city/switchCrypt.cpp:457; Crypt_city/ZombieGuidanceCounselor.cpp:1025,
:1034; french_quarter/ClockPlatform.cpp:1132, :1143, :1186; french_quarter/GasPumps.cpp:873;
french_quarter/GingerDM.cpp:604; french_quarter/Mainstreet.cpp:630; french_quarter/ZapHat.cpp:151;
ManorHouse/CaptainsRoom.cpp:566, :636; ManorHouse/TrophyRoom.cpp:435; Sewers/BasketCase.cpp:918, :1202;
Sewers/MainTunnel.cpp:730, :759; Sewers/MainTunnelCutscenes.cpp:228; voodooShop/FrontEndUI.cpp:820.
Libs/FireFlyLib/Xbox/Official_Release/FFlyController.cpp:399. Libs/Swamp/Xbox/Official_Release/
SwampGatorNode.cpp:1095; SwampLight.cpp:902; SwampModelResource.cpp:880; SwampScript.cpp:593; SwampShapes.cpp:192;
SwampWater.cpp:746; SwampWorld.cpp:1756, :2055, :2486, :2539, :2558.
Libs/SwampShared/Xbox/Official_Release/SwampGeometry.cpp:195, :205, :268.

No rule proposed: CONVENTIONS.md section 4 asks a `!FAKE` line for a pass, an instrument and a reason, never a
register name, and `fake-fields` already checks the three fields; a register-name rule would change that convention's
meaning for 57 comment lines on matched rows.

## Line endings (`git ls-files --eol`, 5,352 tracked files)

| Index / working copy | Files (T1) | Files (T10 dry run, 3eca84f04, 5,539 tracked) | After 8.1 (T12, 178269ccd), 5,546 tracked |
|---|---|---| --- |
| i/lf w/lf | 4,174 | 4,363 (49 of them `-text`) | 5,498 |
| i/lf w/crlf | 1,087 | 1,085 | 0 |
| i/-text w/-text | 46 | 46 | 46 |
| i/lf w/mixed | 43 | 43 | 0 |
| i/mixed w/mixed | 1 | 1 (`-text`) | 1 |
| i/none w/none | 1 | 1 (`-text`) | 1 |

core.autocrlf: true machine-wide, none local.

T11 (after the developer's `eol_fix.py --apply`, a10c464ae, 5,543 tracked): i/lf w/lf 5,495; i/lf w/crlf 0;
i/lf w/mixed 0; i/-text w/-text 46; i/mixed w/mixed 1 and i/none w/none 1 (both `-text`). `PY tools/eol_fix.py`:
`0 to rewrite`. .gitattributes line 1 is `* text=auto eol=lf` (attr: text=auto 5,492, -text 51); `git add
--renormalize .` staged .gitattributes only. Gate `4071 passed, 0 failed of 4071`, `PASS relink: pass`, 56.49 s;
self-test `controls: 287 failed as expected of 287`; `verifier_lock: pass`.

T10 dry run (`PY tools/eol_fix.py`, exit 0): 1,126 to rewrite (crlf 1,085, mixed 41), each proven equal to its index
blob once CRLF is turned to LF; 2 differ beyond line endings and are left alone (phase-ends/DISCUSSION_INDEX.md and
phase-ends/current/INBOX.md, both mixed, both carrying uncommitted edits at the time); skipped: `-text` 51, binary 46,
already LF 4,314. `--control`: 8 held of 8, mutation 1 failed as expected of 1. Nothing was rewritten.
