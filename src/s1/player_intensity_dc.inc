void CPCT_UpdateMovementIntensity(Character *character, PlayerControlWork *control) {
    float target;
    float change;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    float intensity;
    int32_t command;
    int32_t mode;
    if (control->numActiveFrames < 0xc0) {
        intensity = 0.0f;
    } else {
        intensity = (control->numActiveFrames - 0xc0) / 63.0f;
        if (SHEN_FABS(intensity) < 1.1920929e-07f)
            intensity = 0.0f;
    }
    mode = MOTM_GetChannelState(character, 0, &command);
#else
    const float intensity = control->numActiveFrames < 0xc0 ? 0.0f : ((float)(control->numActiveFrames - 0xc0)) / 63.0f;
    int32_t command;
    const int32_t mode = MOTM_GetChannelState(character, 0, &command);
#endif
    if (mode == 5 || mode == 6)
        MOTM_SetChannelState(character, 0, command, intensity > 0.5f ? 5 : 6);
    if ((control->controlMode != 2 && MOTI_GetCurrentAnimationId(g_playerMotion) != 593) ||
        (control->controlMode == 2 && GetPlayerAnimationState() != 1 && GetPlayerAnimationState() != 5)) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        control->turnIntensitySmoothed += 0.2f * (intensity * 0.007874016f - control->turnIntensitySmoothed);
#else
        const float difference = intensity * 0.007874016f - control->turnIntensitySmoothed;
        const float factor = 0.19999999f;
        control->turnIntensitySmoothed = SHEN_FMA(factor, difference, control->turnIntensitySmoothed);
#endif
#if SHENMUE_IS_S1
        if (SHEN_FABS(control->turnIntensitySmoothed) < 1.1920929e-07f)
            control->turnIntensitySmoothed = 0.0f;
#endif
    }
    target = intensity * control->turnIntensitySmoothed;
    change = target - control->turnBurstAccum;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    if (-0.1f > change)
        change = -0.1f;
#else
    if (-0.099999994f > change)
        change = -0.099999994f;
#endif
    control->turnBurstAccum += change;
    if (control->turnBurstAccum < 0.0f)
        control->turnBurstAccum = 0.0f;
    if (!control->previousAutoRotateYawDelta && !control->inputYawDelta8) {
        control->flags &= ~8U;
        control->flags &= ~1U;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        if (SHEN_FABS(intensity) < 1.1920929e-07f) {
#else
        if (intensity == 0.0f) {
#endif
            control->turnIntensitySmoothed = 0.0f;
            control->turnBurstAccum = 0.0f;
        }
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    } else if (control->turnBurstAccum <= 0.9f) {
        control->flags |= 8U;
        control->flags &= ~1U;
    } else {
        control->flags &= ~8U;
        control->flags |= 1U;
    }
#else
    } else if (control->turnBurstAccum > 0.9f) {
        control->flags &= ~8U;
        control->flags |= 1U;
    } else {
        control->flags |= 8U;
        control->flags &= ~1U;
    }
#endif
#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC)
    CPCT_SetStartAnimationSpeed(intensity, 8.0f);
#else
    g_pControlPadController->startAnimationSpeed = intensity;
    g_pControlPadController->speedAdjustWindow = 8.0f;
#endif
#else
    if ((control->controlMode != 2 && MOTI_GetCurrentAnimationId(g_playerMotion) != 593) ||
        (control->controlMode == 2 && GetPlayerAnimationState() != 2 && GetPlayerAnimationState() != 6)) {
        switch (g_pControlPadController->stateFlags) {
        case 0:
        case 2:
            g_pControlPadController->startAnimationSpeed = intensity;
            g_pControlPadController->speedAdjustWindow = CPCT_UseRestrictedSpeedBlend(control) ? 6.0f : 8.0f;
            break;
        case 1:
            g_pControlPadController->startAnimationSpeed = intensity;
            g_pControlPadController->speedAdjustWindow = 3.0f;
            break;
        }
    } else {
        g_pControlPadController->startAnimationSpeed = intensity;
        g_pControlPadController->speedAdjustWindow = 1.0f;
    }
#endif
}
