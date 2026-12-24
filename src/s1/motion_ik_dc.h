#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_IK_DC_HPP)
#define SHENMUE_S1_MOTION_IK_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/motion_rig_pose_dc.h"

void MOTN_CalculateJointSinCos(float firstLength, float distance, float secondLength, int32_t flipped, float *sine, float *cosine);
int32_t MOTN_InterpolateMatrices(float amount, Matrix4x4 *output, const Matrix4x4 *first, const Matrix4x4 *second);
void MOTN_ApplyHalfUpperBodyTurn();
void MOTN_ApplyUpperBodyTurn();
void MOTN_UpdateUpperBodyLookYaw();
void MOTN_CaptureLimbTwist(MotionNodeRuntime *node);
void MOTN_AimHeadChild(MotionNodeRuntime *node, const Vector3 *target);
void MOTN_TransformHeadTarget(const Matrix4x4 *frame, const Vector3 *input, Vector3 *output);

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"
extern const Vector3 *g_motnAnkleKnee;
extern const Vector3 *g_motnAnkleRelease;
extern float g_motnAnkleReach;
extern int32_t g_motnAnkleKneeValid;
extern int32_t g_motnAnkleReleaseValid;
void MOTN_ApplyAnkleWorldTarget(const Vector3 *world, Vector3 *target, int32_t *blendFrames);
void MOTN_ApplyAnkleReleaseTarget(Vector3 *target, int32_t *blendFrames);
int32_t MOTN_InterpolateMatrices(float amount, Matrix4x4 *output, const Matrix4x4 *first, const Matrix4x4 *second);
void MOTN_AimHeadChild(MotionNodeRuntime *node, const Vector3 *target);
void MOTN_ApplyHalfUpperBodyTurn();
void MOTN_ApplyUpperBodyTurn();
void MOTN_UpdateUpperBodyLookYaw();
void MOTN_TransformHeadTarget(const Matrix4x4 *frame, const Vector3 *input, Vector3 *output);
void MOTN_CalculateJointSinCos(float firstLength, float distance, float secondLength, int32_t flipped, float *sine, float *cosine);

#endif

#endif
