// HEADER: proto-pdb:default.pdb file libs\beeplib\include\beeplib.h
// Partial: declares only what matched units use so far.
#ifndef BEEPLIB_H
#define BEEPLIB_H

#include "Libs/SwampShared/SwampString.h"

namespace BeepLib { // NAME: proto-pdb:default.pdb
double GetTime();
SwampString StripPath(const SwampString& s);
SwampString StripExtension(const SwampString& s);
}

#endif
