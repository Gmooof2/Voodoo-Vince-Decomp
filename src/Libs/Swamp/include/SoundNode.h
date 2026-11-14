// HEADER: named for PDB class SoundNode; no file recorded
// Partial: declares only what matched units use so far.
#ifndef SOUNDNODE_H
#define SOUNDNODE_H

#include "Libs/Swamp/include/SwampSceneNode.h"

class SoundNode : public SwampSceneNode { // NAME: proto-pdb:default.pdb
public:
    enum { // NAME: proto-pdb:default.pdb
        LOOPED = 0x1,
        USE3D = 0x8
    };

    virtual void Invalidate();
    void Play();
    void Stop();
    void SetPitch(float pitch);
    float GetPitch() const { return _pitch; }

    char field_A4[0xB4 - 0xA4];        // 0xA4 (_active .. _volume; not reached)
    float _pitch;                      // 0xB4
    char field_B8[0xD0 - 0xB8];        // 0xB8 (_minDist .. _owner; not reached)
};
DECOMP_SIZE_ASSERT(SoundNode, 0xD0);

#endif
