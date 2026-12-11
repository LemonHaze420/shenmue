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

void TRWV_StartWaveform(int32_t index) {
#if SHENMUE_IS_S1
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->flags |= 2U;
#endif
}

void TRWV_StopWaveform(int32_t index) {
#if SHENMUE_IS_S1
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->flags &= ~2U;
#endif
}

void FreeEffects(int32_t index) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    EFFE_ReleaseEffectRegistry(3, waveform->terrainSlot);
#if SHENMUE_IS_S1
    if (waveform->textureSlot >= 0) {
        ReleaseCachedTextureSurface(waveform->textureSlot);
        EFFE_ReleaseEffectRegistry(4, waveform->textureSlot);
    }
    if (waveform->auxiliaryTextureSlot >= 0) {
        ReleaseCachedTextureSurface(waveform->auxiliaryTextureSlot);
        EFFE_ReleaseEffectRegistry(4, waveform->auxiliaryTextureSlot);
    }
#else
    if (waveform->textureSlot >= 0)
        EFFE_ReleaseEffectRegistry(4, waveform->textureSlot);
    if (waveform->auxiliaryTextureSlot >= 0)
        EFFE_ReleaseEffectRegistry(4, waveform->auxiliaryTextureSlot);
#endif
    if (waveform->model)
        HLib_FreeTaskDataDefault(((TaskData *)(waveform->modelFile)));
    if (waveform->rippleModel)
        HLib_FreeTaskDataDefault(((TaskData *)(waveform->rippleModelFile)));
    if (waveform->rippleRecords)
        HLib_FreeTaskDataDefault(((TaskData *)(waveform->rippleRecords)));
    if (waveform->shoreAlphaTables)
        HLib_FreeTaskDataDefault(((TaskData *)(waveform->shoreAlphaTables)));
    if (waveform->velocityFile)
        HLib_FreeTaskDataDefault(((TaskData *)(waveform->velocityFile)));
    if (waveform->vertexFile)
        HLib_FreeTaskDataDefault(((TaskData *)(waveform->vertexFile)));
    if (waveform->rippleRecords)
        HLib_FreeTaskDataDefault(((TaskData *)(waveform->rippleRecords)));
    if (g_trwvDistanceTable) {
        HLib_FreeTaskDataDefault(((TaskData *)(g_trwvDistanceTable)));
        g_trwvDistanceTable = nullptr;
    }
    if (g_trwvVelocityTable) {
        HLib_FreeTaskDataDefault(((TaskData *)(g_trwvVelocityTable)));
        g_trwvVelocityTable = nullptr;
    }
    HLib_FreeTaskDataDefault(((TaskData *)(waveform)));
    g_transformedWaveforms[index] = nullptr;
}

void TRWV_SetWavePosition(int32_t index, const Vector3 *position) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->position = *position;
}
#endif
