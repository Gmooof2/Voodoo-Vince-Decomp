import sys; sys.path.insert(0, sys.argv[1]); import audit_public as m
print("SELFTEST_DIR", m.SELFTEST_DIR.relative_to(m.REPO).as_posix())
