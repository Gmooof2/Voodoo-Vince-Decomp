#include "../../../../include/decomp.h"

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
    unsigned int _pad00[5];            // 0x00
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;
const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb

class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};

struct Quaternion { // NAME: proto-pdb:default.pdb
    Quaternion(float x, float y, float z, float _w) : v(x, y, z), w(_w) {}

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);
class SwampScript;           // NAME: proto-pdb:default.pdb
class SwampGamePad;          // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    SwampScript* GetScript() const;
    unsigned int GetZone() const;

    char field_4[0xA4 - 0x4];          // 0x04
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { ++_RefCount; }
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
};

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};
class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};
class AnimationControl; // NAME: proto-pdb:default.pdb

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    ResourceHandle& operator=(const ResourceHandle&);

    T* _Resource;                      // 0x00
};

// GatorNode base CollidableCylinder : SwampSceneNode, not modelled
class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    const Vector3& GetVelocity() const { return _Velocity; }
    void SetVelocity(const Vector3& v) { _Velocity = v; }

    char field_A4[0x20C - 0xA4];       // 0xA4
    Vector3 _Velocity;                 // 0x20C
    char field_218[0x288 - 0x218];     // 0x218
    ResourceHandle<AnimationResource> _defaultIdleAnim; // 0x288 proto 0x278
};

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    const SwampGamePad* GetPad(int player) const;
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

    void* _hwnd;                       // 0x00
    SwampInput* _input;                // 0x04
    char field_8[0x18 - 0x8];          // 0x08
    AnimationManager* _animationManager; // 0x18
    char field_1C[0x68 - 0x1C];        // 0x1C
};
DECOMP_SIZE_ASSERT(Swamp, 0x68);

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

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
    void RegisterTimerEvent(unsigned int, float, bool);

    char field_4[0x1C];                // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    CritterMain(SwampSceneNode* node);
    virtual ~CritterMain();
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x4C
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

void* operator new(unsigned int size, const char* file, int line);

class Critter; // NAME: proto-pdb:default.pdb

class Locator { // NAME: proto-pdb:default.pdb
public:
    const Vector3& GetLocation() const { return _pos; }

    Vector3 _pos;                      // 0x00
};

class LocatorManager { // NAME: proto-pdb:default.pdb
public:
    Locator* Find(const SwampString&) const;
};
extern LocatorManager* g_locatorManager; // NAME: proto-pdb:default.pdb

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    void PlayHint(const SwampString&, const SwampString&);
    void EnableInput() { _inputEnabled = true; }
    void DisableInput() { _inputEnabled = false; }

    char field_28C[0x2F5 - 0x28C];     // 0x28C
    bool _inputEnabled;                // 0x2F5 (proto 0x2E5)
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString&);
    Critter* Create(const SwampString&, const SwampString&, const char*, ResourceHandle<ModelResource>, const Vector3&,
                    const Quaternion&, unsigned int);
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
DECOMP_SIZE_ASSERT(CritterManager, 0x2C);
extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString& name, unsigned int flags, SwampSceneNode* parent, bool bAttach,
                          float minDist3D, float maxDist3D);
};

class Settings { // NAME: proto-pdb:default.pdb
public:
    char field_0[0x34];                // 0x00
};
DECOMP_SIZE_ASSERT(Settings, 0x34);

class Globals : public Settings { // NAME: proto-pdb:default.pdb
public:
    char field_34[0x39C - 0x34];       // 0x34
    int _fireflyLanternFlies;          // 0x39C
};
extern Globals gSettings; // NAME: proto-pdb:default.pdb

class LanternMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_FIRSTLIGHT = 0,
        STATE_IDLE = 1,
        STATE_LIT = 2
    };
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_LIGHTLEVEL = 0x14
    };
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_STARTCUTSCENE = 0,
        TIMER_CUTSCENE = 1
    };
    LanternMain(SwampSceneNode* node);
    virtual ~LanternMain();
    virtual bool TestActivate() const;
    virtual void Activate();
    virtual void FrameTick();
    virtual void TimerEvent(unsigned int);
    virtual void AnimationFinished();
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void Load(const BeepTDF&);
    virtual SwampString Save();
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

public:
    int _flyCount;                     // 0xBC
    ResourceHandle<AnimationResource> _flyAnim; // 0xC0
    bool _fliesVanished;               // 0xC4
    int _curMirror;                    // 0xC8
};
DECOMP_SIZE_ASSERT(LanternMain, 0xCC);

// FUNCTION: USA 0x0006A5D2
// NAME: proto-pdb:default.pdb
void LanternMain::FrameTick()
{
    g_swamp->_input->GetPad(0);
}

// FUNCTION: USA 0x0006A5E2
// PROTOTYPE: PREVIEW 0x004569E0 near-identical
// NAME: proto-pdb:default.pdb
void LanternMain::AnimationFinished()
{
    // !FAKE: inliner; hand-inlined copy of _defaultIdleAnim; retail inlines GetDefaultIdleAnim, which CrawdadJimmys.cpp defines out of line (0x19E39), no before/after recorded
    // Stands in for: GetCritter()->GetDefaultIdleAnim()
    GetCritter()->StartAnimation(ResourceHandle<AnimationResource>(GetCritter()->_defaultIdleAnim), true, false);
}

// FUNCTION: USA 0x0006A615
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 95.45 (7.4 T19.c10), bytes mismatch: retail loads pManager into [ebp+8] after the handle arg, ours into [ebp-4] before the args (frame 0x68 vs 0x64); without v1, i leaves ebx (90.16)
// need: slot-0 ??_G fold 0x0006A74F now emitted by matched ??0CrawdadJimmyMain (CrawdadJimmys.obj, T19.c9 8010b1364): C0390 caveat predicts `our ranges overlap at 0x0006A74F` even at 100
LanternMain::LanternMain(SwampSceneNode* node) : CritterMain(node), _flyCount(0), _fliesVanished(false), _curMirror(0)
{
    _state = STATE_FIRSTLIGHT;
    for (int i = 0; i < 2; i++) {
        // !FAKE: c2 register allocation; stand-in locals assigned in the call order retail loads them; no before/after recorded (C0221)
        LocatorManager* v0;
        CritterManager* v1;
        Locator* locator = (v0 = g_locatorManager)->Find(format("locator_fireFlies%c", 'A' + i));
        (v1 = pManager)->Create(format("flies%d", i), "Fireflies", "Fireflies", ResourceHandle<ModelResource>(), locator->GetLocation(),
                         Quaternion(0.0f, 0.0f, 0.0f, 1.0f), _node->GetZone());
    }
    _flyAnim = g_swamp->GetAnimationManager().Load("lantern_hitByNet");
}
#endif

// FUNCTION: USA 0x0006A8FD
// PROTOTYPE: PREVIEW 0x00456CDF near-identical
// NAME: proto-pdb:default.pdb
bool LanternMain::TestActivate() const
{
    Critter* net = pManager->Find("net");
    if (net) {
        bool result;
        net->GetScript()->Message(0, 0x19, &result);
        return result;
    }
    return false;
}

class AnimCam { // NAME: proto-pdb:default.pdb
public:
    static void Return(float);
    static AnimCam* SwitchTo(const SwampString&, float, bool, float);
};

// FUNCTION: USA 0x0006A9F4
// NAME: proto-pdb:default.pdb
void LanternMain::TimerEvent(unsigned int id)
{
    switch (id) {
    case TIMER_STARTCUTSCENE: {
        Vector3 newvel = pManager->GetVince()->GetVelocity();
        newvel.z = 0.0f;
        newvel.x = 0.0f;
        pManager->GetVince()->SetVelocity(newvel);
        _curMirror = 0;
        RegisterFrameTick();
        pManager->GetVince()->PlayHint("charmaine_cc_dcc_03", "");
    }
    case TIMER_CUTSCENE:
        if (_curMirror > 0)
            AnimCam::Return(0.0f);
        if (_curMirror < 3) {
            RegisterTimerEvent(TIMER_CUTSCENE, 1.5f, false);
            AnimCam::SwitchTo(format("camera_mirror%c", _curMirror + '0'), 0.0f, false, 0.0f);
            _curMirror++;
            pManager->GetVince()->DisableInput();
        } else {
            pManager->GetVince()->EnableInput();
        }
        break;
    }
}

// FUNCTION: USA 0x0006AB30
// PROTOTYPE: PREVIEW 0x00456EEE identical
// NAME: proto-pdb:default.pdb
void LanternMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_LIGHTLEVEL:
        *(int*)data = _flyCount >= gSettings._fireflyLanternFlies;
        break;
    case 0x78:
        if (--_flyCount == 0) {
            if (!_fliesVanished) {
                if (pManager->Find("net"))
                    pManager->GetVince()->PlayHint("charmaine_cc_dcc_04", "");
                _fliesVanished = true;
            }
            SoundManager::PlaySound("ccdt_liteof", 0x20, _node, true, 0.0f, 0.0f);
            SetState(STATE_IDLE);
        }
        break;
    }
}

// FUNCTION: USA 0x0006AC3D
// PROTOTYPE: PREVIEW 0x00456FFB identical
// NAME: proto-pdb:default.pdb
SwampScript* LanternMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\crypt_city\\gwistlethorpe\\Lantern.h", 17) LanternMain(node);
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x0006AC64
// NAME: proto-pdb:default.pdb
LanternMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("LanternMain", creationFunc);
}
