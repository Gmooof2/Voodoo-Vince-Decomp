# 8.4 T11.c3, 0x000DE0F6 GetPlaneEquation, lever scalar (free sibling probe): scalar stand-ins for v1 = c - a, v2 kept (Fable transfer)
{
    "base": [],
    "s1v1": [("Vector3 v1(c.x - a.x, c.y - a.y, c.z - a.z);",
              "float v3 = c.x - a.x; float v4 = c.y - a.y; float v5 = c.z - a.z;"),
             ("Vector3 normal = Normalize(Vector3(v2.y * v1.z - v2.z * v1.y, v2.z * v1.x - v2.x * v1.z, v2.x * v1.y - v2.y * v1.x));",
              "Vector3 normal = Normalize(Vector3(v2.y * v5 - v2.z * v4, v2.z * v3 - v2.x * v5, v2.x * v4 - v2.y * v3));")],
}
