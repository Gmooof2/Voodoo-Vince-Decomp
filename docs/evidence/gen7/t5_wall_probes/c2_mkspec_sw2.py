# Extra NotifyTarget/ActivateTarget forms (T5.c2 scratch): whole multi-branch replaced.
import sys
call, out = sys.argv[1], sys.argv[2]
I = "        "
head = (I + "CritterManager* p = pManager;\n" + I + "std::vector<Critter*> targets;\n"
        + I + "p->FindAllMatching(targets, _target, _node->GetZone());\n")
loop = ("for (std::vector<Critter*>::iterator it = targets.begin(); it != targets.end(); ++it)\n"
        "%s    (*it)->GetScript()->%s;\n")
cur = (head + I + "if (targets.empty())\n" + I + "    return false;\n" + I + loop % (I, call) + I + "return true;\n")
def v(body):
    return [(cur, body)]
spec = {
  # result variable, single return inside the branch
  "res": v(I + "bool result = false;\n" + head + I + "if (!targets.empty()) {\n" + I + "    " + loop % (I + "    ", call)
           + I + "    result = true;\n" + I + "}\n" + I + "return result;\n"),
  # size()==0 test
  "size0": v(head + I + "if (targets.size() == 0)\n" + I + "    return false;\n" + I + loop % (I, call) + I + "return true;\n"),
  # begin()==end() test
  "begeq": v(head + I + "if (targets.begin() == targets.end())\n" + I + "    return false;\n" + I + loop % (I, call) + I + "return true;\n"),
  # inner block for the vector, return true after the block (scope exit)
  "blk": v(I + "{\n" + head.replace(I, I + "    ") + I + "    if (targets.empty())\n" + I + "        return false;\n"
           + I + "    " + loop % (I + "    ", call) + I + "}\n" + I + "return true;\n"),
  # inner block + result variable outside it
  "blkres": v(I + "bool result = false;\n" + I + "{\n" + head.replace(I, I + "    ") + I + "    if (!targets.empty()) {\n"
           + I + "        " + loop % (I + "        ", call) + I + "        result = true;\n" + I + "    }\n" + I + "}\n" + I + "return result;\n"),
  # loop guarded by size>0, no early return
  "sizegt": v(head + I + "if (targets.size() > 0) {\n" + I + "    " + loop % (I + "    ", call) + I + "    return true;\n" + I + "}\n" + I + "return false;\n"),
}
open(out, "w").write(repr(spec))
