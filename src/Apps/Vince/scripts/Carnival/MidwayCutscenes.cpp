// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScriptManager.h"

class CarnivalEntranceCutscene {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

// FUNCTION: USA 0x0003F94E
CarnivalEntranceCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("CarnivalEntranceCutscene", creationFunc);
}
