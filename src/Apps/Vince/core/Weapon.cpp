#include "../../../include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class T, class A = allocator<T> > class vector {
public:
    // !FAKE: inliner; hand form of the VC7.1 body; vector() { _Buy(0); } folds to these three stores (C0191)
    vector() { _Myfirst = 0; _Mylast = 0; _Myend = 0; }
    ~vector() { _Tidy(); }

protected:
    void _Tidy();

private:
    char _Alval;                       // 0x00
    T* _Myfirst;                       // 0x04
    T* _Mylast;                        // 0x08
    T* _Myend;                         // 0x0C
};
}

struct Vector3 { // NAME: proto-pdb:default.pdb
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct AABox;      // NAME: proto-pdb:default.pdb
struct Quaternion; // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                 // vtable+0x00
    virtual const AABox& GetBounds() const;                    // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                  // vtable+0x08
    virtual Quaternion GetWorldRotation() const;               // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);             // vtable+0x10

    void RemoveNodeFromScene();
};

class FireFlyNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void SetDeleteWhenDone(bool d) { _deleteWhenDone = d; }

    char field_4[0xCE - 0x4];          // 0x04
    bool _deleteWhenDone;              // 0xCE
    char field_CF[0xE8 - 0xCF];        // 0xCF
};
DECOMP_SIZE_ASSERT(FireFlyNode, 0xE8);

class SwampScene { // NAME: proto-pdb:default.pdb
public:
    void AddNode(SwampSceneNode* node, unsigned int);
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    char field_0[0xC];                 // 0x00
    SwampScene* _scene;                // 0x0C
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void SetEdgeGlow(bool b) { _edgeGlow = b; }

    char field_4[0xC5 - 0x4];          // 0x04
    bool _edgeGlow;                    // 0xC5
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
};

class AnimationResource; // NAME: proto-pdb:default.pdb

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle() : _Resource(0) {}
    ~ResourceHandle();

    T* _Resource;                      // 0x00
};

class SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampScript();

    char field_4[0x20 - 0x4];          // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x4C - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    Critter* GetCritter() { return (Critter*)_node; }

    char field_4C[0xBC - 0x4C];        // 0x4C
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class CarriedObjectMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    CarriedObjectMain(SwampSceneNode* node);

    char field_BC[0xF8 - 0xBC];        // 0xBC
};
DECOMP_SIZE_ASSERT(CarriedObjectMain, 0xF8);

class WeaponMain : public CarriedObjectMain { // NAME: proto-pdb:default.pdb
public:
    WeaponMain(SwampSceneNode* node);
protected:
    void DropParticles(FireFlyNode*& node);

    ResourceHandle<AnimationResource> _animAttack; // 0xF8
    SwampString _CarriedObjectClass;   // 0xFC
    SwampString _effectName;           // 0x118
    float _delayTime;                  // 0x134
    float _maxRadius;                  // 0x138
    float _expandRate;                 // 0x13C
    bool _consumable;                  // 0x140
    std::vector<Critter*> _affectedCritters; // 0x144
    Critter* _owner;                   // 0x154
    float _radius;                     // 0x158
    FireFlyNode* _effect;              // 0x15C
    SwampString _weaponClass;          // 0x160
    float _damageMultiplier;           // 0x17C
};
DECOMP_SIZE_ASSERT(WeaponMain, 0x180);

// FUNCTION: USA 0x001213A9
// PROTOTYPE: PREVIEW 0x0050A06D identical
// NAME: proto-pdb:default.pdb
void WeaponMain::DropParticles(FireFlyNode*& node)
{
    if (node) {
        Vector3 worldPos = node->GetWorldPosition();
        node->RemoveNodeFromScene();
        g_swamp->_scene->AddNode(node, 0);
        node->SetWorldPosition(worldPos);
        node->SetDeleteWhenDone(true);
        node = 0;
    }
}

// FUNCTION: USA 0x0012150E
// PROTOTYPE: PREVIEW 0x0050A1D1 identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100, bytes match; vtable screen: slots +10 (FrameTick 0x00121595), +34 (Message 0x001213F6) unnamed, need pins
WeaponMain::WeaponMain(SwampSceneNode* node)
    : CarriedObjectMain(node), _maxRadius(0.0f), _expandRate(0.0f), _consumable(false), _radius(0.0f), _effect(0),
      _damageMultiplier(1.0f)
{
    GetCritter()->SetEdgeGlow(false);
}
#endif
