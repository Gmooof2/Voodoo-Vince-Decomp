// HEADER: proto-pdb:default.pdb file apps\vince\core\vince.h
// Partial: declares only what matched units use so far.
#ifndef VINCE_H
#define VINCE_H

#include "Apps/Vince/core/Critter.h"

class Vince : public Critter { // NAME: proto-pdb:default.pdb
public:
    void SetWhammyReady(bool b);
    void ShowHairPins(bool show);
    void PlayHint(const SwampString& name, const SwampString& onscreentext);

    char field_2C8[0x2F5 - 0x2C8];     // 0x2C8 (not reached)
    bool _inputEnabled;                // 0x2F5 proto 0x2E5
    char field_2F6[0x344 - 0x2F6];     // 0x2F6 (not reached)
    float _invincibleTimer;            // 0x344 proto 0x330
    char field_348[0x448 - 0x348];     // 0x348 (not reached)
    bool _whammyReady;                 // 0x448 proto 0x434
};

// src proto-pdb:default.pdb VinceMain base VinceShared, not modelled; only its Messages enum is reached
class VinceMain { // NAME: proto-pdb:default.pdb
public:
    enum Messages { // NAME: proto-pdb:default.pdb
        MESSAGE_WHAMMY_CLEANUP = 0x1A
    };
};

#endif
