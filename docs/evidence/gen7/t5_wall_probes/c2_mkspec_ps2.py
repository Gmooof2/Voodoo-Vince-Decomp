import sys
out = sys.argv[1]
decl = "    ResourceHandle<SoundResource> sh = g_swamp->_soundManager->Load(name);\n"
spec = {"cref": [(decl, "    const ResourceHandle<SoundResource>& sh = g_swamp->_soundManager->Load(name);\n")],
        "copy": [(decl, "    ResourceHandle<SoundResource> sh(g_swamp->_soundManager->Load(name));\n")]}
open(out, "w").write(repr(spec))
