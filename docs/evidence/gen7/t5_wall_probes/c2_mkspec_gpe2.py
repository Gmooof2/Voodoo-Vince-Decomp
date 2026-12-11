# GetPlaneEquation tail forms on top of the barred __forceinline cross (T5.c2 scratch, evidence)
import ast, sys
base = ast.literal_eval(open(sys.argv[1]).read())["FIe"]  # argv[1]: spec from c2_mkspec_gpe.py
out = sys.argv[2]
tail = ("    Vector4 equation(normal);\n    equation.w = -(normal.z * a.z + normal.x * a.x + normal.y * a.y);\n    return equation;\n")
dot = "-(normal.z * a.z + normal.x * a.x + normal.y * a.y)"
forms = {
 "t_dfirst": "    float d = %s;\n    Vector4 equation(normal);\n    equation.w = d;\n    return equation;\n" % dot,
 "t_4arg": "    Vector4 equation(normal.x, normal.y, normal.z, %s);\n    return equation;\n" % dot,
 "t_ret4": "    return Vector4(normal.x, normal.y, normal.z, %s);\n" % dot,
 "t_copy": "    Vector4 equation = normal;\n    equation.w = %s;\n    return equation;\n" % dot,
 "t_cref": None,
 "t_wfirst": "    Vector4 equation(normal);\n    float d = %s;\n    equation.w = d;\n    return equation;\n" % dot,
}
spec = {}
for k, t in forms.items():
    if t is None:
        spec[k] = base + [("    Vector3 normal = Normalize(", "    const Vector3& normal = Normalize(")]
    else:
        spec[k] = base + [(tail, t)]
open(out, "w").write(repr(spec))
