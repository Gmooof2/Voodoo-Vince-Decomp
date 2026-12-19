
def closure_gaps(plan, tree, data):
    """-> sorted `<file>: <reference>` for every import or file reference the shipped tree does not hold."""
    shipped = set(plan)
    at_rev = {p.rsplit("/", 1)[-1] for p in tree if p.startswith("tools/")}
    in_tools = {p.rsplit("/", 1)[-1] for p in shipped if p.startswith("tools/")}
    third = required_modules(data["requirements.txt"].decode("utf-8")) if "requirements.txt" in plan else set()
    gaps = set()

    def check_ref(owner, ref):
        ref = ref.lstrip("./")
        comps = ref.split("/")
        if "tools" in comps:
            ref = "/".join(comps[comps.index("tools"):])
            gap = ref not in shipped
        else:
            gap = comps[-1] in at_rev and ref not in shipped and comps[-1] not in in_tools
        if gap and ref not in CLOSURE_EXEMPT and f"{owner}: {ref}" not in CLOSURE_EXEMPT:
            gaps.add(f"{owner}: {ref}")

    for path in sorted(shipped):
