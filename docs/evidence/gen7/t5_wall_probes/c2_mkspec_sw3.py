# scope-exit forms (T5.c2 scratch): return true after the if/else
import sys
call, out = sys.argv[1], sys.argv[2]
I = "        "
loop = ("for (std::vector<Critter*>::iterator it = targets.begin(); it != targets.end(); ++it)\n"
        "%s    (*it)->GetScript()->%s;\n")
cur_tail = (I + loop % (I, call) + I + "return true;\n    } else {")
new_tail = (I + loop % (I, call) + "    } else {")
els_old = (I + "if (p != 0) {\n" + I + "    p->GetScript()->%s;\n" + I + "    return true;\n" + I + "}\n    }\n    return false;\n}") % call
els_new = (I + "if (p == 0)\n" + I + "    return false;\n" + I + "p->GetScript()->%s;\n    }\n    return true;\n}") % call
els_new2 = (I + "if (p != 0) {\n" + I + "    p->GetScript()->%s;\n" + I + "    return true;\n" + I + "}\n" + I + "return false;\n    }\n    return true;\n}") % call
spec = {"sx": [(cur_tail, new_tail), (els_old, els_new)],
        "sx2": [(cur_tail, new_tail), (els_old, els_new2)]}
open(out, "w").write(repr(spec))
