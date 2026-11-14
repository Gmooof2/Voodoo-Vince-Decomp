// NAMES: proto-pdb:default.pdb
#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"
#include "Libs/SwampShared/SwampVector.h"
#include "Libs/Swamp/include/Swamp.h"
#include "Libs/Swamp/include/SwampSceneNode.h"
#include "Libs/Swamp/include/SwampScript.h"
#include "Libs/Swamp/include/SwampSoundResource.h"
#include "Libs/Swamp/include/SwampD3D.h"
#include "Libs/Swamp/include/ResourceCache.h"
#include "Libs/Swamp/include/BundleWrapper.h"
#include "Libs/Swamp/include/SoundStreamer.h"
#include "Libs/BeepLib/include/BeepLib.h"

extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

// FUNCTION: USA 0x000D8BBC
// PROTOTYPE: PREVIEW 0x004C4143 identical
template void RELEASE<IDirectSoundStream>(IDirectSoundStream*&);

// FUNCTION: USA 0x000D8BD2
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes provisional (masked 1): callee _IDirectSoundStream_SetPosition@20 (proto-pdb public) has only the ghidra name IDirectSoundStream_SetPosition at 0x0017A28A in symbols.txt
// 5.4 T12.1.c12 precheck: relink `external _IDirectSoundStream_SetPosition@20 does not resolve by name` and matched_set
// add refuses `near-corr pin has no lane near row at 0x000D8BD2`; lift: pin 0x0017A28A (as _IDirectSoundStream_Pause@8)
long __stdcall IDirectSoundStream::SetPosition(float x, float y, float z, unsigned long dwApply)
{
    return IDirectSoundStream_SetPosition(this, x, y, z, dwApply);
}
#endif

// FUNCTION: USA 0x000D8BFB
// PROTOTYPE: PREVIEW 0x004C41F8 near-identical
void SoundStreamer::Pause()
{
    if (_playing && !_paused) {
        _paused = true;
        _active = false;
        _pauseTime = BeepLib::GetTime();
        if (_stream) {
            IDirectSoundStream_Pause(_stream, 1);
        }
    }
}

// FUNCTION: USA 0x000D8CD4
// PROTOTYPE: PREVIEW 0x004C42D0 identical
void SoundStreamer::UpdatePosition()
{
    if (_stream && (_flags & USE3D) && _node) {
        Vector3 pos = _node->GetWorldPosition();
        _stream->SetPosition(pos.x, pos.y, pos.z, 1);
    }
}

// callees/literals pinned 5.4 T25.c1
#ifdef NON_MATCHING
// 5.5 T7.c5 D115 (R518): callee ?Play@SoundStreamer@@QAEXXZ 0x000D9104 pin disabled; relink cannot resolve the call by name; leaves the matched set
// FUNCTION: USA 0x000D91A7
// PROTOTYPE: PREVIEW 0x004C4782 near-identical
void SoundStreamer::Stop()
{
    if (_stream) {
        IDirectSoundStream_FlushEx(_stream, 0, 1);
        if (_flags & NOTIFY) {
            // !FAKE: c2 register allocation; local; retail keeps _node in edi across both GetScript calls;
            // the proto PDB lists no such local
            SwampSceneNode* node = _node;
            if (node && node->GetScript()) {
                node->GetScript()->QueueSoundStreamerFinishedMessage(_name);
            }
        }
    }
    g_swamp->_soundManager->Stopped(this);
    if (_syncTarget) {
        if (_syncTarget->_file._fh) {
            _syncTarget->Play();
        }
        _syncPacket = 0xFFFFFFFF;
        _syncTarget = 0;
    }
    _active = false;
    _playing = false;
    _paused = false;
    _setpos = false;
    _fileLoc = 0;
    _dataLoc = 0;
    _dataLen = 0;
    _errors = 0;
    _nextPacket = 0;
    _reqPos = 0;
    memset(&_format, 0, sizeof(_format));
    _name = "";
    CancelRequests();
    _file.Close();
}
#endif

#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes provisional (masked 1)
// FUNCTION: USA 0x000D94AF
// PROTOTYPE: PREVIEW 0x004C4A67 near-identical
SoundStreamer::~SoundStreamer()
{
    unsigned long status;

    Stop();
    if (_stream) {
        do {
            DirectSoundDoWork();
            _stream->GetStatus(&status);
        } while (status & 0x10000);
        RELEASE(_stream);
    }
    if (_buffer) {
        BundleWrapper::GetMemoryPool().FreeHunk(_buffer);
        _buffer = 0;
    }
    --_streamerCount;
}
#endif

#ifdef NON_MATCHING
// 5.5 T7.c5 D115 (R518): callee ?Play@SoundStreamer@@QAEXXZ 0x000D9104 pin disabled; relink cannot resolve the call by name; leaves the matched set
// FUNCTION: USA 0x000D9519
// PROTOTYPE: PREVIEW 0x004C4ACE near-identical
bool SoundStreamer::Set(const SwampString& fname, unsigned int flags)
{
    unsigned long status;

    if (!_buffer) {
        return false;
    }
    Stop();
    if (_stream) {
        do {
            DirectSoundDoWork();
            _stream->GetStatus(&status);
        } while (status & 0x10000);
        RELEASE(_stream);
    }
    if (!_file.OpenForAsync(fname)) {
        return false;
    }
    _flags = flags;
    _name = BeepLib::StripExtension(BeepLib::StripPath(fname));
    if (flags & PLAYNOW) {
        Play();
    } else if (flags & PRELOAD) {
        _active = true;
    }
    return true;
}
#endif
