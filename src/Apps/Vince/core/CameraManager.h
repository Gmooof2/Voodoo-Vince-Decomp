// HEADER: proto-pdb:default.pdb file apps\vince\core\cameramanager.h
// Partial: declares only what matched units use so far.
#ifndef CAMERAMANAGER_H
#define CAMERAMANAGER_H

#include "Libs/SwampShared/SwampString.h"
#include "Apps/Vince/core/GameCam.h"

class CameraManager { // NAME: proto-pdb:default.pdb
public:
    GameCam* Find(const SwampString& s) const;
    GameCam* GetCurCam() const { return Find(_curCamName); }

    char field_0[0xC];                 // 0x00 (not reached)
    SwampString _curCamName;           // 0x0C
};
extern CameraManager* g_CameraManager; // NAME: proto-pdb:default.pdb

#endif
