# Partner usage baseline, 8.5 (2026-12-17)
Baseline for rules M47-M50 (R8.5-009 classifies the stops). Re-run after Gen 9's first phases to compare.
- `PY partner_turns.py <~/.claude/projects/J--Projects-Voodoo-Vince-Decompile> <since>`: partner requests by turn trigger (rough regex).
- `PY ctx_audit.py <same dir> <since>`: per-agent start/peak context and first-turn breakdown.
Baseline (since 2026-12-10, per request, dedup by message id): all agents mean 107k; partner 147k (1,181 requests
in 7 days, ~7% of all-agent context tokens); experts 102k; coders 116k; planner 125k; thinker 129k; retrievers 18-32k.
BFM-decomp 3.0 (PA3 wiki Real-life-numbers, 2026-12-09): all 120k, partner 107k, coders 128k, experts 117k.
