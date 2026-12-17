"""Replay 8.5 T9's two new recut_proof refusals on the re-cut commits since b1deca593 (V8.5-G8 G2, G3; D149/D151).

Usage: PY docs/evidence/gen8/recut_proof_replay_8.5.py <repo>
For each commit touching config/delink_cut.sha256 after b1deca593 (oldest first): when its config/recut_proof.json is
a proof (no `rebind`) whose delink_cut_sha256 == sha256 of that commit's delink_cut.sha256 blob, prints
  G2 (tool-staged / tool-changed): the proof's tools shas == sha256 of the parent's TOOLS blobs and no TOOLS path in
     the commit's diff;
  G3 (pins-pre-not-cut): pins_pre_sha256 == sha256 of config/retail/symbols_pin.txt at the last delink_cut.sha256
     commit before it;
each `admit` or `refuse`; else `no proof (review landing)`. Prints hashes and paths only (D46); writes nothing.
"""
import hashlib
import json
import subprocess
import sys

BASE = "b1deca593"
DC = "config/delink_cut.sha256"
PROOF = "config/recut_proof.json"
PINS = "config/retail/symbols_pin.txt"
TOOLS = ("tools/recut_cmp.py", "tools/recut_proof.py")


def main(argv):
    if len(argv) != 1:
        print(__doc__)
        return 2
    repo = argv[0]

    def git(*a):
        r = subprocess.run(["git", "-C", repo, *a], capture_output=True, stdin=subprocess.DEVNULL)
        return r.stdout if r.returncode == 0 else None

    def sha(b):
        return hashlib.sha256(b).hexdigest() if b is not None else None

    log = git("log", "--reverse", "--format=%H", f"{BASE}..HEAD", "--", DC)
    if log is None:
        print("replay: git log failed")
        return 2
    for c in log.decode().split():
        try:
            proof = json.loads(git("show", f"{c}:{PROOF}") or b"")
        except ValueError:
            proof = None
        if not isinstance(proof, dict) or "rebind" in proof or proof.get("delink_cut_sha256") != sha(
                git("show", f"{c}:{DC}")):
            print(f"{c[:9]}: no proof (review landing)")
            continue
        diff = (git("diff-tree", "--no-commit-id", "--name-only", "-r", c) or b"").decode().split()
        parent = {t: sha(git("show", f"{c}^:{t}")) for t in TOOLS}
        bad_sha = sorted(t for t in TOOLS if (proof.get("tools") or {}).get(t) != parent[t])
        in_diff = sorted(set(diff) & set(TOOLS))
        g2 = "admit" if not bad_sha and not in_diff else "refuse"
        last = (git("log", "-1", "--format=%H", f"{c}^", "--", DC) or b"").decode().strip()
        cut = sha(git("show", f"{last}:{PINS}")) if last else None
        g3 = "admit" if cut is not None and proof.get("pins_pre_sha256") == cut else "refuse"
        print(f"{c[:9]}: G2 {g2} (tools != parent {bad_sha or 'none'}; tools in diff {in_diff or 'none'}); "
              f"G3 {g3} (pins_pre {str(proof.get('pins_pre_sha256'))[:12]} vs {PINS} at {last[:9] or 'none'} "
              f"{str(cut)[:12]})")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
