// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScript.h"
#include "Libs/Swamp/include/Swamp.h"
#include "Apps/Vince/core/CritterManager.h"

struct Vector3;

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class AnimCam;     // NAME: proto-pdb:default.pdb
class FireFlyNode; // NAME: proto-pdb:default.pdb

class Locator { // NAME: proto-pdb:default.pdb
public:
    const Vector3& GetLocation() const { return _pos; }
    const Vector3& GetBasisVector(int i) const { return _basis[i]; }

    Vector3 _pos;                      // 0x00
    Quaternion _rot;                   // 0x0C
    Vector3 _basis[3];                 // 0x1C
    char field_40[0x48 - 0x40];        // 0x40 (_zone, _script; not reached)
};
DECOMP_SIZE_ASSERT(Locator, 0x48);

class LocatorManager { // NAME: proto-pdb:default.pdb
public:
    Locator* Find(const SwampString& s) const;
};
extern LocatorManager* g_locatorManager; // NAME: proto-pdb:default.pdb

class CutsceneDriver : public SwampScript {
protected:
    virtual void AnimationFinished(unsigned int);                  // vtable+0x64
    virtual void AnimationTrigger(unsigned int, const SwampString&, float, float, unsigned int); // vtable+0x68
    virtual void Init();                                           // vtable+0x6C
    virtual void Cleanup();                                        // vtable+0x70
    virtual void SetState(int);                                    // vtable+0x74
    AnimCam* NewCamera(const SwampString&);

    char field_4C[0x54 - 0x4C];        // 0x4C (not reached)
    int _state;                        // 0x54
    char field_58[0x78 - 0x58];        // 0x58 (not reached)
};
DECOMP_SIZE_ASSERT(CutsceneDriver, 0x78);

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

enum {
    MESSAGE_VINCEDIED = 0x2
};

class BasicDoorMain : public CritterMain {
public:
    enum State {
        STATE_CLOSED = 0x0,
        STATE_OPEN = 0x1
    };
    enum Message {
        MESSAGE_OPEN_INSTANT = 0x16
    };

    virtual void Message(SwampScript* source, int message, void* data);
    virtual void Load(const BeepTDF& tdf);

    char field_BC[0x110 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(BasicDoorMain, 0x110);

class DoorEntranceMain : public BasicDoorMain {
public:
    DoorEntranceMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void Load(const BeepTDF& tdf);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DoorEntranceMain, 0x110);

// FUNCTION: USA 0x00088BC9
// PROTOTYPE: PREVIEW 0x00474797 identical
void DoorEntranceMain::Message(SwampScript* source, int message, void* data)
{
    if (message == MESSAGE_VINCEDIED) {
        BasicDoorMain::Message(this, MESSAGE_OPEN_INSTANT, 0);
        return;
    }
    BasicDoorMain::Message(source, message, data);
}

// FUNCTION: USA 0x00088BE2
// PROTOTYPE: PREVIEW 0x004747B0 identical
void DoorEntranceMain::Load(const BeepTDF& tdf)
{
    BasicDoorMain::Load(tdf);
    SetState(STATE_OPEN);
}

class VinceMeetsDinoCutscene : public CutsceneDriver {
public:
    VinceMeetsDinoCutscene(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_78[0x9C - 0x78];        // 0x78 (not reached)
};
DECOMP_SIZE_ASSERT(VinceMeetsDinoCutscene, 0x9C);

class VinceBeatsDinoCutscene : public CutsceneDriver {
public:
    VinceBeatsDinoCutscene(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_LFLASH = 0x0,
        TIMER_STARTVINCELIGHTNING = 0x1,
        TIMER_KILLVINCELIGHTNING = 0x2
    };
    enum States { // NAME: proto-pdb:default.pdb
        STATE_V_ZAP = 0x0,
        STATE_FLOORCOLLAPSE = 0x1,
        STATE_D_DIE = 0x2,
        STATE_V_CELEBRATE = 0x3,
        STATE_LAST = 0x4
    };
    virtual void SetState(int state);                              // vtable+0x74

    Vince* _vince;                     // 0x78
    Critter* _dino;                    // 0x7C
    Critter* _zapHat;                  // 0x80
    Critter* _floorChunk;              // 0x84
    FireFlyNode* _lightning;           // 0x88
    FireFlyNode* _vinceLightning;      // 0x8C
    bool _wasWhammyReady;              // 0x90
};
DECOMP_SIZE_ASSERT(VinceBeatsDinoCutscene, 0x94);

// FUNCTION: USA 0x00089EE2
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: bytes equal (va_dis obj: no difference, 74 relocs, 0 masked; gate bytes pass) but objdiff 63.19: the
// delinked target has only a LAB_ label at the next function 0x0008A264 (TimerEvent by its body), so the target
// extent runs to 0x0008A475 (C0418, C0085); needs a row-end func pin at 0x0008A264 and a re-cut
void VinceBeatsDinoCutscene::SetState(int state)
{
    switch (state) {
    case STATE_V_ZAP:
        NewCamera("camera_11");
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_attack_zaphat"), false, false);
        _zapHat->StartAnimation(g_swamp->GetAnimationManager().Load("zaphat_attack"), false, false);
        RegisterTimerEvent(TIMER_STARTVINCELIGHTNING, 0.5f, false);
        RegisterTimerEvent(TIMER_KILLVINCELIGHTNING, 2.0f, false);
        RegisterTimerEvent(TIMER_LFLASH, 1.0f, false);
        break;
    case STATE_FLOORCOLLAPSE:
        NewCamera("camera_12");
        _dino->StartAnimation(g_swamp->GetAnimationManager().Load("dinoboss_death"), false, false);
        _floorChunk->StartAnimation(g_swamp->GetAnimationManager().Load("dinofloorchunk_collapse"), false, false);
        break;
    case STATE_D_DIE:
        NewCamera("camera_13");
        _zapHat->SetOption(SwampSceneNode::DontDraw, true, false);
        _vince->ShowHairPins(true);
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_idle01"), true, false);
        _dino->StartAnimation(g_swamp->GetAnimationManager().Load("dinoboss_deathB"), false, false);
        pManager->NotifyMatchingCritters("terra", this, 0x14, 0);
        break;
    case STATE_V_CELEBRATE: {
        NewCamera("camera_14");
        Locator* l = g_locatorManager->Find("locator_vinceCutScene");
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_dinoBossDeath"), false, false);
        _vince->SetWorldPosition(l->GetLocation());
        _vince->SetFacing(l->GetBasisVector(2));
        break;
    }
    }
    _state = state;
}
#endif

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x0008A4FF
SwampScript* VinceMeetsDinoCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("museum\\DinoCutscenes.cpp", 59) VinceMeetsDinoCutscene(node);
}

// FUNCTION: USA 0x0008A526
SwampScript* VinceBeatsDinoCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("museum\\DinoCutscenes.cpp", 338) VinceBeatsDinoCutscene(node);
}

// FUNCTION: USA 0x0008A5B2
SwampScript* DoorEntranceMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("museum\\DinoCutscenes.cpp", 21) DoorEntranceMain(node);
}

// FUNCTION: USA 0x0008A5D9
DoorEntranceMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DoorEntranceMain", creationFunc);
}

// FUNCTION: USA 0x0008A615
VinceMeetsDinoCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceMeetsDinoCutscene", creationFunc);
}

// FUNCTION: USA 0x0008A651
VinceBeatsDinoCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceBeatsDinoCutscene", creationFunc);
}
