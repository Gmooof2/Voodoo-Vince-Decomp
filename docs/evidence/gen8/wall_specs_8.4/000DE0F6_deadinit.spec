# 8.4 T11.c3, 0x000DE0F6 GetPlaneEquation, lever deadinit (free sibling probe): dead7 analogue, v2 named and dead-initialised before v1, member stores after
{
    "base": [],
    "dead2": [("Vector3 v1(c.x - a.x, c.y - a.y, c.z - a.z);",
               "Vector3 v2(0.0f, 0.0f, 0.0f); Vector3 v1(c.x - a.x, c.y - a.y, c.z - a.z);"),
              ("const Vector3& v2 = Vector3(b.x - a.x, b.y - a.y, b.z - a.z);",
               "v2.x = b.x - a.x; v2.y = b.y - a.y; v2.z = b.z - a.z;")],
}
