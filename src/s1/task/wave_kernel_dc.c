#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/wave_dc.h"

    int32_t
    WaveDivide(int32_t numerator, int32_t denominator);
    int32_t
    WaveDivide(int32_t numerator, int32_t denominator) {
    return numerator / denominator;
}
    int32_t
    WaveRemainder(int32_t numerator, int32_t denominator);
    int32_t
    WaveRemainder(int32_t numerator, int32_t denominator) {
    return numerator % denominator;
}
#include "s1/model_types_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/came_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include <mathf.h>
#include <string.h>

static void WaveReadMaterial(Mt5Object *source) {
    uint16_t *cursor;
    g_waveRuntime.periodU = 256;
    g_waveRuntime.periodV = 256;
    g_waveRuntime.uvBounds[0] = -1;
    g_waveRuntime.uvBounds[1] = -1;
    g_waveRuntime.uvBounds[2] = 0;
    g_waveRuntime.uvBounds[3] = 255;
    if (!source)
        return;
    while (!source->mesh && source->child)
        source = source->child;
    if (!source->mesh)
        return;
    {
BuiltInModel *const model = ((BuiltInModel *)(source->mesh));
    if (!model->polygons)
        return;
    cursor = model->polygons;
    while (*cursor != 0x8000) {
        const uint16_t command = *cursor++;
        switch (command) {
        case 0:
            break;
        case 8:
            g_waveRuntime.materialParameters[1] = *cursor++;
            break;
        case 9:
            g_waveRuntime.materialParameters[0] = *cursor++;
            break;
        case 11:
            g_waveRuntime.materialParameters[2] = *cursor++;
            break;
        case 2:
        case 3: {
            uint16_t *output;
            int32_t i;
            const int32_t count = *cursor / 2 + 1;
            g_waveRuntime.polygonContext[0] = command;
            output = &g_waveRuntime.polygonContext[1];
            for (i = 0; i < count; ++i)
                *output++ = *cursor++;
            break;
        }
        case 12:
        case 14: {
            int32_t i;
            const int32_t count = *cursor++ / 2;
            int16_t *output = g_waveRuntime.uvBounds;
            for (i = 0; i < count; ++i)
                *output++ = *cursor++;
            break;
        }
        case 17:
        case 28: {
            int32_t strips;
            int32_t strip;
            if (command == 28) {
                g_waveRuntime.polygonContext[3] = 0x8000;
                g_waveRuntime.polygonContext[2] = 0x2e;
            }
            ++cursor;
            strips = *cursor++;
            for (strip = 0; strip < strips; ++strip) {
                int32_t vertex;
                int32_t count = ((int16_t)(*cursor++));
                if (count < 0)
                    count = -count;
                for (vertex = 0; vertex < count; ++vertex) {
                    int16_t u;
                    int16_t v;
                    ++cursor;
                    u = *cursor++;
                    if (g_waveRuntime.periodU < u)
                        g_waveRuntime.periodU = u;
                    v = *cursor++;
                    if (g_waveRuntime.periodV < v)
                        g_waveRuntime.periodV = v;
                    if (command == 28)
                        cursor += 2;
                }
            }
            break;
        }
        default:
            cursor += *cursor / 2 + 1;
            break;
        }
    }

}
}

static void WaveInitializeVertices(BuiltInModelVertex *vertices, int32_t size) {
    int32_t row;
    const float step = 50.0f / ((float)(size - 1));
    const int32_t half = size / 2;
    for (row = 0; row < size; ++row) {
        int32_t column;
        const float z = ((float)(row - half)) * step;
        for (column = 0; column < size; ++column) {
            vertices->position.x = ((float)(column - half)) * step;
            vertices->position.y = 0.0f;
            vertices->position.z = z;
            vertices->normal.x = 0.0f;
            vertices->normal.y = 1.0f;
            vertices->normal.z = 0.0f;
            ++vertices;
        }
    }
}

static void WaveBuildSquarePolygons(uint16_t *output, Mt5Object *source, int32_t size) {
    int32_t i;
    int32_t strips;
    uint32_t words;
    bool pad;
    int16_t uStep;
    int32_t vStep;
    int16_t v;
    int32_t nextV;
    int32_t strip;
    g_waveRuntime.uvReferenceCount = 0;
    WaveReadMaterial(source);
    *output++ = 14;
    *output++ = 8;
    for (i = 0; i < 4; ++i)
        *output++ = g_waveRuntime.uvBounds[i];
    *output++ = 8;
    *output++ = g_waveRuntime.materialParameters[1];
    { int32_t i = 0;
for (; i < 10; ++i)
        *output++ = g_waveRuntime.polygonContext[i];
}
    *output++ = 9;
    *output++ = g_waveRuntime.materialParameters[0];
    *output++ = 11;
    *output++ = g_waveRuntime.materialParameters[2];
    *output++ = 17;
    strips = size - 1;
    words = (((uint32_t)(size)) * 6 + 1) * ((uint32_t)(strips)) + 1;
    pad = words % 2 != 0;
    if (pad)
        ++words;
    *output++ = words * 2;
    *output++ = strips;
    uStep = g_waveRuntime.periodU / strips;
    vStep = g_waveRuntime.periodV / strips;
    v = 0;
    nextV = vStep;
    for (strip = 0; strip < strips; ++strip) {
        int16_t first;
        int16_t second;
        int32_t u;
        int32_t column;
        ((uint16_t **)(g_waveRuntime.rowOffsets))[strip] = output;
        first = ((int16_t)(size)) * ((int16_t)(strip));
        second = ((int16_t)(size)) * ((int16_t)(strip + 1));
        *output++ = size * 2;
        u = 0;
        for (column = 0; column < size; ++column) {
            uint32_t firstReference;
            uint32_t secondReference;
            *output++ = first + column;
            firstReference = g_waveRuntime.uvReferenceCount++;
            ((uint16_t **)(g_waveRuntime.uvReferences))[firstReference] = output;
            *output++ = u;
            *output++ = v;
            *output++ = second + column;
            secondReference = g_waveRuntime.uvReferenceCount++;
            ((uint16_t **)(g_waveRuntime.uvReferences))[secondReference] = output;
            *output++ = u;
            *output++ = nextV;
            u += uStep;
        }
        v = v + vStep;
        nextV += vStep;
    }
    if (pad)
        *output++ = 0;
    *output = 0x8000;
}

void WaveBuildRectangularPolygons(uint16_t *output, Mt5Object *source, int32_t columns, int32_t rows);

void WaveBuildRectangularPolygons(uint16_t *output, Mt5Object *source, int32_t columns, int32_t rows) {
    int32_t i;
    int32_t strips;
    uint32_t words;
    bool pad;
    int32_t divisor;
    int16_t uStep;
    int32_t vStep;
    int32_t v;
    int32_t nextV;
    int32_t strip;
    g_waveRuntime.uvReferenceCount = 0;
    WaveReadMaterial(source);
    *output++ = 14;
    *output++ = 8;
    for (i = 0; i < 4; ++i)
        *output++ = g_waveRuntime.uvBounds[i];
    *output++ = 8;
    *output++ = g_waveRuntime.materialParameters[1];
    { int32_t i = 0;
for (; i < 10; ++i)
        *output++ = g_waveRuntime.polygonContext[i];
}
    *output++ = 9;
    *output++ = g_waveRuntime.materialParameters[0];
    *output++ = 11;
    *output++ = g_waveRuntime.materialParameters[2];
    *output++ = 17;
    strips = rows - 1;
    words = (((uint32_t)(columns)) * 6 + 1) * ((uint32_t)(strips)) + 1;
    pad = words % 2 != 0;
    if (pad)
        ++words;
    *output++ = words * 2;
    *output++ = strips;
    divisor = columns - 1;
    uStep = g_waveRuntime.periodU / divisor;
    vStep = g_waveRuntime.periodV / divisor;

    for (strip = 0; strip < strips; ++strip) {
        int32_t first;
        int16_t second;
        int32_t u;
        int32_t column;
        if (strip % divisor == 0) {
            nextV = vStep;
            v = 0;
        }
        first = ((int16_t)(columns)) * ((int16_t)(strip));
        second = ((int16_t)(columns)) * ((int16_t)(strip + 1));
        *output++ = -columns * 2;
        u = 0;
        for (column = 0; column < columns; ++column) {
            *output++ = first + column;
            *output++ = u;
            *output++ = v;
            *output++ = second + column;
            *output++ = u;
            *output++ = nextV;
            u += uStep;
        }
        v += vStep;
        nextV += vStep;
    }
    if (pad)
        *output++ = 0;
    *output = 0x8000;
}

Mt5Object *Wave_BuildGrid(Mt5Object *source, int32_t size);

Mt5Object *Wave_BuildGrid(Mt5Object *source, int32_t size) {
    uint32_t count;
    uint32_t bytes;
    int32_t word;
    g_waveRuntime.mesh = nullptr;
    count = ((uint32_t)(size)) * ((uint32_t)(size));
    bytes = (((uint32_t)(size)) * 12 + 2) * (((uint32_t)(size)) - 1) + count * 24 + 0xf8;
    {
Mt5Object *const allocation = ((Mt5Object *)(HLib_AllocHeapMemBlock(bytes, WAVE_RESOURCE)));
    if (!allocation)
        return nullptr;
    g_waveRuntime.heightTable = ((float *)(HLib_AllocHeapMemBlock(((uint32_t)(size)) * 4, WAVE_RESOURCE)));
    if (!g_waveRuntime.heightTable) {
        HLib_FreeTaskDataDefault(((TaskData *)(allocation)));
        return nullptr;
    }
    g_waveRuntime.uvReferences = HLib_AllocHeapMemBlock(count * 8, WAVE_RESOURCE);
    if (!g_waveRuntime.uvReferences) {
        HLib_FreeTaskDataDefault(((TaskData *)(g_waveRuntime.heightTable)));
        HLib_FreeTaskDataDefault(((TaskData *)(allocation)));
        return nullptr;
    }
    g_waveRuntime.rowOffsets = HLib_AllocHeapMemBlock((((uint32_t)(size)) - 1) * 4, WAVE_RESOURCE);
    if (!g_waveRuntime.rowOffsets) {
        HLib_FreeTaskDataDefault(((TaskData *)(g_waveRuntime.uvReferences)));
        HLib_FreeTaskDataDefault(((TaskData *)(g_waveRuntime.heightTable)));
        HLib_FreeTaskDataDefault(((TaskData *)(allocation)));
        return nullptr;
    }
    g_waveRuntime.allocation = allocation;
    for (word = 0; word < 16; ++word) {
        uint32_t value;
        memcpy(&value, ((const SHEN_BYTE *)(source)) + word * 4, sizeof(value));
        memcpy(((SHEN_BYTE *)(allocation)) + word * 4, &value, sizeof(value));
    }
    g_waveRuntime.model = ((BuiltInModel *)(allocation + 1));
    g_waveRuntime.allocation->mesh = g_waveRuntime.model;
    g_waveRuntime.model->flags = 0;
    g_waveRuntime.model->vertices = ((BuiltInModelVertex *)(((SHEN_BYTE *)(allocation)) + 0x80));
    g_waveRuntime.model->vertexCount = count;
    g_waveRuntime.model->polygons = ((uint16_t *)(g_waveRuntime.model->vertices + count));
    g_waveRuntime.model->centre.x = 0.0f;
    g_waveRuntime.model->centre.y = 0.0f;
    g_waveRuntime.model->centre.z = 0.0f;
    g_waveRuntime.model->radius = 35.35f;
    WaveInitializeVertices(g_waveRuntime.model->vertices, size);
    g_waveRuntime.mesh = g_waveRuntime.model->vertices;
    g_waveRuntime.gridSize = size;
    WaveBuildSquarePolygons(g_waveRuntime.model->polygons, source, size);
    return allocation;

}
}

float WaveEvaluate(int32_t phase);

float WaveEvaluate(int32_t phase) {
    float fourth;
    const uint32_t angle = phase;
    const float first = SinFixed(((int32_t)(angle * 22)));
    const float second = SinFixed(((int32_t)(angle * 31)));
    float value = SHEN_FMA(0.29999998f, first, second * 0.36999997f);
    const float third = SinFixed(((int32_t)(angle * 103)));
    value = SHEN_FMA(0.14999999f, third, value);
    fourth = SinFixed(((int32_t)(angle * 147)));
    return SHEN_FMA(0.17999999f, fourth, value);
}

void Wave_UpdateGrid(float amplitude, int32_t phaseStep, int32_t uOffset, int32_t vOffset) {
    int32_t half;
    int32_t i;
    BuiltInModelVertex *vertex;
    float *height;
    int32_t row;
    if (!g_waveRuntime.mesh) {
        if (g_waveRuntime.records) {
            g_waveRuntime.records->amplitude = amplitude;
            g_waveRuntime.records->phaseStep = phaseStep;
        }
        return;
    }
    half = (g_waveRuntime.requestedGridSize + 1) / 2;
    g_waveRuntime.minimumHeight = 10.0f;
    amplitude *= 0.5f;
    for (i = 0; i < half; ++i) {
        const float value = WaveEvaluate(((int32_t)(g_waveRuntime.phase + ((uint32_t)(i)) * 60))) * amplitude;
        g_waveRuntime.heightTable[i] = value;
        g_waveRuntime.heightTable[g_waveRuntime.requestedGridSize - i - 1] = value;
        if (g_waveRuntime.minimumHeight > value)
            g_waveRuntime.minimumHeight = value;
    }
    if (0.0f > g_waveRuntime.minimumHeight)
        g_waveRuntime.minimumHeight *= 2.0f;
    g_waveRuntime.phase += ((uint32_t)(phaseStep));
    vertex = ((BuiltInModelVertex *)(g_waveRuntime.mesh));
    height = g_waveRuntime.heightTable;
    for (row = 0; row < g_waveRuntime.gridSize; ++row) {
        int32_t column;
        const float rowHeight = *height++;
        const float *columnHeight = g_waveRuntime.heightTable;
        for (column = 0; column < g_waveRuntime.gridSize; ++column) {
            vertex->position.y = rowHeight + *columnHeight++;
            ++vertex;
        }
    }
    if (uOffset < 0)
        uOffset += g_waveRuntime.periodU;
    {
uint16_t **const references = ((uint16_t **)(g_waveRuntime.uvReferences));
    if (*references[0] > g_waveRuntime.periodU * 4)
        uOffset -= g_waveRuntime.periodU * 2;
    if (vOffset < 0)
        vOffset += g_waveRuntime.periodV;
    if (references[0][1] > g_waveRuntime.periodV * 4)
        vOffset -= g_waveRuntime.periodV * 2;
    { uint32_t i = 0;
for (; i < g_waveRuntime.uvReferenceCount; ++i) {
        uint16_t *const uv = references[i];
        uv[0] = uv[0] + uOffset;
        uv[1] = uv[1] + vOffset;
    }
}

}
}

static void WaveFlipWinding() {
    int32_t i;
    uint16_t **cursor = ((uint16_t **)(g_waveRuntime.rowOffsets));
    for (i = 0; i < g_waveRuntime.gridSize - 1; ++i) {
        uint16_t *const count = *cursor++;
        *count = -((int16_t)(*count));
    }
}

static int32_t WaveTileVisible(const Vector3 *eye, const Vector3 *tile) {
    if (g_waveRuntime.enabled && !(eye->y - tile->y > 3.5f)) {
        const float dx = eye->x - tile->x;
        const float dz = eye->z - tile->z;
        if (SHEN_FMA(dx, dx, dz * dz) > 4999.904f)
            return 0;
    }
    return 1;
}

void Wave_DrawGrid(const Vector3 *position) {
    if (MT5_TestPrimaryClipSphere(position, 35.35f)) {
        Matrix4x4_Push(nullptr);
        TranslateVector(position);
        MT5_DrawBuiltInOpaque(g_waveRuntime.drawRoot);
        Matrix4x4_Pop(1);
    }
}

static void WaveDrawPlacement(void * unused) {
    Vector3 eye;
    bool flipped;
    Vector3 tile;
    int32_t row;
    const int32_t countX = g_waveRuntime.placementCountX;
    const int32_t countZ = g_waveRuntime.placementCountZ;
    g_waveRuntime.origin.x = g_waveRuntime.placementPosition.x;
    g_waveRuntime.origin.y = g_waveRuntime.placementPosition.y;
    g_waveRuntime.origin.z = g_waveRuntime.placementPosition.z;
    g_waveRuntime.origin.x -= 25.0f;
    g_waveRuntime.origin.z -= 25.0f;
    g_waveRuntime.extent.x = ((float)(countX)) * 50.0f;
    g_waveRuntime.extent.y = ((float)(countZ)) * 50.0f;

    CAME_GetEyePosition(&eye);
    flipped = Wave_GetHeight(&eye) > eye.y;
    if (flipped)
        WaveFlipWinding();

    tile.y = g_waveRuntime.placementPosition.y;
    tile.z = g_waveRuntime.placementPosition.z;
    for (row = 0; row < countZ; ++row) {
        int32_t column;
        tile.x = g_waveRuntime.placementPosition.x;
        for (column = 0; column < countX; ++column) {
            if (MT5_TestPrimaryClipSphere(&tile, 35.35f)) {
                Matrix4x4_Push(nullptr);
                TranslateVector(&tile);
                if (WaveTileVisible(&eye, &tile))
                    MT5_DrawBuiltInOpaque(g_waveRuntime.drawRoot);
                else {
                    Matrix4x4_preTranslate(0.0f, g_waveRuntime.minimumHeight, 0.0f);
                    MT5_DrawBuiltInOpaque(g_waveRuntime.primarySource);
                }
                if (g_waveRuntime.secondarySource) {
                    Matrix4x4_preTranslate(0.0f, -4.0f, 0.0f);
                    MT5_DrawBuiltInOpaque(g_waveRuntime.secondarySource);
                }
                Matrix4x4_Pop(1);
            }
            tile.x += 50.0f;
        }
        tile.z += 50.0f;
    }
    if (flipped)
        WaveFlipWinding();
}

void Wave_SubmitGrid(TaskData *);

void Wave_SubmitGrid(TaskData * unused) {
    SubmitRenderCallback(WaveDrawPlacement, nullptr);
}

static void WaveDrawAt(const Vector3 *position, int32_t countX, int32_t countZ) {
    Vector3 eye;
    bool flipped;
    Vector3 tile;
    int32_t row;
    g_waveRuntime.origin.x = position->x;
    g_waveRuntime.origin.y = position->y;
    g_waveRuntime.origin.z = position->z;
    g_waveRuntime.origin.x -= 25.0f;
    g_waveRuntime.origin.z -= 25.0f;
    g_waveRuntime.extent.x = ((float)(countX)) * 50.0f;
    g_waveRuntime.extent.y = ((float)(countZ)) * 50.0f;

    CAME_GetEyePosition(&eye);
    flipped = Wave_GetHeight(&eye) > eye.y;
    if (flipped)
        WaveFlipWinding();

    tile.y = position->y;
    tile.z = position->z;
    for (row = 0; row < countZ; ++row) {
        int32_t column;
        tile.x = position->x;
        for (column = 0; column < countX; ++column) {
            if (MT5_TestPrimaryClipSphere(&tile, 35.35f)) {
                Matrix4x4_Push(nullptr);
                TranslateVector(&tile);
                if (WaveTileVisible(&eye, &tile))
                    MT5_DrawBuiltInOpaque(g_waveRuntime.drawRoot);
                else {
                    Matrix4x4_preTranslate(0.0f, g_waveRuntime.minimumHeight, 0.0f);
                    MT5_DrawBuiltInOpaque(g_waveRuntime.primarySource);
                }
                Matrix4x4_Pop(1);
            }
            tile.x += 50.0f;
        }
        tile.z += 50.0f;
    }
    if (flipped)
        WaveFlipWinding();
}

static void WaveDrawTest(void * unused) {
    const Vector3 position = {-25.0f, -2.1f, -215.0f};
    WaveDrawAt(&position, 2, 8);
}

void Wave_UpdateTest(TaskData *);

void Wave_UpdateTest(TaskData * unused) {
    Wave_UpdateGrid(g_waveTestAmplitude, g_waveTestPhaseStep, 0, g_waveTestUvStep);
    SubmitRenderCallback(WaveDrawTest, nullptr);
}

#if SHENMUE_IS_DEMO
int32_t Wave_GetTerrainCameraAdjustmentEnabled() {
    return g_terrainCameraAdjustmentEnabled;
}
#endif

static float WaveEdgeSide(const Vector3 *a, const Vector3 *b, const Vector3 *point) {
    const float first = (b->x - a->x) * (point->z - a->z);
    const float second = (b->z - a->z) * (point->x - a->x);
    return first - second;
}

static int32_t WaveInTriangle(const Vector3 *a, const Vector3 *b, const Vector3 *c, const Vector3 *point) {
    const float first = WaveEdgeSide(a, b, point);
    if (first > 0.0f) {
        if (0.0f > WaveEdgeSide(b, c, point))
            return 0;
        if (0.0f > WaveEdgeSide(c, a, point))
            return 0;
    } else if (0.0f > first) {
        if (WaveEdgeSide(b, c, point) > 0.0f)
            return 0;
        if (WaveEdgeSide(c, a, point) > 0.0f)
            return 0;
    } else if (WaveEdgeSide(b, c, point) > 0.0f) {
        if (0.0f > WaveEdgeSide(c, a, point))
            return 0;
    } else if (WaveEdgeSide(c, a, point) > 0.0f) {
        return 0;
    }
    return 1;
}

static int32_t WaveInQuad(const Vector3 *a, const Vector3 *b, const Vector3 *c, const Vector3 *d, const Vector3 *point) {
    const float first = WaveEdgeSide(a, b, point);
    if (first > 0.0f) {
        if (0.0f > WaveEdgeSide(b, c, point) || 0.0f > WaveEdgeSide(c, d, point) || 0.0f > WaveEdgeSide(d, a, point))
            return 0;
    } else if (0.0f > first) {
        if (WaveEdgeSide(b, c, point) > 0.0f || WaveEdgeSide(c, d, point) > 0.0f || WaveEdgeSide(d, a, point) > 0.0f)
            return 0;
    } else if (WaveEdgeSide(b, c, point) > 0.0f) {
        if (0.0f > WaveEdgeSide(c, d, point) || 0.0f > WaveEdgeSide(d, a, point))
            return 0;
    } else if (WaveEdgeSide(c, d, point) > 0.0f || WaveEdgeSide(d, a, point) > 0.0f) {
        return 0;
    }
    return 1;
}

static int32_t WaveFindGridTriangle(Vector3 *output, const Vector3 *point) {
    float scale;
    int32_t column;
    int32_t row;
    if (-25.0f > point->x || point->x > 25.0f || -25.0f > point->z || point->z > 25.0f)
        return 0;
    scale = ((float)(g_waveRuntime.gridSize - 1)) / 50.0f;
    column = TruncateToInt32((point->x + 25.0f) * scale);
    row = TruncateToInt32((point->z + 25.0f) * scale);
    {
BuiltInModelVertex *const first = ((BuiltInModelVertex *)(g_waveRuntime.mesh)) + row * g_waveRuntime.gridSize + column;
    BuiltInModelVertex *const second = first + g_waveRuntime.gridSize;
    BuiltInModelVertex *const third = first + 1;
    if (WaveInTriangle(&first->position, &second->position, &third->position, point)) {
        output[0] = first->position;
        output[1] = second->position;
        output[2] = third->position;
    } else {
        output[0] = second->position;
        output[1] = third->position;
        output[2] = (second + 1)->position;
    }
    return 1;

}
}

static int32_t WaveFindRecordTriangle(TrwvWaveRecord *record, Vector3 *output, const Vector3 *point) {
    int32_t row;
    BuiltInModelVertex *rowStart = ((BuiltInModelVertex *)(record->vertices));
    const int32_t rows = record->rows - 1;
    const int32_t columns = record->columns;
    for (row = 0; row < rows; ++row) {
        BuiltInModelVertex *first = rowStart;
        BuiltInModelVertex *second = first + columns;
        if (WaveInQuad(&first->position, &(second - 1)->position, &(second + columns - 1)->position, &second->position, point)) {
            int32_t column;
            BuiltInModelVertex *third = first + 1;
            BuiltInModelVertex *fourth = second + 1;
            for (column = 0; column < columns - 1; ++column) {
                if (WaveInQuad(&first->position, &third->position, &fourth->position, &second->position, point)) {
                    if (WaveInTriangle(&first->position, &third->position, &fourth->position, point)) {
                        output[0] = first->position;
                        output[1] = third->position;
                        output[2] = fourth->position;
                    } else {
                        output[0] = third->position;
                        output[1] = fourth->position;
                        output[2] = second->position;
                    }
                    return 1;
                }
                ++first;
                ++second;
                ++third;
                ++fourth;
            }
        }
        rowStart += columns;
    }
    return 0;
}

float Wave_GetHeight(const Vector3 *position) {
    float height = 0.0f;
    Vector3 point;
    Vector3 triangle[3];
    if (g_waveRuntime.mesh) {
        const float x = position->x - g_waveRuntime.origin.x;
        const float z = position->z - g_waveRuntime.origin.z;
        if (!(g_waveRuntime.origin.x > position->x) && !(x > g_waveRuntime.extent.x) && !(g_waveRuntime.origin.z > position->z) &&
            !(z > g_waveRuntime.extent.y)) {
            const int32_t tileX = (int32_t)(x / 50.0f);
            const int32_t tileZ = (int32_t)(z / 50.0f);
            point.x = (x - ((float)(tileX)) * 50.0f) + -25.0f;
            point.y = g_waveRuntime.origin.y;
            point.z = (z - ((float)(tileZ)) * 50.0f) + -25.0f;
            if (WaveFindGridTriangle(triangle, &point)) {
                const float dyBA = triangle[1].y - triangle[0].y;
                const float dzCB = triangle[2].z - triangle[1].z;
                const float dzBA = triangle[1].z - triangle[0].z;
                const float dyCB = triangle[2].y - triangle[1].y;
                const float dxAB = triangle[0].x - triangle[1].x;
                const float dxBC = triangle[1].x - triangle[2].x;
                const float nx = dzCB * dyBA - dzBA * dyCB;
                const float ny = dzCB * dxAB - dxBC * dzBA;
                const float nz = dxBC * dyBA - dxAB * dyCB;
                const float dot = SHEN_FMA(triangle[0].z, nz, SHEN_FMA(triangle[0].x, nx, ny * triangle[0].y));
                if (ny != 0.0f)
                    height = ((dot - nx * point.x) - nz * point.z) / ny + point.y;
            }
        }
    } else if (g_waveRuntime.records) {
        point.x = position->x - g_waveRuntime.origin.x;
        point.y = g_waveRuntime.origin.y;
        point.z = position->z - g_waveRuntime.origin.z;
        if (WaveFindRecordTriangle(g_waveRuntime.records, triangle, &point)) {
            const float dyBA = triangle[1].y - triangle[0].y;
            const float dzCB = triangle[2].z - triangle[1].z;
            const float dzBA = triangle[1].z - triangle[0].z;
            const float dyCB = triangle[2].y - triangle[1].y;
            const float dxAB = triangle[0].x - triangle[1].x;
            const float dxBC = triangle[1].x - triangle[2].x;
            const float nx = dzCB * dyBA - dzBA * dyCB;
            const float ny = dzCB * dxAB - dxBC * dzBA;
            const float nz = dxBC * dyBA - dxAB * dyCB;
            const float dot = SHEN_FMA(triangle[0].z, nz, SHEN_FMA(triangle[0].x, nx, ny * triangle[0].y));
            if (ny != 0.0f)
                height = ((dot - nx * point.x) - nz * point.z) / ny + point.y;
        }
    }
    return height;
}



#endif
