- K41 the duplicated else arm · 0x0002A9F6 HannahMain::TimerEvent (333 B) · the call the later else arm makes for
  a null script is written again as the else of the null test; behaviour unchanged; byte-equal at HEAD (probe `no
  difference`; ledger T11.1) · retail has one such call: the duplicate is compiler steering, not seen in retail ·
  not on CONVENTIONS §4 (dummy locals, temporaries, reordered statements, casts, split expressions) · precedent
  landed in 8.4 T11 without a ruling: 0x000D1A27 (duplicated zero stores, redundant test, `!FAKE: c2 block layout`)
  · a yes frees 0x0002A9F6 and lifts 0x0002A4ED's co-referrer wall (undrafted) · adds one helper, ScriptGuard, absent from the PDB
  (D78, D117 met); D116's list does not name it · Caught by: the gate's bytes · options: add "duplicated statement,
  behaviour-neutral, only in a function that then matches" to §4 (both rows) / decline and re-guard 0x000D1A27
