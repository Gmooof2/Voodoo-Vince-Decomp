# PlaySound forms (T5.c2 scratch)
import sys
out = sys.argv[1]
decl = "    ResourceHandle<SoundResource> sh = g_swamp->_soundManager->Load(name);\n"
cond = ("    if (sh._Resource || (parent && bAttach && parent->GetScript() && (flags & 0x20)))\n"
        "        PlaySound(sh, name, flags, parent, bAttach, minDist3D, maxDist3D);\n")
call = "PlaySound(sh, name, flags, parent, bAttach, minDist3D, maxDist3D);\n"
spec = {
 "const": [(decl, decl.replace("    Resource", "    const Resource"))],
 "elseif": [(cond, "    if (sh._Resource)\n        " + call + "    else if (parent && bAttach && parent->GetScript() && (flags & 0x20))\n        " + call)],
 "early": [(cond, "    if (!sh._Resource && !(parent && bAttach && parent->GetScript() && (flags & 0x20)))\n        return;\n    " + call)],
 "nested": [(cond, "    if (!sh._Resource) {\n        if (!parent || !bAttach || !parent->GetScript() || !(flags & 0x20))\n            return;\n    }\n    " + call)],
 "blk": [(decl + cond, "    {\n    " + decl + "    " + cond.replace("\n        P", "\n            P") + "    }\n")],
 "boolv": [(cond, "    bool play = sh._Resource != 0 || (parent && bAttach && parent->GetScript() && (flags & 0x20));\n    if (play)\n        " + call)],
}
open(out, "w").write(repr(spec))
