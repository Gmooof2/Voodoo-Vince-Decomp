#include "../../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string(const E* ptr);
    ~basic_string() { _Tidy(true); }
    const E* _Myptr() const { return (16 <= _Myres ? _Bx._Ptr : _Bx._Buf); }
    unsigned int size() const { return (_Mysize); }
    const E* c_str() const { return (_Myptr()); }
protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    char _Alval;                       // 0x00
    union {
        E _Buf[16];
        E* _Ptr;
    } _Bx;                             // 0x04
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb

class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
class SwampSceneNode;        // NAME: proto-pdb:default.pdb
struct AABox;                // NAME: proto-pdb:default.pdb

struct Vector3 { // NAME: proto-pdb:default.pdb
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Quaternion { // NAME: proto-pdb:default.pdb
    Quaternion(const Vector3& v) { Set(v); }
    void Set(const Vector3&);

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

class BeepTDF { // NAME: proto-pdb:default.pdb
public:
    int GetIntRecord(const SwampString& id, int def) const;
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

    char field_4[0x20 - 0x4];          // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x4C - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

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
    char field_30[0x34 - 0x30];        // 0x30
};
DECOMP_SIZE_ASSERT(AnimationResource, 0x34);

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    ResourceHandle& operator=(const ResourceHandle&);
    T& operator()() { return *_Resource; }

    T* _Resource;                      // 0x00
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString&);
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};

class RegionManager { // NAME: proto-pdb:default.pdb
public:
    void CheckForRegionCrossings(SwampSceneNode* node, const Vector3& start, const Vector3& end, bool testEndOnly) const;
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    AnimationManager& GetAnimationManager() const { return *_animationManager; }
    RegionManager& GetRegionManager() const { return *_regionManager; }

    char field_0[0x18];                // 0x00
    AnimationManager* _animationManager; // 0x18
    char field_1C[0x30 - 0x1C];        // 0x1C
    RegionManager* _regionManager;     // 0x30
    char field_34[0x68 - 0x34];        // 0x34
};
DECOMP_SIZE_ASSERT(Swamp, 0x68);

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class AnimationControl : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef();
    void SetAnimationTime(float time) { _time = time; }
    float GetAnimationLength() const { return _anim._Resource->_length; }

    ResourceHandle<AnimationResource> _anim; // 0x24
    char field_28[0x38 - 0x28];        // 0x28
    float _time;                       // 0x38
};

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    const SwampString& GetName() const { return _Name; }
    SwampScript* GetScript() const;
    Vector3 GetFacing() const;
    const Quaternion& SetRotation(const Quaternion&);
    void SetScript(const SwampString&);
    void InvalidateAllSubScripts();

    char field_4[0x8 - 0x4];           // 0x04
    SwampString _Name;                 // 0x08
    char field_24[0xA4 - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    void SetAnimSpeed(float);
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    int GetHealth() const { return _health; }

    char field_A4[0x26C - 0xA4];       // 0xA4
    int _health;                       // 0x26C proto 0x25C
    char field_270[0x2C8 - 0x270];     // 0x270
};
DECOMP_SIZE_ASSERT(Critter, 0x2C8);

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    char field_2C8[0x2FB - 0x2C8];     // 0x2C8
    bool _readyToUseObject;            // 0x2FB proto 0x2EB
    char field_2FC[0x316 - 0x2FC];     // 0x2FC
    bool _pause;                       // 0x316 proto 0x306
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString&);
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class AnimCam { // NAME: proto-pdb:default.pdb
public:
    static void Return(float delay);
};

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    CritterMain(SwampSceneNode* node);
    virtual ~CritterMain();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C
    Critter* GetCritter() { return (Critter*)_node; }

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class SwitchMuseumMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_CUTSCENEOVER = 0x0,
        TIMER_OPEN_TESLA_BOTTOM = 0x1,
        TIMER_OPEN_TESLA_TOP = 0x2
    };
    enum State { // NAME: proto-pdb:default.pdb
        Off = 0,
        TurningOn = 1,
        On = 2,
        TurningOff = 3
    };

    SwitchMuseumMain(SwampSceneNode* node);
    virtual void Activate();
    virtual void TimerEvent(unsigned int timerId);
    virtual void Load(const BeepTDF& tdf);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:

    ResourceHandle<AnimationResource> _turnOn; // 0xBC
    int _id;                           // 0xC0
};
DECOMP_SIZE_ASSERT(SwitchMuseumMain, 0xC4);

// FUNCTION: USA 0x0008B485
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match; need: relink: our ranges overlap at 0x0006C681 (??_G fold); pins for unnamed slots 0x0007C169, 0x0008B523, 0x0008B638, 0x0008B7A0
// need: slot +04 0x0007C169 unnamed (K16 Hold, V7.4-K16); +08/+14/+18 and ??_GSwitchMuseumMain 0x0006C681 now pinned (7.4 T19.c1 screen)
SwitchMuseumMain::SwitchMuseumMain(SwampSceneNode* node)
    : CritterMain(node)
{
    _turnOn = g_swamp->GetAnimationManager().Load("switchMuseum_down");
    _id = _node->GetName().c_str()[_node->GetName().size() - 1];
    _state = Off;
}
#endif

// FUNCTION: USA 0x0008B523
// NAME: proto-pdb:default.pdb
void SwitchMuseumMain::Activate()
{
    if (_state == Off) {
        // !FAKE: c2 register allocation; neutral stand-in local (no PDB local); retail keeps the Vince cache in esi (match_one 72.26 -> 100.0)
        Vince* p = pManager->GetVince();
        Critter* activator = pManager->Find(format("activator_%c", _id).c_str());
        p->SetRotation(Quaternion(activator->GetFacing()));
        Vector3 oldpos = p->GetWorldPosition();
        Vector3 newpos = activator->GetWorldPosition();
        p->SetWorldPosition(newpos);
        g_swamp->GetRegionManager().CheckForRegionCrossings(p, oldpos, newpos, false);
        p->SetScript("VinceSwitch");
        p->_readyToUseObject = false;
        GetCritter()->StartAnimation(_turnOn, false, false);
        SetState(TurningOn);
    }
}

// FUNCTION: USA 0x0008B638
// NAME: proto-pdb:default.pdb
void SwitchMuseumMain::TimerEvent(unsigned int timerId)
{
    switch (timerId) {
    case TIMER_CUTSCENEOVER: {
        AnimCam::Return(0.0f);
        // !FAKE: c2 register allocation; neutral stand-in local (no PDB local); retail keeps the Vince cache in esi (match_one 76.82 -> 100.0)
        Vince* p = pManager->GetVince();
        p->_pause = false;
        p->SetAnimSpeed(1.0f);
        if (p->GetHealth() > 0)
            p->InvalidateAllSubScripts();
        p->_readyToUseObject = true;
        break;
    }
    case TIMER_OPEN_TESLA_BOTTOM: {
        // !FAKE: c1xx front end; neutral stand-in local (no PDB local); retail destroys the name temporary before GetScript (match_one 79.45 -> 100.0)
        Critter* v0 = pManager->Find("TeslaCoilLower");
        v0->GetScript()->Message(this, 0x14, 0);
        break;
    }
    }
}

// FUNCTION: USA 0x0008B96D
// PROTOTYPE: PREVIEW 0x00477461 identical
// NAME: proto-pdb:default.pdb
void SwitchMuseumMain::Load(const BeepTDF& tdf)
{
    // !FAKE: c1xx front end; stand-in local; the PDB records no local, retail keeps the record in ebx past the
    // string temporary's _Tidy (the bare compare keeps a sete bool)
    int state = tdf.GetIntRecord("state", 0);
    if (state == On) {
        _state = On;
        ResourceHandle<AnimationControl> ac = GetCritter()->StartAnimation(_turnOn, false, false);
        ac().SetAnimationTime(ac().GetAnimationLength());
    }
}

// FUNCTION: USA 0x0008B9DA
// NAME: proto-pdb:default.pdb
SwampScript* SwitchMuseumMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\museum\\Switch.h", 11) SwitchMuseumMain(node);
}

// FUNCTION: USA 0x0008B511
// NAME: proto-pdb:default.pdb
// ??1SwitchMuseumMain: compiler-generated (implicit); emitted by pin_emit_SwitchMuseumMain_dtor
class SwitchMuseumMain;

// 6.4 T16.c3: unguarded, the cut row now names ??1SwitchMuseumMain (6.4 T14.c2 fold rename)
// best: ??1SwitchMuseumMain (0x0008B511, cut extent 18 = row) match_one bytes match (masked 0), objdiff None; fold-name
// wall (C0377): the delink cut and the lane row name the folded VA ??1WheelPlatformAMain (`not defined in Switch.obj`);
// lift = the cut/row named ??1SwitchMuseumMain (pinned, symbols_pin.txt) + re-cut
// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1SwitchMuseumMain@@UAE@XZ (0x0008B511, folded
// with ~WheelPlatformAMain and others) in this unit via the ctor 0x0008B485 (not matched); this qualified call
// odr-uses it instead ([[emitter]] row)
void pin_emit_SwitchMuseumMain_dtor(SwitchMuseumMain* p)
{
    p->SwitchMuseumMain::~SwitchMuseumMain();
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x0008BA01
// NAME: proto-pdb:default.pdb
SwitchMuseumMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("SwitchMuseumMain", creationFunc);
}
