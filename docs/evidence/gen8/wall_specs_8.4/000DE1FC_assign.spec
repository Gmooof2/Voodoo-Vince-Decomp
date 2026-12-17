# 8.4 T11.c2: 0x000DE1FC TransformPlane, assign lever (initialised normal1 split; PDB puts normal1 on normalPt1's slot)
{
    "base": [],
    "assign": [(
        '    Vector3 normal1 = Normalize(Vector3(q->x - p->x, q->y - p->y, q->z - p->z));',
        '    Vector3 normal1; // !FAKE: assigned, not initialised\n'
        '    normal1 = Normalize(Vector3(q->x - p->x, q->y - p->y, q->z - p->z));')],
}
