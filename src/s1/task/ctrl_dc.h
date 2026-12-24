#pragma once
#ifndef SHENMUE_S1_TASK_CTRL_HPP
#define SHENMUE_S1_TASK_CTRL_HPP

#include "shenmue_dc.h"
#include "common/types_dc.h"
#include <stdbool.h>
#include <stdint.h>

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

extern int32_t g_mapCameraResetGate;
extern uint32_t g_mapCameraResetAuxiliary;
void MAPCTRL_SetCameraResetGate(int32_t mode);
int32_t MAPCTRL_GetCameraResetGate();
void MAPCTRL_SetCameraResetAuxiliary(uint32_t mode);
uint32_t MAPCTRL_GetCameraResetAuxiliary();
void DWMZ_Callback(TaskData *data);
#endif

struct AreaIdleStatsProfile {
    uint32_t areaId;
    int32_t counterIndex;
};

extern const AreaIdleStatsProfile kAreaIdleStatsProfiles[38];

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/boot_dc.h"
#include "s1/file_state_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

PadCaptureEntry *MAPCTRL_GetPadCaptureEntry();

struct MapControlCharacterId {
    uint32_t id;
    Vector3 position;
    uint32_t rotation[3];
    uint32_t layer;
    void *collisionData;
};

struct MapControlData {
    Character *ryo;
    void *padCaptureEntry;
    Task *mapEventTask;
    Task *scenarioTask;
    Task *cameraTask;
    Task *objectTask;
    Task *scrollTask;
    Task *modelLoaderTask;
    Task *filmTask;
    uint32_t reservedTaskState;
    Task *unknownTask;
    Task *clipTask;
    void *renderTask;
    Task *windTask;
    Task *dwmzTask;
    Task *mbstTask;
    Task *effectTask;
    void *mapInfo;
    void *mapQueryRuntimeTable;
    SHEN_ARRAY(void *, 32, mapQuerySetsBySection);
    uint32_t flags;
    uint32_t areaId;
    int32_t sceneId;
    uint32_t entryPoint;
    SystemModule module;
    uint32_t mapRuntimeFlags;
    SHEN_ARRAY(MapControlCharacterId, 32, characterIdTable);
    SHEN_ARRAY(void *, 13, characterBuckets);
    int32_t pendingCharacterRetirements;
    SHEN_BYTE cycleMask[0x20];
    uint32_t direction;
};




















extern int32_t g_sceneId;
extern uint32_t g_areaId;
extern uint32_t g_entryPoint;
extern Task *g_mapControlTask;
uint8_t *MAPCTRL_GetCollisionMask();
void MAPCTRL_SetCollisionMaskBit(int32_t index, int32_t enabled);
uint32_t MAPCTRL_GetRuntimeFlags();
void MAPCTRL_SetRuntimeFlag(int32_t index, int32_t enabled);
MapQuerySet *MAPCTRL_GetMapQuerySet(int32_t section);
extern uint32_t g_mapInfoSize;
extern FileState *g_mapInfoFileState;

SHEN_INLINE constexpr shen_name MAPINFO_SNDD = SHEN_NAME4('S', 'N', 'D', 'D');
SHEN_INLINE constexpr shen_name MAPINFO_MSTS = SHEN_NAME4('M', 'S', 'T', 'S');
SHEN_INLINE constexpr shen_name MAPINFO_TXMO = SHEN_NAME4('T', 'X', 'M', 'O');
SHEN_INLINE constexpr shen_name MAPINFO_FOCK = SHEN_NAME4('F', 'O', 'C', 'K');
SHEN_INLINE constexpr shen_name MAPINFO_SHRG = SHEN_NAME4('S', 'H', 'R', 'G');
SHEN_INLINE constexpr shen_name MAPINFO_COLS = SHEN_NAME4('C', 'O', 'L', 'S');
SHEN_INLINE constexpr shen_name MAPINFO_PCDT = SHEN_NAME4('P', 'C', 'D', 'T');
SHEN_INLINE constexpr shen_name MAPINFO_CHRD = SHEN_NAME4('C', 'H', 'R', 'D');
SHEN_INLINE constexpr shen_name MAPINFO_END = SHEN_NAME4('E', 'N', 'D', '\0');
SHEN_INLINE constexpr shen_name MAPINFO_DIRT = SHEN_NAME4('D', 'I', 'R', 'T');
SHEN_INLINE constexpr shen_name MAPINFO_SCEX = SHEN_NAME4('S', 'C', 'E', 'X');
SHEN_INLINE constexpr shen_name MAPINFO_SCNF = SHEN_NAME4('S', 'C', 'N', 'F');
SHEN_INLINE constexpr shen_name MAPINFO_SCN3 = SHEN_NAME4('S', 'C', 'N', '3');
SHEN_INLINE constexpr shen_name MAPINFO_REGD = SHEN_NAME4('R', 'E', 'G', 'D');
#define TASK_INFO ((shen_name)(SHEN_NAME4('I', 'N', 'F', 'O')))

void *MAPINFO_Load(int32_t scene, uint32_t area, uint32_t entry);
void *MAPCTRL_GetMapInfo();
SHEN_BYTE *MAPINFO_FindNativeChunk(const shen_name *tag, void *mapInfo);
void MAPINFO_FinishRead(void *mapInfo);
void MAPINFO_InitializeSceneParameters(int32_t scene, uint32_t area, void *mapInfo);
void MAPCTRL_SetDirection(uint32_t direction);
uint32_t MAPCTRL_GetDirection();

void MapControlTask_Init(TaskData *data);
void HLTaskFunc_EnqueueMapControlTask(int16_t queue);
void HLTaskFunc_MapControlTask_Callback(TaskData *data);
void MapControlInternal();
void MapControl_UnlinkCharacter(MapControlData *control, Character *character);
void CHAR_RetireGroup(uint32_t group, int32_t immediate);
int32_t MAPCTRL_HasPendingModuleTransition();
SystemModule MAPCTRL_GetPendingModuleTransition(int32_t *scene, uint32_t *area, uint32_t *entry);
void LoadGameModule(SystemModule module, int32_t scene, uint32_t area, uint32_t entry);
void MAPCTRL_TrialReservedRequest(uint32_t argument);
void MAPCTRL_RequestCharacterRetirement();
uint32_t shenGetNextCharaFromTable(Task *scenario, Character *character);

#endif

#endif
