// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
class SwampSceneNode;

struct Vector3 { // NAME: proto-pdb:default.pdb
    void Normalize();

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Quaternion { // NAME: proto-pdb:default.pdb
    void Set(float, float, float);
    void Apply(const Vector3&, Vector3&) const;

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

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

namespace std {
template <class T> class allocator {
};
template <class _Ty, class _Ax = allocator<_Ty> > class vector {
public:
    unsigned int size() const;
private:
    _Ax _Alval;                        // 0x00
    _Ty* _Myfirst;                     // 0x04
    _Ty* _Mylast;                      // 0x08
    _Ty* _Myend;                       // 0x0C
};
template <class _Ty, class _Container = vector<_Ty> > class stack {
public:
    unsigned int size() const { return (c.size()); }
protected:
    _Container c;                      // 0x00
};
}

struct SwampSceneNodeStack {
    std::stack<SwampSceneNode*, std::vector<SwampSceneNode*, std::allocator<SwampSceneNode*> > > _stack; // 0x00
    bool _inUse;                       // 0x10
};
DECOMP_SIZE_ASSERT(SwampSceneNodeStack, 0x14);

class SwampScene {
public:
    SwampSceneNodeStack* GetNodeStack() const;
};

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    float GetElapsedTime() const { return _elapsed; }

    float _elapsed;                    // 0x00
};

class Swamp {
public:
    SwampInput& GetInput() const { return *_input; }

    char field_0[0x4];                 // 0x00 (_animationManager; not reached)
    SwampInput* _input;                // 0x04
    char field_8[0x4];                 // 0x08 (_renderer; not reached)
    SwampScene* _scene;                // 0x0C
};
extern Swamp* g_swamp;

class SwampSceneNode {
public:
    class iterator {
    public:
        iterator();
        int operator!=(const iterator& r);

        int _type;                     // 0x00
        SwampSceneNodeStack* _nodeStack; // 0x04
    };
    virtual ~SwampSceneNode();         // vtable+0x00
    const Vector3& SetLocation(const Vector3&);
    const Vector3& GetLocation() const { return _Location; }
    const Quaternion& SetFacing(const Vector3&);

    char field_4[0x34 - 0x4];          // 0x04 (not reached)
    Vector3 _Location;                 // 0x34
    char field_40[0xA4 - 0x40];        // 0x40 (not reached)
};
DECOMP_SIZE_ASSERT(SwampSceneNode, 0xA4);
DECOMP_SIZE_ASSERT(SwampSceneNode::iterator, 0x8);

class CXBFont;

class DigitalClockHud : public SwampSceneNode {
public:
    void FadeIn();
    void FadeOut();

    CXBFont* _font;                    // 0xA4
    bool _on;                          // 0xA8
    float _fade;                       // 0xAC
};
DECOMP_SIZE_ASSERT(DigitalClockHud, 0xB0);

class ResourceBase {
public:
    void SubRef() { --_RefCount; }

    char field_0[0x1C];                // 0x00
    unsigned int _RefCount;            // 0x1C
};

class AnimationResource : public ResourceBase {
};

class AnimationControl;

template <class T> class ResourceHandle {
public:
    ~ResourceHandle() { if (_Resource) _Resource->SubRef(); }

    T* _Resource;                      // 0x00
};

class CollidableNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb

    char field_A4[0xAC - 0xA4];        // 0xA4 (not reached)
};

class CollidableCylinder : public CollidableNode { // NAME: proto-pdb:default.pdb
public:
    float GetHeight() const { return _height; }
    float GetRadius() const { return _radius; }

    float _height;                     // 0xAC
    float _radius;                     // 0xB0
};

class GatorNode : public CollidableCylinder {
public:
    ResourceHandle<AnimationControl>& StartAnimation(const ResourceHandle<AnimationResource>&, bool, bool);

    char field_B4[0x200 - 0xB4];       // 0xB4 (not reached)
};
DECOMP_SIZE_ASSERT(GatorNode, 0x200);

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb

    char field_200[0x2C8 - 0x200];     // 0x200 (not reached)
};
DECOMP_SIZE_ASSERT(Critter, 0x2C8);

class Vince : public Critter { // NAME: proto-pdb:default.pdb
};

class ClockFigure : public Critter { // NAME: proto-pdb:default.pdb
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class Globals { // NAME: proto-pdb:default.pdb
public:
    float GetTheSquareClockFigureSpeed() const { return _theSquareClockFigureSpeed; }

    char field_0[0x2AC];               // 0x00
    float _theSquareClockFigureSpeed;  // 0x2AC
};
extern Globals gSettings; // NAME: proto-pdb:default.pdb

class GameCam;

class VinceCam {
public:
    void CopyCamera(GameCam*);
};

class AnimCam {
public:
    static void Return(float);
};

class CameraManager {
public:
    GameCam* Find(const SwampString&) const;

    char field_0[0xC];                 // 0x00 (_cameras; not reached)
    SwampString _curCamName;           // 0x0C
};
extern CameraManager* g_CameraManager;

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class ClockHandLittleMain : public SwampScript {
public:
    ClockHandLittleMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(ClockHandLittleMain, 0x4C);

class VinceShared : public CritterMain {

    char field_BC[0xE4 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(VinceShared, 0xE4);

class VinceMain : public VinceShared {

    char field_E4[0x18C - 0xE4];       // 0xE4 (not reached)
};
DECOMP_SIZE_ASSERT(VinceMain, 0x18C);

class VinceClockPlatform : public VinceMain {
public:
    VinceClockPlatform(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(VinceClockPlatform, 0x18C);

class ClockPlatformMain : public CritterMain {
public:
    ClockPlatformMain(SwampSceneNode* node);
    void RestoreVinceCamera();
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_BC[0xDC - 0xBC];        // 0xBC (not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(ClockPlatformMain, 0xDC);

class ClockFigureMain : public SwampScript {
public:
    enum States {
        STATE_IDLE = 0,
        STATE_MOVING = 1
    };
    enum Messages {
        MESSAGE_MOVE = 0x14
    };
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void AnimationFinished();
    void SetState(int);
    virtual void FrameTick();
    void HitVince();
    ClockFigure* GetClockFigure() { return (ClockFigure*)_node; }

    int _state;                                    // 0x4C
    ResourceHandle<AnimationResource> _animIdle;   // 0x50
    ResourceHandle<AnimationResource> _animHammer; // 0x54
    Vector3 _orbitVector;                          // 0x58
    Vector3 _orbitPoint;                           // 0x64
    float _angle;                                  // 0x70
    char field_74[0x7C - 0x74];        // 0x74 (_canHitVince .. _sound; not reached)
};
DECOMP_SIZE_ASSERT(ClockFigureMain, 0x7C);

class ClockFigureDayMain : public ClockFigureMain {
public:
    ClockFigureDayMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(ClockFigureDayMain, 0x7C);

class ClockFigureNightMain : public ClockFigureMain {
public:
    ClockFigureNightMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(ClockFigureNightMain, 0x7C);

class BasicDoorMain : public CritterMain {

    char field_BC[0x110 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(BasicDoorMain, 0x110);

class ClockDoorMain : public BasicDoorMain {
public:
    ClockDoorMain(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(ClockDoorMain, 0x110);

// FUNCTION: USA 0x00083FBF
void DigitalClockHud::FadeIn()
{
    _on = true;
}

// FUNCTION: USA 0x00083FC7
void DigitalClockHud::FadeOut()
{
    _on = false;
}

// FUNCTION: USA 0x00083FCF
SwampSceneNode::iterator::iterator()
{
    _nodeStack = g_swamp->_scene->GetNodeStack();
}

class ClockPlatform : public Critter {
public:
    ClockPlatform();
private:
    static SwampSceneNode* creationFunc();

    // !FAKE: opaque tail; size from the retail creationFunc push (0x2D8); the PDB says 0x2C8, not reached
    char field_2C8[0x2D8 - 0x2C8];     // 0x2C8 (not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(ClockPlatform, 0x2D8); // was 0x2C8 (prototype PDB size)

class ClockHandBigMain : public SwampScript {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
public:
    ClockHandBigMain(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(ClockHandBigMain, 0x4C);

// FUNCTION: USA 0x00084013
SwampSceneNode* ClockPlatform::creationFunc()
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 41) ClockPlatform;
}

// FUNCTION: USA 0x00084068
SwampScript* ClockHandLittleMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 137) ClockHandLittleMain(node);
}

// FUNCTION: USA 0x0008408F
// PROTOTYPE: PREVIEW 0x00522B60 identical
SwampScript* ClockHandBigMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 150) ClockHandBigMain(node);
}

// FUNCTION: USA 0x0008417C
// PROTOTYPE: PREVIEW 0x0047000B identical
// ??1ClockFigureMain: compiler-generated (implicit, no vptr store); emitted by pin_emit_ClockFigureMain_dtor
class ClockFigureMain;

// !FAKE: c1xx front end; scaffold call; retail emits the implicit ??1ClockFigureMain@@UAE@XZ in this unit (no vptr
// store, so no declared dtor; no matched function odr-uses it); this qualified call odr-uses it instead (matched_set
// [[emitter]] row)
void pin_emit_ClockFigureMain_dtor(ClockFigureMain* p)
{
    p->ClockFigureMain::~ClockFigureMain();
}

// FUNCTION: USA 0x00084195
void ClockFigureMain::AnimationFinished()
{
    ((GatorNode*)_node)->StartAnimation(_animIdle, false, false);
}

// FUNCTION: USA 0x00084291
int SwampSceneNode::iterator::operator!=(const iterator& r)
{
    // !FAKE: c1xx front end; neutral stand-in local; retail calls r's size() before it loads this->_nodeStack
    // Stands in for: return _nodeStack->_stack.size() != r._nodeStack->_stack.size();
    unsigned int tmp = r._nodeStack->_stack.size();
    return _nodeStack->_stack.size() != tmp;
}

// FUNCTION: USA 0x000845FA
// PROTOTYPE: PREVIEW 0x00470473 identical
SwampScript* VinceClockPlatform::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 168) VinceClockPlatform(node);
}

// FUNCTION: USA 0x00084A3B
void ClockPlatformMain::RestoreVinceCamera()
{
    VinceCam* cam = (VinceCam*)g_CameraManager->Find("vincecam");
    cam->CopyCamera(g_CameraManager->Find(g_CameraManager->_curCamName));
    AnimCam::Return(1.0f);
}

// FUNCTION: USA 0x000851BD
// PROTOTYPE: PREVIEW 0x00471036 identical
SwampScript* ClockPlatformMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 54) ClockPlatformMain(node);
}

// FUNCTION: USA 0x000858C8
void ClockFigureMain::Message(SwampScript* source, int message, void* data)
{
    if (message == MESSAGE_MOVE && _state == STATE_IDLE)
        SetState(STATE_MOVING);
}

// FUNCTION: USA 0x00085970
// PROTOTYPE: PREVIEW 0x004717D4 identical
SwampScript* ClockFigureDayMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 247) ClockFigureDayMain(node);
}

// FUNCTION: USA 0x00085997
// PROTOTYPE: PREVIEW 0x004717FB identical
SwampScript* ClockFigureNightMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 262) ClockFigureNightMain(node);
}

// FUNCTION: USA 0x00085AAF
// NAME: proto-pdb:default.pdb
void ClockFigureMain::FrameTick()
{
    ClockFigure* clockFigure = GetClockFigure();
    _angle += gSettings.GetTheSquareClockFigureSpeed() * g_swamp->GetInput().GetElapsedTime();
    Quaternion q;
    q.Set(0.0f, _angle, 0.0f);
    Vector3 v;
    {
        // !FAKE: inliner; dummy local; hand form of the by-value Quaternion::Apply, block-scoped so its slot is shared (no before/after recorded)
        // Stands in for: Vector3 v = q.Apply(_orbitVector);
        Vector3 v1;
        q.Apply(_orbitVector, v1);
        v = v1;
    }
    {
        // !FAKE: inliner; dummy local; no PDB-recorded Vector3 operator+, member stores keep retail's x-first sum (no before/after recorded)
        // Stands in for: clockFigure->SetLocation(v + _orbitPoint);
        Vector3 v2;
        v2.x = v.x + _orbitPoint.x;
        v2.y = v.y + _orbitPoint.y;
        v2.z = v.z + _orbitPoint.z;
        clockFigure->SetLocation(v2);
    }
    Vector3 facing;
    facing.x = -v.x;
    facing.y = -v.y;
    facing.z = -v.z;
    facing.Normalize();
    clockFigure->SetFacing(facing);
    // !FAKE: c2 register allocation; pointer local; retail reads Vince's location through ecx, not an eax copy (98.87 -> 100.0)
    Vince* p = pManager->GetVince();
    if (p) {
        Vector3 tovince;
        tovince.x = p->GetLocation().x - clockFigure->GetLocation().x;
        tovince.y = p->GetLocation().y - clockFigure->GetLocation().y;
        tovince.z = p->GetLocation().z - clockFigure->GetLocation().z;
        if (tovince.y < clockFigure->GetHeight()) {
            // !FAKE: c2 x87 order; dummy local; retail sums the radii before the squares (no before/after recorded)
            float v3 = p->GetRadius() + clockFigure->GetRadius();
            if (tovince.z * tovince.z + tovince.x * tovince.x < v3 * v3)
                HitVince();
        }
    }
}

// FUNCTION: USA 0x00085C26
// PROTOTYPE: PREVIEW 0x00471A8A identical
SwampScript* ClockDoorMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\ClockPlatform.h", 181) ClockDoorMain(node);
}

class Sky_TheSquare_DayNightSkyMain : public CritterMain {
public:
    virtual void Load(const BeepTDF& tdf);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(Sky_TheSquare_DayNightSkyMain, 0xBC);

// FUNCTION: USA 0x000843C3
void Sky_TheSquare_DayNightSkyMain::Load(const BeepTDF& tdf)
{
    InvalidateScript();
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

class SwampNodeManager {
public:
    static SwampNodeManager& Instance();
    void Add(const SwampString& name, SwampSceneNode* (*creationFunc)());
};

// FUNCTION: USA 0x00085C50
ClockPlatform::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("ClockPlatform", creationFunc);
}

// FUNCTION: USA 0x00085C8C
ClockPlatformMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ClockPlatformMain", creationFunc);
}

class ClockHandLittle {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

// FUNCTION: USA 0x00085CC8
ClockHandLittle::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("ClockHandLittle", creationFunc);
}

class ClockHandBig {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

// FUNCTION: USA 0x00085D04
ClockHandBig::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("ClockHandBig", creationFunc);
}

// FUNCTION: USA 0x00085D40
ClockHandLittleMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ClockHandLittleMain", creationFunc);
}

// FUNCTION: USA 0x00085D7C
ClockHandBigMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ClockHandBigMain", creationFunc);
}

// FUNCTION: USA 0x00085DB8
VinceClockPlatform::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceClockPlatform", creationFunc);
}

// FUNCTION: USA 0x00085DF4
ClockDoorMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ClockDoorMain", creationFunc);
}

class ClockFigureDay {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

// FUNCTION: USA 0x00085E30
ClockFigureDay::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("ClockFigureDay", creationFunc);
}

// FUNCTION: USA 0x00085E6C
ClockFigureDayMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ClockFigureDayMain", creationFunc);
}

class ClockFigureNight {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampSceneNode* creationFunc();
};

// FUNCTION: USA 0x00085EA8
ClockFigureNight::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("ClockFigureNight", creationFunc);
}

// FUNCTION: USA 0x00085EE4
ClockFigureNightMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ClockFigureNightMain", creationFunc);
}

// FUNCTION: USA 0x00085F20
Sky_TheSquare_DayNightSkyMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("Sky_TheSquare_DayNightSkyMain", creationFunc);
}
