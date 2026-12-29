#include "shenmue_dc.h"
#include "s1/task/effe_trwv_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_terrain_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/input_dc.h"
#include "s1/task/trwv_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"
#include <string.h>

#if SHENMUE_IS_DEMO
TransformedWaveform *g_transformedWaveforms[2] = {0};
Task *g_trwvTask = nullptr;
#endif
float *g_trwvDistanceTable = nullptr, *g_trwvVelocityTable = nullptr;
TrwvRippleList *g_trwvActiveRipples = nullptr;
int32_t g_trwvRippleFrame = 0;

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
static int32_t TRWV_GetStripVertexOffset(int32_t vertex) {
    if (vertex < 34)
        return vertex * 9 + 9;
    return (vertex - 34) * 10 + vertex / 17 + 315;
}

void TRWV_FloatAttachedNode(const TransformedWaveform *waveform) {
    typedef float TrwvVertex[6];
    const SHEN_BYTE *const strip = (const SHEN_BYTE *)((const BuiltInModel *)waveform->model->mesh)->polygons;

#define TRWV_FLOAT_VERTEX(index, sample) \
    ((TrwvVertex *)((BuiltInModel *)waveform->attachedNode->mesh)->vertices)[index][1] = \
        ((const float *)(strip + TRWV_GetStripVertexOffset(sample) * sizeof(float)))[1] + 0.04f
    TRWV_FLOAT_VERTEX(12, 24);
    TRWV_FLOAT_VERTEX(1, 16);
    TRWV_FLOAT_VERTEX(2, 8);
    TRWV_FLOAT_VERTEX(3, 68);
    TRWV_FLOAT_VERTEX(4, 136);
    TRWV_FLOAT_VERTEX(5, 204);
    TRWV_FLOAT_VERTEX(6, 276);
    TRWV_FLOAT_VERTEX(7, 280);
    TRWV_FLOAT_VERTEX(8, 284);
    TRWV_FLOAT_VERTEX(9, 220);
    TRWV_FLOAT_VERTEX(10, 152);
    TRWV_FLOAT_VERTEX(11, 84);
#undef TRWV_FLOAT_VERTEX
}
#else
void TRWV_FloatAttachedNode(const TransformedWaveform *waveform) {
    int32_t index;
    const BuiltInModel *const model = ((const BuiltInModel *)(waveform->model->mesh));
    BuiltInModel *const attached = ((BuiltInModel *)(waveform->attachedNode->mesh));
    const SHEN_BYTE *const strips = ((const SHEN_BYTE *)(model->polygons));
    for (index = 0; index < 12; ++index) {
        const int32_t vertex = kTrwvFloatingVertices[index];
        const int32_t offset = vertex < 34 ? vertex * 9 + 9 : (vertex - 34) * 10 + vertex / 17 + 315;
        float height;
        memcpy(&height, strips + offset * 4 + 4, sizeof(height));
        attached->vertices[index ? index : 12].position.y = height + 0.04f;
    }
}
#endif

void TRWV_UpdateSurfaceRipples(TransformedWaveform *waveform);

void SetupTRWave(TransformedWaveform *waveform) {
    if (!waveform)
        return;
#if SHENMUE_IS_S1
    if (((waveform->flags & 4U) || (waveform->flags & 0x10000000U)) && !(waveform->flags & 8U)) {
        SubmitRenderCallback(TRWV_DrawSurface, waveform);
        return;
    }
#endif
    waveform->phaseX = ((int16_t)(((uint16_t)(waveform->phaseX)) + ((uint16_t)(waveform->phaseStepX))));
    waveform->phaseY = ((int16_t)(((uint16_t)(waveform->phaseY)) + ((uint16_t)(waveform->phaseStepY))));
    if (waveform->flags & 1U) {
        const InputSlot *input = &g_inputState.slots[3];
        if (input->held & 0x800U) {
            if (!waveform->velocityFile) {
                float *values = g_trwvVelocityTable;
                int32_t row;
                for (row = 0; row < 8; ++row) {
                    int32_t column;
                    for (column = 0; column < 8; ++column) {
                        *values++ = ((float)(input->leftStickX)) / 255.0f - 0.5f;
                        *values++ = ((float)(input->leftStickY)) / 255.0f - 0.5f;
                    }
                }
                EFFE_SetTerrainPhaseSteps(waveform->terrainSlot, g_trwvVelocityTable);
            }
            {
                const uint8_t *triggers = g_inputState.slots[3].triggers;
                EFFE_SetTerrainSpectrum(waveform->terrainSlot,
                    EFFE_ScaleTerrainSpectrum(((float)(triggers[0])) / 255.0f,
                        EFFE_CalculateTerrainSpectrum((((float)(triggers[1])) / 255.0f) * 10.0f, g_trwvDistanceTable)));
            }
        } else {
            if (!waveform->velocityFile) {
                float *values = g_trwvVelocityTable;
                int32_t row;
                for (row = 0; row < 8; ++row) {
                    int32_t column;
                    for (column = 0; column < 8; ++column) {
                        *values++ = waveform->velocityX;
                        *values++ = waveform->velocityZ;
                    }
                }
                EFFE_SetTerrainPhaseSteps(waveform->terrainSlot, g_trwvVelocityTable);
            }
            EFFE_SetTerrainSpectrum(waveform->terrainSlot,
                EFFE_ScaleTerrainSpectrum(waveform->amplitude, EFFE_CalculateTerrainSpectrum(waveform->frequency, g_trwvDistanceTable)));
        }
    }
    if (waveform->rippleActive)
        TRWV_UpdateSurfaceRipples(waveform);
    EFFE_UpdateTerrain(waveform->terrainSlot);
    waveform->activeStripOffsetU = waveform->stripOffsetU;
    waveform->activeStripOffsetV = waveform->stripOffsetV;
    waveform->activeShoreOffsetU = waveform->shoreOffsetU;
    waveform->activeShoreOffsetV = waveform->shoreOffsetV;
    SubmitRenderCallback(TRWV_DrawSurface, waveform);
    waveform->activeStripOffsetU = 0;
    waveform->activeStripOffsetV = 0;
    waveform->activeShoreOffsetU = 0;
    waveform->activeShoreOffsetV = 0;
    if (waveform->attachedNode)
        TRWV_FloatAttachedNode(waveform);
}

#if SHENMUE_IS_S1

uint32_t GetVertexBufferUsedBytes() {
    return g_systemMetrics[5];
}
#endif

void CalcTRWave(TransformedWaveform *waveform) {
    if (!waveform)
        return;
    if (waveform->flags & 1U) {
        const InputSlot *input = &g_inputState.slots[3];
        if (input->held & 0x800U) {
            EFFE_SetTerrainSpectrum(waveform->terrainSlot,
                EFFE_ScaleTerrainSpectrum(((float)(input->triggers[0])) / 255.0f,
                    EFFE_CalculateTerrainSpectrum((((float)(input->triggers[1])) / 255.0f) * 10.0f, g_trwvDistanceTable)));
        } else {
            EFFE_SetTerrainSpectrum(waveform->terrainSlot,
                EFFE_ScaleTerrainSpectrum(waveform->amplitude, EFFE_CalculateTerrainSpectrum(waveform->frequency, g_trwvDistanceTable)));
        }
    }
    EFFE_UpdateTerrain(waveform->terrainSlot);
    waveform->activeStripOffsetU = waveform->stripOffsetU;
    waveform->activeStripOffsetV = waveform->stripOffsetV;
    SubmitRenderCallback(TRWV_DrawModel, waveform);
    waveform->activeStripOffsetU = 0;
    waveform->activeStripOffsetV = 0;
}

void TRWV_Callback(TaskData *unused) {
    int32_t index;
#if SHENMUE_IS_S1
    const uint32_t used = GetVertexBufferUsedBytes();
    if (used < 0xb0000U) {
        if (!(g_transformFlags & 1U)) {
            if (!(g_transformFlags & 2U)) {
                g_transformFlags |= 2U;
                g_transformFrame = ((int32_t)(used));
            } else if (((uint32_t)(g_transformFrameLimit)) < ((uint32_t)(g_transformFrame)) - used) {
                g_transformFlags = (g_transformFlags & ~2U) | 1U;
            }
        }
    } else {
        g_transformFrameLimit = ((int32_t)(used - 0xb0000U));
        g_transformFlags &= ~1U;
    }
    if (!(g_transformFlags & 1U))
        return;
#endif
    for (index = 0; index < 2; ++index) {
        uint32_t mode;
        TransformedWaveform *const waveform = g_transformedWaveforms[index];
        if (!waveform)
            continue;
#if SHENMUE_IS_S1
        if (!(waveform->flags & 2U))
            continue;
#endif
        mode = (waveform->flags >> 8U) & 15U;
        if (!mode)
            SetupTRWave(waveform);
        else if (mode == 1)
            CalcTRWave(waveform);
    }
}

void TRWV_UpdateSurfaceRipples(TransformedWaveform *waveform) {
    TRWV_UpdateRipples(waveform);
}

void TRWV_UpdateRipples(TransformedWaveform *unused) {
    uint32_t index;
    TrwvRippleRecord *record = g_trwvActiveRipples->records;
    for (index = 0; index < g_trwvActiveRipples->count; ++index, ++record)
        record->handler(record);
    ++g_trwvRippleFrame;
}

void TRWV_ApplyRippleAlpha(void) {
    uint32_t index;
    TrwvRippleList *const list = g_trwvActiveRipples;
    TrwvRippleRecord *record;
    TerrainColourEntry *entry = g_terrainColourBuffer;
    for (index = 0, record = list->records; index < g_trwvActiveRipples->count; ++index, ++entry, ++record)
        entry->diffuse = (((uint32_t)(record->alpha)) << 24U) | (entry->diffuse & 0x00ffffffU);
}

#if SHENMUE_IS_DEMO

void EFFE_InitializeTextureTasks() {
    g_transformedWaveforms[0] = nullptr;
    g_transformedWaveforms[1] = nullptr;
    g_trwvTask = HLib_EnqueueTaskWithoutParameter(TRWV_Callback, 12, 8);
}

#endif

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || (SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)))
const int32_t kTrwvFloatingVertices[12] = {24, 16, 8, 68, 136, 204, 276, 280, 284, 220, 152, 84};
#endif
