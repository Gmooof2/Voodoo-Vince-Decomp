// NAMES: proto-pdb:default.pdb
#include <math.h>
#include "include/decomp.h"
#include "Libs/SwampShared/SwampVector.h"
#include "Libs/SwampShared/Matrix.h"

float FastReciprocalSquareRoot(float val);

// FUNCTION: USA 0x000DC598
// PROTOTYPE: PREVIEW 0x004C7AD0 identical
void Quaternion::Apply(const Vector3& vv, Vector3& result) const
{
    // !FAKE: c1xx front end; dummy locals; the PDB records no locals for the q*vv product (x87-held values)
    float v1 = -(v.x * vv.x + v.y * vv.y + v.z * vv.z);
    float v2 = w * vv.x + v.y * vv.z - v.z * vv.y;
    float v3 = w * vv.y - v.x * vv.z + v.z * vv.x;
    float v4 = w * vv.z + v.x * vv.y - v.y * vv.x;
    result.x = v2 * w - v1 * v.x - v3 * v.z + v4 * v.y;
    result.y = v2 * v.z - v1 * v.y + v3 * w - v4 * v.x;
    result.z = v3 * v.x - v1 * v.z - v2 * v.y + v4 * w;
}

// FUNCTION: USA 0x000DC651
// PROTOTYPE: PREVIEW 0x004C7B89 identical
void Quaternion::Matrix(struct Matrix& mtx) const
{
    // !FAKE: c1xx front end; dummy locals; the PDB records only the stack-held xy, wz, xz, yz, y2
    const float v1 = v.x * v.x;
    const float v2 = v.y * v.y;
    const float v3 = v.z * v.z;
    const float v4 = w * w;
    const float v5 = v.x * 2.0f;
    const float y2 = v.y * 2.0f;
    const float v6 = v.z * 2.0f;
    const float v7 = v5 * w;
    const float v8 = y2 * w;
    const float wz = v6 * w;
    const float xy = y2 * v.x;
    const float xz = v6 * v.x;
    const float yz = v6 * v.y;
    mtx.row[0].x = v4 + v1 - v2 - v3;
    mtx.row[0].y = xy + wz;
    mtx.row[0].z = xz - v8;
    mtx.row[0].w = 0.0f;
    mtx.row[1].x = xy - wz;
    mtx.row[1].y = v4 - v1 + v2 - v3;
    mtx.row[1].z = yz + v7;
    mtx.row[1].w = 0.0f;
    mtx.row[2].x = xz + v8;
    mtx.row[2].y = yz - v7;
    mtx.row[2].z = v4 - v1 - v2 + v3;
    mtx.row[2].w = 0.0f;
    mtx.row[3].x = 0.0f;
    mtx.row[3].y = 0.0f;
    mtx.row[3].z = 0.0f;
    mtx.row[3].w = v4 + v3 + v2 + v1;
}

// FUNCTION: USA 0x000DC73D
// PROTOTYPE: PREVIEW 0x004C7C75 identical
Quaternion& Quaternion::operator*=(const Quaternion& qp)
{
    // !FAKE: c2 x87 scheduling; dummy locals; v.Set(...) with ww first computes ww,z,y,x (match_one 73.81 -> 78.40 -> 100.0 with stores x,y,z,w)
    float v1 = w * qp.v.x + v.x * qp.w + v.y * qp.v.z - v.z * qp.v.y;
    float v2 = w * qp.v.y - v.x * qp.v.z + v.y * qp.w + v.z * qp.v.x;
    float v3 = w * qp.v.z + v.x * qp.v.y - v.y * qp.v.x + v.z * qp.w;
    float ww = w * qp.w - v.x * qp.v.x - v.y * qp.v.y - v.z * qp.v.z;
    v.x = v1;
    v.y = v2;
    v.z = v3;
    w = ww;
    return *this;
}

// FUNCTION: USA 0x000DC7CE
// PROTOTYPE: PREVIEW 0x004C8A33 identical
Vector4 Normalize(const Vector4& vec)
{
    // !FAKE: c2 register allocation; dummy local; scale held on the x87 stack across four products
    float v5 = FastReciprocalSquareRoot(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z + vec.w * vec.w);
    return Vector4(vec.x * v5, vec.y * v5, vec.z * v5, vec.w * v5);
}

// FUNCTION: USA 0x000DC99B
// PROTOTYPE: PREVIEW 0x004C7E75 identical
void Quaternion::Set(float xr, float yr, float zr)
{
    const float halfX = xr * 0.5f;
    const float halfY = yr * 0.5f;
    const float halfZ = zr * 0.5f;
    // !FAKE: c1xx front end; dummy locals; the PDB records no sin/cos locals (x87-held values)
    float v1 = sin(halfX), v2 = cos(halfX);
    float v3 = sin(halfY), v4 = cos(halfY);
    float v5 = sin(halfZ), v6 = cos(halfZ);
    v.x = v1 * (v6 * v4) - v2 * (v5 * v3);
    v.y = v1 * (v5 * v4) + v2 * (v6 * v3);
    v.z = v2 * (v5 * v4) - v1 * (v6 * v3);
    w = v2 * (v6 * v4) + v1 * (v5 * v3);
}

// FUNCTION: USA 0x000DCBB1
Quaternion Slerp(const Quaternion& qstart, const Quaternion& qend, float alpha)
{
    Quaternion q;
    float cosOmega = qstart.v.x * qend.v.x + qstart.v.z * qend.v.z + qstart.v.y * qend.v.y + qend.w * qstart.w;
    if (cosOmega < 0.0f) {
        cosOmega = -cosOmega;
        q.v = Vector3(-qend.v.x, -qend.v.y, -qend.v.z);
        q.w = -qend.w;
    } else {
        q = qend;
    }
    // !FAKE: c1xx front end; stand-in locals v1, v2, v3 (the PDB records only cosOmega, omega, q); v3 keeps sin(omega) on
    // the x87 stack under cl's reciprocal (fld1; fdiv st(1)), as retail (match_one 97.33 -> 100.0)
    float v1;
    float v2;
    if (1.0 - cosOmega > 1e-7f) {
        float omega = acos(cosOmega);
        float v3 = sin(omega);
        v1 = sin((1.0f - alpha) * omega) / v3;
        v2 = sin(omega * alpha) / v3;
    } else {
        v1 = 1.0f - alpha;
        v2 = alpha;
    }
    return Quaternion(v1 * qstart.v.x + q.v.x * v2, v1 * qstart.v.y + q.v.y * v2, v1 * qstart.v.z + q.v.z * v2,
                      q.w * v2 + v1 * qstart.w);
}

// FUNCTION: USA 0x000DCCD2
// PROTOTYPE: PREVIEW 0x004C802F identical
void Quaternion::Set(const Vector3& axis, float angle)
{
    const float halfangle = angle * 0.5f;
    v = axis;
    v.Normalize();
    v.x *= sin(halfangle);
    v.y *= sin(halfangle);
    v.z *= sin(halfangle);
    w = cos(halfangle);
}
