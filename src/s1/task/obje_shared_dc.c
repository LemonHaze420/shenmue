#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/obje_render_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/map_frustum_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/obje_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/lighting_dc.h"
#include "s1/task/drwp_dc.h"
#include "s1/task/effe_owner_dc.h"
#endif

#if SHENMUE_IS_DEMO
float g_fCurrWorldToGridFactor = 0.0f;
#endif
Vector3 g_objeCameraPosition = SHEN_ZERO;
#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
Matrix4x4 g_mapClipBaseMatrix = SHEN_ZERO;
#endif
int32_t g_ActiveGridTier = 0;
int32_t g_shouldUseLODVisibilityThisFrame = 0;
int16_t g_objeCameraGridX = 0;
int16_t g_objeCameraGridZ = 0;
#if SHENMUE_IS_S1
Vector2s g_objeCameraCell = SHEN_ZERO;
#if !defined(SHENMUE_S1_SHC)
Matrix4x4 g_mapAlphaClipBaseMatrix = SHEN_ZERO;
#endif
#endif

Task *OBJE_Init_int16_t(int16_t queue) {
    Task *const task = HLib_EnqueueTaskWithParameter(OBJE_Callback, queue, 5, sizeof(ObjectTaskWork));
    ObjectTaskWork *const work = ((ObjectTaskWork *)(HLib_GetTaskDataForTask(task)));
    work->state = 0;
    return task;
}

void OBJE_Callback(TaskData *data) {
#if SHENMUE_IS_S1
    if (!g_bShouldDraw)
        return;
#endif
    OBJE_Update(data);
}

void OBJE_Update(TaskData *taskData) {
#if SHENMUE_IS_DEMO
    g_fCurrWorldToGridFactor = g_mapBlockScale;
#endif
    g_shouldUseLODVisibilityThisFrame = COLS_GetMapOccluderCount();
#if SHENMUE_IS_DEMO
    g_ActiveGridTier = OBJE_GetGridTier(g_CurrLODDistance_0);
#else
    g_ActiveGridTier = DYNM_GetClipDistanceTier(g_mapPrimaryClipDistance);
#endif
    SubmitRenderCallback(OBJE_DrawStaticMaps, nullptr);
    SubmitRenderCallback(OBJE_DrawTransformedMaps, nullptr);
}

#if SHENMUE_IS_DEMO

int32_t OBJE_GetGridTier(float distance) {
    int32_t result = ((int32_t)(g_fCurrWorldToGridFactor * distance));
    if (result < 0)
        result = 0;
    if (result > 10)
        result = 10;
    return result;
}

void OBJE_GetGridCell(const Vector3 *position, ObjectGridCell *cell) {
    float x = position->x * g_fCurrWorldToGridFactor;
    float z = position->z * g_fCurrWorldToGridFactor;
    if (x < 0.0f)
        x -= 1.0f;
    if (z < 0.0f)
        z -= 1.0f;
    cell->x = ((int16_t)(((int32_t)(x))));
    cell->z = ((int16_t)(((int32_t)(z))));
}

void OBJE_DrawStaticMaps(void *param) {
    ObjectGridCell cell;
    int32_t slot;
    CAME_GetEyePosition(&g_objeCameraPosition);

    OBJE_GetGridCell(&g_objeCameraPosition, &cell);
    g_objeCameraGridX = cell.x;
    g_objeCameraGridZ = cell.z;
    for (slot = 0; slot < 32; ++slot) {
        bool debug;
        Mt5Object *const model = DYNM_GetMapModel(((int16_t)(slot)));
        if (!model || !g_dynamicMapSlots[slot].renderEnabled)
            continue;
        Matrix4x4_Push(nullptr);
        debug = g_dbg_draw_enabled && g_dynamicMapSlots[slot].debugDrawFlag;
        if (!g_dynamicMapSlots[slot].staticSceneMode || debug) {
            OBJE_DrawMapModel(model, slot);
            if (debug) {
                Matrix4x4_Pop(1);
                Matrix4x4_Push(nullptr);
                g_is_busy_transform = 1;
                Matrix4x4_Multiply(&g_objectDebugMatrix);
                OBJE_DrawMapModel(model, slot);
                g_is_busy_transform = 0;
            }
        } else {
            const uint32_t direction = ((uint16_t)(g_objeCameraYaw - g_dynamicMapSlots[slot].yaw)) >> 12U;
            const ObjectGridProfile *profile = &(kObjectGridProfiles[direction]);
            const int32_t count = profile->counts[g_ActiveGridTier];
            if (g_shouldUseLODVisibilityThisFrame && g_dynamicMapSlots[slot].occlusionEnabled)
                OBJE_DrawOccludedMapCells(slot, count, profile->cells);
            else
                OBJE_DrawMapCells(slot, count, profile->cells);
        }
        Matrix4x4_Pop(1);
    }
}

void OBJE_DrawTransformedMaps(void *param) {
    int32_t index;
    for (index = 0; index < 32; ++index) {
        uint32_t direction;
        ObjectGridProfile *profile;
        int32_t count;
        const DynamicMapStaticTransform *transform = &(g_dynamicMapStaticTransforms[index]);
        const int32_t slot = transform->sourceMapSlot;
        if (slot == 0x7fff || !transform->enabled || !DYNM_GetMapModel(((int16_t)(slot))))
            continue;
        direction = ((uint16_t)(g_objeCameraYaw - transform->yaw)) >> 12U;
        profile = &(kObjectGridProfiles[direction]);
        count = profile->counts[g_ActiveGridTier];
        Matrix4x4_Push(nullptr);
        if (g_shouldUseLODVisibilityThisFrame && transform->field18)
            OBJE_DrawOccludedTransformedMapCells(slot, index, count, profile->cells);
        else
            OBJE_DrawTransformedMapCells(slot, index, count, profile->cells);
        Matrix4x4_Pop(1);
    }
}

#endif

#if SHENMUE_IS_S1

#if defined(SHENMUE_S1_SHC)
#define OBJE_CELL_INPUTS(count, cells, runs, records) count, cells, runs, records
#else
#define OBJE_CELL_INPUTS(count, cells, runs, records) records, count, cells, runs
#endif

void OBJE_DrawStaticMaps(void *param) {
    int16_t index;
#if defined(SHENMUE_S1_SHC)

    register const float transparent = 1.1920929e-07f;
    register const float opaque = 1.0f;
#endif
    if (!g_framePresentationPermission)
        return;
    CAME_GetEyePosition(&g_objeCameraPosition);
    DYNM_GetClipCellCoordinates(&g_objeCameraPosition, &g_objeCameraCell);
    for (index = 0; index < 32; ++index) {
        DynamicMapEntry *map;
        Vector4 savedColour;
#if defined(SHENMUE_S1_SHC)
        register float savedIntensity;
#else
        float savedIntensity;
#endif
        int32_t savedLightMode;
        int32_t reflected;
        if (!DYNM_GetMapModel(index) || !DYNM_GetRenderEnabled(index))
            continue;
        Matrix4x4_Push(nullptr);
        map = &(g_dynamicMapSlots[index]);

        if (map->drawState) {
            Vector4 colour;
            GetGlobalSceneLighting(&savedColour);
            savedIntensity = GetLightIntensity(0);
#if defined(SHENMUE_S1_SHC)
            colour.x = colour.y = colour.z = colour.w = Weather_GetPublishedAmbient();
            lightSetGlobalSceneLighting(&colour);
            SetLightIntensity(0, Weather_GetPublishedIntensity());
#else
            colour.x = g_weatherPublishedAmbient;
            colour.y = g_weatherPublishedAmbient;
            colour.z = g_weatherPublishedAmbient;
            colour.w = g_weatherPublishedAmbient;
            lightSetGlobalSceneLighting(&colour);
            SetLightIntensity(0, g_weatherPublishedIntensity);
#endif
            savedLightMode = LGHT_GetMode();
            SetLightProcessingMode(1);
            UpdateEffectLightsForCamera();
        }
        reflected = g_dbg_draw_enabled && map->debugDrawFlag;
        if (!map->staticSceneMode || reflected) {
            OBJE_DrawMapModel(DYNM_GetMapModel(index), index);
            if (reflected) {
                Matrix4x4_Pop(1);
                Matrix4x4_Push(nullptr);
                SetModelCullMode(1);
                Matrix4x4_Multiply(&g_objectDebugMatrix);
                OBJE_DrawMapModel(DYNM_GetMapModel(index), index);
                SetModelCullMode(0);
            }
        } else {
            const DynamicMapClipCellRun *runs;
            DynamicMapClipRecord **records;
            int32_t cellCount;
            int32_t runCount;
            Vector3 position;
            Vector2s origin;
            float opacity;
            const int32_t yaw = DYNM_GetMapYaw(index);
            const uint32_t direction = ((uint16_t)(g_mapViewYaw - yaw)) >> 12U;
            const Vector2s *const cells = DYNM_GetDirectionalClipOffsets(((int16_t)(direction)));
            cellCount = DYNM_GetDirectionalClipCount(((int16_t)(direction)), g_ActiveGridTier);
            runs = map->clipCellPointers;
            runCount = map->sceneObjectCount;
            records = map->sceneObjectData;

            DYNM_GetMapPosition(&position, index);

            if (position.x == 0.0f && position.y == 0.0f && position.z == 0.0f && !yaw) {
                origin = g_objeCameraCell;
            } else {
                Vector3 local;
#if defined(SHENMUE_S1_SHC)
                register const float deltaX = g_objeCameraPosition.x - position.x;
                register const float deltaZ = g_objeCameraPosition.z - position.z;
#else
                const float deltaX = g_objeCameraPosition.x - position.x;
                const float deltaZ = g_objeCameraPosition.z - position.z;
#endif
                Vector2 rotation;
                CalculateFixedSinCos(((uint16_t)(yaw)), &rotation);
                local.x = __builtin_fmaf(deltaX, rotation.y, rotation.x * deltaZ);
                local.y = 0.0f;
                local.z = rotation.y * deltaZ - rotation.x * deltaX;
                DYNM_GetClipCellCoordinates(&local, &origin);
                TranslateCurrent(position.x, position.y, position.z);
                RotateCurrentY(yaw);
            }
            opacity = map->lightingOverride01;
#if defined(SHENMUE_S1_SHC)
            if (opacity != opaque) {
                if (!(__builtin_fabsf(opacity) < transparent))
#else
            if (opacity != 1.0f) {
                if (!(__builtin_fabsf(opacity) < 1.1920929e-07f))
#endif
                    OBJE_DrawAlphaCellRuns(OBJE_CELL_INPUTS(cellCount, cells, runs, records), runCount, origin.x, origin.y, opacity);
            } else if (g_shouldUseLODVisibilityThisFrame && DYNM_GetOcclusionEnabled(index)) {
                OBJE_DrawOccludedCellRuns(OBJE_CELL_INPUTS(cellCount, cells, runs, records), runCount, origin.x, origin.y);
            } else {
                OBJE_DrawCellRuns(OBJE_CELL_INPUTS(cellCount, cells, runs, records), runCount, origin.x, origin.y);
            }
        }
        if (map->drawState) {
            lightSetGlobalSceneLighting(&savedColour);
            SetLightIntensity(0, savedIntensity);
            SetLightProcessingMode(savedLightMode);
            UpdateEffectLightsForCamera();
        }
        Matrix4x4_Pop(1);
    }
}

void OBJE_DrawTransformedMaps(void *param) {
    int16_t index;
    if (!g_framePresentationPermission)
        return;
    for (index = 0; index < 32; ++index) {
        const Vector2s *cells;
        int32_t yaw;
        uint32_t direction;
        int32_t cellCount;
        DynamicMapEntry *map;
        Vector3 position;
        Vector2s origin;
        const int32_t source = DYNM_GetStaticTransformSource(index);
        if (source == 0x7fff || !DYNM_GetStaticTransformEnabled(index) || !DYNM_GetMapModel(((int16_t)(source))))
            continue;
        Matrix4x4_Push(nullptr);
        yaw = g_dynamicMapStaticTransforms[index].yaw;
        direction = ((uint16_t)(g_mapViewYaw - yaw)) >> 12U;
        cells = DYNM_GetDirectionalClipOffsets(((int16_t)(direction)));
        cellCount = DYNM_GetDirectionalClipCount(((int16_t)(direction)), g_ActiveGridTier);
        map = &(g_dynamicMapSlots[((int16_t)(source))]);

        DYNM_GetStaticTransformPosition(&position, index);

        if (position.x == 0.0f && position.y == 0.0f && position.z == 0.0f && !yaw) {
            origin = g_objeCameraCell;
        } else {
            Vector3 local;
            const float deltaX = g_objeCameraPosition.x - position.x;
            const float deltaZ = g_objeCameraPosition.z - position.z;
            Vector2 rotation;
            CalculateFixedSinCos(((uint16_t)(yaw)), &rotation);
            local.x = __builtin_fmaf(deltaX, rotation.y, rotation.x * deltaZ);
            local.y = 0.0f;
            local.z = rotation.y * deltaZ - rotation.x * deltaX;
            DYNM_GetClipCellCoordinates(&local, &origin);
            TranslateCurrent(position.x, position.y, position.z);
            RotateCurrentY(yaw);
        }
        if (g_shouldUseLODVisibilityThisFrame && g_dynamicMapStaticTransforms[index].retainedControl)
            OBJE_DrawOccludedCellRuns(
                OBJE_CELL_INPUTS(cellCount, cells, map->clipCellPointers, map->sceneObjectData), map->sceneObjectCount, origin.x, origin.y);
        else
            OBJE_DrawCellRuns(
                OBJE_CELL_INPUTS(cellCount, cells, map->clipCellPointers, map->sceneObjectData), map->sceneObjectCount, origin.x, origin.y);
        Matrix4x4_Pop(1);
    }
}

#undef OBJE_CELL_INPUTS
#endif

#endif
