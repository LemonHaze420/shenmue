#include "platform/dc/particle_effects_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))
#include <machine.h>

#include <math.h>
#include <mathf.h>
#include "common/native_sqrt_dc.h"

void InitializeFftPhaseSteps(float *steps, float scale) {
    {
        int32_t row;
        for (row = 0; row < 8; ++row) {
            {
                int32_t column;
                for (column = 0; column < 8; ++column) {
                    float *second;
                    float *first;
                    steps[row * 16 + column] = scale * RandomFloat();
                    steps[row * 16 + 16 - column] = scale * RandomFloat();
#if SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                    first = &steps[row * 16 + column];
                    second = &steps[row * 16 + 16 - column];
                    if ((*first) < kFftDenormalEpsilon && (*first) > -kFftDenormalEpsilon)
                        (*first) = 0.0f;
                    if ((*second) < kFftDenormalEpsilon && (*second) > -kFftDenormalEpsilon)
                        (*second) = 0.0f;
                    if ((*first) > kFftPhasePi || (*first) < -kFftPhasePi)
                        _builtin_trapa(0x42);
                    if ((*second) > kFftPhasePi || (*second) < -kFftPhasePi)
                        _builtin_trapa(0x42);
#endif
                }
            }
        }
    }
}

void SetFftEffectActive(FftEffectHandle handle, int32_t active) {
    FftEffect *effect =
#if SHENMUE_IS_S1 || SHENMUE_IS_S2
        handle;
#else
        &g_fftEffects[handle];
#endif
    uint32_t *flags = &effect->flags;
    if (active)
        (*flags) |= 0x80000000U;
    else
        (*flags) &= ~0x80000000U;
}

void SetFftEffectPixels(FftEffectHandle handle, uint16_t *pixels) {
    FftEffect *effect =
#if SHENMUE_IS_S1 || SHENMUE_IS_S2
        handle;
#else
        &g_fftEffects[handle];
#endif
    effect->pixels = pixels;
}

void SetFftEffectColour(FftEffectHandle handle, int16_t colour) {
    FftEffect *effect =
#if SHENMUE_IS_S1 || SHENMUE_IS_S2
        handle;
#else
        &g_fftEffects[handle];
#endif
    effect->colour = colour;
}

#if SHENMUE_IS_S1
float *BuildFftFalloff(register float exponent, float *table) {
    int32_t row, column;
    float power;
    table[0] = 1.1920929e-07f;
    power = exponent / 2.0f;
    row = 1;
    do {
        float value = 100.0f / powf((float)row, power);
        if (value < 1.1920929e-07f && value > -1.1920929e-07f)
            value = 1.1920929e-07f;
        ((float (*)[8])table)[row][0] = value;
    } while (++row < 8);
    column = 1;
    do {
        float value = 100.0f / powf((float)column, power);
        if (value < 1.1920929e-07f && value > -1.1920929e-07f)
            value = 1.1920929e-07f;
        table[column] = value;
    } while (++column < 8);
    row = 1;
    do {
        float *line = table + row * 8;
        int32_t square = row * row;
        column = 1;
        do {
            float value = 25.0f / powf(sqrtf((float)(column * column + square)), power);
            if (value < 1.1920929e-07f && value > -1.1920929e-07f)
                value = 1.1920929e-07f;
            line[column] = value;
        } while (++column < 8);
    } while (++row < 8);
    return table;
}

float *ScaleFftFalloff(float scale, float *table) {
    float *entry = table;
    int32_t count = 64;
    do {
        float value = scale * *entry;
        if (value < 1.1920929e-07f && value > -1.1920929e-07f)
            value = 1.1920929e-07f;
        *entry = value;
        ++entry;
    } while (--count);
    return table;
}
#else
float *BuildFftFalloff(float exponent, float *table) {
    float *const falloff = table;
    int32_t row, column;
#if SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    falloff[0] = kFftDenormalEpsilon;
#endif
    for (row = 1; row < 8; ++row) {
        float value = 100.0f / powf((float)(row), exponent * 0.5f);
#if SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (value < kFftDenormalEpsilon && value > -kFftDenormalEpsilon)
            value = kFftDenormalEpsilon;
#endif
        falloff[row * 8] = value;
    }
    for (column = 1; column < 8; ++column) {
        float value = 100.0f / powf((float)(column), exponent * 0.5f);
#if SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (value < kFftDenormalEpsilon && value > -kFftDenormalEpsilon)
            value = kFftDenormalEpsilon;
#endif
        falloff[column] = value;
    }
    for (row = 1; row < 8; ++row) {
        for (column = 1; column < 8; ++column) {
            float value = 25.0f / powf(NativeSqrt((float)(row * row + column * column)), exponent * 0.5f);
#if SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (value < kFftDenormalEpsilon && value > -kFftDenormalEpsilon)
                value = kFftDenormalEpsilon;
#endif
            (falloff + row * 8)[column] = value;
        }
    }
    return table;
}

float *ScaleFftFalloff(float scale, float *table) {
    {
        int32_t index;
        for (index = 0; index < 64; ++index) {
            table[index] *= scale;
#if SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (table[index] < kFftDenormalEpsilon && table[index] > -kFftDenormalEpsilon)
                table[index] = kFftDenormalEpsilon;
#endif
        }
    }
    return table;
}
#endif

void SetFftEffectFalloff(FftEffectHandle handle, const float *table) 
#if SHENMUE_IS_S1
{
    int iVar1;
    float *pfVar2;
    int iVar3;
    float fVar4;
    iVar1 = 0;
    pfVar2 = handle->amplitudes;
    do {
        iVar3 = 0;
        do {
            fVar4 = *table;
            table = table + 1;
            iVar3 = iVar3 + 1;
            *pfVar2 = fVar4;
            pfVar2 = pfVar2 + 1;
        } while (iVar3 < 8);
        iVar1 = iVar1 + 1;
    } while (iVar1 < 8);
}
#else
{
    FftEffect *effect =
        &g_fftEffects[handle];
    {
        int32_t entry;
        for (entry = 0; entry < 64; ++entry)
            effect->amplitudes[entry] = table[entry];
    }
}
#endif

void SetFftEffectPhaseScale(FftEffectHandle handle, float scale) {
    FftEffect *effect =
#if SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        handle;
#else
        &g_fftEffects[handle];
#endif
    effect->phaseStepScale = scale;
    InitializeFftPhaseSteps(effect->phaseSteps, scale);
}

#endif
