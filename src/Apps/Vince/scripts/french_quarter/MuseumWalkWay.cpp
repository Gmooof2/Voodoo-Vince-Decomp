// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00 (not reached)
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }

    T* _Resource;                      // 0x00
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString&);
};
class ModelManager : public ResourceManager<ModelResource> { // NAME: proto-pdb:default.pdb
};

struct AABox;
struct Matrix;

struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Normalize();

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Quaternion { // NAME: proto-pdb:default.pdb
    void Set(const Vector3&, float);
    Quaternion& operator*=(const Quaternion&);

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

namespace BeepLib { // NAME: proto-pdb:default.pdb
double RandomFloat(float, float);
double RandomFloat(double);
}

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    float GetElapsedTime() const { return _elapsed; }

    float _elapsed;                    // 0x00
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    SwampInput& GetInput() const { return *_input; }
    ModelManager& GetModelManager() const { return *_modelManager; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    char field_8[0x28 - 0x8];          // 0x08 (not reached)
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
    const Vector3& SetLocation(const Vector3&);
    const Quaternion& SetRotation(const Quaternion&);
    const Quaternion& GetRotation() const { return _Rotation; }

    char field_4[0x40 - 0x4];          // 0x04
    Quaternion _Rotation;              // 0x40
    char field_50[0xA4 - 0x50];        // 0x50
};

class CollidableNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float) const; // vtable+0x24
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode*, const Vector3&) const; // vtable+0x28
    virtual bool DoesJorgeRepelMe(const SwampSceneNode*, bool) const; // vtable+0x2C
};

class CollidableCylinder : public CollidableNode { // NAME: proto-pdb:default.pdb
};

class GatorNode : public CollidableCylinder { // NAME: proto-pdb:default.pdb
public:
    virtual void SetModel(const ResourceHandle<ModelResource>&);   // vtable+0x30
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    virtual void Load(const BeepTDF&);                             // vtable+0x34
    virtual SwampString Save();                                    // vtable+0x38
    virtual void Stun(float);                                      // vtable+0x3C
    virtual float GetGravity();                                    // vtable+0x40

    char field_A4[0x20C - 0xA4];       // 0xA4
    Vector3 _Velocity;                 // 0x20C
    char field_218[0x264 - 0x218];     // 0x218
    float _wallThreshold;              // 0x264 proto 0x254 (retail layout +0x10, Bead.cpp:205)
};

class SwampScript {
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

protected:
    SwampScript(SwampSceneNode* node);
    void RegisterSaveLoadVar(const SwampString&, bool*, bool);
    void RegisterSaveLoadVar(const SwampString&, SwampString*, const char*);
public:
    void RegisterFrameTick();
    void RegisterTimerEvent(unsigned int id, float deltaTime, bool looped);

    char field_4[0x20 - 0x4];          // 0x04 (not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x4C - 0x24];        // 0x24 (not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb

class WalkWayIntactMain : public SwampScript {
public:
    WalkWayIntactMain(SwampSceneNode* node);
    virtual bool TestActivate() const;
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void Load(const BeepTDF& tdf);
    Critter* GetWalkWay() { return (Critter*)_node; }

    bool _eaten;                       // 0x4C
    SwampString _pieceName;            // 0x50
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(WalkWayIntactMain, 0x6C);

// FUNCTION: USA 0x0008A972
bool WalkWayIntactMain::TestActivate() const
{
    return !_eaten;
}

// 7.1 T10.c2: re-test after the pin pass unchanged (91.30, first diff +0x12: ours calls ??0basic_string, retail
// inlines _Myres = 15; _Eos(0)); SwampString.h declares no _Eos, so no in-unit hand form exists: the header wall stands
// FUNCTION: USA 0x0008AFFB
#ifdef NON_MATCHING
// best: match_one objdiff 91.30, bytes mismatch +0x12 (6.5 T11.c5; 7.1 T10.c2 re-test same); wall: shared header, SwampString.h declares basic_string() out of line, retail inlines it (_Myres = 15; _Eos(0)); with an inline ctor in the header the row is byte-equal (probe) and no other function of the 57 including units changes, but FanHurricane.obj and this unit then emit the ??0 COMDAT (retail 0x00017A85, delink residue): a header/relink decision, not this wave's
// NAME: proto-pdb:default.pdb
void WalkWayIntactMain::Load(const BeepTDF& tdf)
{
    SwampScript::Load(tdf);
    SwampString modelName;
    if (_eaten)
        modelName = format("walkwayDestroyed_%s_base", _pieceName.c_str());
    else
        modelName = format("walkwayIntact_%s_base", _pieceName.c_str());
    GetWalkWay()->SetModel(g_swamp->GetModelManager().Load(modelName));
}
#endif

class WalkwayDebrisMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    WalkwayDebrisMain(SwampSceneNode* node);
    virtual void FrameTick();
    virtual void TimerEvent(unsigned int);
    Critter* GetDebris() { return (Critter*)_node; }
private:
    void NewRotation();

    Vector3 _axis;                     // 0x4C
    float _rotspeed;                   // 0x58
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(WalkwayDebrisMain, 0x5C);

// FUNCTION: USA 0x0008A97B
// NAME: proto-pdb:default.pdb
void WalkwayDebrisMain::FrameTick()
{
    float elapsed = g_swamp->GetInput().GetElapsedTime();
    Quaternion drot;
    drot.Set(_axis, elapsed * _rotspeed);
    // Stands in for: GetDebris()->SetRotation(drot * GetDebris()->GetRotation());
    {
        // !FAKE: inliner; dummy local; no PDB-recorded Quaternion operator*, the inline-operator forms stay out of line (82.06 -> 99.26 -> 100.0 with the blocks)
        Quaternion v0(drot);
        v0 *= GetDebris()->GetRotation();
        GetDebris()->SetRotation(Quaternion(v0));
    }
    Vector3 newvel = GetDebris()->_Velocity;
    newvel.y -= GetDebris()->GetGravity() * elapsed;
    // Stands in for: GetDebris()->SetLocation(newvel * elapsed + GetDebris()->GetWorldPosition());
    {
        // !FAKE: inliner; dummy local; no PDB-recorded Vector3 operator+ or operator*; the operator form adds z first (99.26 -> 100.0 with the blocks)
        Vector3 v1(newvel.x * elapsed, newvel.y * elapsed, newvel.z * elapsed);
        // !FAKE: c2 register allocation; pointer local; retail reads the returned position through eax (no before/after recorded)
        const Vector3* p = &GetDebris()->GetWorldPosition();
        // !FAKE: c2 x87 order; dummy local; member stores keep retail's x-first sum (no before/after recorded)
        Vector3 v2;
        v2.x = v1.x + p->x;
        v2.y = v1.y + p->y;
        v2.z = v1.z + p->z;
        GetDebris()->SetLocation(v2);
    }
    GetDebris()->_Velocity = newvel;
}

// FUNCTION: USA 0x0008AA56
// NAME: proto-pdb:default.pdb
void WalkwayDebrisMain::NewRotation()
{
    _axis = Vector3(BeepLib::RandomFloat(-1.0f, 1.0f), BeepLib::RandomFloat(-1.0f, 1.0f), BeepLib::RandomFloat(-1.0f, 1.0f));
    _axis.Normalize();
    _rotspeed = BeepLib::RandomFloat(6.283185307179586);
}

// FUNCTION: USA 0x0008AAE0
// NAME: proto-pdb:default.pdb
WalkwayDebrisMain::WalkwayDebrisMain(SwampSceneNode* node) : SwampScript(node)
{
    RegisterFrameTick();
    RegisterTimerEvent(0, 5.0f, false);
    GetDebris()->_wallThreshold = 0.174532935f;
    NewRotation();
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x0008AB28
// PROTOTYPE: PREVIEW 0x004765C0 identical
SwampScript* WalkwayDebrisMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("museum\\MuseumWalkWay.cpp", 15) WalkwayDebrisMain(node);
}

// 7.2 T7.c4: the ctor emits ??_7WalkWayIntactMain (0x001E1EA8): slot +0x00 ??_G at 0x00136462 has no pin, slot +0x34
// is WalkWayIntactMain::Message (PDB proc) at 0x0008ABD2, pinned only as boundary_0008ABD2; relink also needs
// SwampScript::CollidedWith/HitBy declared with SwampScript::CollisionType (unresolved ?HitBy@SwampScript@@UAEXH...).
// Need: pins ?Message@WalkWayIntactMain@@UAEXPAVSwampScript@@HPAX@Z 0x0008ABD2, ??_GWalkWayIntactMain@@UAEPAXI@Z
// 0x00136462, then declare Message and re-run precheck.
// 7.3 T19.c3: 100 + bytes; HitBy/Message declared; relink: ?Message@WalkWayIntactMain not by name (0x0008ABD2 pin)
// FUNCTION: USA 0x0008AB4C
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (masked 0); wall: precheck gate_check rc 2 (vtable pins, see above)
WalkWayIntactMain::WalkWayIntactMain(SwampSceneNode* node) : SwampScript(node), _eaten(false), _pieceName("")
{
    RegisterSaveLoadVar("eaten", &_eaten, false);
    RegisterSaveLoadVar("pieceName", &_pieceName, "");
}
#endif

// FUNCTION: USA 0x0008B0AE
// PROTOTYPE: PREVIEW 0x00476B70 identical
SwampScript* WalkWayIntactMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\museum\\MuseumWalkWay.h", 11) WalkWayIntactMain(node);
}

// FUNCTION: USA 0x0008B0D2
WalkWayIntactMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WalkWayIntactMain", creationFunc);
}

// FUNCTION: USA 0x0008B10E
WalkwayDebrisMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("WalkwayDebrisMain", creationFunc);
}
