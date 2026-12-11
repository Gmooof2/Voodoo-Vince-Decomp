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
class SwampGamePad;          // NAME: proto-pdb:default.pdb

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    const SwampGamePad* GetPad(int player) const;
};

class Swamp { // NAME: proto-pdb:default.pdb
public:
    void* _hwnd;                       // 0x00
    SwampInput* _input;                // 0x04
    char field_8[0x60];                // 0x08
};
DECOMP_SIZE_ASSERT(Swamp, 0x68);

extern Swamp* g_swamp; // NAME: proto-pdb:default.pdb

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

    char field_4[0x1C];                // 0x04
    SwampSceneNode* _node;             // 0x20
    char field_24[0x28];               // 0x24
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual ~CritterMain();
    virtual bool CanChaseTo(const Vector3&);                       // vtable+0x64
    virtual bool CanPatrolTo(const Vector3&);                      // vtable+0x68
    virtual void SetState(int);                                    // vtable+0x6C

    int _state;                        // 0x4C
    char field_50[0x6C];               // 0x50
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

void* operator new(unsigned int size, const char* file, int line);

class Critter; // NAME: proto-pdb:default.pdb

class Vince { // NAME: proto-pdb:default.pdb
public:
    void PlayHint(const SwampString&, const SwampString&);
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString&);
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};
DECOMP_SIZE_ASSERT(CritterManager, 0x2C);
extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static void PlaySound(const SwampString& name, unsigned int flags, SwampSceneNode* parent, bool bAttach,
                          float minDist3D, float maxDist3D);
};

class Settings { // NAME: proto-pdb:default.pdb
public:
    char field_0[0x34];                // 0x00
};
DECOMP_SIZE_ASSERT(Settings, 0x34);

class Globals : public Settings { // NAME: proto-pdb:default.pdb
public:
    char field_34[0x39C - 0x34];       // 0x34
    int _fireflyLanternFlies;          // 0x39C
};
extern Globals gSettings; // NAME: proto-pdb:default.pdb

class LanternMain : public CritterMain { // NAME: proto-pdb:default.pdb
public:
    enum States { // NAME: proto-pdb:default.pdb
        STATE_FIRSTLIGHT = 0,
        STATE_IDLE = 1,
        STATE_LIT = 2
    };
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_LIGHTLEVEL = 0x14
    };
    LanternMain(SwampSceneNode* node);
    virtual void FrameTick();
    virtual void Message(SwampScript* source, int message, void* data);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

public:
    int _flyCount;                     // 0xBC
    char field_C0[0xC4 - 0xC0];        // 0xC0 (_flyAnim; not reached)
    bool _fliesVanished;               // 0xC4
    char field_C8[0xCC - 0xC8];        // 0xC8 (_curMirror; not reached)
};
DECOMP_SIZE_ASSERT(LanternMain, 0xCC);

// FUNCTION: USA 0x0006A5D2
// NAME: proto-pdb:default.pdb
void LanternMain::FrameTick()
{
    g_swamp->_input->GetPad(0);
}

// FUNCTION: USA 0x0006AB30
// PROTOTYPE: PREVIEW 0x00456EEE identical
// NAME: proto-pdb:default.pdb
void LanternMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_LIGHTLEVEL:
        *(int*)data = _flyCount >= gSettings._fireflyLanternFlies;
        break;
    case 0x78:
        if (--_flyCount == 0) {
            if (!_fliesVanished) {
                if (pManager->Find("net"))
                    pManager->GetVince()->PlayHint("charmaine_cc_dcc_04", "");
                _fliesVanished = true;
            }
            SoundManager::PlaySound("ccdt_liteof", 0x20, _node, true, 0.0f, 0.0f);
            SetState(STATE_IDLE);
        }
        break;
    }
}

// FUNCTION: USA 0x0006AC3D
// PROTOTYPE: PREVIEW 0x00456FFB identical
// NAME: proto-pdb:default.pdb
SwampScript* LanternMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\crypt_city\\gwistlethorpe\\Lantern.h", 17) LanternMain(node);
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x0006AC64
// NAME: proto-pdb:default.pdb
LanternMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("LanternMain", creationFunc);
}
