## 4. `!FAKE` marker (D66, D33) and the forbidden list (D116, was D79)
- Spelling, on the line above the construct: `// !FAKE: <compiler pass>; <instrument>; <reason>`.
  pass = what cl 13.10 does that the construct steers (c1xx front end, c2 register allocation, c2 block layout,
  inliner, EH state); instrument = the source construct used (dummy local, temporary, reordered statement, cast,
  split expression); reason = the evidence (the attempt, the before/after `match_one` lines).
