- Marks every match-only construct the original author would not have written (D66: dummy locals, volatile locals).
  A `!FAKE` names a lever; it is never a cookbook reference (D33).
- Forbidden, `!FAKE` or not (D116, was D79; Halo 2 "Do not" list): `__declspec(noinline)`, `__forceinline` or any attribute the
  original lacks; `#pragma` inside a function body (`#pragma optimize` included); `volatile` on a global; global address
  or offset tricks; volatile function pointers; `__asm`/`_asm` (also refused by the gate's `asm` verdict); per-function
  flags (build.py has none: a unit has one `opt`).
