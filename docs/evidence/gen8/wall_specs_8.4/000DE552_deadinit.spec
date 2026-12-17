# 8.4 T11.c3, 0x000DE552 Frustum::TrimFrustum, lever deadinit: C0399 dead initialiser on v7 (Opus L2 c0, d1, d2)
{
    "base": [],
    # c0 control: v7 by member stores
    "mstore": [("Vector3 v7(pts[v1].x - camPos.x, pts[v1].y - camPos.y, pts[v1].z - camPos.z);",
                "Vector3 v7; v7.x = pts[v1].x - camPos.x; v7.y = pts[v1].y - camPos.y; v7.z = pts[v1].z - camPos.z;")],
    # d1: whole-vector dead init of v7 before v6, member stores after
    "dead7": [("Vector3 v6(projPt.x - camPos.x, projPt.y - camPos.y, projPt.z - camPos.z);",
               "Vector3 v7(0.0f, 0.0f, 0.0f); Vector3 v6(projPt.x - camPos.x, projPt.y - camPos.y, projPt.z - camPos.z);"),
              ("Vector3 v7(pts[v1].x - camPos.x, pts[v1].y - camPos.y, pts[v1].z - camPos.z);",
               "v7.x = pts[v1].x - camPos.x; v7.y = pts[v1].y - camPos.y; v7.z = pts[v1].z - camPos.z;")],
    # d2: as d1 with only v7.y dead-initialised
    "dead7y": [("Vector3 v6(projPt.x - camPos.x, projPt.y - camPos.y, projPt.z - camPos.z);",
                "Vector3 v7; v7.y = 0.0f; Vector3 v6(projPt.x - camPos.x, projPt.y - camPos.y, projPt.z - camPos.z);"),
               ("Vector3 v7(pts[v1].x - camPos.x, pts[v1].y - camPos.y, pts[v1].z - camPos.z);",
                "v7.x = pts[v1].x - camPos.x; v7.y = pts[v1].y - camPos.y; v7.z = pts[v1].z - camPos.z;")],
}
