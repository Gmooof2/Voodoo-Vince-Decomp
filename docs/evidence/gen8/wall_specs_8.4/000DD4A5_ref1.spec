# 8.4 T11.c3, 0x000DD4A5 Matrix::AffineMultiply, lever ref1 (free sibling probe): one root reference-bound, this->row[0] in block 0 only
{
    "base": [],
    "refr0": [("Vector4& d = result.row[0];",
               "Vector4& d = result.row[0]; const Vector4& r = row[0];"),
              ("float v1 = row[0].x * m.row[0].x + row[0].y * m.row[1].x + row[0].z * m.row[2].x;",
               "float v1 = r.x * m.row[0].x + r.y * m.row[1].x + r.z * m.row[2].x;"),
              ("float v2 = row[0].x * m.row[0].y + row[0].y * m.row[1].y + row[0].z * m.row[2].y;",
               "float v2 = r.x * m.row[0].y + r.y * m.row[1].y + r.z * m.row[2].y;"),
              ("float v3 = row[0].x * m.row[0].z + row[0].y * m.row[1].z + row[0].z * m.row[2].z;",
               "float v3 = r.x * m.row[0].z + r.y * m.row[1].z + r.z * m.row[2].z;")],
}
