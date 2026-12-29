#include "shenmue_dc.h"
#include "s1/task/scen/scen_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/task/effe_registry_dc.h"
#include "s1/task/effe_geometry_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/trwv_dc.h"
#endif

void SCN3_Process(int32_t mode, uint32_t first, uint32_t second, register void *mapInfo) {
    void *script;
    register const MapControlData *map;
    uint32_t *regd;
    const uint32_t *const direction = ((const uint32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_DIRT, mapInfo)));
    if (direction) {
        const float scaled = ((float)(((int32_t)(direction[2] << 13))));
        MAPCTRL_SetDirection(((uint32_t)(((int32_t)(scaled / 45.0f)))) & 0xffffU);
    }
    InitEffectTablesNative();
    EFFE_EnqueueUpdateTask();
    EFFE_ResetGeometryPools();
#if SHENMUE_IS_S1
    TRWV_ResetSceneGlobals();
#endif
    MAPCTRL_SetCameraResetGate(0);
    SCNC_Disable();
    ASEQ_InitCameraTrackPointers(MAPINFO_FindNativeChunk(&MAPINFO_SCEX, mapInfo));
    SCNF_SetChunk(MAPINFO_FindNativeChunk(&MAPINFO_SCNF, mapInfo));
    script = MAPINFO_FindNativeChunk(&MAPINFO_SCN3, mapInfo);
    map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    SCEN_BeginMapScript(map->scenarioTask, script, 0);
    regd = ((uint32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_REGD, mapInfo)));
    if (regd) {
        HLib_ShrinkMemBlock(mapInfo, ((uintptr_t)(regd)) + 8U - ((uintptr_t)(mapInfo)));
        regd[0] = SHEN_NAME_VALUE(MAPINFO_END);
        regd[1] = 0;
    }
}

#endif
