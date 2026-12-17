# 8.4 T11.c2: 0x000BD419 ModelResource::ModelResource, Fable Lever 1 (one reused by-ref stand-in: offset, BSP*, 0)
# int-to-pointer reuse: probe legal, keeping it needs a T12 ruling.
{
    "base": [],
    "reuse2": [
        ('                unsigned int offset = _gator->GetBones()[b].offsetBSP;',
         '                unsigned int offset = _gator->GetBones()[b].offsetBSP;\n'
         '                BSP* v0 = (BSP*)offset; // !FAKE: one reused stand-in for offset, the new BSP and 0'),
        ('                    _bsps.push_back(new ("SwampModelResource.cpp", 120) BSP((char*)_gator + offset, false));',
         '                    v0 = new ("SwampModelResource.cpp", 120) BSP((char*)_gator + (unsigned int)v0, false);\n'
         '                    _bsps.push_back(v0);'),
        ('                    _bsps.push_back(0);',
         '                    v0 = 0;\n'
         '                    _bsps.push_back(v0);')],
    "reuse1": [
        ('                unsigned int offset = _gator->GetBones()[b].offsetBSP;',
         '                unsigned int offset = _gator->GetBones()[b].offsetBSP;\n'
         '                BSP* v0 = (BSP*)offset; // !FAKE: one reused stand-in for offset, the new BSP and 0'),
        ('                    _bsps.push_back(new ("SwampModelResource.cpp", 120) BSP((char*)_gator + offset, false));',
         '                    v0 = new ("SwampModelResource.cpp", 120) BSP((char*)_gator + (unsigned int)v0, false);\n'
         '                    _bsps.push_back(v0);')],
    "reuse3": [
        ('                unsigned int offset = _gator->GetBones()[b].offsetBSP;',
         '                unsigned int offset = _gator->GetBones()[b].offsetBSP;\n'
         '                BSP* v0 = (BSP*)offset; // !FAKE: one reused stand-in for offset, the new BSP and 0'),
        ('                    _bsps.push_back(new ("SwampModelResource.cpp", 120) BSP((char*)_gator + offset, false));',
         '                    v0 = new ("SwampModelResource.cpp", 120) BSP((char*)_gator + (unsigned int)v0, false);\n'
         '                    _bsps.push_back(v0);'),
        ('                    _bsps.push_back(0);',
         '                    _bsps.push_back(v0 = 0);')],
    # reserve probes (Fable's 2): reuse2 left a slot permutation (v0/b/induction), not the else-arm store position
    "reuse2_noff": [
        ('                unsigned int offset = _gator->GetBones()[b].offsetBSP;\n                if (offset) {',
         '                BSP* v0 = (BSP*)_gator->GetBones()[b].offsetBSP; // !FAKE: one reused stand-in for offset, the new BSP and 0\n'
         '                if (v0) {'),
        ('                    _bsps.push_back(new ("SwampModelResource.cpp", 120) BSP((char*)_gator + offset, false));',
         '                    v0 = new ("SwampModelResource.cpp", 120) BSP((char*)_gator + (unsigned int)v0, false);\n'
         '                    _bsps.push_back(v0);'),
        ('                    _bsps.push_back(0);',
         '                    v0 = 0;\n'
         '                    _bsps.push_back(v0);')],
    "reuse2_outer": [
        ('            for (unsigned int b = 0; b < _gator->numBones; b++) {',
         '            BSP* v0; // !FAKE: one reused stand-in for offset, the new BSP and 0\n'
         '            for (unsigned int b = 0; b < _gator->numBones; b++) {'),
        ('                unsigned int offset = _gator->GetBones()[b].offsetBSP;',
         '                unsigned int offset = _gator->GetBones()[b].offsetBSP;\n'
         '                v0 = (BSP*)offset;'),
        ('                    _bsps.push_back(new ("SwampModelResource.cpp", 120) BSP((char*)_gator + offset, false));',
         '                    v0 = new ("SwampModelResource.cpp", 120) BSP((char*)_gator + (unsigned int)v0, false);\n'
         '                    _bsps.push_back(v0);'),
        ('                    _bsps.push_back(0);',
         '                    v0 = 0;\n'
         '                    _bsps.push_back(v0);')],
}
