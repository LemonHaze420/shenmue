#include "shenmue_dc.h"
#include "s1/cloth_wind_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_dc.h"
#include <mathf.h>

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
float g_clothWindGust = 0.0f;
uint32_t g_clothNoisePhase = 0;
uint32_t g_clothWavePhase = 0;
uint32_t g_clothNoiseStep = 23;
uint32_t g_clothWindYaw = 0;
uint32_t g_clothWindYawBias = 0;
float g_clothWindBase = 0.04f;
float g_clothWindNoiseScale = 0.053f;
uint32_t g_clothWaveSpatialStep = 0x40a0;
uint32_t g_clothWaveStep = 0xc0a;
float g_clothWaveAmplitude = 0.063999996f;
float g_clothWindSine;
#else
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
#endif

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
float CLMD_CalculateWindGust(uint32_t phase) {
    const float first = njSin(((int32_t)(phase * 22U)));
    float result = njSin(((int32_t)(phase * 31U))) * 0.36999997f;
    result = SHEN_FMA(0.29999998f, first, result);
    result = SHEN_FMA(0.14999999f, njSin(((int32_t)(phase * 103U))), result);
    return SHEN_FMA(0.17999999f, njSin(((int32_t)(phase * 147U))), result);
}

#include "s1/cloth_update_wind_dc.inc"
#endif

#endif
