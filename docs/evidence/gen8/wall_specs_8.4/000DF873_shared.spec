# 8.4 T11.c2: 0x000DF873 BSPnode::SphereHitTag, shared lever (assigned local for the by-ref sum temp in v2's last-read statement)
{
    "base": [],
    "shared": [
        ('GetPlaneEquation(*v[v1], Vector3(v2.x + v[v1]->x, v2.y + v[v1]->y, v2.z + v[v1]->z),',
         'GetPlaneEquation(*v[v1], v12,'),
        ('            Vector3 v2 = v0;',
         '            Vector3 v12; // !FAKE: assigned, not initialised: holds the GetPlaneEquation argument\n'
         '            Vector3 v2 = v0;\n'
         '            v12 = Vector3(v2.x + v[v1]->x, v2.y + v[v1]->y, v2.z + v[v1]->z);')],
}
