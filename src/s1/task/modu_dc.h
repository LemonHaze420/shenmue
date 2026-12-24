#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_MODU_HPP)
#define SHENMUE_S1_TASK_MODU_HPP
#include "s1/hlib_dc.h"

extern uint32_t g_moduleInputActivityFlags;
extern uint32_t g_moduleInputActivityFrames;
extern uint32_t g_moduleFrameCount;
extern int32_t g_ctrlInitializedFrameCount;
extern uint8_t g_ctrlInitialized;
extern int32_t g_moduleInputSuppressFrames;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
void SetModuleInputSuppressFrames(int32_t frames);
#endif

void MODU_Callback(TaskData *taskData);

void MODU_Script_shenRequestGameModule(ScenarioContext *context, void *rawParams);

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void MODU_SetActivityFlag(int32_t index);
void MODU_ClearActivityFlag(int32_t index);
uint32_t MODU_GetActivityFlag(int32_t index);
#endif

#endif
