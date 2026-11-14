// HEADER: named for PDB class BeepFile; no file recorded
// Partial: declares only what matched units use so far.
#ifndef BEEPFILE_H
#define BEEPFILE_H

#include "../../SwampShared/SwampString.h"

struct FileHandler; // NAME: proto-pdb:default.pdb

class BeepFile { // NAME: proto-pdb:default.pdb
public:
    ~BeepFile();
    bool OpenForAsync(const SwampString& filename);
    void Close();

    FileHandler* _fh;                  // 0x00
    char field_4[0x20 - 0x4];          // 0x04
};

#endif
