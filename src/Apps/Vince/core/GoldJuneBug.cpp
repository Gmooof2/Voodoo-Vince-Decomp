#include "../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string();
    basic_string(const E* ptr);
    basic_string(const basic_string& _Right);
    ~basic_string() { _Tidy(true); }
    basic_string& operator+=(const basic_string& _Right) { return append(_Right); }
    basic_string& append(const basic_string& _Right) { return append(_Right, 0, npos); }
    basic_string& append(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    const E* c_str() const { return _Myptr(); } // src proto-pdb:default.pdb c_str
    int compare(const E* _Ptr) const;
    basic_string& operator=(const basic_string& _Right) { return assign(_Right, 0, npos); }
    basic_string& assign(const basic_string& _Right, unsigned int _Roff, unsigned int _Count);
    static const unsigned int npos = (unsigned int)(-1);
    const E* _Myptr() const { return _BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf; }
protected:
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    enum { _BUF_SIZE = 16 / sizeof(E) < 1 ? 1 : 16 / sizeof(E) };
    char _Alval;                       // 0x00
    union {
        E _Buf[_BUF_SIZE];
        E* _Ptr;
    } _Bx;                             // 0x04
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class BeepTDF { // NAME: proto-pdb:default.pdb
public:
    const SwampString GetStringRecord(const SwampString& id, const SwampString& def) const;
};
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum NodeOptions { // NAME: proto-pdb:default.pdb
        DontDraw = 0x2,
        NoCull = 0x4,
        UseAlpha = 0x8
    };
    enum NodeRenderingSettings { // NAME: proto-pdb:default.pdb
        Alpha = 0x0
    };

    const Vector3& SetLocation(const Vector3&);
    void SetRenderingSetting(unsigned int, unsigned int, bool);
    void SetOption(unsigned int option, bool value, bool recursive);
    void RemoveNodeFromScene();
    void AddChild(SwampSceneNode*);
};

class FireFlyNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void StartSpawning();
    void StopSpawning();

    char field_0[0xCE];               // 0x00
    bool _deleteWhenDone;              // 0xCE
    char field_CF[0xD4 - 0xCF];        // 0xCF
    int _useParentBoneIndex;           // 0xD4
    char field_D8[0xE8 - 0xD8];        // 0xD8
};

class CollidableCylinder : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void SetRadius(float);
    void SetHeight(float);
    void SetCollidable(bool b) { _collidable = b; }

    char field_0[0xA8];                // 0x00
    bool _collidable;                  // 0xA8
    char field_A9[0xB4 - 0xA9];        // 0xA9
};

class ModelResource { // NAME: proto-pdb:default.pdb
public:
    int GetBoneIndex(const SwampString& name, bool) const;
};

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
};
class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};
class AnimationControl; // NAME: proto-pdb:default.pdb

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    T* operator->() const { return _Resource; }

    T* _Resource;                      // 0x00
};

class GatorNode : public CollidableCylinder { // NAME: proto-pdb:default.pdb
public:
    void DoLazyAnimationUpdating(unsigned char);
    void StopAnim();
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);

    ResourceHandle<ModelResource> _model; // 0xB4
    char field_B8[0xD4 - 0xB8];        // 0xB8
    int _posBone;                      // 0xD4
    char field_D8[0x200 - 0xD8];       // 0xD8
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

enum CritterType { // NAME: proto-pdb:default.pdb
    CRITTER_TYPE_DUST = 0x10
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    char field_200[0x264 - 0x200];     // 0x200
    float _wallThreshold;              // 0x264
    CritterType _CritterType;          // 0x268
    char field_26C[0x2C5 - 0x26C];     // 0x26C
    bool _pauseDuringWhammy;           // 0x2C5
    bool _nonRandomIdle;               // 0x2C6
    bool _isEyeItem;                   // 0x2C7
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
    CritterMain(SwampSceneNode* node);
    virtual ~CritterMain();
    virtual void Message(SwampScript*, int, void*);
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C
    virtual SwampString Save();
    Critter* GetCritter() { return (Critter*)_node; }

    int _state;                        // 0x4C
    char field_50[0xBC - 0x50];        // 0x50
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

// FUNCTION: USA 0x001318CC
// NAME: proto-pdb:default.pdb
// ??_GGoldenJuneBugMain: compiler-generated with the vtable GoldenJuneBugMain's ctor emits (C0024)
class GoldenJuneBugMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_HIDDEN = 0,
        STATE_FLYING = 1,
        STATE_PAUSED = 2
    };

    GoldenJuneBugMain(SwampSceneNode* node);
    virtual void Message(SwampScript*, int, void*);
    virtual void Activate();
    virtual void FrameTick();
    virtual void AnimationFinished();
    virtual void AnimationTrigger(const SwampString&, float, float, unsigned int);
    virtual void HitBy(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&);
    virtual void Load(const BeepTDF&);
    virtual SwampString Save();
private:
    virtual void SetState(int);
public:

    bool _pausedForLB;                 // 0xBC
    float _alpha;                      // 0xC0
    FireFlyNode* _drips;               // 0xC4
    FireFlyNode* _sparks;              // 0xC8
    SwampString _animName;             // 0xCC

    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(GoldenJuneBugMain, 0xE8);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString&);
    void NotifyMatchingCritters(const char*, SwampScript*, unsigned int, void*);
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class Level { // NAME: proto-pdb:default.pdb
public:
    const SwampString& GetAreaName() const { return _areaName; }

    char field_0[0xC8];                // 0x00
    SwampString _areaName;             // 0xC8
    char field_E4[0x140 - 0xE4];       // 0xE4
};
DECOMP_SIZE_ASSERT(Level, 0x140);

class LevelLoader { // NAME: proto-pdb:default.pdb
public:
    static LevelLoader& Instance();
    Level* GetCurLevel() { return _curLevel; }

    char field_0[0x4];                 // 0x00
    Level* _curLevel;                  // 0x04
};

const SwampString format(const char*, ...); // NAME: proto-pdb:default.pdb

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString& name);
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    AnimationManager& GetAnimationManager() const { return *_animationManager; }

    char field_0[0x18];                // 0x00
    AnimationManager* _animationManager; // 0x18
};
extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class SwampParticleManager { // NAME: proto-pdb:default.pdb
public:
    FireFlyNode* Create(const SwampString& s, const SwampString& type, bool autostart);
};
extern SwampParticleManager* g_particleManager; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x00131605
// PROTOTYPE: PREVIEW 0x0051A038 identical
// NAME: proto-pdb:default.pdb
void GoldenJuneBugMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case 2:
        CritterMain::Message(source, message, data);
        if (_state != STATE_HIDDEN) {
            SetState(STATE_HIDDEN);
            pManager->NotifyMatchingCritters("MysteryBox", this, 0x15, 0); // src proto-pdb:default.pdb MESSAGE_CLOSE
        }
        break;
    default:
        CritterMain::Message(source, message, data);
    }
}

// FUNCTION: USA 0x00131655
// PROTOTYPE: PREVIEW 0x0051A088 identical
// NAME: proto-pdb:default.pdb
void GoldenJuneBugMain::SetState(int state)
{
    // !FAKE: c2 register allocation; stand-in local (no PDB local); retail loads _node into esi before the _state store
    Critter* critter = GetCritter();
    _state = state;
    switch (state) {
    case STATE_HIDDEN:
        critter->StopAnim();
        critter->SetOption(SwampSceneNode::DontDraw, true, false);
        critter->SetCollidable(false);
        if (_drips) {
            _drips->StopSpawning();
            _drips->_deleteWhenDone = true;
            _drips = 0;
        }
        _sparks = 0;
        break;
    case STATE_FLYING:
        critter->SetCollidable(false);
        break;
    case STATE_PAUSED:
        critter->SetCollidable(true);
        break;
    }
}

// FUNCTION: USA 0x001317E0
// PROTOTYPE: PREVIEW 0x0051A213 near-identical
// NAME: proto-pdb:default.pdb
GoldenJuneBugMain::GoldenJuneBugMain(SwampSceneNode* node)
    : CritterMain(node), _pausedForLB(false), _alpha(0.5f), _drips(0), _sparks(0)
{
    GetCritter()->_CritterType = CRITTER_TYPE_DUST;
    GetCritter()->SetRadius(0.25f);
    GetCritter()->SetHeight(0.25f);
    GetCritter()->_wallThreshold = 0.174532935f;
    GetCritter()->_posBone = GetCritter()->_model->GetBoneIndex("move", false);
    GetCritter()->DoLazyAnimationUpdating(0);
    GetCritter()->_pauseDuringWhammy = true;
    GetCritter()->SetOption(SwampSceneNode::UseAlpha, true, false);
    GetCritter()->_isEyeItem = true;
    SetState(STATE_HIDDEN);
}

// FUNCTION: USA 0x001318F9
// NAME: proto-pdb:default.pdb
void GoldenJuneBugMain::Activate()
{
    // !FAKE: c2 register allocation; stand-in local (no PDB local); retail keeps _node in edi for the body, no before/after recorded
    Critter* critter = GetCritter();
    critter->StopAnim();
    critter->SetLocation(Vector3(0.0f, 0.0f, 0.0f));
    critter->StartAnimation(g_swamp->GetAnimationManager().Load(_animName), false, false);
    critter->SetRenderingSetting(SwampSceneNode::Alpha, 0x7F, false);
    _alpha = 0.5f;
    RegisterFrameTick();
    critter->SetOption(SwampSceneNode::DontDraw, false, false);
    _drips = g_particleManager->Create("juneBugDrip", "juneBugDrip", true);
    critter->AddChild(_drips);
    _drips->_useParentBoneIndex = critter->_model->GetBoneIndex("root", false);
    _drips->_deleteWhenDone = false;
    _drips->SetOption(SwampSceneNode::NoCull, true, false);
    SetState(STATE_FLYING);
}

// FUNCTION: USA 0x00131A35
// PROTOTYPE: PREVIEW 0x0051A458 identical
// NAME: proto-pdb:default.pdb
void GoldenJuneBugMain::AnimationFinished()
{
    if (_drips) {
        // !FAKE: c2 register allocation; neutral stand-in local; retail keeps the Find result in edi (no PDB local)
        Critter* v0 = pManager->Find("mysterybox");
        if (v0) {
            _drips->RemoveNodeFromScene();
            v0->AddChild(_drips);
            _drips->_useParentBoneIndex = v0->_model->GetBoneIndex("root", false);
        }
        _drips->StopSpawning();
        _drips->_deleteWhenDone = true;
        _drips = 0;
    }
    SetState(STATE_HIDDEN);
    pManager->NotifyMatchingCritters("MysteryBox", this, 0x15, 0); // src proto-pdb:default.pdb MESSAGE_CLOSE
}

// FUNCTION: USA 0x00131B06
// NAME: proto-pdb:default.pdb
void GoldenJuneBugMain::AnimationTrigger(const SwampString& name, float value, float prev, unsigned int bone)
{
    if (name.compare("pause") == 0) {
        Critter* skull = GetCritter();
        if (value > 0.0f) {
            SetState(STATE_PAUSED);
            _drips->StopSpawning();
            _sparks = g_particleManager->Create("juneBugVulnerable", "juneBugVulnerable", true);
            GetCritter()->AddChild(_sparks);
            _sparks->_useParentBoneIndex = skull->_model->GetBoneIndex("root", false);
            _sparks->_deleteWhenDone = true;
        } else {
            SetState(STATE_FLYING);
            if (_sparks) {
                _sparks->StopSpawning();
                _sparks = 0;
            }
            _drips->StartSpawning();
        }
    }
}

// FUNCTION: USA 0x00131C1C
// NAME: proto-pdb:default.pdb
SwampString GoldenJuneBugMain::Save()
{
    SwampString str = CritterMain::Save();
    str += format("\t\tanimname = %s;\n", _animName.c_str());
    return str;
}

// FUNCTION: USA 0x00131C8C
// PROTOTYPE: PREVIEW 0x0051A6AF identical
// NAME: proto-pdb:default.pdb
SwampScript* GoldenJuneBugMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("scripts\\common\\GoldJuneBug.cpp", 27) GoldenJuneBugMain(node);
}

// FUNCTION: USA 0x00131CB3
// NAME: proto-pdb:default.pdb
GoldenJuneBugMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("GoldenJuneBugMain", creationFunc);
}

// FUNCTION: USA 0x00131CEF
// PROTOTYPE: PREVIEW 0x0051A712 identical
// NAME: proto-pdb:default.pdb
void GoldenJuneBugMain::Load(const BeepTDF& tdf)
{
    SwampString defaultname = format("goldenjunebug_%s_path", LevelLoader::Instance().GetCurLevel()->GetAreaName().c_str());
    _animName = tdf.GetStringRecord("animname", defaultname);
}
