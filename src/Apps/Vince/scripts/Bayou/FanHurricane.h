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

// A CritterMain: FrameTick moves _runSpeed (the anim speed) and _loopSound's pitch by elapsed time: in STATE_ON up to 1
// and -1 (on _runSpeed reaching 1, message 0x14 to "hannah"); in STATE_OFF, while _runSpeed > 0, down to 0 and -2 (then
// stops the animation and drops _loopSound). Message: MESSAGE_WHOSYOURDADDY sets _switchName to the sender's node name.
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
