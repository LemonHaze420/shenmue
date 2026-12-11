#include "shenmue_dc.h"
#include "s1/map_state_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/chrd_base_dc.h"
#include "s1/lighting_dc.h"
#include "s1/shadow_volume_dc.h"
#include "s1/task/ctrl_dc.h"
#include "platform/dc/ninja_dc.h"
#include <string.h>

SHEN_ARRAY(ShadowModelCacheEntry, 10, g_shadowModelCache) = SHEN_ZERO;
int32_t g_shadowModelCacheCount = 0;
uint32_t g_defaultLightMask = 0;
float g_defaultLightRadius = 0.0f;

PadCaptureEntry *MAPCTRL_GetPadCaptureEntry() {
    return ((PadCaptureEntry *)(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->padCaptureEntry));
}

void InitializeCharacterShadowState() {
    uint32_t index;
    g_defaultLightMask = 7;
    g_defaultLightRadius = 10.0f;
    g_shadowModelCacheCount = 0;
    for (index = 0; index < 10; ++index) {
        ShadowModelCacheEntry *entry = &g_shadowModelCache[index];
        entry->model = nullptr;
        memset(entry->name, 0, sizeof(entry->name));
    }
}

void InitializeMapModifierVolumes() {
    kmUseAnotherModifier(MAPINFO_FindNativeChunk(&MAPINFO_MVTR, MAPCTRL_GetMapInfo()) != nullptr);
    lightSetShadowBlackness(0.5f);
    g_shadowFlag = 0;
}

#endif
