#include "shenmue_dc.h"
#include "s1/cloth_wind_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_dc.h"
#include <mathf.h>

uint32_t g_clothNoisePhase;
uint32_t g_clothWavePhase;
uint32_t g_clothNoiseStep = 23;
uint32_t g_clothWindYaw;
#if SHENMUE_IS_S1
uint32_t g_clothWindYawBias;
#endif
float g_clothWindBase = 0.04f;
float g_clothWindNoiseScale = 0.053f;
#if SHENMUE_IS_S1
uint32_t g_clothWaveSpatialStep = 0x40a0;
float g_clothWaveAmplitude = 0.063999996f;
uint32_t g_clothWaveStep = 0xc0a;
#else
uint32_t g_clothWaveSpatialStep = 0x29b0;
float g_clothWaveAmplitude = 0.06f;
uint32_t g_clothWaveStep = 0xbaa;
#endif
float g_clothWindSine;
float g_clothWindGust;

float CLMD_CalculateWindGust(uint32_t phase) {
    const float first = njSin(((int32_t)(phase * 22U)));
    float result = njSin(((int32_t)(phase * 31U))) * 0.36999997f;
    result = SHEN_FMA(0.29999998f, first, result);
    result = SHEN_FMA(0.14999999f, njSin(((int32_t)(phase * 103U))), result);
    return SHEN_FMA(0.17999999f, njSin(((int32_t)(phase * 147U))), result);
}

void CLMD_UpdateWind(ClothModelWork *work) {
#if SHENMUE_IS_S1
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
    g_clothWindSine = njSin(((int32_t)(g_clothNoisePhase)));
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
    g_clothWindYaw = work->character ? ((uint32_t)(CHAR_GetLocalYaw(work->character))) + g_clothWindYawBias : 0;

#else
    g_clothWindGust = CLMD_CalculateWindGust(g_clothNoisePhase) * g_clothWindNoiseScale;
    g_clothWindYaw = work->character ? CHAR_GetLocalYaw(work->character) : 0;
#endif
    wind.x = njSin(((int32_t)(g_clothWindYaw))) * (g_clothWindGust + g_clothWindBase);
    wind.z = njCos(((int32_t)(g_clothWindYaw))) * (g_clothWindGust + g_clothWindBase);
#if SHENMUE_IS_S1
    work->wind.x = wind.x;
    work->wind.y = wind.y;
    work->wind.z = wind.z;
#else
    work->wind = wind;
#endif
}

#endif
