// HEADER: named for PDB class SwampInput; no file recorded
// Partial: declares only what matched units use so far.
// The PDB's file list names libs\swamp\include\swampinput.h; no proc is attributed to it.
#ifndef SWAMPINPUT_H
#define SWAMPINPUT_H

#include "include/decomp.h"

class SwampInput { // NAME: proto-pdb:default.pdb
public:
    float GetElapsedTime() const { return _elapsed; }

    float _elapsed;                    // 0x00
    char field_4[0x120 - 0x4];         // 0x04 (not reached)
};
DECOMP_SIZE_ASSERT(SwampInput, 0x120);

#endif
