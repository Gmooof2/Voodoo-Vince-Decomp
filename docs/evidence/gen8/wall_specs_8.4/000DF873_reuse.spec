# 8.4 T11.c2: 0x000DF873 BSPnode::SphereHitTag, reuse lever (v2 itself holds the sum: one symbol for local and temp)
{
    "base": [],
    "reuse": [
        ('GetPlaneEquation(*v[v1], Vector3(v2.x + v[v1]->x, v2.y + v[v1]->y, v2.z + v[v1]->z),',
         'GetPlaneEquation(*v[v1], v2,'),
        ('            Vector3 v2 = v0;',
         '            Vector3 v2 = v0; // !FAKE: v2 reused for the GetPlaneEquation argument\n'
         '            v2.x += v[v1]->x;\n            v2.y += v[v1]->y;\n            v2.z += v[v1]->z;')],
}
