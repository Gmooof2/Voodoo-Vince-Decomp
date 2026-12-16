#include "../../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string() { _Myres = _BUF_SIZE - 1; _Eos(0); }
    basic_string(const E* ptr);
    ~basic_string() { _Tidy(true); }
    basic_string& operator=(const basic_string& _Right) { return assign(_Right, 0, (unsigned int)-1); }
    basic_string& operator=(const E* _Ptr) { return assign(_Ptr); }
    basic_string& assign(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    basic_string& assign(const E* _Ptr);
    const E* c_str() const { return _Myptr(); }
    const E* _Myptr() const { return _BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf; }

protected:
    void _Eos(unsigned int _Newsize);
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    enum { _BUF_SIZE = 16 / sizeof(E) < 1 ? 1 : 16 / sizeof(E) };
    char _Alval;                       // 0x00
    union {
        E _Buf[_BUF_SIZE];
        E* _Ptr;
    } _Bx;                             // 0x04
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
template <class T, class A = allocator<T> > class deque {
public:
    ~deque() { _Tidy(); }

protected:
    void _Tidy();

private:
    char _pad00[0x14];
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;
const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb

class BeepTDF;              // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
struct Vector3;              // NAME: proto-pdb:default.pdb
class SwampSceneNode;        // NAME: proto-pdb:default.pdb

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

    SwampSceneNode* GetNode() { return _node; }
    void RegisterFrameTick();
    void UnRegisterFrameTick();
    void RegisterTimerEvent(unsigned int, float, bool);
protected:
    void RegisterSaveLoadVar(const SwampString&, bool*, bool);
public:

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
    virtual void Message(SwampScript*, int, void*);
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);
    virtual void Load(const BeepTDF&);
    virtual SwampString Save();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
protected:
    virtual void SetState(int);                                    // vtable+0x6C
public:

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line);

class ExtraLifeMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    virtual void HitBy(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);
};
DECOMP_SIZE_ASSERT(ExtraLifeMain, 0xBC);

class ExtraLifeOfMysteryMain : public ExtraLifeMain { // NAME: proto-pdb:default.pdb
public:
    ExtraLifeOfMysteryMain(SwampSceneNode* node);
    virtual void HitBy(CollisionType type, SwampSceneNode* critterHitBy, const Ptr<CollisionResultObject>& cr);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(ExtraLifeOfMysteryMain, 0xBC);

// FUNCTION: USA 0x0003B78F
// NAME: proto-pdb:default.pdb
// FUNCTION: USA 0x0003B7AB
// PROTOTYPE: PREVIEW 0x00429E6A identical
// NAME: proto-pdb:default.pdb
class WheelOfMysteryMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_ONEMOREFROG = 0x14,
        MESSAGE_ONELESSFROG = 0x15
    };

    WheelOfMysteryMain(SwampSceneNode* node);
    virtual bool TestActivate() const;
    virtual void Activate();
    virtual void FrameTick();
    virtual void TimerEvent(unsigned int);
    virtual void Message(SwampScript* source, int message, void* data);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    float _wheelTime;                  // 0xBC
    float _maxWheelTime;               // 0xC0
    int _frogCount;                    // 0xC4
    SwampString _switchName;           // 0xC8
    SwampString _lastPrizeName;        // 0xE4
    int _spinIndex;                    // 0x100
    bool _didCoin;                     // 0x104
    char field_105[0x108 - 0x105];     // 0x105
};
DECOMP_SIZE_ASSERT(WheelOfMysteryMain, 0x108);

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1WheelOfMysteryMain@@UAE@XZ in this unit (no
// matched function odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_WheelOfMysteryMain_dtor(WheelOfMysteryMain* p)
{
    p->WheelOfMysteryMain::~WheelOfMysteryMain();
}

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
public:
    char field_24[0x2C - 0x24];        // 0x24
    float _length;                     // 0x2C
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    T& operator()() { return *_Resource; }
    const T& operator()() const { return *_Resource; }
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }

    T* _Resource;                      // 0x00
};

class SwitchMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    virtual bool TestActivate() const;
    virtual void Activate();
    virtual void Message(SwampScript*, int, void*);
    virtual void AnimationFinished();
    virtual void TimerEvent(unsigned int);
    void SetOnAnimName(const SwampString&);
protected:
    SwampString _onAnimName;           // 0xBC
    SwampString _offAnimName;          // 0xD8
    ResourceHandle<AnimationResource> _onAnim; // 0xF4
    ResourceHandle<AnimationResource> _offAnim; // 0xF8
    float _delay;                      // 0xFC
    SwampString _activatorName;        // 0x100
    SwampString _target;               // 0x11C
    bool _popupOK;                     // 0x138
    bool _oneWayThrow;                 // 0x139
    bool _multiTarget;                 // 0x13A
};
DECOMP_SIZE_ASSERT(SwitchMain, 0x13C);

class BasicWallSwitchMain : public SwitchMain { // NAME: proto-pdb:default.pdb
public:
    BasicWallSwitchMain(SwampSceneNode* node);
    virtual void Activate();
    virtual void AnimationFinished();
};
DECOMP_SIZE_ASSERT(BasicWallSwitchMain, 0x13C);

class switch_wheelOfMysteryMain : public BasicWallSwitchMain { // NAME: proto-pdb:default.pdb
public:
    switch_wheelOfMysteryMain(SwampSceneNode* node);
    virtual bool TestActivate() const;
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(switch_wheelOfMysteryMain, 0x13C);

class BasicDoorMain : public CritterMain { // NAME: proto-pdb:default.pdb

    char field_BC[0x110 - 0xBC];       // 0xBC
};
DECOMP_SIZE_ASSERT(BasicDoorMain, 0x110);

class WheelOfMysteryDoorsMain : public BasicDoorMain { // NAME: proto-pdb:default.pdb
public:
    WheelOfMysteryDoorsMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(WheelOfMysteryDoorsMain, 0x110);

// FUNCTION: USA 0x0003BEED
// PROTOTYPE: PREVIEW 0x0042A636 identical
// NAME: proto-pdb:default.pdb
SwampScript* ExtraLifeOfMysteryMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("Midway\\WheelOfMystery.cpp", 319) ExtraLifeOfMysteryMain(node);
}

// FUNCTION: USA 0x0003BFAF
// PROTOTYPE: PREVIEW 0x0042A6F8 identical
// NAME: proto-pdb:default.pdb
SwampScript* WheelOfMysteryMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("Midway\\WheelOfMystery.cpp", 32) WheelOfMysteryMain(node);
}

// FUNCTION: USA 0x0003BFD6
// PROTOTYPE: PREVIEW 0x0042A71F identical
// NAME: proto-pdb:default.pdb
SwampScript* switch_wheelOfMysteryMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("Midway\\WheelOfMystery.cpp", 384) switch_wheelOfMysteryMain(node);
}

// FUNCTION: USA 0x0003C062
// PROTOTYPE: PREVIEW 0x0042A7AB identical
// NAME: proto-pdb:default.pdb
SwampScript* WheelOfMysteryDoorsMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("Midway\\WheelOfMystery.cpp", 271) WheelOfMysteryDoorsMain(node);
}

class AABox;     // NAME: proto-pdb:default.pdb
struct Quaternion; // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum NodeOptions { // NAME: proto-pdb:default.pdb
        Invalid = 0x1,
        DontDraw = 0x2
    };

    virtual ~SwampSceneNode();                         // vtable+0x00
    virtual const AABox& GetBounds() const;            // vtable+0x04
    virtual Vector3 GetWorldPosition() const;          // vtable+0x08
    virtual Quaternion GetWorldRotation() const;       // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);     // vtable+0x10
    virtual void Invalidate();                         // vtable+0x14

    SwampScript* GetScript() const;
    const SwampString& GetName() const { return _Name; }
    void SetOption(unsigned int option, bool value, bool recurse);
    bool GetRenderingOption(unsigned int option) const { return (_RenderingOptions & option) != 0; }
    bool IsVisible() const { return !GetRenderingOption(DontDraw); }

    char field_4[0x8 - 0x4];           // 0x04
    SwampString _Name;                 // 0x08
    char field_24[0x88 - 0x24];        // 0x24
    unsigned int _RenderingOptions;    // 0x88
    char field_8C[0xA4 - 0x8C];        // 0x8C
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

// Retail layout: Critter byte proto 0x252 read at retail 0x260.
class Critter : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void SetSpecies(SwampString);
    void MakeDead(bool);
    void SetDefaultIdleAnim(ResourceHandle<AnimationResource>);

    char field_A4[0x260 - 0xA4];       // 0xA4
    bool field_260;                    // 0x260
};

class CarriedObject; // NAME: proto-pdb:default.pdb

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    CarriedObject* GetCarriedObject() const { return _carriedObject; }

    char field_264[0x300 - 0x264];     // 0x264
    CarriedObject* _carriedObject;     // 0x300 (proto 0x2F0)
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString&);
    void Remove(const SwampString&);
    Critter* Create(const SwampString&, const SwampString&, const char*, ResourceHandle<class ModelResource>, const Vector3&,
                    const Quaternion&, unsigned int);
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

inline Critter* CritterMain::GetCritter() { return (Critter*)_node; }

class MonsterMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    virtual ~MonsterMain();
    virtual void InvalidateScript();

    char field_BC[0x240 - 0xBC];       // 0xBC
};
DECOMP_SIZE_ASSERT(MonsterMain, 0x240);

template <class T> class SwampShuffleQueue { // NAME: proto-pdb:default.pdb
public:
    std::deque<T> _queue;              // 0x00
};

class MultiAnimation { // NAME: proto-pdb:default.pdb
public:
    SwampShuffleQueue<ResourceHandle<AnimationResource> > _animQueue; // 0x00
};
DECOMP_SIZE_ASSERT(MultiAnimation, 0x14);

// FUNCTION: USA 0x0003C08C
// PROTOTYPE: PREVIEW 0x0042A7D5 identical
// NAME: proto-pdb:default.pdb
class PitFrogMain : public MonsterMain { // NAME: proto-pdb:default.pdb
public:
    PitFrogMain(SwampSceneNode* node);
    virtual void Message(SwampScript*, int, void*);

    MultiAnimation _multiAnimWindup;   // 0x240
    MultiAnimation _multiAnimAttackLeft; // 0x254
    MultiAnimation _multiAnimAttackRight; // 0x268
    MultiAnimation _multiAnimAttackStraight; // 0x27C
    MultiAnimation _multiAnimAttackUp; // 0x290
    MultiAnimation _multiAnimWindupAlt; // 0x2A4
    MultiAnimation _multiAnimAttackAlt; // 0x2B8
    MultiAnimation _multiAnimIdle;     // 0x2CC
    MultiAnimation _multiAnimIdle2;    // 0x2E0
    MultiAnimation _multiAnimIdleHurt; // 0x2F4
    MultiAnimation _multiAnimRun;      // 0x308
    MultiAnimation _multiAnimWalk;     // 0x31C
    ResourceHandle<AnimationResource> _animHoverLand[3]; // 0x330
    char field_33C[0x358 - 0x33C];     // 0x33C
    SwampString _patrolLoc;            // 0x358
    SwampString _pit;                  // 0x374
    char field_390[0x39C - 0x390];     // 0x390
};
DECOMP_SIZE_ASSERT(PitFrogMain, 0x39C);

// !FAKE: c1xx front end; scaffold call; retail's ??1PitFrogMain@@UAE@XZ is implicit (no vptr store, C0213); this
// qualified call odr-uses it so this unit emits it (needs a matched_set [[emitter]] row)
void pin_emit_PitFrogMain_dtor(PitFrogMain* p)
{
    p->PitFrogMain::~PitFrogMain();
}

class FrogOfMysteryMain : public PitFrogMain { // NAME: proto-pdb:default.pdb
public:
    FrogOfMysteryMain(SwampSceneNode* node);
    virtual ~FrogOfMysteryMain();
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void InvalidateScript();
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(FrogOfMysteryMain, 0x39C);

class AnimCam { // NAME: proto-pdb:default.pdb
public:
    static AnimCam* SwitchTo(const SwampString&, float, bool, float);
    static void Return(float);
};

// FUNCTION: USA 0x0003B64F
// NAME: proto-pdb:default.pdb
// unguarded 6.4 T16.c3: boundary pin 0x0003B65E landed (6.4 T14), cut extent re-cut; was: objdiff 20.0, bytes match
// re-screened 5.4 T12.1 (cut retail-2953b782): extent still 72 vs row 15; lift = a pin at 0x0003B65E + re-cut
void WheelOfMysteryMain::TimerEvent(unsigned int id)
{
    AnimCam::Return(0.0f);
}

// FUNCTION: USA 0x0003B697
// PROTOTYPE: PREVIEW 0x00429D56 identical
// NAME: proto-pdb:default.pdb
void FrogOfMysteryMain::Message(SwampScript* source, int message, void* data)
{
    PitFrogMain::Message(source, message, data);
    switch (message) {
    case 2:
        GetCritter()->MakeDead(true);
        break;
    }
}

// FUNCTION: USA 0x0003B6D9
// PROTOTYPE: PREVIEW 0x00429D98 identical
// NAME: proto-pdb:default.pdb
void ExtraLifeOfMysteryMain::HitBy(CollisionType type, SwampSceneNode* critterHitBy, const Ptr<CollisionResultObject>& cr)
{
    ExtraLifeMain::HitBy(type, critterHitBy, cr);
    if (!GetCritter()->IsVisible())
        GetCritter()->Invalidate();
}

// FUNCTION: USA 0x0003B707
// PROTOTYPE: PREVIEW 0x00429DC6 identical
// NAME: proto-pdb:default.pdb
bool switch_wheelOfMysteryMain::TestActivate() const
{
    return pManager->Find(_target)->GetScript()->TestActivate();
}

class AnimationControl : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef();
    void SetAnimationSpeed(float);
    void SetAnimationTime(float time) { _time = time; }
    float GetAnimationSpeed() const { return _speed; }
    float GetAnimationTime() const { return _time; }
    float GetAnimationLength() const { return _anim()._length; }

    ResourceHandle<AnimationResource> _anim; // 0x24
    SwampSceneNode* _owner;            // 0x28
    float _speed;                      // 0x2C
    char field_30[0x38 - 0x30];        // 0x30
    float _time;                       // 0x38
    char field_3C[0x68 - 0x3C];        // 0x3C
};
DECOMP_SIZE_ASSERT(AnimationControl, 0x68);

class GatorNode { // NAME: proto-pdb:default.pdb
public:
    void SetAnimSpeed(float speed);
    void OverrideTexture(const SwampString&, const SwampString&);
    ResourceHandle<AnimationControl> GetCurrentAnimation() const { return _currentAnim; }
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);

    char field_0[0x140];               // 0x00
    ResourceHandle<AnimationControl> _currentAnim; // 0x140
};

struct Vector3 { // NAME: proto-pdb:default.pdb
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Quaternion { // NAME: proto-pdb:default.pdb
    Quaternion() {}
    void Set(const Vector3&);

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

class Locator { // NAME: proto-pdb:default.pdb
public:
    const Vector3& GetLocation() const { return _pos; }
    const Vector3& GetBasisVector(int i) const { return _basis[i]; }
    int GetZone() const { return _zone; }

    Vector3 _pos;                      // 0x00
    Quaternion _rot;                   // 0x0C
    Vector3 _basis[3];                 // 0x1C
    int _zone;                         // 0x40
    SwampScript* _script;              // 0x44
};
DECOMP_SIZE_ASSERT(Locator, 0x48);

class LocatorManager { // NAME: proto-pdb:default.pdb
public:
    Locator* Find(const SwampString& s) const;
};
extern LocatorManager* g_locatorManager; // NAME: proto-pdb:default.pdb

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    float GetElapsedTime() const { return _elapsed; }

    float _elapsed;                    // 0x00
};

class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString& name);
};

class ModelManager : public ResourceManager<ModelResource> { // NAME: proto-pdb:default.pdb
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampInput& GetInput() const { return *_input; }
    AnimationManager& GetAnimationManager() const { return *_animationManager; }
    ModelManager& GetModelManager() const { return *_modelManager; }

    void* _hwnd;                       // 0x00
    SwampInput* _input;                // 0x04
    char field_8[0x18 - 0x8];          // 0x08
    AnimationManager* _animationManager; // 0x18
    char field_1C[0x28 - 0x1C];        // 0x1C
    ModelManager* _modelManager;       // 0x28
};
extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString&, unsigned int, SwampSceneNode*, bool, float, float);
};

enum Prize { // NAME: proto-pdb:default.pdb
    PRIZE_FROG = 0x0,
    PRIZE_HEART = 0x1,
    PRIZE_COIN = 0x2
};

#ifdef NON_MATCHING
// name: proto PDB S_LDATA32 wheelItems (module symbols); pinned _wheelItems 0x001CE8B4 (D162, 8.3 T10); read only by
// the guarded WheelOfMysteryMain::FrameTick below
static const Prize wheelItems[12] = {
    PRIZE_FROG, PRIZE_HEART, PRIZE_FROG, PRIZE_FROG, PRIZE_FROG, PRIZE_HEART,
    PRIZE_FROG, PRIZE_FROG, PRIZE_FROG, PRIZE_HEART, PRIZE_FROG, PRIZE_FROG
};
#endif

namespace BeepLib { // NAME: proto-pdb:default.pdb
double RandomFloat(float, float);
}

// FUNCTION: USA 0x0003B727
// PROTOTYPE: PREVIEW 0x00429DE6 identical
// NAME: proto-pdb:default.pdb
WheelOfMysteryMain::WheelOfMysteryMain(SwampSceneNode* node) : CritterMain(node), _frogCount(0)
{
    RegisterSaveLoadVar("DidCoin", &_didCoin, false);
}

// FUNCTION: USA 0x0003B7D4
// NAME: proto-pdb:default.pdb
bool WheelOfMysteryMain::TestActivate() const
{
    if (_frogCount)
        return false;
    if (pManager->Find("extralifeofmystery"))
        return false;
    if (pManager->GetVince()->GetCarriedObject())
        return false;
    return true;
}

// FUNCTION: USA 0x0003B82B
// PROTOTYPE: PREVIEW 0x00429EEA identical
// NAME: proto-pdb:default.pdb
void WheelOfMysteryMain::Activate()
{
    ((GatorNode*)GetNode())->SetAnimSpeed(BeepLib::RandomFloat(3.0f, 4.0f));
    RegisterFrameTick();
    _spinIndex = -1;
    AnimCam::SwitchTo("camera_wheelOfMystery", 0.0f, false, 0.0f);
    pManager->Remove(_lastPrizeName);
}

// FUNCTION: USA 0x0003B8BA
// PROTOTYPE: PREVIEW 0x00429F79 identical
// NAME: proto-pdb:default.pdb
void WheelOfMysteryMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case 6: {
        ((GatorNode*)GetNode())->SetAnimSpeed(0.0f);
        // !FAKE: c2 register allocation; stand-in local; retail keeps the handle in edi, the PDB records no local
        ResourceHandle<AnimationControl> v1 = ((GatorNode*)GetNode())->GetCurrentAnimation();
        _maxWheelTime = v1().GetAnimationLength();
        v1().SetAnimationTime(0.0f);
        _frogCount = 0;
        if (!_didCoin) {
            Critter* coin = pManager->Find("mysterycoin");
            if (coin) {
                coin->SetOption(SwampSceneNode::DontDraw, true, false);
                ((GatorNode*)GetNode())->OverrideTexture("wheelmysterymidway800", "wheelmysterymidwaycoins800");
            }
        }
        break;
    }
    case 7:
        _switchName = source->GetNode()->GetName();
        break;
    case MESSAGE_ONEMOREFROG:
        if (++_frogCount == 1) {
            // !FAKE: c1xx front end; stand-in local; retail destroys the string temp before GetScript (C0223)
            Critter* v2 = pManager->Find("WheelOfMysteryDoors");
            v2->GetScript()->Message(this, 0x15, 0); // src proto-pdb:default.pdb MESSAGE_CLOSE
        }
        break;
    case MESSAGE_ONELESSFROG:
        if (--_frogCount == 0) {
            // !FAKE: c1xx front end; stand-in local; retail destroys the string temp before GetScript (C0223)
            Critter* v2 = pManager->Find("WheelOfMysteryDoors");
            v2->GetScript()->Message(this, 0x14, 0); // src proto-pdb:default.pdb MESSAGE_OPEN
        }
        break;
    }
    CritterMain::Message(source, message, data);
}

// FUNCTION: USA 0x0003BA7A
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 97.5 (T14.c3); differs only at the head: retail loads _speed before scaling elapsed and keeps the
// scaled elapsed in its slot (fst), ours keeps it on the x87 stack, so the frame slots of elapsed/newspeed/prize rotate;
// x87 order, ~40 source forms probed (ternary, if/else, *= inside the condition, address-taken elapsed); rest equal
void WheelOfMysteryMain::FrameTick()
{
    float elapsed = g_swamp->GetInput().GetElapsedTime();
    SwampString modelname;
    SwampString prizename;
    ResourceHandle<AnimationControl> ach = ((GatorNode*)GetNode())->GetCurrentAnimation();
    elapsed *= 0.75f;
    float newspeed = 0.0f > ach().GetAnimationSpeed() - elapsed ? 0.0f : ach().GetAnimationSpeed() - elapsed;
    ach().SetAnimationSpeed(newspeed);
    // !FAKE: c2 x87 order; neutral stand-in locals v1, v2, v3 (the PDB records none); v3 computed first keeps the slice
    // width on the x87 stack across the wrap test as retail
    float v3 = _maxWheelTime * (1.0f / 12.0f);
    float v1 = ach().GetAnimationTime() - 3.93f;
    if (v1 < 0.0f)
        v1 += _maxWheelTime;
    int v2 = (int)(v1 / v3);
    if (v2 >= 12)
        v2 -= 12;
    Prize prize = wheelItems[v2];
    if (v2 != _spinIndex) {
        _spinIndex = v2;
        SoundManager::PlaySound("cjm_wheelclick", 0x20, GetNode(), true, 0.0f, 0.0f);
    }
    if (newspeed == 0.0f) {
        UnRegisterFrameTick();
        pManager->Find(_switchName)->GetScript()->Message(this, 0x14, 0);
        AnimCam::Return(0.0f);
        if (prize == PRIZE_HEART && !_didCoin)
            prize = PRIZE_COIN;
        switch (prize) {
        case PRIZE_FROG:
            prizename = "frogofmystery";
            modelname = "pitfrog";
            break;
        case PRIZE_HEART:
            prizename = "extralifeofmystery";
            modelname = "extralife";
            break;
        case PRIZE_COIN:
            prizename = "mysterycoin";
            break;
        }
        AnimCam::SwitchTo("camera_wheelReward", 0.0f, false, 0.0f);
        if (prize == PRIZE_COIN) {
            Critter* coin = pManager->Find("mysterycoin");
            coin->SetOption(SwampSceneNode::DontDraw, false, false);
            SoundManager::PlaySound("cjm_wheelprizeapp", 0x20, coin, true, 0.0f, 0.0f);
            _lastPrizeName = "";
            _didCoin = true;
            ((GatorNode*)GetNode())->OverrideTexture("wheelmysterymidway800", "");
        } else {
            Locator* loc = g_locatorManager->Find("locator_wheelReward");
            Quaternion rot;
            rot.Set(loc->GetBasisVector(2));
            ResourceHandle<ModelResource> mh = g_swamp->GetModelManager().Load(format("%s_base", modelname.c_str()));
            Critter* prizecritter = pManager->Create(prizename, prizename, prizename.c_str(), mh, loc->GetLocation(), rot,
                                                     loc->GetZone());
            if (prize == PRIZE_HEART) {
                ResourceHandle<AnimationResource> ah = g_swamp->GetAnimationManager().Load(format("%s_idle", modelname.c_str()));
                prizecritter->SetDefaultIdleAnim(ah);
                ((GatorNode*)prizecritter)->StartAnimation(ah, true, false);
            }
            _lastPrizeName = prizecritter->GetName();
            SoundManager::PlaySound("cjm_wheelprizeapp", 0x20, prizecritter, true, 0.0f, 0.0f);
        }
        RegisterTimerEvent(0, 1.0f, false);
    }
}
#endif

// FUNCTION: USA 0x0003BF17
// PROTOTYPE: PREVIEW 0x0042A660 identical
// NAME: proto-pdb:default.pdb
void FrogOfMysteryMain::InvalidateScript()
{
    // !FAKE: c1xx front end; neutral stand-in local; the PDB records no local for the found wheel (test and use)
    Critter* wheel = pManager->Find("WheelOfMystery");
    if (wheel)
        wheel->GetScript()->Message(this, 0x15, 0); // src proto-pdb:default.pdb MESSAGE_ONELESSFROG
    PitFrogMain::InvalidateScript();
}

// FUNCTION: USA 0x0003BF6D
// PROTOTYPE: PREVIEW 0x0042A6B6 identical
// NAME: proto-pdb:default.pdb
switch_wheelOfMysteryMain::switch_wheelOfMysteryMain(SwampSceneNode* node) : BasicWallSwitchMain(node)
{
    SetOnAnimName("SwitchCarnival_down");
}

#ifdef NON_MATCHING
// best: match_one 100.0 + bytes PASS (7.3 T19.c2); wall: relink `our ranges overlap at 0x0003DEB9` beside ??0GateFrogMain
// (one ??_G per fold VA); alone: `external ?SetState@CritterMain@@UAEXH@Z does not resolve` (access MAE, C0189)
// FUNCTION: USA 0x0003C202
// PROTOTYPE: PREVIEW 0x0042A94B near-identical
// NAME: proto-pdb:default.pdb
FrogOfMysteryMain::FrogOfMysteryMain(SwampSceneNode* node) : PitFrogMain(node)
{
    Critter* wheel = pManager->Find("WheelOfMystery");
    wheel->GetScript()->Message(this, 0x14, 0); // src proto-pdb:default.pdb MESSAGE_ONEMOREFROG
    GetCritter()->SetSpecies("pitfrog");
    GetCritter()->field_260 = false;
}
#endif

// FUNCTION: USA 0x0003C2BE
// PROTOTYPE: PREVIEW 0x0042AA07 identical
// NAME: proto-pdb:default.pdb
SwampScript* FrogOfMysteryMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("Midway\\WheelOfMystery.cpp", 338) FrogOfMysteryMain(node);
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x0003C14E
// NAME: proto-pdb:default.pdb
WheelOfMysteryMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WheelOfMysteryMain", creationFunc);
}

// FUNCTION: USA 0x0003C18A
// NAME: proto-pdb:default.pdb
WheelOfMysteryDoorsMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WheelOfMysteryDoorsMain", creationFunc);
}

// FUNCTION: USA 0x0003C1C6
// NAME: proto-pdb:default.pdb
ExtraLifeOfMysteryMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ExtraLifeOfMysteryMain", creationFunc);
}

// FUNCTION: USA 0x0003C282
// NAME: proto-pdb:default.pdb
switch_wheelOfMysteryMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("switch_wheelOfMysteryMain", creationFunc);
}

// FUNCTION: USA 0x0003C2E8
// NAME: proto-pdb:default.pdb
FrogOfMysteryMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("FrogOfMysteryMain", creationFunc);
}
