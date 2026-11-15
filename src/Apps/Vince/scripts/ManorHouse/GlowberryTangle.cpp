// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScriptManager.h"

class LevelScript : public SwampScript {
public:
    bool _isZone;                      // 0x4C
    bool _inRegion;                    // 0x4D
    char field_50[0x64 - 0x50];        // 0x50
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

class GlowberryTangleRegionMain : public LevelScript {
public:
    GlowberryTangleRegionMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(GlowberryTangleRegionMain, 0x64);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

// FUNCTION: USA 0x0009D47B
SwampScript* GlowberryTangleRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("GlowberryTangle\\GlowberryTangle.cpp", 16) GlowberryTangleRegionMain(node);
}

// FUNCTION: USA 0x0009D49F
GlowberryTangleRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("GlowberryTangleRegionMain", creationFunc);
}
