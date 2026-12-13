// HEADER: named for PDB class Globals; no file recorded
// Partial: declares only what matched units use so far.
#ifndef GLOBALS_H
#define GLOBALS_H

class Globals { // NAME: proto-pdb:default.pdb
public:
    char field_0[0x38];                // 0x00
    float FOV;                         // 0x38
    char field_3C[0x6C - 0x3C];        // 0x3C
    float _whammyFrozenEffectDuration; // 0x6C
    float _whammyProjectileSpeed;      // 0x70
    float _whammyProjectileDelay;      // 0x74
    char field_78[0x80 - 0x78];        // 0x78
    float _whammyPctIncreaseFOV;       // 0x80
    float _whammyFOVChangeTime;        // 0x84
};
extern Globals gSettings; // NAME: proto-pdb:default.pdb

#endif
