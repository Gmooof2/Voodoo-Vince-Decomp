# 8.4 T11.c2: 0x00137D6F DebugCam::Update, assign lever (initialised turn split; retail turn 0x70 vs ours 0x64)
{
    "base": [],
    "assign": [(
        '                Vector2 turn = pad->GetRightStick();',
        '                Vector2 turn; // !FAKE: assigned, not initialised\n'
        '                turn = pad->GetRightStick();')],
}
