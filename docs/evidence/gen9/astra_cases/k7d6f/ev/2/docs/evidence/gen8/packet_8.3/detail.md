    (slot 13), 0x0002C057 `?TimerEvent@DockSubMain` (slot 5; its prototype slot target holds 3 publics, a fold), 0x0011FFDC `?Message@MondoMoleMain` (slot 13, and call 1
    of 5 in GateMoleMain::Message).
  - Caller-correspondence lines: 0x0005FD07 `?QueuePopup@PopupManager` (call 4 of 5 in GateMoleMain::Message; 2
    differing instructions of 46; callee-pop passes), 0x001030F8 `?_Buy@?$vector@USlot@LevelLoader...` (the only
    retail call, from LevelLoader's ctor; the prototype callee is a fold of two names and the Slot name is chosen by
    the caller's class, not by bytes).
  - 0x0011FFDC and 0x0005FD07 are R1350's two FUN_ targets: naming them closes 8.2 T9 D1's waiver at the re-cut.
- No name has evidence, 5: 0x00071473 (a prototype fold of 2 names, under 7.4 K16's hold), .data 0x0021EE68 (no
  public), 0x000AAC14 (creationFunc of a retail-only class, D78), 0x0001B125 (a fold of 5 names, 14-byte body),
  0x000E1418 (already named; needs the cut-body-merged fix, not a pin). The 2 ActivatorMain keys are K36.
- Rows freed at pin level: 0 (0x00105D47 passes the reloc check and keeps its note; the cut rows show only after a
  re-cut). The value is the re-cut's clean proof and the rows behind the retired notes.
- Rule: none new (D140 for the slot lines). Tool and task: T10 writes the lines with the re-cut. Control: none new.
- Caught by: pin_rows' hand checks and the (iv) check for the 5 slot lines; nothing for the 2 caller lines beyond
  the bullet naming the VA; the gate's bytes when each function is matched.
- Options: all 7 / the 5 slot lines and 0x0005FD07, holding `_Buy` (its name rests on the caller's class) / a blind
  reading of the 2 caller lines first (C0178; none was run: Context names none for this item) / none.
