// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"
#include "Libs/Swamp/include/Swamp.h"

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;

struct Vector3 { // NAME: proto-pdb:default.pdb
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};

struct Quaternion { // NAME: proto-pdb:default.pdb
    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};

class SwampSceneNode {
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const struct AABox& GetBounds() const;                 // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
    unsigned int GetZone() const;
    void SetScript(const SwampString&);
    const Quaternion& GetRotation() const { return _Rotation; }
    const SwampString& GetName() const { return _Name; }

    char field_4[0x8 - 0x4];           // 0x04 (_Type; not reached)
    SwampString _Name;                 // 0x08
    SwampSceneNode* _Parent;           // 0x24
    char field_28[0x40 - 0x28];        // 0x28 (not reached)
    Quaternion _Rotation;              // 0x40
};

// GatorNode base CollidableCylinder : ... : SwampSceneNode, all at 0x0; not modelled
class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);

    char field_50[0x200 - 0x50];       // 0x50 (not reached)
};

class Critter : public GatorNode {
public:
    float _MaxSpeed;                   // 0x200
    float _CurSpeed;                   // 0x204
};

class CarriedObject : public Critter {
public:
    char field_208[0x2E9 - 0x208];     // 0x208
    bool _wearable;                    // 0x2E9 proto 0x2D9
};

class Vince : public Critter {
public:
    bool IsOnFire() const;
    void PlayHint(const SwampString&, const SwampString&);
    CarriedObject* GetCarriedObject() const { return _carriedObject; }

    char field_208[0x300 - 0x208];     // 0x208
    CarriedObject* _carriedObject;     // 0x300 proto 0x2F0
};

class CritterManager {
public:
    Critter* Find(const SwampString&);
    Vince* GetVince() const { return _vinceCache; }
    Critter* Create(const SwampString& name, const SwampString& scriptname, const char* species, ResourceHandle<ModelResource> mh, const Vector3& loc, const Quaternion& orient, unsigned int zone);

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager;

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString& name, unsigned int flags, SwampSceneNode* parent, bool bAttach, float minDist3D, float maxDist3D);
};

class AnimCam {
public:
    static void Return(float delay);
};

class SwampScript {
public:
    enum CollisionType {
        HorizontalCollision = 0,
        VerticalCollision = 1
    };
    virtual ~SwampScript();                                        // vtable+0x00
    virtual bool TestActivate() const;                             // vtable+0x04
    virtual void Activate();                                       // vtable+0x08
    virtual void Deactivate();                                     // vtable+0x0C
    virtual void FrameTick();                                      // vtable+0x10
    virtual void TimerEvent(unsigned int);                         // vtable+0x14
    virtual void AnimationFinished();                              // vtable+0x18
    virtual void SecondaryAnimationFinished();                     // vtable+0x1C
    virtual void AnimationInterrupted();                           // vtable+0x20
    virtual void SecondaryAnimationInterrupted();                  // vtable+0x24
    virtual void AnimationTrigger(const SwampString&, float, float, unsigned int); // vtable+0x28
    virtual bool LosingControl(const SwampString&);                // vtable+0x2C
    virtual void GainingControl(SwampScript*);                     // vtable+0x30
    virtual void Message(SwampScript*, int, void*);                // vtable+0x34
    virtual void EnteringRegion(SwampSceneNode*);                  // vtable+0x38
    virtual void LeavingRegion(SwampSceneNode*);                   // vtable+0x3C
    virtual void SoundFinished(const SwampString&);                // vtable+0x40
    virtual void SoundStreamerFinished(const SwampString&);        // vtable+0x44
    virtual void MovieFinished(const SwampString&);                // vtable+0x48
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x4C
    virtual void HitBy(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x50
    virtual void Load(const BeepTDF&);                             // vtable+0x54
    virtual SwampString Save();                                    // vtable+0x58
    virtual void SetNode(SwampSceneNode*);                         // vtable+0x5C
    virtual void InvalidateScript();                               // vtable+0x60
    void UnregisterTimerEvent(unsigned int);
    void RegisterTimerEvent(unsigned int, float, bool);

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript {
public:
    CritterMain(SwampSceneNode* node);
    virtual ~CritterMain();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
protected:
    virtual void SetState(int);                                    // vtable+0x6C
public:
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);
    virtual void Load(const BeepTDF&);
    virtual SwampString Save();

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class CrossBowMain : public CritterMain {
public:
    CrossBowMain(SwampSceneNode* node);
    virtual bool TestActivate() const;
    virtual void Activate();
    virtual void Message(SwampScript* source, int message, void* data);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

public:
    char _id;                          // 0xBC
    float _currentPitch;               // 0xC0
    SwampString _activator;            // 0xC4
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(CrossBowMain, 0xE0);

class CarriedObjectMain : public CritterMain {
public:
    enum States {
        STATE_IDLE = 0
    };
    enum Messages {
        MESSAGE_PICKUP = 0x14
    };
    virtual void Message(SwampScript*, int, void*);

    ResourceHandle<AnimationResource> _animCarry; // 0xBC
    char field_C0[0xF8 - 0xC0];        // 0xC0 (not reached)
};
DECOMP_SIZE_ASSERT(CarriedObjectMain, 0xF8);

class DynamiteMain : public CarriedObjectMain {
public:
    enum States {
        STATE_DROPPING = 3
    };
    virtual void AnimationFinished();
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void HitBy(CollisionType type, SwampSceneNode* critterHitBy, const Ptr<CollisionResultObject>& cr);
private:
    void Kerboom();
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    DynamiteMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DynamiteMain, 0xF8);

class VinceFlying : public CritterMain {
public:
    virtual void AnimationFinished();

    char field_BC[0x140 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(VinceFlying, 0x140);

class VinceCrossBow : public VinceFlying {
public:
    enum States {
        STATE_GETTINGON = 4,
        STATE_AIMING = 5
    };
    virtual void AnimationFinished();

    char field_140[0x14C - 0x140];     // 0x140 (_crossbow .. _aimingCam; not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    VinceCrossBow(SwampSceneNode* node);
private:
    virtual void SetState(int state);
    void StartAiming();
    Vince* GetVince() { return (Vince*)_node; }

    // !FAKE: opaque tail; size from the retail creationFunc push (0x150); the PDB says 0x14C, not reached
    char field_14C[0x150 - 0x14C];     // 0x14C (not reached)
};
DECOMP_SIZE_ASSERT(VinceCrossBow, 0x150); // was 0x14C (prototype PDB size)

class Level {
public:
    char field_0[0xC];                 // 0x00
    SwampScript* _script;              // 0x0C
};

class LevelLoader {
public:
    static LevelLoader& Instance();

    char field_0[0x4];                 // 0x00
    Level* _curLevel;                  // 0x04
};

class AreaLoadRegionMain : public SwampScript {
public:
    virtual void LeavingRegion(SwampSceneNode* node);

    char field_4C[0xC0 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(AreaLoadRegionMain, 0xC0);

class AreaLoad_Playroom2TumblerRoomRegionMain : public AreaLoadRegionMain {
public:
    virtual void LeavingRegion(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    AreaLoad_Playroom2TumblerRoomRegionMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(AreaLoad_Playroom2TumblerRoomRegionMain, 0xC0);

class SwitchMain : public CritterMain {
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_OFF = 0x0,
        STATE_TURNINGON = 0x1,
        STATE_ON = 0x2,
        STATE_TURNINGOFF = 0x3
    };
    virtual void TimerEvent(unsigned int);
    virtual void Message(SwampScript*, int, void*);

    char field_BC[0x100 - 0xBC];       // 0xBC (not reached)
    SwampString _activatorName;        // 0x100
    char field_11C[0x13C - 0x11C];     // 0x11C (_target; not reached)
};
DECOMP_SIZE_ASSERT(SwitchMain, 0x13C);

class BasicWallSwitchMain : public SwitchMain {
public:
    virtual void Activate();
};
DECOMP_SIZE_ASSERT(BasicWallSwitchMain, 0x13C);

class LeverTNTMain : public BasicWallSwitchMain {
private:
    LeverTNTMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
    virtual bool TestActivate() const;
    virtual void Activate();
    virtual void TimerEvent(unsigned int id);
    virtual void SetState(int state);
    virtual void Message(SwampScript* source, int message, void* data);
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_CHECKTNT = 0x1
    };

    Vector3 _dynamiteLoc;              // 0x13C
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(LeverTNTMain, 0x148);

class LevelScript : public SwampScript {
public:
    virtual bool DoProgressHint(int level, const SwampString& name); // vtable+0x64

    char field_4C[0x64 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

class PlayroomRegionMain : public LevelScript {
public:
    virtual bool DoProgressHint(int level, const SwampString& name);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    PlayroomRegionMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(PlayroomRegionMain, 0x64);

// FUNCTION: USA 0x0009C32E
// PROTOTYPE: PREVIEW 0x00487372 near-identical
bool CrossBowMain::TestActivate() const
{
    CarriedObject* obj = pManager->GetVince()->GetCarriedObject();
    if (obj && !obj->_wearable)
        return false;
    return true;
}

// FUNCTION: USA 0x0009C3EC
CrossBowMain::CrossBowMain(SwampSceneNode* node)
    : CritterMain(node)
{
    // !FAKE: c2 register allocation; stand-in local; the PDB records no local, _node loads into ecx first with it (match_one 88.75 -> 100.0)
    const SwampString& tmp = _node->GetName();
    _id = tmp[tmp.size() - 1];
    _currentPitch = 0.0f;
}

// FUNCTION: USA 0x0009C42F
SwampScript* AreaLoad_Playroom2TumblerRoomRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("TrophyRoom\\TrophyRoom.cpp", 532) AreaLoad_Playroom2TumblerRoomRegionMain(node);
}

// FUNCTION: USA 0x0009C459
SwampScript* CrossBowMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\trophyroom\\TrophyRoom.h", 14) CrossBowMain(node);
}

// FUNCTION: USA 0x0009C498
// PROTOTYPE: PREVIEW 0x00487525 identical
SwampScript* LeverTNTMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\trophyroom\\TrophyRoom.h", 63) LeverTNTMain(node);
}

// FUNCTION: USA 0x0009C34F
void VinceCrossBow::AnimationFinished()
{
    if (_state == STATE_GETTINGON) {
        AnimCam::Return(0.0f);
        SetState(STATE_AIMING);
    } else {
        VinceFlying::AnimationFinished();
    }
}

// FUNCTION: USA 0x0009C377
void DynamiteMain::AnimationFinished()
{
    if (_state == STATE_DROPPING)
        SetState(STATE_IDLE);
}

// FUNCTION: USA 0x0009C5BB
void CrossBowMain::Message(SwampScript* source, int message, void* data)
{
    if (message == 7)
        _activator = source->_node->_Name;
}

// FUNCTION: USA 0x0009C9BE
bool LeverTNTMain::TestActivate() const
{
    if (pManager->Find("dynamite"))
        return false;
    return true;
}

// FUNCTION: USA 0x0009C9F7
void LeverTNTMain::Activate()
{
    BasicWallSwitchMain::Activate();
    SoundManager::PlaySound("bmtr_dyndis", 0x20, _node, true, 0.0f, 0.0f);
}

// FUNCTION: USA 0x0009CA41
void LeverTNTMain::SetState(int state)
{
    _state = state;
    if (state == STATE_ON) {
        // !FAKE: c2 register allocation; stand-in locals assigned in the call args (C0245, as Roach.cpp); retail spills
        // pManager before GetZone and forms the rotation address from the node after it
        // Stands in for: Critter* tnt = pManager->Create("dynamite", "dynamite", "tnt", g_swamp->GetModelManager().Load("dynamite_base"), _dynamiteLoc, _node->GetRotation(), _node->GetZone());
        CritterManager* v0;
        ModelManager* v1;
        SwampSceneNode* v2;
        Critter* tnt = (v0 = pManager)->Create("dynamite", "dynamite", "tnt", (v1 = &g_swamp->GetModelManager())->Load("dynamite_base"),
                                               _dynamiteLoc, v2->GetRotation(), (v2 = _node)->GetZone());
        tnt->StartAnimation(g_swamp->GetAnimationManager().Load("dynamite_falls"), false, false);
        RegisterTimerEvent(TIMER_CHECKTNT, 0.5f, true);
    }
}

// FUNCTION: USA 0x0009CB4A
void LeverTNTMain::TimerEvent(unsigned int id)
{
    switch (id) {
    case 1:
        if (pManager->Find("dynamite"))
            return;
        UnregisterTimerEvent(1);
        break;
    default:
        BasicWallSwitchMain::TimerEvent(id);
        break;
    }
}

enum {
    MESSAGE_GAMESTART = 0x6,
    MESSAGE_WHOSYOURDADDY = 0x7,
    MESSAGE_LEVELINTRO_FINISHED = 0xF
};

class Locator {
public:
    Vector3 _pos;                      // 0x00
};

class LocatorManager {
public:
    Locator* Find(const SwampString&) const;
};
extern LocatorManager* g_locatorManager;

class KosmoEggMain {
public:
    static int GetEggCount() { return _eggCount; }
protected:
    static int _eggCount;
};

// FUNCTION: USA 0x0009CDB0
bool PlayroomRegionMain::DoProgressHint(int level, const SwampString& name)
{
    if (KosmoEggMain::GetEggCount() < 3)
        return true;
    // !FAKE: c2 register allocation; stand-in local (the PDB records none); retail loads _vinceCache into esi before the "" temp (match_one 75.56 -> 96.30)
    // Stands in for: pManager->GetVince()->PlayHint(name, "");
    Vince* vince = pManager->GetVince();
    vince->PlayHint(name, "");
    return level != 2 ? true : false;
}

// FUNCTION: USA 0x0009CBA1
// PROTOTYPE: PREVIEW 0x00487C17 identical
#ifdef NON_MATCHING
// best: match_one objdiff 84.61, bytes mismatch +0x20: cl keeps 0 in esi (xor esi,esi; push esi) in both strings cases, retail pushes 0 imm
void LeverTNTMain::Message(SwampScript* source, int message, void* data)
{
    BasicWallSwitchMain::Message(source, message, data);
    switch (message) {
    case MESSAGE_GAMESTART: {
        _dynamiteLoc = g_locatorManager->Find("locator_dynamite")->_pos;
        Critter* p = pManager->Find("dynamite");
        if (p)
            p->Invalidate();
        break;
    }
    case MESSAGE_WHOSYOURDADDY:
        _activatorName = source->_node->_Name;
        break;
    case MESSAGE_LEVELINTRO_FINISHED:
        if (KosmoEggMain::GetEggCount())
            pManager->GetVince()->PlayHint("vince_bm_tr_01", "");
        break;
    }
}
#endif

// FUNCTION: USA 0x0009CD35
void DynamiteMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_PICKUP: {
        // !FAKE: c2 register allocation; neutral stand-in local v; before: pManager reloaded after the string ctor, after: held in edi as retail
        Vince* v = pManager->_vinceCache;
        if (v == _node->_Parent) {
            v->SetScript("VinceCarryLight");
            CarriedObjectMain::Message(source, MESSAGE_PICKUP, data);
            ((Critter*)_node)->StartAnimation(_animCarry, false, false);
        }
        break;
    }
    default:
        CarriedObjectMain::Message(source, message, data);
        break;
    }
}

// FUNCTION: USA 0x0009CDFF
void VinceCrossBow::SetState(int state)
{
    switch (state) {
    case STATE_GETTINGON:
        GetVince()->_CurSpeed = 0.0f;
        GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_startcrossbowfire"), false, false);
        break;
    case STATE_AIMING:
        StartAiming();
        break;
    }
    _state = state;
}

// FUNCTION: USA 0x0009CE79
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, ctor 0x0009CCAD ??0DynamiteMain is site-corr (9.2.2 T7.c3 precheck; C0571)
SwampScript* DynamiteMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("TrophyRoom\\TrophyRoom.cpp", 306) DynamiteMain(node);
}
#endif

// FUNCTION: USA 0x0009CF0B
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, ctor 0x0009CEA3 ??0VinceCrossBow is site-corr (9.2.2 T7.c3 precheck; C0571)
SwampScript* VinceCrossBow::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\trophyroom\\TrophyRoom.h", 38) VinceCrossBow(node);
}
#endif

// FUNCTION: USA 0x0009D18F
void DynamiteMain::HitBy(CollisionType type, SwampSceneNode* critterHitBy, const Ptr<CollisionResultObject>& cr)
{
    if (critterHitBy == pManager->_vinceCache && pManager->_vinceCache->IsOnFire())
        Kerboom();
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x0009D262
SwampScript* PlayroomRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("TrophyRoom\\TrophyRoom.cpp", 483) PlayroomRegionMain(node);
}

// FUNCTION: USA 0x0009D289
CrossBowMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("CrossBowMain", creationFunc);
}

// FUNCTION: USA 0x0009D2C5
VinceCrossBow::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceCrossBow", creationFunc);
}

// FUNCTION: USA 0x0009D301
LeverTNTMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("LeverTNTMain", creationFunc);
}

class Dynamite {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

class SwampNodeManager {
public:
    static SwampNodeManager& Instance();
    void Add(const SwampString& name, SwampSceneNode* (*creationFunc)());
};

// FUNCTION: USA 0x0009D33D
Dynamite::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("Dynamite", creationFunc);
}

// FUNCTION: USA 0x0009D379
DynamiteMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DynamiteMain", creationFunc);
}

// FUNCTION: USA 0x0009D3B5
PlayroomRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PlayroomRegionMain", creationFunc);
}

// FUNCTION: USA 0x0009D3F1
AreaLoad_Playroom2TumblerRoomRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("AreaLoad_Playroom2TumblerRoomRegionMain", creationFunc);
}

// FUNCTION: USA 0x0009D42D
void AreaLoad_Playroom2TumblerRoomRegionMain::LeavingRegion(SwampSceneNode* node)
{
    if (node == pManager->_vinceCache)
        LevelLoader::Instance()._curLevel->_script->Message(this, 0x20, 0);
    AreaLoadRegionMain::LeavingRegion(node);
}
