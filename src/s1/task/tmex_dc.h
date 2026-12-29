#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_TMEX_HPP)
#define SHENMUE_S1_TASK_TMEX_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "common/math_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

enum SHEN_ENUM_CLASS TMEXUtilityMode SHEN_ENUM_BASE(uint32_t) { OpenScripted = 0, OpenTimed = 1, OpenSleep = 2, CloseSetResult0 = 3, CloseSetResult1 = 4 };

struct TMEXUtilitiesParameters {
    uint32_t operation;
    uint32_t mode;
};




enum SHEN_ENUM_CLASS TMEXLifecycleState SHEN_ENUM_BASE(uint32_t) {
    TMEXLifecycleState_Inactive = 0,
    TMEXLifecycleState_Starting = 1,
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    TMEXLifecycleState_Loaded = 2,
    TMEXLifecycleState_Presenting = 3,
#endif
    TMEXLifecycleState_Active = 4,
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    TMEXLifecycleState_Closing = 5,
#endif
    TMEXLifecycleState_DestroyRequested = 6
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct WatchExaminationWork {
    TMEXLifecycleState phase;
    uint32_t retained04;
    Vector3 position;
    Vector3i rotation;
    Mt5Object *model;
    PackModel *owner;
    int16_t auxiliaryMinute;
    int16_t auxiliaryHour;
    Vector3 savedEye;
    Vector3 savedTarget;
    int32_t savedFieldOfView;
    int32_t savedBaseFieldOfView;
    int32_t savedAuthorState;
    int32_t savedPendingState;
    int32_t savedMotionVisible;
    int32_t savedShadowVisible;
};








extern WatchExaminationWork g_watchExaminationWork;
void TMEX_Reset();
int32_t TMEX_Update();
int32_t TMEX_LoadModel();
void TMEX_FreeModel();
void TMEX_Draw();
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#define WATCH_MODEL_DATA ((shen_name)(SHEN_NAME4('W', 'A', 'T', 'C')))
struct TMEXWork {
    uint8_t suppressKeepOrRevertPrompt;
    uint8_t forceShowWatchNode162;
    TMEXLifecycleState phase;
    Vector3 position;
    Vector3i rotation;
    Mt5Object *model;
    PackModel *owner;
    int16_t auxiliaryMinute;
    int16_t auxiliaryHour;
    Vector3 savedEye;
    Vector3 savedTarget;
    int32_t savedFieldOfView;
    int32_t savedBaseFieldOfView;
    int32_t savedAuthorState;
    int32_t savedPendingState;
    int32_t savedMotionVisible;
    int32_t savedShadowVisible;
    Task *task;
    uint8_t displayFlag;
    uint8_t presentationState;
    uint16_t savedUiState;
    uint16_t savedSicnTaskActive;
    uint16_t savedCurrentSicn;
    uint8_t savedDefaultHelpTokenID;
    uint8_t savedDButtonID;
};
extern struct TMEXWork g_tmexWork;
enum { kWatchMotionAnimation = 1556 };
void TMEX_Reset();
int32_t TMEX_LoadModel();
void TMEX_FreeModel();
void TMEX_Draw(void *parameter);
void TMEX_ClosePresentation();
void TMEX_ForceClosePresentation();
#endif

struct TMEXRuntimeState {
    int32_t hourHandAngle SHEN_DEFAULT(0);
    int32_t minuteHandAngle SHEN_DEFAULT(0);
    int32_t auxiliaryHourHandAngle SHEN_DEFAULT(0);
    int32_t auxiliaryMinuteHandAngle SHEN_DEFAULT(0);
    uint16_t inputFlags SHEN_DEFAULT(0);
    uint16_t maskedInputFlags SHEN_DEFAULT(0);
    uint8_t showDateWindow SHEN_DEFAULT(0);
    uint8_t showAuxiliaryHands SHEN_DEFAULT(0);
    uint8_t renderRequested SHEN_DEFAULT(0);
    uint8_t overlayReady SHEN_DEFAULT(0);
    uint32_t handUpdateCount SHEN_DEFAULT(0);
    uint32_t renderCount SHEN_DEFAULT(0);
    PackModel *watchModelOwner SHEN_DEFAULT(nullptr);
};

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
typedef struct TMEXControl {
    int8_t flag;
    int8_t mode;
    int8_t controlBlocked;
    uint32_t requestFrames;
    uint32_t transitionFrames;
    uint32_t currentMode;
    uint32_t authorFrames;
} TMEXControl;
extern TMEXControl g_tmexControl;
#define TMEX_CONTROL g_tmexControl
#define g_TMEX_Flag TMEX_CONTROL.flag
#define g_tmex_val TMEX_CONTROL.mode
#define g_tmexValHigh TMEX_CONTROL.controlBlocked
#define g_tmexRequestFrames TMEX_CONTROL.requestFrames
#define g_tmexTransitionFrames TMEX_CONTROL.transitionFrames
#define g_TMEX_CurrentMode TMEX_CONTROL.currentMode
#define g_tmexAuthorFrames TMEX_CONTROL.authorFrames
#define g_playerCameraControlMode TMEX_CONTROL.mode
#else
extern uint8_t g_TMEX_Flag;
extern uint8_t g_tmex_val;
extern uint32_t g_TMEX_CurrentMode;
extern uint32_t g_tmexRequestFrames;
extern uint32_t g_tmexTransitionFrames;
extern uint32_t g_tmexAuthorFrames;
#endif
extern TMEXLifecycleState g_TMEX_lifecycleState;

extern uint8_t g_TMEX_State;
extern uint8_t g_TMEX_displayFlag;
extern uint8_t g_tmex_suppressKeepOrRevertPrompt;
extern uint8_t g_TMEX_forceShowWatchNode162;
extern Vector3 g_tmpCameraLookAtV3_2;
extern Vector3i g_TMEX_watchModelRotation;
extern void *WatchModelFilePtr;
extern uint32_t g_TMEX_auxHandsPackedTime;
extern Vector3 g_tmpCameraPosV3;
extern Vector3 g_tmpCameraLookAtV3_1;
extern int32_t g_dCameraPerspective;
extern int32_t g_TMEX_savedFieldOfView;
extern int32_t g_TMEX_savedAuthorState;
extern int32_t g_TMEX_savedTempGameState;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
extern int32_t g_TMEX_savedRyoVisibilityFlag;
extern int32_t g_TMEX_savedRyoUnknown10Flag;
#else
extern uint8_t g_TMEX_savedRyoVisibilityFlag;
extern uint8_t g_TMEX_savedRyoUnknown10Flag;
#endif
extern uint16_t g_TMEX_savedUiState;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
extern uint16_t g_TMEX_savedSicnTaskActive;
#else
extern uint8_t g_TMEX_savedSicnTaskActive;
#endif
extern uint16_t g_TMEX_savedCurrentSicn;
extern uint8_t g_TMEX_savedDefaultHelpTokenID;
extern uint8_t g_TMEX_savedDButtonID;

extern Task *g_tmexTask;

TMEXRuntimeState *TMEX_GetRuntimeState(void);
void TMEX_ResetForceCancelRequest();
bool TMEX_Process();
void TMEX_SetAuxiliaryTime(uint32_t packedTime, bool forceDateWindow);
uint32_t TMEXUtilities(uint32_t mode);
#if SHENMUE_IS_DC && SHENMUE_IS_S1
int32_t TMEX_GetResult();
int32_t TMEX_GetPresentationState();
void TMEX_SetDateWindowVisible(int32_t visible);
bool TMEX_IsTimedModeActive();
#endif
void Script_TMEXUtilities(ScenarioContext *context, void *rawParams);
#if SHENMUE_IS_DC && SHENMUE_IS_S1
int32_t TMEX_Callback(TaskData *taskData);
#else
void TMEX_Callback(TaskData *taskData);
#endif
void EnqueueTMEX();
void DestroyTMEX();

#endif
