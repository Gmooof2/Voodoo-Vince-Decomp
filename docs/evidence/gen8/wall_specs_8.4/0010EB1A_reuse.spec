# 8.4 T11.c2: 0x0010EB1A CarriedObjectMain::Message, reuse lever (v2 itself serves the copy temp: one symbol)
{
    "base": [],
    "reuse": [(
        '            const Vector3* v3 = &Vector3(v2);',
        '            const Vector3* v3 = &v2; // !FAKE: v2 reused for the copy temp')],
}
