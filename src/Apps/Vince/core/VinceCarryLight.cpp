#include "../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string();
    basic_string(const E* ptr);
    ~basic_string() { _Tidy(true); }
    basic_string& operator=(const basic_string& _Right) { return (assign(_Right)); }
    basic_string& assign(const basic_string& _Right) { return (assign(_Right, 0, npos)); }
    basic_string& assign(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);

    static const unsigned int npos;

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    char _pad00[0x1C];
};
}
// VC 7.1 <xstring> out-of-class definition: npos folds to a constant push (C0322)
template <class E, class T, class A> const unsigned int std::basic_string<E, T, A>::npos = (unsigned int)(-1);
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

struct Vector3;              // NAME: proto-pdb:default.pdb

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
};

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    ResourceHandle& operator=(const ResourceHandle&);

    T* _Resource;                      // 0x00
};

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
    char field_1C[0x68 - 0x1C];        // 0x1C
};
DECOMP_SIZE_ASSERT(Swamp, 0x68);

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb

enum VinceAnimState { // NAME: proto-pdb:default.pdb
    STATE_PICKINGUP = 0x15,
    STATE_DROPPING = 0x16
};

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    SwampSceneNode* GetParent() { return _Parent; }

    char field_4[0x8 - 0x4];           // 0x04
    SwampString _Name;                 // 0x08
    SwampSceneNode* _Parent;           // 0x24
};

class Critter : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};

class CarriedObject : public Critter { // NAME: proto-pdb:default.pdb
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    char field_28[0x300 - 0x28];       // 0x28 (not reached)
    CarriedObject* _carriedObject;     // 0x300 (proto 0x2F0)
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString& name);
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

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

    void RegisterFrameTick();

    char field_4[0x20 - 0x4];          // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x4C - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual ~CritterMain();
    virtual void Message(SwampScript*, int, void*);                // vtable+0x34
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x4C
    virtual void Load(const BeepTDF&);                             // vtable+0x54
    virtual SwampString Save();                                    // vtable+0x58
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
protected:
    virtual void SetState(int);                                    // vtable+0x6C
public:

    int _state;                        // 0x4C
    char field_50[0xBC - 0x50];        // 0x50
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class VinceShared : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    virtual ~VinceShared();
    virtual void SetState(int);                                    // vtable+0x6C
    virtual void Message(SwampScript*, int, void*);                // vtable+0x34
    virtual void AnimationTrigger(const SwampString&, float, float, unsigned int); // vtable+0x28
    Vince* GetVince() { return (Vince*)_node; }

    char field_BC[0xE4 - 0xBC];        // 0xBC
};
DECOMP_SIZE_ASSERT(VinceShared, 0xE4);

class VinceMain : public VinceShared { // NAME: proto-pdb:default.pdb
public:
    VinceMain(SwampSceneNode* node, int dummy);
    virtual ~VinceMain();
    virtual void InvalidateScript();
    virtual void FrameTick();
    virtual void AnimationFinished();
    virtual void SecondaryAnimationFinished();
    virtual void SecondaryAnimationInterrupted();
    virtual void AnimationTrigger(const SwampString&, float, float, unsigned int);
    virtual bool LosingControl(const SwampString&);
    virtual void Message(SwampScript*, int, void*);
    virtual void SoundFinished(const SwampString&);
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);
    virtual void SetState(int);
protected:
    void CacheAnims();
public:

    int _idleCount;                    // 0xE4
    ResourceHandle<AnimationResource> _animJump; // 0xE8
    ResourceHandle<AnimationResource> _animFloat; // 0xEC
    ResourceHandle<AnimationResource> _animWalk; // 0xF0
    ResourceHandle<AnimationResource> _animRun; // 0xF4
    char field_F8[0x108 - 0xF8];       // 0xF8 (_animDamage, _animAirDamage; not reached)
    ResourceHandle<AnimationResource> _animDoubleJump; // 0x108
    ResourceHandle<AnimationResource> _animFlourWalk; // 0x10C
    ResourceHandle<AnimationResource> _animObjectWalk; // 0x110
    ResourceHandle<AnimationResource> _animObjectWalkInjured; // 0x114
    ResourceHandle<AnimationResource> _animObjectRun; // 0x118
    ResourceHandle<AnimationResource> _animFallOfDoom; // 0x11C
    ResourceHandle<AnimationResource> _animFreeFall; // 0x120
    ResourceHandle<AnimationResource> _animWalkInjured; // 0x124
    ResourceHandle<AnimationResource> _animObjectIdle; // 0x128
    ResourceHandle<AnimationResource> _animInjuredObjectIdle; // 0x12C
    ResourceHandle<AnimationResource> _animInjuredIdle; // 0x130
    ResourceHandle<AnimationResource> _animNormalIdle; // 0x134
    char field_138[0x18C - 0x138];     // 0x138 (not reached)
};
DECOMP_SIZE_ASSERT(VinceMain, 0x18C);

class VinceCarryLight : public VinceMain { // NAME: proto-pdb:default.pdb
public:
    VinceCarryLight(SwampSceneNode* node);
    virtual void AnimationFinished();
    virtual void FrameTick();

    SwampString _carriedObject;        // 0x18C
};
DECOMP_SIZE_ASSERT(VinceCarryLight, 0x1A8);

// FUNCTION: USA 0x00129E56
// NAME: proto-pdb:default.pdb
VinceCarryLight::VinceCarryLight(SwampSceneNode* node) : VinceMain(node, 0)
{
    CacheAnims();
    _animDoubleJump = g_swamp->GetAnimationManager().Load("vince_gbcml_flip");
    _animNormalIdle = g_swamp->GetAnimationManager().Load("vince_gbcml_idle01");
    _animJump = g_swamp->GetAnimationManager().Load("vince_gbcml_jumpfloat");
    _animFloat = g_swamp->GetAnimationManager().Load("vince_gbcml_jumpfloat");
    _animRun = g_swamp->GetAnimationManager().Load("vince_gbcml_run");
    _animWalk = g_swamp->GetAnimationManager().Load("vince_gbcml_walk");
    _animObjectWalk = g_swamp->GetAnimationManager().Load("vince_gbcml_walk");
    _animObjectRun = g_swamp->GetAnimationManager().Load("vince_gbcml_run");
    _animObjectIdle = g_swamp->GetAnimationManager().Load("vince_gbcml_idle01");
    RegisterFrameTick();
    _carriedObject = GetVince()->_carriedObject->_Name;
    SetState(STATE_PICKINGUP);
}

// ??_GVinceCarryLight: compiler-generated with the vtable VinceCarryLight's ctor emits (C0024; 7.5 T16.c2)
// FUNCTION: USA 0x0012A10D
// NAME: proto-pdb:default.pdb
class VinceCarryLight;

// FUNCTION: USA 0x00129DEE
// PROTOTYPE: PREVIEW 0x0051285F identical
// NAME: proto-pdb:default.pdb
void VinceCarryLight::AnimationFinished()
{
    if (pManager->Find(_carriedObject)->GetParent() != _node)
        InvalidateScript();
    else
        VinceMain::AnimationFinished();
}

// FUNCTION: USA 0x00129E19
// PROTOTYPE: PREVIEW 0x0051288A identical
// NAME: proto-pdb:default.pdb
void VinceCarryLight::FrameTick()
{
    // !FAKE: c1xx front end; stand-in local; the PDB records no local, one Find result is tested then read
    Critter* p = pManager->Find(_carriedObject);
    if (!p || (p->GetParent() != _node && _state != STATE_PICKINGUP && _state != STATE_DROPPING))
        InvalidateScript();
    VinceMain::FrameTick();
}
