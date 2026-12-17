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
    char _Alval;                       // 0x00
    union {
        E _Buf[16 / sizeof(E) < 1 ? 1 : 16 / sizeof(E)]; // VC 7.1 _BUF_SIZE
        E* _Ptr;
    } _Bx;                             // 0x04
    unsigned int _Mysize;              // 0x14
    unsigned int _Myres;               // 0x18
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class SwampScript;

class SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    unsigned int GetZone() const;
    SwampScript* GetScript() const;
};

class BeepTDF;              // NAME: proto-pdb:default.pdb
class CollisionResultObject; // NAME: proto-pdb:default.pdb
template <class T> class Ptr; // NAME: proto-pdb:default.pdb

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

class LevelScript : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual void EnteringRegion(SwampSceneNode* node);
    virtual bool DoProgressHint(int level, const SwampString& name); // vtable+0x64
    bool InRegion() const { return _inRegion; }

    bool _isZone;                      // 0x4C
    bool _inRegion;                    // 0x4D
    char field_4E[0x64 - 0x4E];        // 0x4E
};
DECOMP_SIZE_ASSERT(LevelScript, 0x64);

class Critter : public SwampSceneNode { // NAME: proto-pdb:default.pdb
};

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    void PlayHint(const SwampString&, const SwampString&);
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    Critter* Find(const SwampString&);
    void ActivateMatching(const SwampString&, unsigned int);
    Vince* GetVince() const { return _vinceCache; }

    char field_0[0x28];                // 0x00
    Vince* _vinceCache;                // 0x28
};

extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

class WorldData { // NAME: proto-pdb:default.pdb
public:
    struct ClipDistances { // NAME: proto-pdb:default.pdb
        float world;                   // 0x00
        float worldMirrored;           // 0x04
        float objects;                 // 0x08
        float objectsMirrored;         // 0x0C
    };
    static void SetClipDistances(const ClipDistances& cd) { _clipDistances = cd; }

protected:
    static ClipDistances _clipDistances;
};

class CutsceneDriver : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    static void SetStream(const SwampString&, bool);
};

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class SarcophagusHustleRegionMain : public LevelScript { // NAME: proto-pdb:default.pdb
public:
    SarcophagusHustleRegionMain(SwampSceneNode* node);
    virtual void EnteringRegion(SwampSceneNode* node);
    virtual bool DoProgressHint(int level, const SwampString& name);
    struct RegisterMe { // NAME: proto-pdb:default.pdb
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(SarcophagusHustleRegionMain, 0x64);

// FUNCTION: USA 0x0005C095
// PROTOTYPE: PREVIEW 0x004485B6 identical
// NAME: proto-pdb:default.pdb
void SarcophagusHustleRegionMain::EnteringRegion(SwampSceneNode* node)
{
    if (!InRegion()) {
        LevelScript::EnteringRegion(node);
        // !FAKE: c2 register allocation; dummy local; ends this's live range at the _node load
        SwampSceneNode* v1;
        // !FAKE: c2 register allocation; dummy local; pManager read into esi before the GetZone call
        CritterManager* p;
        (p = pManager)->ActivateMatching("mondomole", (v1 = _node)->GetZone());
        WorldData::ClipDistances cd;
        cd.world = 35.0f;
        cd.objects = 35.0f;
        WorldData::SetClipDistances(cd);
        CutsceneDriver::SetStream("kosmoAppearsSarHus", false);
    }
}

// FUNCTION: USA 0x0005C124
// NAME: proto-pdb:default.pdb
bool SarcophagusHustleRegionMain::DoProgressHint(int level, const SwampString& name)
{
    // !FAKE: c2 schedule; stand-in local (the PDB records none); retail destroys the "cannon" temp before GetScript, keeping Find's result in edi (67.75 -> 99.9 with vince)
    // Stands in for: pManager->Find("cannon")->GetScript()->Message(this, 0x14, &istipped);
    Critter* cannon = pManager->Find("cannon");
    bool istipped = false;
    cannon->GetScript()->Message(this, 0x14, &istipped);
    if (!istipped && level >= 0 && level <= 2) {
        // !FAKE: c2 register allocation; stand-in local (the PDB records none); retail loads _vinceCache into esi before the "" temp
        // Stands in for: pManager->GetVince()->PlayHint(name, "");
        Vince* vince = pManager->GetVince();
        vince->PlayHint(name, "");
        if (level == 2)
            return false;
    }
    return true;
}

class SwampScriptManager { // NAME: proto-pdb:default.pdb
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString& name, CreationFunc func);
};

// FUNCTION: USA 0x0005C1DD
// NAME: proto-pdb:default.pdb
SwampScript* SarcophagusHustleRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("sarcophagusHustle\\SarcophagusHustle.cpp", 17) SarcophagusHustleRegionMain(node);
}

// FUNCTION: USA 0x0005C201
// NAME: proto-pdb:default.pdb
SarcophagusHustleRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("SarcophagusHustleRegionMain", creationFunc);
}
