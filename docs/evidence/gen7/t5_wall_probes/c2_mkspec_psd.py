# PlaySound diagnostics (T5.c2 scratch; evidence only, not draft forms)
import sys
out = sys.argv[1]
decl = "    ResourceHandle<SoundResource> sh = g_swamp->_soundManager->Load(name);\n"
call = "PlaySound(sh, name, flags, parent, bAttach, minDist3D, maxDist3D);\n"
glob = "extern ResourceHandle<SoundResource> g_diag_sh;\nvoid SoundManager::PlaySound(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& name, unsigned int flags, SwampSceneNode* parent, bool bAttach"
spec = {
 # dA: inner call no longer takes &sh (only Load's return slot escapes)
 "dA": [("void SoundManager::PlaySound(const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& name, unsigned int flags, SwampSceneNode* parent, bool bAttach", glob),
        (call, call.replace("(sh,", "(g_diag_sh,"))],
 # dC: no hidden return pointer; sh filled by a plain store, inner call still takes &sh
 "dC": [(decl, "    ResourceHandle<SoundResource> sh;\n    sh._Resource = (SoundResource*)g_swamp->_soundManager;\n")],
}
open(out, "w").write(repr(spec))
spec2 = {"dAC": spec["dA"] + spec["dC"],
 # dN: GetScript call replaced by a non-call read (no call between test and dtor)
 "dN": [("parent->GetScript()", "parent->_diag"), ("    SwampScript* GetScript() const;\n", "    SwampScript* GetScript() const;\n    void* _diag;\n")]}
open(out, "w").write(repr(spec2))
