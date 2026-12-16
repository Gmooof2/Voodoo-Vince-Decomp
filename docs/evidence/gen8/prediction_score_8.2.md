# 8.2 T11: the 7.5 freed-rows prediction, scored

Scores 7.5 T4's prediction (docs/evidence/gen7/needs_7.5/prediction.json and .md as committed at d7adaaf1e, unchanged) against
docs/matching/needs.md regenerated on the re-cut tree (t82r2, e3ed8963c): `PY tools/candidates.py --write`,
`PY tools/pool_buckets.py`, `PY tools/naming_levers.py --needs --write`. Body below: output of
`PY docs/evidence/gen8/prediction_score_8.2.py`. Names, VAs and counts only (D46).

Definitions: held = a row in needs.md `## Rows` (identical `p` + near `n`); freed = held at d7adaaf1e and not held now.
The window d7adaaf1e..now includes 7.5 T16's matches (1806a4ed7) before the pin pass (59382696e, e3ed8963c); each
freed row says which.

## Verdict

- Alone: predicted 0 rows, 0 B for every item and for all 12 together. In fact 0. Correct.
- With co-blockers: predicted 6 rows, 2,019 B (all 12 together). In fact 0 rows left the needs list.
- Named in full by the pin pass: 3 of the 6 carriers, 497 B (0x0005FEED GateMoleMain::GateMoleMain,
  0x0007E082 CymbalsMain::CymbalsMain, 0x00083F7A DigitalClockHud::DigitalClockHud). Each of their needs now has a
  live pin line (K13 0x0005FD88 and 0x0007DF60 and t74rpending 0x00083FB4 pinned in 8.2), and they stay listed only
  because their pool_notes need clauses (config/pool_notes.toml:362, :378, :382) still name those VAs: the needs tool
  keys a note's VA whether or not it is pinned. These 3 are the prediction's "with co-blockers" set that came true in
  substance; the needs metric itself frees them only once a match or a note update retires the clause.
- The other 3 carriers (0x00019BCD, 0x0001ABDE, 0x0002DD80): their item key 0x001C82F0 is no longer a need
  (pinned, `??_C@` string literal, disasm-verified), but their co-blockers (0x000189C6, 0x001C8048, 0x001C8300,
  0x001C88AC..0x001C8944) are still unnamed. Prediction "with co-blockers" assumed those would be pinned too: not freed.
- Items with 0 carriers (0x0007002F x3, K13 0x00094DD2, 0x00037213, 0x00037237): predicted 0, in fact 0. 0x00037213
  and 0x00037237 stay unnamed (held for 8.3's arity ruling, R1345).
- Rows freed that the prediction did not name: 7 rows, 1,325 B, all matched by 7.5 T16 before the pin pass. The pin
  pass freed none outside the prediction. One row newly held: 0x0006DEF9 std::fill<DiskQueue::Request *,...> (stl).

## For T12

The freed-row list for the pin pass: the 3 rows of "Held rows the pin pass named in full" below (497 B), each a
`wall-vtable-relink` row whose blocking names now exist. Their pool_notes clauses are stale once a row is tried.
needs.md now: identical 456, near 277; keys 1,126; 397 rows freed by one key alone.

## Score

Held rows: 739 at d7adaaf1e, 733 now; freed 7, newly held 1.

## Items

- t74rpending 0x00019BCD+0xB4 -> 0x001C82F0: predicted carriers 3, alone 0 rows 0 B, with co-blockers (12) 3 rows 1522 B; in fact freed 0 of 3 carriers
  - 0x00019BCD TrapOnionMain::Message: still held (needs: 0x000189C6; 0x001C8048; 0x001C8300)
  - 0x0001ABDE CrawdadJimmyMain::Message: still held (needs: 0x001C88AC; 0x001C88C4; 0x001C88D4; 0x001C88E4; 0x001C88FC; 0x001C8910; 0x001C891C; 0x001C892C; 0x001C8944)
  - 0x0002DD80 CrawdadTrapMain::TimerEvent: still held (needs: 0x001C8300)
- t74rpending 0x0001ABDE+0xC5 -> 0x001C82F0: predicted carriers 3, alone 0 rows 0 B, with co-blockers (12) 3 rows 1522 B; in fact freed 0 of 3 carriers
  - 0x00019BCD TrapOnionMain::Message: still held (needs: 0x000189C6; 0x001C8048; 0x001C8300)
  - 0x0001ABDE CrawdadJimmyMain::Message: still held (needs: 0x001C88AC; 0x001C88C4; 0x001C88D4; 0x001C88E4; 0x001C88FC; 0x001C8910; 0x001C891C; 0x001C892C; 0x001C8944)
  - 0x0002DD80 CrawdadTrapMain::TimerEvent: still held (needs: 0x001C8300)
- t74rpending 0x0002DD80+0x8F -> 0x001C82F0: predicted carriers 3, alone 0 rows 0 B, with co-blockers (12) 3 rows 1522 B; in fact freed 0 of 3 carriers
  - 0x00019BCD TrapOnionMain::Message: still held (needs: 0x000189C6; 0x001C8048; 0x001C8300)
  - 0x0001ABDE CrawdadJimmyMain::Message: still held (needs: 0x001C88AC; 0x001C88C4; 0x001C88D4; 0x001C88E4; 0x001C88FC; 0x001C8910; 0x001C891C; 0x001C892C; 0x001C8944)
  - 0x0002DD80 CrawdadTrapMain::TimerEvent: still held (needs: 0x001C8300)
- t74rpending 0x0007002F+0x40 -> 0x001DB384: predicted carriers 0, alone 0 rows 0 B, with co-blockers (0) 0 rows 0 B; in fact freed 0 of 0 carriers
- t74rpending 0x0007002F+0x4E -> 0x00238E50: predicted carriers 0, alone 0 rows 0 B, with co-blockers (0) 0 rows 0 B; in fact freed 0 of 0 carriers
- t74rpending 0x0007002F+0x57 -> 0x000EF1B7: predicted carriers 0, alone 0 rows 0 B, with co-blockers (0) 0 rows 0 B; in fact freed 0 of 0 carriers
- t74rpending 0x000841A6+0x4 -> 0x00083FB4: predicted carriers 1, alone 0 rows 0 B, with co-blockers (3) 1 rows 58 B; in fact freed 0 of 1 carriers
  - 0x00083F7A DigitalClockHud::DigitalClockHud: still held (needs: 0x00083FB4; 0x000841A6; 0x000841C2; 0x00084DF8); item key still a need
- K13 better-fit -> 0x0005FD88: predicted carriers 1, alone 0 rows 0 B, with co-blockers (1) 1 rows 63 B; in fact freed 0 of 1 carriers
  - 0x0005FEED GateMoleMain::GateMoleMain: still held (needs: 0x0005FD88; 0x001212EE); item key still a need
- K13 better-fit -> 0x0007DF60: predicted carriers 1, alone 0 rows 0 B, with co-blockers (1) 1 rows 376 B; in fact freed 0 of 1 carriers
  - 0x0007E082 CymbalsMain::CymbalsMain: still held (needs: 0x0007DD6A; 0x0007DF60); item key still a need
- K13 better-fit -> 0x00094DD2: predicted carriers 0, alone 0 rows 0 B, with co-blockers (0) 0 rows 0 B; in fact freed 0 of 0 carriers
- K13 callee-pop -> 0x00037213: predicted carriers 0, alone 0 rows 0 B, with co-blockers (0) 0 rows 0 B; in fact freed 0 of 0 carriers
- K13 callee-pop -> 0x00037237: predicted carriers 0, alone 0 rows 0 B, with co-blockers (0) 0 rows 0 B; in fact freed 0 of 0 carriers
- all 12 items together: predicted carriers 6, alone 0 rows 0 B, with co-blockers (17) 6 rows 2019 B; in fact freed 0 of 6 carriers
  - 0x00019BCD TrapOnionMain::Message: still held (needs: 0x000189C6; 0x001C8048; 0x001C8300)
  - 0x0001ABDE CrawdadJimmyMain::Message: still held (needs: 0x001C88AC; 0x001C88C4; 0x001C88D4; 0x001C88E4; 0x001C88FC; 0x001C8910; 0x001C891C; 0x001C892C; 0x001C8944)
  - 0x0002DD80 CrawdadTrapMain::TimerEvent: still held (needs: 0x001C8300)
  - 0x0005FEED GateMoleMain::GateMoleMain: still held (needs: 0x0005FD88; 0x001212EE)
  - 0x0007E082 CymbalsMain::CymbalsMain: still held (needs: 0x0007DD6A; 0x0007DF60)
  - 0x00083F7A DigitalClockHud::DigitalClockHud: still held (needs: 0x00083FB4; 0x000841A6; 0x000841C2; 0x00084DF8)

## Rows freed that the prediction did not name

- 0x00029E9F p HannahMain::HannahMain `wall-vtable-relink` 486 B | was: note 0x00029E9F | freed: matched before the pin pass (7.5, before 59382696e)
- 0x0003E9CA p TrapBubbaGatorMain::`scalar deleting destructor' `ready` 45 B | was: bucket ready | freed: matched before the pin pass (7.5, before 59382696e)
- 0x00057ACA p GbcmlMain::Load `ready` 24 B | was: bucket ready | freed: matched before the pin pass (7.5, before 59382696e)
- 0x0005CB52 n VinceSpring::VinceSpring `wall-vtable-relink` 687 B | was: note 0x0005CB52 | freed: matched before the pin pass (7.5, before 59382696e)
- 0x0012A10D p VinceCarryLight::`scalar deleting destructor' `ready` 45 B | was: bucket ready | freed: matched before the pin pass (7.5, before 59382696e)
- 0x001324C5 p RoachMain::TimerEvent `ready` 23 B | was: bucket ready | freed: matched before the pin pass (7.5, before 59382696e)
- 0x001324DC p CrawdaddyMain::AnimationFinished `ready` 15 B | was: bucket ready | freed: matched before the pin pass (7.5, before 59382696e)

Total: 7 rows, 1325 B.

## Held rows the pin pass named in full (still listed by their pool_notes need clauses)

Every need is a target VA with a live line in symbols.txt, symbols_pin.txt or pin_hand.txt now, and at least one (`+`) got its symbols_pin/pin_hand line in 8.2 (absent at 59382696e^).

- 0x0005FEED n GateMoleMain::GateMoleMain `wall-vtable-relink` 63 B | 0x0005FD88+; 0x001212EE
- 0x0007E082 n CymbalsMain::CymbalsMain `wall-vtable-relink` 376 B | 0x0007DD6A; 0x0007DF60+
- 0x00083F7A p DigitalClockHud::DigitalClockHud `wall-vtable-relink` 58 B | 0x00083FB4+; 0x000841A6; 0x000841C2; 0x00084DF8

Total: 3 rows, 497 B. All held rows whose every need has a live line (any phase, symbols.txt's unverified proto-pdb lines included): 158.

## Rows newly held

- 0x0006DEF9 p std::fill<DiskQueue::Request *,DiskQueue::Request> `stl` 35 B | bucket stl
