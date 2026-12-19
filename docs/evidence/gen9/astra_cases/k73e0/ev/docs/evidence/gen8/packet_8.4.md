- K39 statics in .data's tail (the plan's "zero statics in .data") · 3 held rows: 0x000DF1C5, 0x000DF2B5
  (`_searchMe` 0x00238C20), 0x000FFE20 (`_g_CurrentFont` 0x00239964) · both lie past .data's raw end (VA 0x002039E0,
  raw 0x2165C, virtual 0x3E4AC), where the linker put `.bss`; B2: "each is a file-scope `static` pointer without
  a non-zero initializer in its unit" · class: stored-and-zero 0; by mechanism 4 D162 statics, 10 rows
  (held 3, never tried 7) · 14 source forms: each that lands in .data breaches D116 or D78; the plain form reaches
  100 and bytes and is refused only at relink.py:819 (LISTED) · scratch admit, 5 lines (our `.bss` at or past the
  raw end, within the virtual size): 2 real cases admitted, 5 planted wrong refused, HEAD's set 0 symbols on the new
  path; rows cleared 0 of 3: each then meets its co-referrer (C0520), and two units need a second change (grouping,
  unmeasured) · no rule amended · Caught by: relink digest, bytes, the plants · options: admit and grouping as a pair
