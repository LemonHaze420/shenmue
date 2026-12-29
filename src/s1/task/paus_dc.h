#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_PAUS_HPP)
#define SHENMUE_S1_TASK_PAUS_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"

#include <stdbool.h>
#include <stdint.h>
enum PauseStateBits SHEN_ENUM_BASE(int32_t) {
    PAUSE_STATE_INIT = 0x001,
    PAUSE_STATE_PAUSED = 0x002,
    PAUSE_STATE_HIDE_HELP = 0x010,
    PAUSE_STATE_FREE = 0x020,
    PAUSE_STATE_AUDIO_PAUSED = 0x100
};

typedef bool (*PauseQuery)();
typedef void (*PauseSetState)(bool paused);
typedef void (*PauseScreenTransition)(bool opening);

struct PauseRuntimeBindings {
    PauseQuery inputEnabled SHEN_DEFAULT(nullptr);
    PauseQuery debugPauseRequested SHEN_DEFAULT(nullptr);
    PauseQuery modalActive SHEN_DEFAULT(nullptr);
    PauseQuery menuBackgroundVisible SHEN_DEFAULT(nullptr);
    PauseSetState setEffectsPaused SHEN_DEFAULT(nullptr);
    PauseSetState setAudioPaused SHEN_DEFAULT(nullptr);
    PauseSetState setGlobalScenePaused SHEN_DEFAULT(nullptr);
    PauseScreenTransition transitionPauseScreen SHEN_DEFAULT(nullptr);
};

extern PauseRuntimeBindings g_pauseRuntime;
extern int32_t g_pauseFrameAdvanceDebugState;
extern int32_t g_pauseFrameAdvanceState;
extern int32_t g_controllerReconnectHandled;
extern int32_t g_pauseInputRequest;
extern int32_t g_pauseInputTransitionPending;
extern int32_t g_controllerHelpOverlayState;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#define g_pauseActiveState Shenmue_nPauseState
#endif

extern int32_t g_pauseActiveState;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
extern Task *g_pauseTask;
extern int32_t g_pauseBlinkCounter;
extern int32_t g_pauseTemporaryMessageFrames;
extern const char *g_pauseTemporaryMessage;
void PAUS_SetFreeState();
#if defined(SHENMUE_S1_SHC)
void PAUS_SetFlag80();
void PAUS_ClearFlag80();
int32_t PAUS_IsHelpHidden();
#endif
void PAUS_ClearFreeState();
uint8_t PAUS_GetMenuPauseState();
#endif

void PAUS_BindRuntime(SHEN_CREF(PauseRuntimeBindings) bindings);
void PAUS_RequestToggle();
void PAUS_BeginLifecycleValidation();
bool PAUS_IsLifecycleValidationComplete();
void PAUS_ResetRuntime();
void ModifyTasksForPauseScreen();
bool GetInputStateForHelp();
void CalculateCycleManagerTime(uint32_t mode);

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void PAUS_Init();
#endif
void PAUS_Callback(TaskData *taskData);

#if SHENMUE_IS_DC && SHENMUE_IS_S1
extern Task *g_pauseTask;
uint8_t PAUS_GetMenuPauseState();
void PAUS_ClearFreeState();
void PAUS_SetFreeState();
#if defined(SHENMUE_S1_SHC)
void PAUS_SetFlag80();
void PAUS_ClearFlag80();
int32_t PAUS_IsHelpHidden();
#endif

#endif

#endif
