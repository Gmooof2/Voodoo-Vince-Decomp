## K34 (h) Walls whose need is a ruling

- AsyncFileHandler ReadAsync 0x00037213, WriteAsync 0x00037237 (inherited.md:94-119): retail bodies end `ret 12`,
  and so does the base FileHandler body at slots 11 and 12 (0x00017E4D); the PDB names carry 4 arguments (16 bytes)
  and the prototype bodies end `ret 16`; the held callers 0x000371D5 and 0x000371F4 push 3. The retail interface
  lost an argument after the prototype. No pin row exists at either VA.
  - Options: (a) keep held: nothing written; (b) pin the PDB names: refused by the callee-pop hold-check
    (naming_levers.py:1536-1537, C0387), and it frees no matched row; (c) declare the 3-argument retail form in
    source: no PDB name exists for it (7.4 T19 declined, D78), and the names would no longer be the PDB's (D108).
  - Rows: no option frees a row alone (the 16 wall-vtable-relink rows citing these VAs need other pins too).
  - Caught by: (a) nothing needed; (b) the hold-check; (c) nothing: it would be an invented signature.
