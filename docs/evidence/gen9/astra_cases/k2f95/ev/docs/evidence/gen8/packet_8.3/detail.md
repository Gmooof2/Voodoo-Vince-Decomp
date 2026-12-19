## K36 (j) The re-cut's inherited pins: ActivatorMain and the alias order

- Settles: the 4 rows the floor already counts (ActivatorMain's ctor 0x00107F5C, creationFunc 0x00107F98, `??_G`
  0x00107FBF; `??_GDigitalClockHud` 0x000841A6).
- `??0ActivatorMain` 0x00107F5C (site-corr): no existing route raises it (inherited.md:8-32, C0515): promote-corr
  `route-near:no-agreeing-site` (the one corresponding caller, the creationFunc, is a pin row, and pin_rows' site
  index reads symbols.txt functions only); near `already`; a callee-bytes retag `callee-bytes-differ` (prototype 53
  bytes, retail 60: one retail-only byte store). Proposed: retag symbols_pin.txt:5526 to
  `proto-pdb-public+retail-disasm disasm-verified` with a pin_hand line and bullet (the creationFunc is masked-equal
  to its twin and its call reaches the prototype ctor's single public; both ctors store the vptr at +0x12).
- `??_7ActivatorMain@@6B@` 0x001EF888: class V refuses `storer-unnamed` today and passes once the ctor is accepted:
  a route row, no hand line. Order: ctor first.
- Alias order (C0199): `??_GActivatorMain` last at 0x00107FBF, `??_GDigitalClockHud` last at 0x000841A6.
- Replant of all three together: pin_rows 0 fails; 0x00107F5C becomes a passing lane row, 0x00107F98 held to
  passing; the two `??_G` rows already pass the reloc check and wait only on the cut label, which the re-cut shows.
- Could be wrong: 0x00107F5C being another class's ctor reached through a fold. B1 independently identified
  0x001EF888 as ActivatorMain's table by this ctor's shape.
- Rule: none new. Tool and task: T10. Caught by: pin_rows' hand checks (the bullet names the VA); the gate's bytes
  on the ctor's draft (8.2 T12: objdiff 100 already). Control: none new.
- Options: the ctor hand line, the table by route, both reorders / decline the hand line (the trio stays held: floor
  4,076 with `??_GDigitalClockHud` alone).
