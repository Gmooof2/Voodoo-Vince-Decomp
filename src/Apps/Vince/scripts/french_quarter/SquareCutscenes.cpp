// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Quaternion { // NAME: proto-pdb:default.pdb
    Quaternion(float x, float y, float z, float _w) : v(x, y, z), w(_w) {}

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

struct AABox; // NAME: proto-pdb:default.pdb

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    enum NodeOptions { // NAME: proto-pdb:default.pdb
        Invalid = 0x1,
        DontDraw = 0x2
    };
    void SetOption(unsigned int option, bool value, bool recursive);
    const Quaternion& SetRotation(const Quaternion&);
};

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { ++_RefCount; }
    void SubRef() { _RefCount--; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
    bool _valid;                       // 0x20
};
DECOMP_SIZE_ASSERT(ResourceBase, 0x24);

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};
class AnimationControl; // NAME: proto-pdb:default.pdb

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle()
    {
        if (_Resource)
            _Resource->SubRef();
    }

    T* _Resource;                      // 0x00
};

template <class T> class ResourceManager { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<T> Load(const SwampString& name);
};

class AnimationManager : public ResourceManager<AnimationResource> { // NAME: proto-pdb:default.pdb
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    AnimationManager& GetAnimationManager() const { return *_animationManager; }

    char field_0[0x18];                // 0x00 (not reached)
    AnimationManager* _animationManager; // 0x18
};
extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString& s);
};
extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class SwampScript {
public:
    enum CollisionType {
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

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript {
public:
    virtual ~CritterMain();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50 (_wanderPatrolCenter .. _chaseRangeOverride; not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class AnimCam; // NAME: proto-pdb:default.pdb

class CutsceneDriver : public SwampScript {
protected:
    virtual void AnimationFinished(unsigned int);                  // vtable+0x64
    virtual void AnimationTrigger(unsigned int, const SwampString&, float, float, unsigned int); // vtable+0x68
    virtual void Init();                                           // vtable+0x6C
    virtual void Cleanup();                                        // vtable+0x70
    virtual void SetState(int);                                    // vtable+0x74
    AnimCam* NewCamera(const SwampString&);

    char field_4C[0x54 - 0x4C];        // 0x4C (not reached)
    int _state;                        // 0x54
    char field_58[0x78 - 0x58];        // 0x58 (not reached)
};
DECOMP_SIZE_ASSERT(CutsceneDriver, 0x78);

class GatekeeperNoOpenCutscene : public CutsceneDriver {
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_V_EXCUSEME = 0x0,
        STATE_JG_ANSWERS = 0x1,
        STATE_V_SONG = 0x2,
        STATE_JG_BIGEASY = 0x3,
        STATE_LAST = 0x4
    };
    GatekeeperNoOpenCutscene(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
    virtual void SetState(int state);

    Vince* _vince;                     // 0x78
    Critter* _jazzguy;                 // 0x7C
    char field_80[0x84 - 0x80];        // 0x80 (not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(GatekeeperNoOpenCutscene, 0x84);

// FUNCTION: USA 0x000874DE
SwampScript* GatekeeperNoOpenCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("theSquare\\SquareCutscenes.cpp", 19) GatekeeperNoOpenCutscene(node);
}

class GatekeeperIntroDinoBossCutscene : public CutsceneDriver {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    GatekeeperIntroDinoBossCutscene(SwampSceneNode* node);
    enum States { // NAME: proto-pdb:default.pdb
        STATE_V_PLAYSHORN = 0x0,
        STATE_JG_TALKS = 0x1,
        STATE_JG_TALKS2 = 0x2,
        STATE_LAST = 0x3
    };
private:
    virtual void SetState(int state);

    Vince* _vince;                     // 0x78
    Critter* _jazzguy;                 // 0x7C
    char field_80[0x84 - 0x80];        // 0x80 (not reached)
};
DECOMP_SIZE_ASSERT(GatekeeperIntroDinoBossCutscene, 0x84);

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x00087505
SwampScript* GatekeeperIntroDinoBossCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("theSquare\\SquareCutscenes.cpp", 168) GatekeeperIntroDinoBossCutscene(node);
}

// FUNCTION: USA 0x00086D97
// PROTOTYPE: PREVIEW 0x00472B1B identical
void GatekeeperNoOpenCutscene::SetState(int state)
{
    switch (state) {
    case STATE_V_EXCUSEME:
        NewCamera("camera_01_noOpen");
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_gateKeeper_talk01"), false, false);
        _jazzguy->StartAnimation(g_swamp->GetAnimationManager().Load("skeletonjazzguy_idle"), true, false);
        break;
    case STATE_JG_ANSWERS:
        NewCamera("camera_02_noOpen");
        _vince->SetOption(SwampSceneNode::DontDraw, true, false);
        _jazzguy->StartAnimation(g_swamp->GetAnimationManager().Load("skeletonjazzGuy_entryDialogue001"), false, false);
        break;
    case STATE_V_SONG:
        NewCamera("camera_03_noOpen");
        _vince->SetOption(SwampSceneNode::DontDraw, false, false);
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_gateKeeper_talk02"), false, false);
        break;
    case STATE_JG_BIGEASY:
        NewCamera("camera_04_noOpen");
        _vince->SetOption(SwampSceneNode::DontDraw, true, false);
        _jazzguy->StartAnimation(g_swamp->GetAnimationManager().Load("skeletonjazzGuy_entryDialogue002"), false, false);
        break;
    }
    _state = state;
}

// FUNCTION: USA 0x00087244
// PROTOTYPE: PREVIEW 0x00472F97 identical
void GatekeeperIntroDinoBossCutscene::SetState(int state)
{
    switch (state) {
    case STATE_V_PLAYSHORN:
        NewCamera("camera_01_GKJ");
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_playhorn"), true, false);
        _jazzguy->StartAnimation(g_swamp->GetAnimationManager().Load("skeletonJazzGuy_playhorn"), true, false);
        break;
    case STATE_JG_TALKS: {
        NewCamera("camera_02_GKJ");
        _vince->SetOption(SwampSceneNode::DontDraw, true, false);
        _jazzguy->StartAnimation(g_swamp->GetAnimationManager().Load("skeletonJazzGuy_entryDialogue004"), false, false);
        Critter* horn = pManager->Find("horn");
        horn->SetOption(SwampSceneNode::DontDraw, true, false);
        break;
    }
    case STATE_JG_TALKS2:
        NewCamera("camera_03_GKJ");
        _vince->SetOption(SwampSceneNode::DontDraw, false, false);
        _vince->StartAnimation(g_swamp->GetAnimationManager().Load("vince_gatekeeper_talk03"), false, false);
        _vince->SetWorldPosition(Vector3(0.0f, 0.0f, 0.0f));
        _vince->SetRotation(Quaternion(0.0f, 0.0f, 0.0f, 1.0f));
        _jazzguy->SetOption(SwampSceneNode::DontDraw, true, false);
        break;
    }
    _state = state;
}

// FUNCTION: USA 0x0008752F
GatekeeperNoOpenCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("GatekeeperNoOpenCutscene", creationFunc);
}

// FUNCTION: USA 0x0008756B
GatekeeperIntroDinoBossCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("GatekeeperIntroDinoBossCutscene", creationFunc);
}
