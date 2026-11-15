// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScriptManager.h"

void* operator new(unsigned int size, const char* file, int line); // retail ??2@YAPAXIPBDH@Z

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

class BasicDoorMain : public CritterMain {

    char field_BC[0x110 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(BasicDoorMain, 0x110);

class DoorDomeMain : public BasicDoorMain {
public:
    DoorDomeMain(SwampSceneNode* node);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DoorDomeMain, 0x110);

// FUNCTION: USA 0x0008A90F
// PROTOTYPE: PREVIEW 0x004763A7 identical
SwampScript* DoorDomeMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (relative path), ours differs
    return new("museum\\MuseumDome.cpp", 15) DoorDomeMain(node);
}

// FUNCTION: USA 0x0008A936
DoorDomeMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DoorDomeMain", creationFunc);
}
