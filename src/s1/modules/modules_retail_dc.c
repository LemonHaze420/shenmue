#include "s1/boot_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/player_stats_dc.h"

void SCRL_SetLuminanceEnabled(uint32_t enabled);
void SCRL_SetLuminanceChannels(uint16_t high, uint16_t middle, uint16_t low);

#define MODULE_ID(name) name

void *VFMA_TaskPtr = nullptr;
uint32_t g_ClearColour = 0;

#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void shenInitDefaultStatsAndLuminance() {
    shenInitDefaultStats();
    SCRL_SetLuminanceEnabled(0);
    SCRL_SetLuminanceChannels(0, 0, 0);
}
#endif

void SetToDisplayModule(TaskData *taskData) {
    (void)taskData;
    HLib_UpdateTaskQueue(MODULE_ID(Display), 0);
}

#if SHENMUE_IS_S1
void SCRL_NoOp_0() {
}
#endif

void HLib_InertTaskCallback(TaskData *taskData) {
    (void)taskData;
}

void NullModule2(TaskData *taskData) {
    (void)taskData;
}

#if SHENMUE_IS_S1
void SCRL_NoOp_1() {
}
#endif

#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void NullTaskCallback(TaskData *taskData) {
    (void)taskData;
}

void HLib_SetCurrentTaskToNULL(TaskData *taskData) {
    (void)taskData;
    njSetBackColor(0xff00af00, 0xffaf0000, 0xff0000af);
    HLib_SetCurrentTaskMainCallback(NullTaskCallback);
}
#else
void shenInitDefaultStatsAndLuminance() {
    shenInitDefaultStats();
    SCRL_SetLuminanceEnabled(0);
    SCRL_SetLuminanceChannels(0, 0, 0);
}
#endif

#endif
