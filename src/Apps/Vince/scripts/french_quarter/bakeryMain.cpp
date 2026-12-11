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
    char _pad00[0x1C];
};
}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > SwampString;

class SwampSceneNode;        // NAME: proto-pdb:default.pdb

class SwampScript { // NAME: proto-pdb:default.pdb
public:
    virtual ~SwampScript();                                        // vtable+0x00

    char field_4[0x48];                // 0x04
};
DECOMP_SIZE_ASSERT(SwampScript, 0x4C);

class LevelScript : public SwampScript { // NAME: proto-pdb:default.pdb
public:
    bool _isZone;                      // 0x4C
    bool _inRegion;                    // 0x4D
    char field_4E[0x64 - 0x4E];        // 0x4E (_progressHintLevel, _progressHints; not reached)

    LevelScript(SwampSceneNode* node, bool isZone);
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
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class CritterManager { // NAME: proto-pdb:default.pdb
public:
    void RemoveMatching(const SwampString& s);
};
extern CritterManager* pManager; // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x0007021B
// PROTOTYPE: PREVIEW 0x0045C3F6 identical
// NAME: proto-pdb:default.pdb
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes match (T20.c6); relink: our ranges overlap at 0x000244CE (??_G fold, no class-own pin; overrides at unnamed 0x0006FEC3, 0x0006FF78, 0x0007002F)
BakeryRegionMain::BakeryRegionMain(SwampSceneNode* node) : LevelScript(node, true)
{
    pManager->RemoveMatching("Ginger");
}
#endif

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
