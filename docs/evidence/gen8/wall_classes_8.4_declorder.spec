# 8.4 T10.c1 D8 stack-layout probe on 0x00029B3D WindyBits::Render (Hannah.cpp, probe_form --spec; probes only).
# decl_top: every if-block local declared at the block head, PDB locals in PDB (= source) order, then the stand-ins
#   v0, v1, v4, v3, v2 in source order; initializers become assignments at their old lines. renderer (a reference)
#   and camPos keep their initialized first two lines (they already open the block in PDB order).
# decl_rev: the same declarations in reverse order; camPos declared last at the head and assigned at its old line;
#   renderer stays bound at its own line (moving a reference moves its GetRenderer call, not just a slot).
# camPosUnit's 3-float construction becomes `camPosUnit = Vector3(...)` in both (a copy from a temporary).
# decl_rev_err: decl_rev + `#error T10 control` in the body: must fail to compile (the edited copy is compiled).
{
    "base": [],
    "decl_top": [
        ("        SwampRenderer& renderer = g_swamp->GetRenderer();\n",
         "        SwampRenderer& renderer = g_swamp->GetRenderer();\n"
         "        Matrix crapola;\n        Matrix view;\n        Matrix proj;\n        Vector4 offset;\n"
         "        Matrix viewproj;\n        Vector4 params;\n        Vector3 camPosUnit;\n"
         "        Matrix v0;\n        float v1;\n        float v4, v3, v2;\n"),
        ("        Matrix crapola;\n        Matrix view;\n        D3DDevice_GetTransform", "        D3DDevice_GetTransform"),
        ("        Matrix proj;\n        renderer.GetProjection", "        renderer.GetProjection"),
        ("        Vector4 offset;\n        // !FAKE", "        // !FAKE"),
        ("        Matrix v0;\n        view.Multiply", "        view.Multiply"),
        ("        Matrix viewproj = v0;", "        viewproj = v0;"),
        ("        float v1 = 1.0f /", "        v1 = 1.0f /"),
        ("        Vector4 params;\n        params.Set", "        params.Set"),
        ("        float v4 = camPos.z,", "        v4 = camPos.z,"),
        ("        Vector3 camPosUnit((float)", "        camPosUnit = Vector3((float)"),
    ],
    "decl_rev": [
        ("        Vector3 camPos = g_swamp->GetCamera()->GetWorldPosition();\n",
         "        float v2;\n        float v3;\n        float v4;\n        float v1;\n        Matrix v0;\n"
         "        Vector3 camPosUnit;\n        Vector4 params;\n        Matrix viewproj;\n        Vector4 offset;\n"
         "        Matrix proj;\n        Matrix view;\n        Matrix crapola;\n        Vector3 camPos;\n"
         "        camPos = g_swamp->GetCamera()->GetWorldPosition();\n"),
        ("        Matrix crapola;\n        Matrix view;\n        D3DDevice_GetTransform", "        D3DDevice_GetTransform"),
        ("        Matrix proj;\n        renderer.GetProjection", "        renderer.GetProjection"),
        ("        Vector4 offset;\n        // !FAKE", "        // !FAKE"),
        ("        Matrix v0;\n        view.Multiply", "        view.Multiply"),
        ("        Matrix viewproj = v0;", "        viewproj = v0;"),
        ("        float v1 = 1.0f /", "        v1 = 1.0f /"),
        ("        Vector4 params;\n        params.Set", "        params.Set"),
        ("        float v4 = camPos.z,", "        v4 = camPos.z,"),
        ("        Vector3 camPosUnit((float)", "        camPosUnit = Vector3((float)"),
    ],
    "decl_rev_err": [
        ("        Vector3 camPos = g_swamp->GetCamera()->GetWorldPosition();\n",
         "        float v2;\n        float v3;\n        float v4;\n        float v1;\n        Matrix v0;\n"
         "        Vector3 camPosUnit;\n        Vector4 params;\n        Matrix viewproj;\n        Vector4 offset;\n"
         "        Matrix proj;\n        Matrix view;\n        Matrix crapola;\n        Vector3 camPos;\n"
         "        camPos = g_swamp->GetCamera()->GetWorldPosition();\n"),
        ("        Matrix crapola;\n        Matrix view;\n        D3DDevice_GetTransform", "        D3DDevice_GetTransform"),
        ("        Matrix proj;\n        renderer.GetProjection", "        renderer.GetProjection"),
        ("        Vector4 offset;\n        // !FAKE", "        // !FAKE"),
        ("        Matrix v0;\n        view.Multiply", "        view.Multiply"),
        ("        Matrix viewproj = v0;", "        viewproj = v0;"),
        ("        float v1 = 1.0f /", "        v1 = 1.0f /"),
        ("        Vector4 params;\n        params.Set", "        params.Set"),
        ("        float v4 = camPos.z,", "        v4 = camPos.z,"),
        ("        Vector3 camPosUnit((float)", "        camPosUnit = Vector3((float)"),
        ("        renderer.SetEmptyTexture(3);\n", "#error T10 control\n        renderer.SetEmptyTexture(3);\n"),
    ],
}
