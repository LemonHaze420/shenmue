#include "platform/dc/particle_effects_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))

#include <math.h>
#include <mathf.h>

#if SHENMUE_IS_DEMO
FftEffect g_fftEffects[2] = {0};
#endif
TerrainEffect g_terrainEffects[2] = {0};
TerrainChannel g_terrainChannels[4] = {0};
Vector2 g_fftForwardTwiddles[32] = {0};
Vector2 g_fftBackwardTwiddles[32] = {0};

void FftInverse16(Vector2 *values) {
    FftReverse16(values);
    FftRadix4(values, 4, g_fftBackwardTwiddles);
    FftInverseHalves(values, 4);
    FftInverseScale(values, 4, &kFftInverse16Scale);
}

static int32_t NextFftReversedIndex(int32_t index, int32_t step) {
    while (step <= index) {
        index -= step;
        step >>= 1;
    }
    index += step;
    return index;
}

static void InitializeFftPhases(float *phases) {
    float(*const grid)[16] = (float(*)[16])(phases);
    {
        int32_t row;
        for (row = 0; row < 8; ++row) {
            {
                int32_t column;
                for (column = 0; column < 8; ++column) {
                    if (!row && !column)
                        continue;
#if   SHENMUE_IS_S1
                    grid[row][column] = SHEN_FMA(6.283185f, RandomFloat(), -3.1415925f);
                    grid[row][16 - column] = SHEN_FMA(6.283185f, RandomFloat(), -3.1415925f);
#else
                    grid[row][column] = RandomFloat() * kFftPhaseTurn;
                    grid[row][16 - column] = RandomFloat() * kFftPhaseTurn;
#endif
                }
            }
        }
    }
}

static int32_t FftPhaseAngle(float phase) { return (int32_t)((phase * 65536.0f) / kFftPhaseTurn); }

static void BuildFftSpectrum(FftEffect *effect) {
#if SHENMUE_IS_S1 || SHENMUE_IS_S2
    {
        int32_t row;
        for (row = 0; row < 17; ++row) {
            {
                int32_t column;
                for (column = 0; column < 17; ++column) {
                    effect->real[row][column] = 0.0f;
                    effect->imaginary[row][column] = 0.0f;
                }
            }
        }
    }
#endif
    effect->real[0][0] = -50.0f;
    effect->real[0][16] = -50.0f;
    effect->real[16][0] = -50.0f;
    effect->real[16][16] = -50.0f;
    effect->imaginary[0][0] = 0.0f;
    effect->imaginary[0][16] = 0.0f;
    effect->imaginary[16][0] = 0.0f;
    effect->imaginary[16][16] = 0.0f;
    {
        int32_t column;
        for (column = 1; column < 8; ++column) {
            float imaginary;
            float real;
            Vector2 values;
            const float amplitude = effect->amplitudes[column];
            CalculateFixedSinCos(FftPhaseAngle(effect->phases[column]), &values);
            real = values.y * amplitude;
            imaginary = values.x * amplitude;
            effect->real[0][column] = real;
            effect->imaginary[0][column] = imaginary;
            effect->real[16][16 - column] = real;
            effect->imaginary[16][16 - column] = -imaginary;
            CalculateFixedSinCos(FftPhaseAngle(effect->phases[16 - column]), &values);
            real = values.y * amplitude;
            imaginary = values.x * amplitude;
            effect->real[0][16 - column] = real;
            effect->imaginary[0][16 - column] = imaginary;
            effect->real[16][column] = real;
            effect->imaginary[16][column] = -imaginary;
        }
    }
    {
        int32_t row;
        for (row = 1; row < 8; ++row) {
            float imaginary;
            float real;
            Vector2 values;
            const float amplitude = effect->amplitudes[row * 8];
            CalculateFixedSinCos(FftPhaseAngle(effect->phases[row * 16]), &values);
            real = values.y * amplitude;
            imaginary = values.x * amplitude;
            effect->real[row][0] = real;
            effect->imaginary[row][0] = imaginary;
            effect->real[16 - row][16] = real;
            effect->imaginary[16 - row][16] = -imaginary;
            CalculateFixedSinCos(FftPhaseAngle(effect->phases[row * 16 + 16]), &values);
            real = values.y * amplitude;
            imaginary = values.x * amplitude;
            effect->real[row][16] = real;
            effect->imaginary[row][16] = imaginary;
            effect->real[16 - row][0] = real;
            effect->imaginary[16 - row][0] = -imaginary;
        }
    }
    {
        int32_t row;
        for (row = 1; row < 8; ++row) {
            {
                int32_t column;
                for (column = 1; column < 8; ++column) {
                    float imaginary;
                    float real;
                    Vector2 values;
                    const float amplitude = effect->amplitudes[row * 8 + column];
                    CalculateFixedSinCos(FftPhaseAngle(effect->phases[row * 16 + column]), &values);
                    real = values.y * amplitude;
                    imaginary = values.x * amplitude;
                    effect->real[row][column] = real;
                    effect->imaginary[row][column] = imaginary;
                    effect->real[16 - row][16 - column] = real;
                    effect->imaginary[16 - row][16 - column] = -imaginary;
                    CalculateFixedSinCos(FftPhaseAngle(effect->phases[row * 16 + 16 - column]), &values);
                    real = values.y * amplitude;
                    imaginary = values.x * amplitude;
                    effect->real[row][16 - column] = real;
                    effect->imaginary[row][16 - column] = imaginary;
                    effect->real[16 - row][column] = real;
                    effect->imaginary[16 - row][column] = -imaginary;
                }
            }
        }
    }
}

static void UpdateFftSpectrum(FftEffect *effect) {
    {
        Vector2 values[16];
        int32_t row;
        for (row = 0; row < 8; ++row) {
            {
                int32_t column;
                for (column = 0; column < 8; ++column) {
                    float *second;
                    float *first;
#if SHENMUE_IS_S1 || SHENMUE_IS_S2
                    const int32_t mode = kFftPhaseModes[row][column];
                    if (!mode) {
#else
                    if (!row && !column) {
#endif
                        effect->phases[row * 16 + column] = 0.0f;
                        effect->phases[row * 16 + 16 - column] = 0.0f;
#if SHENMUE_IS_S1 || SHENMUE_IS_S2
                    } else if (mode == 1) {
#else
                    } else if (!row || !column) {
#endif
                        effect->phases[row * 16 + column] = kFftPhasePi;
                        effect->phases[row * 16 + 16 - column] = kFftPhasePi;
                    } else {
                        effect->phases[row * 16 + column] += effect->phaseSteps[row * 16 + column];
                        effect->phases[row * 16 + 16 - column] += effect->phaseSteps[row * 16 + 16 - column];
                    }
#if SHENMUE_IS_S1 || SHENMUE_IS_S2
                    first = &effect->phases[row * 16 + column];
                    second = &effect->phases[row * 16 + 16 - column];
                    if ((*first) > kFftPhasePi)
                        (*first) -= kFftPhaseTurn;
                    else if ((*first) < -kFftPhasePi)
                        (*first) += kFftPhaseTurn;
                    if ((*second) > kFftPhasePi)
                        (*second) -= kFftPhaseTurn;
                    else if ((*second) < -kFftPhasePi)
                        (*second) += kFftPhaseTurn;
#endif
                }
            }
        }
        BuildFftSpectrum(effect);

        {
            int32_t row;
            for (row = 0; row < 16; ++row) {
                {
                    int32_t column;
                    for (column = 0; column < 16; ++column) {
                        values[column].x = effect->real[row][column];
                        values[column].y = effect->imaginary[row][column];
                    }
                }
                FftInverse16(values);
                {
                    int32_t column;
                    for (column = 0; column < 16; ++column) {
                        effect->real[row][column] = values[column].x;
                        effect->imaginary[row][column] = values[column].y;
                    }
                }
            }
        }
        {
            int32_t column;
            for (column = 0; column < 16; ++column) {
                {
                    int32_t row;
                    for (row = 0; row < 16; ++row) {
                        values[row].x = effect->real[row][column];
                        values[row].y = effect->imaginary[row][column];
                    }
                }
                FftInverse16(values);
                {
                    int32_t row;
                    for (row = 0; row < 16; ++row) {
                        effect->real[row][column] = values[row].x;
                        effect->imaginary[row][column] = values[row].y;
                    }
                }
            }
        }
    }
}

static void TwiddleFftPixels(uint16_t *pixels) {
    uint16_t twiddled[256];
    const uint16_t *line = pixels;
    uint32_t rowBits = 0;
    int32_t index;
    for (index = 0; index < 16; ++index) {
        uint32_t columnBits = 0;
        const uint16_t *source = line;
        {
            int32_t column;
            for (column = 0; column < 16; ++column) {
                twiddled[columnBits | rowBits] = *source++;
                columnBits = (columnBits + 0x55555556U) & 0xaaaaaaaaU;
            }
        }
        line += 16;
        rowBits = (rowBits + 0xaaaaaaabU) & 0x55555555U;
    }
    for (index = 0; index < 256; ++index)
        *pixels++ = twiddled[index];
}

void InitializeFftTwiddles() {
    int32_t reversed = -4;
    {
        int32_t index;
        for (index = 0; index < 8; ++index) {
            float sine;
            float cosine;
            float angle;
            reversed = NextFftReversedIndex(reversed, 4);
            angle = (float)(index)*kFftTwiddleStep;
            cosine = cosf(angle);
            sine = sinf(angle);
            g_fftForwardTwiddles[reversed].x = cosine;
            g_fftForwardTwiddles[reversed].y = sine;
            g_fftBackwardTwiddles[reversed].x = cosine;
            g_fftBackwardTwiddles[reversed].y = -sine;
        }
    }
}

#if SHENMUE_IS_S1 || SHENMUE_IS_S2

void InitializeFftEffect(FftEffect *effect) {
    effect->flags &= 0x7fffffffU;
    effect->speed = 3.0f;
    effect->intensity = 1.0f;
    effect->phaseStepScale = 0.5f;
    InitializeFftPhases(effect->phases);
    InitializeFftPhaseSteps(effect->phaseSteps, effect->phaseStepScale);
    BuildFftSpectrum(effect);
    InitializeFftTwiddles();
}
#else

void InitializeFftEffects() {
    {
        int32_t index;
        for (index = 0; index < 2; ++index) {
            FftEffect *effect = &g_fftEffects[index];
            effect->flags &= 0x7fffffffU;
            effect->speed = 3.0f;
            effect->intensity = 1.0f;
            effect->phaseStepScale = 0.5f;
            InitializeFftPhases(effect->phases);
            InitializeFftPhaseSteps(effect->phaseSteps, effect->phaseStepScale);
            BuildFftSpectrum(effect);
        }
    }
    InitializeFftTwiddles();
}
#endif

void InitializeTerrainEffects() {
    InitializeFftTwiddles();
    {
        int32_t index;
        for (index = 0; index < 2; ++index) {
            TerrainEffect *effect = &g_terrainEffects[index];
            effect->flags = 0;
            effect->colour = 0xffffffffU;
            {
                int32_t row;
                for (row = 0; row < 8; ++row) {
                    {
                        int32_t column;
                        for (column = 0; column < 8; ++column) {
                            effect->phases[row][column].first = RandomFloat() * kFftPhaseTurn;
                            effect->phases[row][column].second = RandomFloat() * kFftPhaseTurn;
                        }
                    }
                }
            }
        }
    }
    {
        int32_t index;
        for (index = 0; index < 4; ++index)
            g_terrainChannels[index].surface.pSurface = 0;
    }
}

#if SHENMUE_IS_S1

void UpdateFftEffect(FftEffectHandle handle) {
    uint16_t *base;
    uint16_t *pixels;
    int32_t colour;
    int32_t maximumColour;
    int32_t row;
    int32_t column;
    FftEffect *effect = handle;
    if (!(effect->flags & 0x80000000U))
        return;
    pixels = effect->pixels;
    base = pixels;
    colour = effect->colour & 0xfff;
    maximumColour = colour | -4096;
    UpdateFftSpectrum(effect);
    for (row = 0; row < 16; ++row) {
        for (column = 0; column < 16; ++column) {
            const float intensity = effect->real[((int16_t)(row))][column] * effect->intensity;
            if (!(intensity > 0.0f)) {
                *pixels = 0;
            } else if (!(15.0f > intensity)) {
                *pixels = maximumColour;
            } else {
                *pixels = ((uint16_t)(((((int16_t)(((int32_t)(intensity)))) & 15) << 12) | colour));
            }
            ++pixels;
        }
    }
    TwiddleFftPixels(base);
}
#else

void UpdateFftEffect(FftEffectHandle handle) {
    uint16_t colour;
    uint16_t *pixels;
    FftEffect *effect =
        &g_fftEffects[handle];
    if (!(effect->flags & 0x80000000U))
        return;
    pixels = effect->pixels;
    colour = effect->colour & 0xfffU;
    UpdateFftSpectrum(effect);
    {
        int32_t row;
        for (row = 0; row < 16; ++row) {
            {
                int32_t column;
                for (column = 0; column < 16; ++column) {
                    const float intensity = effect->real[row][column] * effect->intensity;
                    if (intensity > 0.0f) {
                        *pixels = intensity < 15.0f ? (uint16_t)((((int32_t)(intensity)&15) << 12) | colour) : colour | 0xf000U;
                    } else {
                        *pixels = 0;
                    }
                    ++pixels;
                }
            }
        }
    }
    TwiddleFftPixels(effect->pixels);
}

#endif

#if SHENMUE_IS_DEMO

void UpdateFftEffects() {
    {
        int32_t index;
        for (index = 0; index < 2; ++index)
            UpdateFftEffect(index);
    }
}
#endif

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))) && (SHENMUE_IS_S1 || SHENMUE_IS_S2)
const int32_t kFftPhaseModes[8][8] = {{0, 1, 1, 1, 2, 2, 2, 2}, {1, 2, 2, 2, 2, 2, 2, 2}, {1, 2, 2, 2, 2, 2, 2, 2}, {1, 2, 2, 2, 2, 2, 2, 2},
    {2, 2, 2, 2, 2, 2, 2, 2}, {2, 2, 2, 2, 2, 2, 2, 2}, {2, 2, 2, 2, 2, 2, 2, 2}, {2, 2, 2, 2, 2, 2, 2, 2}};
#endif
