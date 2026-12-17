# 8.4 T11.c3, 0x000DE552 Frustum::TrimFrustum, lever ref1: one-sided reference-bound stand-in (Opus L1 t1-t3, Fable L2 r1-r3)
{
    "base": [],
    # Opus t1 / Fable r1: bind v7 only
    "ref7": [("Vector3 v7(pts[v1].x - camPos.x, pts[v1].y - camPos.y, pts[v1].z - camPos.z);",
              "const Vector3& v7 = Vector3(pts[v1].x - camPos.x, pts[v1].y - camPos.y, pts[v1].z - camPos.z);")],
    # Opus t2 / Fable r2: bind v6 only
    "ref6": [("Vector3 v6(projPt.x - camPos.x, projPt.y - camPos.y, projPt.z - camPos.z);",
              "const Vector3& v6 = Vector3(projPt.x - camPos.x, projPt.y - camPos.y, projPt.z - camPos.z);")],
    # Opus t3: ref7 with p. in place of pts[v1].
    "ref7p": [("Vector3 v7(pts[v1].x - camPos.x, pts[v1].y - camPos.y, pts[v1].z - camPos.z);",
               "const Vector3& v7 = Vector3(p.x - camPos.x, p.y - camPos.y, p.z - camPos.z);")],
    # Fable r3: both bound, textbook cross order (a = v7, b = v6)
    "r3": [("Vector3 v6(projPt.x - camPos.x, projPt.y - camPos.y, projPt.z - camPos.z);",
            "const Vector3& v6 = Vector3(projPt.x - camPos.x, projPt.y - camPos.y, projPt.z - camPos.z);"),
           ("Vector3 v7(pts[v1].x - camPos.x, pts[v1].y - camPos.y, pts[v1].z - camPos.z);",
            "const Vector3& v7 = Vector3(pts[v1].x - camPos.x, pts[v1].y - camPos.y, pts[v1].z - camPos.z);"),
           ("Vector3 rotVec(v7.y * v6.z - v6.y * v7.z, v6.x * v7.z - v6.z * v7.x, v7.x * v6.y - v6.x * v7.y);",
            "Vector3 rotVec(v7.y * v6.z - v7.z * v6.y, v7.z * v6.x - v7.x * v6.z, v7.x * v6.y - v7.y * v6.x);")],
    # Opus t3 applied to r3 (r3 leaves only the loop rows): r3 with p. in place of pts[v1]. in v7
    "r3p": [("Vector3 v6(projPt.x - camPos.x, projPt.y - camPos.y, projPt.z - camPos.z);",
             "const Vector3& v6 = Vector3(projPt.x - camPos.x, projPt.y - camPos.y, projPt.z - camPos.z);"),
            ("Vector3 v7(pts[v1].x - camPos.x, pts[v1].y - camPos.y, pts[v1].z - camPos.z);",
             "const Vector3& v7 = Vector3(p.x - camPos.x, p.y - camPos.y, p.z - camPos.z);"),
            ("Vector3 rotVec(v7.y * v6.z - v6.y * v7.z, v6.x * v7.z - v6.z * v7.x, v7.x * v6.y - v6.x * v7.y);",
             "Vector3 rotVec(v7.y * v6.z - v7.z * v6.y, v7.z * v6.x - v7.x * v6.z, v7.x * v6.y - v7.y * v6.x);")],
}
