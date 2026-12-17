#include "../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    int compare(const E* _Ptr) const;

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
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class SwampScript;       // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    SwampScript* GetScript() const;
};
class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
struct Vector3;              // NAME: proto-pdb:default.pdb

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

    T* _Resource; // 0x00
};

class GatorNode { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    ResourceHandle<AnimationControl> TransitionAnimation(ResourceHandle<AnimationResource>, float, bool, bool);

    char field_0[0x200];               // 0x00
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    float _MaxSpeed;                   // 0x200
    float _CurSpeed;                   // 0x204
    char field_208[0x26C - 0x208];     // 0x208
    int _health;                       // 0x26C proto 0x25C
    char field_270[0x288 - 0x270];     // 0x270
    ResourceHandle<AnimationResource> _defaultIdleAnim; // 0x288 proto 0x278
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

    char field_4[0x1C];    // 0x04
    SwampSceneNode* _node; // 0x20
    char field_24[0x28];   // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C

    Critter* GetCritter() { return (Critter*)_node; }

    int _state;                 // 0x4C
    char field_50[0xBC - 0x50]; // 0x50
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class VinceShared : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    char field_BC[0xE4 - 0xBC]; // 0xBC
};
DECOMP_SIZE_ASSERT(VinceShared, 0xE4);

class VinceMain : public VinceShared { // NAME: proto-pdb:default.pdb
public:
    virtual void Message(SwampScript*, int, void*);
    virtual void AnimationFinished();

    char field_E4[0xF0 - 0xE4];                  // 0xE4
    ResourceHandle<AnimationResource> _animWalk; // 0xF0
    char field_F4[0x134 - 0xF4];                 // 0xF4
    ResourceHandle<AnimationResource> _animNormalIdle; // 0x134
    char field_138[0x18C - 0x138];               // 0x138
};
DECOMP_SIZE_ASSERT(VinceMain, 0x18C);

class VinceCarryHeavy : public VinceMain { // NAME: proto-pdb:default.pdb
public:
    virtual bool LosingControl(const SwampString& newname);
    virtual void InvalidateScript();
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void AnimationFinished();

    float _gruntTimer;              // 0x18C
    char field_190[0x1AC - 0x190];   // 0x190 std::basic_string _carriedObject
};
DECOMP_SIZE_ASSERT(VinceCarryHeavy, 0x1AC);

// FUNCTION: USA 0x00127519
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: not drafted (T14.c4, 8.4 T6.c4 vtable screens, 0 attempts); rule wall: slot +00 0x001276EA (??_G) of ??_7VinceCarryHeavy 0x001F7548 unnamed
// need: ??_GVinceCarryHeavy@@UAEPAXI@Z pin at 0x001276EA (held for 8.4 T12); slots +10 +2C +60 pinned at 8.4 T3; cause: rule wall
VinceCarryHeavy::VinceCarryHeavy(SwampSceneNode* node)
{
    // not drafted
}
#endif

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
