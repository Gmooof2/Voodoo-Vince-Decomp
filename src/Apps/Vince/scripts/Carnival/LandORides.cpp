#include "../../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string(const E* _Ptr);
    ~basic_string() { _Tidy(true); }
    bool empty() const { return _Mysize == 0; }
protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    char _pad00[0x14];
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
template <class E, class T, class A>
basic_string<E, T, A> operator+(const E* _Left, const basic_string<E, T, A>& _Right);
template <class E, class T, class A>
basic_string<E, T, A> operator+(const basic_string<E, T, A>& _Left, const E* _Right);
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);
struct AABox;                // NAME: proto-pdb:default.pdb
struct Quaternion;           // NAME: proto-pdb:default.pdb
class SwampSceneNode;        // NAME: proto-pdb:default.pdb
class SwampScript;           // NAME: proto-pdb:default.pdb
class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum NodeOptions { DontDraw = 0x2 }; // NAME: proto-pdb:default.pdb
    const SwampString& GetName() const { return _Name; }
    SwampScript* GetScript() const;
    void SetOption(unsigned int option, bool on, bool recurse);
    void SetScript(const SwampString& name);
    Vector3 GetFacing() const;
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10

    char field_4[0x4];                 // 0x04
    SwampString _Name;                 // 0x08
    char field_24[0xA4 - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

enum _D3DFORMAT { // NAME: proto-pdb:default.pdb
    D3DFMT_X8R8G8B8 = 0x7
};

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { ++_RefCount; }
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
};

class TextureResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

class AnimationControl : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef();
    void SetAnimationSpeed(float);
    void SetAnimationTime(float time) { _time = time; }

    char field_20[0x38 - 0x20];        // 0x20
    float _time;                       // 0x38
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    bool IsValid() const { return _Resource != 0; }
    T& operator()() { return *_Resource; }

    T* _Resource;                      // 0x00
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString&);
};

class TextureManager : public ResourceManager<TextureResource> { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<TextureResource> CreateTexture(const void*, int, int, _D3DFORMAT, bool);
};

class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void OverrideTexture(const ResourceHandle<TextureResource>&, const ResourceHandle<TextureResource>&);
    ResourceHandle<AnimationControl> GetCurrentAnimation() const { return _currentAnim; }

    char field_A4[0x140 - 0xA4];       // 0xA4
    ResourceHandle<AnimationControl> _currentAnim; // 0x140
};

// src proto-pdb:default.pdb Vince base Critter : GatorNode : CollidableCylinder : CollidableNode : SwampSceneNode, all at 0x0; only Critter and SwampSceneNode modelled
// (7.2 T7.c4: GatorNode added for CarnivalRideMain::Message; CollidableCylinder/CollidableNode still not modelled)
class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    void SetTargetLocation(const SwampString& location, bool);
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString& name);
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
DECOMP_SIZE_ASSERT(CritterManager, 0x2C);
extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    float GetElapsedTime() const { return _elapsed; }
    float GetGameTime() const { return _gameTimePublic; }

    float _elapsed;                    // 0x00
    char field_4[0x4];                 // 0x04
    float _gameTimePublic;             // 0x08
    char field_C[0x120 - 0xC];         // 0x0C
};
DECOMP_SIZE_ASSERT(SwampInput, 0x120);

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampInput& GetInput() const { return *_input; }

    TextureManager& GetTextureManager() const { return *_textureManager; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    char field_8[0x38 - 0x8];          // 0x08
    TextureManager* _textureManager;   // 0x38
    char field_3C[0x68 - 0x3C];        // 0x3C
};
DECOMP_SIZE_ASSERT(Swamp, 0x68);
extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class Level { // NAME: proto-pdb:default.pdb
public:
    SwampScript* GetScript() { return _script; }

    char field_0[0xC];                 // 0x00
    SwampScript* _script;              // 0x0C
};

class LevelLoader { // NAME: proto-pdb:default.pdb
public:
    static LevelLoader& Instance();
    void RequestArea(const SwampString&, const SwampString&, bool, float, bool);
    Level* GetCurLevel() { return _curLevel; }

    char field_0[0x4];                 // 0x00
    Level* _curLevel;                  // 0x04
};

class SoundNode { // NAME: proto-pdb:default.pdb
public:
    void SetMinDistance(float);
    void SetMaxDistance(float);
    void Play();
};

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static SoundNode* CreateSound(const SwampString&, unsigned int, SwampSceneNode*, bool);
};

class AnimCam { // NAME: proto-pdb:default.pdb
public:
    static AnimCam* SwitchTo(const SwampString&, float, bool, float);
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

    char field_4[0x1C];                // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    CritterMain(SwampSceneNode* node);
    virtual ~CritterMain();
    virtual void Message(SwampScript* source, int message, void* data);
    Critter* GetCritter() { return (Critter*)_node; }
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
protected:
    virtual void SetState(int);                                    // vtable+0x6C
public:
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x4C
    virtual void Load(const BeepTDF&);                             // vtable+0x54
    virtual SwampString Save();                                    // vtable+0x58

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line);

class RidesCannonMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    RidesCannonMain(SwampSceneNode* node);
    virtual bool TestActivate() const;                             // vtable+0x04
    virtual void TimerEvent(unsigned int);                         // vtable+0x14
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE = 0,
        STATE_COUNTDOWN = 1,
        STATE_LAUNCH = 2,
        STATE_LAND = 3
    };
    enum Timers { // NAME: proto-pdb:default.pdb
        TIMER_LAUNCH = 0,
        TIMER_CHANGECAMERAS = 1,
        TIMER_RESUMEGAME = 2
    };
    virtual void Activate();
    virtual void FrameTick();

    float _moveScale;                  // 0xBC
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(RidesCannonMain, 0xC0);

class ChopperMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    ChopperMain(SwampSceneNode* node);
    virtual void Activate();
    virtual void Message(SwampScript* source, int message, void* data);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(ChopperMain, 0x4C);

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    bool CanCreate(const SwampString& name) const;
    SwampScript* Create(const SwampString& name, SwampSceneNode* node) const;
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

class CarnivalRideMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    virtual void Message(SwampScript* source, int message, void* data);

    SwampString _loopSoundName;        // 0xBC
};
DECOMP_SIZE_ASSERT(CarnivalRideMain, 0xD8);

class SwingCatsMain : public CarnivalRideMain { // NAME: proto-pdb:default.pdb
public:
    SwingCatsMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    // !FAKE: opaque tail; size from the retail creationFunc push (0xF4); the PDB says 0xD8, not reached
    char field_D8[0xF4 - 0xD8];        // 0xD8 (not reached)
};
DECOMP_SIZE_ASSERT(SwingCatsMain, 0xF4); // was 0xD8 (prototype PDB size)

class ZipperMain : public CarnivalRideMain { // NAME: proto-pdb:default.pdb
public:
    ZipperMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    // !FAKE: opaque tail; size from the retail creationFunc push (0xF4); the PDB says 0xD8, not reached
    char field_D8[0xF4 - 0xD8];        // 0xD8 (not reached)
};
DECOMP_SIZE_ASSERT(ZipperMain, 0xF4); // was 0xD8 (prototype PDB size)

class FerrisWheelMain : public CarnivalRideMain { // NAME: proto-pdb:default.pdb
public:
    FerrisWheelMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    // !FAKE: opaque tail; size from the retail creationFunc push (0xF4); the PDB says 0xD8, not reached
    char field_D8[0xF4 - 0xD8];        // 0xD8 (not reached)
};
DECOMP_SIZE_ASSERT(FerrisWheelMain, 0xF4); // was 0xD8 (prototype PDB size)

class SlingShotMain : public CarnivalRideMain { // NAME: proto-pdb:default.pdb
public:
    SlingShotMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    // !FAKE: opaque tail; size from the retail creationFunc push (0xF4); the PDB says 0xD8, not reached
    char field_D8[0xF4 - 0xD8];        // 0xD8 (not reached)
};
DECOMP_SIZE_ASSERT(SlingShotMain, 0xF4); // was 0xD8 (prototype PDB size)

class ShrimpBoatMain : public CarnivalRideMain {  // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    ShrimpBoatMain(SwampSceneNode* node);
private:
    // !FAKE: opaque tail; size from the retail creationFunc push (0xF4); the PDB says 0xD8, not reached
private:
    char field_D8[0xF4 - 0xD8];        // 0xD8 (not reached)
};
DECOMP_SIZE_ASSERT(ShrimpBoatMain, 0xF4);

class TrucksMain : public CarnivalRideMain { // NAME: proto-pdb:default.pdb
public:
    TrucksMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    // !FAKE: opaque tail; size from the retail creationFunc push (0xF4); the PDB says 0xD8, not reached
    char field_D8[0xF4 - 0xD8];        // 0xD8 (not reached)
};
DECOMP_SIZE_ASSERT(TrucksMain, 0xF4); // was 0xD8 (prototype PDB size)

class RoundAMain : public CarnivalRideMain { // NAME: proto-pdb:default.pdb
public:
    RoundAMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    // !FAKE: opaque tail; size from the retail creationFunc push (0xF4); the PDB says 0xD8, not reached
    char field_D8[0xF4 - 0xD8];        // 0xD8 (not reached)
};
DECOMP_SIZE_ASSERT(RoundAMain, 0xF4); // was 0xD8 (prototype PDB size)

class LandORidesLightsMain : public CarnivalRideMain { // NAME: proto-pdb:default.pdb
public:
    LandORidesLightsMain(SwampSceneNode* node);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    // !FAKE: opaque tail; size from the retail creationFunc push (0xF4); the PDB says 0xD8, not reached
    char field_D8[0xF4 - 0xD8];        // 0xD8 (not reached)
};
DECOMP_SIZE_ASSERT(LandORidesLightsMain, 0xF4); // was 0xD8 (prototype PDB size)

class CannonAMain : public RidesCannonMain { // NAME: proto-pdb:default.pdb
public:
    CannonAMain(SwampSceneNode* node);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(CannonAMain, 0xC0);

class CannonBMain : public RidesCannonMain { // NAME: proto-pdb:default.pdb
public:
    CannonBMain(SwampSceneNode* node);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(CannonBMain, 0xC0);

class CannonCMain : public RidesCannonMain { // NAME: proto-pdb:default.pdb
public:
    CannonCMain(SwampSceneNode* node);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(CannonCMain, 0xC0);

class CannonDMain : public RidesCannonMain { // NAME: proto-pdb:default.pdb
public:
    CannonDMain(SwampSceneNode* node);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(CannonDMain, 0xC0);

class CannonEMain : public RidesCannonMain { // NAME: proto-pdb:default.pdb
public:
    CannonEMain(SwampSceneNode* node);
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(CannonEMain, 0xC0);


class SwampNodeManager { // NAME: proto-pdb:default.pdb
public:
    static SwampNodeManager& Instance();
    void Add(const SwampString& name, SwampSceneNode* (*func)());
};

class CannonB { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

class CannonC { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

class CannonD { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

class CannonE { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

class LevelScript : public SwampScript { // NAME: proto-pdb:default.pdb

    char field_4C[0x64 - 0x4C];        // 0x4C
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

class LandORidesRegionMain : public LevelScript { // NAME: proto-pdb:default.pdb
public:
    LandORidesRegionMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_64[0x68 - 0x64];        // 0x64
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(LandORidesRegionMain, 0x68);

// FUNCTION: USA 0x0004FB2E
// PROTOTYPE: PREVIEW 0x0043CA67 identical
// NAME: proto-pdb:default.pdb
SwampScript* ChopperMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\carnival\\landorides\\LandORides.h", 32) ChopperMain(node);
}

// FUNCTION: USA 0x0004FE45
// PROTOTYPE: PREVIEW 0x0043CD2C identical
// NAME: proto-pdb:default.pdb
RidesCannonMain::RidesCannonMain(SwampSceneNode* node) : CritterMain(node), _moveScale(0.0f)
{
    _state = STATE_IDLE;
}

// FUNCTION: USA 0x000501E3
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: objdiff 100.0, bytes match; held: pin_rows i10, ctor 0x000500A7 ??0ShrimpBoatMain is site-corr (9.2.2 T7.c3 precheck; C0571)
SwampScript* ShrimpBoatMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORides.cpp", 303) ShrimpBoatMain(node);
}
#endif

// FUNCTION: USA 0x00050237
// NAME: proto-pdb:default.pdb
SwampScript* RoundAMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORides.cpp", 323) RoundAMain(node);
}

// FUNCTION: USA 0x00050986
// NAME: proto-pdb:default.pdb
ChopperMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ChopperMain", creationFunc);
}

// FUNCTION: USA 0x0004FB52
// NAME: proto-pdb:default.pdb
void RidesCannonMain::FrameTick()
{
    // !FAKE: c2 register allocation; pointer local; retail holds Vince in esi across the calls (as Activate); the
    // proto PDB lists no such local
    Vince* p = pManager->GetVince();
    float elapsed = g_swamp->GetInput().GetElapsedTime();
    switch (_state) {
    case STATE_LAND: {
        _moveScale -= elapsed;
        if (_moveScale < 0.0f) {
            _moveScale = 0.0f;
        }
        // !FAKE: inliner; pointer locals, hand forms of the inlined Vector3 products and sum; no before/after recorded (C0191, C0223 D78)
        const Vector3* v1 = &p->GetFacing();
        Vector3 v2(v1->x * elapsed, v1->y * elapsed, v1->z * elapsed);
        // !FAKE: c2 x87 scheduling; float stand-in for the inlined product's by-value scale; retail loads _moveScale
        // once; match_one 90.25 -> 100.0)
        float v6 = _moveScale;
        Vector3 v3(v2.x * v6, v2.y * v6, v2.z * v6);
        const Vector3* v4 = &p->GetWorldPosition();
        p->SetWorldPosition(Vector3(v3.x + v4->x, v3.y + v4->y, v3.z + v4->z));
        break;
    }
    case STATE_LAUNCH: {
        // !FAKE: inliner; pointer locals, hand forms of the inlined Vector3 products and sum; no before/after recorded (C0191, C0223 D78)
        const Vector3* v1 = &p->GetFacing();
        Vector3 v2(v1->x, v1->y + 0.25f, v1->z);
        Vector3 v3(v2.x * elapsed, v2.y * elapsed, v2.z * elapsed);
        Vector3 v5(v3.x * 5.0f, v3.y * 5.0f, v3.z * 5.0f);
        const Vector3* v4 = &p->GetWorldPosition();
        p->SetWorldPosition(Vector3(v5.x + v4->x, v5.y + v4->y, v5.z + v4->z));
        break;
    }
    }
}

// FUNCTION: USA 0x0005075B
// PROTOTYPE: PREVIEW 0x0043D556 identical
// NAME: proto-pdb:default.pdb
void RidesCannonMain::Activate()
{
    if (_state == STATE_IDLE) {
        // !FAKE: c2 register allocation; pointer local; retail holds Vince in ebx across both calls, a second GetVince() reloads pManager (match_one 91.14 -> 100.0); the proto PDB lists no such local
        Vince* p = pManager->GetVince();
        p->SetOption(SwampSceneNode::DontDraw, true, false);
        p->SetScript("");
        SwampString name = "camera_" + _node->GetName() + "Launch";
        AnimCam::SwitchTo(name, 0.0f, false, 0.0f);
        RegisterTimerEvent(TIMER_LAUNCH, 1.0f, false);
        SetState(STATE_COUNTDOWN);
    }
}

// FUNCTION: USA 0x00050926
// PROTOTYPE: PREVIEW 0x0043D721 identical
// NAME: proto-pdb:default.pdb
SwampScript* LandORidesRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\carnival\\landorides\\LandORides.h", 14) LandORidesRegionMain(node);
}

// FUNCTION: USA 0x0005094A
// NAME: proto-pdb:default.pdb
LandORidesRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("LandORidesRegionMain", creationFunc);
}

// FUNCTION: USA 0x000509C2
// PROTOTYPE: PREVIEW 0x0043D7BD identical
// NAME: proto-pdb:default.pdb
void ChopperMain::Activate()
{
    if (SwampScriptManager::Instance().CanCreate("VinceRidesChopperCutscene"))
        SwampScriptManager::Instance().Create("VinceRidesChopperCutscene", 0);
    else
        Message(this, 20, 0);
}

// FUNCTION: USA 0x00050A37
// NAME: proto-pdb:default.pdb
SwingCatsMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("SwingCatsMain", creationFunc);
}

// FUNCTION: USA 0x00050A73
// NAME: proto-pdb:default.pdb
ZipperMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ZipperMain", creationFunc);
}

// FUNCTION: USA 0x00050AAF
// NAME: proto-pdb:default.pdb
FerrisWheelMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("FerrisWheelMain", creationFunc);
}

// FUNCTION: USA 0x00050AEB
// NAME: proto-pdb:default.pdb
SlingShotMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("SlingShotMain", creationFunc);
}

// FUNCTION: USA 0x00050B27
// NAME: proto-pdb:default.pdb
ShrimpBoatMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ShrimpBoatMain", creationFunc);
}

// FUNCTION: USA 0x00050B63
// NAME: proto-pdb:default.pdb
TrucksMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("TrucksMain", creationFunc);
}

// FUNCTION: USA 0x00050B9F
// NAME: proto-pdb:default.pdb
RoundAMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("RoundAMain", creationFunc);
}

// FUNCTION: USA 0x00050BDB
// NAME: proto-pdb:default.pdb
LandORidesLightsMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("LandORidesLightsMain", creationFunc);
}

// FUNCTION: USA 0x00050C17
// NAME: proto-pdb:default.pdb
RidesCannonMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("RidesCannonMain", creationFunc);
}

// FUNCTION: USA 0x00050C53
// NAME: proto-pdb:default.pdb
CannonAMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("CannonAMain", creationFunc);
}

// FUNCTION: USA 0x00050C8F
// NAME: proto-pdb:default.pdb
CannonBMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("CannonBMain", creationFunc);
}

// FUNCTION: USA 0x00050CCB
// NAME: proto-pdb:default.pdb
CannonCMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("CannonCMain", creationFunc);
}

// FUNCTION: USA 0x00050D07
// NAME: proto-pdb:default.pdb
CannonDMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("CannonDMain", creationFunc);
}

// FUNCTION: USA 0x00050D43
// NAME: proto-pdb:default.pdb
CannonEMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("CannonEMain", creationFunc);
}

// FUNCTION: USA 0x00050DBB
// NAME: proto-pdb:default.pdb
CannonB::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("CannonB", creationFunc);
}

// FUNCTION: USA 0x00050DF7
// NAME: proto-pdb:default.pdb
CannonC::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("CannonC", creationFunc);
}

// FUNCTION: USA 0x00050E33
// NAME: proto-pdb:default.pdb
CannonD::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("CannonD", creationFunc);
}

// FUNCTION: USA 0x00050E6F
// NAME: proto-pdb:default.pdb
CannonE::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("CannonE", creationFunc);
}

// FUNCTION: USA 0x00051153
// PROTOTYPE: PREVIEW 0x0043DF49 identical
// NAME: proto-pdb:default.pdb
void ChopperMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case 20: {
        Critter* door = pManager->Find("doorservice");
        door->GetScript()->Message(this, 22, 0);
        Critter* actpad = pManager->Find("activator_chopper");
        if (actpad)
            actpad->GetScript()->Message(this, 21, 0);
        pManager->GetVince()->SetTargetLocation("loadFromLandORides", false);
        LevelLoader::Instance().RequestArea("d:\\levels\\carnival", "bumpercarbumpoff", true, g_swamp->GetInput().GetGameTime(), true);
        InvalidateScript();
        break;
    }
    }
}

// FUNCTION: USA 0x0005127F
// NAME: proto-pdb:default.pdb
void CarnivalRideMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case 6: { // proto-pdb:default.pdb SwampScript::SOUND_STREAMER_FINISHED
        bool homSolved = false;
        bool shSolved = false;
        LevelLoader::Instance().GetCurLevel()->GetScript()->Message(this, 0x19, &homSolved);
        LevelLoader::Instance().GetCurLevel()->GetScript()->Message(this, 0x17, &shSolved);
        // !FAKE: provenance; neutral name; the sum lives in esi across both tests (no PDB local: enregistered)
        int v0 = homSolved + shSolved;
        // !FAKE: provenance; neutral name; the critter lives in edi across both blocks (no PDB local: enregistered)
        Critter* v1 = GetCritter();
        if (v0 < 1) {
            unsigned int colordata[1] = { 0xFF000000 };
            ResourceHandle<TextureResource> tex = g_swamp->GetTextureManager().CreateTexture(colordata, 1, 1, D3DFMT_X8R8G8B8, false);
            v1->OverrideTexture(g_swamp->GetTextureManager().Load("Ride_FerrisWheel001"), tex);
            v1->OverrideTexture(g_swamp->GetTextureManager().Load("wharfLight_jb"), tex);
            v1->OverrideTexture(g_swamp->GetTextureManager().Load("lights"), tex);
        }
        if (v0 < 2) {
            ResourceHandle<AnimationControl> tmp = v1->GetCurrentAnimation();
            if (tmp.IsValid()) {
                tmp().SetAnimationTime(0.0f);
                tmp().SetAnimationSpeed(0.0f);
            }
        } else if (!_loopSoundName.empty()) {
            SoundNode* p = SoundManager::CreateSound(_loopSoundName, 9, v1, true);
            p->SetMaxDistance(30.0f);
            p->SetMinDistance(15.0f);
            p->Play();
        }
        break;
    }
    default:
        CritterMain::Message(source, message, data);
        break;
    }
}

// FUNCTION: USA 0x0004FF0B
// NAME: proto-pdb:default.pdb
SwampScript* RidesCannonMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORides.cpp", 348) RidesCannonMain(node);
}

// FUNCTION: USA 0x0004FF35
// NAME: proto-pdb:default.pdb
SwampScript* CannonAMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORides.cpp", 487) CannonAMain(node);
}

// FUNCTION: USA 0x0004FF5F
// NAME: proto-pdb:default.pdb
SwampScript* CannonBMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORides.cpp", 497) CannonBMain(node);
}

// FUNCTION: USA 0x0004FF89
// NAME: proto-pdb:default.pdb
SwampScript* CannonCMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORides.cpp", 506) CannonCMain(node);
}

// FUNCTION: USA 0x0004FFB3
// NAME: proto-pdb:default.pdb
SwampScript* CannonDMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORides.cpp", 515) CannonDMain(node);
}

// FUNCTION: USA 0x0004FFDD
// NAME: proto-pdb:default.pdb
SwampScript* CannonEMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORides.cpp", 524) CannonEMain(node);
}

// FUNCTION: USA 0x0004FEE1
// NAME: proto-pdb:default.pdb
SwampScript* LandORidesLightsMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORides.cpp", 334) LandORidesLightsMain(node);
}

// FUNCTION: USA 0x0005013B
// NAME: proto-pdb:default.pdb
SwampScript* SwingCatsMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORides.cpp", 263) SwingCatsMain(node);
}

// FUNCTION: USA 0x00050165
// NAME: proto-pdb:default.pdb
SwampScript* ZipperMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORides.cpp", 273) ZipperMain(node);
}

// FUNCTION: USA 0x0005018F
// NAME: proto-pdb:default.pdb
SwampScript* FerrisWheelMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORides.cpp", 283) FerrisWheelMain(node);
}

// FUNCTION: USA 0x000501B9
// NAME: proto-pdb:default.pdb
SwampScript* SlingShotMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORides.cpp", 293) SlingShotMain(node);
}

// FUNCTION: USA 0x0005020D
// NAME: proto-pdb:default.pdb
SwampScript* TrucksMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("LandORides\\LandORides.cpp", 313) TrucksMain(node);
}

