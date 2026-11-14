// HEADER: proto-pdb:default.pdb file libs\swamp\include\swampd3d.h
// Partial: declares only what matched units use so far.
#ifndef SWAMPD3D_H
#define SWAMPD3D_H

template <class T>
void RELEASE(T*& obj) // NAME: proto-pdb:default.pdb
{
    if (obj) {
        obj->Release();
        obj = 0;
    }
}

#endif
