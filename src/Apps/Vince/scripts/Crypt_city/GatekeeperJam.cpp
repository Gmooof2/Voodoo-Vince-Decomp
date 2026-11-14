// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3;
class SwampScript;

class AABox;
class Matrix;
struct Quaternion;

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
    virtual void UpdateAnimation(unsigned int);                    // vtable+0x18
    virtual void Update();                                         // vtable+0x1C
    virtual void Render(const Matrix&) const;                      // vtable+0x20
    SwampScript* GetScript() const;
};

class AnimationControl;
class AnimationResource;
class ModelResource;
template <class T> class ResourceHandle;

class CollidableNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float) const; // vtable+0x24
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode*, const Vector3&) const; // vtable+0x28
    virtual bool DoesJorgeRepelMe(const SwampSceneNode*, bool) const; // vtable+0x2C
};

class CollidableCylinder : public CollidableNode { // NAME: proto-pdb:default.pdb
};

class GatorNode : public CollidableCylinder { // NAME: proto-pdb:default.pdb
public:
    virtual void SetModel(const ResourceHandle<ModelResource>&);   // vtable+0x30
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    void SetAnimSpeed(float);
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class SwampGamePad { // NAME: proto-pdb:default.pdb
public:
    bool WasButtonPressed(int) const;
};

enum { // NAME: proto-pdb:default.pdb
    BUTTON_A = 8,
    BUTTON_B = 9
};

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    bool IsGamePaused() const { return _pauseGame; }
    const SwampGamePad* GetPad(int) const;

    char field_0[0x34];                // 0x00 (not reached)
    bool _pauseGame;                   // 0x34
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampInput& GetInput() const { return *_input; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString&, unsigned int, SwampSceneNode*, bool, float, float);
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

    SwampString _name;                 // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript {
public:
    virtual ~CritterMain();
    virtual void Message(SwampScript*, int, void*);
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    T* _Resource;                      // 0x00
};

class SkeletonJazzGuyCCMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_TRIGGERSTART = 0x15,
        MESSAGE_PUZZLESOLVED_FINISHED = 0x1A,
        MESSAGE_MENU_TRYAGAIN = 0x1B,
        MESSAGE_MENU_EXIT = 0x1C
    };
    virtual void Activate();

    char field_BC[0xD8 - 0xBC];        // 0xBC (_noteTimings .. _noteTimer; not reached)
    bool _solved;                      // 0xD8
    char field_D9[0xE0 - 0xD9];        // 0xD9 (_collapsedGuy; not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(SkeletonJazzGuyCCMain, 0xE0);

class BarMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_PLUCK = 0x14,
        MESSAGE_SILENT_PLUCK = 0x15,
        MESSAGE_OPEN = 0x16,
        MESSAGE_OPEN_INSTANT = 0x17,
        MESSAGE_HIGHLIGHT = 0x18
    };
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE = 0x0,
        STATE_RINGING = 0x1,
        STATE_OPENING = 0x2,
        STATE_OPEN = 0x3
    };
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void SetState(int state);
    virtual void AnimationFinished();
    Critter* GetBar() { return (Critter*)_node; }

    ResourceHandle<AnimationResource> _animIdle; // 0xBC
    ResourceHandle<AnimationResource> _animRing; // 0xC0
    ResourceHandle<AnimationResource> _animOpen; // 0xC4
    ResourceHandle<ModelResource> _originalModel; // 0xC8
    ResourceHandle<ModelResource> _highlightedModel; // 0xCC
    bool _highlighted;                 // 0xD0
    char _soundName[32];               // 0xD1
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(BarMain, 0xF4);

class VincePinHitMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_PLAY = 0x14
    };
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_STRIKEBAR = 0x0
    };
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE = 0x0,
        STATE_PLAY = 0x1
    };
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void TimerEvent(unsigned int timerId);

    char field_BC[0xC4 - 0xBC];        // 0xBC (_animIdle, _animHit; not reached)
    Critter* _barHit;                  // 0xC4
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VincePinHitMain, 0xC8);

class SkeletonJazzGuyCCCollapseMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual void Message(SwampScript* source, int message, void* data);

    SwampScript* _parent;              // 0x4C
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(SkeletonJazzGuyCCCollapseMain, 0x50);

enum { // NAME: proto-pdb:default.pdb
    MESSAGE_WHOSYOURDADDY = 0x7
};

class GateHarpMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_CLOSED = 0x0,
        STATE_OPENING = 0x1,
        STATE_OPEN = 0x2
    };
    Critter* GetGateHarp() { return (Critter*)_node; }
    virtual void AnimationFinished();
private:
    virtual void SetState(int state);

    ResourceHandle<AnimationResource> _animOpenGate; // 0xBC
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(GateHarpMain, 0xC0);

class VinceGatekeeperJam : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_BEGINPUZZLE = 0x14,
        MESSAGE_CONTINUE = 0x15,
        MESSAGE_NOTEHIT = 0x16
    };
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE = 0x0,
        STATE_READY = 0x1,
        STATE_WAITNOTEHIT = 0x6
    };
    virtual void Message(SwampScript* source, int message, void* data);
private:
    Critter* GetCurrentBar() const;
    void Setup();
    void SetNoteIndex(int ni);

    char field_BC[0x10C - 0xBC];       // 0xBC (_animIdle .. _notePositions; not reached)
    int _noteIndex;                    // 0x10C
    char field_110[0x120 - 0x110];     // 0x110 (_noteIndexLast .. _stageCounter; not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VinceGatekeeperJam, 0x120);

// FUNCTION: USA 0x00060601
// PROTOTYPE: PREVIEW 0x0044CBE9 identical
// NAME: proto-pdb:default.pdb
void SkeletonJazzGuyCCMain::Activate()
{
    if (!_solved)
        Message(this, MESSAGE_TRIGGERSTART, 0);
}

// FUNCTION: USA 0x00060631
// PROTOTYPE: PREVIEW 0x0044CC19 identical
// NAME: proto-pdb:default.pdb
void BarMain::AnimationFinished()
{
    switch (_state) {
    case STATE_RINGING:
        SetState(STATE_IDLE);
        break;
    case STATE_OPENING:
        SetState(STATE_OPEN);
        break;
    }
}

// FUNCTION: USA 0x00060646
void GateHarpMain::AnimationFinished()
{
    if (_state == STATE_OPENING)
        SetState(STATE_OPEN);
}

// FUNCTION: USA 0x00060654
// PROTOTYPE: PREVIEW 0x0044CC3C identical
// NAME: proto-pdb:default.pdb
void VincePinHitMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_PLAY:
        _barHit = (Critter*)data;
        SetState(STATE_PLAY);
        break;
    default:
        CritterMain::Message(source, message, data);
    }
}

// FUNCTION: USA 0x00060703
// PROTOTYPE: PREVIEW 0x0044CCFA identical
// NAME: proto-pdb:default.pdb
void SkeletonJazzGuyCCCollapseMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_WHOSYOURDADDY:
        _parent = source;
        break;
    case SkeletonJazzGuyCCMain::MESSAGE_PUZZLESOLVED_FINISHED:
        _parent->Message(source, message, data);
        break;
    }
}

// FUNCTION: USA 0x000607E3
// PROTOTYPE: PREVIEW 0x0044CDDA identical
// NAME: proto-pdb:default.pdb
void GateHarpMain::SetState(int state)
{
    _state = state;
    switch (state) {
    case STATE_OPENING:
        GetGateHarp()->StartAnimation(_animOpenGate, false, false);
        break;
    case STATE_OPEN:
        GetGateHarp()->StartAnimation(_animOpenGate, false, true);
        GetGateHarp()->SetAnimSpeed(0.0f);
        break;
    }
}

// FUNCTION: USA 0x000609CE
// PROTOTYPE: PREVIEW 0x0044CFB7 identical
// NAME: proto-pdb:default.pdb
void VinceGatekeeperJam::SetNoteIndex(int ni)
{
    GetCurrentBar()->GetScript()->Message(this, BarMain::MESSAGE_HIGHLIGHT, (void*)0);
    _noteIndex = ni;
    GetCurrentBar()->GetScript()->Message(this, BarMain::MESSAGE_HIGHLIGHT, (void*)1);
}

// FUNCTION: USA 0x00060A11
// PROTOTYPE: PREVIEW 0x0044CFFA identical
// NAME: proto-pdb:default.pdb
void VincePinHitMain::TimerEvent(unsigned int timerId)
{
    if (timerId == TIMER_STRIKEBAR) {
        _barHit->GetScript()->Message(this, BarMain::MESSAGE_PLUCK, 0);
        _barHit = 0;
        pManager->GetVince()->GetScript()->Message(this, VinceGatekeeperJam::MESSAGE_NOTEHIT, 0);
    }
}

// FUNCTION: USA 0x00061E04
// PROTOTYPE: PREVIEW 0x0044E3ED identical
// NAME: proto-pdb:default.pdb
void VinceGatekeeperJam::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_BEGINPUZZLE:
        SetState(STATE_IDLE);
        Setup();
        break;
    case MESSAGE_NOTEHIT:
        if (_state == STATE_WAITNOTEHIT)
            SetState(STATE_READY);
        break;
    case MESSAGE_CONTINUE:
        SetState(STATE_READY);
        break;
    default:
        CritterMain::Message(source, message, data);
    }
}

// FUNCTION: USA 0x0006072E
// NAME: proto-pdb:default.pdb
void BarMain::SetState(int state)
{
    _state = state;
    switch (state) {
    case STATE_IDLE:
        GetBar()->SetModel(_highlighted ? _highlightedModel : _originalModel);
        GetBar()->StartAnimation(_animIdle, true, false);
        GetBar()->SetAnimSpeed(4.0f);
        break;
    case STATE_RINGING:
        GetBar()->SetModel(_highlightedModel);
        GetBar()->StartAnimation(_animRing, false, false);
        GetBar()->SetAnimSpeed(4.0f);
        break;
    case STATE_OPENING:
        GetBar()->SetModel(_originalModel);
        GetBar()->StartAnimation(_animOpen, false, false);
        break;
    case STATE_OPEN:
        GetBar()->StartAnimation(_animOpen, false, true);
        GetBar()->SetAnimSpeed(0.0f);
        break;
    }
}

class GatekeeperTryAgainMenu : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual void Update();

    char field_4[0xA4 - 0x4];          // 0x04 (not reached)
    void* _font;                       // 0xA4 (CXBFont*; not reached)
    SwampScript* _returnScript;        // 0xA8
};
DECOMP_SIZE_ASSERT(GatekeeperTryAgainMenu, 0xAC);

// FUNCTION: USA 0x00060ACB
// NAME: proto-pdb:default.pdb
void GatekeeperTryAgainMenu::Update()
{
    if (g_swamp->GetInput().IsGamePaused())
        return;
    const SwampGamePad* pad = g_swamp->GetInput().GetPad(0);
    if (pad->WasButtonPressed(BUTTON_A)) {
        SoundManager::PlaySound("frontbutton", 0, 0, false, 0.0f, 0.0f);
        _returnScript->Message(0, SkeletonJazzGuyCCMain::MESSAGE_MENU_TRYAGAIN, 0);
        Invalidate();
    } else if (pad->WasButtonPressed(BUTTON_B)) {
        SoundManager::PlaySound("frontbutton", 0, 0, false, 0.0f, 0.0f);
        _returnScript->Message(0, SkeletonJazzGuyCCMain::MESSAGE_MENU_EXIT, 0);
        Invalidate();
    }
}

// FUNCTION: USA 0x00061813
// NAME: proto-pdb:default.pdb
void BarMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_PLUCK:
        SetState(STATE_RINGING);
        SoundManager::PlaySound(_soundName, 0, _node, true, 0.0f, 0.0f);
        break;
    case MESSAGE_SILENT_PLUCK:
        SetState(STATE_RINGING);
        break;
    case MESSAGE_OPEN:
        SetState(STATE_OPENING);
        break;
    case MESSAGE_OPEN_INSTANT:
        SetState(STATE_OPEN);
        break;
    case MESSAGE_HIGHLIGHT:
        // !FAKE: c2 code; byte read of data; retail reads the low byte of data, no compare (a (bool) conversion emits cmp/setne)
        // Stands in for: _highlighted = (bool)data;
        _highlighted = *(bool*)&data;
        GetBar()->SetModel(_highlighted ? _highlightedModel : _originalModel);
        break;
    }
}

class GatekeeperJamRegionMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x000625D4
GatekeeperJamRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("GatekeeperJamRegionMain", creationFunc);
}

// FUNCTION: USA 0x00062610
SkeletonJazzGuyCCMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("SkeletonJazzGuyCCMain", creationFunc);
}

// FUNCTION: USA 0x0006264C
VinceGatekeeperJam::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceGatekeeperJam", creationFunc);
}

// FUNCTION: USA 0x00062688
BarMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("BarMain", creationFunc);
}

// FUNCTION: USA 0x000626C4
GateHarpMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("GateHarpMain", creationFunc);
}

// FUNCTION: USA 0x00062700
#ifdef NON_MATCHING
// best: match_one objdiff 5.77, bytes match (masked 0) (6.4 T16.c1); wall: cut extent, the delinked symbol runs on past the row end (C0418 LAB_ extent); lift = a row-end pin + re-cut
VincePinHitMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VincePinHitMain", creationFunc);
}
#endif

// FUNCTION: USA 0x00062BBF
SkeletonJazzGuyCCCollapseMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("SkeletonJazzGuyCCCollapseMain", creationFunc);
}
