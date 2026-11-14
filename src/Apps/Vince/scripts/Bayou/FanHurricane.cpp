// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"
#include "Libs/SwampShared/SwampResource.h"
#include "Libs/Swamp/include/Swamp.h"
#include "Libs/Swamp/include/SwampInput.h"
#include "Libs/Swamp/include/SwampSceneNode.h"
#include "Libs/Swamp/include/SwampGatorNode.h"
#include "Libs/Swamp/include/SwampScript.h"
#include "Libs/Swamp/include/SwampScriptManager.h"
#include "Libs/Swamp/include/SoundNode.h"
#include "Libs/Swamp/include/SwampSoundResource.h"
#include "Apps/Vince/core/Critter.h"
#include "Apps/Vince/core/CritterMain.h"
#include "Apps/Vince/core/CritterManager.h"
#include "Apps/Vince/scripts/Bayou/FanHurricane.h"

void* operator new(unsigned int size, const char* file, int line);

enum {
    MESSAGE_WHOSYOURDADDY = 0x7
};

// FUNCTION: USA 0x0002B465
// PROTOTYPE: PREVIEW 0x00419F89 identical
FanHurricaneMain::FanHurricaneMain(SwampSceneNode* node) : CritterMain(node), _loopSound(0)
{
    _animRun = g_swamp->GetAnimationManager().Load("fanHurricane_on");
    _runSpeed = 0.0f;
}

// FUNCTION: USA 0x0002B52B
// PROTOTYPE: PREVIEW 0x0041A04F identical
void FanHurricaneMain::Activate()
{
    GetCritter()->StartAnimation(_animRun, true, false);
    GetCritter()->SetAnimSpeed(0.0f);
    _loopSound = SoundManager::CreateSound("bhh_fbrun", SoundNode::LOOPED | SoundNode::USE3D, GetNode(), true);
    _loopSound->SetPitch(-2.0f);
    _loopSound->Play();
    SetState(STATE_ON);
    RegisterFrameTick();
}

// FUNCTION: USA 0x0002B5BB
// PROTOTYPE: PREVIEW 0x0041A0DF identical
void FanHurricaneMain::Message(SwampScript* source, int message, void* data)
{
    switch (message) {
    case MESSAGE_WHOSYOURDADDY:
        _switchName = source->_node->_Name;
        break;
    case MESSAGE_TURNOFF:
        SetState(STATE_OFF);
        pManager->Find(_switchName)->GetScript()->Message(this, 0x14, 0);
        break;
    case MESSAGE_QUERYON:
        *(bool*)data = _state == STATE_ON;
        break;
    }
    CritterMain::Message(source, message, data);
}

// FUNCTION: USA 0x0002B63D
// PROTOTYPE: PREVIEW 0x0041A161 identical
void FanHurricaneMain::FrameTick()
{
    float elapsed = g_swamp->GetInput().GetElapsedTime();
    switch (_state) {
    case STATE_OFF:
        if (_runSpeed > 0.0f) {
            _loopSound->SetPitch((_loopSound->GetPitch() - elapsed < -2.0f) ? -2.0f : _loopSound->GetPitch() - elapsed);
            if ((_runSpeed -= elapsed) <= 0.0f) {
                _runSpeed = 0.0f;
                GetCritter()->StartAnimation(ResourceHandle<AnimationResource>(), false, false);
                UnRegisterFrameTick();
                _loopSound->Invalidate();
                _loopSound = 0;
            }
            GetCritter()->SetAnimSpeed(_runSpeed);
        }
        break;
    case STATE_ON:
        if (_runSpeed < 1.0f) {
            _runSpeed += elapsed;
            if (_runSpeed >= 1.0f) {
                _runSpeed = 1.0f;
                pManager->Find("hannah")->GetScript()->Message(this, MESSAGE_TURNOFF, 0);
            }
            GetCritter()->SetAnimSpeed(_runSpeed);
        }
        _loopSound->SetPitch((elapsed + _loopSound->GetPitch() > -1.0f) ? -1.0f : elapsed + _loopSound->GetPitch());
        break;
    }
}

// FUNCTION: USA 0x0002B7CD
// PROTOTYPE: PREVIEW 0x0041A2F1 identical
SwampScript* FanHurricaneMain::creationFunc(SwampSceneNode* node)
{
    // !FAKE: retail string literal; __FILE__/__LINE__ text; the original passes its build's __FILE__/__LINE__ (header path), ours differs
    return new("d:\\beep\\apps\\vince\\scripts\\bayou\\hurricanehanna\\FanHurricane.h", 6) FanHurricaneMain(node);
}

// FUNCTION: USA 0x0002B7F4
FanHurricaneMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("FanHurricaneMain", creationFunc);
}
