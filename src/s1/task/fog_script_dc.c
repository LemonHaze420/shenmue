#include "shenmue_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scrl_dc.h"
#include <string.h>

#if !MATCHING
void SetFogColour(uint32_t colour);
void SetFogFarDistance(float distance);
void SetFogIntensity(float intensity);
void SetFogNearDistance(float distance);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
typedef struct FogTableFogPayload {
    float red;
    float green;
    float blue;
    uint32_t colour;
    int32_t mode;
} FogTableFogPayload;

typedef struct FogTableBackgroundPayload {
    uint32_t cloudColours[4];
    uint32_t overrideClearColour;
    uint32_t showSkyTexture;
    uint32_t shouldOverrideClearColour;
    uint32_t scrollTextureReference;
} FogTableBackgroundPayload;

static const SHEN_BYTE *FindFogEntryChunk(shen_name wanted, const SHEN_BYTE *entry);
#else
static const SHEN_BYTE *FindFogEntryChunk(const SHEN_BYTE *entry, shen_name wanted);
#endif

void SetFogMode(int32_t mode) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    if (mode == 1) {
        g_bFogEnabled = 1;
        HLib_QueueWeatherCallback(Fog_DoFogEffectsTask, nullptr);
    } else {
        g_bFogEnabled = 0;
        HLib_QueueWeatherCallback(TaskUtil_InitStaticSize, nullptr);
    }
#endif
}

void Weather_ProcessFogMode(const SHEN_BYTE *entry) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    int32_t corner;
    const FogTableFogPayload *const fog = (const FogTableFogPayload *)(FindFogEntryChunk(FOG_CHUNK, entry) + 8);
    const FogTableBackgroundPayload *const background = (const FogTableBackgroundPayload *)(FindFogEntryChunk(FOG_BACKGROUND, entry) + 8);
#else
    const FogTableFogChunk *const fog = ((const FogTableFogChunk *)(FindFogEntryChunk(entry, FOG_CHUNK)));
    const FogTableBackgroundChunk *const background = ((const FogTableBackgroundChunk *)(FindFogEntryChunk(entry, FOG_BACKGROUND)));
#endif
    SetFogNearDistance(fog->red);
    SetFogFarDistance(fog->green);
    SetFogIntensity(fog->blue);
    SetFogColour(fog->colour);
    SetFogMode(fog->mode);
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    for (corner = 0; corner < 4; ++corner)
        SCRL_SetCloudCornerColour(background->cloudColours[corner], corner);
    g_shouldOverrideClearColour = 1;
    g_overrideClearColour = background->overrideClearColour;
#else
    memcpy(g_cloudXY, background->cloudColours, sizeof(g_cloudXY));
    g_shouldOverrideClearColour = 1;
    g_overrideClearColour = background->overrideClearColour;
    g_bShowSkyTexture = ((int32_t)(background->showSkyTexture));
#endif
    g_shouldOverrideClearColour = background->shouldOverrideClearColour;
    g_skyTextures[0].fogTableReference = background->scrollTextureReference;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1
static const SHEN_BYTE *FindFogEntryChunk(shen_name wanted, const SHEN_BYTE *entry) {
    const SHEN_BYTE *chunk = entry;
    while (*((const uint32_t *)(chunk)) != SHEN_NAME_VALUE(wanted)) {
        if (!*((const uint32_t *)(chunk + 4)))
            return nullptr;
        chunk += *((const uint32_t *)(chunk + 4));
    }
    return chunk;
}
#else
static const SHEN_BYTE *FindFogEntryChunk(const SHEN_BYTE *entry, shen_name wanted) {
    while (*((const uint32_t *)(entry)) != SHEN_NAME_VALUE(wanted)) {
        const uint32_t next = *((const uint32_t *)(entry + 4));
        if (!next)
            return nullptr;
        entry += next;
    }
    return entry;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void Weather_ProcessFogTableIndex(uint32_t index) {
    Weather_ProcessFogMode(MAPINFO_FindNativeChunk((const shen_name *)"FOG ", MAPCTRL_GetMapInfo()) + 8 + index * kFogTableEntrySize);
}

void Script_ProcessFogFromTable(ScenarioContext *context, void *rawParams) {
    Weather_ProcessFogTableIndex(*((const uint32_t *)(rawParams)));
}
#else
void Script_ProcessFogFromTable(ScenarioContext *context, void *rawParams) {
    const SHEN_BYTE *table;
    uintptr_t entryAddress;
    const uint32_t index = *((const uint32_t *)(rawParams));
    const SHEN_BYTE *mapInfo = nullptr;
    mapInfo = ((const SHEN_BYTE *)(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapInfo));
    table = FindFogEntryChunk(mapInfo, FOG_CHUNK);
    entryAddress = ((uintptr_t)(table)) + 8 + ((uintptr_t)(index)) * kFogTableEntrySize;
    Weather_ProcessFogMode(((const SHEN_BYTE *)(entryAddress)));
}
#endif

