// HEADER: proto-pdb:default.pdb file apps\vince\scripts\bayou\hurricanehanna\fanhurricane.h
// NAMES: proto-pdb:default.pdb
// Partial: declares only what matched units use so far.
#ifndef FANHURRICANE_H
#define FANHURRICANE_H

#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"
#include "Libs/SwampShared/SwampResource.h"
#include "Libs/Swamp/include/SwampSceneNode.h"
#include "Libs/Swamp/include/SwampScript.h"
#include "Libs/Swamp/include/SoundNode.h"
#include "Apps/Vince/core/CritterMain.h"

// A CritterMain: FrameTick moves _runSpeed toward 1 in STATE_ON (on reaching it, MESSAGE_TURNOFF to "hannah") and toward 0
// in STATE_OFF (on reaching it, stops the animation and drops _loopSound), as the node's anim speed and _loopSound's
// pitch. Message: the sender's node name becomes _switchName; MESSAGE_QUERYON writes whether _state is STATE_ON.
// FUNCTION: USA 0x0002B4E8
// FUNCTION: USA 0x0002B504
// PROTOTYPE: PREVIEW 0x0041A028 identical
class FanHurricaneMain : public CritterMain {
public:
    enum States {
        STATE_OFF = 0,
        STATE_ON = 1
    };
    enum Messages {
        MESSAGE_TURNOFF = 0x14,
        MESSAGE_QUERYON = 0x15
    };

    FanHurricaneMain(SwampSceneNode* node);
    virtual void Activate();
    virtual void FrameTick();
    virtual void Message(SwampScript* source, int message, void* data);
    struct RegisterMe {
        RegisterMe();
    };
    static RegisterMe registerMe;
private:
    static SwampScript* creationFunc(SwampSceneNode* node);

    ResourceHandle<AnimationResource> _animRun; // 0xBC
    float _runSpeed;                   // 0xC0
    SwampString _switchName;           // 0xC4
    SoundNode* _loopSound;             // 0xE0
};
DECOMP_SIZE_ASSERT(FanHurricaneMain, 0xE4);

#endif
