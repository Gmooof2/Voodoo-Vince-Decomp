# GetPlaneEquation forms (T5.c2 scratch; FI* are D117-barred evidence)
import sys
out = sys.argv[1]
anchor = "Vector3 Normalize(const Vector3&);\n"
def ops(kw):
    return (anchor + kw + " Vector3 operator-(const Vector3& l, const Vector3& r) { return Vector3(l.x - r.x, l.y - r.y, l.z - r.z); }\n"
            + kw + " Vector3 operator^(const Vector3& l, const Vector3& r) { return Vector3(l.y * r.z - l.z * r.y, l.z * r.x - l.x * r.z, l.x * r.y - l.y * r.x); }\n")
body_old = ("    Vector3 v1(c.x - a.x, c.y - a.y, c.z - a.z);\n"
            "    const Vector3& v2 = Vector3(b.x - a.x, b.y - a.y, b.z - a.z);\n"
            "    Vector3 normal = Normalize(Vector3(v2.y * v1.z - v2.z * v1.y, v2.z * v1.x - v2.x * v1.z, v2.x * v1.y - v2.y * v1.x));\n")
bodies = {
 "e": "    Vector3 normal = Normalize((b - a) ^ (c - a));\n",
 "n": "    Vector3 v1 = c - a;\n    Vector3 v2 = b - a;\n    Vector3 normal = Normalize(v2 ^ v1);\n",
 "r": "    const Vector3& v1 = c - a;\n    Vector3 normal = Normalize((b - a) ^ v1);\n",
}
spec = {}
for k, bd in bodies.items():
    spec["FI" + k] = [(anchor, ops("__forceinline")), (body_old, bd)]
    spec["IN" + k] = [(anchor, ops("inline")), (body_old, bd)]
open(out, "w").write(repr(spec))
