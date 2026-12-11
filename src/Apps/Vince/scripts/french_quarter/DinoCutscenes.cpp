// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScript.h"
#include "Libs/Swamp/include/Swamp.h"
#include "Apps/Vince/core/CritterManager.h"

struct Vector3;

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class AnimCam { // NAME: proto-pdb:default.pdb
public:
    static AnimCam* SwitchTo(const SwampString&, float, bool, float);
    static void Return(float);
};

class FireFlyNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};

class GameCam { // NAME: proto-pdb:default.pdb
};

class VinceCam : public GameCam { // NAME: proto-pdb:default.pdb
public:
    void CopyCamera(GameCam*);
};

class CameraManager { // NAME: proto-pdb:default.pdb
public:
    GameCam* Find(const SwampString& s) const;
    GameCam* GetCurCam() const { return Find(_curCamName); }

    char field_0[0xC];                 // 0x00 (_cameras; not reached)
    SwampString _curCamName;           // 0x0C
};
extern CameraManager* g_CameraManager; // NAME: proto-pdb:default.pdb

class RegionTrigger : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};

class RegionManager { // NAME: proto-pdb:default.pdb
public:
    RegionTrigger* Find(const SwampString&);
};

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
public:
    static void SetStream(const SwampString&, bool);
protected:

    AnimCam* _cam;                     // 0x4C
    bool _cancelled;                   // 0x50
    bool _autostop;                    // 0x51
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
protected:
    virtual void Cleanup();                                        // vtable+0x70

    Vince* _vince;                     // 0x78
    Critter* _dino;                    // 0x7C
    Critter* _door;                    // 0x80
    GatorNode* _kosmo;                 // 0x84
    FireFlyNode* _lightning0;          // 0x88
    FireFlyNode* _lightning1;          // 0x8C
    FireFlyNode* _lightning2;          // 0x90
    FireFlyNode* _lightning3;          // 0x94
    bool _wasWhammyReady;              // 0x98
};
DECOMP_SIZE_ASSERT(VinceMeetsDinoCutscene, 0x9C);

// 7.1 T11.c2: objdiff 11.40, bytes match: the delinked target ran on past 0x00088FE6 (only a LAB_ label, C0418);
// 7.2 T7.c4 un-guarded: row-end pin boundary_00088FE6 landed (7.2 T1)
// FUNCTION: USA 0x00088DB1
void VinceMeetsDinoCutscene::Cleanup()
{
    CutsceneDriver::Cleanup();
    if (!_cancelled) {
        AnimCam::SwitchTo("camera_15", 0.0f, false, 0.0f);
        // !FAKE: c2 register allocation; neutral stand-in local; retail keeps the found camera in edi across the string cleanup
        VinceCam* v0 = (VinceCam*)g_CameraManager->Find("vincecam");
        v0->CopyCamera(g_CameraManager->GetCurCam());
        AnimCam::Return(1.0f);
    } else {
        AnimCam::Return(0.0f);
    }
    // !FAKE: c2 register allocation; neutral stand-in local; retail keeps the locator in edi across the string cleanup
    Locator* v1 = g_locatorManager->Find("locator_vinceA");
    _vince->PopScript();
    _vince->SetOption(SwampSceneNode::DontDraw, false, false);
    _vince->SetWorldPosition(v1->GetLocation());
    _vince->SetFacing(v1->GetBasisVector(2));
    _vince->SetVelocity(Vector3(0.0f, 0.0f, 0.0f));
    _vince->SetWhammyReady(_wasWhammyReady);
    _dino->PopScript();
    _kosmo->Invalidate();
    if (_lightning0)
        _lightning0->Invalidate();
    if (_lightning1)
        _lightning1->Invalidate();
    if (_lightning2)
        _lightning2->Invalidate();
    if (_lightning3)
        _lightning3->Invalidate();
    RegionTrigger* region = g_swamp->GetRegionManager().Find("museumstartbattle");
    region->GetScript()->EnteringRegion(0);
    SetStream("vinceBeatsDinoCutscene", false);
    _vince->PlayHint("charmaine_q_bos_01", "");
    InvalidateScript();
}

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
