#include "../../../include/decomp.h"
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
    unsigned int _pad00[5];            // 0x00
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class BeepTDF;               // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb
struct Vector3;              // NAME: proto-pdb:default.pdb
class SwampSceneNode;        // NAME: proto-pdb:default.pdb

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

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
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

class SwampGamePad; // NAME: proto-pdb:default.pdb

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    const SwampGamePad* GetPad(int player) const; // retail 0x000AD974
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
};

class GatorNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    void SetAnimSpeed(float);

    char field_4[0xF4 - 0x4];          // 0x04 (not reached)
    int _shadowBone;                   // 0xF4
};

class Critter : public GatorNode { // NAME: proto-pdb:default.pdb
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    char field_F8[0x2F5 - 0xF8];       // 0xF8 (not reached)
    bool _inputEnabled;                // 0x2F5 (proto 0x2E5)
    bool _canUseEyeCam;                // 0x2F6 (proto 0x2E6)
    char field_2F7[0x316 - 0x2F7];     // 0x2F7 (not reached)
    bool _pause;                       // 0x316 (proto 0x306)
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class HUDUI { // NAME: proto-pdb:default.pdb
public:
    static HUDUI& Instance() { return *_self; }
    void EndLetterbox(float);

    char field_0[0xE4];                // 0x00 (not reached)
    bool _letterboxEnabled;            // 0xE4

private:
    static HUDUI* _self;
};

class VinceWalkIn : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    VinceWalkIn(SwampSceneNode* node);
    virtual void AnimationFinished();
    virtual void FrameTick();
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_4C[0x50 - 0x4C];        // 0x4C (_oldPosBone; not reached)
    int _oldShadowBone;                // 0x50
    bool _skipFrame;                   // 0x54
    char field_55[0x58 - 0x55];        // 0x55
};
DECOMP_SIZE_ASSERT(VinceWalkIn, 0x58);

// FUNCTION: USA 0x001367C8
// PROTOTYPE: PREVIEW 0x0052098E identical
// NAME: proto-pdb:default.pdb
SwampScript* VinceWalkIn::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\common\\VinceWalkIn.h", 6) VinceWalkIn(node);
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x001367EC
// NAME: proto-pdb:default.pdb
VinceWalkIn::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceWalkIn", creationFunc);
}

// FUNCTION: USA 0x001365DB
// PROTOTYPE: PREVIEW 0x005207A1 near-identical
// NAME: proto-pdb:default.pdb
void VinceWalkIn::AnimationFinished()
{
    InvalidateScript();
    // !FAKE: c1xx front end; dummy local; the PDB records no local, without it pManager->_vinceCache reloads after each store (match_one 54.8 -> 100)
    Vince* p = pManager->GetVince();
    p->_canUseEyeCam = true;
    p->_inputEnabled = true;
    p->_pause = false;
    p->SetAnimSpeed(1.0f);
    ((GatorNode*)_node)->_shadowBone = _oldShadowBone;
    if (HUDUI::Instance()._letterboxEnabled)
        HUDUI::Instance().EndLetterbox(0.25f);
}

// FUNCTION: USA 0x00136637
// NAME: proto-pdb:default.pdb
void VinceWalkIn::FrameTick()
{
    if (!_skipFrame)
        g_swamp->GetInput().GetPad(0);
    _skipFrame = false;
}
