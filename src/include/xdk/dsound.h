// HEADER: SDK stand-in; proto-pdb:default.pdb file c:\program files\microsoft xbox sdk\xbox\include\dsound.h
// NAMES: proto-pdb:default.pdb
// Partial: declares only what matched units use so far.
#ifndef XDK_DSOUND_H
#define XDK_DSOUND_H

struct IDirectSoundStream {
    virtual unsigned long __stdcall AddRef() = 0;                  // vtable+0x00
    virtual unsigned long __stdcall Release() = 0;                 // vtable+0x04
    virtual long __stdcall GetInfo(struct _XMEDIAINFO*) = 0;       // vtable+0x08 // src proto-pdb:default.pdb _XMEDIAINFO
    virtual long __stdcall GetStatus(unsigned long*) = 0;          // vtable+0x0C

    long __stdcall SetPosition(float x, float y, float z, unsigned long dwApply);
};

extern "C" long __stdcall IDirectSoundStream_SetPosition(IDirectSoundStream*, float, float, float, unsigned long);
extern "C" void __stdcall DirectSoundDoWork();
extern "C" long __stdcall IDirectSoundStream_Pause(IDirectSoundStream*, unsigned long);
extern "C" long __stdcall IDirectSoundStream_SetVolume(IDirectSoundStream*, long);
extern "C" long __stdcall IDirectSoundStream_FlushEx(IDirectSoundStream*, __int64, unsigned long);

#endif
