// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScriptManager.h"

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class CutsceneDriver : public SwampScript {

    char field_4C[0x78 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(CutsceneDriver, 0x78);

class DollGivesMissionCutscene : public CutsceneDriver {
public:
    DollGivesMissionCutscene(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_78[0x88 - 0x78];        // 0x78 (not reached)
};
DECOMP_SIZE_ASSERT(DollGivesMissionCutscene, 0x88);

class DollThanksVinceCutscene {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

// FUNCTION: USA 0x000923C4
// PROTOTYPE: PREVIEW 0x0047DA2C identical
SwampScript* DollGivesMissionCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("CaptainsRoom\\CaptainsRoomCutscenes.cpp", 19) DollGivesMissionCutscene(node);
}

// FUNCTION: USA 0x00092415
DollGivesMissionCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DollGivesMissionCutscene", creationFunc);
}

// FUNCTION: USA 0x00092451
DollThanksVinceCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DollThanksVinceCutscene", creationFunc);
}
