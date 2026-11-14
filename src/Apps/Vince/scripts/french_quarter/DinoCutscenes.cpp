// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/Swamp/include/SwampScript.h"

struct Vector3;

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

enum {
    MESSAGE_VINCEDIED = 0x2
};

class BasicDoorMain : public CritterMain {
public:
    enum State {
        STATE_CLOSED = 0x0,
        STATE_OPEN = 0x1
    };
    enum Message {
        MESSAGE_OPEN_INSTANT = 0x16
    };

    virtual void Message(SwampScript* source, int message, void* data);
    virtual void Load(const BeepTDF& tdf);

    char field_BC[0x110 - 0xBC];       // 0xBC (not reached)
};
DECOMP_SIZE_ASSERT(BasicDoorMain, 0x110);

class DoorEntranceMain : public BasicDoorMain {
public:
    virtual void Message(SwampScript* source, int message, void* data);
    virtual void Load(const BeepTDF& tdf);
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};
DECOMP_SIZE_ASSERT(DoorEntranceMain, 0x110);

// FUNCTION: USA 0x00088BC9
// PROTOTYPE: PREVIEW 0x00474797 identical
void DoorEntranceMain::Message(SwampScript* source, int message, void* data)
{
    if (message == MESSAGE_VINCEDIED) {
        BasicDoorMain::Message(this, MESSAGE_OPEN_INSTANT, 0);
        return;
    }
    BasicDoorMain::Message(source, message, data);
}

// FUNCTION: USA 0x00088BE2
// PROTOTYPE: PREVIEW 0x004747B0 identical
void DoorEntranceMain::Load(const BeepTDF& tdf)
{
    BasicDoorMain::Load(tdf);
    SetState(STATE_OPEN);
}

class VinceMeetsDinoCutscene {
public:
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);
};

class VinceBeatsDinoCutscene {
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

// FUNCTION: USA 0x0008A5D9
DoorEntranceMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("DoorEntranceMain", creationFunc);
}

// FUNCTION: USA 0x0008A615
VinceMeetsDinoCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceMeetsDinoCutscene", creationFunc);
}

// FUNCTION: USA 0x0008A651
VinceBeatsDinoCutscene::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("VinceBeatsDinoCutscene", creationFunc);
}
