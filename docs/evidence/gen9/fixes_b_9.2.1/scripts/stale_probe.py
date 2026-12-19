"""T9.1.c5 scratch, read-only: HEAD's recut_proof.json tool hashes vs the committed tools (expect stale)."""
import json, sys
sys.path.insert(0, "tools")
import recut_proof as rp
p = json.loads(rp.git("show", f"HEAD:{rp.PROOF}"))
print({t: p["tools"][t] == rp.file_sha(t) for t in rp.TOOLS}, "tools_changed:", rp.tools_changed())
