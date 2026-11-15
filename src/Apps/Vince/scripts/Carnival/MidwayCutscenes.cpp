// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScriptManager.h"

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class CutsceneDriver : public SwampScript {

    char field_4C[0x78 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(CutsceneDriver, 0x78);

class CarnivalEntranceCutscene : public CutsceneDriver {
public:
    CarnivalEntranceCutscene(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_78[0x90 - 0x78];        // 0x78 (not reached)
};
DECOMP_SIZE_ASSERT(CarnivalEntranceCutscene, 0x90);

// FUNCTION: USA 0x0003F927
// PROTOTYPE: PREVIEW 0x0042DDDA identical
SwampScript* CarnivalEntranceCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("Midway\\MidwayCutscenes.cpp", 17) CarnivalEntranceCutscene(node);
}

// FUNCTION: USA 0x0003F94E
CarnivalEntranceCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("CarnivalEntranceCutscene", creationFunc);
}
