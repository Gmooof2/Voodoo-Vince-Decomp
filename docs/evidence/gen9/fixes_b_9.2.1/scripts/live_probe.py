"""T9.1.c5 scratch, read-only: (1) recut.review_refused on the live plan; (2) recut_proof.binding called before a cut as
recut.precut_refused calls it (R2), on the live tree: its head-proof-stale filter and the full reason list."""
import sys
sys.path.insert(0, "tools")
import recut, recut_proof as rp
for t in sys.argv[1:]:
    print(f"review_refused({t!r}) -> {recut.review_refused(t)!r}")
wdc, hdc = (rp.REPO / rp.DC).read_bytes(), rp.git("show", f"HEAD:{rp.DC}")
hp = rp.git("show", f"HEAD:{rp.PROOF}")
why = rp.binding([], wdc, hdc, hp, None, ())
print(f"working DC == HEAD DC: {wdc.replace(b'\r\n', b'\n') == hdc}; HEAD proof present: {hp is not None}")
print(f"binding([], ...) reasons {len(why)}: {[w.split(':')[0] for w in why]}")
print(f"R2 head-proof-stale filter: {[w for w in why if w.startswith('head-proof-stale')]}")
