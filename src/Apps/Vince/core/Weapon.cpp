#include "../../../include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class T, class A = allocator<T> > class vector {
public:
    // !FAKE: inliner; hand form of the VC7.1 body; vector() { _Buy(0); } folds to these three stores (C0191)
    vector() { _Myfirst = 0; _Mylast = 0; _Myend = 0; }
    ~vector() { _Tidy(); }
    void clear() { _Tidy(); }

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
class BeepTDF;     // NAME: proto-pdb:default.pdb
class SwampScript; // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                 // vtable+0x00
    virtual const AABox& GetBounds() const;                    // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                  // vtable+0x08
    virtual Quaternion GetWorldRotation() const;               // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);             // vtable+0x10

    void RemoveNodeFromScene();
    void AddChild(SwampSceneNode* node);
    SwampScript* GetScript() const;
};

class FireFlyNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void Play();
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

class SwampParticleManager { // NAME: proto-pdb:default.pdb
public:
    FireFlyNode* Add(const SwampString& s, const SwampString& type, unsigned int zone, bool autostart);
};

extern SwampParticleManager* g_particleManager; // NAME: proto-pdb:default.pdb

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

    char field_4[0x20 - 0x4];          // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x4C - 0x24];        // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    Critter* GetCritter() { return (Critter*)_node; }
    virtual ~CritterMain();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
protected:
    virtual void SetState(int);                                    // vtable+0x6C

public:
    int _state;                        // 0x4C
    char field_50[0xBC - 0x50];        // 0x50
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class CarriedObjectMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE = 0x0,
        STATE_CARRIED = 0x1,
        STATE_USE = 0x2,
        STATE_OBJECTSPECIFIC = 0x3
    };

    // Retail values (C0147): retail inserted a message at 0x16 (unnamed, no PDB name), USE/CANCELUSE moved up one.
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_PICKUP = 0x14,
        MESSAGE_DROP = 0x15,
        MESSAGE_USE = 0x17,            // proto 0x16
        MESSAGE_CANCELUSE = 0x18       // proto 0x17
    };

    CarriedObjectMain(SwampSceneNode* node);
    virtual ~CarriedObjectMain();
    virtual void FrameTick();
    virtual void Message(SwampScript*, int, void*);
    virtual void AnimationFinished();

    char field_BC[0xF8 - 0xBC];        // 0xBC
};
DECOMP_SIZE_ASSERT(CarriedObjectMain, 0xF8);

class WeaponMain : public CarriedObjectMain { // NAME: proto-pdb:default.pdb
public:
    WeaponMain(SwampSceneNode* node);
    virtual void FrameTick();
    virtual void Message(SwampScript* source, int message, void* data);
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
// best: match_one objdiff 100, bytes match (T19.c3: slots +10, +34 named now, Message drafted); precheck relink REFUSED
// `our ranges overlap at 0x00064085` (??1WeaponMain: retail body in another unit, ours emitted here via ??_GWeaponMain,
// C0012); need: ??_GWeaponMain/??1WeaponMain fold pin decision (slot-0 fold 0x00066B4C with BlenderWeaponMain)
WeaponMain::WeaponMain(SwampSceneNode* node)
    : CarriedObjectMain(node), _maxRadius(0.0f), _expandRate(0.0f), _consumable(false), _radius(0.0f), _effect(0),
      _damageMultiplier(1.0f)
{
    GetCritter()->SetEdgeGlow(false);
}
#endif

// FUNCTION: USA 0x001213F6
// NAME: proto-pdb:default.pdb
void WeaponMain::Message(SwampScript* source, int message, void* data)
{
    CarriedObjectMain::Message(source, message, data);
    switch (message) {
    case MESSAGE_CANCELUSE:
        if (_state == STATE_USE) {
            DropParticles(_effect);
            _affectedCritters.clear();
            if (_consumable)
                _owner->GetScript()->Message(this, 0x17, (void*)1);
        }
        break;
    case MESSAGE_USE:
        RegisterFrameTick();
        if (!_effectName.empty()) {
            _effect = g_particleManager->Add("", _effectName, 0, false);
            _effect->RemoveNodeFromScene();
            _effect->Play();
            _node->AddChild(_effect);
        }
        _radius = 0.0f;
        SetState(STATE_USE);
        break;
    case MESSAGE_DROP:
        DropParticles(_effect);
        _affectedCritters.clear();
        break;
    }
}
