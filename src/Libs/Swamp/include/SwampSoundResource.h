// HEADER: proto-pdb:default.pdb file libs\swamp\include\swampsoundresource.h
// Partial: declares only what matched units use so far.
#ifndef SWAMPSOUNDRESOURCE_H
#define SWAMPSOUNDRESOURCE_H

#include "Libs/SwampShared/SwampString.h"
#include "Libs/Swamp/include/SwampSceneNode.h"
#include "Libs/Swamp/include/SoundNode.h"

class SoundStreamer; // NAME: proto-pdb:default.pdb

class SoundManager { // NAME: proto-pdb:default.pdb
public:
    static SoundNode* CreateSound(const SwampString& name, unsigned int flags, SwampSceneNode* parent, bool bAttach);
    // Retail bodies (as SoundNode.cpp's SoundManager): proto getters are out of line with a _mute test; retail
    // reads 0x7C/0x84 (proto PDB names differ by version: field_<off>).
    float GetMusicVolume() const { return field_7C * _musicVolume; }
    float GetCinematicVolume() const { return _cinematicVolume; }
    float GetOverlayVolume() const { return field_84 * _soundVolume; }
    float GetMusicOverlayVolume() const { return field_84 * _musicVolume; }

    char field_0[0x64];                // 0x00
    float _soundVolume;                // 0x64
    float _musicVolume;                // 0x68
    float _cinematicVolume;            // 0x6C
    char field_70[0x7C - 0x70];        // 0x70
    float field_7C;                    // 0x7C
    char field_80[0x4];                // 0x80
    float field_84;                    // 0x84

private:
    void Stopped(SoundStreamer* obj);
    friend class SoundStreamer;
};

#endif
