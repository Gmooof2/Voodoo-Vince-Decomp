// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
struct AABox;
struct Quaternion { // NAME: proto-pdb:default.pdb
    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};

class SwampSceneNode {
public:
    virtual ~SwampSceneNode();                                     // vtable+0x00
    virtual const AABox& GetBounds() const;                        // vtable+0x04
    virtual Vector3 GetWorldPosition() const;                      // vtable+0x08
    virtual Quaternion GetWorldRotation() const;                   // vtable+0x0C
    virtual void SetWorldPosition(const Vector3&);                 // vtable+0x10
    enum NodeOptions {
        NoCull = 0x4,
        Unlit = 0x200
    };
    void SetOption(unsigned int option, bool value, bool recursive);
    const Quaternion& SetFacing(const Vector3& facing);
    const Vector3& SetLocation(const Vector3& loc);
};

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;

class SwampScript {
protected:
    SwampScript(SwampSceneNode* node);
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
    char field_24[0x4C - 0x24];        // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript {
public:
    CritterMain(SwampSceneNode* node);
    virtual ~CritterMain();                                        // vtable+0x00
    virtual void CollidedWith(CollisionType, SwampSceneNode*, const Ptr<CollisionResultObject>&); // vtable+0x4C
    virtual void Load(const BeepTDF&);                             // vtable+0x54
    virtual SwampString Save();                                    // vtable+0x58
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
protected:
    virtual void SetState(int);                                    // vtable+0x6C
public:

    int _state;                        // 0x4C
    char field_50[0xBC - 0x50];        // 0x50 (not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class CarriedObjectMain : public CritterMain {
public:
    enum Messages {
        MESSAGE_PICKUP = 0x14,
        MESSAGE_DROP = 0x15
    };
    CarriedObjectMain(SwampSceneNode* node);
    virtual ~CarriedObjectMain();                                  // vtable+0x00
    virtual void FrameTick();                                      // vtable+0x10
    virtual void AnimationFinished();                              // vtable+0x18
    virtual void Message(SwampScript* source, int message, void* data);

    char field_BC[0xF8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(CarriedObjectMain, 0xF8);

class AppleMain : public CarriedObjectMain {
public:
    virtual void Message(SwampScript* source, int message, void* data);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    AppleMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(AppleMain, 0xF8);

// FUNCTION: USA 0x00085F61
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (7.4 T19.c4, every slot named)
// need: slot-0 fold 0x0003C6C8 held by matched ??_GGasCanisterMain (RocketLab.obj): relink our ranges overlap at 0x0003C6C8 (one ??_G per fold); our ??_GAppleMain is va_dis-equal to 0x0003C6C8 (calls ??1CarriedObjectMain), so the wall is relink's two-claimant fold, not our body
AppleMain::AppleMain(SwampSceneNode* node)
    : CarriedObjectMain(node)
{
    _node->SetOption(SwampSceneNode::Unlit, true, true);
}
#endif

// FUNCTION: USA 0x00085F8A
void AppleMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_PICKUP:
        _node->SetOption(SwampSceneNode::Unlit, false, true);
        break;
    case MESSAGE_DROP:
        _node->SetOption(SwampSceneNode::Unlit, true, true);
        break;
    }
    CarriedObjectMain::Message(source, message, data);
}

class VinceCutScene : public CritterMain {
public:
    VinceCutScene(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(VinceCutScene, 0xBC);

class VinceThrowApple : public VinceCutScene {
public:
    VinceThrowApple(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class ResourceBase { // NAME: proto-pdb:default.pdb
public:
    void AddRef() { ++_RefCount; }
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
};

class AnimationResource : public ResourceBase { // NAME: proto-pdb:default.pdb
};

class ModelResource : public ResourceBase { // NAME: proto-pdb:default.pdb
public:
    int GetBoneIndex(const SwampString& boneName, bool canFail) const;
};

class AnimationControl;      // NAME: proto-pdb:default.pdb

template <class T> class ResourceHandle { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle(const ResourceHandle& h) : _Resource(h._Resource) { if (_Resource) _Resource->AddRef(); }
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }
    T& operator()() { return *_Resource; }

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

    char field_0[0x18];                // 0x00
    AnimationManager* _animationManager; // 0x18
};

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);
    void SetAnimSpeed(float speed);

    char field_4[0xB4 - 0x4];          // 0x04
    ResourceHandle<ModelResource> _model; // 0xB4
    char field_B8[0xD4 - 0xB8];        // 0xB8
    int _posBone;                      // 0xD4
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
public:
    char field_D8[0x288 - 0xD8];       // 0xD8
    ResourceHandle<AnimationResource> _defaultIdleAnim; // 0x288 (proto 0x278)
};

class CarriedObject;         // NAME: proto-pdb:default.pdb

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    char field_28C[0x300 - 0x28C];     // 0x28C
    CarriedObject* _carriedObject;     // 0x300 (proto 0x2F0)
    char field_304[0x316 - 0x304];     // 0x304
    bool _pause;                       // 0x316 (proto 0x306)
};

class CarriedObject : public Critter { // NAME: proto-pdb:default.pdb
};
class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString&);
};
extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

#ifdef NON_MATCHING // D78: no PDB record for this operator; only the guarded VinceThrowApple draft uses it
// !FAKE: inliner; hand form of the inlined Vector3 free operator; retail VinceThrowApple shows it (no PDB record), no before/after recorded
inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
#endif

// FUNCTION: USA 0x00086091
#ifdef NON_MATCHING
// best: match_one objdiff 50.53, bytes mismatch (free operator- stays out of line; retail inlines it); need: Vector3 difference inlined (D157 form did not inline under /O1); pin for unnamed slot +0x60 0x000F55F5 (vtable 0x001E1078; still unnamed at 7.4 T19.c10; ??_GVinceThrowApple fold 0x000E2D89 pinned since 7.4 T16)
VinceThrowApple::VinceThrowApple(SwampSceneNode* node)
    : VinceCutScene(node)
{
    Vector3 diff = pManager->Find("StatueHorse")->GetWorldPosition() - _node->GetWorldPosition();
    diff.y = 0.0f;
    _node->SetFacing(diff);
}
#endif

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString&, unsigned int, SwampSceneNode*, bool, float, float);
};

enum { // NAME: proto-pdb:default.pdb
    MESSAGE_GAMESTART = 0x6
};

class AnimCam { // NAME: proto-pdb:default.pdb
public:
    static void Return(float);
};

class GameCam; // NAME: proto-pdb:default.pdb
class VinceCam { // NAME: proto-pdb:default.pdb
public:
    void CopyCamera(GameCam* pcam);
};

class CameraManager { // NAME: proto-pdb:default.pdb
public:
    GameCam* Find(const SwampString&) const;
    const SwampString& GetCurCamName() const { return _curCamName; }

    char field_0[0xC];                 // 0x00
    SwampString _curCamName;           // 0x0C
};
extern CameraManager* g_CameraManager; // NAME: proto-pdb:default.pdb

class VinceKickedByHorse : public SwampScript {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    VinceKickedByHorse(SwampSceneNode* node);
    virtual void AnimationFinished();
    virtual bool LosingControl(const SwampString& newname);
    Vince* GetVince() { return (Vince*)_node; }
private:
    int _oldBone;                      // 0x4C
    Vector3 _newPos;                   // 0x50
};
DECOMP_SIZE_ASSERT(VinceKickedByHorse, 0x5C);

// FUNCTION: USA 0x00086624
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (7.4 T19.c10; ??_G fold 0x00025012 and AnimationFinished 0x00086739 pinned)
// need: fold-alias pin ?LosingControl@VinceKickedByHorse at 0x00085F5C (vtable 0x001E11E0 slot +2C = VinceWalkOut's body);
// precheck relink: external ?LosingControl@VinceKickedByHorse does not resolve by name
VinceKickedByHorse::VinceKickedByHorse(SwampSceneNode* node)
    : SwampScript(node)
{
    // !FAKE: c2 code order; stand-in local; the PDB records no local, retail finds the pad before reading either position, no before/after recorded
    Critter* p = pManager->Find("activator_horseKick");
    Vector3 vincepos = _node->GetWorldPosition();
    Vector3 padpos = p->GetWorldPosition();
    vincepos.x = padpos.x;
    vincepos.z = padpos.z;
    _node->SetWorldPosition(vincepos);
    GetVince()->StartAnimation(g_swamp->GetAnimationManager().Load("vince_KickedByHorseStatue"), false, false);
    _oldBone = GetVince()->_posBone;
    GetVince()->_posBone = GetVince()->_model().GetBoneIndex("move", false);
    if (GetVince()->_carriedObject)
        GetVince()->_carriedObject->SetOption(4, true, true);
}
#endif

// FUNCTION: USA 0x00086739
// NAME: proto-pdb:default.pdb
void VinceKickedByHorse::AnimationFinished()
{
    Vince* vince = GetVince();
    _newPos = vince->GetWorldPosition();
    GetVince()->_posBone = _oldBone;
    _node->SetLocation(_newPos);
    InvalidateScript();
    // !FAKE: inliner; temporary copy; retail inlines Critter::GetDefaultIdleAnim, which CrawdadJimmys.cpp defines out of line (0x19E39)
    // Stands in for: vince->StartAnimation(vince->GetDefaultIdleAnim(), false, false);
    vince->StartAnimation(ResourceHandle<AnimationResource>(vince->_defaultIdleAnim), false, false);
    if (GetVince()->_carriedObject)
        GetVince()->_carriedObject->SetOption(SwampSceneNode::NoCull, false, true);
    // !FAKE: inliner; hand form of the inlined Vince::StayIdle(false); HannaCutscenes.cpp defines it out of line (0x0002B830)
    // Stands in for: vince->StayIdle(false);
    vince->_pause = false;
    vince->SetAnimSpeed(1.0f);
    // !FAKE: c2 register allocation; dummy local; the "vincecam" temp dies before the second Find, no PDB local (Trolley.cpp form)
    VinceCam* v0 = (VinceCam*)g_CameraManager->Find("vincecam");
    v0->CopyCamera(g_CameraManager->Find(g_CameraManager->GetCurCamName()));
    AnimCam::Return(1.0f);
}

class StatueHorseMain : public CritterMain {
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_IDLE = 0x0,
        STATE_EATINGAPPLE = 0x1,
        STATE_AWAKE = 0x2,
        STATE_KICK = 0x3
    };
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_KICKVINCE = 0x14
    };
    virtual void Message(SwampScript* source, int message, void* data);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    StatueHorseMain(SwampSceneNode* node);
private:
    char field_BC[0xC8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(StatueHorseMain, 0xC8);

// FUNCTION: USA 0x00085FC7
// PROTOTYPE: PREVIEW 0x00471E26 identical
SwampScript* AppleMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\HorseStatue.h", 58) AppleMain(node);
}

// FUNCTION: USA 0x0008639E
// NAME: proto-pdb:default.pdb
void StatueHorseMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_GAMESTART:
        if (pManager->Find("activator_horseFeed")) {
            // !FAKE: c2 code order; stand-in local; the name temporary dies before SetOption only with it (probe: +0xD differs without)
            Critter* v0 = pManager->Find("activator_horseKick");
            v0->SetOption(2, true, true);
        }
        break;
    case MESSAGE_KICKVINCE:
        if (_state == STATE_AWAKE) {
            SetState(STATE_KICK);
            SoundManager::PlaySound("qsq_horsekicks", 0x20, _node, true, 0.0f, 0.0f);
        }
        break;
    }
}

// FUNCTION: USA 0x00086821
// PROTOTYPE: PREVIEW 0x004725BA identical
SwampScript* VinceKickedByHorse::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\HorseStatue.h", 72) VinceKickedByHorse(node);
}

// FUNCTION: USA 0x00086845
SwampScript* VinceThrowApple::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("theSquare\\HorseStatue.cpp", 26) VinceThrowApple(node);
}

// FUNCTION: USA 0x00086961
// PROTOTYPE: PREVIEW 0x004726FA identical
SwampScript* StatueHorseMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\HorseStatue.h", 15) StatueHorseMain(node);
}

// FUNCTION: USA 0x000869B8
StatueHorseMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("StatueHorseMain", creationFunc);
}

class Apple {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

class SwampNodeManager {
public:
    static SwampNodeManager& Instance();
    void Add(const SwampString& name, SwampSceneNode* (*creationFunc)());
};

// FUNCTION: USA 0x000869F4
Apple::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("Apple", creationFunc);
}

// FUNCTION: USA 0x00086A30
AppleMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("AppleMain", creationFunc);
}

// FUNCTION: USA 0x00086A6C
VinceKickedByHorse::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceKickedByHorse", creationFunc);
}

// FUNCTION: USA 0x00086AA8
VinceThrowApple::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceThrowApple", creationFunc);
}
