## K35 (i) Hand pins: 22 keys and the two FUN_ targets

- Finding first (hand_pins.md:202 on, C0514): 13 of the 15 `callee-unnamed` notes are stale. Every callee they ask
  for already has an accepted name; the note is the only need left. The fix is retiring the 13 notes in
  config/pool_notes.toml (T10), not a pin.
- Proposed lines, 7, each with its pin_hand line and compiler_pin.md bullet verbatim in hand_pins.md, all 7 admitted
  together on scratch copies (2 existing rows moved from pass to FAIL; three planted wrong lines refused, so the replant reads the
  copies):
  - D140 slot lines, conditions (i)-(iv) hold: 0x0007BAF2 `?TestActivate@ScaleMain` (slot 1; replaces
    `boundary_0007BAF2` in place), 0x00075A65 `?Message@TrainingFrogBMain` (slot 13; size 0x214 traced from the code,
