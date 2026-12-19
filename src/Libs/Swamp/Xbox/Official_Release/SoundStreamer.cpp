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

class DiskQueue { // NAME: proto-pdb:default.pdb
public:
    void CancelRequest(unsigned int* resultLoc);

    char field_0[0x7C];                // 0x00
};

// Retail layout: DiskQueue shrank 0x84 -> 0x7C, so _dvdQueue sits at 0x7C (proto 0x84), as MoviePlayer.cpp.
class DiskArbitrator { // NAME: proto-pdb:default.pdb
public:
    DiskQueue _hardDriveQueue;         // 0x00
    DiskQueue _dvdQueue;               // 0x7C
};

// FUNCTION: USA 0x000D8BBC
// PROTOTYPE: PREVIEW 0x004C4143 identical
template void RELEASE<IDirectSoundStream>(IDirectSoundStream*&);

// FUNCTION: USA 0x000D8BD2
long __stdcall IDirectSoundStream::SetPosition(float x, float y, float z, unsigned long dwApply)
{
    return IDirectSoundStream_SetPosition(this, x, y, z, dwApply);
}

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

// FUNCTION: USA 0x000D8C2D
#ifdef NON_MATCHING
// best: match_one objdiff 100.0, bytes provisional (masked 1): va_dis obj no difference (T7.c1)
// need: sized pin _IDirectSoundStream_SetVolume@8 at 0x00179AD0 (symbols.txt has only ghidra's undecorated name; as _IDirectSoundStream_Pause@8)
void SoundStreamer::SetVolume(float vol)
{
    if (_stream) {
        long v1 = -10000;
        float v0;
        if (_flags & MUSIC_OVERLAY)
            v0 = g_swamp->_soundManager->GetMusicOverlayVolume();
        else if (_flags & OVERLAY)
            v0 = g_swamp->_soundManager->GetOverlayVolume();
        else if (_flags & CINEMATIC)
            v0 = g_swamp->_soundManager->GetCinematicVolume();
        else
            v0 = g_swamp->_soundManager->GetMusicVolume();
        if (vol > 0.0f && v0 > 0.0f)
            v1 = (long)((1.0f - v0 * vol) * -3000.0f);
        IDirectSoundStream_SetVolume(_stream, v1);
    }
    _volume = vol;
}
#endif

// FUNCTION: USA 0x000D8CD4
// PROTOTYPE: PREVIEW 0x004C42D0 identical
void SoundStreamer::UpdatePosition()
{
    if (_stream && (_flags & USE3D) && _node) {
        Vector3 pos = _node->GetWorldPosition();
        _stream->SetPosition(pos.x, pos.y, pos.z, 1);
    }
}

// FUNCTION: USA 0x000D8D1D
void SoundStreamer::CancelRequests()
{
    _reqSize = 0;
    _reqDiff = 0;
    // !FAKE: c2 register allocation; local; retail hoists the queue into ebx before the first CancelRequest (as
    // MoviePlayer::Stop); the proto PDB lists no such local
    // Stands in for: g_swamp->_diskArbitrator->_dvdQueue at each CancelRequest
    DiskQueue& queue = g_swamp->_diskArbitrator->_dvdQueue;
    if (_loadStateEx == 1)
        queue.CancelRequest(&_loadStateEx);
    _loadStateEx = 0x17;
    for (unsigned int i = 0; i < field_138; i++) { // 0x138
        if (_loadState[i] == 1)
            queue.CancelRequest(&_loadState[i]);
        _loadState[i] = 0x17;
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
