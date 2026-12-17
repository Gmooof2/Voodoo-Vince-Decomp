# 8.4 T11.c3, 0x000DE552 Frustum::TrimFrustum, lever scalar: scalar stand-ins for v6's components (Fable L1 s1-s4)
{
    "base": [],
    # s1: v6 -> v8, v9, v10; v7 stays a struct
    "s1": [("Vector3 v6(projPt.x - camPos.x, projPt.y - camPos.y, projPt.z - camPos.z);",
            "float v8 = projPt.x - camPos.x; float v9 = projPt.y - camPos.y; float v10 = projPt.z - camPos.z;"),
           ("Vector3 rotVec(v7.y * v6.z - v6.y * v7.z, v6.x * v7.z - v6.z * v7.x, v7.x * v6.y - v6.x * v7.y);",
            "Vector3 rotVec(v7.y * v10 - v9 * v7.z, v8 * v7.z - v10 * v7.x, v7.x * v9 - v8 * v7.y);")],
    # s2: s1 with C0399 dead initialisers on the scalars before v3
    "s2": [("Vector3 v3 = _Plane[v2];",
            "float v8 = 0.0f, v9 = 0.0f, v10 = 0.0f; Vector3 v3 = _Plane[v2];"),
           ("Vector3 v6(projPt.x - camPos.x, projPt.y - camPos.y, projPt.z - camPos.z);",
            "v8 = projPt.x - camPos.x; v9 = projPt.y - camPos.y; v10 = projPt.z - camPos.z;"),
           ("Vector3 rotVec(v7.y * v6.z - v6.y * v7.z, v6.x * v7.z - v6.z * v7.x, v7.x * v6.y - v6.x * v7.y);",
            "Vector3 rotVec(v7.y * v10 - v9 * v7.z, v8 * v7.z - v10 * v7.x, v7.x * v9 - v8 * v7.y);")],
    # s3: s1 plus a scalar v11 for v7.x
    "s3": [("Vector3 v6(projPt.x - camPos.x, projPt.y - camPos.y, projPt.z - camPos.z);",
            "float v8 = projPt.x - camPos.x; float v9 = projPt.y - camPos.y; float v10 = projPt.z - camPos.z;"),
           ("Vector3 v7(pts[v1].x - camPos.x, pts[v1].y - camPos.y, pts[v1].z - camPos.z);",
            "float v11 = pts[v1].x - camPos.x; Vector3 v7(v11, pts[v1].y - camPos.y, pts[v1].z - camPos.z);"),
           ("Vector3 rotVec(v7.y * v6.z - v6.y * v7.z, v6.x * v7.z - v6.z * v7.x, v7.x * v6.y - v6.x * v7.y);",
            "Vector3 rotVec(v7.y * v10 - v9 * v7.z, v8 * v7.z - v10 * v7.x, v7.x * v9 - v8 * v7.y);")],
    # s4: s1 with the textbook cross order
    "s4": [("Vector3 v6(projPt.x - camPos.x, projPt.y - camPos.y, projPt.z - camPos.z);",
            "float v8 = projPt.x - camPos.x; float v9 = projPt.y - camPos.y; float v10 = projPt.z - camPos.z;"),
           ("Vector3 rotVec(v7.y * v6.z - v6.y * v7.z, v6.x * v7.z - v6.z * v7.x, v7.x * v6.y - v6.x * v7.y);",
            "Vector3 rotVec(v7.y * v10 - v7.z * v9, v7.z * v8 - v7.x * v10, v7.x * v9 - v7.y * v8);")],
}
