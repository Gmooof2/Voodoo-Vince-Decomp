# 7.4 T8 storer-sibling probe (I147, D153; V7.4-K lines in docs/ops/validation.md "## 7.4 Probe")

Scratch probe of class V's `storer-sibling` refusals at HEAD a6ad6c02d (C0185 method on `tools/pin_rows.State`,
imported read-only; C0291, C0290, C0019, C0198). Code only: no game bytes; its outputs are names, VAs and counts (D46).

- probe.py `sets`: the refused set. Rowed = HEAD's 299 site-corr ??_7 rows retagged `+site-corr+vptr-store`
  corr-verified in a pin copy (V7.3-L4's copy), State.replant -> route-vptr reasons; unrowed = class_proofs_7.2
  result_v.txt's 111 publics planted as rows on HEAD's pins with 7.3 T16's 69 rows dropped. Reconciliation against
  V7.3-L2 (257) and symbols_pin.txt's T16 header (42); overlap by VA, class name, sibling-storer class; drift rows.
- probe.py `conds`: conditions a, a-scan, b, c, d (docstring), each replacing only the storer-sibling refusal in a
  copy of State.vptr_why (asserted equal to pin_rows' own reason on every row); per-table detail, storer and slot
  name evidence, ??_7FFlyController / ??_7FFlyControllerV3, sibling-pair table-name swaps (pin copies, replant)
  under each condition three ways: as pin_rows refuses them, with the earlier refusals set aside (V7.3-L5's
  layering), and the condition alone with the unplanted copy's storer names.
- probe.py `preflight`: candidates.compute() with SYMS_PIN on a per-condition pin copy (settled rowed tables
  retagged, settled unrowed planted) against HEAD: lane rows whose reloc check goes fail -> pass with no other
  failing check (C0185 "rows freed", combined.py's measure, computed fresh instead of from candidates.jsonl).

Running: copy this folder's probe.py to `.run/<phase>/t<n>/c<k>/` (same depth as this folder, so `parents[3]` is the
repo) and run `PY probe.py sets`, then `conds`, then `preflight` (preflight needs conds.txt; it says so). They write
pin copies and result files beside themselves; never run in place. A re-run at a later HEAD will differ.
