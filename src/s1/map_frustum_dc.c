#include "shenmue_dc.h"
#include "s1/map_frustum_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "common/matrix_stack_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/came_dc.h"

#include <mathf.h>

MapOcclusionColumn g_mapOcclusionColumns[257] = SHEN_ZERO;
int32_t g_mapOccluderCount = 0;
float g_mapOcclusionDistance = 0.0f;
float g_mapOcclusionHorizontalTangent = 0.0f;
float g_mapOcclusionVerticalTangent = 0.0f;
float g_mapOcclusionEyeY = 0.0f;

int32_t COLS_GetMapOccluderCount() {
    return g_mapOccluderCount;
}

#if SHENMUE_IS_DEMO
int32_t COLS_ReturnZero_3() {
    return 0;
}
#endif

#if SHENMUE_IS_DEMO
void COLS_NoOp_14() {
}
#endif

#if SHENMUE_IS_DEMO
int32_t COLS_ReturnOne_2() {
    return 1;
}
#endif

#if SHENMUE_IS_DEMO
void COLS_NoOp_15() {
}
#endif

#if SHENMUE_IS_DEMO
void COLS_NoOp_16() {
}
#endif

#if SHENMUE_IS_DEMO
void COLS_NoOp_17() {
}
#endif

int32_t COLS_TestWorldOcclusionSphere(const Vector3 *position, float radius) {
    float depth;
    int32_t first;
    float nearDepth;
    int32_t last;
    int32_t index;
    Vector3 view;
    Matrix4x4_TransformPoint(position, &view);
    depth = -(view.z * 1.0f);
    if (!(depth > 0.0f))
        return 1;
    first = ((int32_t)(((view.x - radius) / depth) * 128.0f));
    nearDepth = depth - radius;
    if (first < -128)
        first = -128;
    else if (first > 128)
        first = 128;
    first += 128;
    if (!(nearDepth > g_mapOcclusionColumns[first].depth))
        return 1;
    last = ((int32_t)(((radius + view.x) / depth) * 128.0f));
    if (last > 128)
        last = 128;
    else if (last < -128)
        last = -128;
    last += 128;
    if (!(nearDepth > g_mapOcclusionColumns[last].depth))
        return 1;
    for (index = last - 1; index >= first; --index) {
        if (!(nearDepth > g_mapOcclusionColumns[index].depth))
            return 1;
    }
    return 0;
}

int32_t COLS_TestViewOcclusionSphere(const Vector3 *position, float radius) {
    int32_t first;
    float nearDepth;
    int32_t last;
    int32_t index;
    const float depth = -(position->z * 1.0f);
    if (!(depth > 0.0f))
        return 1;
    first = ((int32_t)(((position->x - radius) / depth) * 128.0f));
    nearDepth = depth - radius;
    if (first < -128)
        first = -128;
    else if (first > 128)
        first = 128;
    first += 128;
    if (!(nearDepth > g_mapOcclusionColumns[first].depth))
        return 1;
    last = ((int32_t)(((radius + position->x) / depth) * 128.0f));
    if (last > 128)
        last = 128;
    else if (last < -128)
        last = -128;
    last += 128;
    if (!(nearDepth > g_mapOcclusionColumns[last].depth))
        return 1;
    for (index = last - 1; index >= first; --index) {
        if (!(nearDepth > g_mapOcclusionColumns[index].depth))
            return 1;
    }
    return 0;
}

#if SHENMUE_IS_DEMO
void COLS_SetMapOccluderCount(int32_t value) {
    g_mapOccluderCount = value;
}
#endif

void COLS_WriteMapOccluder(float x, float depth, float radius, int32_t owner) {
    float inverseDepth;
    int32_t first;
    int32_t last;
    MapOcclusionColumn *column;
    int32_t index;
    ++g_mapOccluderCount;
    inverseDepth = 1.0f / depth;
    first = ((int32_t)(((x - radius) * inverseDepth) * 128.0f));
    last = ((int32_t)(((x + radius) * inverseDepth) * 128.0f));
    if (first < -128)
        first = -128;
    else if (first > 128)
        first = 128;
    if (last > 128)
        last = 128;
    else if (last < -128)
        last = -128;
    first += 128;
    last += 128;
    column = &g_mapOcclusionColumns[last];
    if (depth < column->depth) {
        column->owner = owner;
        column->depth = depth;
    } else if (g_mapOcclusionColumns[first].owner == column->owner) {
        return;
    }
    for (index = last - 1; index >= first; --index) {
        MapOcclusionColumn *previous = &(g_mapOcclusionColumns[index]);
        if (depth < previous->depth) {
            previous->owner = owner;
            previous->depth = depth;
        }
    }
}

void COLS_ProjectMapOccluder(const DynamicMapClipCell *cell, int32_t owner) {
    float radius;
    float farDepth;
    float horizontal;
    float vertical;
    Vector3 point;
    Vector3 view;
    point.x = cell->position.x;
    point.y = g_mapOcclusionEyeY;
    point.z = cell->position.z;
    njCalcPoint(nullptr, &point, &view);
    if (!(view.z < 0.0f))
        return;
    point.y = cell->position.y;
    radius = cell->radius;
    njCalcPoint(nullptr, &point, &view);
    if (!(view.z < 0.0f))
        return;
    view.z *= -1.0f;
    farDepth = view.z + radius;
    if (!(farDepth > 0.0f) || !(view.z - radius < g_mapOcclusionDistance))
        return;
    horizontal = SHEN_FMA(farDepth, g_mapOcclusionHorizontalTangent, radius);
    if (!(view.x > -horizontal) || !(view.x < horizontal))
        return;
    vertical = SHEN_FMA(farDepth, g_mapOcclusionVerticalTangent, radius);
    if (view.y > -vertical && view.y < vertical)
        COLS_WriteMapOccluder(view.x, view.z, radius, owner);
}

void COLS_UpdateMapFrustum() {
    Vector3 eye;
    int32_t index;
    g_mapOcclusionDistance = CAME_GetPrimaryLodDistance();
    g_mapOcclusionHorizontalTangent = CAME_GetHorizontalCullTangent();
    g_mapOcclusionVerticalTangent = CAME_GetVerticalCullTangent();

    CAME_GetEyePosition(&eye);
    g_mapOcclusionEyeY = eye.y;
    g_mapOccluderCount = 0;
    {
        MapOcclusionColumn *column;
        for (column = &g_mapOcclusionColumns[0]; column != &g_mapOcclusionColumns[0] + sizeof(g_mapOcclusionColumns) / sizeof(g_mapOcclusionColumns[0]); ++column) {
            (*column).owner = 0x10000;
            (*column).depth = 20000.0f;
        }
    }
    for (index = 0; index < 32; ++index) {
        DynamicMapAuxiliary *auxiliary = &(g_dynamicMapAuxiliary[index]);
        const DynamicMapClipCell *cell = auxiliary->clipCells;
        if (!cell)
            auxiliary->clipCellsReady = 0;
        if (auxiliary->clipCellsReady) {
            Vector3 position;
            int32_t yaw;
            int32_t count;
            Matrix4x4_Push(nullptr);
            position = g_dynamicMapSlots[index].position;
            if (position.x != 0.0f || position.y != 0.0f || position.z != 0.0f)
                njTranslate(nullptr, position.x, position.y, position.z);
            yaw = g_dynamicMapSlots[index].yaw;
            if (yaw)
                njRotateY(nullptr, yaw);
            for (count = auxiliary->clipCellCount; count > 0; --count, ++cell)
                COLS_ProjectMapOccluder(cell, g_mapOccluderCount);
            Matrix4x4_Pop(1);
        }
    }
}

#endif
