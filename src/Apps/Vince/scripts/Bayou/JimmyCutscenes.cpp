// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

struct Vector3 {
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Quaternion {
    Quaternion(const Vector3& v) { Set(v); }
    void Set(const Vector3& facing);

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

class SwampScript;

class SwampSceneNode {
public:
    const Quaternion& SetRotation(const Quaternion& q);
    const Quaternion& SetFacing(const Vector3& facing);
    SwampScript* GetScript() const;
};

// FUNCTION: USA 0x0001B133
const Quaternion& SwampSceneNode::SetFacing(const Vector3& facing)
{
    return SetRotation(Quaternion(facing));
}

class SwampScript;
class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
class AnimCam;

class ResourceBase {
public:
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
};

class AnimationResource : public ResourceBase {
};

class AnimationControl;

template <class T> class ResourceHandle {
public:
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }

    T* _Resource;                      // 0x00
};

template <class T> class ResourceManager {
public:
    ResourceHandle<T> Load(const SwampString& name);
};

class AnimationManager : public ResourceManager<AnimationResource> {
};

class Swamp {
public:
    AnimationManager& GetAnimationManager() const { return *_animationManager; }

    char field_0[0x18];                // 0x00 (not reached)
    AnimationManager* _animationManager; // 0x18
};
extern Swamp* g_swamp;

class GatorNode : public SwampSceneNode { // (.. SwampSceneNode chain; not reached)
public:
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
};

class Critter : public GatorNode {
};

class Vince : public Critter {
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

    char field_4[0x4C - 0x4];          // 0x04 (not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CutsceneDriver : public SwampScript {
public:
    virtual void AnimationFinished(unsigned int);                  // vtable+0x64
    virtual void AnimationTrigger(unsigned int, const SwampString&, float, float, unsigned int); // vtable+0x68
    virtual void Init();                                           // vtable+0x6C
    virtual void Cleanup();                                        // vtable+0x70
    virtual void SetState(int);                                    // vtable+0x74
protected:
    AnimCam* NewCamera(const SwampString&);
    void StateTransition(unsigned int id, int lastState);
public:

    char field_4C[0x54 - 0x4C];        // 0x4C (_cam .. _autostop; not reached)
    int _state;                        // 0x54
    char field_58[0x5C - 0x58];        // 0x58 (_cameraShake; not reached)
    SwampString _cameraName;           // 0x5C
};
DECOMP_SIZE_ASSERT(CutsceneDriver, 0x78);

// FUNCTION: USA 0x0001B157
// PROTOTYPE: PREVIEW 0x0040A3D8 identical
// ??1CutsceneDriver: compiler-generated (implicit, no vptr store); emitted by pin_emit_CutsceneDriver_dtor
class CutsceneDriver;

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1CutsceneDriver@@UAE@XZ in this unit (no vptr
// store, so no declared dtor; no matched function odr-uses it); this qualified call odr-uses it instead (matched_set
// [[emitter]] row)
void pin_emit_CutsceneDriver_dtor(CutsceneDriver* p)
{
    p->CutsceneDriver::~CutsceneDriver();
}

class JimmyChallengeCutscene : public CutsceneDriver {
public:
    enum States {
        STATE_J_INTRO = 0x0,
        STATE_V_OK = 0x1,
        STATE_V_OK2 = 0x2,
        STATE_GATE = 0x3,
        STATE_LAST = 0x4
    };
    JimmyChallengeCutscene(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
    virtual void SetState(int state);

    Vince* _vince;                     // 0x78
    Critter* _jimmy;                   // 0x7C
    Critter* _gate;                    // 0x80
    bool _wasWhammyReady;              // 0x84
};
DECOMP_SIZE_ASSERT(JimmyChallengeCutscene, 0x88);

class FireFlyNode;

class JimmyEvilPlanCutscene : public CutsceneDriver {
public:
    enum Ids {
        ID_VINCE = 0x1
    };
    enum States {
        STATE_V_FART = 0x7,
        STATE_LAST = 0xe
    };
    JimmyEvilPlanCutscene(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    virtual void AnimationFinished(unsigned int id);

    Vince* _vince;                     // 0x78
    Critter* _jimmy;                   // 0x7C
    Critter* _vane;                    // 0x80
    GatorNode* _kosmo;                 // 0x84
    FireFlyNode* _storm;               // 0x88
    bool _wasWhammyReady;              // 0x8C
    bool _didfart;                     // 0x8D
};
DECOMP_SIZE_ASSERT(JimmyEvilPlanCutscene, 0x90);

// FUNCTION: USA 0x0001BF88
#ifdef NON_MATCHING
// best: match_one bytes match (masked 0), objdiff 8.0: the cut symbol spans the unsymboled next function 0x0001BFFF
// (vtable slot +0x74 SetState, C0085); needs a pin at 0x0001BFFF
void JimmyEvilPlanCutscene::AnimationFinished(unsigned int id)
{
    StateTransition(id, STATE_LAST);
    if (id == ID_VINCE && _state == STATE_V_FART && !_didfart) {
        _didfart = true;
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_FR_fart"), false, false);
    }
}
#endif

// FUNCTION: USA 0x0001BAD9
void JimmyChallengeCutscene::SetState(int state)
{
    switch (state) {
    case STATE_J_INTRO:
        NewCamera("camera_01_JC");
        _jimmy->StartAnimation(g_swamp->GetAnimationManager().Load("crawdadJimmy_fanRaceIntro"), false, false);
        break;
    case STATE_V_OK:
        NewCamera("camera_02_JC");
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_FR_01_ok_ok"), false, false);
        break;
    case STATE_V_OK2:
        NewCamera("camera_03_JC");
        break;
    case STATE_GATE:
        NewCamera("camera_04_JC");
        _gate->GetScript()->Message(this, 0x14, 0);
        break;
    }
    _state = state;
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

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

class VinceMeetsJimmyCutscene : public CutsceneDriver {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    VinceMeetsJimmyCutscene(SwampSceneNode* node);
private:
    char field_78[0x84 - 0x78];        // 0x78 (not reached)
};
DECOMP_SIZE_ASSERT(VinceMeetsJimmyCutscene, 0x84);

// FUNCTION: USA 0x0001C6F6
SwampScript* VinceMeetsJimmyCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("CrawdadJimmys\\JimmyCutscenes.cpp", 19) VinceMeetsJimmyCutscene(node);
}

// FUNCTION: USA 0x0001C71D
SwampScript* JimmyChallengeCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("CrawdadJimmys\\JimmyCutscenes.cpp", 185) JimmyChallengeCutscene(node);
}

// FUNCTION: USA 0x0001C747
SwampScript* JimmyEvilPlanCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("CrawdadJimmys\\JimmyCutscenes.cpp", 326) JimmyEvilPlanCutscene(node);
}

// FUNCTION: USA 0x0001C771
VinceMeetsJimmyCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceMeetsJimmyCutscene", creationFunc);
}

// FUNCTION: USA 0x0001C7AD
JimmyChallengeCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("JimmyChallengeCutscene", creationFunc);
}

// FUNCTION: USA 0x0001C7E9
JimmyEvilPlanCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("JimmyEvilPlanCutscene", creationFunc);
}
