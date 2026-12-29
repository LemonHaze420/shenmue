#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_EVALUATION_DC_HPP)
#define SHENMUE_S1_MOTION_EVALUATION_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/motion_dc.h"

extern const Vector3i *g_motnNextEntityEuler;
extern Matrix4x4 g_motnPreviousRootFrame;
extern Matrix4x4 g_motnCurrentRootFrame;
extern Matrix4x4 g_motnRootTranslationFrame;
extern Vector3 g_motnTargetPosition;
extern Matrix4x4 g_motnBlendStartFrame;
extern Matrix4x4 g_motnBlendEndFrame;
extern int32_t g_motnNeedsEntityRotation;
void MOTN_BlendPosition(float amount, Vector3 *output, const Vector3 *source, const Vector3 *active);
void MOTN_ApplyRotationAim(MotionNodeRuntime *node, const Vector3 *target);
void MOTN_ApplyBindRotationAim(MotionNodeRuntime *node, const Vector3 *target);
void MOTN_BlendNodeTranslationRotation(float amount, MotionNodeRuntime *templateNode, MotionNodeRuntime *source, MotionNodeRuntime *active);
void MOTN_SolveBlendedBoneHierarchy(float amount, MotionNodeRuntime *templateNode, MotionNodeRuntime *source, MotionNodeRuntime *active);
void MOTN_CaptureBlendedLimbTwist(MotionNodeRuntime *node, const Vector3 *target);
MotionNodeRuntime *MOTN_FindBranchNode(int32_t nodeId, MotionNodeRuntime *node);
void MOTN_SetNodeInterpolation(float amount, MotionNodeRuntime *nodes);
void MOTN_SetBranchInterpolation(float amount, MotionNodeRuntime *node);
void MOTN_AlignBlendNodes(MotionNodeRuntime *reference, MotionNodeRuntime *nodes, uint32_t tracked);
void MOTN_AlignBlendNodesXZ(MotionNodeRuntime *reference, MotionNodeRuntime *nodes, uint32_t tracked);
void MOTN_ApplyNodeConstraints(MotionInformationPrefix *motion);
void MOTN_ApplyArmTargetsAndLengthClamp(MotionNodeRuntime *source, MotionNodeRuntime *active);
void MOTN_RestoreAnklePositions(MotionNodeRuntime *source, MotionNodeRuntime *active);
void MOTN_ApplyBoneHierarchyTransform(MotionNodeRuntime *templateNode, MotionNodeRuntime *poseNode);
void MOTN_ApplyBlendedHierarchyTransform(MotionNodeRuntime *templateNode, MotionNodeRuntime *source, MotionNodeRuntime *active);
void MOTN_ApplyNodeTranslationRotation(MotionNodeRuntime *node);
void MOTN_SolveBoneHierarchyTransform(MotionNodeRuntime *templateNode, MotionNodeRuntime *poseNode);

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
#define MOTN_SCALE_FRAME_DELTA(value) ((void)0)
#else
#define MOTN_SCALE_FRAME_DELTA(value) \
    do { \
        if (g_framePresentationPermission > 0) \
            (value) *= 1.1875f; \
        else if (g_framePresentationPermission == 0) \
            (value) *= 0.0625f; \
    } while (0)
#endif

extern const Vector3i *g_motnNextEntityEuler;
extern Matrix4x4 g_motnBlendStartFrame;
extern Matrix4x4 g_motnBlendEndFrame;
void MOTN_ApplyRotationAim(MotionNodeRuntime *node, const Vector3 *target);
void MOTN_ApplyBindRotationAim(MotionNodeRuntime *node, const Vector3 *target);
extern Matrix4x4 g_motnPreviousRootFrame;
extern Matrix4x4 g_motnCurrentRootFrame;
extern Matrix4x4 g_motnRootTranslationFrame;
extern Vector3 g_motnTargetPosition;
extern float g_motnTargetWeight;
extern int32_t g_motnNeedsEntityRotation;
void MOTN_BlendPosition(float amount, Vector3 *output, const Vector3 *source, const Vector3 *active);
void MOTN_BlendNodeTranslationRotation(float amount, MotionNodeRuntime *source, MotionNodeRuntime *active);
void MOTN_SolveBlendedBoneHierarchy(float amount, MotionNodeRuntime *source, MotionNodeRuntime *active);
void MOTN_ApplyNodeTranslationRotation(MotionNodeRuntime *node);
void MOTN_SolveBoneHierarchyTransform(MotionNodeRuntime *templateNode, MotionNodeRuntime *poseNode);
void MOTN_EvaluatePose(MotionInformationWork *motion, int32_t previous, int32_t publishResult);
void MOTN_AlignBlendNodes(MotionNodeRuntime *reference, MotionNodeRuntime *nodes, uint32_t tracked);
void MOTN_AlignBlendNodesXZ(MotionNodeRuntime *reference, MotionNodeRuntime *nodes, uint32_t tracked);
void MOTN_ApplyNodeConstraints(MotionInformationWork *motion);
void MOTN_ApplyArmTargetsAndLengthClamp(MotionNodeRuntime *source, MotionNodeRuntime *active);
#if defined(SHENMUE_S1_SHC)
void MOTN_RestoreAnklePositions(MotionNodeRuntime *source, MotionNodeRuntime *active);
#else
void MOTN_RestoreAnklePositions(MotionNodeRuntime *source);
#endif
void MOTN_ApplyBoneHierarchyTransform(MotionNodeRuntime *templateNode, MotionNodeRuntime *poseNode);
void MOTN_ApplyBlendedHierarchyTransform(MotionNodeRuntime *templateNode, MotionNodeRuntime *source);
int32_t MOTN_EvaluateRawPrimaryPose(MotionInformationWork *motion, MotionNodeRuntime *nodes, int32_t stage);
int32_t MOTN_EvaluateRawBlendedPose(MotionInformationWork *motion, MotionNodeRuntime *source, MotionNodeRuntime *active, int32_t stage);
void MOTN_ProcessSequenceInterpolation(MotionInformationWork *motion);
void MOTN_UpdateCubicSequenceNodes(MotionNodeRuntime *source, MotionNodeRuntime *active);
void MOTN_RecursiveCubicBlend(MotionNodeRuntime *active, MotionNodeRuntime *source);
extern uint32_t g_motnArmBlendMode;

#endif

#endif
