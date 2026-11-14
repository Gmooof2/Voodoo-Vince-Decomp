// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScriptManager.h"

class GlowberryTangleRegionMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

// FUNCTION: USA 0x0009D49F
GlowberryTangleRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("GlowberryTangleRegionMain", creationFunc);
}
