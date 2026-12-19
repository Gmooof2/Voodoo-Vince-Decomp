// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScriptManager.h"

class DollThanksVinceCutscene {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

// FUNCTION: USA 0x00092451
DollThanksVinceCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DollThanksVinceCutscene", creationFunc);
}
