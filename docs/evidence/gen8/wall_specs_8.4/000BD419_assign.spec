# 8.4 T11.c2: 0x000BD419 ModelResource::ModelResource, Opus Lever 1 (assigned, not initialised, by-ref local)
{
    "base": [],
    "assign": [(
        '                    _bsps.push_back(new ("SwampModelResource.cpp", 120) BSP((char*)_gator + offset, false));',
        '                    BSP* bsp; // !FAKE: assigned, not initialised: its slot life starts at the store\n'
        '                    bsp = new ("SwampModelResource.cpp", 120) BSP((char*)_gator + offset, false);\n'
        '                    _bsps.push_back(bsp);')],
    "assignarg": [(
        '                    _bsps.push_back(new ("SwampModelResource.cpp", 120) BSP((char*)_gator + offset, false));',
        '                    BSP* bsp; // !FAKE: assigned, not initialised: its slot life starts at the store\n'
        '                    _bsps.push_back(bsp = new ("SwampModelResource.cpp", 120) BSP((char*)_gator + offset, false));')],
}
