#include "platform/dc/sdk_dc.h"
#include "platform/dc/ninja_dc.h"
#include <math.h>



void ScaleFogIntensity(float *table, float intensity) {
    int32_t index;
    for (index = 0; index < 128; ++index) {
        float *value = &table[index];
        *value *= intensity;
        if (*value > 1.0f)
            *value = 1.0f;
        if (*value < 0.0f)
            *value = 0.0f;
    }
}

void ComputeFogAttenuation(float *table, float nearDistance, float farDistance) {
    uint32_t density = 0;
    int32_t index;
    if (nearDistance > 65535.0f) {
        density = 0x8010;
    } else {
        int exponent;
        float mantissa = (float)(frexp((double)(-farDistance), &exponent));
        --exponent;
        mantissa += mantissa;
        if (!(mantissa - 1.0f < 0.0f)) {
            mantissa -= 1.0f;
            density |= 0x8000;
        }
        if (!(mantissa - 0.5f < 0.0f)) {
            mantissa -= 0.5f;
            density |= 0x4000;
        }
        if (!(mantissa - 0.25f < 0.0f)) {
            mantissa -= 0.25f;
            density |= 0x2000;
        }
        if (!(mantissa - 0.125f < 0.0f)) {
            mantissa -= 0.125f;
            density |= 0x1000;
        }
        if (!(mantissa - 0.0625f < 0.0f)) {
            mantissa -= 0.0625f;
            density |= 0x800;
        }
        if (!(mantissa - 0.03125f < 0.0f)) {
            mantissa -= 0.03125f;
            density |= 0x400;
        }
        if (!(mantissa - 0.015625f < 0.0f)) {
            mantissa -= 0.015625f;
            density |= 0x200;
        }
        if (!(mantissa - 0.0078125f < 0.0f))
            density |= 0x100;
        density |= (uint32_t)(exponent);
    }
    njSetFogDensity(density);
    if (!(-nearDistance > -farDistance / 256.0f)) {
        for (index = 0; index < 128; ++index)
            table[index] = (128.0f - (float)(index)) / 128.0f;
    } else {
        int exponent;
        const float mantissa = (float)(frexp((double)(farDistance / nearDistance), &exponent));
        const int32_t fraction = (int32_t)((mantissa + mantissa) * 16.0f) - 16;
        int32_t count = (16 * (exponent - 1)) | fraction;
        for (index = 0; index < count; ++index)
            table[index] = ((float)(count) - (float)(index)) / (float)(count);
        for (index = count; index < 128; ++index)
            table[index] = 0.0f;
    }
}



