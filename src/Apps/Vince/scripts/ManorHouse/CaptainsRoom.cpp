#include "../../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    typedef basic_string<E, T, A> _Myt;
    basic_string(const _Myt& _Right);
    basic_string(const _Myt& _Right, unsigned int _Roff, unsigned int _Count);
    basic_string(const E* ptr);
    ~basic_string() { _Tidy(true); }
    _Myt& operator=(const _Myt& _Right) { return assign(_Right, 0, npos); }
    _Myt& assign(const _Myt& _Right, unsigned int _Roff, unsigned int _Count);
    int compare(const E* _Ptr) const;
    unsigned int find(const E* _Ptr, unsigned int _Off, unsigned int _Count) const;
    unsigned int find(E _Ch, unsigned int _Off = 0) const { return find((const E*)&_Ch, _Off, 1); }
    _Myt substr(unsigned int _Off = 0, unsigned int _Count = npos) const { return _Myt(*this, _Off, _Count); }
    static const unsigned int npos = (unsigned int)(-1);

protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    unsigned int _pad00[0x1C / 4]; // was char _pad00[0x1C]: retail aligns string temps to 4 (DollyMain::Activate)
};
template <class T, class A = allocator<T> > class deque {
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
template <class E, class T, class A>
basic_string<E, T, A> operator+(const E* _Left, const basic_string<E, T, A>& _Right);
template <class E, class T, class A>
inline bool operator==(const basic_string<E, T, A>& _Left, const E* _Right)
{
    return _Left.compare(_Right) == 0;
}
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
struct Vector3 { // NAME: proto-pdb:default.pdb
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
struct Quaternion { // NAME: proto-pdb:default.pdb
    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
struct AABox;                // NAME: proto-pdb:default.pdb
class SwampSceneNode;        // NAME: proto-pdb:default.pdb
class SwampScript;           // NAME: proto-pdb:default.pdb
class Critter;               // NAME: proto-pdb:default.pdb
class AnimationResource;     // NAME: proto-pdb:default.pdb
class AnimationControl;      // NAME: proto-pdb:default.pdb
template <class T> class ResourceHandle; // NAME: proto-pdb:default.pdb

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

    char field_4[0x1C];                // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    CritterMain(SwampSceneNode* node);
    virtual ~CritterMain();
    virtual void Message(SwampScript*, int, void*);
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);
    virtual void Load(const BeepTDF&);
    virtual SwampString Save();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C
    Critter* GetCritter();

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
    SwampScript* GetScript() const;
    void SetOption(unsigned int option, bool on, bool recurse);
    unsigned int GetZone() const;
    const Vector3& GetLocation() const { return _Location; }

    char field_4[0x34 - 0x4];          // 0x04
    Vector3 _Location;                 // 0x34
    char field_40[0xA4 - 0x40];        // 0x40
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { _RefCount++; }
    void SubRef() { _RefCount--; }
    const SwampString& GetName() const { return _Name; }

    SwampString _Name;                 // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};
class SoundResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};
class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ResourceHandle& operator=(const ResourceHandle& h);
    ResourceHandle(const ResourceHandle<T>& h) : _Resource(h._Resource)
    {
        if (_Resource)
            _Resource->AddRef();
    }
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }
    bool IsValid() const { return _Resource != 0; }
    T& operator()() { return *_Resource; }

    T* _Resource;                      // 0x00
};

// src proto-pdb:default.pdb GatorNode base CollidableCylinder : CollidableNode : SwampSceneNode, all at 0x0; only SwampSceneNode modelled
class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>& anim, bool restart, bool loop);
    void SetAnimSpeed(float speed);

    char field_A4[0x200 - 0xA4];       // 0xA4
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

// Retail layout: retail disasm puts _defaultIdleAnim at 0x288 (proto PDB 0x278).
class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<AnimationResource> GetDefaultIdleAnim() const { return _defaultIdleAnim; }
    void SetDefaultIdleAnim(ResourceHandle<AnimationResource> ah);

    char field_200[0x288 - 0x200];     // 0x200
    ResourceHandle<AnimationResource> _defaultIdleAnim; // 0x288 (proto 0x278)
    char field_28C[0x2C8 - 0x28C];     // 0x28C
};
DECOMP_SIZE_ASSERT(Critter, 0x2C8);

inline Critter* CritterMain::GetCritter() { return (Critter*)_node; }

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    char field_2C8[0x2F5 - 0x2C8];     // 0x2C8
    bool _inputEnabled;                // 0x2F5 proto 0x2E5
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString&);
    Critter* Create(const SwampString& name, const SwampString& scriptname, const char* species,
                    ResourceHandle<ModelResource> mh, const Vector3& loc, const Quaternion& orient, unsigned int zone);

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

void* operator new(unsigned int size, const char* file, int line);

class LevelScript : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    LevelScript(SwampSceneNode* node, bool isZone);
    virtual ~LevelScript();
    virtual void TimerEvent(unsigned int timerId);
    virtual void EnteringRegion(SwampSceneNode* node);
    virtual void LeavingRegion(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void Load(const BeepTDF& tdf);
    virtual SwampString Save();
    virtual bool DoProgressHint(int level, const SwampString& name); // vtable+0x64

    char field_4C[0x64 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

class CaptainsRoomRegionMain : public LevelScript { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
public:
    CaptainsRoomRegionMain(SwampSceneNode* node);
    virtual void EnteringRegion(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(CaptainsRoomRegionMain, 0x64);

class ButlerStartRegionMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
public:
    ButlerStartRegionMain(SwampSceneNode* node);
    virtual void EnteringRegion(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(ButlerStartRegionMain, 0x4C);

class ButlerResetRegionMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
public:
    ButlerResetRegionMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(ButlerResetRegionMain, 0x4C);

class CaptainBrusqueMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_FINISHED_THANKS = 0x14
    };
    enum {
        STATE_IDLE = 0x0,
        STATE_CRUMPLED = 0x1
    };
    CaptainBrusqueMain(SwampSceneNode* node);
    virtual bool TestActivate() const;
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void Activate();
    virtual void InvalidateScript();
protected:
    // access: the retail symbol is protected (?SetState@CaptainBrusqueMain@@MAEXH@Z)
    virtual void SetState(int);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    Critter* _dolly;                   // 0xBC
};
DECOMP_SIZE_ASSERT(CaptainBrusqueMain, 0xC0);

// FUNCTION: USA 0x0008ECD7
// PROTOTYPE: PREVIEW 0x0047A396 identical
// NAME: proto-pdb:default.pdb
void CaptainBrusqueMain::Message(SwampScript* source, int message, void* data)
{
    if (message != MESSAGE_FINISHED_THANKS) {
        CritterMain::Message(source, message, data);
        return;
    }
    if (_dolly) {
        _dolly->Invalidate();
        _dolly = 0;
    }
    SetState(STATE_CRUMPLED);
}

// FUNCTION: USA 0x0008ED17
// PROTOTYPE: PREVIEW 0x0047A3D6 identical
// NAME: proto-pdb:default.pdb
void CaptainBrusqueMain::InvalidateScript()
{
    if (_dolly) {
        _dolly->Invalidate();
        _dolly = 0;
    }
    CritterMain::InvalidateScript();
}

class BasicDoorMain : public CritterMain { // NAME: proto-pdb:default.pdb

    char field_BC[0x110 - 0xBC];       // 0xBC
};
DECOMP_SIZE_ASSERT(BasicDoorMain, 0x110);

class PassageExitMain : public BasicDoorMain { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
public:
    PassageExitMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(PassageExitMain, 0x110);

class PassageEnterMain : public BasicDoorMain { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
public:
    PassageEnterMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(PassageEnterMain, 0x110);

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
    SwampScript* Create(const SwampString& name, SwampSceneNode* node) const;
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString& name);
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};
class ModelManager : public ResourceManager<ModelResource> { // NAME: proto-pdb:default.pdb
};

class RegionTrigger : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};

class RegionManager { // NAME: proto-pdb:default.pdb
public:
    RegionTrigger* Find(const SwampString& name);
    void NotifyMatchingRegions(const char* prefix, SwampScript* source, int message, void* data);
};

class SoundManager; // NAME: proto-pdb:default.pdb

class Swamp { // NAME: proto-pdb:default.pdb
public:
    AnimationManager& GetAnimationManager() const { return *_animationManager; }
    RegionManager& GetRegionManager() const { return *_regionManager; }
    ModelManager& GetModelManager() const { return *_modelManager; }
    SoundManager& GetSoundManager() const { return *_soundManager; }

    char field_0[0x18];                // 0x00
    AnimationManager* _animationManager; // 0x18
    char field_1C[0x28 - 0x1C];        // 0x1C
    ModelManager* _modelManager;       // 0x28
    char field_2C[0x30 - 0x2C];        // 0x2C
    RegionManager* _regionManager;     // 0x30
    SoundManager* _soundManager;       // 0x34
};
extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class Locator { // NAME: proto-pdb:default.pdb
public:
    const Vector3& GetLocation() const { return _pos; }

    Vector3 _pos;                      // 0x00
    char field_C[0x48 - 0xC];          // 0x0C
};
class LocatorManager { // NAME: proto-pdb:default.pdb
public:
    Locator* Find(const SwampString& s) const;
};
extern LocatorManager* g_locatorManager; // NAME: proto-pdb:default.pdb

template <class T> class SwampShuffleQueue { // NAME: proto-pdb:default.pdb
public:
    T Fetch();
    void PushBack(T rval);
    void Shuffle();

    std::deque<T> _queue;              // 0x00
};

class SoundNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void Play();
    void SetMinDistance(float);
    void SetMaxDistance(float);
};

class SoundManager : public ResourceManager<SoundResource> { // NAME: proto-pdb:default.pdb
public:
    static SoundNode* CreateSound(const ResourceHandle<SoundResource>&, const SwampString&, unsigned int, SwampSceneNode*, bool);
};

class MultiAnimation { // NAME: proto-pdb:default.pdb
public:
    void Load(const SwampString& baseName, const char* formatString, int startindex);
    ResourceHandle<AnimationResource> FetchAnim() { return _animQueue.Fetch(); }
    operator ResourceHandle<AnimationResource>() { return FetchAnim(); }
    SwampShuffleQueue<ResourceHandle<AnimationResource> > _animQueue; // 0x00
};
DECOMP_SIZE_ASSERT(MultiAnimation, 0x14);

// FUNCTION: USA 0x0008F6B0
// NAME: proto-pdb:default.pdb
// ??_GDollyMain (alias ??_EDollyMain): compiler-generated with the vtable DollyMain's ctor emits
// FUNCTION: USA 0x0008F6CC
// NAME: proto-pdb:default.pdb
class DollyMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
public:
    enum {
        STATE_IDLE = 0x0,
        STATE_GIGGLING = 0x1,
        STATE_NOTHAPPY = 0x2
    };
    DollyMain(SwampSceneNode* node);
    virtual bool TestActivate() const;
    virtual void Activate();
    virtual void AnimationFinished();
    virtual void AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void InvalidateScript();
protected:
    // access: the retail symbol is protected (?SetState@DollyMain@@MAEXH@Z)
    virtual void SetState(int);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    int field_BC;                      // 0xBC
    Critter* _poodle;                  // 0xC0
    bool field_C4;                     // 0xC4
    char field_C5[0xC8 - 0xC5];        // 0xC5
    ResourceHandle<AnimationResource> _animDollyGiggle;  // 0xC8
    ResourceHandle<AnimationResource> _animPoodleGiggle; // 0xCC
    MultiAnimation _animNotHappy;      // 0xD0
    SwampShuffleQueue<ResourceHandle<SoundResource> > _giggleComments; // 0xE4
};
DECOMP_SIZE_ASSERT(DollyMain, 0xF8);

// FUNCTION: USA 0x0008ED68
// PROTOTYPE: PREVIEW 0x0047A427 identical
// NAME: proto-pdb:default.pdb
void DollyMain::InvalidateScript()
{
    if (_poodle) {
        _poodle->Invalidate();
        _poodle = 0;
    }
    CritterMain::InvalidateScript();
}

// FUNCTION: USA 0x0008ED89
// PROTOTYPE: PREVIEW 0x0047A448 identical
// NAME: proto-pdb:default.pdb
SwampScript* ButlerStartRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\captainsroom\\CaptainsRoom.h", 81) ButlerStartRegionMain(node);
}

// FUNCTION: USA 0x0008EDAD
// PROTOTYPE: PREVIEW 0x0047A46C identical
// NAME: proto-pdb:default.pdb
SwampScript* ButlerResetRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\captainsroom\\CaptainsRoom.h", 97) ButlerResetRegionMain(node);
}

// FUNCTION: USA 0x0008EE3F
// PROTOTYPE: PREVIEW 0x0047A56F identical
// NAME: proto-pdb:default.pdb
void CaptainBrusqueMain::Activate()
{
    if (_dolly)
        _dolly->GetScript()->Activate();
}

// FUNCTION: USA 0x0008EEE9
// PROTOTYPE: PREVIEW 0x0047A619 identical
// NAME: proto-pdb:default.pdb
void CaptainBrusqueMain::SetState(int state)
{
    // !FAKE: c2 register allocation; neutral pointer local; retail reads _node once into esi (no PDB local)
    GatorNode* p = (GatorNode*)_node;
    _state = state;
    switch (state) {
    case STATE_IDLE:
        p->StartAnimation(g_swamp->GetAnimationManager().Load("captainBrusque_idle"), true, false);
        break;
    case STATE_CRUMPLED:
        p->StartAnimation(g_swamp->GetAnimationManager().Load("captainBrusque_dollyThanksVince"), false, true);
        p->SetAnimSpeed(0.0f);
        break;
    }
}

// FUNCTION: USA 0x0008EFA0
// PROTOTYPE: PREVIEW 0x0047A6D0 identical
// NAME: proto-pdb:default.pdb
void ButlerStartRegionMain::EnteringRegion(SwampSceneNode* node)
{
    // !FAKE: c1xx front end; temporary; retail destroys the "busybutler" string before GetScript, a one-expression chain keeps it to the end (match_one 67.83 -> 100.0)
    Critter* critter = pManager->Find("busybutler");
    critter->GetScript()->Message(this, 0x14, 0); // src proto-pdb:default.pdb MESSAGE_START
}

// FUNCTION: USA 0x0008F03A
// PROTOTYPE: PREVIEW 0x0047A76A identical
// NAME: proto-pdb:default.pdb
CaptainBrusqueMain::CaptainBrusqueMain(SwampSceneNode* node) : CritterMain(node), _dolly(0)
{
    Locator* dollyloc = g_locatorManager->Find("locator_dolly");
    // !FAKE: c2 register allocation; stand-in locals sequenced in the call's object expression; retail spills the model
    // manager then pManager before the args (match_one 95.16 -> 98.16 -> 100.0)
    // Stands in for: _dolly = pManager->Create("dolly", "dolly", "dolly", g_swamp->GetModelManager().Load("dolly_base"), dollyloc->GetLocation(), _node->GetWorldRotation(), _node->GetZone());
    ModelManager* v0; CritterManager* v1;
    _dolly = (v0 = &g_swamp->GetModelManager(), v1 = pManager)->Create("dolly", "dolly", "dolly", v0->Load("dolly_base"),
                                     dollyloc->GetLocation(), _node->GetWorldRotation(), _node->GetZone());
    SetState(STATE_IDLE);
}

// FUNCTION: USA 0x0008F131
// PROTOTYPE: PREVIEW 0x0047A861 identical
// NAME: proto-pdb:default.pdb
SwampScript* CaptainBrusqueMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\captainsroom\\CaptainsRoom.h", 31) CaptainBrusqueMain(node);
}

// FUNCTION: USA 0x0008F158
// PROTOTYPE: PREVIEW 0x0047A888 identical
// NAME: proto-pdb:default.pdb
void DollyMain::AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone)
{
    if (name == "trigger_giggle") {
        // !FAKE: c1xx front end; neutral stand-in local; the PDB records no local for the sound node
        SoundNode* p = SoundManager::CreateSound(_giggleComments.Fetch(), "dolly_giggle", 10, GetNode(), true);
        p->SetMinDistance(2.0f);
        p->SetMaxDistance(10.0f);
        p->Play();
    }
}

// FUNCTION: USA 0x0008F1E9
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 97.624, bytes differ at +0x5 (frame 0x68 vs 0x64); wall-temp-slot: retail keeps the
// _animNotHappy Fetch return temp in the dead `state` arg slot [ebp+8], ours a new frame slot [ebp-8] (C0275 class;
// 12 forms tried, T14.c3 log; 9 more probed free in 5.4 T15.c3, slot unchanged; 5.4 T15.c7 probed
// static_cast<const RH&>(_animQueue.Fetch()) and *&Fetch(): copy elided, ah built at [ebp-4], 377 B, normdiff 111).
// Lift: a source form that lets c2 pack that temp into the arg slot.
void DollyMain::SetState(int state)
{
    _state = state;
    switch (state) {
    case STATE_IDLE:
        GetCritter()->StartAnimation(GetCritter()->GetDefaultIdleAnim(), false, false);
        _poodle->StartAnimation(_poodle->GetDefaultIdleAnim(), false, false);
        break;
    case STATE_GIGGLING:
        GetCritter()->StartAnimation(_animDollyGiggle, false, false);
        _poodle->StartAnimation(_animPoodleGiggle, false, false);
        break;
    case STATE_NOTHAPPY:
        ResourceHandle<AnimationResource> ah = _animNotHappy;
        if (ah.IsValid()) {
            GetCritter()->StartAnimation(ah, false, false);
            SwampString n = ah().GetName();
            n = "poodle_" + n.substr(n.find('_') + 1);
            _poodle->StartAnimation(g_swamp->GetAnimationManager().Load(n), false, false);
        }
        break;
    }
}
#endif

// FUNCTION: USA 0x0008F3D8
// NAME: proto-pdb:default.pdb
DollyMain::DollyMain(SwampSceneNode* node) : CritterMain(node), _poodle(0), field_C4(false)
{
    GetCritter()->SetDefaultIdleAnim(g_swamp->GetAnimationManager().Load("dolly_idle"));
    // !FAKE: c2 register allocation; stand-in locals sequenced in the call's object expression; retail spills the model
    // manager, then reuses one _node load for the location, rotation and zone args (match_one 92.85 -> 95.17 -> 100.0)
    // Stands in for: _poodle = pManager->Create("poodle", "poodle", "poodle", g_swamp->GetModelManager().Load("poodle_base"), _node->GetLocation(), _node->GetWorldRotation(), _node->GetZone());
    ModelManager* v0; SwampSceneNode* v1; CritterManager* v2;
    _poodle = (v0 = &g_swamp->GetModelManager(), v1 = _node, v2 = pManager)->Create("poodle", "poodle", "poodle", v0->Load("poodle_base"),
                                      v1->GetLocation(), v1->GetWorldRotation(), v1->GetZone());
    _poodle->SetDefaultIdleAnim(g_swamp->GetAnimationManager().Load("poodle_idle"));
    _animDollyGiggle = g_swamp->GetAnimationManager().Load("dolly_ambientgiggle001");
    _animPoodleGiggle = g_swamp->GetAnimationManager().Load("poodle_ambientgiggle001");
    _giggleComments.PushBack(g_swamp->GetSoundManager().Load("dolly_bm_01"));
    _giggleComments.PushBack(g_swamp->GetSoundManager().Load("dolly_bm_02"));
    _giggleComments.PushBack(g_swamp->GetSoundManager().Load("dolly_bm_03"));
    _giggleComments.Shuffle();
    _animNotHappy.Load("dolly_dollynothappy", "%s%02d", 1);
    SetState(STATE_IDLE);
}

// FUNCTION: USA 0x0008F769
// PROTOTYPE: PREVIEW 0x0047AE99 identical
// NAME: proto-pdb:default.pdb
SwampScript* PassageExitMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\captainsroom\\CaptainsRoom.h", 68) PassageExitMain(node);
}

// FUNCTION: USA 0x0008F790
// PROTOTYPE: PREVIEW 0x0047AEC0 identical
// NAME: proto-pdb:default.pdb
SwampScript* DollyMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\captainsroom\\CaptainsRoom.h", 111) DollyMain(node);
}

// FUNCTION: USA 0x0008F7B7
// NAME: proto-pdb:default.pdb
CaptainsRoomRegionMain::CaptainsRoomRegionMain(SwampSceneNode* node)
    : LevelScript(node, true)
{
}

// FUNCTION: USA 0x0008F7D1
// NAME: proto-pdb:default.pdb
SwampScript* PassageEnterMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\captainsroom\\CaptainsRoom.h", 58) PassageEnterMain(node);
}

// FUNCTION: USA 0x0008F7F8
// NAME: proto-pdb:default.pdb
SwampScript* CaptainsRoomRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\manorhouse\\captainsroom\\CaptainsRoom.h", 17) CaptainsRoomRegionMain(node);
}

// FUNCTION: USA 0x0008F81C
// NAME: proto-pdb:default.pdb
CaptainsRoomRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("CaptainsRoomRegionMain", creationFunc);
}

// FUNCTION: USA 0x0008F858
// NAME: proto-pdb:default.pdb
CaptainBrusqueMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("CaptainBrusqueMain", creationFunc);
}

// FUNCTION: USA 0x0008F894
// NAME: proto-pdb:default.pdb
PassageEnterMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PassageEnterMain", creationFunc);
}

// FUNCTION: USA 0x0008F8D0
// NAME: proto-pdb:default.pdb
PassageExitMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PassageExitMain", creationFunc);
}

// FUNCTION: USA 0x0008F90C
// NAME: proto-pdb:default.pdb
ButlerStartRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ButlerStartRegionMain", creationFunc);
}

// FUNCTION: USA 0x0008F948
// NAME: proto-pdb:default.pdb
ButlerResetRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ButlerResetRegionMain", creationFunc);
}

// FUNCTION: USA 0x0008F984
// NAME: proto-pdb:default.pdb
DollyMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DollyMain", creationFunc);
}

class Level { // NAME: proto-pdb:default.pdb
public:
    SwampScript* GetScript() { return _script; }

    char field_0[0xC];                 // 0x00 (not reached)
    SwampScript* _script;              // 0x0C
};

class LevelLoader { // NAME: proto-pdb:default.pdb
public:
    static LevelLoader& Instance();
    Level* GetCurLevel() { return _curLevel; }

    char field_0[0x4];                 // 0x00
    Level* _curLevel;                  // 0x04
};

class AnimCam { // NAME: proto-pdb:default.pdb
public:
    static void Return(float);
    static AnimCam* SwitchTo(const SwampString&, float, bool, float);
};

namespace BeepLib { // NAME: proto-pdb:default.pdb
double Random(unsigned int, unsigned int);
}

// FUNCTION: USA 0x0008EDD1
// PROTOTYPE: PREVIEW 0x0047A490 near-identical
// NAME: proto-pdb:default.pdb
void DollyMain::AnimationFinished()
{
    if (_state == STATE_NOTHAPPY) {
        pManager->_vinceCache->_inputEnabled = true;
        AnimCam::Return(0.0f);
        SetState(STATE_IDLE);
        field_BC = (int)BeepLib::Random(3, 7);
    } else if (--field_BC <= 0) {
        SetState(field_C4 != false);
        field_BC = (int)BeepLib::Random(3, 7);
    } else {
        SetState(STATE_IDLE);
    }
}

// FUNCTION: USA 0x0008FCA6
// NAME: proto-pdb:default.pdb
void DollyMain::Activate()
{
    // !FAKE: provenance; neutral stand-in local; the PDB records no local for the level script (esi in retail)
    SwampScript* v0 = LevelLoader::Instance().GetCurLevel()->GetScript();
    bool solvedUG = false;
    bool solvedTR = false;
    // 0x1B, 0x19: ManorHouseLevelMain::Messages, two PDB records disagree on their names
    v0->Message(this, 0x1B, &solvedTR);
    v0->Message(this, 0x19, &solvedUG);
    if (solvedUG && solvedTR) {
        SwampScriptManager::Instance().Create("DollThanksVinceCutscene", 0);
    } else {
        pManager->_vinceCache->_inputEnabled = false;
        AnimCam::SwitchTo("camera_dollyNotHappy", 0.0f, false, 0.0f);
        SetState(STATE_NOTHAPPY);
    }
}

// FUNCTION: USA 0x0008F9C0
// NAME: proto-pdb:default.pdb
void DollyMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case 0x6: {
        CritterMain::Message(source, message, data);
        bool v0 = false;
        LevelLoader::Instance().GetCurLevel()->GetScript()->Message(this, 0x1F, &v0);
        RegionTrigger* v1 = g_swamp->GetRegionManager().Find("cutscene");
        field_C4 = false;
        v1->GetScript()->Message(this, 0x14, &field_C4);
        if (v0) {
            _poodle->Invalidate();
            _poodle = 0;
            Critter* v2 = pManager->Find("activator_captainBrusque");
            if (v2)
                v2->GetScript()->Message(this, 0x14, 0);
            Critter* brusque = pManager->Find("captainbrusque");
            brusque->GetScript()->Message(this, 0x14, 0);
        } else if (!field_C4) {
            Critter* v2 = pManager->Find("activator_captainBrusque");
            if (v2)
                v2->SetOption(2, true, true);
            _node->SetOption(2, true, false);
            _poodle->SetOption(2, true, false);
        }
        break;
    }
    case 0x14: {
        field_C4 = true;
        field_BC = (int)BeepLib::Random(3, 7);
        SetState(STATE_IDLE);
        Critter* enter = pManager->Find("passageEnter");
        int v3 = 0;
        enter->GetScript()->Message(this, 0x18, &v3);
        if (!v3) {
            enter->GetScript()->Message(this, 0x14, 0);
            Critter* exit = pManager->Find("passageExit");
            exit->GetScript()->Message(this, 0x14, 0);
            AnimCam::SwitchTo("camera_secretDoor", 2.0f, false, 0.0f);
            g_swamp->GetRegionManager().NotifyMatchingRegions("areaload_", 0, 0x14, 0);
            LevelLoader::Instance().GetCurLevel()->GetScript()->Message(this, 0x1C, 0);
        }
        break;
    }
    case 0x15:
        if (_poodle) {
            _poodle->Invalidate();
            _poodle = 0;
        }
        LevelLoader::Instance().GetCurLevel()->GetScript()->Message(this, 0x1E, 0);
        break;
    default:
        CritterMain::Message(source, message, data);
        break;
    }
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1DollyMain@@UAE@XZ in this unit (no matched
// function odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_DollyMain_dtor(DollyMain* p)
{
    p->DollyMain::~DollyMain();
}
