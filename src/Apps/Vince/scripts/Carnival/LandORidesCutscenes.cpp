// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScriptManager.h"

class VinceRidesChopperCutscene {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class KosmoAppearsLORCutscene {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class VinceListeningToKosmoLOR {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

// FUNCTION: USA 0x00051ED8
KosmoAppearsLORCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("KosmoAppearsLORCutscene", creationFunc);
}

// FUNCTION: USA 0x00051F14
VinceListeningToKosmoLOR::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceListeningToKosmoLOR", creationFunc);
}

// FUNCTION: USA 0x00051F50
VinceRidesChopperCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceRidesChopperCutscene", creationFunc);
}
