    raise Refuse(f"{LOCK_TOOL} at the commit has no `LISTED = tuple(sorted([...]))` of paths")


def plan_files(tree):
    """-> {out path: (mode, oid)}: listed blobs, then the overlay on top (it wins). Blob modes must be regular files.
    7.4 T6: an overlay `replaces` of a verifier_lock.LISTED path (LISTED read at the commit) refuses; `adds` may."""
    if ALLOWLIST not in tree:
        raise Refuse(f"{ALLOWLIST} absent at the commit")
    listed = listed_at(tree)
    listing = read_blobs([tree[ALLOWLIST][1]])[tree[ALLOWLIST][1]].decode("utf-8")
    plan = {p: tree[p] for p in select(tree, listing) | {r.split(': ')[-1] for r in CLOSURE_EXEMPT} if p in tree}
    seen = set()
    for path, entry in tree.items():
        if path.startswith(OVERLAY):
            rel = path[len(OVERLAY):]
            if denied(rel):
                raise Refuse(f"overlay: {rel} is under denylist entry {denied(rel)}")
            if rel not in OVERLAY_FILES:
                raise Refuse(f"overlay: {rel} is not in OVERLAY_FILES")
            kind = OVERLAY_FILES[rel][0]
            if kind == "adds" and rel in plan:
                raise Refuse(f"overlay: {rel} is 'adds' but collides with an allowlisted path")
            if kind == "replaces" and rel not in plan:
                raise Refuse(f"overlay: {rel} is 'replaces' but no allowlisted path is replaced (stale)")
            if kind == "replaces" and rel in listed:
                raise Refuse(f"overlay: {rel} is 'replaces' of a verifier_lock.LISTED path; a locked file ships as is")
            seen.add(rel)
            plan[rel] = entry
    missing = sorted(set(OVERLAY_FILES) - seen)
    if missing:
        raise Refuse(f"overlay: OVERLAY_FILES lists {', '.join(missing)}, absent at the commit")
    for path, (mode, _) in plan.items():
        if mode not in ("100644", "100755"):
