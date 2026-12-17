# 8.4 T11.c2: 0x0010EB1A CarriedObjectMain::Message, assign lever (initialised dest split into declaration + assignment)
{
    "base": [],
    "assign": [
        ('            Vector3 dest = cr->HitSomething()', '            Vector3 dest; // !FAKE: assigned, not initialised\n            dest = cr->HitSomething()')],
}
