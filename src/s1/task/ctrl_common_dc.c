#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/file_loader_dc.h"
#include <stdio.h>
#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
#include "s1/task/cycle_man_dc.h"
#endif
#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
#include "s1/task/char_dc.h"
#endif
#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
#include "s1/motion_dc.h"
#endif
#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
#include "s1/motion_manager_dc.h"
#endif
#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
#include "s1/spline_dc.h"
#endif
#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
#include "platform/dc/sdk_dc.h"
#endif
#if (!(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1))
#include <mathf.h>
#endif
#if (!(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1))
#include "s1/collision_dc.h"
#endif
#if (!(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1))
#include "s1/player_control_dc.h"
#endif
#if (!(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1))
#include "s1/motion_keyframes_dc.h"
#endif
#if (!(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1))
#include "s1/task/cycle_file_retail_dc.h"
#endif
#if (!(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1))
#include "platform/dc/matrix_dc.h"
#endif
#if (!(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1))
#include "s1/task/kdan_dc.h"
#endif
#if (!(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1))
#include "s1/motion_sequence_dc.h"
#endif
#if (!(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1))
#include "s1/task/conv_dc.h"
#include "s1/task/scen/scen_dc.h"
#endif

void MAPCTRL_SetDirection(uint32_t direction) {
    ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->direction = direction;
}

int32_t g_sceneId = 0;
uint32_t g_areaId = 0;
uint32_t g_entryPoint = 0;
Task *g_mapControlTask = nullptr;
uint32_t g_mapInfoSize = 0;
FileState *g_mapInfoFileState = nullptr;

void *MAPCTRL_GetMapInfo() {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    return control->mapInfo;
}

#if SHENMUE_IS_S1
void *MAPINFO_Load(int32_t scene, uint32_t area, uint32_t entry) {
    uint32_t size;
    void *mapInfo;
    char directory[64];
    char *name = ((char *)(&area));
    sprintf(directory, "scene/%02d/%c%c%c%c", scene, name[0], name[1], name[2], name[3]);
    g_mapInfoFileState = Archive_GetNextUnusedFileState();
    if (!PrepareDirectoryPathForFile(g_mapInfoFileState, directory, "MAPINFO.BIN"))
        SHEN_DEBUG_NOP();
    size = GetDiscFileSize(g_mapInfoFileState);
    mapInfo = HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(TASK_INFO));
    OpenFile(g_mapInfoFileState, mapInfo, size);
    return mapInfo;
}
#else
void *MAPINFO_Load(int32_t scene, uint32_t area, uint32_t entry) {
    uint32_t size;
    void *mapInfo;
    char directory[68];
    sprintf(directory, "scene/%02d/%c%c%c%c", scene, ((char)(area)), ((char)(area >> 8)), ((char)(area >> 16)), ((char)(area >> 24)));
    g_mapInfoFileState = Archive_GetNextUnusedFileState();
    PrepareDirectoryPathForFile(g_mapInfoFileState, directory, "MAPINFO.BIN");
    size = g_mapInfoFileState->size;
    mapInfo = HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(TASK_INFO));
    OpenFile(g_mapInfoFileState, mapInfo, size);
    g_mapInfoSize = size;
    return mapInfo;
}
#endif

#if SHENMUE_IS_S1
SHEN_BYTE *MAPINFO_FindNativeChunk(const shen_name *tag, void *mapInfo) {
    uint32_t *chunk;
    uint32_t token;
    const uint8_t *name = ((const uint8_t *)(tag));
    token = *name++;
    token |= ((uint32_t)(*name++)) << 8;
    token |= ((uint32_t)(*name++)) << 16;
    token |= ((uint32_t)(*name)) << 24;
    chunk = ((uint32_t *)(mapInfo));
    while (chunk[0] != token) {
        if (!chunk[1])
            return nullptr;
        chunk = ((uint32_t *)(((SHEN_BYTE *)(chunk)) + chunk[1]));
    }
    return ((SHEN_BYTE *)(chunk));
}
#else
SHEN_BYTE *MAPINFO_FindNativeChunk(const shen_name *tag, void *mapInfo) {
    uint32_t *chunk;
    const uint8_t *const name = ((const uint8_t *)(tag));
    const uint32_t token = name[0] | (((uint32_t)(name[1])) << 8) | (((uint32_t)(name[2])) << 16) | (((uint32_t)(name[3])) << 24);
    chunk = ((uint32_t *)(mapInfo));
    for (;;) {
        if (chunk[0] == token)
            return ((SHEN_BYTE *)(chunk));
        if (!chunk[1])
            return nullptr;
        chunk = ((uint32_t *)(((SHEN_BYTE *)(chunk)) + chunk[1]));
    }
}
#endif

void MAPINFO_FinishRead(void *mapInfo) {
#if SHENMUE_IS_S1
    uint32_t *chunk;
#endif
    FileStatAndProcessIfExists(g_mapInfoFileState);
    CloseFile(g_mapInfoFileState);
#if SHENMUE_IS_S1
    chunk = ((uint32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_END, mapInfo)));
    chunk[1] = 0;
#else
    ((uint32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_END, mapInfo)))[1] = 0;
#endif
}


#if (!(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1))
Character *MapRyo() {
    return (Character *)HLib_GetTaskDataForTask(g_mapControlTask)[2].content_size;
}
#endif

int32_t MAPCTRL_HasPendingModuleTransition() {
#if SHENMUE_IS_S1
    return (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->flags & 1U) ? 1 : 0;
#else
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    return (control->flags & 1U) ? 1 : 0;
#endif
}

#if SHENMUE_IS_S1
SystemModule MAPCTRL_GetPendingModuleTransition(int32_t *scene, uint32_t *area, uint32_t *entry) {
    const MapControlData *control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    *scene = control->sceneId;
    *area = control->areaId;
    *entry = control->entryPoint;
    return control->module;
}

void LoadGameModule(SystemModule module, int32_t scene, uint32_t area, uint32_t entry) {
    MapControlData *control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    control->module = module;
    control->sceneId = scene;
    control->areaId = area;
    control->entryPoint = entry;
    control->flags |= 1U;
}

void MAPCTRL_SetRuntimeFlag(int32_t index, int32_t enabled) {
    int32_t flags;
    MapControlData *control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    flags = control->mapRuntimeFlags;
    if (enabled)
        flags |= 1 << index;
    else
        flags &= ~(1 << index);
    control->mapRuntimeFlags = flags;
}
#else
SystemModule MAPCTRL_GetPendingModuleTransition(int32_t *scene, uint32_t *area, uint32_t *entry) {
    *scene = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->sceneId;
    *area = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->areaId;
    *entry = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->entryPoint;
    return ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->module;
}

void LoadGameModule(SystemModule module, int32_t scene, uint32_t area, uint32_t entry) {
    ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->module = module;
    ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->sceneId = scene;
    ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->areaId = area;
    ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->entryPoint = entry;
    ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->flags |= 1U;
}

void MAPCTRL_SetRuntimeFlag(int32_t index, int32_t enabled) {
    uint32_t mask;
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    mask = index < 0 ? 0U : 1U << (((uint32_t)(index)) & 31U);
    if (enabled)
        control->mapRuntimeFlags |= mask;
    else
        control->mapRuntimeFlags &= ~mask;
}
#endif

uint32_t MAPCTRL_GetRuntimeFlags() {
    return ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapRuntimeFlags;
}

#endif
