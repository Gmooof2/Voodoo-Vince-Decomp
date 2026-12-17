# 8.4 T11.c2: 0x000DE1FC TransformPlane, shared lever (assigned local for the by-ref Normalize argument, normalPt1's last read)
{
    "base": [],
    "shared": [(
        '    Vector3 normal1 = Normalize(Vector3(q->x - p->x, q->y - p->y, q->z - p->z));',
        '    Vector3 v2; // !FAKE: assigned, not initialised: holds the Normalize argument\n'
        '    v2 = Vector3(q->x - p->x, q->y - p->y, q->z - p->z);\n'
        '    Vector3 normal1 = Normalize(v2);')],
}
