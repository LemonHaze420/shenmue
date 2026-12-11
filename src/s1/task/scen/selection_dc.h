#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SCEN_SELECTION_DC_HPP)
#define SHENMUE_S1_TASK_SCEN_SELECTION_DC_HPP
#include "shenmue_dc.h"
#include "s1/task/scen/scen_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/padc_dc.h"
#include <stddef.h>

enum SHEN_ENUM_CLASS TrialSelectionStage SHEN_ENUM_BASE(int32_t) {
    None = 0,
    Idle = 1,
    SwitchSlot = 2,
    ConfirmCameraMove = 3,
    MoveHand = 4,
    PressButton = 5,
    ReleaseButton = 6,
    DispatchWait = 7,
    DispatchFirst = 8,
    DispatchLast = 9,
    DispatchMiddle = 10,
#if SHENMUE_IS_S1
    DispatchFifth = 11,
    DispatchExtra = 12,
    Cleanup = 13,
    Exit14 = 14,
    Exit15 = 15,
    Cancel = 16,
#else
    DispatchExtra = 11,
    Cleanup = 12,
    Exit13 = 13,
    Exit14 = 14,
    Cancel = 15,
#endif
    TrialSelectionStage_EnumEnd
};











extern const int32_t kTrialSelectionSlots[8];
extern const float kTrialSelectionSlowCurve[7];
extern const float kTrialSelectionFastCurve[5];
extern TrialSelectionStage g_trialSelectionStage;
extern Character *g_trialSelectionOwner;
#if SHENMUE_IS_S1
extern MotionInformationWork *g_trialSelectionMotion;
#else
extern MotionInformationPrefix *g_trialSelectionMotion;
#endif
extern Character *g_trialSelectionHand;
extern Character *g_trialSelectionRig;
extern Mt5Object *g_trialSelectionRigRoot;
extern Vector3 g_trialSelectionRigPosition;
extern Vector3i g_trialSelectionRigRotation;
extern int32_t g_trialSelectionSlot;
extern int32_t g_trialSelectionPreviousSlot;
extern int32_t g_trialSelectionRepeatLeft;
extern int32_t g_trialSelectionRepeatRight;
extern int32_t g_trialSelectionRepeatUp;
extern int32_t g_trialSelectionRepeatDown;
extern int32_t g_trialSelectionFrame;
extern int32_t g_trialSelectionTransitionFrames;
extern const float *g_trialSelectionTransitionCurve;
extern Vector3 g_trialSelectionCameraEyes[12];
extern Vector3 g_trialSelectionCameraTargets[12];
extern Vector3 g_trialSelectionCameraEyeStep;
extern Vector3 g_trialSelectionCameraTargetStep;
extern Vector3 g_trialSelectionHandStep;
extern Vector3 g_trialSelectionPreviousHandPosition;
void BeginTrialSelectionRigTransform();
void BuildTrialSelectionCameraAnchors();
void TranslateTrialSelectionToButton(int32_t slot);
void UpdateTrialSelectionNavigation(SHEN_CONST InputSlot *input);
void UpdateTrialSelectionRepeat(SHEN_CONST InputSlot *input);
void Script_InitMOTMGlobalState(ScenarioContext *context, void *parameters);
void Script_UpdateCharaSelectionScene(ScenarioContext *context, void *parameters);
void Script_ExitCharaSelector(ScenarioContext *context, void *parameters);

#endif

#endif
