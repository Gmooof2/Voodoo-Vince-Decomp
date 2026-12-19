#include "../../../../include/decomp.h"
namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string { // NAME: proto-pdb:default.pdb
public:
    basic_string(const E* _Ptr);
    ~basic_string() { _Tidy(true); }
protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

    char field_0[0x1C];                // 0x00
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;
DECOMP_SIZE_ASSERT(SwampString, 0x1C);

class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
struct Vector3;              // NAME: proto-pdb:default.pdb
class SwampSceneNode;        // NAME: proto-pdb:default.pdb
class AnimationControl;      // NAME: proto-pdb:default.pdb
class AnimCam;               // NAME: proto-pdb:default.pdb

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }

    T* _Resource;                      // 0x00
};
DECOMP_SIZE_ASSERT(ResourceHandle<AnimationResource>, 0x4);

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString&);
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    AnimationManager& GetAnimationManager() const { return *_animationManager; }

    char field_0[0x18];                // 0x00
    AnimationManager* _animationManager; // 0x18
    char field_1C[0x68 - 0x1C];        // 0x1C (not reached)
};
DECOMP_SIZE_ASSERT(Swamp, 0x68);
extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class GatorNode { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    void SetAnimSpeed(float speed);

    char field_0[0x200];               // 0x00 (CollidableCylinder base .. GatorNode members; not reached)
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    char field_200[0x204 - 0x200];     // 0x200 (_MaxSpeed; not reached)
    float _CurSpeed;                   // 0x204
};

// retail layout (C0147): retail Vince members sit 0x10 above the prototype's
class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    void StayIdle(bool b);

    char field_208[0x316 - 0x208];     // 0x208 (Critter tail .. _inWater; not reached)
    bool _pause;                       // 0x316 (proto 0x306)
};

class SwampScript { // NAME: proto-pdb:default.pdb
public:
    enum CollisionType { // NAME: proto-pdb:default.pdb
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

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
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

class CutsceneDriver : public SwampScript { // NAME: proto-pdb:default.pdb
protected:
    AnimCam* NewCamera(const SwampString&);

    char field_4C[0x54 - 0x4C];        // 0x4C (_cam .. _autostop; not reached)
    int _state;                        // 0x54
    char field_58[0x78 - 0x58];        // 0x58 (_cameraShake, _cameraName; not reached)
};
DECOMP_SIZE_ASSERT(CutsceneDriver, 0x78);

class HannaPreludeCutscene : public CutsceneDriver { // NAME: proto-pdb:default.pdb
public:
    HannaPreludeCutscene(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    enum States { // NAME: proto-pdb:default.pdb
        STATE_V_DROPSIN = 0,
        STATE_V_GETSUP = 1,
        STATE_LAST = 2
    };
private:
    virtual void SetState(int state);
    static SwampScript* creationFunc(SwampSceneNode* node);

    Vince* _vince;                     // 0x78
    char field_7C[0x80 - 0x7C];        // 0x7C (_wasWhammyReady; not reached)
};
DECOMP_SIZE_ASSERT(HannaPreludeCutscene, 0x80);

class HannaDeathCutscene : public CutsceneDriver { // NAME: proto-pdb:default.pdb
public:
    HannaDeathCutscene(SwampSceneNode* node);
private:
    virtual void SetState(int state);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    static SwampScript* creationFunc(SwampSceneNode* node);

    Vince* _vince;                     // 0x78
    Critter* _hannah;                  // 0x7C
    char field_80[0x84 - 0x80];        // 0x80 (_wasWhammyReady; not reached)
};
DECOMP_SIZE_ASSERT(HannaDeathCutscene, 0x84);

// FUNCTION: USA 0x0002B830
// PROTOTYPE: PREVIEW 0x0041A354 near-identical
// NAME: proto-pdb:default.pdb
void Vince::StayIdle(bool b)
{
    _pause = b;
    if (b) {
        SetAnimSpeed(0.0f);
        _CurSpeed = 0.0f;
    } else {
        SetAnimSpeed(1.0f);
    }
}

// FUNCTION: USA 0x0002B92C
// NAME: proto-pdb:default.pdb
SwampScript* HannaPreludeCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("HurricaneHanna\\HannaCutscenes.cpp", 19) HannaPreludeCutscene(node);
}

// FUNCTION: USA 0x0002BB08
// NAME: proto-pdb:default.pdb
void HannaPreludeCutscene::SetState(int state)
{
    switch (state) {
    case STATE_V_DROPSIN:
        NewCamera("camera_hi01");
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_FR_HH_dropIn"), false, false);
        break;
    case STATE_V_GETSUP:
        NewCamera("camera_hi02");
        break;
    }
    _state = state;
}

// FUNCTION: USA 0x0002BE17
// NAME: proto-pdb:default.pdb
void HannaDeathCutscene::SetState(int state)
{
    switch (state) {
    case 0:
        NewCamera("camera_hd01");
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_idle01"), true, false);
        _hannah->StartAnimation(g_swamp->GetAnimationManager().Load("hannah_death"), false, false);
        break;
    }
    _state = state;
}

// FUNCTION: USA 0x0002BF07
// PROTOTYPE: PREVIEW 0x0041A9A5 identical
// NAME: proto-pdb:default.pdb
SwampScript* HannaDeathCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("HurricaneHanna\\HannaCutscenes.cpp", 136) HannaDeathCutscene(node);
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};


// FUNCTION: USA 0x0002BF31
// NAME: proto-pdb:default.pdb
HannaPreludeCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("HannaPreludeCutscene", creationFunc);
}

// FUNCTION: USA 0x0002BF6D
// NAME: proto-pdb:default.pdb
HannaDeathCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("HannaDeathCutscene", creationFunc);
}
