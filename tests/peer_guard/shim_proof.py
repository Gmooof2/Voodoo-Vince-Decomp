"""Shim run-time fallback proof (6.1 T13.1, R722 item 2; moved from scratch in 6.1 T11): a RuntimeError planted in the
guard's check() never locks out (LKG decides, else ask on writes, Read 0), deliberate refusals are never retried,
SendMessage `*` refused; run through the settings launcher command (C0162). peer_canary.py probes only load failures.
Usage: PY tests/peer_guard/shim_proof.py [STAGE]  (STAGE = a root holding tools/peer_guard.py, peer_guard_shim.py and
config/peer_local.json + local_paths.json; default the repo). Scratch: .run/<phase>/shim_proof (deleted after).
Prints one PASS/FAIL line per probe (labels only), then `proof: F failed`; exit 0 when all 18 pass."""
import json, os, re, shutil, subprocess, sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
STAGE = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else REPO


def _phase_run_dir():  # as tools/byte_compare._phase_run_dir: .run/<phase> of the open plan, else .run
    plan = os.path.join(REPO, "phase-ends", "current", "PHASE_PLAN.md")
    if os.path.isfile(plan):
        for line in open(plan, encoding="utf-8"):
            m = re.match(r"# Phase (\S+)", line)
            if m:
                return os.path.join(REPO, ".run", m.group(1))
    return os.path.join(REPO, ".run")


SCR = os.path.join(_phase_run_dir(), "shim_proof", "root")
BASH = json.load(open(os.path.join(REPO, ".claude", "pa.json"), encoding="utf-8"))["bash"]
CMD = next(h["command"] for m in json.load(open(os.path.join(REPO, ".claude", "settings.json"), encoding="utf-8"))["hooks"]["PreToolUse"]
           for h in m["hooks"] if "peer_guard_shim.py" in h["command"])
GOOD = open(os.path.join(STAGE, "tools", "peer_guard.py"), encoding="utf-8").read()
ANCHOR = "def check(tool, inp, cwd=None):\n"
assert ANCHOR in GOOD
PLANTED = GOOD.replace(ANCHOR, ANCHOR + "    raise RuntimeError(\"planted T13.1 probe\")\n")
PC = json.load(open(os.path.join(STAGE, "config", "peer_local.json"), encoding="utf-8"))["labels"]["ROOT-PC"]
fails = 0


def root(guard, lkg, cfg=True):
    shutil.rmtree(SCR, ignore_errors=True)
    os.makedirs(os.path.join(SCR, "tools"))
    os.makedirs(os.path.join(SCR, "config"))
    shutil.copyfile(os.path.join(STAGE, "tools", "peer_guard_shim.py"), os.path.join(SCR, "tools", "peer_guard_shim.py"))
    open(os.path.join(SCR, "tools", "peer_guard.py"), "w", encoding="utf-8").write(guard)
    for f in ("peer_local.json", "local_paths.json") if cfg else ("local_paths.json",):
        shutil.copyfile(os.path.join(STAGE, "config", f), os.path.join(SCR, "config", f))
    if lkg is not None:
        os.makedirs(os.path.join(SCR, ".run", "peer_guard_lkg"))
        open(os.path.join(SCR, ".run", "peer_guard_lkg", "peer_guard.py"), "w", encoding="utf-8").write(lkg)


def ev(tool, inp):
    return json.dumps({"hook_event_name": "PreToolUse", "tool_name": tool, "tool_input": inp, "cwd": REPO}).encode()


def probe(name, data, want_rc, want_ask, direct=False):
    global fails
    env = dict(os.environ, CLAUDE_PROJECT_DIR=SCR, PEER_GUARD_SEND_LOG=os.path.join(os.path.dirname(SCR), "send.log"))
    argv = [sys.executable, "-I", "-X", "utf8", os.path.join(SCR, "tools", "peer_guard.py")] if direct else [BASH, "-c", CMD]
    p = subprocess.run(argv, input=data, capture_output=True, env=env)
    out = p.stdout.decode("utf-8", "replace").strip()
    ask = '"permissionDecision": "ask"' in out
    ok = p.returncode == want_rc and ask == want_ask and (want_ask or not out)
    fails += not ok
    print(f"{'PASS' if ok else 'FAIL'} {name}: rc {p.returncode} want {want_rc}, ask {ask} want {want_ask}")


READ_PC = ev("Read", {"file_path": PC + "/probe.txt"})
READ_OWN = ev("Read", {"file_path": REPO + "/README.md"})
EDIT_OWN = ev("Edit", {"file_path": REPO + "/README.md", "old_string": "a", "new_string": "b"})
BASH_LS = ev("Bash", {"command": "ls"})
STAR = ev("SendMessage", {"to": "*", "message": "probe", "summary": "probe"})

root(PLANTED, GOOD)
probe("planted+good-lkg: Read ROOT-PC = 2 via LKG", READ_PC, 2, False)
probe("planted+good-lkg: Read repo = 0", READ_OWN, 0, False)
probe("planted+good-lkg: Bash ls = 0", BASH_LS, 0, False)
root(PLANTED, None)
probe("planted+no-lkg: Edit = ask", EDIT_OWN, 0, True)
probe("planted+no-lkg: Bash = ask", BASH_LS, 0, True)
probe("planted+no-lkg: Read = 0 silent", READ_OWN, 0, False)
probe("planted direct (SHIM False): Read = 2", READ_OWN, 2, False, direct=True)
probe("planted direct (SHIM False): Bash = 2", BASH_LS, 2, False, direct=True)
root(PLANTED, PLANTED)
probe("planted+planted-lkg: Edit = ask", EDIT_OWN, 0, True)
probe("planted+planted-lkg: Bash = ask", BASH_LS, 0, True)
probe("planted+planted-lkg: Read = 0 silent", READ_OWN, 0, False)
root(GOOD, None, cfg=False)
probe("good, no peer_local.json: Read = 2", READ_OWN, 2, False)
probe("good, no peer_local.json: Bash = 2", BASH_LS, 2, False)
root(GOOD, GOOD, cfg=False)
probe("good+good-lkg, no peer_local.json: Read = 2 (not retried)", READ_OWN, 2, False)
root(GOOD, None)
probe("good: Read ROOT-PC = 2", READ_PC, 2, False)
probe("good: SendMessage * = 2", STAR, 2, False)
probe("good: Read repo = 0", READ_OWN, 0, False)
root(PLANTED, None)
probe("planted: SendMessage * = 2 (send path)", STAR, 2, False)
shutil.rmtree(os.path.dirname(SCR), ignore_errors=True)
print(f"proof: {fails} failed")
sys.exit(1 if fails else 0)
