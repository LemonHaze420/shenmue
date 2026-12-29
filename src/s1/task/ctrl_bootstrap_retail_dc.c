#include "shenmue_dc.h"
#include "s1/task/ctrl_bootstrap_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/file_loader_dc.h"
#if defined(SHENMUE_TARGET_S1_DC_EU)
#include "s1/initialization_dc.h"
#endif
#include "s1/chrd_dc.h"
#include "s1/font_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/navigation_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/task/disp_retail_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/motf_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/scen/sleep_retail_dc.h"

#include <stdio.h>
#include <string.h>

void MAPINFO_FinishAllocation(void *unused0) {
}

Task *MapPreview_Init(int16_t unused0) {
    return nullptr;
}

Task *Compass_Init(int16_t unused0) {
    return nullptr;
}

void HLTaskFunc_EnqueueMapControlTask(int16_t queue) {
    MapControlData *control;
    char path[64];
    uint32_t areaName[2];
    const char *const areaText = (const char *)areaName;
    int32_t index;
    const uint32_t *mapState;
    int32_t rangeIndex;
    void **bucket;
    MapControlCharacterId *entry;
#if defined(SHENMUE_TARGET_S1_DC_EU)
    ClearPalPresentationOverride();
#endif
    RestoreRyoModelCacheName();
    SCRL_ResetPendingRead();
    areaName[0] = g_areaId;
    areaName[1] = 0;

    sprintf(path, "/scene/%02d/%s", ((int)(g_sceneId)), areaText);
    LookupDirectoryEntry(path, 0, 0);
    sprintf(path, "/scene/%02d/STREAM", ((int)(g_actNumber)));
    ReselectDiscDirectory(path);
    g_mapControlTask = HLib_EnqueueTaskWithParameter(HLTaskFunc_MapControlTask_Callback, queue, 2, sizeof(MapControlData));
    control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    control->mapInfo = MAPINFO_Load(g_sceneId, g_areaId, g_entryPoint);
    PPAD_Init(2);
    PADC_Init(2);
    COLS_ResetQueryState();
    InitDoorSystemTask();
    CycleManager_InitializeMapState();
    KDAN_Init();
    PACK_Init(3, 0);
    if (!g_isOnMainMenu)
        PAUS_Init();
    bucket = control->characterBuckets;
    for (rangeIndex = 0; rangeIndex < 13; ++rangeIndex, ++bucket)
        *bucket = nullptr;
    control->pendingCharacterRetirements = 0;
    control->ryo = nullptr;
    control->flags = 0;
    control->mapRuntimeFlags = 0;
    ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->direction = 0;
    entry = control->characterIdTable;
    for (rangeIndex = 0; rangeIndex < 32; ++rangeIndex, ++entry) {
        entry->id = 0;
        entry->position.x = entry->position.y = entry->position.z = 0.0f;
        entry->rotation[0] = entry->rotation[1] = entry->rotation[2] = 0;
        entry->layer = 0;
        entry->collisionData = nullptr;
        continue;
    }
    InitializeCharacterGroundDropLimit();
    bucket = control->mapQuerySetsBySection;
    for (index = 0; index < 32; index += 2) {
        *bucket++ = nullptr;
        *bucket++ = nullptr;
        continue;
    }
    memset(control->cycleMask, 0xff, sizeof(control->cycleMask));
    CACH_Init();
    KUTI_Init();
    control->padCaptureEntry = AllocateClearedPADCEntry();
    shenUpdateInputsInto(((PadCaptureEntry *)(control->padCaptureEntry)));
    control->windTask = EnqueueWNDT(2);
    FOG_InitFog();
    InitializeCharacterShadowState();
    InitializeMapRenderState();
    InitializeMapVehicleState();
    GULL_ClearMapState();
    MAPINFO_FinishRead(control->mapInfo);
    SAVE_Init(0);
    MAPINFO_FinishAllocation(control->mapInfo);
    SOND_Init();
    SNDD_Parse(MAPINFO_FindNativeChunk(&MAPINFO_SNDD, control->mapInfo), g_sceneId, g_entryPoint);
    LoadFont("DC_KANJI.FON");
    LoadKanaFont("DC_KANA.FON");
    SCEN_ResetTimedTransitions();
    control->mapEventTask = MEVE_Init(3);
    control->scenarioTask = SCEN_Init(3);
    control->modelLoaderTask = MDLM_Init(3);
    control->cameraTask = CAME_Init(4);
    control->filmTask = FILM_Init(11);
    control->unknownTask = MapPreview_Init(5);
    control->mbstTask = MBST_Init(5);
    control->effectTask = Compass_Init(2);
    UI_GUITasksEnqueue();
    WRN_CtrlWarning_Enqueue();
    if (!g_isOnMainMenu)
        RenderLoadingScreen();
    MOTN_InitializeMapState();
    if (g_sceneId == 80 && g_areaId == SHEN_NAME_VALUE(AREA_TITLE))
        InitMTITL();
    mapState = ((const uint32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_MSTS, control->mapInfo)));
    if (mapState)
        control->mapRuntimeFlags = mapState[2];
    SCRL_SetLuminanceChannels(0, 0, 0);
    SCRL_InitializeMapLuminance(MAPINFO_FindNativeChunk(&MAPINFO_TXMO, control->mapInfo), g_entryPoint);
    EFFE_InitializeMapParticleBudget(MAPINFO_FindNativeChunk(&MAPINFO_FOCK, control->mapInfo));
    FACE_Init();
    LGHT_Init();
    InitializeMapModifierVolumes();
    InitializeMapShadowRange(MAPINFO_FindNativeChunk(&MAPINFO_SHRG, control->mapInfo));
    InitializeMapLightParameters();
    if (!g_isOnMainMenu)
        EnqueueTIME();
    WIND_InitializeWeatherTask();
    LCDM_Init();
    GCPN_ResetModelTable();
    SRCH_Init();
    control->mapQueryRuntimeTable = nullptr;
    COLS_Process(MAPINFO_FindNativeChunk(&MAPINFO_COLS, control->mapInfo));
    MAPINFO_InitializeSceneParameters(g_sceneId, g_areaId, control->mapInfo);
    navInitializeRegions(control->mapInfo);
    CHRD_InitializeMapChunk(&MAPINFO_CHRD, g_entryPoint);
    EFFE_Init();
    ResetForkliftInputState();
    ResetVfHpRegenProfiles();
    SCN3_Process(g_sceneId, g_areaId, g_entryPoint, control->mapInfo);
    SAVE_ApplyPendingMapStartState();
    ResetCharacterInitializationState();
    control->objectTask = OBJE_Init_int16_t(12);
    control->scrollTask = SCRL_Init(12);
    control->clipTask = HLib_EnqueueTaskWithoutParameter(CLIP_Callback, 12, 2);
    control->renderTask = DRWP_Init(12);
    control->dwmzTask = HLib_EnqueueTaskWithoutParameter(DWMZ_Callback, 13, 6);
    TRWV_Init();
    if (!g_isOnMainMenu)
        EndLoadingScreen();
#if SHENMUE_DC_HOST || defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
    HLib_EnqueueTaskWithParameter(CSTC_Callback, 1, 2, 0);
#endif
    MOTF_Init(12);
}

#endif
