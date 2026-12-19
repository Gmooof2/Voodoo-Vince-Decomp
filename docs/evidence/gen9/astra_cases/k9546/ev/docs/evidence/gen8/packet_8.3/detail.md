## K37 (k) The IV_UNCOMPUTABLE waiver (R1345) and the base tables

- Settles: 8.2 T6 D2's waiver: 7 hand lines pass the D140 (iv) check unchecked because no base table is accepted.
- Blind reading B1 (seven lines, verdicts withheld), quoted: "In six of them the VA sits at the same slot in the base
  class's own retail table. Line 4 does not: there the base slot is pure." Tables it found independently, by storer
  shape and slot count: SwampSceneNode `??_7` 0x001EAFDC (9 slots; slots 6 and 8 hold 0x000946F7, slot 7 holds
  0x0011C7BC), BasicDoorMain `??_7` 0x001EF788 (29 slots; slot 28 holds 0x00138E4E), ActivatorMain `??_7` 0x001EF888
  (28 slots; slot 4 holds 0x001080C6, slot 13 holds 0x001083E6), FileHandler `??_7` 0x001CDC3C (14 slots; slots 0 and
  3 hold the pure-call stub). For 0x001080C6 and 0x001083E6 the declaring root (SwampScript) holds other VAs and the
  owning class holds these: the lines name the owning class, so they hold. Differences from the measuring run
  (inherited.md:59-92): none on any table VA or slot.
- The base tables the re-cut would pin: SwampSceneNode's passes class V today (a route row; it also turns
  `??_7CollidableCylinder` 0x001EAFAC to pass); ActivatorMain's passes after K36; BasicDoorMain's is refused
  `storer-unnamed` (its storer 0x00107C33 is site-corr and fails `callee-bytes-differ`): a hand line passes the
  replant but rests on that unaccepted storer; ZipFileHandler's own table is already accepted.
- With those pins 6 of the 7 lines become computable and hold (pin_hand:57, :62, :73, :98, :187, :188).
  `?Write@ZipFileHandler` (pin_hand:87, matched) stays uncomputable: its bullet cites MemoryFileHandler slot 0, the
  base slot is pure, and the VA is a 3-name fold of each class's own function. No pin fixes that; dropping the one
  citation from the bullet would (a bullet rewrite, not proposed here).
- Rule: none. Tool and task: T10 (the route rows and one hand line); the 7 list entries stay in pin_rows until its
  next change (Context: not planned). Control: none new (`pin-hand-iv-uncomputable` stands).
- Caught by: pin_rows' (iv) check for the lines that become computable; nothing for the BasicDoorMain table's hand
  line beyond B1's agreement.
- Options: pin SwampSceneNode's table by route and BasicDoorMain's by hand line (6 lines checked, 1 stays waived) /
  the route rows only (5 lines checked; pin_hand:98 and :87 stay waived) / leave the waiver as it is.
