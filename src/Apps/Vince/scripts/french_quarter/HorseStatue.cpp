// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"

class SwampSceneNode {
public:
    enum NodeOptions {
        Unlit = 0x200
    };
    void SetOption(unsigned int option, bool value, bool recursive);
};

class SwampScript {
public:
    virtual ~SwampScript();                                        // vtable+0x00
    virtual void Message(SwampScript*, int, void*);

    char field_4[0x1C];                // 0x04 (_name; not reached)
    SwampSceneNode* _node;             // 0x20
    char field_24[0x4C - 0x24];        // 0x24 (_parent .. _saveLoadVars; not reached)
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class CritterMain : public SwampScript {
public:
    char field_4C[0xBC - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(CritterMain, 0xBC);

class CarriedObjectMain : public CritterMain {
public:
    enum Messages {
        MESSAGE_PICKUP = 0x14,
        MESSAGE_DROP = 0x15
    };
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

class VinceThrowApple {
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

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

class BeepTDF;
class CollisionResultObject;
template <class T> class Ptr;
struct Vector3;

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
private:
    char field_4C[0x5C - 0x4C];        // 0x4C (not reached)
};
DECOMP_SIZE_ASSERT(VinceKickedByHorse, 0x5C);

class StatueHorseMain : public CritterMain {
public:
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
#ifdef NON_MATCHING
// best: match_one objdiff 18.57, bytes match (masked 0) (6.4 T16.c1); wall: cut extent, the delinked symbol runs on past the row end (C0418 LAB_ extent); lift = a row-end pin + re-cut
SwampScript* AppleMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\HorseStatue.h", 58) AppleMain(node);
}
#endif

// FUNCTION: USA 0x00086821
// PROTOTYPE: PREVIEW 0x004725BA identical
SwampScript* VinceKickedByHorse::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\french_quarter\\thesquare\\HorseStatue.h", 72) VinceKickedByHorse(node);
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
