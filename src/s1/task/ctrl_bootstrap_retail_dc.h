#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CTRL_BOOTSTRAP_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_CTRL_BOOTSTRAP_RETAIL_DC_HPP
#include "s1/task/ctrl_dc.h"
#include "s1/task/kuti_dc.h"
#include "s1/task/ppad_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/map_state_retail_dc.h"
#include "s1/task/cdtt_retail_dc.h"
#include "s1/task/title_character_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

void RestoreRyoModelCacheName();
void SCRL_ResetPendingRead();
void COLS_ResetQueryState();
void InitDoorSystemTask();
void CycleManager_InitializeMapState();
void CACH_Init();
Task *EnqueueWNDT(int16_t queue);
void FOG_InitFog();
void InitializeMapRenderState();
void GULL_ClearMapState();
void MAPINFO_FinishAllocation(void *mapInfo);
void LoadKanaFont(const char *filename);
Task *MEVE_Init(uint16_t queue);
Task *SCEN_Init(int16_t queue);
Task *CAME_Init(int16_t queue);
Task *MapPreview_Init(int16_t queue);
Task *MBST_Init(int16_t queue);
Task *Compass_Init(int16_t queue);
void UI_GUITasksEnqueue();
void WRN_CtrlWarning_Enqueue();
void SCRL_SetLuminanceChannels(uint16_t high, uint16_t middle, uint16_t low);
void SCRL_InitializeMapLuminance(void *chunk, uint32_t entry);
void EFFE_InitializeMapParticleBudget(void *chunk);
void FACE_Init();
void LGHT_Init();
void InitializeMapLightParameters();
void EnqueueTIME();
Task *WIND_InitializeWeatherTask();
int32_t LCDM_Init();
void GCPN_ResetModelTable();
void SRCH_Init();
void COLS_Process(void *chunk);
void navInitializeRegions(void *mapInfo);
void EFFE_Init();
void ResetVfHpRegenProfiles();
void SCN3_Process(int32_t scene, uint32_t area, uint32_t entry, void *mapInfo);
void ResetCharacterInitializationState();
Task *OBJE_Init_int16_t(int16_t queue);
Task *SCRL_Init(int16_t queue);
void CLIP_Callback(TaskData *data);
Task *DRWP_Init(int16_t queue);
Task *TRWV_Init();
void CSTC_Callback(TaskData *data);
void PAUS_Init();

#endif

#endif
