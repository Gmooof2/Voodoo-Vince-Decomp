# 8.4 T11.c2: 0x000ED200 Critter::GetAngleDiff, assign lever (initialised mypos, facing split into declaration + assignment)
{
    "base": [],
    "assign": [
        ('    Vector3 mypos = GetWorldPosition();',
         '    Vector3 mypos; // !FAKE: assigned, not initialised\n    mypos = GetWorldPosition();'),
        ('    Vector3 facing = GetWorldFacing();',
         '    Vector3 facing; // !FAKE: assigned, not initialised\n    facing = GetWorldFacing();')],
}
