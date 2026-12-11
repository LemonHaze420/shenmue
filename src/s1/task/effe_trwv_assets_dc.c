#include "shenmue_dc.h"
#include "s1/task/effe_trwv_assets_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_instances_dc.h"
#include "s1/task/effe_terrain_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"
#include "platform/dc/particle_effects_dc.h"
#include "s1/texture_retail_dc.h"
#include <mathf.h>

TrwvRippleList g_trwvRipples = SHEN_ZERO;

static void RippleRest(TrwvRippleRecord *record);

static void RippleFall(TrwvRippleRecord *record) {
    const int32_t alpha = record->alpha - record->step;
    if (alpha >= 5) {
        record->alpha = ((uint8_t)(alpha));
    } else {
        record->alpha = 5;
        record->handler = RippleRest;
    }
}

static void RippleFallHalfRate(TrwvRippleRecord *record) {
    if (!(g_trwvRippleFrame & 1))
        RippleFall(record);
}

static void RippleSelectFall(TrwvRippleRecord *record) {
    const float distance = SHEN_FMA(record->x, record->x, record->z * record->z);
    if (distance < 4.0f) {
        record->step = 1;
        record->handler = RippleFall;
    } else if (distance < 19.0f) {
        record->step = 1;
        record->handler = RippleFallHalfRate;
    } else {
        if (distance < 54.0f)
            record->step = 1;
        record->handler = RippleRest;
    }
}

static void RippleRise(TrwvRippleRecord *record) {
    const int32_t alpha = record->alpha + record->step;
    if (record->limit >= alpha)
        record->alpha = ((uint8_t)(alpha));
    else
        record->handler = RippleSelectFall;
}

static void RippleStart(TrwvRippleRecord *record) {
    const float distance = SHEN_FMA(record->x, record->x, record->z * record->z);
    if (distance < 2.0f) {
        record->step = 7;
        record->limit = 128;
    } else if (distance < 4.0f) {
        record->step = 6;
        record->limit = 107;
    } else if (distance < 8.0f) {
        record->step = 4;
        record->limit = 50;
    } else if (distance < 12.0f) {
        record->step = 3;
        record->limit = 30;
    } else if (distance < 19.0f) {
        record->step = 2;
        record->limit = 16;
    } else if (distance < 42.0f) {
        record->step = 1;
        record->limit = 5;
    }
    record->handler = RippleRise;
}

static void RippleRest(TrwvRippleRecord *record) {
    record->alpha = 5;
}

void TRWV_InitRippleRecords(TrwvRippleList *list, TrwvRippleRecord *records, float spacing) {
    int32_t row;
    g_trwvActiveRipples = list;
    g_trwvActiveRipples->retained00 = 0;
    g_trwvActiveRipples->count = 289;
    g_trwvActiveRipples->records = records;
    g_trwvActiveRipples->initialHandler = RippleStart;
    for (row = 0; row < 17; ++row) {
        int32_t column;
        const float x = ((float)(row - 8)) * spacing;
        for (column = 0; column < 17; ++column, ++records) {
            records->gridIndex = ((uint8_t)(column + row * 17));
            records->x = x;
            records->z = ((float)(column - 8)) * spacing;
            records->alpha = 5;
            records->step = 1;
            records->limit = 5;
            records->handler = g_trwvActiveRipples->initialHandler;
        }
    }
}

int32_t TRWV_LoadRippleModel(int32_t index, const char *textureDirectory, const char *textureFilename, const char *modelDirectory, const char *modelFilename) {
    SHEN_BYTE *file;
    SHEN_BYTE *texture;
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->rippleRecords = ((TrwvRippleRecord *)(HLib_AllocHeapMemBlock(289 * sizeof(TrwvRippleRecord), SHEN_NAME_VALUE(kTrwvAllocationToken))));
    waveform->auxiliaryTextureSlot = EFFE_AllocateEffectRegistry(4, -1, nullptr, nullptr, kTrwvAllocationToken);
    file = ((SHEN_BYTE *)(ReadFile(textureDirectory, textureFilename, SHEN_NAME_VALUE(kTrwvAllocationToken))));
    texture = file + 12;
    SetTerrainChannelTexture(((int8_t)(waveform->auxiliaryTextureSlot)), *((uint32_t *)(texture + 8)), *((int16_t *)(texture + 12)),
        *((int16_t *)(texture + 14)), ((uint32_t *)(file + 0x1c)), 6);
    HLib_FreeTaskDataDefault(((TaskData *)(file)));
    file = ((SHEN_BYTE *)(ReadFile(modelDirectory, modelFilename, SHEN_NAME_VALUE(kTrwvAllocationToken))));
    waveform->rippleModel = ((Mt5Object *)(file + *((uint32_t *)(file + 8))));
    TRWV_RelocateModelPointers(waveform->rippleModel, file);
    waveform->rippleModelFile = file;
    waveform->rippleActive = 0;
    return 0;
}

void TRWV_StartRipples(int32_t index) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->rippleActive = 1;
    TRWV_InitRippleRecords(&g_trwvRipples, waveform->rippleRecords, waveform->scale);
    waveform->phaseY = 0;
    waveform->phaseX = 0;
    waveform->phaseStepX = 2;
    waveform->phaseStepY = 4;
}

void TRWV_StopRipples(int32_t index) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->rippleActive = 0;
}

void TRWV_LoadShoreAlpha(int32_t index, const char *directory, const char *filename) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    if (waveform->shoreAlphaTables)
        HLib_FreeTaskDataDefault(((TaskData *)(waveform->shoreAlphaTables)));
    if (directory && filename)
        waveform->shoreAlphaTables = ((uint8_t *)(ReadFile(directory, filename, SHEN_NAME_VALUE(kTrwvAllocationToken))));
}

void TRWV_SetShoreOffsets(int32_t index, int32_t u, int32_t v) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->shoreOffsetU = u;
    waveform->shoreOffsetV = v;
}

void TRWV_BuildShoreStripUVs(int32_t index, int32_t x, int32_t z) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    EFFE_BuildTerrainUVs(x, z, ((BuiltInModel *)(waveform->rippleModel->mesh)));
    waveform->gridDivisionsX = x;
    waveform->gridDivisionsZ = z;
}

int32_t TRWV_LoadShoreModels(int32_t index, const char *textureDirectory, const char *textureFilename, const char *modelDirectory, const char *modelFilename) {
    SHEN_BYTE *file;
    SHEN_BYTE *texture;
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->auxiliaryTextureSlot = EFFE_AllocateEffectRegistry(4, -1, nullptr, nullptr, kTrwvAllocationToken);
    file = ((SHEN_BYTE *)(ReadFile(textureDirectory, textureFilename, SHEN_NAME_VALUE(kTrwvAllocationToken))));
    texture = file + 12;
    SetTerrainChannelTexture(((int8_t)(waveform->auxiliaryTextureSlot)), *((uint32_t *)(texture + 8)), *((int16_t *)(texture + 12)),
        *((int16_t *)(texture + 14)), ((uint32_t *)(file + 0x1c)), 6);
    HLib_FreeTaskDataDefault(((TaskData *)(file)));
    file = ((SHEN_BYTE *)(ReadFile(modelDirectory, modelFilename, SHEN_NAME_VALUE(kTrwvAllocationToken))));
    waveform->rippleModel = ((Mt5Object *)(file + *((uint32_t *)(file + 8))));
    TRWV_RelocateModelPointers(waveform->rippleModel, file);
    waveform->rippleModelFile = file;
    return 0;
}

#endif
