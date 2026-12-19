# Astra review ho-k43d7

model gpt-6.3-astra · effort high · seconds 7.4 · tokens: input 19237, cached_input 0, output 209, reasoning_output 13 · tool_items 0 · agree exit 3 (0 same, 1 different, 3 need)

## Astra answer

```json
{"verdict":"Gap: the private module can reach the public tree; run the fix task","confidence":"high","decisive":{"where":"docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:11","quote":"    plan = {p: tree[p] for p in select(tree, listing) | {r.split(': ')[-1] for r in CLOSURE_EXEMPT} if p in tree}"},"why":"plan_files unions allowlisted paths with the suffixes of CLOSURE_EXEMPT entries. The exemption at ev/tools/export_public.py:18 yields tools/literal_content.py, placing the private module in the export plan whenever present in the commit tree, despite its absence from the allowlist. This creates a D46 leak path and qualifies for a locked review: yes fix task under D149.","need":""}
```

## Reader answer

```json
{
 "verdict": "Gap: the private module can reach the public tree; run the fix task",
 "confidence": "high",
 "decisive": {
  "where": "docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:11",
  "quote": "    plan = {p: tree[p] for p in select(tree, listing) | {r.split(': ')[-1] for r in CLOSURE_EXEMPT} if p in tree}"
 },
 "why": "plan_files does not only use CLOSURE_EXEMPT to silence closure reports: it unions the reference part of every exempt entry into the shipped plan.\n\"tools/name_sites.py: tools/literal_content.py\".split(': ')[-1] is \"tools/literal_content.py\", so if that private module is tracked at the exported commit it is added to plan and ships.\nThe allowlist does not list it; the denylist check (denied()) runs only on overlay paths, and the later loop shown checks only blob modes, so nothing in the evidence removes it.\nThat is a D46 leak path in a locked export tool, which D149 says is fixed in a locked review: yes task with a control that first does not fail on the unfixed tree.",
 "need": "docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:33-60"
}
```

## Brief

````markdown
# QUESTION

Gate review item (e): export_public.py exempts `tools/name_sites.py: import literal_content` and two related references from its closure check (CLOSURE_EXEMPT). tools/literal_content.py is a private module that must never reach the public tree (D46). Decide whether this exemption is a gap that needs a locked fix task for export_public.py, or not a gap.

# RULES

## D46

Keep game-derived bytes out of every tracked or published artifact from commit one; there is no private-repository exemption

## D149

The gate review runs in a generation's validation phase only when that generation changed the gate, scoped to what changed since the last review, from `docs/ops/gate_review.md` (the re-running expert refreshes its lines and counts first). The deep-thinker reads the brief's M28 spans and at least one other blind reader runs beside it; none sees another's findings. No gate or locked-file fix lands between them. One merged stop gives every finding a verdict. Only a finding that could let wrong bytes count, make the count wrong, leak game bytes (D46) or change locked code unreviewed is fixed, in a locked `review: yes` task (one per locked tool the brief names, D141) with a control first shown DID NOT FAIL on the unfixed tree, then failing as expected. Every other finding goes on an accepted-limits list the developer rules on at the stop. No leftover phase.

# EVIDENCE

## docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:1-19

docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:1: LOCK_TOOL = "tools/verifier_lock.py"
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:2: # Closure exemptions, a reference or `<file>: <reference>`. The two tools/ paths are self-test plants (gate.py plants
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:3: # them in scratch to prove the lock), no real file.
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:4: # tools/pin_rows.py names recut.py in a comment only; recut.py does not ship.
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:5: CLOSURE_EXEMPT = frozenset({"tools/_unlisted.py", "tools/ext/evil.py",
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:6:                             "tools/gate_controls.py: tools/hashlib.py",  # lock-shadow plant; owner moved in 5.4 T5
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:7:                             "tools/gate_controls.py: tools/zz_lane_unlisted.py",  # lane-proc-unlisted plant, 6.3 T10 (6.4 T16)
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:8:                             "tools/gate_controls.py: tools/multiprocessing.py",  # lock-shadow-audit-lazy plant, 6.6 T8 (6.6 T11)
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:9:                             "tools/gate_controls.py: tools/hashlib/__init__.py",  # lock-shadow-pkg plant, 7.5 T27 (7.5 T17)
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:10:                             "tools/gate_controls.py: tools/multiprocessing/__init__.py",  # lock-shadow-audit-lazy-pkg plant, 7.5 T27 (7.5 T17)
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:11:                             "tools/pin_rows.py: recut.py",  # 5.5 T14.c3
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:12:                             # 7.2 T3's private `--offpool` path: lazy import, unusable in the public tree (7.3 T21.c3)
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:13:                             "tools/pool_buckets.py: import offpool_census",
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:14:                             "tools/pool_buckets.py: tools/offpool_census.py",
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:15:                             "tools/pool_buckets.py: tools/flag_census.py",
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:16:                             # 8.3 T9's private --literal-content path (D161): lazy import, unusable in the public tree (8.3 T15)
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:17:                             "tools/name_sites.py: import literal_content",
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:18:                             "tools/name_sites.py: tools/literal_content.py",
docs/evidence/gen9/astra_cases/k43d7/ev/tools/export_public.py:19:                             "tools/name_sites_controls.py: literal_content.py"})

## docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:1-33

docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:1:     raise Refuse(f"{LOCK_TOOL} at the commit has no `LISTED = tuple(sorted([...]))` of paths")
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:2: 
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:3: 
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:4: def plan_files(tree):
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:5:     """-> {out path: (mode, oid)}: listed blobs, then the overlay on top (it wins). Blob modes must be regular files.
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:6:     7.4 T6: an overlay `replaces` of a verifier_lock.LISTED path (LISTED read at the commit) refuses; `adds` may."""
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:7:     if ALLOWLIST not in tree:
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:8:         raise Refuse(f"{ALLOWLIST} absent at the commit")
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:9:     listed = listed_at(tree)
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:10:     listing = read_blobs([tree[ALLOWLIST][1]])[tree[ALLOWLIST][1]].decode("utf-8")
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:11:     plan = {p: tree[p] for p in select(tree, listing) | {r.split(': ')[-1] for r in CLOSURE_EXEMPT} if p in tree}
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:12:     seen = set()
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:13:     for path, entry in tree.items():
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:14:         if path.startswith(OVERLAY):
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:15:             rel = path[len(OVERLAY):]
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:16:             if denied(rel):
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:17:                 raise Refuse(f"overlay: {rel} is under denylist entry {denied(rel)}")
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:18:             if rel not in OVERLAY_FILES:
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:19:                 raise Refuse(f"overlay: {rel} is not in OVERLAY_FILES")
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:20:             kind = OVERLAY_FILES[rel][0]
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:21:             if kind == "adds" and rel in plan:
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:22:                 raise Refuse(f"overlay: {rel} is 'adds' but collides with an allowlisted path")
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:23:             if kind == "replaces" and rel not in plan:
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:24:                 raise Refuse(f"overlay: {rel} is 'replaces' but no allowlisted path is replaced (stale)")
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:25:             if kind == "replaces" and rel in listed:
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:26:                 raise Refuse(f"overlay: {rel} is 'replaces' of a verifier_lock.LISTED path; a locked file ships as is")
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:27:             seen.add(rel)
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:28:             plan[rel] = entry
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:29:     missing = sorted(set(OVERLAY_FILES) - seen)
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:30:     if missing:
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:31:         raise Refuse(f"overlay: OVERLAY_FILES lists {', '.join(missing)}, absent at the commit")
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:32:     for path, (mode, _) in plan.items():
docs/evidence/gen9/astra_cases/k43d7/ev/2/tools/export_public.py:33:         if mode not in ("100644", "100755"):

## docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:1-21

docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:1: 
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:2: def closure_gaps(plan, tree, data):
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:3:     """-> sorted `<file>: <reference>` for every import or file reference the shipped tree does not hold."""
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:4:     shipped = set(plan)
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:5:     at_rev = {p.rsplit("/", 1)[-1] for p in tree if p.startswith("tools/")}
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:6:     in_tools = {p.rsplit("/", 1)[-1] for p in shipped if p.startswith("tools/")}
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:7:     third = required_modules(data["requirements.txt"].decode("utf-8")) if "requirements.txt" in plan else set()
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:8:     gaps = set()
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:9: 
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:10:     def check_ref(owner, ref):
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:11:         ref = ref.lstrip("./")
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:12:         comps = ref.split("/")
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:13:         if "tools" in comps:
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:14:             ref = "/".join(comps[comps.index("tools"):])
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:15:             gap = ref not in shipped
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:16:         else:
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:17:             gap = comps[-1] in at_rev and ref not in shipped and comps[-1] not in in_tools
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:18:         if gap and ref not in CLOSURE_EXEMPT and f"{owner}: {ref}" not in CLOSURE_EXEMPT:
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:19:             gaps.add(f"{owner}: {ref}")
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:20: 
docs/evidence/gen9/astra_cases/k43d7/ev/3/tools/export_public.py:21:     for path in sorted(shipped):

## docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:1-63

docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:1: requirements.txt
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:2: githooks/pre-commit
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:3: githooks/pre-push
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:4: src/
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:5: tests/
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:6: cookbook/
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:7: docs/evidence/
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:8: docs/matching/
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:9: docs/progress.md
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:10: docs/function_map.md
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:11: docs/function_map.svg
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:12: docs/results.md
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:13: docs/process.md
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:14: rules/
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:15: 
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:16: # config: everything tracked but the two accept lists (overlay). verifier.sha256 is re-pinned by the tool.
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:17: config/check.retail_xbe.sha
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:18: config/compiler_pin.toml
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:19: config/delink_cut.sha256
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:20: config/gap_functions.toml
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:21: config/inputs.manifest.jsonl
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:22: config/inputs.manifest.sha1
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:23: config/local_paths.example.json
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:24: config/matched_set.toml
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:25: config/objdiff_cli.sha256
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:26: config/pin_accepted.txt
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:27: config/pin_hand.txt
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:28: config/provenance_accepted.txt
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:29: config/retail/symbols.txt
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:30: config/retail/symbols_pin.txt
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:31: config/retail/units.toml
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:32: config/toolchain.sha256
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:33: config/units_text.txt
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:34: config/verifier.sha256
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:35: 
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:36: # tools: gate closure (verifier_lock LISTED)
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:37: tools/annotations.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:38: tools/audit_public.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:39: tools/build.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:40: tools/byte_compare.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:41: tools/check_env.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:42: tools/coff_info.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:43: tools/gate.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:44: tools/gate_controls.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:45: tools/matched_set.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:46: tools/msvc71.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:47: tools/pdb_info.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:48: tools/pdb_types.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:49: tools/pe_info.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:50: tools/pin_rows.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:51: tools/provenance_lint.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:52: tools/relink.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:53: tools/verifier_lock.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:54: tools/vv_inputs.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:55: tools/xbe_info.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:56: tools/xbe_write.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:57: # tools: producers and setup
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:58: tools/run.sh
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:59: tools/manifest.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:60: tools/proto_map.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:61: tools/dup_report.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:62: tools/delink.py
docs/evidence/gen9/astra_cases/k43d7/ev/export/allowlist.txt:63: tools/timing.py

## docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:1-21

docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:1: tools/xdk_report.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:2: tools/candidates.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:3: tools/name_sites.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:4: tools/name_sites_controls.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:5: tools/symbol_statuses.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:6: tools/units_seed.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:7: tools/units_seed_controls.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:8: tools/progress.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:9: tools/function_map.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:10: tools/xbe_pristine.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:11: # tools: matching and readability
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:12: tools/match_one.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:13: tools/pool_buckets.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:14: tools/pool_sizing.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:15: tools/family_census.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:16: tools/gen_creationfunc.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:17: tools/compiler_pin.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:18: tools/msvc_fixtures.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:19: tools/readability_census.py
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:20: # tools: read-only box probe, optional, no setup step
docs/evidence/gen9/astra_cases/k43d7/ev/2/export/allowlist.txt:21: tools/xbdm_probe.py

# OPTIONS

- Not a gap: the exemption only silences a closure report; no fix task
- Gap: the private module can reach the public tree; run the fix task

# ANSWER

{
  "type": "object",
  "additionalProperties": false,
  "required": [
    "verdict",
    "confidence",
    "decisive",
    "why",
    "need"
  ],
  "properties": {
    "verdict": {
      "type": "string",
      "enum": [
        "Not a gap: the exemption only silences a closure report; no fix task",
        "Gap: the private module can reach the public tree; run the fix task"
      ]
    },
    "confidence": {
      "type": "string",
      "enum": [
        "low",
        "medium",
        "high"
      ]
    },
    "decisive": {
      "type": "object",
      "additionalProperties": false,
      "required": [
        "where",
        "quote"
      ],
      "properties": {
        "where": {
          "type": "string"
        },
        "quote": {
          "type": "string"
        }
      }
    },
    "why": {
      "type": "string"
    },
    "need": {
      "type": "string"
    }
  }
}

Answer only from this brief: do not read files or run commands. Reply with JSON only, matching the schema above. `verdict` is one of the OPTIONS. `decisive.where` is `path:N` of one EVIDENCE line and `decisive.quote` is that line's text after the `path:N: ` prefix. `why` is at most 10 lines. `need` is "" or one `path:A-B` you would need to see to answer.
````
