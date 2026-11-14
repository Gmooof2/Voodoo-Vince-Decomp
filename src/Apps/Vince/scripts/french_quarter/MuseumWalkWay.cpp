// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class BeepTDF;
class CollisionResultObject;
class ModelResource;
template <class T> class Ptr;
template <class T> class ResourceHandle;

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

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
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
};

class SwampScript {
public:
    virtual ~SwampScript();                                        // vtable+0x00
    virtual bool TestActivate() const;                             // vtable+0x04
    virtual void Activate();                                       // vtable+0x08
    virtual void Deactivate();                                     // vtable+0x0C
    virtual void FrameTick();                                      // vtable+0x10

    char field_4[0x20 - 0x4];          // 0x04 (not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x4C - 0x24];        // 0x24 (not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class WalkWayIntactMain : public SwampScript {
public:
    virtual bool TestActivate() const;

    bool _eaten;                       // 0x4C
    char field_50[0x6C - 0x50];        // 0x50 (_pieceName; not reached)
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

class WalkwayDebrisMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual void FrameTick();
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

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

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
