// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class SwampScript;

struct Vector3 {
    Vector3() {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    float x; // 0x00
    float y; // 0x04
    float z; // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Quaternion {
    void Set(const Vector3& axis, float angle);
    void Apply(const Vector3&, Vector3&) const;

    Vector3 v; // 0x00
    float w;   // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

class SwampInput {
public:
    float GetElapsedTime() const { return _elapsed; }

    float _elapsed;                    // 0x00
};

class Swamp {
public:
    SwampInput& GetInput() const { return *_input; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
};
extern Swamp* g_swamp;

class SwampSceneNode {
public:
    enum NodeOptions {
        Unlit = 0x200
    };
    void SetOption(unsigned int option, bool value, bool recursive);
    Vector3 GetFacing() const;
    const Quaternion& SetFacing(const Vector3& facing);
    void InvalidateAllSubScripts();
    SwampScript* GetScript() const;
};

class Vince : public SwampSceneNode { // (Critter .. SwampSceneNode chain; not reached)
};

class CritterManager {
public:
    char field_0[0x28];                // 0x00 (not reached)
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager;

class SwampScript {
public:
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

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x4C - 0x24];        // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class VinceMain {
public:
    enum Messages {
        MESSAGE_SHOWHAIR = 0x18
    };
};

class CritterMain : public SwampScript {
public:
    char field_4C[0xBC - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class CarriedObjectMain : public CritterMain {
public:
    virtual void FrameTick();
    char field_BC[0xF8 - 0xBC];        // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(CarriedObjectMain, 0xF8);

class ZapHatMain : public CarriedObjectMain {
public:
    virtual void FrameTick();
protected:
    void ShowStuff(bool show);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(ZapHatMain, 0xF8);

// FUNCTION: USA 0x0008C4AA
void ZapHatMain::FrameTick()
{
    Quaternion qrot;
    {
        // !FAKE: c2 scheduling; neutral stand-in locals; retail loads g_swamp->_input, stores the axis, then loads the elapsed time
        // Stands in for: qrot.Set(Vector3(0.0f, 1.0f, 0.0f), g_swamp->GetInput().GetElapsedTime() * 6.2831855f);
        const SwampInput* p = &g_swamp->GetInput();
        // !FAKE: c2 scheduling; neutral stand-in local; the axis as a named local is stored before the elapsed-time load
        Vector3 v0(0.0f, 1.0f, 0.0f);
        qrot.Set(v0, p->GetElapsedTime() * 6.2831855f);
    }
    // !FAKE: inliner; hand form of the inlined Quaternion::Apply(const Vector3&) by value; ours calls it out of line
    // Stands in for: _node->SetFacing(qrot.Apply(_node->GetFacing()));
    {
        const Vector3* p = &_node->GetFacing();
        // !FAKE: inliner; neutral stand-in local; the inline's result local r
        Vector3 tmp;
        qrot.Apply(*p, tmp);
        // !FAKE: inliner; neutral stand-in local; the inline's by-value return copy
        Vector3 v1(tmp);
        _node->SetFacing(v1);
    }
    CarriedObjectMain::FrameTick();
}

// FUNCTION: USA 0x0008C51E
void ZapHatMain::ShowStuff(bool show)
{
    // !FAKE: c2 register allocation; neutral stand-in local; retail loads pManager->_vinceCache once, before SetOption
    Vince* p = pManager->_vinceCache;
    _node->SetOption(SwampSceneNode::Unlit, show, true);
    p->InvalidateAllSubScripts();
    p->GetScript()->Message(this, VinceMain::MESSAGE_SHOWHAIR, (void*)show);
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

class ZapHat {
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

// FUNCTION: USA 0x0008C6CF
ZapHat::RegisterMe::RegisterMe()
{
    SwampNodeManager::Instance().Add("ZapHat", creationFunc);
}

// FUNCTION: USA 0x0008C70B
ZapHatMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("ZapHatMain", creationFunc);
}
