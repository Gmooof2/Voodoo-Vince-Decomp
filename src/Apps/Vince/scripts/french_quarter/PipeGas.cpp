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
    char _pad00[0x1C];
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
class SoundNode;             // NAME: proto-pdb:default.pdb
class FireFlyNode;           // NAME: proto-pdb:default.pdb

struct Vector2 { // NAME: proto-pdb:default.pdb
    Vector2(float u_, float v_) : u(u_), v(v_) {}
    float u;                           // 0x00
    float v;                           // 0x04
};

struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum NodeOptions { // NAME: proto-pdb:default.pdb
        UpdateOnlyOnRender = 0x400
    };
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const struct AABox& GetBounds() const;                 // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual struct Quaternion GetWorldRotation() const;            // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    virtual void Invalidate();                                     // vtable+0x14
    const Vector3& SetLocation(const Vector3&);
    void AddChild(SwampSceneNode*);
    void SetOption(unsigned int, bool, bool);

    char field_4[0xA0];                // 0x04
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);

class SoundNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};

class FireFlyNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void SetUseParentBone(int index) { _useParentBoneIndex = index; }

    char field_A4[0xD4 - 0xA4];        // 0xA4 (not reached)
    int _useParentBoneIndex;           // 0xD4
};

class SwampParticleManager { // NAME: proto-pdb:default.pdb
public:
    FireFlyNode* Create(const SwampString&, const SwampString&, bool);
};
extern SwampParticleManager* g_particleManager; // NAME: proto-pdb:default.pdb

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static SoundNode* CreateSound(const SwampString&, unsigned int, SwampSceneNode*, bool);
};

class HeatShimmer : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    HeatShimmer(const Vector3& radius);
    void SetNoiseTextureScaling(unsigned int i, const Vector2& v) { _noiseTextureScaling[i] = v; }
    void SetNoiseTextureOffsetRate(unsigned int i, const Vector2& v) { _noiseTextureOffsetRate[i] = v; }

    Vector3 _ellipsoidRadius;          // 0xA4
    Vector2 _noiseTextureScaling[2];   // 0xB0
    Vector2 _noiseTextureOffsetRate[2]; // 0xC0
    Vector2 _noisePerturbRange[2];     // 0xD0
};
DECOMP_SIZE_ASSERT(HeatShimmer, 0xE0);

void* operator new(unsigned int size, const char* file, int line);

class ModelResource { // NAME: proto-pdb:default.pdb
public:
    int GetBoneIndex(const SwampString& name, bool b) const;
};

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    const T& operator()() const { return *_Resource; }

    T* _Resource;                      // 0x00
};

class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    const ResourceHandle<ModelResource>& GetModel() const { return _model; }
    void EnableAnimatedLight(bool enable) { _enableAnimatedLight = enable; }

    char field_A4[0x10];               // 0xA4
    ResourceHandle<ModelResource> _model; // 0xB4
    char field_B8[0xC6 - 0xB8];        // 0xB8 (not reached)
    bool _enableAnimatedLight;         // 0xC6
    char field_C7[0xC8 - 0xC7];        // 0xC7 (not reached)
};

enum CritterType { // NAME: proto-pdb:default.pdb
    CRITTER_TYPE_DUST = 0x10
};

// Retail layout: Critter _CritterType 0x258 -> 0x268 (+0x10).
class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    char field_C8[0x268 - 0xC8];       // 0xC8
    CritterType _CritterType;          // 0x268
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
protected:
    void RegisterSaveLoadVar(const SwampString& name, bool* addr, bool defaultval);
public:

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
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x4C
    virtual void Load(const BeepTDF& tdf);
    virtual SwampString Save();                                    // vtable+0x58
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
protected:
    virtual void SetState(int);                                    // vtable+0x6C
public:
    SwampSceneNode* GetNode() { return _node; }

    char field_4C[0xBC - 0x4C];        // 0x4C
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class PipeGasMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_QUERY_BURNING = 0x14
    };

    PipeGasMain(SwampSceneNode* node);
    virtual void FrameTick();                                      // vtable+0x10
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void Load(const BeepTDF& tdf);

    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

protected:
    void TurnOnFlame();

    FireFlyNode* _emitter;             // 0xBC
    int _pipeJointId;                  // 0xC0
    bool _lit;                         // 0xC4
    SoundNode* _sound;                 // 0xC8
};
DECOMP_SIZE_ASSERT(PipeGasMain, 0xCC);

// FUNCTION: USA 0x00081950
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: not drafted (T14.c4 screen, 0 attempts); rule wall: reads three unnamed .data floats (file statics, no symbol or pin)
// need: D162 pins for 0x002390EC, 0x002390F0, 0x002390F4, then the C0520/C0522 static screen
void PipeGasMain::FrameTick()
{
    // not drafted
}
#endif

// FUNCTION: USA 0x000815F5
// PROTOTYPE: PREVIEW 0x0046D4E7 identical
// NAME: proto-pdb:default.pdb
void PipeGasMain::Message(SwampScript* source, int message, void* data)
{
    if (message != MESSAGE_QUERY_BURNING) {
        CritterMain::Message(source, message, data);
        return;
    }
    *(bool*)data = _lit;
}

// FUNCTION: USA 0x00081613
// PROTOTYPE: PREVIEW 0x0046D505 near-identical
// NAME: proto-pdb:default.pdb
SwampSceneNode* CreateFlameHeatShimmer()
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    HeatShimmer* shimmer = new("mainstreet\\PipeGas.cpp", 152) HeatShimmer(Vector3(0.4f, 0.4f, 0.4f));
    shimmer->SetNoiseTextureScaling(0, Vector2(1.0f, 1.0f));
    shimmer->SetNoiseTextureScaling(1, Vector2(1.5f, 1.5f));
    shimmer->SetNoiseTextureOffsetRate(0, Vector2(0.0f, 0.0f));
    shimmer->SetNoiseTextureOffsetRate(1, Vector2(0.0f, -0.9f));
    return shimmer;
}

// FUNCTION: USA 0x000816C8
// PROTOTYPE: PREVIEW 0x0046D5BA near-identical
// NAME: proto-pdb:default.pdb
PipeGasMain::PipeGasMain(SwampSceneNode* node) : CritterMain(node), _emitter(0), _pipeJointId(-1), _lit(false), _sound(0)
{
    ((Critter*)_node)->_CritterType = CRITTER_TYPE_DUST;
    RegisterFrameTick();
    RegisterSaveLoadVar("lit", &_lit, false);
    _pipeJointId = ((Critter*)_node)->GetModel()().GetBoneIndex("locator_gas", false);
}

// FUNCTION: USA 0x00081771
// NAME: proto-pdb:default.pdb
void PipeGasMain::TurnOnFlame()
{
    if (_lit) {
        if (_emitter)
            _emitter->Invalidate();
        _emitter = g_particleManager->Create("pipegas", "blueGasBurning", true);
        if (_sound)
            _sound->Invalidate();
        _sound = SoundManager::CreateSound("qms_gasburn", 0xD, GetNode(), true);
        SwampSceneNode* shimmer = CreateFlameHeatShimmer();
        shimmer->SetLocation(Vector3(0.0f, 0.1f, 0.1f));
        _emitter->AddChild(shimmer);
    } else {
        if (_sound)
            _sound->Invalidate();
        _sound = SoundManager::CreateSound("qms_gashiss", 0xD, GetNode(), true);
        _emitter = g_particleManager->Create("blueGas", "blueGas", true);
    }
    _emitter->SetOption(SwampSceneNode::UpdateOnlyOnRender, true, false);
    _emitter->SetUseParentBone(_pipeJointId);
    ((Critter*)_node)->EnableAnimatedLight(_lit);
    _node->AddChild(_emitter);
}

// FUNCTION: USA 0x00081929
// PROTOTYPE: PREVIEW 0x0046D81B identical
// NAME: proto-pdb:default.pdb
SwampScript* PipeGasMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\mainstreet\\PipeGas.h", 11) PipeGasMain(node);
}

// FUNCTION: USA 0x00081B78
// PROTOTYPE: PREVIEW 0x0046DA37 identical
// NAME: proto-pdb:default.pdb
void PipeGasMain::Load(const BeepTDF& tdf)
{
    CritterMain::Load(tdf);
    TurnOnFlame();
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};


// FUNCTION: USA 0x00081B8F
// NAME: proto-pdb:default.pdb
PipeGasMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("PipeGasMain", creationFunc);
}
