#include "../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string();
    basic_string(const E* _Ptr);
    ~basic_string() { _Tidy(true); }
    basic_string& operator=(const basic_string& _Right) { return (assign(_Right)); }
    basic_string& assign(const basic_string& _Right) { return (assign(_Right, 0, npos)); }
    basic_string& assign(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    int compare(const E* _Ptr) const;

    static const unsigned int npos;

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    unsigned int _pad00[0x1C / 4];
};
template <class E, class T, class A> inline bool operator==(const basic_string<E, T, A>& _Left, const E* _Right) // NAME: proto-pdb:default.pdb
{
    return _Left.compare(_Right) == 0;
}
template <class E, class T, class A> inline bool operator!=(const basic_string<E, T, A>& _Left, const E* _Right) // NAME: proto-pdb:default.pdb
{
    return !(_Left == _Right);
}
}
// VC 7.1 <xstring> out-of-class definition: npos folds to a constant push (C0322)
template <class E, class T, class A> const unsigned int std::basic_string<E, T, A>::npos = (unsigned int)(-1);
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class SwampScript;       // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    SwampScript* GetScript() const;

    char field_4[0x8 - 0x4];           // 0x04
    SwampString _Name;                 // 0x08
};
class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb

struct Vector3 { // NAME: proto-pdb:default.pdb
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { ++_RefCount; }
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
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }
    ResourceHandle& operator=(const ResourceHandle&);

    T* _Resource; // 0x00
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

class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    ResourceHandle<AnimationControl> TransitionAnimation(ResourceHandle<AnimationResource>, float, bool, bool);

    char field_24[0x200 - 0x24];       // 0x24
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    float _MaxSpeed;                   // 0x200
    float _CurSpeed;                   // 0x204
    char field_208[0x20C - 0x208];     // 0x208
    Vector3 _Velocity;                 // 0x20C
    char field_218[0x26C - 0x218];     // 0x218
    int _health;                       // 0x26C proto 0x25C
    char field_270[0x288 - 0x270];     // 0x270
    ResourceHandle<AnimationResource> _defaultIdleAnim; // 0x288 proto 0x278
};

class CarriedObject : public Critter { // NAME: proto-pdb:default.pdb
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    char field_28C[0x300 - 0x28C];     // 0x28C (not reached)
    CarriedObject* _carriedObject;     // 0x300 (proto 0x2F0)
    char field_304[0x324 - 0x304];     // 0x304 (not reached)
    float _oldMaxSpeed;                // 0x324 (proto 0x314)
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
    void RegisterFrameTick();

    char field_4[0x1C];    // 0x04
    SwampSceneNode* _node; // 0x20
    char field_24[0x28];   // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual void Load(const BeepTDF&);                             // vtable+0x54
    virtual SwampString Save();                                    // vtable+0x58
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C

    Critter* GetCritter() { return (Critter*)_node; }

    int _state;                // 0x4C
    char field_50[0xBC - 0x50]; // 0x50
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class VinceShared : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    Vince* GetVince() { return (Vince*)_node; }

    char field_BC[0xE4 - 0xBC]; // 0xBC
};
DECOMP_SIZE_ASSERT(VinceShared, 0xE4);

class VinceMain : public VinceShared { // NAME: proto-pdb:default.pdb
public:
    VinceMain(SwampSceneNode* node, int dummy);
    virtual ~VinceMain();
    virtual void Message(SwampScript*, int, void*);
    virtual void AnimationFinished();
    virtual void SecondaryAnimationFinished();
    virtual void SecondaryAnimationInterrupted();
    virtual void AnimationTrigger(const SwampString&, float, float, unsigned int);
    virtual void SoundFinished(const SwampString&);
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);
    virtual void SetState(int);

    char field_E4[0xF0 - 0xE4];                  // 0xE4
    ResourceHandle<AnimationResource> _animWalk; // 0xF0
    char field_F4[0x11C - 0xF4];                 // 0xF4
    ResourceHandle<AnimationResource> _animFallOfDoom; // 0x11C
    char field_120[0x134 - 0x120];               // 0x120
    ResourceHandle<AnimationResource> _animNormalIdle; // 0x134
    char field_138[0x18C - 0x138];               // 0x138
};
DECOMP_SIZE_ASSERT(VinceMain, 0x18C);

class VinceCarryHeavy : public VinceMain { // NAME: proto-pdb:default.pdb
public:
    VinceCarryHeavy(SwampSceneNode* node);
    virtual bool LosingControl(const SwampString& newname);
    virtual void InvalidateScript();
    virtual void FrameTick();
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void AnimationFinished();

    float _gruntTimer;              // 0x18C
    SwampString _carriedObject;     // 0x190
};
DECOMP_SIZE_ASSERT(VinceCarryHeavy, 0x1AC);

// FUNCTION: USA 0x00127519
// NAME: proto-pdb:default.pdb
VinceCarryHeavy::VinceCarryHeavy(SwampSceneNode* node) : VinceMain(node, 0)
{
    RegisterFrameTick();
    GetCritter()->_CurSpeed = 0.0f;
    Vector3 vel = GetCritter()->_Velocity;
    vel.z = 0.0f;
    vel.x = 0.0f;
    if (!(vel.y < 0.0f))
        vel.y = 0.0f;
    GetCritter()->_Velocity = vel;
    _animWalk = g_swamp->GetAnimationManager().Load("vince_flour_walk");
    _animNormalIdle = g_swamp->GetAnimationManager().Load("vince_idle_heavy");
    _animFallOfDoom = g_swamp->GetAnimationManager().Load("vince_tumblefall");
    _gruntTimer = 0.0f;
    GetVince()->_oldMaxSpeed = GetVince()->_MaxSpeed;
    GetVince()->_MaxSpeed = GetVince()->_oldMaxSpeed * 0.5f;
    _carriedObject = GetVince()->_carriedObject->_Name;
    GetCritter()->TransitionAnimation(_animNormalIdle, 0.1f, true, false);
    _state = 0;
    GetCritter()->_CurSpeed = 0.0f;
}

// ??_GVinceCarryHeavy (alias ??_EVinceCarryHeavy): compiler-generated with the vtable VinceCarryHeavy's ctor emits
// FUNCTION: USA 0x001276EA
// NAME: proto-pdb:default.pdb
class VinceCarryHeavy;

// FUNCTION: USA 0x00126FC4
// PROTOTYPE: PREVIEW 0x0050FB2C identical
// NAME: proto-pdb:default.pdb
void VinceCarryHeavy::Message(SwampScript* source, int message, void* data)
{
    VinceMain::Message(source, message, data);
    if (message == 0x14)
        GetCritter()->StartAnimation(_animWalk, true, false);
}

// FUNCTION: USA 0x00126FF6
// NAME: proto-pdb:default.pdb
void VinceCarryHeavy::AnimationFinished()
{
    switch (_state) {
    case 0:
        break;
    case 0xD:
        SetState(0);
        GetCritter()->StartAnimation(_animWalk, true, false);
        break;
    case 0x15:
        GetCritter()->TransitionAnimation(_animNormalIdle, 0.1f, true, false);
        _state = 0;
        GetCritter()->_CurSpeed = 0.0f;
        break;
    case 0x16:
        InvalidateScript();
        break;
    default:
        VinceMain::AnimationFinished();
        break;
    }
}

// FUNCTION: USA 0x00127088
// NAME: proto-pdb:default.pdb
bool VinceCarryHeavy::LosingControl(const SwampString& newname)
{
    if (newname != "noscript" && newname != "") {
        // !FAKE: c2 register allocation; dummy local; without it cl zeroes ecx and sets cl, retail sets al from cmp imm 0 (match_one 86.05 -> 100, probe_form)
        bool v0 = GetCritter()->_health <= 0;
        return v0;
    }
    return true;
}

// FUNCTION: USA 0x001274C8
// NAME: proto-pdb:default.pdb
void VinceCarryHeavy::InvalidateScript()
{
    bool v0 = _node->GetScript() == this;
    VinceMain::InvalidateScript();
    if (v0)
        // !FAKE: inliner; temporary copy; retail inlines Critter::GetDefaultIdleAnim, which CrawdadJimmys.cpp defines out of line (0x19E39), no before/after recorded
        // Stands in for: GetCritter()->StartAnimation(GetCritter()->GetDefaultIdleAnim(), false, false);
        GetCritter()->StartAnimation(ResourceHandle<AnimationResource>(GetCritter()->_defaultIdleAnim), false, false);
}
