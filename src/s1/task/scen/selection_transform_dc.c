#include "shenmue_dc.h"
#include "s1/task/scen/selection_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_dc.h"

TrialSelectionStage g_trialSelectionStage = None;
Character *g_trialSelectionOwner;
#if SHENMUE_IS_S1
MotionInformationWork *g_trialSelectionMotion;
#else
MotionInformationPrefix *g_trialSelectionMotion;
#endif
Character *g_trialSelectionHand;
Character *g_trialSelectionRig;
Mt5Object *g_trialSelectionRigRoot;
Vector3 g_trialSelectionRigPosition;
Vector3i g_trialSelectionRigRotation;
int32_t g_trialSelectionSlot;
int32_t g_trialSelectionPreviousSlot;
int32_t g_trialSelectionRepeatLeft;
int32_t g_trialSelectionRepeatRight;
int32_t g_trialSelectionRepeatUp;
int32_t g_trialSelectionRepeatDown;
int32_t g_trialSelectionFrame;
int32_t g_trialSelectionTransitionFrames;
const float *g_trialSelectionTransitionCurve = nullptr;
Vector3 g_trialSelectionCameraEyes[12];
Vector3 g_trialSelectionCameraTargets[12];
Vector3 g_trialSelectionCameraEyeStep;
Vector3 g_trialSelectionCameraTargetStep;
Vector3 g_trialSelectionHandStep;
Vector3 g_trialSelectionPreviousHandPosition;

void BeginTrialSelectionRigTransform() {
    PushUnitMatrix();
    TranslateCurrent(g_trialSelectionRigPosition.x, g_trialSelectionRigPosition.y, g_trialSelectionRigPosition.z);
    RotateCurrentX(g_trialSelectionRigRotation.x);
    RotateCurrentY(g_trialSelectionRigRotation.y);
    RotateCurrentZ(g_trialSelectionRigRotation.z);
}

#endif
