# Wall class lever specs (8.4 T11)

One probe_form spec per lever per row: `<VA>_<lever>.spec` (dict literal, `"base"` first; n/a rows hold only base,
reason in the header). Results per class: results_register.md, results_stack.md, results_x87.md, results_schedule.md.
Method: cookbook C0551; classes: ../wall_classes_8.4.md (RULE v2). Probe outputs stay in .run/ (D46).

## Levers by class (thinker source: ../wall_classes_8.4.md "Thinker round")
- register choice (0x0002A9F6, 0x000406CC): tu_all, bodies (trial 1), dup, eqform (2A9F6); split, split_kill (406CC).
- stack layout (0x000BD419): assign, shared, reuse.
- x87 order (0x000DE552): ref1, deadinit, scalar.
- schedule/block layout (0x000D1A27): failfirst, keepfirst, adjacent.
- inlining: no lever (no exemplar run under RULE v2). build failed (6): no lever (C2676 tooling, not a class).

## For T12 (packet K41)
Matched forms that need a ruling (not landed):
- 0x0002A9F6 HannahMain::TimerEvent: `dup_head_else` (0002A9F6_dup.spec): duplicated null-arm call written as the
  else of `if (script)`; match_one 100 + bytes (ledger T11.1). Not on CONVENTIONS §4. A yes also frees 0x0002A4ED
  (its D162 statics are shared with TimerEvent, pool_notes 0x0002A4ED). C0550.
Tried, need-ruling forms that did not match: 0x000BD419 `reuse` (int-to-pointer stand-in; frame 0x30, 3-slot
permutation left); 0x000406CC `split_kill` (dead store; equal to base).
Barred, not tried (rule, rows):
- D117 new helper: 0x000406CC refarg, chk, outp (Fable).
- D78 invented type: 0x000406CC box (Fable).
- D78 diagnostics (never kept): 0x000406CC ones3; 0x0002A9F6 ctl_drop_null (Fable), CreateSound `true`->`false` (Opus).
- D78 callee bodies not in matched code: 0x0002A9F6 bodies trials 2-3 (GetScript 0x00017B2F, Fetch) (Opus).
- D116/D117 `__forceinline` operators: 0x000DE552, 0x000DE0F6 (named as rejected by both thinkers; not a lever).

## M41 extension draft (I156; for T12)
M41's cause list gains `schedule/block layout` (already in the list) as the mechanical catch-all, and the class of a
wall note is assigned mechanically by RULE v2 (../wall_classes_8.4.md:12-14) from probe_form's rows: x87 order,
register choice, stack layout, schedule/block layout, inlining (ordered call-target lists differ), with `merged tail`
and `rule wall` as recorded-cause refinements only and `build failed` as a tooling flag, never a class. Each wall note
records its class and the levers tried (`8.4 T11: class <c>; levers tried: ...`). A class lever is tried on a sibling
only where the sibling's draft has the lever's source shape (C0551); residual class alone predicted no transfer in 8.4
(0 of ~28 siblings).
