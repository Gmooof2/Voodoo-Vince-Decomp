// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3;
struct AABox;
struct Quaternion;

class SwampSceneNode {
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14

    char field_4[0xA4 - 0x4];          // 0x04 (not reached)
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

struct Vector2 {
    void Set(float u_, float v_) { u = u_; v = v_; }

    float u;                           // 0x00
    float v;                           // 0x04
};
DECOMP_SIZE_ASSERT(Vector2, 0x8);

class GatorNode : public SwampSceneNode {
public:
    void StartUVScroll();
    void SetAnimSpeed(float);
    void StopUVScroll() { _uvScrolling = false; }
    void SetUVScrollSpeed(float u, float v) { _uvScrollingSpeed.Set(u, v); }

    char field_A4[0xC3 - 0xA4];        // 0xA4 (not reached)
    bool _uvScrolling;                 // 0xC3
    char field_C4[0x1F8 - 0xC4];       // 0xC4 (not reached)
    Vector2 _uvScrollingSpeed;         // 0x1F8
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

class SoundNode : public SwampSceneNode {
};

class SoundManager {
public:
    static SoundNode* CreateSound(const SwampString&, unsigned int, SwampSceneNode*, bool);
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

    SwampSceneNode* GetNode() const { return _node; }

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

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

class BasicDoorMain : public CritterMain {
public:
    enum State { // NAME: proto-pdb:default.pdb
        STATE_CLOSED = 0x0,
        STATE_OPEN = 0x1,
        STATE_OPENING = 0x2,
        STATE_CLOSING = 0x3
    };
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void AnimationFinished();
    virtual void Activate();
protected:
    virtual void SetState(int state);
    void NotifySwitches(int msg);

    char field_BC[0x110 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(BasicDoorMain, 0x110);

enum { // NAME: proto-pdb:default.pdb
    MESSAGE_READY = 0x8
};

class ChandelierMain : public BasicDoorMain {
public:
    ChandelierMain(SwampSceneNode* node);
    virtual void SetState(int state);
    virtual void AnimationFinished();
    virtual void Activate();
    virtual void Message(SwampScript* source, int message, void* data);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    Vector2 _uvSpeed;                  // 0x110
    SoundNode* _tickSound;             // 0x118
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(ChandelierMain, 0x11C);

class SwitchMain : public CritterMain {

    char field_BC[0x13C - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(SwitchMain, 0x13C);

class FloorSwitchMain : public SwitchMain {
};
DECOMP_SIZE_ASSERT(FloorSwitchMain, 0x13C);

class Switch_diningRoomMain : public FloorSwitchMain {
public:
    Switch_diningRoomMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(Switch_diningRoomMain, 0x13C);

// FUNCTION: USA 0x0009BD01
// PROTOTYPE: PREVIEW 0x00486D5E identical
// NAME: proto-pdb:default.pdb
void ChandelierMain::Message(SwampScript* source, int message, void* data)
{
    BasicDoorMain::Message(source, message, data);
    if (message == MESSAGE_READY)
        NotifySwitches(MESSAGE_READY);
}

// FUNCTION: USA 0x0009BD7D
// NAME: proto-pdb:default.pdb
void ChandelierMain::Activate()
{
    if (_state == STATE_CLOSING) {
        ((GatorNode*)_node)->SetAnimSpeed(-4.0f);
        ((GatorNode*)_node)->SetUVScrollSpeed(_uvSpeed.u * 4.0f, _uvSpeed.v * 4.0f);
        _state = STATE_OPENING;
    } else {
        BasicDoorMain::Activate();
    }
    NotifySwitches(MESSAGE_READY);
}

// FUNCTION: USA 0x0009BDD8
// PROTOTYPE: PREVIEW 0x00486E2D identical
// NAME: proto-pdb:default.pdb
void ChandelierMain::AnimationFinished()
{
    switch (_state) {
    case STATE_OPENING:
        SetState(STATE_OPEN);
        break;
    default:
        BasicDoorMain::AnimationFinished();
    }
}

// FUNCTION: USA 0x0009BF95
void ChandelierMain::SetState(int state)
{
    BasicDoorMain::SetState(state);
    switch (state) {
    case STATE_CLOSED:
        if (_tickSound)
            _tickSound->Invalidate();
        _tickSound = 0;
        ((GatorNode*)_node)->StopUVScroll();
        break;
    case STATE_OPEN:
        if (_tickSound)
            _tickSound->Invalidate();
        _tickSound = SoundManager::CreateSound("timertik", 5, GetNode(), true);
        ((GatorNode*)_node)->StopUVScroll();
        break;
    case STATE_OPENING:
        ((GatorNode*)_node)->SetUVScrollSpeed(_uvSpeed.u, _uvSpeed.v);
        ((GatorNode*)_node)->StartUVScroll();
        break;
    case STATE_CLOSING:
        ((GatorNode*)_node)->SetUVScrollSpeed(-_uvSpeed.u, -_uvSpeed.v);
        break;
    }
}

// FUNCTION: USA 0x0009C070
// PROTOTYPE: PREVIEW 0x004870B7 identical
SwampScript* Switch_diningRoomMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("UnwantedGuests\\UnwantedGuests.cpp", 20) Switch_diningRoomMain(node);
}

class LevelScript : public SwampScript {
public:
    virtual bool DoProgressHint(int level, const SwampString& name); // vtable+0x64

    char field_4C[0x64 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

class Switch_bathroomMain : public FloorSwitchMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    Switch_bathroomMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Switch_bathroomMain, 0x13C);

class TinToyTerrorRegionMain : public LevelScript {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    TinToyTerrorRegionMain(SwampSceneNode* node);
    virtual bool DoProgressHint(int level, const SwampString& name);
};
DECOMP_SIZE_ASSERT(TinToyTerrorRegionMain, 0x64);

class Vince {
public:
    void PlayHint(const SwampString&, const SwampString&);
};

class CritterManager {
public:
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00 (not reached)
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager;

class KosmoEggMain {
public:
    static int GetEggCount() { return _eggCount; }
protected:
    static int _eggCount;
};

// FUNCTION: USA 0x0009BF46
bool TinToyTerrorRegionMain::DoProgressHint(int level, const SwampString& name)
{
    if (KosmoEggMain::GetEggCount() < 5)
        return true;
    // !FAKE: c2 register allocation; stand-in local (the PDB records none); retail loads _vinceCache into esi before the "" temp (as TrophyRoom.cpp)
    // Stands in for: pManager->GetVince()->PlayHint(name, "");
    Vince* vince = pManager->GetVince();
    vince->PlayHint(name, "");
    return level != 2 ? true : false;
}

// FUNCTION: USA 0x0009C097
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, ctor 0x0009BEA5 ??0Switch_bathroomMain is site-corr (9.2.2 T7.c3 precheck; C0571)
SwampScript* Switch_bathroomMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("UnwantedGuests\\UnwantedGuests.cpp", 55) Switch_bathroomMain(node);
}
#endif

// FUNCTION: USA 0x0009C1A0
SwampScript* ChandelierMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("UnwantedGuests\\UnwantedGuests.cpp", 145) ChandelierMain(node);
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x0009C1CA
SwampScript* TinToyTerrorRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("UnwantedGuests\\UnwantedGuests.cpp", 95) TinToyTerrorRegionMain(node);
}

// FUNCTION: USA 0x0009C1EE
Switch_diningRoomMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Switch_diningRoomMain", creationFunc);
}

// FUNCTION: USA 0x0009C22A
Switch_bathroomMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Switch_bathroomMain", creationFunc);
}

// FUNCTION: USA 0x0009C266
TinToyTerrorRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("TinToyTerrorRegionMain", creationFunc);
}

// FUNCTION: USA 0x0009C2A2
ChandelierMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ChandelierMain", creationFunc);
}
