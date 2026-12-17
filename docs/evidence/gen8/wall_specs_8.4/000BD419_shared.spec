# 8.4 T11.c2: 0x000BD419 ModelResource::ModelResource, Opus Lever 2 (one assigned local for both arms)
{
    "base": [],
    "shared": [
        ('                unsigned int offset = _gator->GetBones()[b].offsetBSP;',
         '                unsigned int offset = _gator->GetBones()[b].offsetBSP;\n'
         '                BSP* bsp; // !FAKE: one assigned local for both arms'),
        ('                    _bsps.push_back(new ("SwampModelResource.cpp", 120) BSP((char*)_gator + offset, false));',
         '                    bsp = new ("SwampModelResource.cpp", 120) BSP((char*)_gator + offset, false);\n'
         '                    _bsps.push_back(bsp);'),
        ('                    _bsps.push_back(0);',
         '                    bsp = 0;\n'
         '                    _bsps.push_back(bsp);')],
    "shared_inl": [
        ('                unsigned int offset = _gator->GetBones()[b].offsetBSP;',
         '                unsigned int offset = _gator->GetBones()[b].offsetBSP;\n'
         '                BSP* bsp; // !FAKE: one assigned local for both arms'),
        ('                    _bsps.push_back(new ("SwampModelResource.cpp", 120) BSP((char*)_gator + offset, false));',
         '                    bsp = new ("SwampModelResource.cpp", 120) BSP((char*)_gator + offset, false);\n'
         '                    _bsps.push_back(bsp);'),
        ('                    _bsps.push_back(0);',
         '                    _bsps.push_back(bsp = 0);')],
    "shared_top": [
        ('                unsigned int offset = _gator->GetBones()[b].offsetBSP;',
         '                BSP* bsp; // !FAKE: one assigned local for both arms\n'
         '                unsigned int offset = _gator->GetBones()[b].offsetBSP;'),
        ('                    _bsps.push_back(new ("SwampModelResource.cpp", 120) BSP((char*)_gator + offset, false));',
         '                    bsp = new ("SwampModelResource.cpp", 120) BSP((char*)_gator + offset, false);\n'
         '                    _bsps.push_back(bsp);'),
        ('                    _bsps.push_back(0);',
         '                    bsp = 0;\n'
         '                    _bsps.push_back(bsp);')],
}
