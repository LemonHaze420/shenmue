#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <string.h>
#include "common/float_bits_dc.h"

float *g_sakuraKernel = nullptr;
float *g_sakuraAngleWeights = nullptr;
float *g_sakuraWindNoise = nullptr;
float g_sakuraKernelTotalWeight = 0.0f;
int32_t g_sakuraWindNoiseIndex = 0;

void EFFE_ClearWords(int32_t *word, int32_t *last) {
    do
        *word++ = 0;
    while (((int32_t)(word)) <= ((int32_t)(last)));
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void WIND_BuildSakuraKernel(float *kernel, uint32_t count, float shape, float range);
#else
void WIND_InitializeSakuraWindState() {
    float shape;
    float range;
    uint32_t index;
    float total;
    uint32_t column;
    g_sakuraKernel = ((float *)(HLib_AllocHeapMemBlock(0xc0, SHEN_NAME_VALUE(WEATHER_WBLT))));
    shape = 1.78f;
    range = 4.7999997f;
    for (index = 0; index < 48; ++index) {
#if SHENMUE_IS_S1
        float density;
#endif
#if SHENMUE_IS_S1
        float t = 0.0f;
        if (!(SHEN_FABS(range) < kWeatherInterpolationEpsilon)) {
            t = ((float)(index)) / 48.0f;
            if (SHEN_FABS(t) < kWeatherInterpolationEpsilon) {
                t = 0.0f;
            } else {
                t *= range;
                if (SHEN_FABS(t) < kWeatherInterpolationEpsilon)
                    t = 0.0f;
            }
        }
        density = 0.0f;
        do {
            float ratio;
            float exponent;
            float power;
            float factor;
            float scaled;
            float decay;
            float falloff;
            if (SHEN_FABS(shape) < kWeatherInterpolationEpsilon || SHEN_FABS(t) < kWeatherInterpolationEpsilon)
                break;
            ratio = t / 1.0f;
            if (SHEN_FABS(ratio) < kWeatherInterpolationEpsilon)
                break;
            exponent = shape - 1.0f;
            if (SHEN_FABS(exponent) < kWeatherInterpolationEpsilon)
                break;
            power = fast_powf_approx(ratio, exponent);
            if (SHEN_FABS(power) < kWeatherInterpolationEpsilon)
                break;
            factor = shape / 1.0f;
            if (SHEN_FABS(factor) < kWeatherInterpolationEpsilon)
                break;
            scaled = factor * power;
            if (SHEN_FABS(scaled) < kWeatherInterpolationEpsilon)
                break;
            decay = ratio * -power;
            if (SHEN_FABS(decay) < kWeatherInterpolationEpsilon)
                break;
            falloff = fast_expf_approx(decay);
            if (SHEN_FABS(falloff) < kWeatherInterpolationEpsilon)
                break;
            density = falloff * scaled;
        } while (false);
        g_sakuraKernel[index] = density;
#else
        const float t = (((float)(index)) / 48.0f) * range;
        const float power = powf(t, shape - 1.0f);
        const float density = shape * power;
        const float decay = -(t * power);
        g_sakuraKernel[index] = density * expf(decay);
#endif
    }
    total = 0.0f;
    for (index = 0; index < 48; ++index)
        total += g_sakuraKernel[index];
    g_sakuraKernelTotalWeight = total;
    g_sakuraAngleWeights = ((float *)(HLib_AllocHeapMemBlock(0x240, SHEN_NAME_VALUE(WEATHER_S2AT))));
    for (column = 0; column < 9; ++column) {
        uint32_t row;
        float cumulative = 0.0f;
        for (row = 0; row < 16; ++row) {
            cumulative += SHEN_DC_BITS_FLOAT(kWeatherAngleWeights[row][column]);
            g_sakuraAngleWeights[row * 9 + column] = cumulative;
        }
    }
    g_sakuraWindNoise = ((float *)(HLib_AllocHeapMemBlock(0x400, SHEN_NAME_VALUE(WEATHER_NOISE))));
    WIND_InitSakuraWindLUT(g_sakuraWindNoise, 256, 13);
    g_sakuraWindNoise[0] = 0.0f;
    g_sakuraWindNoiseIndex = 0;
}
#endif

float WIND_NextSakuraNoise() {
    const float value = g_sakuraWindNoise[g_sakuraWindNoiseIndex];
    ++g_sakuraWindNoiseIndex;
    if (g_sakuraWindNoiseIndex >= 256)
        g_sakuraWindNoiseIndex = 0;
    return value;
}

void WIND_InitSakuraWindLUT(float *noise, uint32_t count, uint32_t taps) {
    float total;
    float order;
    uint32_t index;
    float *const weights = ((float *)(HLib_AllocHeapMemBlock(taps * sizeof(float), SHEN_NAME_VALUE(WEATHER_TMP0))));
    float *const samples = ((float *)(HLib_AllocHeapMemBlock(taps * sizeof(float), SHEN_NAME_VALUE(WEATHER_TMP1))));
    weights[0] = 1.0f;
    total = 1.0f;
    order = 1.0f;
    for (index = 1; index < taps; ++index) {
        const float twice = order * 2.0f;
        weights[index] = (weights[index - 1] * (twice + -1.0f)) / twice;
        total += weights[index];
        order += 1.0f;
    }
    for (index = 0; index < taps; ++index)
        samples[index] = RandomFloat();
    for (index = 0; index < count; ++index) {
        uint32_t tap;
        float weighted = 0.0f;
        for (tap = 0; tap < taps; ++tap)
            weighted = SHEN_FMA(samples[tap], weights[tap], weighted);
        *noise++ = weighted / total;
        for (tap = 0; tap < taps - 1; ++tap)
            samples[tap] = samples[tap + 1];
        samples[tap] = RandomFloat();
    }
    HLib_FreeTaskDataDefault(((TaskData *)(samples)));
    HLib_FreeTaskDataDefault(((TaskData *)(weights)));
}

int32_t WIND_SampleSakuraAngle(const float *weights, float strength) {
    float value;
    int32_t index;
    int32_t column = ((int32_t)(strength * 30.0f));
    if (column > 8)
        column = 8;
    value = RandomFloat() * weights[15 * 9 + column];
    index = 0;
    for (; index < 16; ++index) {
        if (weights[index * 9 + column] > value)
            break;
    }
    return (index - 1) * 4096;
}

float WIND_SampleSakuraStrength(const float *kernel, float strength) {
    float sample;
    float target;
    float cumulative;
    int32_t index;
    if (!(strength > 0.0f))
        return 0.0f;
    sample = WIND_NextSakuraNoise() + -0.35f;
    if (sample < 0.0f)
        sample = 0.0f;
    sample *= 2.0f;
    if (sample > 1.0f)
        sample = 1.0f;
    target = (g_sakuraKernelTotalWeight + 1.0f) * sample;
    cumulative = 0.0f;
    index = 0;
    for (; index < 48; ++index) {
        cumulative += kernel[index];
        if (cumulative > target)
            break;
    }
    if (index >= 48) {
        float limit;
        float value = ((target - g_sakuraKernelTotalWeight) / 1.0f) * strength;
        value *= 7.9999995f;
        limit = 0.6666666f;
        return value < limit ? value : limit;
    }
    return (((float)(index - 1)) * strength) * 0.099999994f;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
static void WIND_BuildSakuraAngleWeights(float *weights) {
    int32_t column;
    for (column = 0; column < 9; ++column) {
        int32_t row;
        float cumulative = 0.0f;
        for (row = 0; row < 16; ++row) {
            cumulative += SHEN_DC_BITS_FLOAT(kWeatherAngleWeights[row][column]);
            weights[row * 9 + column] = cumulative;
        }
    }
}

void WIND_InitializeSakuraWindState() {
    float total;
    int32_t index;
    g_sakuraKernel = (float *)HLib_AllocHeapMemBlock(0xc0, SHEN_NAME_VALUE(WEATHER_WBLT));
    WIND_BuildSakuraKernel(g_sakuraKernel, 48, 1.78f, 4.8f);
    total = 0.0f;
    for (index = 0; index < 48; ++index)
        total += g_sakuraKernel[index];
    g_sakuraKernelTotalWeight = total;
    g_sakuraAngleWeights = (float *)HLib_AllocHeapMemBlock(0x240, SHEN_NAME_VALUE(WEATHER_S2AT));
    WIND_BuildSakuraAngleWeights(g_sakuraAngleWeights);
    g_sakuraWindNoise = (float *)HLib_AllocHeapMemBlock(0x400, SHEN_NAME_VALUE(WEATHER_NOISE));
    WIND_InitSakuraWindLUT(g_sakuraWindNoise, 256, 13);
    g_sakuraWindNoise[0] = 0.0f;
    g_sakuraWindNoiseIndex = 0;
}
#endif

void Weather_Wind_UpdateFromWDAT(WeatherWindData *wind) {
    float strength;
    if (!wind)
        return;
    if (wind->targetAngle != wind->currentAngle) {
        if (wind->angleFramesRemaining <= 0) {
            wind->currentAngle = wind->targetAngle;
        } else {
            --wind->angleFramesRemaining;
#if SHENMUE_IS_S1
            wind->currentAngle =
                ((int32_t)(((uint32_t)(wind->targetAngle)) - ((uint32_t)(wind->angleStep)) * ((uint32_t)(wind->angleFramesRemaining))));
#else
            wind->currentAngle = wind->targetAngle - wind->angleStep * wind->angleFramesRemaining;
#endif
        }
    }
    if (wind->targetStrength != wind->currentStrength) {
        if (wind->strengthFramesRemaining <= 0) {
            wind->currentStrength = wind->targetStrength;
        } else {
            --wind->strengthFramesRemaining;
            wind->currentStrength = wind->targetStrength - wind->strengthDelta * ((float)(wind->strengthFramesRemaining));
        }
    }
    if (wind->gustFramesRemaining <= 0) {
        const float strength = WIND_SampleSakuraStrength(g_sakuraKernel, wind->currentStrength);
        const int32_t angle = WIND_SampleSakuraAngle(g_sakuraAngleWeights, strength);
        const float durationNoise = WIND_NextSakuraNoise();
        int32_t duration = ((int32_t)(durationNoise * 1600.0f));
        const int32_t distance = angle >= 32768 ? (angle ^ 65535) : angle;
        duration -= distance / 1024;
#if SHENMUE_IS_S1
        wind->gustAngle = ((int32_t)((((uint32_t)(wind->currentAngle)) + ((uint32_t)(angle))) & 0xffffU));
#else
        wind->gustAngle = ((uint16_t)(wind->currentAngle + angle));
#endif
        wind->gustStrength = strength;
        wind->gustFramesRemaining = duration;
    } else {
        --wind->gustFramesRemaining;
    }
    strength = wind->gustStrength / wind->strengthDivisor;
#if SHENMUE_IS_S1
    wind->gustVector.x = -((SinFixed(wind->gustAngle) * strength) * 0.5f);
    wind->gustVector.z = (CosFixed(wind->gustAngle) * strength) * 0.5f;
#else
    wind->gustVector.x = -(SinFixed(wind->gustAngle) * strength);
    wind->gustVector.z = CosFixed(wind->gustAngle) * strength;
#endif
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const uint32_t kWeatherAngleWeights[16][9] = {
    {0x3e999999U, 0x40c00000U, 0x40c00000U, 0x40800000U, 0x40800000U, 0x40000000U, 0x40000000U, 0x40000000U, 0x40000000U},
    {0x3e999999U, 0x40a00000U, 0x40a00000U, 0x40000000U, 0x3fb33333U, 0x3f666666U, 0x3f4cccccU, 0x3f333333U, 0x3e4cccccU},
    {0x3e999999U, 0x3f800000U, 0x3f800000U, 0x3f800000U, 0x3f000000U, 0x3e4cccccU, 0x00000000U, 0x00000000U, 0x00000000U},
    {0x3e999999U, 0x3e4cccccU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U},
    {0x3e4cccccU, 0x3dccccccU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U},
    {0x3e4cccccU, 0x3f000000U, 0x3e999999U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U},
    {0x3e4cccccU, 0x3f800000U, 0x3f000000U, 0x3e999999U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U},
    {0x3e4cccccU, 0x3f199999U, 0x3f199999U, 0x3f4cccccU, 0x3f333333U, 0x3f199999U, 0x3f000000U, 0x3f000000U, 0x00000000U},
    {0x3e4cccccU, 0x3f4cccccU, 0x3f999999U, 0x40200000U, 0x40066666U, 0x3fd99999U, 0x3f999999U, 0x3f199999U, 0x00000000U},
    {0x3e4cccccU, 0x3f4cccccU, 0x3f800000U, 0x3fccccccU, 0x3f800000U, 0x3f000000U, 0x3eccccccU, 0x00000000U, 0x00000000U},
    {0x3e4cccccU, 0x3f800000U, 0x3f000000U, 0x3e999999U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U},
    {0x3e4cccccU, 0x3f333333U, 0x3dccccccU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U},
    {0x3e4cccccU, 0x3f333333U, 0x3dccccccU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U},
    {0x3e4cccccU, 0x3f4cccccU, 0x3f333333U, 0x3eccccccU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U},
    {0x3e999999U, 0x3f800000U, 0x3f800000U, 0x3f800000U, 0x3f199999U, 0x3eccccccU, 0x3eccccccU, 0x3e999999U, 0x00000000U},
    {0x3eccccccU, 0x40600000U, 0x40333333U, 0x40200000U, 0x400cccccU, 0x3f999999U, 0x3f999999U, 0x3f999999U, 0x3f999999U}};
#endif
