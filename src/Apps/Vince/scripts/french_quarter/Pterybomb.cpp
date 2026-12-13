// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class BeepTDF;
class Matrix;
class AABox;
struct Quaternion;
class ModelResource;
template <class T> class ResourceHandle;

struct Vector3 {
    Vector3() {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    float LengthSquared() const { return x * x + y * y + z * z; }

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Quaternion {
    Quaternion() {}
    Quaternion(const Vector3& axis, float angle) { Set(axis, angle); }
    void Set(const Vector3& axis, float angle);
    void Apply(const Vector3&, Vector3&) const;
    Vector3 Apply(const Vector3& v0) const { Vector3 r; Apply(v0, r); return r; }

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

namespace BeepLib {
double RandomFloat(double range);
}

namespace Particle {
void LandDust(const Vector3& loc);
}

float FastReciprocalSquareRoot(float);

class SwampScript;

class DumbBase {
public:
    void SubRef() { --_RefCount; }

    int _RefCount;                     // 0x00
};

class BSPQueryResultObject : public DumbBase {
public:
    unsigned int _tag;                 // 0x04
};

class CollisionResultObject : public BSPQueryResultObject {
public:
    bool HitSomething() const { return _tag != 0; }
};

template <class T> class Ptr {
public:
    ~Ptr()
    {
        if (_Object)
            _Object->SubRef();
    }
    const T* operator->() const { return _Object; }

    T* _Object;                        // 0x00
};

class CritterCollision {
public:
    bool HitWorld() const { return _wall->HitSomething() || _floor->HitSomething(); }

    Ptr<CollisionResultObject> _wall;  // 0x00
    Ptr<CollisionResultObject> _floor; // 0x04
};
DECOMP_SIZE_ASSERT(CritterCollision, 0x8);

class SwampSceneNode {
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
    SwampScript* GetScript() const;

    char field_4[0xA4 - 0x4];          // 0x04
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class CollidableNode : public SwampSceneNode {
public:
    virtual Ptr<CollisionResultObject> CheckLine(const Vector3&, const Vector3&, float) const; // vtable+0x24
    virtual bool CanJorgeCollideWithMe(const SwampSceneNode*, const Vector3&) const; // vtable+0x28
    virtual bool DoesJorgeRepelMe(const SwampSceneNode*, bool) const; // vtable+0x2C
};

class CollidableCylinder : public CollidableNode {
public:
    float GetRadius() const { return _radius; }

    char field_A4[0xAC - 0xA4];        // 0xA4 (not reached)
    float _height;                     // 0xAC
    float _radius;                     // 0xB0
};

class GatorNode : public CollidableCylinder {
public:
    void SetShadow(bool b, float radius);
    virtual void SetModel(const ResourceHandle<ModelResource>&);   // vtable+0x30
};

class Critter : public GatorNode {
public:
    CritterCollision MoveMyFatAss(float, unsigned int);
    void SetVelocity(const Vector3& v) { _Velocity = v; }
    void PlaySound(const SwampString& name, unsigned int flags, bool bAttach, float minDist3D, float maxDist3D);
    virtual void Load(const BeepTDF&);                             // vtable+0x34
    virtual SwampString Save();                                    // vtable+0x38
    virtual void Stun(float);                                      // vtable+0x3C
    virtual float GetGravity();                                    // vtable+0x40

    char field_B4[0x20C - 0xB4];       // 0xB4
    Vector3 _Velocity;                 // 0x20C
    char field_218[0x264 - 0x218];     // 0x218
    float _wallThreshold;              // 0x264 (proto 0x254)
};

class Vince : public Critter {
};

class CritterManager {
public:
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00 (not reached)
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager;

class DamageSourceInfo {
public:
    DamageSourceInfo();
    ~DamageSourceInfo();

    SwampString sourceType;            // 0x00
    SwampString attackType;            // 0x1C
    float _multiplier;                 // 0x38
    bool _canBlock;                    // 0x3C
};
DECOMP_SIZE_ASSERT(DamageSourceInfo, 0x40);

enum {
    MESSAGE_DAMAGE = 0x0
};

class CollisionResultObject;

class SwampScript {
public:
    enum CollisionType { // NAME: proto-pdb:default.pdb
        HorizontalCollision = 0,
        VerticalCollision = 1
    };
protected:
    SwampScript(SwampSceneNode* node);
public:
    void RegisterFrameTick();
    void RegisterTimerEvent(unsigned int id, float deltaTime, bool looped);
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

    char field_4[0x20 - 0x4];          // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x4C - 0x24];        // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class PterybombMain : public SwampScript {
public:
    PterybombMain(SwampSceneNode* node);
    virtual void FrameTick();
    virtual void TimerEvent(unsigned int id);
    Critter* GetBomb() { return (Critter*)_node; }
private:
    void BOOM();
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(PterybombMain, 0x4C);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

// FUNCTION: USA 0x0008B3A8
// PROTOTYPE: PREVIEW 0x00476E6A identical
SwampScript* PterybombMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("museum\\Pterybomb.cpp", 14) PterybombMain(node);
}

// FUNCTION: USA 0x0008B14A
// NAME: proto-pdb:default.pdb
PterybombMain::PterybombMain(SwampSceneNode* node) : SwampScript(node)
{
    RegisterFrameTick();
    RegisterTimerEvent(0, 5.0f, false);
    GetBomb()->SetShadow(true, 0.0f);
    GetBomb()->PlaySound("DactylBombDrop", 8, true, 0.0f, 0.0f);
    GetBomb()->PlaySound("DactylBombRelease", 8, true, 0.0f, 0.0f);
    GetBomb()->_wallThreshold = 0.174532935f;
}

// FUNCTION: USA 0x0008B3CC
void PterybombMain::FrameTick()
{
    CritterCollision cr = GetBomb()->MoveMyFatAss(GetBomb()->GetGravity() * 0.25f, 3);
    if (cr.HitWorld()) {
        GetBomb()->SetVelocity(Vector3(0.0f, 0.0f, 0.0f));
        BOOM();
    }
}

// FUNCTION: USA 0x0008B20D
void PterybombMain::BOOM()
{
    GetBomb()->PlaySound("DactylEggImpact", 8, false, 0.0f, 0.0f);
    Vector3 loc = _node->GetWorldPosition();
    for (int i = 0; i < 20; i++) {
        // !FAKE: c2 scheduling; neutral stand-in local; retail calls RandomFloat before the axis temp
        // Stands in for: Quaternion qrot(Vector3(0.0f, 1.0f, 0.0f), (float)BeepLib::RandomFloat(6.283185307179586));
        float v3 = (float)BeepLib::RandomFloat(6.283185307179586);
        Quaternion qrot(Vector3(0.0f, 1.0f, 0.0f), v3);
        // !FAKE: inliner; hand form of the inline by-value Quaternion::Apply overload; retail applies into a temp and copies it (movsd)
        // Stands in for: Vector3 offset = qrot.Apply(Vector3(0.0f, 0.0f, GetBomb()->GetRadius()));
        Vector3 v4;
        qrot.Apply(Vector3(0.0f, 0.0f, GetBomb()->GetRadius()), v4);
        Vector3 offset = v4;
        // !FAKE: inliner; hand form of the inlined Vector3 free operator+; no PDB record of the operator (D78)
        // Stands in for: Particle::LandDust(loc + offset);
        Particle::LandDust(Vector3(loc.x + offset.x, loc.y + offset.y, loc.z + offset.z));
    }
    Vince* v0 = pManager->GetVince(); // !FAKE: c2 register allocation; neutral stand-in local; retail keeps the vince in esi
    if (v0) {
        // !FAKE: inliner; hand form of the inlined Vector3 free operator- and ApproxLength (no PDB record); stand-ins v1, v2
        const Vector3* v1 = &v0->GetWorldPosition();
        // !FAKE: inliner; neutral stand-in local v2; holds the inlined ApproxLength's squared length
        float v2 = Vector3(v1->x - loc.x, v1->y - loc.y, v1->z - loc.z).LengthSquared();
        if (FastReciprocalSquareRoot(v2) * v2 < 0.35f) {
            DamageSourceInfo dsi;
            dsi.sourceType = "TurboDactyl";
            dsi.attackType = "egg";
            v0->GetScript()->Message(this, MESSAGE_DAMAGE, &dsi);
        }
    }
    InvalidateScript();
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x0008B449
PterybombMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PterybombMain", creationFunc);
}
