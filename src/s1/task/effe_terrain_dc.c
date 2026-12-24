#include "shenmue_dc.h"
#include "s1/task/effe_terrain_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

float *EFFE_CalculateTerrainSpectrum(float frequency, float *amplitudes) {
    int32_t row;
    const float exponent = frequency / 2.0f;
    for (row = 0; row < 8; ++row) {
        int32_t column;
        for (column = 0; column < 8; ++column) {
            const float radius = SHEN_SQRT(((float)(row * row + column * column)));
            amplitudes[row * 8 + column] = 100.0f / powf(radius, exponent);
        }
    }
    return amplitudes;
}

#endif
