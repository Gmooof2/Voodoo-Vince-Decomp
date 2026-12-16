#include "../../../../include/decomp.h"

#pragma warning(disable: 4530)
#include <string>
#include <deque>
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class BeepTDF { // NAME: proto-pdb:default.pdb
public:
    bool GetBoolRecord(const SwampString& id, bool def) const;
};
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb

struct Vector3 { // NAME: proto-pdb:default.pdb
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};

#ifndef NON_MATCHING
// !FAKE: c1xx front end; declaration-only explicit specializations (C0132, C0154); retail calls these out of line; the
// header bodies would emit them here with EH funclets and throw info that relink refuses (C0090)
namespace std {
template <> void deque<Vector3,std::allocator<Vector3> >::_Tidy();
// retail 0x0001D5C2 (named fold alias); the VC 7.1 body (throw length_error) emits unnamed throw-info data (C0236)
template <> void deque<Vector3,std::allocator<Vector3> >::_Xlen() const;
template <> Vector3** _Uninitialized_copy(Vector3**, Vector3**, Vector3**, std::allocator<Vector3*>&); // 0x0007F3FD
template <> basic_string<char,std::char_traits<char>,std::allocator<char> >::basic_string(const char *);
template <> void basic_string<char,std::char_traits<char>,std::allocator<char> >::_Tidy(bool,unsigned int);
}
#endif

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef() { _RefCount--; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ResourceHandle& operator=(const ResourceHandle& other);
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }

    T* _Resource;                      // 0x00
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString& name);
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    char field_0[0x18];                // 0x00
    AnimationManager* GetAnimationManager() { return _animationManager; }
    AnimationManager* _animationManager; // 0x18
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

enum CritterType { // NAME: proto-pdb:default.pdb
    CRITTER_TYPE_STATIC = 0x4
};

struct AABox;                // NAME: proto-pdb:default.pdb
struct Quaternion;           // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
};

class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void SetAnimSpeed(float);
    void SetMovingPlatform(bool b) { _movingPlatform = b; }
    void StartUVScroll();
    void StopUVScroll() { _uvScrolling = false; }

    char field_4[0xC0 - 0x4];          // 0x04
    bool _movingPlatform;              // 0xC0
    char field_C1[0xC3 - 0xC1];        // 0xC1
    bool _uvScrolling;                 // 0xC3
    char field_C4[0x200 - 0xC4];       // 0xC4
};

// Retail layout: Critter _CritterType 0x258 -> 0x268 (+0x10).
class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    char field_200[0x234 - 0x200];     // 0x200
    Vector3 _homePosition;             // 0x234
    char field_240[0x268 - 0x240];     // 0x240
    CritterType _CritterType;          // 0x268
    char field_26C[0x2D8 - 0x26C];     // 0x26C
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString&);
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class Locator { // NAME: proto-pdb:default.pdb
public:
    const Vector3& GetLocation() const { return _pos; }

    Vector3 _pos;                      // 0x00
};

class LocatorManager { // NAME: proto-pdb:default.pdb
public:
    Locator* Find(const SwampString& s) const;
};

extern LocatorManager* g_locatorManager; // NAME: proto-pdb:default.pdb

class SoundNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static SoundNode* CreateSound(const SwampString&, unsigned int, SwampSceneNode*, bool);
};

enum { // NAME: proto-pdb:default.pdb
    MESSAGE_GAMESTART = 0x6,
    MESSAGE_WHAMMY_START = 0x9,
    MESSAGE_WHAMMY_FINISH = 0xA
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

    void RegisterTimerEvent(unsigned int, float, bool);
    void RemoveTimerEvents();
    void SetSleeping(bool b) { _sleeping = b; }

    char field_4[0x1C];                // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x2D - 0x24];        // 0x24
    bool _sleeping;                    // 0x2D
    char field_2E[0x4C - 0x2E];        // 0x2E
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    CritterMain(SwampSceneNode* node);
    virtual ~CritterMain();
    virtual void Message(SwampScript*, int, void*);
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    Critter* GetCritter() { return static_cast<Critter*>(_node); }
protected:
    virtual void SetState(int);                                    // vtable+0x6C
public:

    int _state;                       // 0x4C
    char field_50[0x6C];               // 0x50
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

// FUNCTION: USA 0x0007B380
// NAME: proto-pdb:default.pdb
// FUNCTION: USA 0x0007B39C
// NAME: proto-pdb:default.pdb
class OvenMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_DISABLEOVEN = 0x14,
        MESSAGE_COOKIE_WALKING = 0x15,
        MESSAGE_STOP_BELT = 0x16,
        MESSAGE_START_BELT = 0x17,
        MESSAGE_COOKIE_KILLED = 0x18
    };
    OvenMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    virtual void Activate();
    virtual void AnimationFinished();
    virtual void TimerEvent(unsigned int);
    virtual void Message(SwampScript*, int, void*);
    virtual void Load(const BeepTDF& tdf);
    virtual SwampString Save();

    ResourceHandle<AnimationResource> _open; // 0xBC
    bool _active;                      // 0xC0
    bool _makeCookies;                 // 0xC1
    bool _noMoreCookies;               // 0xC2
    int _cookieNum;                    // 0xC4
    int _bakeCount;                    // 0xC8
    SoundNode* _beltSound;             // 0xCC
    std::deque<Vector3> _gingerDMLocs; // 0xD0
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(OvenMain, 0xE4);

// FUNCTION: USA 0x0007B188
// PROTOTYPE: PREVIEW 0x0046718F identical
// NAME: proto-pdb:default.pdb
// best: match_one objdiff 100.0, bytes match (4.3 T7.c1); was walled: provenance_lint nested operator
// (C0212) -- lifted 5.3 T2.c1 (C0369)
template Vector3 const & std::deque<Vector3,std::allocator<Vector3> >::const_iterator::operator*()const;

// FUNCTION: USA 0x0007B297
// NAME: proto-pdb:default.pdb
template Vector3 & std::deque<Vector3,std::allocator<Vector3> >::front();

// FUNCTION: USA 0x0007B602
// PROTOTYPE: PREVIEW 0x00467609 identical
// NAME: proto-pdb:default.pdb
// VC 7.1 <deque> body verbatim as an explicit specialization: the header's _Xlen cannot be redeclared noreturn
// (C2381), so `__assume(0)` restates its throw body's effect (C0237, !FAKE) and no throw-info is emitted
template <> void std::deque<Vector3,std::allocator<Vector3> >::_Growmap(size_type _Count)
{
    if (max_size() / _DEQUESIZ - _Mapsize < _Count) {
        _Xlen();
        __assume(0); // !FAKE: c2 noreturn; __assume(0) restating noreturn; no before/after recorded (C0237)
    }

    size_type _Inc = _Mapsize / 2;
    if (_Inc < _DEQUEMAPSIZ)
        _Inc = _DEQUEMAPSIZ;
    if (_Count < _Inc && _Mapsize <= max_size() / _DEQUESIZ - _Inc)
        _Count = _Inc;
    size_type _Myboff = _Myoff / _DEQUESIZ;
    _Mapptr _Newmap = this->_Almap.allocate(_Mapsize + _Count);
    _Mapptr _Myptr = _Newmap + _Myboff;

    _Myptr = _Uninitialized_copy(_Map + _Myboff, _Map + _Mapsize, _Myptr, this->_Almap);
    if (_Myboff <= _Count) {
        _Myptr = _Uninitialized_copy(_Map, _Map + _Myboff, _Myptr, this->_Almap);
        _Uninitialized_fill_n(_Myptr, _Count - _Myboff, (_Tptr)0, this->_Almap);
        _Uninitialized_fill_n(_Newmap, _Myboff, (_Tptr)0, this->_Almap);
    } else {
        _Uninitialized_copy(_Map, _Map + _Count, _Myptr, this->_Almap);
        _Myptr = _Uninitialized_copy(_Map + _Count, _Map + _Myboff, _Newmap, this->_Almap);
        _Uninitialized_fill_n(_Myptr, _Count, (_Tptr)0, this->_Almap);
    }

    _Destroy_range(_Map + _Myboff, _Map + _Mapsize, this->_Almap);
    if (_Map)
        this->_Almap.deallocate(_Map, _Mapsize);

    _Map = _Newmap;
    _Mapsize += _Count;
}

// FUNCTION: USA 0x0007B707
// PROTOTYPE: PREVIEW 0x0046770E identical
// NAME: proto-pdb:default.pdb
template void std::deque<Vector3,std::allocator<Vector3> >::push_back(Vector3 const &);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

// FUNCTION: USA 0x0007B15E
// PROTOTYPE: PREVIEW 0x00467165 identical
// NAME: proto-pdb:default.pdb
void OvenMain::Activate()
{
    _active = true;
    RemoveTimerEvents();
    if (!_noMoreCookies)
        RegisterTimerEvent(0, 1.0f, false);
}

const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x0007B2AF
// PROTOTYPE: PREVIEW 0x004672B6 identical
// NAME: proto-pdb:default.pdb
SwampString OvenMain::Save()
{
    return format("\t\tnomorecookies=%d;\n", _noMoreCookies);
}

// FUNCTION: USA 0x0007B2CF
// PROTOTYPE: PREVIEW 0x004672D6 near-identical
// NAME: proto-pdb:default.pdb
OvenMain::OvenMain(SwampSceneNode* node)
    : CritterMain(node), _active(false), _makeCookies(false), _noMoreCookies(false), _cookieNum(0), _bakeCount(0),
      _beltSound(0)
{
    _open = g_swamp->GetAnimationManager()->Load("oven_doorOpen.anim");
    ((Critter*)_node)->_CritterType = CRITTER_TYPE_STATIC;
    _state = 0;
}

// FUNCTION: USA 0x0007B5A0
// NAME: proto-pdb:default.pdb
void OvenMain::Load(const BeepTDF& tdf)
{
    _noMoreCookies = tdf.GetBoolRecord("nomorecookies", false);
}

// FUNCTION: USA 0x0007B5DB
// PROTOTYPE: PREVIEW 0x004675E2 identical
// NAME: proto-pdb:default.pdb
SwampScript* OvenMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\bakery\\Oven.h", 21) OvenMain(node);
}

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1OvenMain@@UAE@XZ in this unit (no matched
// function odr-uses it); this qualified call odr-uses it instead (matched_set [[emitter]] row)
void pin_emit_OvenMain_dtor(OvenMain* p)
{
    p->OvenMain::~OvenMain();
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x0007BA1B
// NAME: proto-pdb:default.pdb
OvenMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("OvenMain", creationFunc);
}

// Retail layout: Conveyor _speed 0x2C8 -> 0x2D8 (+0x10).
class Conveyor : public Critter { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    void SetSpeed(float speed) { _speed = speed; }
private:
    static SwampSceneNode* creationFunc();
public:
    float _speed;                      // 0x2D8 (proto 0x2C8)
};

class SwampNodeManager { // NAME: proto-pdb:default.pdb
public:
    static SwampNodeManager& Instance();
    void Add(const SwampString& name, SwampSceneNode* (*func)());
};

// FUNCTION: USA 0x0007BA57
// NAME: proto-pdb:default.pdb
Conveyor::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("Conveyor", creationFunc);
}

// FUNCTION: USA 0x0007B761
// NAME: proto-pdb:default.pdb
void OvenMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_GAMESTART: {
        Locator* loc = g_locatorManager->Find("locator_monsterA");
        _gingerDMLocs.push_back(loc->GetLocation());
        loc = g_locatorManager->Find("locator_monsterB");
        _gingerDMLocs.push_back(loc->GetLocation());
        loc = g_locatorManager->Find("locator_monsterC");
        _gingerDMLocs.push_back(loc->GetLocation());
        Conveyor* conveyor = (Conveyor*)pManager->Find("conveyor");
        conveyor->SetMovingPlatform(true);
        Message(this, MESSAGE_STOP_BELT, 0);
        CritterMain::Message(source, message, data);
        break;
    }
    case MESSAGE_WHAMMY_START:
        GetCritter()->SetAnimSpeed(0.0f);
        SetSleeping(true);
        break;
    case MESSAGE_WHAMMY_FINISH:
        GetCritter()->SetAnimSpeed(1.0f);
        SetSleeping(false);
        break;
    case MESSAGE_DISABLEOVEN:
        Message(this, MESSAGE_STOP_BELT, 0);
        _noMoreCookies = true;
        break;
    case MESSAGE_COOKIE_WALKING:
        if (--_bakeCount == 0)
            Message(this, MESSAGE_STOP_BELT, 0);
        break;
    case MESSAGE_STOP_BELT: {
        GetCritter()->StopUVScroll();
        Conveyor* conveyor = (Conveyor*)pManager->Find("conveyor");
        conveyor->SetSpeed(0.0f);
        if (_beltSound) {
            _beltSound->Invalidate();
            _beltSound = 0;
        }
        break;
    }
    case MESSAGE_START_BELT: {
        GetCritter()->StartUVScroll();
        Conveyor* conveyor = (Conveyor*)pManager->Find("conveyor");
        conveyor->SetSpeed(-1.0f);
        _beltSound = SoundManager::CreateSound("qb_conveyor", 0xD, 0, false);
        break;
    }
    case MESSAGE_COOKIE_KILLED:
        _gingerDMLocs.push_back(((Critter*)data)->_homePosition);
        break;
    }
}
