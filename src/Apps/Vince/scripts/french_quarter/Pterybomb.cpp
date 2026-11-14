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
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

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
};

class GatorNode : public CollidableCylinder {
public:
    virtual void SetModel(const ResourceHandle<ModelResource>&);   // vtable+0x30
};

class Critter : public GatorNode {
public:
    CritterCollision MoveMyFatAss(float, unsigned int);
    void SetVelocity(const Vector3& v) { _Velocity = v; }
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

    char field_4[0x20 - 0x4];          // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x4C - 0x24];        // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class PterybombMain : public SwampScript {
public:
    virtual void FrameTick();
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

// FUNCTION: USA 0x0008B3CC
void PterybombMain::FrameTick()
{
    CritterCollision cr = GetBomb()->MoveMyFatAss(GetBomb()->GetGravity() * 0.25f, 3);
    if (cr.HitWorld()) {
        GetBomb()->SetVelocity(Vector3(0.0f, 0.0f, 0.0f));
        BOOM();
    }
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
