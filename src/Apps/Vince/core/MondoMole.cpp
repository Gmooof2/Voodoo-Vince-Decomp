#include "../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string(const E* _Ptr);
    ~basic_string() { _Tidy(true); }
    int compare(const E* _Ptr) const;
protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    unsigned int _pad00[0x1C / 4];
};
template <class E, class T, class A>
inline bool operator==(const basic_string<E, T, A>& _Left, const E* _Right)
{
    return _Left.compare(_Right) == 0;
}
template <class T, class A = allocator<T> > class deque { // NAME: proto-pdb:default.pdb
public:
    deque() : _Map(0), _Mapsize(0), _Myoff(0), _Mysize(0) {}
    ~deque() { _Tidy(); }

protected:
    void _Tidy();

private:
    char _Alval;                       // 0x00
    T** _Map;                          // 0x04
    unsigned int _Mapsize;             // 0x08
    unsigned int _Myoff;               // 0x0C
    unsigned int _Mysize;              // 0x10
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
struct Vector3;              // NAME: proto-pdb:default.pdb
struct AABox;                // NAME: proto-pdb:default.pdb
struct Quaternion;           // NAME: proto-pdb:default.pdb

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { ++_RefCount; }
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    char field_24[0x8];                // 0x24
    float _length;                     // 0x2C
    char field_30[0x4];                // 0x30
};
DECOMP_SIZE_ASSERT(AnimationResource, 0x34);

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    ResourceHandle& operator=(const ResourceHandle& h);
    T& operator()() { return *_Resource; }

    T* _Resource;                      // 0x00
};

class AnimationControl : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef();
    void SetAnimationTime(float time) { _time = time; }
    float GetAnimationLength() const { return _anim._Resource->_length; }

    ResourceHandle<AnimationResource> _anim; // 0x24
    char field_28[0x10];               // 0x28
    float _time;                       // 0x38
    char field_3C[0x68 - 0x3C];        // 0x3C
};
DECOMP_SIZE_ASSERT(AnimationControl, 0x68);

template <class T> class SwampShuffleQueue { // NAME: proto-pdb:default.pdb
public:
    T Fetch();

    std::deque<T> _queue;              // 0x00
};

class MultiAnimation { // NAME: proto-pdb:default.pdb
public:
    void Load(const SwampString& baseName, const char* formatString, int startindex);
    ResourceHandle<AnimationResource> FetchAnim() { return _animQueue.Fetch(); }

    SwampShuffleQueue<ResourceHandle<AnimationResource> > _animQueue; // 0x00
};
DECOMP_SIZE_ASSERT(MultiAnimation, 0x14);

class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    char field_24[0x60 - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(ModelResource, 0x60);

class MultiModel { // NAME: proto-pdb:default.pdb
public:
    void Load(const SwampString& baseName, const char* formatString, int startindex);

    SwampShuffleQueue<ResourceHandle<ModelResource> > _modelQueue; // 0x00
};
DECOMP_SIZE_ASSERT(MultiModel, 0x14);

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString& name);
};

class ModelManager : public ResourceManager<ModelResource> { // NAME: proto-pdb:default.pdb
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    ModelManager& GetModelManager() const { return *_modelManager; }

    char field_0[0x28];                // 0x00
    ModelManager* _modelManager;       // 0x28
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class Globals { // NAME: proto-pdb:default.pdb
public:
    float GetMondoMoleSizeVariance() const { return _mondoMoleSizeVariance; }

    char field_0[0x374];               // 0x00
    float _mondoMoleSizeVariance;      // 0x374
};

extern Globals gSettings; // NAME: proto-pdb:default.pdb

struct Vector3 { // NAME: proto-pdb:default.pdb
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};

struct Quaternion { // NAME: proto-pdb:default.pdb
    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum NodeOptions { // NAME: proto-pdb:default.pdb
        DontDraw = 0x2
    };

    void SetOption(unsigned int option, bool value, bool recursive);
    void SetScale(float f);
    unsigned int GetZone() const;
    virtual ~SwampSceneNode();                                    // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14

    char field_4[0xA4 - 0x4];          // 0x04
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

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
    void UnRegisterFrameTick();

    char field_4[0x1C];                // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class Critter; // NAME: proto-pdb:default.pdb

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    CritterMain(SwampSceneNode* node);
    Critter* GetCritter();
    virtual ~CritterMain();
    virtual void Message(SwampScript*, int, void*);                // vtable+0x34
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x4C
    virtual void Load(const BeepTDF&);                             // vtable+0x54
    virtual SwampString Save();                                    // vtable+0x58
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class CollidableNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void SetCollidable(bool b) { _collidable = b; }

    float _sphereRadius;               // 0xA4
    bool _collidable;                  // 0xA8
};
DECOMP_SIZE_ASSERT(CollidableNode, 0xAC);

class CollidableCylinder : public CollidableNode { // NAME: proto-pdb:default.pdb
public:
    void SetHeight(float h);
    void SetRadius(float r);
    float GetHeight() const { return _height; }
    float GetRadius() const { return _radius; }

    float _height;                    // 0xAC
    float _radius;                     // 0xB0
};
DECOMP_SIZE_ASSERT(CollidableCylinder, 0xB4);

class GatorNode : public CollidableCylinder { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    void SetAnimSpeed(float);
};

// Retail layout (C0147): Critter _isPushedByWhammyRing 0x2B8 -> 0x2C8.
class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    void MakeDead(bool);
    void EnablePushedByWhammyRing(bool b) { _isPushedByWhammyRing = b; }

    char field_B4[0x2C8 - 0xB4];       // 0xB4
    bool _isPushedByWhammyRing;        // 0x2C8 proto 0x2B8
};

inline Critter* CritterMain::GetCritter() { return (Critter*)_node; }

class MonsterMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_MONSTER_KILLED = 0x14
    };
    MonsterMain(SwampSceneNode* node);
    virtual ~MonsterMain();
    virtual void DeathFX();                                        // vtable+0x70

    ResourceHandle<AnimationResource> _animDamage; // 0xBC
    MultiAnimation _multiAnimScared;   // 0xC0
    MultiAnimation _multiAnimDamageSpin; // 0xD4
    MultiAnimation _multiAnimDamagePunch; // 0xE8
    MultiAnimation _multiAnimDamageDeath; // 0xFC
    MultiAnimation _multiAnimDamageHeadSlam; // 0x110
    MultiAnimation _multiAnimFlatten;  // 0x124
    MultiAnimation _multiAnimFrozen;   // 0x138
    MultiAnimation _multiAnimFrozenRecover; // 0x14C
    MultiAnimation _multiAnimTwister;  // 0x160
    MultiAnimation _multiAnimToxic;    // 0x174
    MultiAnimation _multiAnimJackhammer; // 0x188
    MultiAnimation _multiAnimPoked;    // 0x19C
    ResourceHandle<ModelResource> _modelDisintegrate; // 0x1B0
    MultiAnimation _multiAnimDisintegrate; // 0x1B4
    ResourceHandle<ModelResource> _modelCutHorizontal; // 0x1C8
    MultiAnimation _multiAnimCutHorizontal; // 0x1CC
    ResourceHandle<ModelResource> _modelCutVertical; // 0x1E0
    MultiAnimation _multiAnimCutVertical; // 0x1E4
    MultiModel _multiModelGiblets;     // 0x1F8
    MultiAnimation _multiAnimCelebrate; // 0x20C
    char field_220[0x240 - 0x220];     // 0x220
};
DECOMP_SIZE_ASSERT(MonsterMain, 0x240);

class MondoMoundMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_HIDDEN = 0,
        STATE_APPEAR = 1,
        STATE_APPEAR_INSTANT = 2,
        STATE_DISAPPEAR = 3,
        STATE_GOAWAY = 4
    };
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_GOAWAY = 0x14,
        MESSAGE_APPEAR = 0x15,
        MESSAGE_APPEAR_INSTANT = 0x16,
        MESSAGE_DISAPPEAR = 0x17
    };

    MondoMoundMain(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void AnimationFinished();
    virtual void Load(const BeepTDF&);
    virtual void SetState(int);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:

    MultiAnimation _multiAnimMoundAppear;    // 0xBC
    MultiAnimation _multiAnimMoundDisappear; // 0xD0
};
DECOMP_SIZE_ASSERT(MondoMoundMain, 0xE4);

class MondoMoleMain : public MonsterMain { // NAME: proto-pdb:default.pdb
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE_REST = 0,
        STATE_IDLE_READY = 1,
        STATE_IDLE_LAUGH = 2,
        STATE_HIDE_REST = 3,
        STATE_HIDE_READY = 4,
        STATE_WINDUP = 5,
        STATE_ATTACK = 6,
        STATE_ATTACK_DANGEROUS = 7,
        STATE_ATTACK_FINISH = 8,
        STATE_DAMAGE = 9,
        STATE_APPEAR1 = 0xA,
        STATE_APPEAR2 = 0xB,
        STATE_DISAPPEAR = 0xC,
        STATE_BLOCK_START = 0xD,
        STATE_BLOCK_HOLD = 0xE,
        STATE_BLOCK_END = 0xF,
        STATE_CELEBRATE = 0x10,
        STATE_DEAD = 0x11
    };
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_HIDE_REST = 0,
        TIMER_BORED = 1,
        TIMER_APPEAR = 2,
        TIMER_IDLE_REST = 3,
        TIMER_IDLE_FINISH = 4,
        TIMER_BLOCK_HOLD = 5
    };

    MondoMoleMain(SwampSceneNode* node);
    virtual ~MondoMoleMain();
    virtual void Activate();
    virtual void Deactivate();
    virtual void TimerEvent(unsigned int timerId);
    virtual void AnimationFinished();
    virtual void AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone);
    virtual void SetState(int);
    virtual void DeathFX();
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:

    Critter* GetMole() { return (Critter*)_node; }

    bool _active;                    // 0x240
    float _targetTimer;                // 0x244
    MultiAnimation _multiAnimIdle;     // 0x248
    MultiAnimation _multiAnimWindup;   // 0x25C
    MultiAnimation _multiAnimWindupAlt; // 0x270
    MultiAnimation _multiAnimAttack;   // 0x284
    MultiAnimation _multiAnimAttackAlt; // 0x298
    MultiAnimation _multiAnimAppear;   // 0x2AC
    MultiAnimation _multiAnimDisappear; // 0x2C0
    MultiAnimation _multiAnimIdleHurt; // 0x2D4
    MultiAnimation _multiAnimIdleLaugh; // 0x2E8
    MultiAnimation _multiAnimBlockStart; // 0x2FC
    MultiAnimation _multiAnimBlockHold; // 0x310
    MultiAnimation _multiAnimBlockEnd; // 0x324
    Critter* _mound;                   // 0x338
    bool _altAttack;                   // 0x33C
};
DECOMP_SIZE_ASSERT(MondoMoleMain, 0x340);

void* operator new(unsigned int size, const char* file, int line);

namespace BeepLib { // NAME: proto-pdb:default.pdb
unsigned int Random(); // src proto-pdb:default.pdb Random
double RandomFloat(float, float);
}

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Create(const SwampString& name, const SwampString& scriptname, const char* species,
                    ResourceHandle<ModelResource> mh, const Vector3& loc, const Quaternion& orient, unsigned int zone);
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x0011FC4F
// PROTOTYPE: PREVIEW 0x0050894B identical
// NAME: proto-pdb:default.pdb
void MondoMoleMain::Activate()
{
    if (!_active) {
        _active = true;
        SetState(STATE_HIDE_READY);
        RegisterFrameTick();
    }
}

// FUNCTION: USA 0x0011FC71
// PROTOTYPE: PREVIEW 0x0050896D identical
// NAME: proto-pdb:default.pdb
void MondoMoundMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_GOAWAY:
        SetState(STATE_GOAWAY);
        break;
    case MESSAGE_APPEAR:
        SetState(STATE_APPEAR);
        break;
    case MESSAGE_APPEAR_INSTANT:
        SetState(STATE_APPEAR_INSTANT);
        break;
    case MESSAGE_DISAPPEAR:
        SetState(STATE_DISAPPEAR);
        break;
    default:
        CritterMain::Message(source, message, data);
        break;
    }
}

// FUNCTION: USA 0x0011FC9E
// PROTOTYPE: PREVIEW 0x0050899A identical
// NAME: proto-pdb:default.pdb
void MondoMoleMain::Deactivate()
{
    if (_active) {
        _active = false;
        UnRegisterFrameTick();
        _node->SetOption(SwampSceneNode::DontDraw, true, false);
    }
}

// FUNCTION: USA 0x0011FE29
// PROTOTYPE: PREVIEW 0x00508B25 identical
// NAME: proto-pdb:default.pdb
void MondoMoleMain::AnimationFinished()
{
    switch (_state) {
    case STATE_IDLE_LAUGH:
    case STATE_DAMAGE:
        SetState(STATE_DISAPPEAR);
        break;
    case STATE_WINDUP:
        SetState(STATE_ATTACK);
        break;
    case STATE_ATTACK:
    case STATE_ATTACK_DANGEROUS:
    case STATE_ATTACK_FINISH:
        SetState(STATE_IDLE_REST);
        break;
    case STATE_APPEAR1:
    case STATE_APPEAR2:
        SetState(STATE_IDLE_READY);
        break;
    case STATE_DISAPPEAR:
        SetState(STATE_HIDE_REST);
        break;
    case STATE_BLOCK_START:
        SetState(STATE_BLOCK_HOLD);
        break;
    case STATE_BLOCK_END:
        SetState(STATE_WINDUP);
        break;
    case STATE_DEAD:
        Message(this, MESSAGE_MONSTER_KILLED, 0);
        GetCritter()->MakeDead(true);
        DeathFX();
        break;
    }
}

// FUNCTION: USA 0x0011FEA0
// PROTOTYPE: PREVIEW 0x00508B9C identical
// NAME: proto-pdb:default.pdb
void MondoMoleMain::TimerEvent(unsigned int timerId)
{
    switch (timerId) {
    case TIMER_HIDE_REST:
        if (_state == STATE_HIDE_REST)
            SetState(STATE_HIDE_READY);
        break;
    case TIMER_BORED:
        if (_state == STATE_HIDE_READY)
            SetState(STATE_APPEAR1);
        break;
    case TIMER_APPEAR:
        if (_state == STATE_APPEAR1)
            SetState(STATE_APPEAR2);
        break;
    case TIMER_IDLE_REST:
        if (_state == STATE_IDLE_REST)
            SetState(STATE_IDLE_READY);
        break;
    case TIMER_IDLE_FINISH:
        if (_state >= STATE_IDLE_REST && _state <= STATE_IDLE_READY) {
            if (BeepLib::Random() % 3 == 0)
                SetState(STATE_IDLE_LAUGH);
            else
                SetState(STATE_DISAPPEAR);
        }
        break;
    case TIMER_BLOCK_HOLD:
        SetState(STATE_BLOCK_END);
        break;
    }
}

// FUNCTION: USA 0x0011FF33
// PROTOTYPE: PREVIEW 0x00508C2F identical
// NAME: proto-pdb:default.pdb
void MondoMoleMain::AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone)
{
    switch (_state) {
    case STATE_ATTACK:
        if (value > prev && name == "attack")
            SetState(STATE_ATTACK_DANGEROUS);
        break;
    case STATE_ATTACK_DANGEROUS:
        if (value < prev && name == "attack")
            SetState(STATE_ATTACK_FINISH);
        break;
    }
}

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString&, unsigned int, SwampSceneNode*, bool, float, float);
};

// FUNCTION: USA 0x0011FF92
// NAME: proto-pdb:default.pdb
void MondoMoleMain::DeathFX()
{
    MonsterMain::DeathFX();
    SoundManager::PlaySound("moledeath", 0, _node, false, 0.0f, 0.0f);
}

// FUNCTION: USA 0x0011FF18
// PROTOTYPE: PREVIEW 0x00508C14 identical
// NAME: proto-pdb:default.pdb
void MondoMoundMain::AnimationFinished()
{
    switch (_state) {
    case STATE_DISAPPEAR:
        SetState(STATE_HIDDEN);
        break;
    case STATE_GOAWAY:
        _node->Invalidate();
        break;
    }
}

// FUNCTION: USA 0x001208DD
// PROTOTYPE: PREVIEW 0x005095D9 identical
// NAME: proto-pdb:default.pdb
void MondoMoundMain::SetState(int state)
{
    _state = state;
    switch (state) {
    case STATE_HIDDEN:
        _node->SetOption(SwampSceneNode::DontDraw, true, false);
        break;
    case STATE_APPEAR:
        _node->SetOption(SwampSceneNode::DontDraw, false, false);
        GetCritter()->StartAnimation(_multiAnimMoundAppear.FetchAnim(), false, false);
        GetCritter()->SetAnimSpeed(3.0f);
        break;
    case STATE_APPEAR_INSTANT: {
        _node->SetOption(SwampSceneNode::DontDraw, false, false);
        // !FAKE: c1xx front end; temporary; the AddRef/SubRef copy needs a named handle, no PDB local (stand-in)
        ResourceHandle<AnimationControl> tmp = GetCritter()->StartAnimation(_multiAnimMoundAppear.FetchAnim(), false, false);
        tmp().SetAnimationTime(tmp().GetAnimationLength());
        break;
    }
    case STATE_DISAPPEAR:
    case STATE_GOAWAY:
        GetCritter()->StartAnimation(_multiAnimMoundDisappear.FetchAnim(), false, false);
        GetCritter()->SetAnimSpeed(1.0f);
        break;
    }
}

// FUNCTION: USA 0x001209EA
// NAME: proto-pdb:default.pdb
MondoMoundMain::MondoMoundMain(SwampSceneNode* node) : CritterMain(node)
{
    _multiAnimMoundAppear.Load("mondomound_appear", "%s%003i", 1);
    _multiAnimMoundDisappear.Load("mondomound_disappear", "%s%003i", 1);
    GetCritter()->SetCollidable(false);
    SetState(STATE_HIDDEN);
}

// FUNCTION: USA 0x00120AD7
// PROTOTYPE: PREVIEW 0x005097B7 identical
// NAME: proto-pdb:default.pdb
SwampScript* MondoMoundMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\common\\MondoMole.h", 104) MondoMoundMain(node);
}

// FUNCTION: USA 0x00120AFE
// PROTOTYPE: PREVIEW 0x005097DE near-identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (8.4 T8.c2); precheck relink: our ranges overlap at 0x001212EE (the vptr store emits ??_7/??_GMondoMoleMain, slot 0 at the fold ??_GGateMoleMain holds)
// need: fold-alias pin ??_EMondoMoleMain/??_GMondoMoleMain at 0x001212EE (vtable 0x001F26C0 slot +0x00; C0297, C0300); cause: rule wall
MondoMoleMain::MondoMoleMain(SwampSceneNode* node) : MonsterMain(node), _active(false), _targetTimer(0.0f), _mound(0), _altAttack(false)
{
    _multiAnimIdle.Load("mondomole_idle", "%s%003i", 1);
    _multiAnimWindup.Load("mondomole_preattack", "%s%003i", 1);
    _multiAnimAttack.Load("mondomole_attack", "%s%003i", 1);
    _multiAnimWindupAlt.Load("mondomole_preattackalt", "%s%003i", 1);
    _multiAnimAttackAlt.Load("mondomole_attackalt", "%s%003i", 1);
    _multiAnimAppear.Load("mondomole_appear", "%s%003i", 1);
    _multiAnimDisappear.Load("mondomole_disappear", "%s%003i", 1);
    _multiAnimIdleHurt.Load("mondomole_damageInjured", "%s%003i", 1);
    _multiAnimIdleLaugh.Load("mondomole_ambientlaugh", "%s%003i", 1);
    _multiAnimIdleLaugh.Load("mondomole_ambientgrowl", "%s%003i", 1);
    _multiAnimBlockStart.Load("mondomole_blockStart", "%s%003i", 1);
    _multiAnimBlockHold.Load("mondomole_blockhold", "%s%003i", 1);
    _multiAnimBlockEnd.Load("mondomole_blockend", "%s%003i", 1);

    _multiAnimScared.Load("mondomole_predamage", "%s%003i", 1);
    _multiAnimDamageSpin.Load("mondomole_damageflipkick", "%s%003i", 1);
    _multiAnimDamagePunch.Load("mondomole_damageflipkick", "%s%003i", 1);
    _multiAnimDamageHeadSlam.Load("mondomole_damageheadslam", "%s%003i", 1);
    _multiAnimDamageDeath.Load("mondomole_damagedeathpunch", "%s%003i", 1);
    _multiAnimFlatten.Load("mondomole_damageflatten", "%s%003i", 1);
    _multiAnimFrozen.Load("mondomole_damagefrozen", "%s%003i", 1);
    _multiAnimFrozenRecover.Load("mondomole_damagefrozenrecover", "%s%003i", 1);
    _multiAnimTwister.Load("mondomole_damagetwister", "%s%003i", 1);
    _multiAnimToxic.Load("mondomole_damageinjured", "%s%003i", 1);
    _multiAnimPoked.Load("mondomole_damagepoked", "%s%003i", 1);
    _multiAnimJackhammer.Load("mondomole_damagejackhammer", "%s%003i", 1);
    _modelDisintegrate = g_swamp->GetModelManager().Load("mondomole_disintegrate_base");
    _multiAnimDisintegrate.Load("mondomole_disintegrate_death", "%s%003i", 1);
    _modelCutHorizontal = g_swamp->GetModelManager().Load("mondomole_cuthorizontal_base");
    _multiAnimCutHorizontal.Load("mondomole_cuthorizontal_death", "%s%003i", 1);
    _modelCutVertical = g_swamp->GetModelManager().Load("mondomole_cutvertical_base");
    _multiAnimCutVertical.Load("mondomole_cutvertical_death", "%s%003i", 1);
    _multiModelGiblets.Load("mondomole_giblets", "%s%003i_base", 1);
    _multiAnimCelebrate.Load("mondomole_ambientlaugh", "%s%003i", 1);

    _node->SetOption(SwampSceneNode::DontDraw, true, false);
    float scale = BeepLib::RandomFloat(1.0f - gSettings.GetMondoMoleSizeVariance(), gSettings.GetMondoMoleSizeVariance() + 1.0f);
    _node->SetScale(scale);
    GetMole()->SetRadius(scale * GetMole()->GetRadius());
    GetMole()->SetHeight(scale * GetMole()->GetHeight());

    // !FAKE: c1xx front end; stand-in locals assigned inside the call; retail loads g_swamp->_modelManager, _node, pManager before GetZone, the PDB records no local (probe_form T8.c2: normdiff 92 -> 44 -> 0)
    // Stands in for: _mound = pManager->Create("mondomound", "mondomound", "mondomound", g_swamp->GetModelManager().Load("mondomound_base"), GetMole()->GetWorldPosition(), GetMole()->GetWorldRotation(), GetMole()->GetZone());
    CritterManager* v0;
    // !FAKE: c1xx front end; stand-in local assigned inside the call; places the g_swamp->_modelManager load first (probe_form T8.c2: normdiff 44 without it -> 0)
    ModelManager* v1;
    _mound = (v0 = pManager)->Create("mondomound", "mondomound", "mondomound", (v1 = &g_swamp->GetModelManager())->Load("mondomound_base"),
                              GetMole()->GetWorldPosition(), GetMole()->GetWorldRotation(), GetMole()->GetZone());
    GetMole()->EnablePushedByWhammyRing(false);
}
#endif

// FUNCTION: USA 0x0012130A
// PROTOTYPE: PREVIEW 0x00509FCE identical
// NAME: proto-pdb:default.pdb
SwampScript* MondoMoleMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\common\\MondoMole.h", 17) MondoMoleMain(node);
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x00121331
// NAME: proto-pdb:default.pdb
MondoMoundMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("MondoMoundMain", creationFunc);
}

// FUNCTION: USA 0x0012136D
// NAME: proto-pdb:default.pdb
MondoMoleMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("MondoMoleMain", creationFunc);
}
