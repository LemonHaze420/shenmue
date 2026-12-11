#include "shenmue_dc.h"
#include "s1/lighting_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/lght_dc.h"

#if SHENMUE_IS_DEMO
void *g_lightTables[10] = SHEN_ZERO;
#else
void *g_lightTables[24] = SHEN_ZERO;
#endif
int32_t g_lightingDynamicSelectionEnabled = 0;
float g_lightSelectionRadius = 60.0f;
uint32_t g_lightSelectionCapacity = 16;

#if SHENMUE_IS_S1

void LGHT_SetSelectionCapacity(uint32_t capacity) {
    if (capacity <= 28)
        g_lightSelectionCapacity = capacity;
}
#endif

void LGHT_Parse(uint32_t index) {
PackedLightTableHeader *header;
#if SHENMUE_IS_DEMO
    if (!MAPINFO_FindNativeChunk(&MAPINFO_LGHT, MAPCTRL_GetMapInfo()) || index >= 10 || !g_lightTables[index])
#else
    if (!MAPINFO_FindNativeChunk(&MAPINFO_LGHT, MAPCTRL_GetMapInfo()) || index >= 24 || !g_lightTables[index])
#endif
        return;
    header = ((PackedLightTableHeader *)(g_lightTables[index]));
    if (header->tag == MAPINFO_LGHT) {
        const PackedLightRecord *entry;
        int32_t count;
        Vector4 ambient;
        shenSetLightingMode(header->mode);
        if (header->mode == 3)
            g_lightingDynamicSelectionEnabled = 1;
        else
            g_lightingDynamicSelectionEnabled = 0;
        ambient.x = F16ToF32(header->ambient[0]);
        ambient.y = F16ToF32(header->ambient[1]);
        ambient.z = F16ToF32(header->ambient[2]);
        ambient.w = F16ToF32(header->ambient[3]);
        lightSetGlobalSceneLighting(&ambient);
        entry = ((const PackedLightRecord *)(header + 1));
        for (count = 0; count < header->count; ++count, ++entry) {
            ShenmueLightSlot light;
            light.enabled = entry->enabled;
            light.modeFlags = ((uint32_t)(entry->mode));
            light.colourScale = 1.0f;
            light.colourR = F16ToF32(entry->colour[0]);
            light.colourG = F16ToF32(entry->colour[1]);
            light.colourB = F16ToF32(entry->colour[2]);
            light.intensity = F16ToF32(entry->intensity);
            light.range = F16ToF32(entry->range);
            light.falloff = F16ToF32(entry->falloff);
            light.position.x = F16ToF32(entry->position[0]);
            light.position.y = F16ToF32(entry->position[1]);
            light.position.z = F16ToF32(entry->position[2]);
            light.direction.x = F16ToF32(entry->direction[0]);
            light.direction.y = F16ToF32(entry->direction[1]);
            light.direction.z = F16ToF32(entry->direction[2]);
            light.coneAngle = entry->angle;
            LGHT_ApplyLightRecord(((uint32_t)(((int32_t)(entry->index)))), &light);
        }
    } else {
        LegacyLightTable *const table = ((LegacyLightTable *)(g_lightTables[index]));
        shenSetLightingMode(table->mode);
        lightSetGlobalSceneLighting(&table->ambient);
        if (table->mode == 1) {
            LGHT_ApplyLightRecord(0, table->lights);
        } else {
            uint32_t light;
            LGHT_ApplyLightRecord(16, table->lights);
            for (light = 1; light < 16; light += 3) {
                LGHT_ApplyLightRecord(light, table->lights + light);
                LGHT_ApplyLightRecord(light + 1, table->lights + light + 1);
                LGHT_ApplyLightRecord(light + 2, table->lights + light + 2);
            }
        }
    }
}

void LGHT_Init() {
    int32_t index;
    const SHEN_BYTE *chunk;
#if SHENMUE_IS_DEMO
    for (index = 0; index < 10; index += 2) {
#else
    for (index = 0; index < 24; index += 2) {
#endif
        g_lightTables[index] = nullptr;
        g_lightTables[index + 1] = nullptr;
    }
    chunk = MAPINFO_FindNativeChunk(&MAPINFO_LGHT, MAPCTRL_GetMapInfo());
    if (chunk) {
        const SHEN_BYTE *const end = chunk + ((const uint32_t *)(chunk))[1];
        const SHEN_BYTE *cursor = chunk + 8;
#if SHENMUE_IS_DEMO
        for (index = 0; cursor < end && index < 10; ++index) {
#else
        for (index = 0; cursor < end && index < 24; ++index) {
#endif

            g_lightTables[index] = ((SHEN_BYTE *)(cursor));
            if (*((const shen_name *)(cursor)) == MAPINFO_LGHT)
                cursor += ((const PackedLightTableHeader *)(cursor))->bytes;
            else
                cursor += sizeof(LegacyLightTable);
        }
        LGHT_Parse(0);
    } else {
        float downward;
        Vector3 direction;
        shenSetLightingMode(1);
        downward = -0.70710695f;
        direction.x = 0.0f;
        direction.y = downward;
        direction.z = downward;
        lightEnableDirLight(0, &direction);
    }
    g_lightingDynamicSelectionEnabled = 0;
    g_lightSelectionRadius = 60.0f;
#if SHENMUE_IS_S1
    g_lightSelectionCapacity = 16;
#endif
    HLib_EnqueueTaskWithoutParameter(LGHT_TaskCallback, 3, 2);
#if SHENMUE_IS_S1
    g_prevCachedGlobalLightingAdjustFlag = g_lightStateMode;
#endif
}

#endif
