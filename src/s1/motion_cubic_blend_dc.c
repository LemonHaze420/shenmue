#include "shenmue_dc.h"
#include "s1/motion_evaluation_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/initialization_dc.h"
#include "s1/motion_adjust_dc.h"
#include "s1/motion_clock_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_rigs_dc.h"
#include "s1/motion_update_dc.h"
#include <mathf.h>

extern const Vector3i *g_motnEntityEuler;
extern const Vector3i *g_motnNextEntityEuler;
extern float g_motnTimerRef;
extern float g_motnFrameEnd;
extern float g_motnFrameStart;
extern float g_motnResidualTime;
extern uint32_t g_motnMirror;
extern uint32_t g_motnArmBlendMode;

static inline bool AcceptPoseEvaluation(MotionInformationWork *motion);
static inline void RunMotionCallbacks(MotionInformationWork *motion);
static inline float PresentationFrameDelta(float delta);
static inline void AlignBlendNodes(MotionInformationWork *motion, MotionNodeRuntime *reference, MotionNodeRuntime *nodes);
static inline void StepBlendRamp(MotionInformationWork *motion);

#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
#include "s1/motion_cubic_blend_dc.inc"
#endif

#include "platform/dc/sdk_dc.h"
#include "s1/motion_fcv_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_primary_dc.h"
#include "s1/motion_secondary_pose_dc.h"

#if defined(SHENMUE_S1_SHC)
void MOTN_CaptureNodeEulerAnglesWithoutHandRotation(MotionNodeRuntime *nodes);
#pragma inline(TransformSecondaryTarget)

static void TransformSecondaryTarget(Vector3 *point) {
    WorldToMatrixLocalPoint(&g_motnSecondaryAnchorFrame, point);
}
#else
static void CaptureSecondaryTarget(const MotionNodeRuntime *node, Vector3 *point) {
    point->x = node->effectorPosition.x;
    point->y = node->effectorPosition.y;
    point->z = node->effectorPosition.z;
    WorldToMatrixLocalPoint(&g_motnSecondaryAnchorFrame, point);
}
#endif

void MOTN_UpdateSecondaryMotion(MotionInformationWork *motion) {
    int32_t target;
    float weight;
#if defined(SHENMUE_S1_SHC)
    if (motion->secondaryBlendSeed != 0 && (motion->motionScaleFrames < -5 || motion->motionScaleFrames > 5))
#else
    if (motion->secondaryBlendSeed && (motion->motionScaleFrames < -5 || motion->motionScaleFrames > 5))
#endif
        --motion->secondaryBlendSeed;
    weight = MOTN_CalculateBlendRatio(motion->secondaryBlendFramesPrevious - motion->secondaryBlendSeed, motion->secondaryBlendFramesPrevious);
    if (-motion->baseMotionScale + 1.0f > 1.1920929e-07f && motion->baseMotionScale < weight)
        weight = motion->baseMotionScale;
    if (((MotionNodeRuntime *)(motion->secondaryNodes))->pairedSourceNode != motion->activeNodes && -motion->secondaryBlendFrameScale + 1.0f > 1.1920929e-07f &&
        (motion->motionScaleFrames < -5 || motion->motionScaleFrames > 5)) {
        motion->motionScaleFrames = 4;
        motion->motionScaleBlendStart = motion->secondaryBlendFrameScale;
    }
    if (motion->motionScaleFrames > -6 && motion->motionScaleFrames < 6) {
        if (motion->secondaryBlendSeed && -motion->secondaryBlendFrameScale + 1.0f < 1.1920929e-07f) {
            motion->motionScaleBlendStart = motion->baseMotionScale;
            motion->secondaryBlendSeed = 0;
        }
        weight = -(((-motion->motionScaleBlendStart + 1.0f) * SHEN_FABS(((float)(motion->motionScaleFrames)))) / 5.0f) + 1.0f;
        --motion->motionScaleFrames;
    }
    if (((MotionNodeRuntime *)(motion->secondaryNodes))->pairedSourceNode != motion->activeNodes && -motion->secondaryBlendFrameScale + 1.0f < 1.1920929e-07f)
        MOTN_LinkSecondaryNodes(((MotionNodeRuntime *)(motion->secondaryNodes)), ((MotionNodeRuntime *)(motion->activeNodes)));
    if (motion->motionFlags & 0x4000000U) {
        if (motion->secondaryFrameEnd - motion->secondaryFrameTimer < ((float)(motion->secondaryBlendFramesPrevious))) {
            weight = MOTN_CalculateBlendRatio(((int32_t)(motion->secondaryFrameEnd - motion->secondaryFrameTimer + 1.0f)), motion->secondaryBlendFramesPrevious);
            motion->motionScaleFrames = 10;
        }
    } else if (motion->secondaryBlendCountdown) {
        if (((MotionNodeRuntime *)(motion->secondaryNodes))->pairedSourceNode == motion->activeNodes &&
            (motion->motionScaleFrames < -5 || motion->motionScaleFrames > 5)) {
            weight = MOTN_CalculateBlendRatio(motion->secondaryBlendCountdown, motion->secondaryBlendFramesPrevious);
            motion->motionScaleFrames = 10;
        } else {
            ++motion->secondaryBlendCountdown;
        }
    }
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    if (weight > 1.0f)
        weight = 1.0f;
    if (weight < 0.0f)
        weight = 0.0f;
#endif
    motion->secondaryBlendFrameScale = weight;
#if defined(SHENMUE_S1_SHC)
    MOTN_SetNodeInterpolation(motion->secondaryNodes, 1.0f - weight);
#else
    MOTN_SetNodeInterpolation(1.0f - weight, ((MotionNodeRuntime *)(motion->secondaryNodes)));
#endif
    if (MOTN_GetAnimationFlag(motion->secondaryAnimId)) {
        Matrix4x4_Push(nullptr);
#if defined(SHENMUE_S1_SHC)
        UnitCurrentMatrix();
#else
        njUnitMatrix(nullptr);
#endif
        MOTN_EvaluateRawSecondaryPose(motion, ((MotionNodeRuntime *)(motion->secondaryNodes)));
        if (!MOTN_GetAnimationFlag(motion->currentAnimId)) {
            MOTN_CaptureIKNodePositions(((MotionNodeRuntime *)(motion->secondaryNodes)));
            if (motion->sourceNodes) {
                int32_t target;
                for (target = 1; target < 10; ++target) {
                    MotionNodeRuntime *node;
                    if ((node = MOTN_FindNode(kMotionTrackedNodeIds[target], ((MotionNodeRuntime *)(motion->sourceNodes))))) {
#if defined(SHENMUE_S1_SHC)
                        Vector3 *point = &g_motnSecondaryTargets[target];
                        point->x = node->effectorPosition.x;
                        point->y = node->effectorPosition.y;
                        point->z = node->effectorPosition.z;
                        TransformSecondaryTarget(point);
#else
                        CaptureSecondaryTarget(node, &g_motnSecondaryTargets[target]);
#endif
                    }
                }
            }
        }
        Matrix4x4_Pop(1);
        return;
    }
    g_motnFrameCount = MOTN_GetFrameCountFromAnimId(motion->secondaryAnimId);
    g_motnMirror = (motion->motionFlags & 0x100000U) ? 1 : 0;
    g_motnReverse = 0;
    g_motnEntityEuler = nullptr;
    Matrix4x4_Push(nullptr);
#if defined(SHENMUE_S1_SHC)
    UnitCurrentMatrix();
    MOTN_EvaluateSecondaryFCVPose(motion->secondaryNodes, motion->secondaryFrameTimer);
#else
    njUnitMatrix(nullptr);
    MOTN_EvaluateSecondaryFCVPose(motion->secondaryFrameTimer, ((MotionNodeRuntime *)(motion->secondaryNodes)));
#endif
    Matrix4x4_Pop(1);
    if (!motion->sourceNodes)
        return;
#if defined(SHENMUE_S1_SHC)
    if (1.0f != ((MotionNodeRuntime *)(motion->secondaryNodes))->interpolationAmount && MOTN_GetAnimationFlag(motion->currentAnimId)) {
#else
    if (((MotionNodeRuntime *)(motion->secondaryNodes))->interpolationAmount != 1.0f && MOTN_GetAnimationFlag(motion->currentAnimId)) {
#endif
#if defined(SHENMUE_S1_SHC)
        MOTN_CaptureNodeEulerAnglesWithoutHandRotation(motion->secondaryNodes);
#else
        const int32_t right = g_pMotion->rightHandRotationAngle;
        const int32_t left = g_pMotion->leftHandRotationAngle;
        g_pMotion->rightHandRotationAngle = 0;
        g_pMotion->leftHandRotationAngle = 0;
        MOTN_CaptureNodeEulerAngles(((MotionNodeRuntime *)(motion->secondaryNodes)));
        g_pMotion->rightHandRotationAngle = right;
        g_pMotion->leftHandRotationAngle = left;
#endif
        return;
    }
    for (target = 1; target < 10; ++target) {
        MotionNodeRuntime *node;
        if ((node = MOTN_FindBranchNode(kMotionTrackedNodeIds[target], ((MotionNodeRuntime *)(motion->sourceNodes))))) {
#if defined(SHENMUE_S1_SHC)
            Vector3 *point = &g_motnSecondaryTargets[target];
            point->x = node->effectorPosition.x;
            point->y = node->effectorPosition.y;
            point->z = node->effectorPosition.z;
            TransformSecondaryTarget(point);
#else
            CaptureSecondaryTarget(node, &g_motnSecondaryTargets[target]);
#endif
        }
    }
}

#if defined(SHENMUE_S1_SHC)

#if defined(SHENMUE_TARGET_S1_DC_EU) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#include "s1/motion_contact_dc.h"
#include "s1/motion_model_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/obje_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_rig_pose_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/motion_model_pose_dc.inc"
#include "s1/motion_contact_update_dc.inc"
#include "s1/motion_transition_frame_dc.inc"
#endif
#endif

#endif
