# CheckLineAgainstSphere forms (T5.c2 scratch; FI* D117-barred evidence, IN* free-operator F2 evidence)
import sys
out = sys.argv[1]
anchor = "struct Vector2 { // NAME: proto-pdb:default.pdb\n"
def ops(kw, mul=True, other=True):
    s = ""
    if other:
        s += kw + " Vector3 operator-(const Vector3& l, const Vector3& r) { return Vector3(l.x - r.x, l.y - r.y, l.z - r.z); }\n"
        s += kw + " Vector3 operator+(const Vector3& l, const Vector3& r) { return Vector3(l.x + r.x, l.y + r.y, l.z + r.z); }\n"
    if mul:
        s += kw + " Vector3 operator*(const Vector3& v, float s) { return Vector3(v.x * s, v.y * s, v.z * s); }\n"
    return [(anchor, s + "\n" + anchor)]
L = "    Vector3 lineDir(end.x - start.x, end.y - start.y, end.z - start.z);\n"
N = "        Vector3 normLineDir(lineDir.x * rcpLen, lineDir.y * rcpLen, lineDir.z * rcpLen);\n"
P = ("                Vector3 v0(pct * lineDir.x, pct * lineDir.y, pct * lineDir.z);\n"
     "                Vector3 projectedPos(v0.x + start.x, v0.y + start.y, v0.z + start.z);\n")
PN = ("                    Vector3 planeNormal = Normalize(Vector3(projectedPos.x - spherePos.x, projectedPos.y - spherePos.y,\n"
      "                                                            projectedPos.z - spherePos.z));\n")
T = ("                    Vector3 v1(planeNormal.x * sphereRadius, planeNormal.y * sphereRadius, planeNormal.z * sphereRadius);\n"
     "                    Vector3 touchPoint(v1.x + spherePos.x, v1.y + spherePos.y, v1.z + spherePos.z);\n")
full = [(L, "    Vector3 lineDir = end - start;\n"),
        (N, "        Vector3 normLineDir = lineDir * rcpLen;\n"),
        (P, "                Vector3 projectedPos = lineDir * pct + start;\n"),
        (PN, "                    Vector3 planeNormal = Normalize(projectedPos - spherePos);\n"),
        (T, "                    Vector3 touchPoint = planeNormal * sphereRadius + spherePos;\n")]
mulonly = [(N, "        Vector3 normLineDir = lineDir * rcpLen;\n"),
           (P, "                Vector3 v0 = lineDir * pct;\n                Vector3 projectedPos(v0.x + start.x, v0.y + start.y, v0.z + start.z);\n"),
           (T, "                    Vector3 v1 = planeNormal * sphereRadius;\n                    Vector3 touchPoint(v1.x + spherePos.x, v1.y + spherePos.y, v1.z + spherePos.z);\n")]
spec = {
 "FIall": ops("__forceinline") + full,
 "FImul": ops("__forceinline", other=False) + mulonly,
 "FImulN": ops("__forceinline", other=False) + mulonly[:1],
 "INall": ops("inline") + full,
 "INmul": ops("inline", other=False) + mulonly,
 # allowed hand: by-value copy of the scalar (what the inline parameter is)
 "Hcopy": [(N, "        float s = rcpLen;\n        Vector3 normLineDir(lineDir.x * s, lineDir.y * s, lineDir.z * s);\n"),
           (P, P.replace("pct * lineDir.x, pct * lineDir.y, pct * lineDir.z", "lineDir.x * pct, lineDir.y * pct, lineDir.z * pct"))],
 "Hord": [(P, P.replace("pct * lineDir.x, pct * lineDir.y, pct * lineDir.z", "lineDir.x * pct, lineDir.y * pct, lineDir.z * pct"))],
}
open(out, "w").write(repr(spec))
