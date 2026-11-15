// HEADER: named for PDB class Globals; no file recorded
// Partial: declares only what matched units use so far.
#ifndef GLOBALS_H
#define GLOBALS_H

class Globals { // NAME: proto-pdb:default.pdb
public:
    char field_0[0x6C];                // 0x00
    float _whammyFrozenEffectDuration; // 0x6C
    float _whammyProjectileSpeed;      // 0x70
    float _whammyProjectileDelay;      // 0x74
};
extern Globals gSettings; // NAME: proto-pdb:default.pdb

#endif
