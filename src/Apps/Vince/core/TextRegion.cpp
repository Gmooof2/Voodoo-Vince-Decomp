// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

const SwampString format(const char*, ...);

class BeepTDF {
public:
    const SwampString GetStringRecord(const SwampString& id, const SwampString& def) const;
};
class CollisionResultObject;
template <class T> class Ptr;
class SwampSceneNode;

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

    char field_4[0x48];                // 0x04 (not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class TextRegionMain : public SwampScript {
public:
    TextRegionMain(SwampSceneNode* node);
    virtual void EnteringRegion(SwampSceneNode*);
    virtual void LeavingRegion(SwampSceneNode*);
    virtual void Load(const BeepTDF& tdf);
    virtual SwampString Save();

    SwampString _onscreenText;         // 0x4C
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(TextRegionMain, 0x68);

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

// FUNCTION: USA 0x000F2A21
// PROTOTYPE: PREVIEW 0x004DDC19 identical
SwampScript* TextRegionMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\core\\TextRegion.h", 16) TextRegionMain(node);
}

// FUNCTION: USA 0x000F2A45
void TextRegionMain::Load(const BeepTDF& tdf)
{
    _onscreenText = tdf.GetStringRecord("onscreentext", "");
    SwampScript::Load(tdf);
}

// FUNCTION: USA 0x000F2ABC
SwampString TextRegionMain::Save()
{
    return SwampScript::Save() + format("\t\tonscreentext = %s;\n", _onscreenText.c_str()) + SwampScript::Save();
}

class SwampScriptManager {
public:
    typedef SwampScript* (*CreationFunc)(SwampSceneNode*);
    static SwampScriptManager& Instance();
    void Add(const SwampString&, CreationFunc);
};

// FUNCTION: USA 0x000F2B4D
TextRegionMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("TextRegionMain", creationFunc);
}
