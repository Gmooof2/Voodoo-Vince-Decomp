# 8.4 T11.c2: 0x00029B3D WindyBits::Render, reuse lever (viewproj itself receives the product: one symbol for v0 and viewproj)
{
    "base": [],
    "reuse": [
        ('        Matrix v0;\n        view.Multiply(proj, v0);\n        Matrix viewproj = v0;',
         '        Matrix viewproj; // !FAKE: viewproj reused for the by-value product\n        view.Multiply(proj, viewproj);')],
}
