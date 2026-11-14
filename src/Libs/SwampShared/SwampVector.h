// HEADER: proto-pdb:default.pdb file libs\swampshared\swampvector.h
// Partial: declares only what matched units use so far.
#ifndef SWAMPVECTOR_H
#define SWAMPVECTOR_H

#include "include/decomp.h"

struct Vector3 { // NAME: proto-pdb:default.pdb
    Vector3() {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    void Normalize();
    void RotateJ(float r);
    float Length() const;

    float x;                          // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
};
DECOMP_SIZE_ASSERT(Vector3, 0xC);

struct Vector4 { // NAME: proto-pdb:default.pdb
    Vector4() {}
    Vector4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}

    float x;                           // 0x00
    float y;                           // 0x04
    float z;                           // 0x08
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Vector4, 0x10);

Vector4 Normalize(const Vector4& vec); // NAME: proto-pdb:default.pdb

// A rotation quaternion: v holds the vector part, w the scalar part. Set builds it from Euler angles (xr, yr, zr)
// or from an axis and an angle; Apply rotates a Vector3 by it; Matrix writes the same rotation into a Matrix.
struct Quaternion { // NAME: proto-pdb:default.pdb
    Quaternion() {}
    Quaternion(float x, float y, float z) { Set(x, y, z); }
    Quaternion(float x, float y, float z, float _w) : v(x, y, z), w(_w) {}
    void Set(float xr, float yr, float zr);
    void Set(const Vector3& axis, float angle);
    void Apply(const Vector3& vv, Vector3& result) const;
    void Matrix(struct Matrix& mtx) const;
    Quaternion& operator*=(const Quaternion& qp);

    Vector3 v;                         // 0x00
    float w;                           // 0x0C
};
DECOMP_SIZE_ASSERT(Quaternion, 0x10);

#endif
