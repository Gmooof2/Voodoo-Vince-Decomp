# 8.4 T11.c3, 0x000DF5B7 BSPnode::PointInTriangle, lever scalar (free sibling probe): first block's v3 as scalars v7..v9
{
    "base": [],
    "s3": [("Vector3 v3(spokes[0].y * v4.z - spokes[0].z * v4.y,",
            "float v7 = spokes[0].y * v4.z - spokes[0].z * v4.y;"),
           ("spokes[0].z * v4.x - spokes[0].x * v4.z,",
            "float v8 = spokes[0].z * v4.x - spokes[0].x * v4.z;"),
           ("spokes[0].x * v4.y - spokes[0].y * v4.x);",
            "float v9 = spokes[0].x * v4.y - spokes[0].y * v4.x;"),
           ("float v6 = (v3.x * dir.x + v3.y * dir.y) + v3.z * dir.z;",
            "float v6 = (v7 * dir.x + v8 * dir.y) + v9 * dir.z;")],
}
