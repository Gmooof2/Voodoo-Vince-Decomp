// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3;
class SwampSceneNode;
class SoundNode;

namespace std { // NAME: proto-pdb:default.pdb
template <class T, class A = allocator<T> > class deque {
public:
    ~deque() { _Tidy(); }

protected:
    void _Tidy();

private:
    char _pad00[0x14];
};
}

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { _RefCount++; }
    void SubRef() { _RefCount--; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

class AnimationControl : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef();
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle(const ResourceHandle& other) : _Resource(other._Resource)
    {
        if (_Resource)
            _Resource->AddRef();
    }
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }

    T* _Resource;                      // 0x00
};

template <class T> class SwampShuffleQueue { // NAME: proto-pdb:default.pdb
public:
    T Fetch();

    std::deque<T> _queue;              // 0x00
};

struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

float FastReciprocalSquareRoot(float); // NAME: proto-pdb:default.pdb
Vector3 Normalize(const Vector3&);     // NAME: proto-pdb:default.pdb

class DumbBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef() { --_RefCount; }

    int _RefCount;                     // 0x00
};

class CollisionResultObject : public DumbBase { // NAME: proto-pdb:default.pdb
};

template <class T> class Ptr { // NAME: proto-pdb:default.pdb
public:
    ~Ptr()
    {
        if (_Object)
            _Object->SubRef();
    }

    T* _Object;                        // 0x00
};

class CritterCollision { // NAME: proto-pdb:default.pdb
public:
    Ptr<CollisionResultObject> _wall;  // 0x00
    Ptr<CollisionResultObject> _floor; // 0x04
};
DECOMP_SIZE_ASSERT(CritterCollision, 0x8);

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const struct AABox& GetBounds() const;                 // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual struct Quaternion GetWorldRotation() const;            // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
    const Vector3& SetLocation(const Vector3&);
    const Vector3& GetLocation() const { return _Location; }
    const SwampString& GetName() const { return _Name; }

    char field_4[0x8 - 0x4];           // 0x04
    SwampString _Name;                 // 0x08
    char field_24[0x34 - 0x24];        // 0x24
    Vector3 _Location;                 // 0x34
    char field_40[0xA4 - 0x40];        // 0x40
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class SoundNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual void Invalidate();
};

class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<AnimationControl> TransitionAnimation(ResourceHandle<AnimationResource>, float, bool, bool);

    char field_A4[0x200 - 0xA4];       // 0xA4 (CollidableNode .. GatorNode; not reached)
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    const Vector3& GetVelocity() const { return _Velocity; }
    void SetVelocity(const Vector3& v) { _Velocity = v; }
    void SetCurSpeed(float speed) { _CurSpeed = speed; }
    CritterCollision MoveMyFatAss(float, unsigned int);

    float _MaxSpeed;                   // 0x200
    float _CurSpeed;                   // 0x204
    float _stunTimer;                  // 0x208
    Vector3 _Velocity;                 // 0x20C
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    void PlayHint(const SwampString&, const SwampString&);
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class GameCam { // NAME: proto-pdb:default.pdb
public:
    void SetShakeFactor(float, float);
};

class CameraManager { // NAME: proto-pdb:default.pdb
public:
    GameCam* Find(const SwampString& s) const;
    GameCam* GetCurCam() const { return Find(_curCamName); }

    char field_0[0xC];                 // 0x00
    SwampString _curCamName;           // 0x0C
};
extern CameraManager* g_CameraManager; // NAME: proto-pdb:default.pdb

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString&, unsigned int, SwampSceneNode*, bool, float, float);
};

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    float GetElapsedTime() const { return _elapsed; }

    float _elapsed;                    // 0x00
};

class RegionManager { // NAME: proto-pdb:default.pdb
public:
    void CheckForRegionCrossings(SwampSceneNode* node, const Vector3& start, const Vector3& end, bool testEndOnly) const;
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampInput& GetInput() const { return *_input; }
    RegionManager& GetRegionManager() const { return *_regionManager; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    char field_8[0x30 - 0x8];          // 0x08
    RegionManager* _regionManager;     // 0x30
};
extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class Globals { // NAME: proto-pdb:default.pdb
public:
    float GetGravity() const { return Gravity; }

    char field_0[0x8C];                // 0x00
    float Gravity;                     // 0x8C
};
extern Globals gSettings; // NAME: proto-pdb:default.pdb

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
    void RegisterTimerEvent(unsigned int, float, bool);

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
    SwampSceneNode* GetNode() { return _node; }
    Critter* GetCritter() { return (Critter*)GetNode(); }

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class BigPigMain : public CritterMain {
public:
    BigPigMain(SwampSceneNode* node);
    enum Timer {
        TIMER_HALTED = 0,
        TIMER_POPUPVINCE = 1,
        TIMER_SQUASH = 2
    };
    enum States {
        STATE_SNOOZING = 0,
        STATE_STIRRING = 1,
        STATE_WAKING = 2,
        STATE_CHARGING = 3,
        STATE_STOPPING = 4,
        STATE_RETURNING = 5,
        STATE_PRESNOOZE = 6,
        STATE_BOOMING = 7,
        STATE_FLATTEN = 8
    };
    virtual void FrameTick();
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    virtual void SoundFinished(const SwampString& name);

    ResourceHandle<AnimationResource> _snoozing; // 0xBC
    ResourceHandle<AnimationResource> _waking; // 0xC0
    ResourceHandle<AnimationResource> _charging; // 0xC4
    ResourceHandle<AnimationResource> _stopping; // 0xC8
    ResourceHandle<AnimationResource> _stirring; // 0xCC
    ResourceHandle<AnimationResource> _backup; // 0xD0
    ResourceHandle<AnimationResource> _presnooze; // 0xD4
    ResourceHandle<AnimationResource> _flatten; // 0xD8
    bool _bStopping;                   // 0xDC
    SoundNode* _soundSnore;            // 0xE0
    int _attackPigCue;                 // 0xE4
    SwampShuffleQueue<SwampString> _stirSounds; // 0xE8
    SwampShuffleQueue<SwampString> _snoreSounds; // 0xFC
    SwampShuffleQueue<SwampString> _stepSounds; // 0x110
    SoundNode* _loopSound;             // 0x124
    Vector3 _dest;                     // 0x128
    float _runDist;                    // 0x134
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(BigPigMain, 0x138);

// FUNCTION: USA 0x0007C4DD
// PROTOTYPE: PREVIEW 0x0046848C identical
void BigPigMain::FrameTick()
{
    float elapsed = g_swamp->GetInput().GetElapsedTime();
    switch (_state) {
    case STATE_CHARGING:
        GetCritter()->MoveMyFatAss(gSettings.GetGravity(), 0);
        _runDist -= elapsed;
        if (_runDist <= 0.0f) {
            _runDist = 0.0f;
            SetState(STATE_STOPPING);
            _node->SetLocation(_dest);
        }
        break;
    case STATE_STOPPING: {
        Vector3 v = GetCritter()->GetVelocity();
        // !FAKE: inliner; hand form of the inlined Vector3::Length; retail sums x, y, z squares and keeps the sum at [ebp-4]
        // Stands in for: float len = v.Length();
        float speed = v.x * v.x + v.y * v.y + v.z * v.z;
        float len = speed * FastReciprocalSquareRoot(speed);
        speed = len - g_swamp->GetInput().GetElapsedTime() * 3.0f;
        if (speed < 0.0f)
            speed = 0.0f;
        if (len > 0.0f) {
            // !FAKE: inliner; hand form of the free Vector3 operator* (no PDB record); retail reads the result through eax
            // Stands in for: GetCritter()->SetVelocity(speed * Normalize(v));
            const Vector3* n = &Normalize(v);
            GetCritter()->SetVelocity(Vector3(speed * n->x, speed * n->y, speed * n->z));
        } else {
            GetCritter()->SetVelocity(Vector3(0.0f, 0.0f, 0.0f));
        }
        break;
    }
    case STATE_RETURNING: {
        Vector3 oldloc = _node->GetWorldPosition();
        const Vector3& vel = GetCritter()->GetVelocity();
        // !FAKE: inliner; hand form of the free Vector3 operator+ and operator*; no PDB record for either operator
        // Stands in for: Vector3 newloc = _node->GetLocation() + vel * elapsed;
        const Vector3& v1 = Vector3(elapsed * vel.x, elapsed * vel.y, elapsed * vel.z);
        Vector3 newloc(v1.x + _node->GetLocation().x, v1.y + _node->GetLocation().y, v1.z + _node->GetLocation().z);
        _runDist -= elapsed;
        if (_runDist <= 0.0f) {
            _runDist = 0.0f;
            SetState(STATE_PRESNOOZE);
            if (_loopSound) {
                _loopSound->Invalidate();
                _loopSound = 0;
            }
            newloc = _dest;
        }
        _node->SetLocation(newloc);
        g_swamp->GetRegionManager().CheckForRegionCrossings(_node, oldloc, newloc, false);
        break;
    }
    }
}

// FUNCTION: USA 0x0007C4BA
void BigPigMain::TimerEvent(unsigned int timerId)
{
    switch (timerId) {
    case TIMER_HALTED:
        Message(this, 1, 0);
        break;
    case TIMER_SQUASH:
        SetState(STATE_FLATTEN);
        break;
    }
}

// FUNCTION: USA 0x0007D53E
void BigPigMain::AnimationFinished()
{
    switch (_state) {
    case STATE_SNOOZING:
        SetState(STATE_SNOOZING);
        break;
    case STATE_STIRRING: {
        const char* filenames[3] = { "vince_q_d_02", "vince_q_d_03", "vince_q_d_04" };
        pManager->GetVince()->PlayHint(filenames[_attackPigCue], "");
        _attackPigCue++;
        if (_attackPigCue >= 3)
            _attackPigCue = 0;
        SetState(STATE_SNOOZING);
        break;
    }
    case STATE_WAKING: {
        SetState(STATE_CHARGING);
        // !FAKE: c1xx front end; comma expression with pointer local; Fetch's temp passed through eax before the float pushes (C0348)
        // Stands in for: SoundManager::PlaySound(_stepSounds.Fetch(), 0x20, GetNode(), true, 0.0f, 0.0f);
        // !FAKE: c2 block layout; dummy local; hoists the node load into edi before Fetch (C0348)
        SwampSceneNode* node = GetNode();
        const SwampString* p;
        SoundManager::PlaySound((p = &_stepSounds.Fetch(), *p), 0x20, node, true, 0.0f, 0.0f);
        g_CameraManager->GetCurCam()->SetShakeFactor(0.75f, -1.0f);
        break;
    }
    case STATE_CHARGING:
        if (_bStopping) {
            SetState(STATE_STOPPING);
            _bStopping = false;
        } else {
            GetCritter()->TransitionAnimation(_charging, 0.1f, false, false);
            // !FAKE: c1xx front end; comma expression with pointer local; Fetch's temp passed through eax before the float pushes (C0348)
            // Stands in for: SoundManager::PlaySound(_stepSounds.Fetch(), 0x20, GetNode(), true, 0.0f, 0.0f);
            // !FAKE: c2 block layout; dummy local; hoists the node load into edi before Fetch (C0348)
            SwampSceneNode* node = GetNode();
            const SwampString* p;
            SoundManager::PlaySound((p = &_stepSounds.Fetch(), *p), 0x20, node, true, 0.0f, 0.0f);
            g_CameraManager->GetCurCam()->SetShakeFactor(0.75f, -1.0f);
        }
        break;
    case STATE_STOPPING:
        RegisterTimerEvent(TIMER_HALTED, 0.1f, false);
        GetCritter()->SetCurSpeed(0.0f);
        break;
    case STATE_PRESNOOZE:
        SetState(STATE_SNOOZING);
        break;
    case STATE_FLATTEN:
        SetState(STATE_BOOMING);
        break;
    }
}

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class PowerIconMain : public CritterMain {

    char field_BC[0xD8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(PowerIconMain, 0xD8);

class RewardPowerIconMain : public PowerIconMain {
};
DECOMP_SIZE_ASSERT(RewardPowerIconMain, 0xD8);

class RewardBigPigMain : public RewardPowerIconMain {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    RewardBigPigMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(RewardBigPigMain, 0xD8);

// FUNCTION: USA 0x0007C6E4
void BigPigMain::SoundFinished(const SwampString& name)
{
    // !FAKE: c1xx front end; hand-inline; the free operator==(string, string) template is untagged (C0037)
    // Stands in for: if (_soundSnore && name == _soundSnore->GetName()) {
    if (_soundSnore && name.compare(_soundSnore->GetName()) == 0) {
        _soundSnore->Invalidate();
        _soundSnore = 0;
    }
}

// FUNCTION: USA 0x0007C82C
// PROTOTYPE: PREVIEW 0x004687E8 identical
SwampScript* RewardBigPigMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("docks\\BigPig.cpp", 23) RewardBigPigMain(node);
}

// FUNCTION: USA 0x0007DB30
// ??1BigPigMain: compiler-generated (implicit, no vptr store); emitted by pin_emit_BigPigMain_dtor
class BigPigMain;

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1BigPigMain@@UAE@XZ in this unit (no vptr
// store, so no declared dtor; no matched function odr-uses it); this qualified call odr-uses it instead (matched_set
// [[emitter]] row)
void pin_emit_BigPigMain_dtor(BigPigMain* p)
{
    p->BigPigMain::~BigPigMain();
}

class BasicDoorMain : public CritterMain {
public:
    char field_BC[0x110 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(BasicDoorMain, 0x110);

class bigPigExitDoorsMain : public BasicDoorMain {
public:
    bigPigExitDoorsMain(SwampSceneNode* node);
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

// FUNCTION: USA 0x0007DC26
// PROTOTYPE: PREVIEW 0x00469BCA identical
SwampScript* BigPigMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\docks\\BigPig.h", 11) BigPigMain(node);
}

// FUNCTION: USA 0x0007DC4D
SwampScript* bigPigExitDoorsMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("docks\\BigPig.cpp", 602) bigPigExitDoorsMain(node);
}

// FUNCTION: USA 0x0007DC77
BigPigMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("BigPigMain", creationFunc);
}

// FUNCTION: USA 0x0007DCB3
RewardBigPigMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("RewardBigPigMain", creationFunc);
}

// FUNCTION: USA 0x0007DCEF
bigPigExitDoorsMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("bigPigExitDoorsMain", creationFunc);
}
