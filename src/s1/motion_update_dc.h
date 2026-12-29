#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_UPDATE_DC_HPP)
#define SHENMUE_S1_MOTION_UPDATE_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/motion_dc.h"

extern int32_t g_motionPreviousUpdateMode;
bool MOTN_IsAnimationUnavailable(uint16_t animationId);
void MOTI_StorePreviousRootRotation(MotionInformationPrefix *motion);
int32_t MOTI_Update(MotionInformationPrefix *motion);
void MOTI_UpdateSecondaryMotion(MotionInformationPrefix *motion);
int32_t MOTI_EvaluateRawPose(MotionInformationPrefix *motion, int32_t mode);
int32_t MOTI_EvaluateActivePose(MotionInformationPrefix *motion);
int32_t MOTI_EvaluateStandardBlend(MotionInformationPrefix *motion);
int32_t MOTI_EvaluatePreviousPoseBlend(MotionInformationPrefix *motion);
int32_t MOTI_EvaluateFrameCarryBlend(MotionInformationPrefix *motion);
int32_t MOTI_EvaluateTransitionBlend(MotionInformationPrefix *motion);
int32_t MOTI_EvaluateHeldFrameBlend(MotionInformationPrefix *motion);
int32_t MOTI_EvaluateHeldRootBlend(MotionInformationPrefix *motion);
int32_t MOTI_EvaluateCubicSequenceBlend(MotionInformationPrefix *motion);
int32_t MOTI_EvaluateCubicPositionBlend(MotionInformationPrefix *motion);
int32_t MOTI_EvaluateCubicRotationBlend(MotionInformationPrefix *motion);

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"

extern uint32_t g_motionDenormalModeChanged;
extern uint32_t g_motnIgnoreArmIK;
extern int32_t g_currentMotionUpdateMode;
extern uint32_t g_motionSoundEnabled;
extern int32_t g_motnRightKneeValid;
extern int32_t g_motnRightAnkleValid;
extern int32_t g_motnLeftKneeValid;
extern int32_t g_motnLeftAnkleValid;
extern Vector3 g_motnRightKnee;
extern Vector3 g_motnRightAnkle;
extern Vector3 g_motnLeftKnee;
extern Vector3 g_motnLeftAnkle;
void MOTN_EnableDenormalFlush();
void MOTN_RestoreDenormalMode();
bool MOTN_IsAnimationUnavailable(uint16_t animationId);
void MOTN_CaptureTrackedNodePosition(MotionInformationWork *motion);
int32_t PlayMotionForRyo(MotionInformationWork *motion, uint16_t animationId);
void MOTN_UpdateFrameTimer(MotionInformationWork *motion);
void MOTN_ApplyTurnCurve(float start, float frame, float end, const Vector3i *command, Vector3i *rotation);
int32_t MOTN_PlaySecondaryMotion(MotionInformationWork *motion, uint16_t animationId, int16_t nodeId, float start, float end, uint32_t flags);
void MOTN_ClearSecondaryMotion(MotionInformationWork *motion);
void MOTN_UpdateSecondaryMotion(MotionInformationWork *motion);
int32_t MOTN_EvaluateRawMotion(MotionInformationWork *motion, int32_t playResult);
int32_t MOTN_EvaluateActiveMotion(MotionInformationWork *motion);
int32_t MOTN_EvaluateStandardBlend(MotionInformationWork *motion);
int32_t MOTN_EvaluatePreviousPoseBlend(MotionInformationWork *motion);
int32_t MOTN_EvaluateFrameCarryBlend(MotionInformationWork *motion);
int32_t MOTN_EvaluateTransitionNodesBlend(MotionInformationWork *motion);
int32_t MOTN_EvaluateCubicSequenceBlend(MotionInformationWork *motion);
int32_t MOTN_AdvanceFrameTimer(
    float *timer, float *reference, float *residual, int32_t loop, int32_t reverse, int32_t compensateWrap, float start, float end, float delta);
int32_t AdjustBoneRotation(MotionNodeRuntime *node, float blend, int16_t previousAngle);
void Matrix4x4_RecursiveRotateMatrix(MotionNodeRuntime *node, const Matrix4x4 *matrix);
void MOTN_UpdateRootMotionDelta(MotionInformationWork *motion);
void MOTI_StorePreviousRootRotation(MotionInformationWork *motion);
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
uint32_t MOTN_ExtractSpineYaw(MotionInformationWork *motion);
#else
uint16_t MOTN_ExtractSpineYaw(MotionInformationWork *motion);
#endif
void AddFloatToIntArray(MotionNodeRuntime *nodes, const Vector3 *offset);
void ApplyBoneTransformRecursive(MotionNodeRuntime *nodes, const Matrix4x4 *matrix);
int32_t MOTI_Update(MotionInformationWork *motion);

#endif

#endif
