# 8.4 T11.c3, 0x000DF5B7 BSPnode::PointInTriangle, lever deadinit (free sibling probe): first block's v3 dead-initialised before v4, member stores
{
    "base": [],
    "dead3": [("const Vector3& v4 = spokes[1];",
               "Vector3 v3(0.0f, 0.0f, 0.0f); const Vector3& v4 = spokes[1];"),
              ("Vector3 v3(spokes[0].y * v4.z - spokes[0].z * v4.y,",
               "v3.x = spokes[0].y * v4.z - spokes[0].z * v4.y;"),
              ("spokes[0].z * v4.x - spokes[0].x * v4.z,",
               "v3.y = spokes[0].z * v4.x - spokes[0].x * v4.z;"),
              ("spokes[0].x * v4.y - spokes[0].y * v4.x);",
               "v3.z = spokes[0].x * v4.y - spokes[0].y * v4.x;")],
}
