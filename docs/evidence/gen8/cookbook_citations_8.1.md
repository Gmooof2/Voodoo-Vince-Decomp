# Cookbook citations of reused ids (8.1 T3.c2)

Rule from 8.1 on: a bare `C<nnnn>` means the live entry (cookbook/INDEX.md); a citation of an archived entry is
written `cookbook/gen<G>/C<nnnn>`. Input: `PY tools/cited_ids.py --all` before the edits (HEAD dba464e9f):
1044 bare citations of 123 multi-row ids. Ids and paths only (D46).

## Counts

| group | live | rewritten | cannot-edit | unsettled |
|---|---|---|---|---|
| cookbook/C*.md | 62 | 37 | 0 | 1 |
| docs/matching generated reports | 310 | 0 | 0 | 0 |
| docs/ops/validation.md | 248 | 136 | 0 | 0 |
| other docs/ops pages, CONVENTIONS.md | 8 | 6 | 0 | 3 |
| rules/, cookbook/INDEX.md | 2 | 0 | 1 | 0 |
| src/** comments | 152 | 5 | 0 | 0 |
| tools/** | 10 | 21 | 38 | 4 |
| total | 792 | 205 | 39 | 8 |

After: `cited_ids.py` rc 0, dangling 0; `--all` lists 839 bare = live + cannot-edit + unsettled, the same
(id, path, line) multiset as this table.

## Method

- Per citation: `git blame -w -M` committer time of the line; live entry creation = first add of
  `cookbook/C<nnnn>.md` on or after the live row's date; the archived rows (gen, date, title).
- Decisive: line older than the live entry by more than 24 h -> archived; gen = latest archive whose row date is
  <= the line's date. The 24 h margin: 26 lines were committed 1-26 min before their own task added the live
  entry (same-task citations, e.g. src C0043 6.5 T12, C0186 offpool_census.py, C0443 setup.md); all read as live.
  Every decisive row with a gap of 35 h-7 d was read: all match the archived title.
- Otherwise read: the line against both titles (entry bodies where titles did not settle it). Ids with no live
  row (C0100: gen2+gen7, C0383: gen5+gen7) were placed by date and content.
- Generated reports (offpool_census, pool_buckets, needs): every citation traced to its text (tools/offpool_census.py
  strings for C0019/C0186; config/pool_notes.toml notes for the rest); all 310 mean the live entry, nothing to list.
- Rewrite: token only (`C0005` -> `cookbook/gen1/C0005`), bytes edited per line, EOLs kept (`git ls-files --eol`
  unchanged for all 48 files); ranges `Ca-Cb` rewrite each multi-row endpoint.

## Rewritten (205)

| id | path:line | gen | basis |
|---|---|---|---|
| C0001 | docs/ops/validation.md:759 | gen1 | blame 2026-10-31 before live entry |
| C0005 | cookbook/C0056.md:10 | gen1 | blame 2026-10-26 before live entry |
| C0005 | cookbook/C0162.md:11 | gen1 | blame 2026-10-30 before live entry |
| C0005 | docs/ops/validation.md:76 | gen1 | blame 2026-10-26 before live entry |
| C0005 | docs/ops/validation.md:3219 | gen1 | blame 2026-11-10 before live entry |
| C0008 | cookbook/C0023.md:7 | gen1 | blame 2026-10-25 before live entry |
| C0015 | docs/ops/validation.md:2909 | gen1 | blame 2026-11-09 before live entry |
| C0020 | cookbook/C0262.md:13 | gen1 | blame 2026-11-05 before live entry |
| C0020 | docs/ops/validation.md:1937 | gen1 | blame 2026-11-04 before live entry |
| C0020 | tools/units_seed.py:262 | gen1 | blame 2026-10-25 before live entry |
| C0020 | tools/units_seed.py:1341 | gen1 | blame 2026-10-28 before live entry |
| C0021 | tools/ghidra_scripts/RenameDuplicates.java:4 | gen1 | blame 2026-10-26 before live entry |
| C0035 | docs/matching/CONVENTIONS.md:176 | gen2 | blame 2026-10-25 before live entry |
| C0037 | docs/ops/validation.md:3504 | gen1 | blame 2026-11-13 before live entry |
| C0047 | cookbook/C0294.md:6 | gen1 | blame 2026-11-06 before live entry |
| C0050 | tools/xbdm_probe.py:10 | gen1 | blame 2026-10-26 before live entry |
| C0053 | docs/ops/validation.md:597 | gen1 | blame 2026-10-30 before live entry |
| C0053 | docs/ops/validation.md:622 | gen1 | blame 2026-10-30 before live entry |
| C0053 | docs/ops/validation.md:685 | gen1 | blame 2026-10-30 before live entry |
| C0053 | docs/ops/validation.md:1483 | gen1 | blame 2026-11-01 before live entry |
| C0053 | docs/ops/validation.md:2122 | gen1 | blame 2026-11-05 before live entry |
| C0053 | tools/delink.py:877 | gen1 | blame 2026-10-26 before live entry |
| C0053 | tools/ghidra_scripts/ApplySymbols.java:35 | gen1 | blame 2026-10-26 before live entry |
| C0054 | docs/ops/validation.md:682 | gen1 | blame 2026-10-30 before live entry |
| C0054 | docs/ops/validation.md:1483 | gen1 | blame 2026-11-01 before live entry |
| C0057 | cookbook/C0424.md:7 | gen2 | blame 2026-11-10 before live entry |
| C0057 | docs/ops/tools.md:394 | gen2 | blame 2026-11-13 before live entry |
| C0057 | docs/ops/tools.md:406 | gen2 | blame 2026-11-13 before live entry |
| C0057 | tools/delink.py:39 | gen2 | blame 2026-11-13 before live entry |
| C0057 | tools/delink.py:165 | gen2 | blame 2026-11-13 before live entry |
| C0057 | tools/delink.py:173 | gen2 | blame 2026-11-13 before live entry |
| C0057 | tools/delink.py:269 | gen2 | blame 2026-11-13 before live entry |
| C0057 | tools/delink.py:1042 | gen2 | blame 2026-11-13 before live entry |
| C0057 | tools/delink.py:1051 | gen2 | blame 2026-11-13 before live entry |
| C0060 | cookbook/C0070.md:17 | gen2 | blame 2026-10-26 before live entry |
| C0099 | docs/ops/validation.md:474 | gen2 | blame 2026-10-27 before live entry |
| C0099 | docs/ops/validation.md:592 | gen2 | blame 2026-10-30 before live entry |
| C0099 | docs/ops/validation.md:755 | gen2 | blame 2026-10-31 before live entry |
| C0099 | docs/ops/validation.md:1436 | gen2 | blame 2026-11-01 before live entry |
| C0099 | docs/ops/validation.md:2122 | gen2 | blame 2026-11-05 before live entry |
| C0099 | docs/ops/validation.md:2123 | gen2 | blame 2026-11-05 before live entry |
| C0099 | docs/ops/validation.md:2242 | gen2 | blame 2026-11-06 before live entry |
| C0099 | docs/ops/validation.md:2243 | gen2 | blame 2026-11-06 before live entry |
| C0099 | docs/ops/validation.md:3277 | gen2 | blame 2026-11-11 before live entry |
| C0099 | docs/ops/validation.md:3289 | gen2 | blame 2026-11-11 before live entry |
| C0099 | tools/inclone.py:2 | gen2 | blame 2026-11-10 before live entry |
| C0100 | cookbook/C0134.md:6 | gen7 | no live row; 12-08 line, gen7 recut_cmp sized-in-place entry (7.1/T4) |
| C0100 | cookbook/C0134.md:16 | gen7 | no live row; 'classifier keyed on site pins' = gen7 recut_cmp OTHER classifier |
| C0100 | cookbook/C0139.md:6 | gen2 | no live row; 10-31 line, 'wraps _core whole' = gen2 gate self-test timing |
| C0100 | docs/ops/validation.md:1795 | gen2 | no live row; 4.4 relink time (11-04): gen2 timing entry |
| C0100 | docs/ops/validation.md:2150 | gen2 | no live row; 4.5 gate timings (11-05): gen2 timing entry |
| C0100 | docs/ops/validation.md:4519 | gen7 | no live row; 7.2 pins (12-08): gen7 recut_cmp entry |
| C0100 | docs/ops/validation.md:4526 | gen7 | no live row; recut OTHER classification: gen7 |
| C0100 | docs/ops/validation.md:4543 | gen7 | no live row; 7.2 names (12-09): gen7 |
| C0100 | docs/ops/validation.md:4735 | gen7 | no live row; 7.3 cut (12-10): gen7 |
| C0100 | docs/ops/validation.md:4866 | gen7 | no live row; 7.4 cut (12-12): gen7 |
| C0100 | docs/ops/validation.md:4872 | gen7 | no live row; bodies sized in place: gen7 |
| C0106 | cookbook/C0115.md:11 | gen3 | blame 2026-10-28 before live entry |
| C0106 | cookbook/C0262.md:7 | gen3 | blame 2026-11-05 before live entry |
| C0106 | docs/ops/validation.md:1937 | gen3 | blame 2026-11-04 before live entry |
| C0106 | docs/ops/validation.md:1954 | gen3 | blame 2026-11-04 before live entry |
| C0108 | cookbook/C0109.md:22 | gen3 | blame 2026-10-28 before live entry |
| C0110 | docs/ops/validation.md:1929 | gen3 | blame 2026-11-04 before live entry |
| C0112 | docs/ops/validation.md:2165 | gen3 | blame 2026-11-05 before live entry |
| C0114 | cookbook/C0352.md:10 | gen3 | blame 2026-11-07 before live entry |
| C0131 | tools/name_sites.py:776 | gen3 | blame 2026-11-08 before live entry |
| C0139 | docs/ops/validation.md:604 | gen3 | blame 2026-10-30 before live entry |
| C0139 | tools/name_sites.py:31 | gen3 | blame 2026-10-29 before live entry |
| C0139 | tools/name_sites.py:2133 | gen3 | blame 2026-10-29 before live entry |
| C0160 | docs/ops/validation.md:690 | gen3 | blame 2026-10-30 before live entry |
| C0160 | docs/ops/validation.md:1429 | gen3 | blame 2026-10-30 before live entry |
| C0160 | docs/ops/validation.md:2122 | gen3 | blame 2026-11-05 before live entry |
| C0160 | docs/ops/validation.md:2242 | gen3 | blame 2026-11-06 before live entry |
| C0160 | docs/ops/validation.md:3277 | gen3 | blame 2026-11-11 before live entry |
| C0165 | docs/ops/validation.md:1355 | gen3 | blame 2026-11-01 before live entry |
| C0165 | docs/ops/validation.md:3380 | gen3 | blame 2026-11-12 before live entry |
| C0165 | docs/ops/validation.md:3404 | gen3 | blame 2026-11-12 before live entry |
| C0165 | docs/ops/validation.md:3421 | gen3 | blame 2026-11-12 before live entry |
| C0165 | tools/readability_census.py:11 | gen3 | blame 2026-11-12 before live entry |
| C0165 | tools/readability_census.py:534 | gen3 | blame 2026-11-12 before live entry |
| C0178 | docs/ops/validation.md:1378 | gen4 | blame 2026-11-01 before live entry |
| C0178 | docs/ops/validation.md:2290 | gen4 | blame 2026-11-06 before live entry |
| C0193 | cookbook/C0264.md:6 | gen4 | blame 2026-11-05 before live entry |
| C0193 | docs/ops/validation.md:1599 | gen4 | blame 2026-11-02 before live entry |
| C0193 | docs/ops/validation.md:1604 | gen4 | blame 2026-11-02 before live entry |
| C0193 | docs/ops/validation.md:1611 | gen4 | blame 2026-11-02 before live entry |
| C0193 | docs/ops/validation.md:1621 | gen4 | blame 2026-11-02 before live entry |
| C0193 | docs/ops/validation.md:1624 | gen4 | blame 2026-11-02 before live entry |
| C0193 | docs/ops/validation.md:1625 | gen4 | blame 2026-11-02 before live entry |
| C0193 | docs/ops/validation.md:4308 | gen4 | blame 2026-11-15 before live entry |
| C0193 | tools/name_sites.py:1283 | gen4 | blame 2026-11-02 before live entry |
| C0193 | tools/name_sites.py:2192 | gen4 | blame 2026-11-02 before live entry |
| C0194 | cookbook/C0264.md:6 | gen4 | blame 2026-11-05 before live entry |
| C0194 | tools/name_sites.py:1283 | gen4 | blame 2026-11-02 before live entry |
| C0195 | cookbook/C0248.md:9 | gen4 | blame 2026-11-04 before live entry |
| C0195 | docs/ops/validation.md:1709 | gen4 | blame 2026-11-04 before live entry |
| C0195 | docs/ops/validation.md:1712 | gen4 | blame 2026-11-04 before live entry |
| C0198 | cookbook/C0199.md:9 | gen4 | blame 2026-11-02 before live entry |
| C0198 | docs/ops/validation.md:1678 | gen4 | blame 2026-11-02 before live entry |
| C0198 | docs/ops/validation.md:1680 | gen4 | blame 2026-11-02 before live entry |
| C0200 | cookbook/C0250.md:6 | gen4 | blame 2026-11-04 before live entry |
| C0253 | docs/ops/pa3_issues.md:161 | gen4 | 'archived the 4.4 relink speed-up C0253': the gen4 entry |
| C0253 | docs/ops/pa3_issues.md:162 | gen4 | 'gate_review.md:27 cites the relink C0253': the gen4 entry |
| C0255 | docs/ops/validation.md:1929 | gen4 | blame 2026-11-04 before live entry |
| C0255 | docs/ops/validation.md:2362 | gen4 | blame 2026-11-06 before live entry |
| C0255 | docs/ops/validation.md:2364 | gen4 | blame 2026-11-06 before live entry |
| C0255 | src/Apps/Vince/scripts/Carnival/EvilVince.cpp:359 | gen4 | blame 2026-11-04 before live entry |
| C0255 | src/Libs/SwampShared/Xbox/Official_Release/SwampDiary.cpp:8 | gen4 | blame 2026-11-04 before live entry |
| C0256 | cookbook/C0020.md:1 | gen4 | blame 2026-11-14 before live entry |
| C0256 | cookbook/C0020.md:4 | gen4 | blame 2026-11-14 before live entry |
| C0256 | cookbook/C0020.md:6 | gen4 | blame 2026-11-14 before live entry |
| C0256 | cookbook/C0258.md:10 | gen4 | blame 2026-11-04 before live entry |
| C0256 | cookbook/C0258.md:26 | gen4 | blame 2026-11-04 before live entry |
| C0256 | cookbook/C0317.md:10 | gen4 | blame 2026-11-07 before live entry |
| C0256 | cookbook/C0320.md:8 | gen4 | blame 2026-11-07 before live entry |
| C0256 | cookbook/C0412.md:9 | gen4 | blame 2026-11-09 before live entry |
| C0256 | cookbook/C0426.md:10 | gen4 | blame 2026-11-10 before live entry |
| C0256 | docs/ops/validation.md:1929 | gen4 | blame 2026-11-04 before live entry |
| C0256 | docs/ops/validation.md:2564 | gen4 | blame 2026-11-07 before live entry |
| C0256 | docs/ops/validation.md:2566 | gen4 | blame 2026-11-07 before live entry |
| C0256 | docs/ops/validation.md:2946 | gen4 | blame 2026-11-09 before live entry |
| C0256 | docs/ops/validation.md:3106 | gen4 | blame 2026-11-10 before live entry |
| C0256 | docs/ops/validation.md:4014 | gen4 | blame 2026-11-14 before live entry |
| C0256 | docs/ops/validation.md:4054 | gen4 | blame 2026-11-14 before live entry |
| C0256 | src/Apps/Vince/scripts/Carnival/ScareHouse.cpp:1067 | gen4 | blame 2026-11-04 before live entry |
| C0286 | docs/ops/validation.md:2091 | gen4 | blame 2026-11-05 before live entry |
| C0286 | docs/ops/validation.md:2098 | gen4 | blame 2026-11-05 before live entry |
| C0286 | docs/ops/validation.md:2132 | gen4 | blame 2026-11-05 before live entry |
| C0286 | docs/ops/validation.md:2255 | gen4 | blame 2026-11-06 before live entry |
| C0287 | docs/ops/validation.md:2264 | gen4 | blame 2026-11-06 before live entry |
| C0290 | docs/ops/validation.md:2165 | gen4 | blame 2026-11-05 before live entry |
| C0291 | docs/ops/validation.md:2173 | gen4 | blame 2026-11-05 before live entry |
| C0291 | docs/ops/validation.md:2174 | gen4 | blame 2026-11-05 before live entry |
| C0292 | docs/ops/validation.md:2212 | gen4 | blame 2026-11-05 before live entry |
| C0295 | docs/ops/validation.md:2229 | gen4 | blame 2026-11-06 before live entry |
| C0295 | docs/ops/validation.md:2272 | gen4 | blame 2026-11-06 before live entry |
| C0297 | docs/ops/validation.md:2255 | gen4 | blame 2026-11-06 before live entry |
| C0297 | docs/ops/validation.md:2264 | gen4 | blame 2026-11-06 before live entry |
| C0298 | docs/ops/validation.md:2854 | gen5 | blame 2026-11-08 before live entry |
| C0298 | docs/ops/validation.md:3551 | gen5 | blame 2026-11-13 before live entry |
| C0300 | docs/ops/validation.md:2362 | gen5 | blame 2026-11-06 before live entry |
| C0302 | docs/ops/validation.md:2362 | gen5 | blame 2026-11-06 before live entry |
| C0302 | docs/ops/validation.md:2390 | gen5 | blame 2026-11-06 before live entry |
| C0302 | src/Apps/Vince/init.cpp:372 | gen5 | blame 2026-11-06 before live entry |
| C0302 | src/Libs/BeepLib/Xbox/Official_Release/BeepDebug.cpp:7 | gen5 | blame 2026-11-06 before live entry |
| C0303 | docs/ops/validation.md:2390 | gen5 | blame 2026-11-06 before live entry |
| C0304 | docs/ops/validation.md:2398 | gen5 | blame 2026-11-06 before live entry |
| C0305 | docs/ops/validation.md:2398 | gen5 | blame 2026-11-06 before live entry |
| C0309 | docs/ops/validation.md:2407 | gen5 | blame 2026-11-06 before live entry |
| C0310 | docs/ops/validation.md:2415 | gen5 | blame 2026-11-06 before live entry |
| C0310 | docs/ops/validation.md:2652 | gen5 | blame 2026-11-07 before live entry |
| C0310 | docs/ops/validation.md:2680 | gen5 | blame 2026-11-07 before live entry |
| C0310 | docs/ops/validation.md:2839 | gen5 | blame 2026-11-08 before live entry |
| C0310 | docs/ops/validation.md:2954 | gen5 | blame 2026-11-09 before live entry |
| C0310 | docs/ops/validation.md:3042 | gen5 | blame 2026-11-10 before live entry |
| C0311 | docs/ops/validation.md:2424 | gen5 | blame 2026-11-06 before live entry |
| C0315 | docs/ops/validation.md:2713 | gen5 | blame 2026-11-07 before live entry |
| C0316 | docs/ops/validation.md:2564 | gen5 | blame 2026-11-07 before live entry |
| C0318 | docs/ops/validation.md:2578 | gen5 | blame 2026-11-07 before live entry |
| C0364 | docs/ops/validation.md:2680 | gen5 | blame 2026-11-07 before live entry |
| C0364 | docs/ops/validation.md:2839 | gen5 | blame 2026-11-08 before live entry |
| C0364 | docs/ops/validation.md:2954 | gen5 | blame 2026-11-09 before live entry |
| C0364 | docs/ops/validation.md:2975 | gen5 | blame 2026-11-09 before live entry |
| C0364 | docs/ops/validation.md:3042 | gen5 | blame 2026-11-10 before live entry |
| C0367 | cookbook/C0402.md:17 | gen5 | blame 2026-11-09 before live entry |
| C0367 | docs/ops/validation.md:2680 | gen5 | blame 2026-11-07 before live entry |
| C0367 | docs/ops/validation.md:2693 | gen5 | blame 2026-11-07 before live entry |
| C0367 | docs/ops/validation.md:2975 | gen5 | blame 2026-11-09 before live entry |
| C0367 | docs/ops/validation.md:2977 | gen5 | blame 2026-11-09 before live entry |
| C0368 | docs/ops/validation.md:2700 | gen5 | blame 2026-11-07 before live entry |
| C0368 | docs/ops/validation.md:3007 | gen5 | blame 2026-11-09 before live entry |
| C0371 | docs/ops/validation.md:2708 | gen5 | blame 2026-11-07 before live entry |
| C0382 | cookbook/C0447.md:6 | gen5 | blame 2026-11-11 before live entry |
| C0382 | docs/ops/public_route.md:39 | gen5 | blame 2026-11-08 before live entry |
| C0382 | docs/ops/validation.md:2852 | gen5 | blame 2026-11-08 before live entry |
| C0382 | docs/ops/validation.md:2854 | gen5 | blame 2026-11-08 before live entry |
| C0383 | docs/ops/validation.md:2882 | gen5 | no live row; 5.4 re-cut chain (11-08): gen5 --stop-before entry |
| C0383 | docs/ops/validation.md:3233 | gen5 | no live row; range start of files added 11-11: gen5 entry (gen7 not yet written) |
| C0383 | docs/ops/validation.md:4841 | gen7 | no live row; 7.4 T10 locked: gen7 pooling entry |
| C0383 | docs/ops/validation.md:4846 | gen7 | no live row; pool slower: gen7 pooling entry |
| C0385 | docs/ops/validation.md:2890 | gen5 | blame 2026-11-08 before live entry |
| C0392 | docs/ops/validation.md:3505 | gen5 | blame 2026-11-13 before live entry |
| C0393 | docs/ops/validation.md:2929 | gen5 | blame 2026-11-09 before live entry |
| C0393 | docs/ops/validation.md:3508 | gen5 | blame 2026-11-13 before live entry |
| C0393 | docs/ops/validation.md:3551 | gen5 | blame 2026-11-13 before live entry |
| C0404 | docs/ops/validation.md:3007 | gen5 | blame 2026-11-09 before live entry |
| C0422 | cookbook/C0008.md:12 | gen5 | blame 2026-11-14 before live entry |
| C0422 | cookbook/C0058.md:6 | gen5 | blame 2026-11-15 before live entry |
| C0433 | cookbook/C0008.md:13 | gen5 | blame 2026-11-14 before live entry |
| C0433 | cookbook/C0011.md:7 | gen5 | blame 2026-11-14 before live entry |
| C0433 | cookbook/C0060.md:6 | gen5 | blame 2026-11-15 before live entry |
| C0433 | cookbook/C0435.md:8 | gen5 | blame 2026-11-10 before live entry |
| C0433 | docs/ops/validation.md:3920 | gen5 | blame 2026-11-14 before live entry |
| C0433 | docs/ops/validation.md:3928 | gen5 | blame 2026-11-14 before live entry |
| C0433 | docs/ops/validation.md:3969 | gen5 | blame 2026-11-14 before live entry |
| C0433 | docs/ops/validation.md:3975 | gen5 | blame 2026-11-14 before live entry |
| C0433 | docs/ops/validation.md:3975 | gen5 | blame 2026-11-14 before live entry |
| C0433 | docs/ops/validation.md:4059 | gen5 | blame 2026-11-14 before live entry |
| C0433 | docs/ops/validation.md:4070 | gen5 | blame 2026-11-14 before live entry |
| C0433 | docs/ops/validation.md:4171 | gen5 | blame 2026-11-15 before live entry |
| C0433 | docs/ops/validation.md:4178 | gen5 | blame 2026-11-15 before live entry |
| C0434 | cookbook/C0436.md:8 | gen5 | blame 2026-11-10 before live entry |
| C0434 | docs/ops/validation.md:3932 | gen5 | blame 2026-11-14 before live entry |
| C0434 | docs/ops/validation.md:4089 | gen5 | blame 2026-11-14 before live entry |
| C0449 | docs/ops/validation.md:3231 | gen5 | blame 2026-11-11 before live entry |

## Cannot edit (39): archived meaning, file not editable here

LISTED tools (tools/verifier_lock.py LISTED), a release-list file (export/release_list.txt: commit-msg refuses it outside a review: yes task) and cookbook/INDEX.md. Each was written in the phase named and means
the archived entry; rewrite needs a locked-file change (LISTED) or the curator (INDEX.md).

| id | path:line | means | source |
|---|---|---|---|
| C0037 | tools/gate_controls.py:4514 | gen1 | comment in the LISTED file, line dated 2026-11-13 |
| C0044 | tools/pdb_types.py:4 | gen1 | comment in the LISTED file, line dated 2026-10-26 |
| C0047 | tools/audit_public.py:938 | gen1 | comment in the LISTED file, line dated 2026-11-04 |
| C0047 | tools/audit_public.py:1128 | gen1 | comment in the LISTED file, line dated 2026-10-27 |
| C0047 | tools/audit_public.py:1221 | gen1 | comment in the LISTED file, line dated 2026-10-30 |
| C0099 | tools/public_walk.py:3 | gen2 | docstring in a release-list file, line dated 2026-10-31 |
| C0112 | tools/provenance_lint.py:94 | gen3 | comment in the LISTED file, line dated 2026-10-28 |
| C0112 | tools/provenance_lint.py:828 | gen3 | comment in the LISTED file, line dated 2026-10-28 |
| C0178 | tools/gate.py:1081 | gen4 | comment in the LISTED file, line dated 2026-11-06 |
| C0178 | tools/timing.py:282 | gen4 | comment in the LISTED file, line dated 2026-11-10 |
| C0198 | tools/gate_controls.py:1119 | gen4 | comment in the LISTED file, line dated 2026-11-09 |
| C0255 | tools/gate_controls.py:1133 | gen4 | comment in the LISTED file, line dated 2026-11-09 |
| C0255 | tools/gate_controls.py:1138 | gen4 | comment in the LISTED file, line dated 2026-11-09 |
| C0255 | tools/relink.py:1205 | gen4 | comment in the LISTED file, line dated 2026-11-06 |
| C0255 | tools/relink.py:1265 | gen4 | comment in the LISTED file, line dated 2026-11-06 |
| C0255 | tools/relink.py:2034 | gen4 | comment in the LISTED file, line dated 2026-11-06 |
| C0255 | tools/relink.py:2054 | gen4 | comment in the LISTED file, line dated 2026-11-06 |
| C0256 | cookbook/INDEX.md:370 | gen4 | cookbook/INDEX.md row C0020 title (also cookbook/C0020.md:1, rewritten) |
| C0286 | tools/pin_rows.py:164 | gen4 | comment in the LISTED file, line dated 2026-11-05 |
| C0298 | tools/provenance_lint.py:1699 | gen5 | comment in the LISTED file, line dated 2026-11-13 |
| C0302 | tools/gate_controls.py:1148 | gen5 | comment in the LISTED file, line dated 2026-11-09 |
| C0302 | tools/relink.py:1266 | gen5 | comment in the LISTED file, line dated 2026-11-06 |
| C0302 | tools/relink.py:2077 | gen5 | comment in the LISTED file, line dated 2026-11-06 |
| C0304 | tools/gate_controls.py:1170 | gen5 | comment in the LISTED file, line dated 2026-11-09 |
| C0304 | tools/relink.py:90 | gen5 | comment in the LISTED file, line dated 2026-11-06 |
| C0304 | tools/relink.py:914 | gen5 | comment in the LISTED file, line dated 2026-11-06 |
| C0304 | tools/relink.py:1846 | gen5 | comment in the LISTED file, line dated 2026-11-06 |
| C0304 | tools/relink.py:1898 | gen5 | comment in the LISTED file, line dated 2026-11-06 |
| C0305 | tools/gate_controls.py:1158 | gen5 | comment in the LISTED file, line dated 2026-11-09 |
| C0305 | tools/relink.py:89 | gen5 | comment in the LISTED file, line dated 2026-11-06 |
| C0305 | tools/relink.py:1796 | gen5 | comment in the LISTED file, line dated 2026-11-06 |
| C0305 | tools/relink.py:2102 | gen5 | comment in the LISTED file, line dated 2026-11-06 |
| C0309 | tools/gate_controls.py:1173 | gen5 | comment in the LISTED file, line dated 2026-11-09 |
| C0309 | tools/relink.py:1553 | gen5 | comment in the LISTED file, line dated 2026-11-06 |
| C0309 | tools/relink.py:1560 | gen5 | comment in the LISTED file, line dated 2026-11-06 |
| C0309 | tools/relink.py:1853 | gen5 | comment in the LISTED file, line dated 2026-11-06 |
| C0309 | tools/relink.py:2014 | gen5 | comment in the LISTED file, line dated 2026-11-06 |
| C0393 | tools/provenance_lint.py:1699 | gen5 | comment in the LISTED file, line dated 2026-11-13 |
| C0398 | tools/gate_controls.py:4527 | gen5 | comment in the LISTED file, line dated 2026-11-13 |

## Unsettled (8): left bare

| id | path:line | readings |
|---|---|---|
| C0012 | tools/curate.py:605 | PA3 harness file from the install commit 26386fb (2026-10-16, before gen1): id from the harness's own cookbook or an example; neither entry |
| C0012 | tools/curate.py:1571 | PA3 harness file from the install commit 26386fb (2026-10-16, before gen1): id from the harness's own cookbook or an example; neither entry |
| C0012 | tools/status.py:315 | PA3 harness file from the install commit 26386fb (2026-10-16, before gen1): id from the harness's own cookbook or an example; neither entry |
| C0035 | docs/ops/pa3_issues.md:162 | names the reused number itself (issue text about the id collision); a gen prefix would misstate it |
| C0043 | tools/run.sh:128 | PA3 harness file from the install commit 26386fb (2026-10-16, before gen1): id from the harness's own cookbook or an example; neither entry |
| C0139 | docs/ops/pa3_issues.md:162 | names the reused number itself (issue text about the id collision); a gen prefix would misstate it |
| C0164 | docs/ops/pa3_issues.md:162 | names the reused number itself (issue text about the id collision); a gen prefix would misstate it |
| C0256 | cookbook/C0318.md:18 | quotes C0426's token as written ('pointer is stale'); C0426 meant gen4; a rewrite here would change the stated fact |
