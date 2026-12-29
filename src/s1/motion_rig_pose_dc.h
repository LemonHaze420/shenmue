#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_RIG_POSE_DC_HPP)
#define SHENMUE_S1_MOTION_RIG_POSE_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_dc.h"

#if SHENMUE_IS_DEMO
extern Matrix4x4 g_motnBoneFrame;
extern int32_t g_motnBoneTwistAngle;
#endif
extern Matrix4x4 g_motnHeadFrame;
void MOTN_ApplyRootTransform(MotionNodeRuntime *node);
void MOTN_ApplyTransformation(MotionNodeRuntime *node);
void MOTN_AdoptNodeTransform(MotionNodeRuntime *node);
void MOTN_TranslateNode(MotionNodeRuntime *node);
void MOTN_TranslateRotateNode(MotionNodeRuntime *node);
void MOTN_BuildBoneTransform(MotionNodeRuntime *node);
void MOTN_PublishNodeState(MotionNodeRuntime *node);
void MOTN_ApplyAnkleFrame(MotionNodeRuntime *node);
void MOTN_ApplyChestTransform(MotionNodeRuntime *node);
void MOTN_AdjustLookTargets(MotionNodeRuntime *node, int32_t first, int32_t second);
void MOTN_ApplyHeadTransform(MotionNodeRuntime *node);
void MOTN_AimChildNode(MotionNodeRuntime *node);
void MOTN_SolveBoneTransform(MotionNodeRuntime *node);
void MOTN_AimChestNode(MotionNodeRuntime *node);
void MOTN_ConstrainAnkleTarget(const Matrix4x4 *frame, const Vector3 *input, Vector3 *output);
void MOTN_ApplyAkiraRig(MotionNodeRuntime *nodes);
void MOTN_ApplyTogBigRig(MotionNodeRuntime *nodes);
void MOTN_ApplyChaRig(MotionNodeRuntime *nodes);
void MOTN_ApplyDebRig(MotionNodeRuntime *nodes);
void MOTN_ApplyGakKkoRig(MotionNodeRuntime *nodes);
void MOTN_ApplyGenRig(MotionNodeRuntime *nodes);
void MOTN_ApplyOtherHumanStandardRig(MotionNodeRuntime *nodes);
void MOTN_ApplyJijRig(MotionNodeRuntime *nodes);
void MOTN_ApplyKodRig(MotionNodeRuntime *nodes);
void MOTN_ApplyOtherHumanScript09Rig(MotionNodeRuntime *nodes);
void MOTN_ApplyOtherHumanRig(MotionNodeRuntime *nodes);
void MOTN_ApplyOtherHumanScript11Rig(MotionNodeRuntime *nodes);
void MOTN_ApplySypRig(MotionNodeRuntime *nodes);
void MOTN_ApplyAkiraVariantRig(MotionNodeRuntime *nodes);
void MOTN_ApplySypScriptRig(MotionNodeRuntime *nodes);
void MOTN_ApplySinRig(MotionNodeRuntime *nodes);
void MOTN_ApplyCatRig(MotionNodeRuntime *nodes);
void MOTN_ApplyYagRig(MotionNodeRuntime *nodes);
void MOTN_ApplyDogRig(MotionNodeRuntime *nodes);
void MOTN_ApplyPnwRig(MotionNodeRuntime *nodes);
void MOTN_ApplyKittenRig(MotionNodeRuntime *nodes);

#endif

#endif
