# 8.4 T11.c2: 0x00132414 RoachMain::FrameTick, assign lever (initialised alert floats split into declaration + assignment)
{
    "base": [],
    "assign": [(
        '    float alertRange = gSettings.GetRoachAlertRange();\n'
        '    float alertCylTop = gSettings.GetRoachAlertCylTop();\n'
        '    float alertCylBottom = gSettings.GetRoachAlertCylBottom();',
        '    float alertRange; // !FAKE: assigned, not initialised\n    alertRange = gSettings.GetRoachAlertRange();\n'
        '    float alertCylTop;\n    alertCylTop = gSettings.GetRoachAlertCylTop();\n'
        '    float alertCylBottom;\n    alertCylBottom = gSettings.GetRoachAlertCylBottom();')],
}
