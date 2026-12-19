LOCK_TOOL = "tools/verifier_lock.py"
# Closure exemptions, a reference or `<file>: <reference>`. The two tools/ paths are self-test plants (gate.py plants
# them in scratch to prove the lock), no real file.
# tools/pin_rows.py names recut.py in a comment only; recut.py does not ship.
CLOSURE_EXEMPT = frozenset({"tools/_unlisted.py", "tools/ext/evil.py",
                            "tools/gate_controls.py: tools/hashlib.py",  # lock-shadow plant; owner moved in 5.4 T5
                            "tools/gate_controls.py: tools/zz_lane_unlisted.py",  # lane-proc-unlisted plant, 6.3 T10 (6.4 T16)
                            "tools/gate_controls.py: tools/multiprocessing.py",  # lock-shadow-audit-lazy plant, 6.6 T8 (6.6 T11)
                            "tools/gate_controls.py: tools/hashlib/__init__.py",  # lock-shadow-pkg plant, 7.5 T27 (7.5 T17)
                            "tools/gate_controls.py: tools/multiprocessing/__init__.py",  # lock-shadow-audit-lazy-pkg plant, 7.5 T27 (7.5 T17)
                            "tools/pin_rows.py: recut.py",  # 5.5 T14.c3
                            # 7.2 T3's private `--offpool` path: lazy import, unusable in the public tree (7.3 T21.c3)
                            "tools/pool_buckets.py: import offpool_census",
                            "tools/pool_buckets.py: tools/offpool_census.py",
                            "tools/pool_buckets.py: tools/flag_census.py",
                            # 8.3 T9's private --literal-content path (D161): lazy import, unusable in the public tree (8.3 T15)
                            "tools/name_sites.py: import literal_content",
                            "tools/name_sites.py: tools/literal_content.py",
                            "tools/name_sites_controls.py: literal_content.py"})
