## The checks

- `PY tools/cited_ids.py`: exit 0, `dangling ids: 0`, `dangling citations: 0`, `next cookbook id held by: none`.
- `wc -l rules/INDEX.md cookbook/INDEX.md`: 192 and 378 (the plan's drafting figure for rules was 188). Both under
  the 400 cap; the cookbook is over the 375 demote line.
- Cookbook demote: `PY docs/evidence/gen8/tidy_8.2_leave_set.py <out>` under M44's line (rules/M44.md, R1343):
  `live 369 candidates 1 stay 368`. The one candidate is C0259. Stayers by strongest keeper: Gen 7 summary 48, the
  rest held by Gen 8 summaries, generated docs/matching reports, docs/ops or matching pages, src comments, tools,
  config, rules, the plan and the card. So M44 as written lets the index reach 377 lines, not the plan's "under
  360" (19 rows). OPEN: see "Open" below.
