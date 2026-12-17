# 8.4 T11.c3, 0x000DDD76 Matrix::Orient, lever scalar (free sibling probe): the scale stand-in v1 as scalars v4..v6
{
    "base": [],
    "sv1": [("Vector3 v1;", "float v4 = zb.x * tmp; float v5 = zb.y * tmp; float v6 = zb.z * tmp;"),
            ("v1.x = zb.x * tmp;", ""), ("v1.y = zb.y * tmp;", ""), ("v1.z = zb.z * tmp;", ""),
            ("yb.x = up.x - v1.x;", "yb.x = up.x - v4;"), ("yb.y = up.y - v1.y;", "yb.y = up.y - v5;"),
            ("yb.z = up.z - v1.z;", "yb.z = up.z - v6;")],
}
