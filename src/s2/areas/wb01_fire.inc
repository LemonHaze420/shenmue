short GetWarehouseInput(short pad, short button);

void WB01UpdateFire(void) {
    Vector3i rotation;
    int i;
    float multiplier;
    fireFrame = (fireFrame + 1) % 24;
    rotation.x = 0;
    rotation.z = 0;
    for (i = 0; fieldCharacterValues[i].name; i++) {
        float transparency = FTBL.GetRandomNumberInRange(0.5f) + 0.5f;
        FTBL.SetScenarioCharacterTransparency(fieldCharacterValues[i].name, transparency);
    }
    if (GetWarehouseInput(1, 0)) {
        multiplier = (float)GetWarehouseInput(1, 0) * 0.0078125f + 1.0f;
        FTBL.SetDebugScreenTextPosition(1, 6);
        FTBL.DebugLogToScreen("Scale:%4.2f", multiplier);
        for (i = 0; fieldCharacterValues[i].name; i++) {
            Vector3 scale;
            scale.x = fieldCharacterValues[i].value * multiplier;
            scale.y = scale.z = scale.x;
            FTBL.mtwkSetMotionworkScale3(fieldCharacterValues[i].name, &scale);
        }
    }
}

void WB01ResetFire(void) {
    int i;
    Vector3 scale;
    for (i = 0; fieldCharacterValues[i].name; i++) {
        scale.x = fieldCharacterValues[i].value;
        scale.z = scale.y = scale.x;
        FTBL.mtwkSetMotionworkScale3(fieldCharacterValues[i].name, &scale);
    }
}

void WB01ControllerDebug(void) {
    int user;
    if (FTBL.EVT_GetControllerInput(1, 0) == 1024) {
        FTBL.SetDebugScreenTextPosition(0, 6);
        for (user = 0; user < 3; user++) {
            FTBL.DebugLogToScreen("R:%3d ", FTBL.EVT_GetControllerInput(user + 1, 3));
            FTBL.DebugLogToScreen("L:%3d ", FTBL.EVT_GetControllerInput(user + 1, 4));
            FTBL.DebugLogToScreen("H:%3d ", FTBL.EVT_GetControllerInput(user + 1, 5));
            FTBL.DebugLogToScreen("V:%3d ", FTBL.EVT_GetControllerInput(user + 1, 6));
            FTBL.DebugLogToScreen("X:%3d ", FTBL.EVT_GetControllerInput(user + 1, 8));
            FTBL.DebugLogToScreen("Y:%3d \n", FTBL.EVT_GetControllerInput(user + 1, 9));
        }
    }
}
