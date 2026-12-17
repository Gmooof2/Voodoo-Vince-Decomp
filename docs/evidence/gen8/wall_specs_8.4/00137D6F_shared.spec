# 8.4 T11.c2: 0x00137D6F DebugCam::Update, shared lever (assigned local for the by-ref temp in v9's last-read statement)
{
    "base": [],
    "shared": [(
        '                    const Vector3& v10 = Vector3(move.u * v9.x, move.u * v9.y, move.u * v9.z);',
        '                    Vector3 v10; // !FAKE: assigned, not initialised\n'
        '                    v10 = Vector3(move.u * v9.x, move.u * v9.y, move.u * v9.z);')],
}
