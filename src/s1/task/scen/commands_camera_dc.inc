void Script_LODUtils(ScenarioContext *context, void *params) {
    float previous;

    switch (*((const uint32_t *)(params))) {
    case 0:
        previous = CAME_GetPrimaryLodDistance();
        CAME_SetPrimaryLodDistance(((const float *)(params))[1]);
        break;
    case 1:
        previous = CAME_GetPrimaryLodDistance();
        break;
    case 2:
        previous = CAME_GetSecondaryLodDistance();
        CAME_SetSecondaryLodDistance(((const float *)(params))[1]);
        break;
    case 3:
        previous = CAME_GetSecondaryLodDistance();
        break;
#if SHENMUE_IS_S1
    case 4:
        previous = CAME_GetTertiaryLodDistance();
        CAME_SetTertiaryLodDistance(((const float *)(params))[1]);
        break;
    case 5:
        previous = CAME_GetTertiaryLodDistance();
        break;
#endif
    }
    SCEN_WriteAccumulatorFloat(context, previous);
}

void Script_convCtrlCamApply(ScenarioContext *scenarioContext, void *params) {
#if SHENMUE_IS_S1
    CONV_SetCameraPositionLocked(*((const int32_t *)(params)));
#else
    const int32_t mode = *((const int32_t *)(params));
    if (g_Conv.cameraPositionLocked == 1 && !mode && g_Conv.conversationCameraOverrideActive)
        SetNewAuthorGameState(9);
    g_Conv.cameraPositionLocked = ((uint8_t)(mode));
#endif
}

void Script_convSetCamInactiveFlag(ScenarioContext *scenarioContext, void *params) {
#if SHENMUE_IS_S1
    CAME_SetConversationInactive(*((const int32_t *)(params)));
#else
    CAME_SetFollowControlMode(*((const int32_t *)(params)));
#endif
}

#if SHENMUE_IS_S1
void Script_SetAnimatedSequenceCollisionCheckDisabled(ScenarioContext *context, void *params) {
    SCEN_WriteAccumulatorBoolean(context, (int8_t)g_animatedCameraCollisionCheck);
    switch (*((const int32_t *)(params))) {
    case 0:
        g_animatedCameraCollisionCheck = 0;
        break;
    case 1:
        g_animatedCameraCollisionCheck = 1;
        break;
    }
}
#endif

void Script_SetCameraCollisionEnabled(ScenarioContext *context, void *params) {
    SCEN_WriteAccumulatorBoolean(context, CAME_IsCollisionEnabled());
    switch (*((const int32_t *)(params))) {
    case 0:
    case 1:
    case 2:
        CAME_SetCollisionEnabled(*((const int32_t *)(params)));
        break;
    }
}
