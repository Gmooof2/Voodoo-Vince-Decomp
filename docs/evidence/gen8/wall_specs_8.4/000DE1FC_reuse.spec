# 8.4 T11.c2: 0x000DE1FC TransformPlane, reuse lever (normalPt1 itself holds the difference at its last read)
{
    "base": [],
    "reuse": [(
        '    Vector3 normal1 = Normalize(Vector3(q->x - p->x, q->y - p->y, q->z - p->z));',
        '    normalPt1 = Vector3(q->x - p->x, q->y - p->y, q->z - p->z); // !FAKE: normalPt1 reused for the Normalize argument\n'
        '    Vector3 normal1 = Normalize(normalPt1);')],
}
