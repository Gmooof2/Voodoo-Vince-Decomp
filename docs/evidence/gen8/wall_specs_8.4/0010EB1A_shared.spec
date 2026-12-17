# 8.4 T11.c2: 0x0010EB1A CarriedObjectMain::Message, shared lever (assigned local for the by-ref copy temp in v2's last-read statement)
{
    "base": [],
    "shared": [(
        '            const Vector3* v3 = &Vector3(v2);',
        '            Vector3 v12; // !FAKE: assigned, not initialised: holds the copy of v2\n'
        '            v12 = v2;\n'
        '            const Vector3* v3 = &v12;')],
}
