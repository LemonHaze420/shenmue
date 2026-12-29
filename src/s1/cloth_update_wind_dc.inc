void CLMD_UpdateWind(ClothModelWork *work) {
#if SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)
    volatile Vector3 wind;
#else
    Vector3 wind;
#endif
    if (work->flags & 6U)
        return;
#if SHENMUE_IS_S1
    if (work->mode != 4 && work->mode != 7 && work->mode != 9)
        return;
#endif
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    g_clothWindSine = SinFixed((int32_t)g_clothNoisePhase);
#else
    g_clothWindSine = njSin((int32_t)g_clothNoisePhase);
#endif
#if SHENMUE_IS_S1
    if (work->mode == 9) {
        g_clothWaveStep = 0x146a;
        g_clothWaveAmplitude = 0.044f;
    }
#endif
    g_clothNoisePhase += g_clothNoiseStep;
    g_clothWavePhase += g_clothWaveStep;
#if SHENMUE_IS_S1
    g_clothWindGust = g_clothWindNoiseScale * CLMD_CalculateWindGust(g_clothNoisePhase);
#if defined(SHENMUE_S1_SHC)
    if (work->character)
        g_clothWindYaw = CHAR_GetLocalYaw(work->character) + g_clothWindYawBias;
    else
        g_clothWindYaw = 0;
#else
    g_clothWindYaw = work->character ? (uint32_t)CHAR_GetLocalYaw(work->character) + g_clothWindYawBias : 0;
#endif
#else
    g_clothWindGust = CLMD_CalculateWindGust(g_clothNoisePhase) * g_clothWindNoiseScale;
    g_clothWindYaw = work->character ? CHAR_GetLocalYaw(work->character) : 0;
#endif
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    wind.x = SinFixed((int32_t)g_clothWindYaw) * (g_clothWindGust + g_clothWindBase);
    wind.z = CosFixed((int32_t)g_clothWindYaw) * (g_clothWindGust + g_clothWindBase);
#else
    wind.x = njSin((int32_t)g_clothWindYaw) * (g_clothWindGust + g_clothWindBase);
    wind.z = njCos((int32_t)g_clothWindYaw) * (g_clothWindGust + g_clothWindBase);
#endif
#if SHENMUE_IS_S1
    work->wind.x = wind.x;
    work->wind.y = wind.y;
    work->wind.z = wind.z;
#else
    work->wind = wind;
#endif
}
