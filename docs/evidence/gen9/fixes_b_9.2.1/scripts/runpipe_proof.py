"""Scratch proof for the RUN-PIPE proposal (T9.1.c3): peer_canary --cases over a given cases file and root.
usage: runpipe_proof.py <root> <cases.jsonl>
Runs the repo's tools/peer_canary.py cases_run with CASES swapped to <cases.jsonl> and --root <root> (the hook command
from the repo settings runs <root>/tools/peer_guard_shim.py -> <root>/tools/peer_guard.py). Then checks that every
case whose id starts with runpipe-bad got exactly the spec message on stderr. rc 0 only when the canary is rc 0 and
every message is exact."""
import importlib.util, json, sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[5]  # 9.2.1 T9.1.c7: moved from scratch; was parents[4]
MSG = ("peer_guard: tools/run.sh is piped (RUN-PIPE): the pipe replaces its exit code and can cut the exit=<n> line, "
       "so a failed run reads green. Run it unpiped; use --tail N or --grep PAT, or grep the log it names. "
       "To pipe inside the wrapped command: -- bash -c '<a | b>'.")

root, cases = sys.argv[1], Path(sys.argv[2]).resolve()
spec = importlib.util.spec_from_file_location("peer_canary", REPO / "tools" / "peer_canary.py")
pc = importlib.util.module_from_spec(spec)
spec.loader.exec_module(pc)
pc.CASES = cases
errs = {}
orig = pc.run_tool


def run_tool(bash, hooks, r, tool, stdin):
    rc, err, dec = orig(bash, hooks, r, tool, stdin)
    try:
        errs[json.loads(stdin)["tool_input"]["command"]] = err
    except Exception:
        pass
    return rc, err, dec


pc.run_tool = run_tool
sys.argv = ["peer_canary.py", "--cases", "--root", root]
rc = pc.main()
bad = [json.loads(ln) for ln in cases.read_text(encoding="utf-8").splitlines()
       if ln.strip() and json.loads(ln)["id"].startswith("runpipe-bad")]
def seen(cmd):  # the rendered command: equal, or (a {LABEL} placeholder) the same text after it
    return [v for k, v in errs.items() if k == cmd or "{" in cmd and k.endswith(cmd.split("}")[-1])]


exact = [c["id"] for c in bad if seen(c["input"]["command"]) and all(v == MSG for v in seen(c["input"]["command"]))]
print(f"runpipe message exact: {len(exact)} of {len(bad)}; missing {[c['id'] for c in bad if c['id'] not in exact]}")
sys.exit(0 if rc == 0 and len(exact) == len(bad) else 1)
