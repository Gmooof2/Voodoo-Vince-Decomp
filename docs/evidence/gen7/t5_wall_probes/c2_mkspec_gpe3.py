# Vector4(const Vector3&) body-assignment form, hand and barred (T5.c2 scratch)
import ast, sys
fi = ast.literal_eval(open(sys.argv[1]).read())["FIe"]  # argv[1]: spec from c2_mkspec_gpe.py
out = sys.argv[2]
ct = ("    Vector4(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}\n", "    Vector4(const Vector3& v) { x = v.x; y = v.y; z = v.z; }\n")
ct2 = ("    Vector4(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}\n", "    Vector4(const Vector3& v) { *(Vector3*)this = v; }\n")
spec = {"H_ctb": [ct], "FI_ctb": fi + [ct], "H_ctc": [ct2], "FI_ctc": fi + [ct2]}
open(out, "w").write(repr(spec))
