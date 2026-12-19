"""usage: import_opens.py <tooldir> <module>: lists non-.py/.pyc files opened while importing the module."""
import sys
opened = []
sys.addaudithook(lambda ev, a: opened.append(str(a[0])) if ev == "open" and isinstance(a[0], str) else None)
sys.path.insert(0, sys.argv[1])
__import__(sys.argv[2])
hits = sorted({p for p in opened if not p.endswith((".py", ".pyc")) and "site-packages" not in p and "Lib" not in p})
print("opened at import:", [p.split("Decompile")[-1] for p in hits])
print("local_paths.json read:", any("local_paths" in p for p in hits))
