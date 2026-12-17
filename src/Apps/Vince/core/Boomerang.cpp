#include "../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string(const E* ptr);
    ~basic_string() { _Tidy(true); }

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    char _pad00[0x1C];
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class BeepTDF;               // NAME: proto-pdb:default.pdb
class SwampSceneNode;        // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
struct Vector3;              // NAME: proto-pdb:default.pdb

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

    char field_4[0x1C];                // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class Critter;               // NAME: proto-pdb:default.pdb

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual ~CritterMain();
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
protected:
    virtual void SetState(int);                                    // vtable+0x6C
public:
    Critter* GetCritter() { return (Critter*)_node; }

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

// FUNCTION: USA 0x00122728
// PROTOTYPE: PREVIEW 0x0050B3FB identical
// NAME: proto-pdb:default.pdb
class PotionOfKnowledgeMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    PotionOfKnowledgeMain(SwampSceneNode* node);
    virtual bool TestActivate() const;
    virtual void Activate();
    virtual void Message(SwampScript*, int, void*);
    virtual void Load(const BeepTDF&);
    virtual SwampString Save();

    SwampString _activatorName;        // 0xBC
    SwampString _dialogue;             // 0xD8
    int _move;                         // 0xF4
};
DECOMP_SIZE_ASSERT(PotionOfKnowledgeMain, 0xF8);

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1PotionOfKnowledgeMain@@UAE@XZ in this unit (no
// vptr store, so no declared dtor: declared form 92.31 with the vptr store; no matched function odr-uses it); this
// qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_PotionOfKnowledgeMain_dtor(PotionOfKnowledgeMain* p)
{
    p->PotionOfKnowledgeMain::~PotionOfKnowledgeMain();
}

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
    ResourceHandle() : _Resource(0) {}
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }

    T* _Resource;                      // 0x00
};

class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

class AnimationControl;      // NAME: proto-pdb:default.pdb
struct AABox;                // NAME: proto-pdb:default.pdb
struct Quaternion;           // NAME: proto-pdb:default.pdb
class Matrix;                // NAME: proto-pdb:default.pdb

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString& name);
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};

class ModelManager : public ResourceManager<ModelResource> { // NAME: proto-pdb:default.pdb
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    AnimationManager& GetAnimationManager() const { return *_animationManager; }
    ModelManager& GetModelManager() const { return *_modelManager; }

    char field_0[0x18];                // 0x00
    AnimationManager* _animationManager; // 0x18
    char field_1C[0x28 - 0x1C];        // 0x1C
    ModelManager* _modelManager;       // 0x28
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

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
    void InvalidateChildren();

    char field_4[0xA4 - 0x4];          // 0x04
};

class CollidableNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float) const; // vtable+0x24
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode*, const Vector3&) const; // vtable+0x28
    virtual bool DoesJorgeRepelMe(const SwampSceneNode*, bool) const; // vtable+0x2C
};

class GatorNode : public CollidableNode { // NAME: proto-pdb:default.pdb
public:
    virtual void SetModel(const ResourceHandle<ModelResource>&);   // vtable+0x30
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    ResourceHandle<AnimationControl>& StartSecondaryAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
};

class CarriedObjectMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    virtual ~CarriedObjectMain();

    char field_BC[0xF8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(CarriedObjectMain, 0xF8);

// FUNCTION: USA 0x001228EC
// NAME: proto-pdb:default.pdb
class BoomerangMain : public CarriedObjectMain { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<AnimationResource> _spin; // 0xF8
    char field_FC[0x11C - 0xFC];       // 0xFC (_destDist .. _swingCount; not reached)
};
DECOMP_SIZE_ASSERT(BoomerangMain, 0x11C);

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1BoomerangMain@@UAE@XZ in this unit (no vptr
// store, so no declared dtor; no matched function odr-uses it); this qualified call odr-uses it instead (matched_set
// [[emitter]] row)
void pin_emit_BoomerangMain_dtor(BoomerangMain* p)
{
    p->BoomerangMain::~BoomerangMain();
}

class Vince { // NAME: proto-pdb:default.pdb
public:
    void PlayHint(const SwampString& name, const SwampString& onscreentext);
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00 (not reached)
    Vince* _vinceCache;                // 0x28
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class potion_boomerangMain : public PotionOfKnowledgeMain { // NAME: proto-pdb:default.pdb
public:
    potion_boomerangMain(SwampSceneNode* node);
    virtual void Activate();
};

// FUNCTION: USA 0x00123308
// NAME: proto-pdb:default.pdb
potion_boomerangMain::potion_boomerangMain(SwampSceneNode* node)
    : PotionOfKnowledgeMain(node)
{
    _node->InvalidateChildren();
    GetCritter()->SetModel(g_swamp->GetModelManager().Load("boomerangPin_base"));
    GetCritter()->StartAnimation(g_swamp->GetAnimationManager().Load("boomerangPin_airspin"), true, false);
    GetCritter()->StartSecondaryAnimation(ResourceHandle<AnimationResource>(), false, false);
    _move = 2;
}

// FUNCTION: USA 0x001233E0
// PROTOTYPE: PREVIEW 0x0050BFA9 identical
// NAME: proto-pdb:default.pdb
void potion_boomerangMain::Activate()
{
    pManager->GetVince()->PlayHint("charmaine_bm_gt_01", "");
    PotionOfKnowledgeMain::Activate();
}
