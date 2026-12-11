#include "shenmue_dc.h"
#include "s1/task/effe_trwv_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_instances_dc.h"
#include "s1/task/effe_terrain_dc.h"
#include "s1/task/effe_registry_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/task/trwv_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"
#include "s1/texture_retail_dc.h"

void TRWV_SetWaveShapeAndVelocity(int32_t index, float amplitude, float frequency, float velocity) {
    int32_t row;
    float *table;
    float *amplitudes;
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->amplitude = amplitude;
    waveform->frequency = frequency * 10.0f;
    amplitudes = EFFE_CalculateTerrainSpectrum(waveform->frequency, g_trwvDistanceTable);
    amplitudes = EFFE_ScaleTerrainSpectrum(waveform->amplitude, amplitudes);
    EFFE_SetTerrainSpectrum(waveform->terrainSlot, amplitudes);
    waveform->velocityX = velocity - 0.5f;
    waveform->velocityZ = waveform->velocityX;
    table = g_trwvVelocityTable;
    for (row = 0; row < 8; ++row) {
        int32_t column;
        for (column = 0; column < 8; ++column) {
            *table++ = waveform->velocityX;
            *table++ = waveform->velocityZ;
        }
    }
    EFFE_SetTerrainPhaseSteps(waveform->terrainSlot, g_trwvVelocityTable);
}

void TRWV_SetWaveShape(int32_t index, float amplitude, float frequency) {
    float *amplitudes;
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->amplitude = amplitude;
    waveform->frequency = frequency * 10.0f;
    amplitudes = EFFE_CalculateTerrainSpectrum(waveform->frequency, g_trwvDistanceTable);
    amplitudes = EFFE_ScaleTerrainSpectrum(waveform->amplitude, amplitudes);
    EFFE_SetTerrainSpectrum(waveform->terrainSlot, amplitudes);
}

void TRWV_SetWaveVelocity(int32_t index, float x, float z) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->velocityX = x;
    waveform->velocityZ = z;
    if (!waveform->velocityFile) {
        int32_t row;
        float *table = g_trwvVelocityTable;
        for (row = 0; row < 8; ++row) {
            int32_t column;
            for (column = 0; column < 8; ++column) {
                *table++ = waveform->velocityX;
                *table++ = waveform->velocityZ;
            }
        }
        EFFE_SetTerrainPhaseSteps(waveform->terrainSlot, g_trwvVelocityTable);
    }
}

void TRWV_SetVelocityFile(int32_t index, const char *root, const char *filename) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    if (waveform->velocityFile)
        HLib_FreeTaskDataDefault(((TaskData *)(waveform->velocityFile)));
    if (root && filename) {
        waveform->velocityFile = ReadFile(root, filename, SHEN_NAME_VALUE(kTrwvAllocationToken));
        EFFE_SetTerrainPhaseSteps(waveform->terrainSlot, ((const float *)(waveform->velocityFile)));
    }
}

void TRWV_SetStripOffsets(int32_t index, int32_t u, int32_t v) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->stripOffsetU = u;
    waveform->stripOffsetV = v;
}
#endif
