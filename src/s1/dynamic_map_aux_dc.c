#include "shenmue_dc.h"
#include "s1/dynamic_map_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"

void DYNM_ReleaseAuxiliary(int32_t index) {
    if (g_dynamicMapAuxiliary[(int16_t)(index)].clipCells)
        HLib_FreeTaskDataDefault(((TaskData *)(g_dynamicMapAuxiliary[(int16_t)(index)].clipCells)));
    if (g_dynamicMapAuxiliary[(int16_t)(index)].pathData)
        HLib_FreeTaskDataDefault(((TaskData *)(g_dynamicMapAuxiliary[(int16_t)(index)].pathData)));
    g_dynamicMapAuxiliary[(int16_t)(index)].clipCells = nullptr;
    g_dynamicMapAuxiliary[(int16_t)(index)].clipCellCount = 0;
    g_dynamicMapAuxiliary[(int16_t)(index)].clipCellsReady = 0;
    g_dynamicMapAuxiliary[(int16_t)(index)].pathCellCount = 0;
    g_dynamicMapAuxiliary[(int16_t)(index)].pathData = nullptr;
}

void DYNM_InitializeAuxiliary() {
    int32_t index;
    DynamicMapAuxiliary *slot = g_dynamicMapAuxiliary;
    for (index = 0; index < 32; ++index) {
        slot->clipCells = nullptr;
        slot->clipCellCount = 0;
        slot->clipCellsReady = 0;
        ++slot;
    }
}

void DYNM_SetClipCells(DynamicMapClipCell *cells, int16_t index) {
    g_dynamicMapAuxiliary[index].clipCells = cells;
}

DynamicMapClipCell *DYNM_GetClipCells(int16_t index) {
    return g_dynamicMapAuxiliary[index].clipCells;
}

void DYNM_SetClipCellCount(int32_t count, int16_t index) {
    g_dynamicMapAuxiliary[index].clipCellCount = count;
}

int32_t DYNM_GetClipCellCount(int16_t index) {
    return g_dynamicMapAuxiliary[index].clipCellCount;
}

#include "s1/map_frustum_dc.h"

#include "common/math_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include <mathf.h>

void COLS_UpdateMapFrustum() {
    Vector3 position;
    Vector3 eye;
    Vector3 localEye;
    Vector2 sineCosine;
    Vector2s localCell;
    Vector2s worldCell;
    int32_t count;
    MapOcclusionColumn *column;
    int32_t distanceTier;
    uint32_t useCellRuns;
    int32_t index;
    DynamicMapAuxiliary *auxiliary;
    const float distance = CAME_GetPrimaryLodDistance();
    const int32_t cameraYaw = ReturnCurrentFixed16Angle();
    float eyeY;
    float *cosine;
    float *sine;
    CAME_GetEyePosition(&eye);
    eyeY = eye.y;
    g_mapOccluderCount = 0;
    column = g_mapOcclusionColumns;
    count = kMapOcclusionColumnCount;
    while (count-- > 0) {
        column->owner = kMapOcclusionClearOwner;
        column->depth = 20000.0f;
        ++column;
    }

    DYNM_GetClipCellCoordinates(&eye, &worldCell);
    distanceTier = DYNM_GetClipDistanceTier(distance);
    useCellRuns = 0;
    if (MAPCTRL_GetRuntimeFlags() & 1U)
        useCellRuns = 1;
    auxiliary = g_dynamicMapAuxiliary;
    cosine = &sineCosine.y;
    sine = &sineCosine.x;
    index = 0;
    do {
        int32_t yaw;
        const DynamicMapClipCell *cells = auxiliary->clipCells;
        if (!cells)
            auxiliary->clipCellsReady = 0;
        if (!auxiliary->clipCellsReady)
            continue;
        Matrix4x4_Push(nullptr);

        DYNM_GetMapPosition(&position, ((int16_t)(index)));
        yaw = DYNM_GetMapYaw(((int16_t)(index)));
        if (!useCellRuns) {
            if (position.x != 0.0f || position.y != 0.0f || position.z != 0.0f || yaw) {
                Matrix4x4_preTranslate(position.x, position.y, position.z);
                Matrix4x4_RotateAroundY_Wrapper(yaw);
            }
            count = auxiliary->clipCellCount;
            while (count-- > 0) {
                COLS_ProjectMapOccluder(cells, eyeY, g_mapOccluderCount);
                ++cells;
            }
        } else {
            const Vector2s *offsets;
            int16_t direction;
            int32_t offsetCount;
            const DynamicMapClipCellRun *run;
            int32_t runCount;
            int32_t runIndex;
            int32_t cellCount;
            int16_t cellX;
            int16_t cellZ;
            if (position.x != 0.0f || position.y != 0.0f || position.z != 0.0f || yaw == 0) {
                float x;
                float z;
                z = eye.z - position.z;
                x = eye.x - position.x;
                CalculateFixedSinCos(((uint32_t)(yaw)), &sineCosine);
                localEye.x = *sine * z + x * *cosine;
                localEye.z = *cosine * z - *sine * x;
                DYNM_GetClipCellCoordinates(&localEye, &localCell);
                Matrix4x4_preTranslate(position.x, position.y, position.z);
                Matrix4x4_RotateAroundY_Wrapper(yaw);
                cellX = localCell.x;
                cellZ = localCell.y;
            } else {
                cellX = worldCell.x;
                cellZ = worldCell.y;
            }
            direction = ((int16_t)(((((uint32_t)(cameraYaw)) - ((uint32_t)(yaw))) & 0xffffU) >> 12));
            offsets = DYNM_GetDirectionalClipOffsets(direction);
            offsetCount = DYNM_GetDirectionalClipCount(direction, distanceTier);
            runCount = auxiliary->pathCellCount;
            run = ((const DynamicMapClipCellRun *)(auxiliary->pathData));
            for (runIndex = 0; runIndex < runCount; ++runIndex, ++run) {
                int32_t offset;
                const Vector2s *candidate = offsets;
                int16_t deltaX = run->cellX - cellX;
                int16_t deltaZ = run->cellZ - cellZ;
                for (offset = 0; offset < offsetCount; ++offset, ++candidate) {
                    if (deltaX == candidate->x && deltaZ == candidate->y) {
                        const DynamicMapClipCell *cell = cells + run->firstIndex;
                        cellCount = run->count;
                        while (cellCount-- > 0) {
                            COLS_ProjectMapOccluder(cell, eyeY, g_mapOccluderCount);
                            ++cell;
                        }
                        break;
                    }
                }
            }
        }
        Matrix4x4_Pop(1);
    } while (++index, ++auxiliary, index < 32);
}

void COLS_WriteMapOccluder(float x, float depth, float radius, int32_t owner) {
    float inverseDepth;
    int32_t first;
    int32_t last;
    MapOcclusionColumn *columns;
    MapOcclusionColumn *column;
    int32_t index;
    ++g_mapOccluderCount;
    inverseDepth = 1.0f / depth;
    first = ((int32_t)(((x - radius) * inverseDepth) * ((float)(kMapOcclusionHalfWidth))));
    last = ((int32_t)(((x + radius) * inverseDepth) * ((float)(kMapOcclusionHalfWidth))));
    if (first < -kMapOcclusionHalfWidth)
        first = -kMapOcclusionHalfWidth;
    else if (first > kMapOcclusionHalfWidth)
        first = kMapOcclusionHalfWidth;
    if (last > kMapOcclusionHalfWidth)
        last = kMapOcclusionHalfWidth;
    else if (last < -kMapOcclusionHalfWidth)
        last = -kMapOcclusionHalfWidth;
    last += kMapOcclusionHalfWidth;
    columns = g_mapOcclusionColumns;
    column = &columns[last];
    first += kMapOcclusionHalfWidth;
    --last;
    if (depth < column->depth) {
        column->owner = owner;
        column->depth = depth;
    } else if (columns[first].owner == column->owner) {
        return;
    }
    --column;
    last -= first;
    index = last;
    while (index-- >= 0) {
        if (depth < column->depth) {
            column->owner = owner;
            column->depth = depth;
        }
        --column;
    }
}

int32_t COLS_TestWorldOcclusionSphere(const Vector3 *position, float radius) {
    float depth;
    int32_t first;
    float nearDepth;
    int32_t last;
    float x;
    MapOcclusionColumn *columns;
    MapOcclusionColumn *column;
    Vector3 view;
    Matrix4x4_TransformPoint(position, &view);
    depth = -view.z;
    x = view.x;
    if (!(depth > 0.0f))
        return 1;
    first = ((int32_t)(((x - radius) / depth) * ((float)(kMapOcclusionHalfWidth))));
    nearDepth = depth - radius;
    if (first < -kMapOcclusionHalfWidth)
        first = -kMapOcclusionHalfWidth;
    else if (first > kMapOcclusionHalfWidth)
        first = kMapOcclusionHalfWidth;
    first += kMapOcclusionHalfWidth;
    columns = g_mapOcclusionColumns;
    if (!(nearDepth > columns[first].depth))
        return 1;
    last = ((int32_t)(((radius + x) / depth) * ((float)(kMapOcclusionHalfWidth))));
    if (last > kMapOcclusionHalfWidth)
        last = kMapOcclusionHalfWidth;
    else if (last < -kMapOcclusionHalfWidth)
        last = -kMapOcclusionHalfWidth;
    last += kMapOcclusionHalfWidth;
    column = &columns[last];
    --last;
    if (!(nearDepth > column->depth))
        return 1;
    --column;
    last -= first;
    while (last-- >= 0) {
        if (!(nearDepth > column->depth))
            return 1;
        --column;
    }
    return 0;
}

int32_t COLS_TestViewOcclusionSphere(const Vector3 *position, float radius) {
    float depth;
    int32_t first;
    float nearDepth;
    int32_t last;
    float x;
    MapOcclusionColumn *columns;
    MapOcclusionColumn *column;
    depth = position->z;
    x = position->x;
    if (!(depth > 0.0f))
        return 1;
    first = ((int32_t)(((x - radius) / depth) * ((float)(kMapOcclusionHalfWidth))));
    nearDepth = depth - radius;
    if (first < -kMapOcclusionHalfWidth)
        first = -kMapOcclusionHalfWidth;
    else if (first > kMapOcclusionHalfWidth)
        first = kMapOcclusionHalfWidth;
    first += kMapOcclusionHalfWidth;
    columns = g_mapOcclusionColumns;
    if (!(nearDepth > columns[first].depth))
        return 1;
    last = ((int32_t)(((radius + x) / depth) * ((float)(kMapOcclusionHalfWidth))));
    if (last > kMapOcclusionHalfWidth)
        last = kMapOcclusionHalfWidth;
    else if (last < -kMapOcclusionHalfWidth)
        last = -kMapOcclusionHalfWidth;
    last += kMapOcclusionHalfWidth;
    column = &columns[last];
    --last;
    if (!(nearDepth > column->depth))
        return 1;
    --column;
    last -= first;
    while (last-- >= 0) {
        if (!(nearDepth > column->depth))
            return 1;
        --column;
    }
    return 0;
}

void DYNM_SetClipCellsReady(int32_t enabled, int16_t index) {
    if (!g_dynamicMapAuxiliary[index].clipCells) {
        g_dynamicMapAuxiliary[index].clipCellsReady = 0;
        return;
    }
    g_dynamicMapAuxiliary[index].clipCellsReady = enabled;
}

int32_t DYNM_GetClipCellsReady(int16_t index) {
    return g_dynamicMapAuxiliary[index].clipCellsReady;
}

void DYNM_SetAllClipCellsReady(int32_t enabled) {
    int32_t index;
    for (index = 0; index < 32; ++index)
        DYNM_SetClipCellsReady(enabled, ((int16_t)(index)));
}

void DYNM_SetDynamicCellRuns(DynamicMapClipCellRun *runs, int16_t index) {
    g_dynamicMapAuxiliary[index].pathData = runs;
}

DynamicMapClipCellRun *DYNM_GetDynamicCellRuns(int16_t index) {
    return ((DynamicMapClipCellRun *)(g_dynamicMapAuxiliary[index].pathData));
}

void DYNM_SetDynamicCellRunCount(int32_t count, int16_t index) {
    g_dynamicMapAuxiliary[index].pathCellCount = count;
}

int32_t DYNM_GetDynamicCellRunCount(int16_t index) {
    return g_dynamicMapAuxiliary[index].pathCellCount;
}

#endif
