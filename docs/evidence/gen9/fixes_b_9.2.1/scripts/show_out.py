import sys; sys.path.insert(0, sys.argv[1]); import msvc_fixtures as m
print("DEFAULT_OUT", m.DEFAULT_OUT.relative_to(m.REPO).as_posix())
