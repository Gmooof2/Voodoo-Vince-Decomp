// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"
#include "Libs/Swamp/include/SwampScriptManager.h"

struct Vector3;

class CritterMain : public SwampScript {
public:
    virtual ~CritterMain();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class SteamRollerMain : public CritterMain {
public:
    SteamRollerMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(SteamRollerMain, 0xBC);

class PowerIconMain : public CritterMain {

    char field_BC[0xD8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(PowerIconMain, 0xD8);

class RewardPowerIconMain : public PowerIconMain {
};
DECOMP_SIZE_ASSERT(RewardPowerIconMain, 0xD8);

class RewardReggiePrimoMain : public RewardPowerIconMain {
public:
    RewardReggiePrimoMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(RewardReggiePrimoMain, 0xD8);

class CutsceneDriver : public SwampScript {
public:
    virtual void AnimationFinished(unsigned int id);               // vtable+0x64
    virtual void AnimationTrigger(unsigned int id, const SwampString& name, float value, float prev, unsigned int bone); // vtable+0x68

protected:
    virtual void Init();                                           // vtable+0x6C
    virtual void Cleanup();                                        // vtable+0x70
public:
    virtual void SetState(int);                                    // vtable+0x74

protected:
    void StateTransition(unsigned int id, int lastState);

public:
    char field_4C[0x78 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(CutsceneDriver, 0x78);

class ReggiePrimoDieCutscene : public CutsceneDriver {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
    ReggiePrimoDieCutscene(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_78[0x9C - 0x78];        // 0x78 (not reached)
};
DECOMP_SIZE_ASSERT(ReggiePrimoDieCutscene, 0x9C);

class VinceSteamrollerCutscene : public CutsceneDriver {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
    enum States {
        STATE_POURGAS = 0x0,
        // 0x1..0xA: not used in this unit's bodies
        STATE_LAST = 0xB
    };
    virtual void AnimationFinished(unsigned int id);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_78[0x94 - 0x78];        // 0x78 (_vince .. _wasWhammyReady; not reached)
public:
    VinceSteamrollerCutscene(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VinceSteamrollerCutscene, 0x94);

// FUNCTION: USA 0x00081F59
// PROTOTYPE: PREVIEW 0x0046DE18 identical
void VinceSteamrollerCutscene::AnimationFinished(unsigned int id)
{
    StateTransition(id, STATE_LAST);
}

// FUNCTION: USA 0x00081FA8
// PROTOTYPE: PREVIEW 0x0046DEAD identical
SwampScript* SteamRollerMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("mainstreet\\ReggiePrimoCutscenes.cpp", 18) SteamRollerMain(node);
}

// FUNCTION: USA 0x00081FE7
// PROTOTYPE: PREVIEW 0x0046DEEC identical
SwampScript* RewardReggiePrimoMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("mainstreet\\ReggiePrimoCutscenes.cpp", 75) RewardReggiePrimoMain(node);
}

// FUNCTION: USA 0x00083CA9
// PROTOTYPE: PREVIEW 0x0046FB4F identical
SwampScript* ReggiePrimoDieCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("mainstreet\\ReggiePrimoCutscenes.cpp", 87) ReggiePrimoDieCutscene(node);
}

class WallBlockingSquareMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

// FUNCTION: USA 0x00083CD0
SwampScript* VinceSteamrollerCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("mainstreet\\ReggiePrimoCutscenes.cpp", 359) VinceSteamrollerCutscene(node);
}

// FUNCTION: USA 0x00083D83
SteamRollerMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("SteamRollerMain", creationFunc);
}

// FUNCTION: USA 0x00083E48
WallBlockingSquareMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WallBlockingSquareMain", creationFunc);
}

// FUNCTION: USA 0x00083E84
RewardReggiePrimoMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("RewardReggiePrimoMain", creationFunc);
}

// FUNCTION: USA 0x00083EC0
ReggiePrimoDieCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ReggiePrimoDieCutscene", creationFunc);
}

// FUNCTION: USA 0x00083EFC
VinceSteamrollerCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceSteamrollerCutscene", creationFunc);
}
