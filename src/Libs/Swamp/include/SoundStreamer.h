// HEADER: named for PDB class SoundStreamer; no file recorded
// NAMES: proto-pdb:default.pdb
// Partial: declares only what matched units use so far.
#ifndef SOUNDSTREAMER_H
#define SOUNDSTREAMER_H

#include "include/decomp.h"
#include "Libs/SwampShared/SwampString.h"
#include "Libs/BeepLib/include/BeepFile.h"
#include "include/xdk/dsound.h"
#include "include/xdk/tWAVEFORMATEX.h"

class SwampSceneNode;

// Holds an IDirectSoundStream (_stream) and a BeepFile (_file). Set and ~SoundStreamer stop the sound, wait until the
// stream's status loses bit 0x10000 and release it; Stop also starts _syncTarget when that streamer's file is open.
class SoundStreamer {
public:
    enum {
        LOOPED = 0x1,
        PLAYNOW = 0x4,
        USE3D = 0x8,
        NOTIFY = 0x20,
        PRELOAD = 0x40,
        MUSIC_OVERLAY = 0x100,
        OVERLAY = 0x200,
        CINEMATIC = 0x400,
        NOAUTOPAUSE = 0x1000,
        DEFAULT_FLAGS = 0x1004
    };

    ~SoundStreamer();
    bool Set(const SwampString& fname, unsigned int flags);
    void Play();
    void Pause();
    void Stop();
    void SetVolume(float vol);
    void UpdatePosition();

    static int _streamerCount;

    IDirectSoundStream* _stream;       // 0x00
    void* _buffer;                     // 0x04
    bool _active;                      // 0x08
    bool _playing;                     // 0x09
    bool _paused;                      // 0x0A
    bool _setpos;                      // 0x0B
    unsigned int _flags;               // 0x0C
    float _volume;                     // 0x10
    unsigned int _fileLoc;             // 0x14
    unsigned int _dataLoc;             // 0x18
    unsigned int _dataLen;             // 0x1C
    unsigned int _errors;              // 0x20
    unsigned int _reqSize;             // 0x24
    unsigned int _reqDiff;             // 0x28
    unsigned int _nextPacket;          // 0x2C
    unsigned int _reqPos;              // 0x30
    SwampSceneNode* _node;             // 0x34
    unsigned int _loadStateEx;         // 0x38
    unsigned int _loadState[8];        // 0x3C
    char field_5C[0xDC - 0x5C];        // 0x5C
    BeepFile _file;                    // 0xDC
    SwampString _name;                 // 0xFC
    tWAVEFORMATEX _format;             // 0x118
    float _pauseTime;                  // 0x12C
    SoundStreamer* _syncTarget;        // 0x130
    unsigned int _syncPacket;          // 0x134
    // retail CancelRequests' _loadState loop bound; no PDB member
    unsigned int field_138;            // 0x138
private:
    void CancelRequests();
};
// Retail layout: the PDB record (0xC0) with its six packet fields 8 entries long (_file at 0xDC, read by Pause and
// UpdatePosition); CancelRequests reads 0x138, so at least 0x13C (was 0x138).
DECOMP_SIZE_ASSERT(SoundStreamer, 0x13C);

#endif
