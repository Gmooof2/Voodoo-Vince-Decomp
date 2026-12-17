# 8.4 T11.c3, 0x000DD4A5 Matrix::AffineMultiply, lever scalar (free sibling probe): this->row[0] components as scalars in block 0
{
    "base": [],
    "s0": [("Vector4& d = result.row[0];",
            "Vector4& d = result.row[0]; float a = row[0].x; float b = row[0].y; float c = row[0].z;"),
           ("float v1 = row[0].x * m.row[0].x + row[0].y * m.row[1].x + row[0].z * m.row[2].x;",
            "float v1 = a * m.row[0].x + b * m.row[1].x + c * m.row[2].x;"),
           ("float v2 = row[0].x * m.row[0].y + row[0].y * m.row[1].y + row[0].z * m.row[2].y;",
            "float v2 = a * m.row[0].y + b * m.row[1].y + c * m.row[2].y;"),
           ("float v3 = row[0].x * m.row[0].z + row[0].y * m.row[1].z + row[0].z * m.row[2].z;",
            "float v3 = a * m.row[0].z + b * m.row[1].z + c * m.row[2].z;")],
}
