// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"
#include <xmmintrin.h>

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3;
class SwampSceneNode {
public:
    enum NodeOptions {
        DontDraw = 0x2
    };
    enum NodeRenderingSettings {
        Alpha = 0x0
    };

    void SetOption(unsigned int option, bool value, bool recursive);
    void SetRenderingSetting(unsigned int setting, unsigned int value, bool recursive);
};

class SwampInput {
public:
    float GetElapsedTime() const { return _elapsed; }

    float _elapsed;                    // 0x00
    char field_4[0x120 - 0x4];         // 0x04
};
DECOMP_SIZE_ASSERT(SwampInput, 0x120);

class Swamp {
public:
    SwampInput& GetInput() const { return *_input; }

    char field_0[0x4];                 // 0x00
    SwampInput* _input;                // 0x04
    char field_8[0x68 - 0x8];          // 0x08
};
DECOMP_SIZE_ASSERT(Swamp, 0x68);
extern Swamp* g_swamp;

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

    void RegisterFrameTick();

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

class KosmoEnter : public SwampScript {
public:
    KosmoEnter(SwampSceneNode* node);
    virtual void FrameTick();
    virtual void TimerEvent(unsigned int timerId);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    float _currAlpha;                  // 0x4C
    float _deltaAlpha;                 // 0x50
    float _targetAlpha;                // 0x54
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(KosmoEnter, 0x58);

// FUNCTION: USA 0x00077488
SwampScript* KosmoEnter::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("courtyard\\VinceMeetsKosmoCutscene.cpp", 398) KosmoEnter(node);
}

// FUNCTION: USA 0x000760BF
void KosmoEnter::FrameTick()
{
    if (_targetAlpha != _currAlpha) {
        // !FAKE: c2 x87 scheduling; stand-in local; retail computes the step before the direction compare (no PDB local)
        float v1 = g_swamp->GetInput().GetElapsedTime() * _deltaAlpha;
        if (_targetAlpha > _currAlpha) {
            _currAlpha += v1;
            if (_currAlpha > _targetAlpha)
                _currAlpha = _targetAlpha;
        } else {
            _currAlpha -= v1;
            if (_currAlpha < _targetAlpha)
                _currAlpha = _targetAlpha;
        }
        // !FAKE: c2 float conversion; stand-in local for the cvttss2si operand (as KosmoPigCutscene.cpp); no PDB local
        float v0 = _currAlpha * 255.5f;
        _node->SetRenderingSetting(SwampSceneNode::Alpha, _mm_cvtt_ss2si(_mm_load_ss(&v0)), false);
    }
}

// FUNCTION: USA 0x00076143
void KosmoEnter::TimerEvent(unsigned int timerId)
{
    _node->SetOption(SwampSceneNode::DontDraw, false, false);
    RegisterFrameTick();
}

class CutsceneDriver : public SwampScript {

    char field_4C[0x78 - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(CutsceneDriver, 0x78);

class FirstVoodooIconCutscene : public CutsceneDriver {
public:
    FirstVoodooIconCutscene(SwampSceneNode* node);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    char field_78[0x80 - 0x78];        // 0x78 (not reached)
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
};
DECOMP_SIZE_ASSERT(FirstVoodooIconCutscene, 0x80);

// FUNCTION: USA 0x000774AF
// PROTOTYPE: PREVIEW 0x00463516 identical
SwampScript* FirstVoodooIconCutscene::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("courtyard\\VinceMeetsKosmoCutscene.cpp", 18) FirstVoodooIconCutscene(node);
}

class VinceMeetsKosmoCutscene {
public:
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

// FUNCTION: USA 0x000774FD
FirstVoodooIconCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("FirstVoodooIconCutscene", creationFunc);
}

// FUNCTION: USA 0x00077539
VinceMeetsKosmoCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceMeetsKosmoCutscene", creationFunc);
}

// FUNCTION: USA 0x00077575
KosmoEnter::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("KosmoEnter", creationFunc);
}
