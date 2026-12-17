# 8.4 T11.c2: 0x00137D6F DebugCam::Update, reuse lever (v9 itself holds the scaled vector at its last read)
{
    "base": [],
    "reuse": [
        ('                    const Vector3& v10 = Vector3(move.u * v9.x, move.u * v9.y, move.u * v9.z);',
         '                    v9.x *= move.u; // !FAKE: v9 reused for the scaled vector\n'
         '                    v9.y *= move.u;\n                    v9.z *= move.u;'),
        ('                    delta += v10;', '                    delta += v9;')],
}
