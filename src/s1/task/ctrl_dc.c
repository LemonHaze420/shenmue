#include "s1/task/ctrl_dc.h"
#include "s1/navigation_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/sdk_dc.h"
#include "s1/task/krep_dc.h"
#include "s1/task/kuti_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/task/scrl_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/task/modu_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/map_preview_dc.h"
#include "s1/collision_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/trwv_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/face_dc.h"

#include <stdio.h>
#include <string.h>

PadCaptureEntry *MAPCTRL_GetPadCaptureEntry() {
    return ((PadCaptureEntry *)(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->padCaptureEntry));
}

void FreeAllTextureResources();
int32_t RegisterDirectory(const char *path, int32_t mode);
void UnregisterDirectory(const char *path);
void CACH_Init();
Task *ESOP_Init();
Task *EnqueueWNDT(int16_t queue);
void InitializeCharacterShadowState();
void InitializeMapRenderState();
void InitializeMapVehicleState();
void MAPINFO_FinishAllocation(void *mapInfo);
void SOND_InitializeMap();
void SNDD_Parse(void *chunk, int32_t scene, uint32_t entry);
Task *MEVE_Init(int16_t queue);
Task *SCEN_Init(int16_t queue);
Task *MDLM_Init(int16_t queue);
Task *CAME_Init(int16_t queue);
Task *MBST_Init(int16_t queue);
Task *Compass_Init(int16_t queue);
void UI_GUITasksEnqueue();
void BeginLoadingScreen();
void LGHT_Init();
void InitializeMapModifierVolumes();
void InitializeMapShadowRange(void *chunk);
void CHRD_InitializeMapChunk(const shen_name *tag, uint32_t entry);
void SCN3_Process(int32_t scene, uint32_t area, uint32_t entry, void *mapInfo);
Task *OBJE_Init_int16_t(int16_t queue);
void CLIP_Callback(TaskData *data);
void CharDraw_DRWP(TaskData *data);
void InitializeMapLightParameters();
void EnqueueTIME();
Task *WIND_InitializeWeatherTask();
Task *EFFE_Init();
void EndLoadingScreen();
int32_t IsDeveloperCameraEnabled();
void DeveloperCamera_RetireCharacter(Character *character);

void MAPINFO_FinishAllocation(void * unused) {
}

void HLTaskFunc_EnqueueMapControlTask(int16_t queue) {
    uint32_t areaName[2] = {0};
    areaName[0] = g_areaId;
    areaName[1] = 0;
    {
char path[68];
    sprintf(path, "/scene/%02d/%s", g_sceneId, ((const char *)(areaName)));
    RegisterDirectory(path, 0);
    sprintf(path, "/scene/%02d/sound", g_sceneId);
    RegisterDirectory(path, 0);
    sprintf(path, "/scene/%02d/stream", g_sceneId);
    RegisterDirectory(path, 0);
    sprintf(path, "/scene/%02d/model/chara", g_sceneId);
    RegisterDirectory(path, 0);
    sprintf(path, "/scene/%02d/model/face", g_sceneId);
    RegisterDirectory(path, 0);
    sprintf(path, "/scene/%02d/model/hand", g_sceneId);
    RegisterDirectory(path, 0);
    g_mapControlTask = HLib_EnqueueTaskWithParameter(HLTaskFunc_MapControlTask_Callback, queue, 2, sizeof(MapControlData));
    {
MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    control->mapInfo = MAPINFO_Load(g_sceneId, g_areaId, g_entryPoint);
    COLS_ResetQueryState();
    CycleManager_InitializeMapState();
    PACK_Init(3);
    TRWV_ResetMapState();
    PAUS_Init();
    {
    size_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < sizeof(control->characterBuckets) / sizeof(control->characterBuckets[0]); ++arrayIndex0) {
        void * *bucket = &control->characterBuckets[arrayIndex0];
(*bucket) = nullptr;
    }
}
    control->pendingCharacterRetirements = 0;
    control->ryo = nullptr;
    control->flags = 0;
    control->mapRuntimeFlags = 0;
    MAPCTRL_SetDirection(0);
    {
    MapControlCharacterId *rangeValuesarrayIndex1 = control->characterIdTable;
    size_t arrayIndex1;
    for (arrayIndex1 = 0; arrayIndex1 < sizeof(control->characterIdTable) / sizeof(control->characterIdTable[0]); ++arrayIndex1) {
        MapControlCharacterId *entry = &rangeValuesarrayIndex1[arrayIndex1];

        (*entry).id = 0;
        (*entry).position.z = 0.0f;
        (*entry).position.y = 0.0f;
        (*entry).position.x = 0.0f;
        (*entry).rotation[2] = 0;
        (*entry).rotation[1] = 0;
        (*entry).rotation[0] = 0;
        (*entry).layer = 0;
        (*entry).collisionData = nullptr;
    
    }
}
    InitializeCharacterGroundDropLimit();
    {
    void * *rangeValuesarrayIndex1 = control->mapQuerySetsBySection;
    size_t arrayIndex1;
    for (arrayIndex1 = 0; arrayIndex1 < sizeof(control->mapQuerySetsBySection) / sizeof(control->mapQuerySetsBySection[0]); ++arrayIndex1) {
        void * *query = &rangeValuesarrayIndex1[arrayIndex1];
(*query) = nullptr;
    }
}
    memset(control->cycleMask, 0xff, sizeof(control->cycleMask));
    CACH_Init();
    KUTI_Init();
    ESOP_Init();
    PADC_Init(2);
    PADC_ResetEntries();
    control->padCaptureEntry = AllocateClearedPADCEntry();
    shenUpdateInputsInto(((PadCaptureEntry *)(control->padCaptureEntry)));
    control->windTask = EnqueueWNDT(2);
    FOG_InitFog();
    InitializeCharacterShadowState();
    InitializeMapRenderState();
    InitializeMapVehicleState();
    MAPINFO_FinishRead(control->mapInfo);
    MAPINFO_FinishAllocation(control->mapInfo);
    SOND_InitializeMap();
    SNDD_Parse(MAPINFO_FindNativeChunk(&MAPINFO_SNDD, control->mapInfo), g_sceneId, g_entryPoint);
    control->mapEventTask = MEVE_Init(3);
    control->scenarioTask = SCEN_Init(3);
    control->modelLoaderTask = MDLM_Init(3);
    control->cameraTask = CAME_Init(4);
    control->filmTask = FILM_Init(11);
    control->unknownTask = MapPreview_Init(5);
    control->mbstTask = MBST_Init(5);
    control->effectTask = Compass_Init(2);
    UI_GUITasksEnqueue();
    BeginLoadingScreen();
    MOTN_InitializeMapState();
    ResetEventCameraFile();
    {
const uint32_t *const state = ((const uint32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_MSTS, control->mapInfo)));
    if (state)
        control->mapRuntimeFlags = state[2];
    SCRL_InitializeMapLuminance(MAPINFO_FindNativeChunk(&MAPINFO_TXMO, control->mapInfo), g_entryPoint);
    EFFE_InitializeMapParticleBudget(MAPINFO_FindNativeChunk(&MAPINFO_FOCK, control->mapInfo));
    FACE_InitializeMap();
    LGHT_Init();
    InitializeMapModifierVolumes();
    InitializeMapShadowRange(MAPINFO_FindNativeChunk(&MAPINFO_SHRG, control->mapInfo));
    MAPINFO_InitializeSceneParameters(g_sceneId, g_areaId, control->mapInfo);
    control->mapQueryRuntimeTable = nullptr;
    COLS_Process(MAPINFO_FindNativeChunk(&MAPINFO_COLS, control->mapInfo));
    navInitializeRegions(control->mapInfo);
    CHRD_InitializeMapChunk(&MAPINFO_CHRD, g_entryPoint);
    SCN3_Process(g_sceneId, g_areaId, g_entryPoint, control->mapInfo);
    control->objectTask = OBJE_Init_int16_t(12);
    control->scrollTask = SCRL_Init(12);
    control->clipTask = HLib_EnqueueTaskWithoutParameter(CLIP_Callback, 12, 2);
    control->renderTask = HLib_EnqueueTaskWithoutParameter(CharDraw_DRWP, 12, 2);
    control->dwmzTask = HLib_EnqueueTaskWithoutParameter(DWMZ_Callback, 13, 6);
    InitializeMapLightParameters();
    EnqueueTIME();
    WIND_InitializeWeatherTask();
    LCDM_Init();
    EFFE_Init();
    EndLoadingScreen();
    sprintf(path, "/scene/%02d/%s", g_sceneId, ((const char *)(areaName)));
    UnregisterDirectory(path);
    sprintf(path, "/scene/%02d/sound", g_sceneId);
    UnregisterDirectory(path);
    sprintf(path, "/scene/%02d/stream", g_sceneId);
    UnregisterDirectory(path);
    sprintf(path, "/scene/%02d/model/chara", g_sceneId);
    UnregisterDirectory(path);
    sprintf(path, "/scene/%02d/model/face", g_sceneId);
    UnregisterDirectory(path);
    sprintf(path, "/scene/%02d/model/hand", g_sceneId);
    UnregisterDirectory(path);

}

}

}
}

void MAPCTRL_TrialReservedRequest(uint32_t unused) {
}

void MapControlTask_Init(TaskData * unused) {
    g_moduleInputActivityFlags = 0;
    g_moduleInputSuppressFrames = 0;
    g_ClearColour = 0x00ffffff;
    CloseAllFiles();
    FreeAllTextureResources();
    HLTaskFunc_EnqueueMapControlTask(2);
    krepEnqueue(0);
    HLib_SetCurrentTaskMainCallback(MODU_Callback);
}

#if SHENMUE_IS_DEMO
void MapControlTask_NoOp_1() {
}
#endif

#endif
