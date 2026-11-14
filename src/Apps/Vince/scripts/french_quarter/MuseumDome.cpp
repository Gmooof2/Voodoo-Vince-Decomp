// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScriptManager.h"

class DoorDomeMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

// FUNCTION: USA 0x0008A936
DoorDomeMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DoorDomeMain", creationFunc);
}
