# Builds 2x2 specs for NotifyTarget / ActivateTarget (T5.c2 scratch)
import sys
call = sys.argv[1]   # e.g. "Message(this, message, 0)" or "Activate()"
out = sys.argv[2]
cur = ("        if (targets.empty())\n            return false;\n"
       "        for (std::vector<Critter*>::iterator it = targets.begin(); it != targets.end(); ++it)\n"
       "            (*it)->GetScript()->%s;\n        return true;\n" % call)
a1 = ("        if (!targets.empty()) {\n"
      "            for (std::vector<Critter*>::iterator it = targets.begin(); it != targets.end(); ++it)\n"
      "                (*it)->GetScript()->%s;\n            return true;\n        }\n        return false;\n" % call)
decl = "        std::vector<Critter*> targets;\n"
top_old = "{\n    if (_target.empty())\n        return false;\n"
top_new = "{\n    std::vector<Critter*> targets;\n    if (_target.empty())\n        return false;\n"
spec = {
    "A0B0": [],
    "A1B0": [(cur, a1)],
    "A0B1": [(decl, ""), (top_old, top_new)],
    "A1B1": [(cur, a1), (decl, ""), (top_old, top_new)],
}
open(out, "w").write(repr(spec))
