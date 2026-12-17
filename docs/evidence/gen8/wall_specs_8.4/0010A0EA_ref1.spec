# 8.4 T11.c3, 0x0010A0EA CameraManager::GetBlendedCamera, lever ref1 (free sibling probe): second block's pointer stand-in as a reference
{
    "base": [],
    "refq": [("const Vector3* p = &_oldCamCopy->GetWorldPosition();",
              "const Vector3& q = _oldCamCopy->GetWorldPosition();"),
             ("temp += Vector3(oldpct * p->x, oldpct * p->y, oldpct * p->z);",
              "temp += Vector3(oldpct * q.x, oldpct * q.y, oldpct * q.z);")],
}
