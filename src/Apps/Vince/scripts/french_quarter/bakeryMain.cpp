#include "../../../../include/decomp.h"

namespace std { // NAME: proto-pdb:default.pdb
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class T, class A> class basic_string {
public:
    basic_string(const E* ptr);
    basic_string(const basic_string& _Right);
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

    char field_4[0x48];                // 0x04
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    SwampScript* GetScript() const;
};

class Critter : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    void PlayHint(const SwampString&, const SwampString&);
};

class LevelScript : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    bool _isZone;                      // 0x4C
    bool _inRegion;                    // 0x4D
    char field_4E[0x64 - 0x4E];        // 0x4E (_progressHintLevel, _progressHints; not reached)

    LevelScript(SwampSceneNode* node, bool isZone);
    virtual ~LevelScript();
    virtual void TimerEvent(unsigned int);
    virtual void EnteringRegion(SwampSceneNode* node);
    virtual void LeavingRegion(SwampSceneNode* node);
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void Load(const BeepTDF& tdf);
    virtual SwampString Save();
    virtual bool DoProgressHint(int, const SwampString&); // vtable+0x64
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class BakeryRegionMain : public LevelScript { // NAME: proto-pdb:default.pdb
public:
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
    BakeryRegionMain(SwampSceneNode* node);
    virtual void EnteringRegion(SwampSceneNode* node);
    virtual void LeavingRegion(SwampSceneNode* node);
    virtual bool DoProgressHint(int, const SwampString&);
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString&);
    void ActivateMatching(const SwampString& s, unsigned int zone);
    void SetSleepMatching(const SwampString& s, bool sleep, unsigned int zone);
    void RemoveMatching(const SwampString& s);
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00 (not reached)
    Vince* _vinceCache;                // 0x28
};
extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x0006FEC3
// NAME: proto-pdb:default.pdb
void BakeryRegionMain::EnteringRegion(SwampSceneNode* node)
{
    if (!_inRegion) {
        LevelScript::EnteringRegion(node);
        Critter* p = pManager->Find("floursack");
        if (p)
            p->GetScript()->Message(this, 0x1E, 0);
        pManager->SetSleepMatching("Ginger", false, 0);
        pManager->ActivateMatching("Oven", 0);
    }
}

// FUNCTION: USA 0x0006FF78
// NAME: proto-pdb:default.pdb
void BakeryRegionMain::LeavingRegion(SwampSceneNode* node)
{
    if (_inRegion) {
        LevelScript::LeavingRegion(node);
        Critter* p = pManager->Find("floursack");
        if (p)
            p->GetScript()->Message(this, 0x1D, 0);
        pManager->SetSleepMatching("Ginger", true, 0);
        pManager->SetSleepMatching("Oven", true, 0);
    }
}

// FUNCTION: USA 0x0007002F
// NAME: proto-pdb:default.pdb
bool BakeryRegionMain::DoProgressHint(int level, const SwampString& name)
{
    SwampString vsNetHack(name);
    Vince* vince = pManager->GetVince();
    switch (level) {
    case 0: {
        Critter* p = pManager->Find("wallswitch");
        if (p) {
            int switchpulled = 0;
            p->GetScript()->Message(this, 0x15, &switchpulled);
            if (!switchpulled) {
                vince->PlayHint(vsNetHack, "");
                return false;
            }
        }
        break;
    }
    case 1:
    case 2: {
        Critter* p = pManager->Find("floursack");
        if (p) {
            bool isstuck = false;
            p->GetScript()->Message(this, 0x1A, &isstuck);
            if (isstuck) {
                vince->PlayHint(vsNetHack, "");
                if (level == 2)
                    return false;
            }
        }
        break;
    }
    }
    return true;
}

// FUNCTION: USA 0x0007021B
// PROTOTYPE: PREVIEW 0x0045C3F6 identical
// NAME: proto-pdb:default.pdb
BakeryRegionMain::BakeryRegionMain(SwampSceneNode* node) : LevelScript(node, true)
{
    pManager->RemoveMatching("Ginger");
}

// FUNCTION: USA 0x00070263
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes provisional (masked 1) (6.5 T12.c24); wall: needs pin, file literal 0x001DB35C unnamed
SwampScript* BakeryRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("bakery\\bakeryMain.cpp", 19) BakeryRegionMain(node);
}
#endif

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x00070287
// NAME: proto-pdb:default.pdb
BakeryRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("BakeryRegionMain", creationFunc);
}
