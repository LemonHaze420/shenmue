#include "shenmue_dc.h"
#include "s1/motion_head_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_rig_pose_dc.h"
#include <mathf.h>
#include "s1/motion_evaluation_dc.h"
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
#include "s1/initialization_dc.h"
#endif

#include "s1/motion_decode_dc.h"
#include "s1/motion_registry_dc.h"
#include "common/matrix_stack_dc.h"
#include "s1/motion_raw_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_secondary_pose_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_fcv_dc.h"

void MOTN_ResolveRawSecondaryFrame(MotionInformationWork *motion, MotionRawFrameContext *context) {
    context->fraction = motion->secondaryFrameTimer - ((float)(((int32_t)(motion->secondaryFrameTimer))));
    context->referenceFraction = 0.0f;
    context->flags = 0;
    MOTN_ResolveRawWords(context, motion->secondaryAnimId, ((int32_t)(motion->secondaryFrameTimer)), 0);
    MOTN_ResolveRawWords(context, motion->secondaryAnimId, ((int32_t)(motion->secondaryFrameTimer)), 1);
    MOTN_ResolveRawRecords(context, motion->secondaryAnimId, ((int32_t)(motion->secondaryFrameTimer)));
    MOTN_ResolveRawReferenceRecords(context, motion->secondaryAnimId, 0);
    MOTN_ResolveRawPreviousWords(context, motion->secondaryAnimId, 0);
    context->entityYaw = 0;
}

#if defined(SHENMUE_S1_SHC)
#include "s1/motion_raw_secondary_node_dc.inc"
#endif

void MOTN_EvaluateRawSecondaryPose(MotionInformationWork *motion, MotionNodeRuntime *nodes) {
    MotionRawFrameContext context;
    uint8_t child;
    g_motnMirror = g_pMotion->motionFlags & 0x100000U ? 1 : 0;

    MOTN_ResolveRawSecondaryFrame(motion, &context);
    MOTN_ReadRawRootPosition(motion, &context);
    nodes->effectorPosition.x = context.rootPosition.x;
    nodes->effectorPosition.y = context.rootPosition.y;
    nodes->effectorPosition.z = context.rootPosition.z;
    nodes->bindEuler.x = context.currentWords[0][0];
    nodes->bindEuler.y = context.currentWords[0][1];
    nodes->bindEuler.z = context.currentWords[0][2];
    MOTN_ApplyRawRootTransform(motion, &context, nodes);
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_StoreCurrentPairs(nodes->transform);
#else
    GetMatrix(nodes->transform);
#endif
    nodes->u.u.bindFlags |= 2U;
    for (child = 0; child < ((int8_t)(nodes->childCount)); ++child)
        MOTN_EvaluateRawSecondaryNode(nodes->children[child], &context, context.currentWords[0], context.nextWords[0]);
}

#if defined(SHENMUE_S1_SHC)
void MOTN_ReadAbsoluteNodePosition(float frame, MotionNodeRuntime *node) {
    g_RootMotionVector.x = g_RootMotionVector.y = g_RootMotionVector.z = 0.0f;
    MOTN_ReadNodePosition(frame, node);
}

#endif

int32_t MOTN_EvaluatePrimaryFCVPose(float frame, MotionNodeRuntime *nodes, const Vector3 *position, int8_t stage, Vector3 *rootOffset) {
    int32_t visible;
    MOTN_ExtractRootMotion(nodes, frame);
    if (g_pMotion->motionFlags & 0x400U) {
#if defined(SHENMUE_S1_SHC)
        float *const rootX = &g_RootMotionVector.x;
        *rootX -= nodes->effectorPosition.x;
#else
        g_RootMotionVector.x = g_RootMotionVector.x - nodes->effectorPosition.x;
#endif
        g_RootMotionVector.y = g_RootMotionVector.y - nodes->effectorPosition.y;
        g_RootMotionVector.z = g_RootMotionVector.z - nodes->effectorPosition.z;
#if defined(SHENMUE_S1_SHC)
        nodes->effectorPosition.x = 0.0f;
        nodes->effectorPosition.y = 0.0f;
        nodes->effectorPosition.z = 0.0f;
#else
        memset(&(nodes->effectorPosition), 0, sizeof(nodes->effectorPosition));
#endif
    } else if (g_pMotion->motionFlags & 8U) {
        g_RootMotionVector.x = g_RootMotionVector.x - nodes->effectorPosition.x;
        g_RootMotionVector.z = g_RootMotionVector.z - nodes->effectorPosition.z;
        nodes->effectorPosition.x = 0.0f;
        nodes->effectorPosition.z = 0.0f;
    }
    Matrix4x4_Push(nullptr);
#if defined(SHENMUE_S1_SHC)
    UnitCurrentMatrix();
#else
    njUnitMatrix(nullptr);
#endif
    if (position)
        TranslateCurrent(position->x, position->y, position->z);
    if (g_motnEntityEuler)
        MATRIX_CALL(SetViewMatrixFromEuler)(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
    MATRIX_TRANSFORM_POINT(nodes->effectorPosition, nodes->effectorPosition);
    Matrix4x4_Push(nullptr);
    LoadMatrix(&g_pMotion->rootTransformCache);
#if defined(SHENMUE_S1_SHC)
    visible = MT5_TestMotionClipSphere(&nodes->effectorPosition, g_motnClipAngle);
#else
    visible = MT5_TestMotionClipSphere(&nodes->effectorPosition, 1.8f);
#endif
    MATRIX_CALL(Pop)(1);
    if (visible || stage < 2)
        MOTN_EvaluateFCVNodes(frame, nodes + 1, rootOffset);
    MATRIX_CALL(Pop)(1);
    return visible;
}

#if defined(SHENMUE_S1_SHC)
#include "s1/motion_root_extract_dc.inc"
#endif

void MOTN_EvaluateFCVNodes(float frame, MotionNodeRuntime *nodes, Vector3 *rootOffset) {
    const bool applyLocal = rootOffset != nullptr;
    const bool applyWorld = rootOffset != nullptr;
    for (; nodes->nodeId != -1; ++nodes) {
        int32_t target;
        MotionInformationWork *motion;
        MOTN_ReadNodeRotation(frame, nodes);
        if (nodes->templateParentOrMode == 4) {
            MOTN_ReadNodePosition(frame, nodes);
            target = 10;
            motion = g_pMotion;
            switch (nodes->nodeId) {
            case 3:
                target = 1;
                break;
            case 6:
                target = 2;
                if (rootOffset)
                    MATRIX_TRANSFORM_POINT(nodes->effectorPosition, *rootOffset);
                break;
            case 11:
                target = 3;
                if (rootOffset)
                    MATRIX_TRANSFORM_POINT(nodes->effectorPosition, motion->basePoseAnklePosition[0]);
                break;
            case 17:
                target = 4;
                if (rootOffset)
                    Matrix4x4_TransformPoint(&nodes->effectorPosition,
                                             (Vector3 *)((SHEN_BYTE *)motion + offsetof(MotionInformationWork, basePoseAnklePosition[1])));
                break;
            case 21:
                target = 5;
                break;
            case 26:
                target = 6;
                break;
            case 33:
                target = 7;
                break;
            }
#if defined(SHENMUE_S1_SHC)
            if (target != 10 && g_pMotion->localTargets[target] && applyLocal) {
                nodes->effectorPosition.x = g_pMotion->localTargets[target]->x;
                nodes->effectorPosition.y = g_pMotion->localTargets[target]->y;
                nodes->effectorPosition.z = g_pMotion->localTargets[target]->z;
            }
            if (target != 10 && g_pMotion->worldTargets[target] && applyWorld && target != 4 && target != 3) {
                nodes->effectorPosition.x = g_pMotion->worldTargets[target]->x;
                nodes->effectorPosition.y = g_pMotion->worldTargets[target]->y;
                nodes->effectorPosition.z = g_pMotion->worldTargets[target]->z;
            } else {
                MATRIX_TRANSFORM_POINT(nodes->effectorPosition, nodes->effectorPosition);
            }
#else
            if (target != 10) {
                if (motion->localTargets[target] && applyLocal)
                    nodes->effectorPosition = *motion->localTargets[target];
                if (motion->worldTargets[target] && applyWorld && target != 4 && target != 3) {
                    nodes->effectorPosition = *motion->worldTargets[target];
                    continue;
                }
            }
            MATRIX_TRANSFORM_POINT(nodes->effectorPosition, nodes->effectorPosition);
#endif
        }
    }
}

#if defined(SHENMUE_S1_SHC)
#define MOTN_HEAD_FLAG_CASE(index, flag) \
    case index: \
        if (!action) { \
            motion->rootAngleFlags &= ~(flag); \
            return 0; \
        } \
        if (action == 1) \
            motion->rootAngleFlags |= (flag); \
        else \
            return motion->rootAngleFlags & (flag); \
        return 0
#else
#define MOTN_HEAD_FLAG_CASE(index, flag) \
    case index: \
        if (!action) \
            motion->rootAngleFlags &= ~(flag); \
        else if (action == 1) \
            motion->rootAngleFlags |= (flag); \
        else \
            return motion->rootAngleFlags & (flag); \
        break
#endif

uint32_t MOTN_ProcessHeadStopFlag(MotionInformationWork *motion, int32_t type, int32_t action) {
    switch (type) {
    MOTN_HEAD_FLAG_CASE(0, 0x2000U);
    MOTN_HEAD_FLAG_CASE(1, 1U);
    MOTN_HEAD_FLAG_CASE(2, 2U);
    }
    return 0;
}

uint32_t MOTN_ProcessHeadAccelerationFlag(MotionInformationWork *motion, int32_t type, int32_t action) {
    switch (type) {
    MOTN_HEAD_FLAG_CASE(0, 0x8000U);
    MOTN_HEAD_FLAG_CASE(1, 0x200U);
    MOTN_HEAD_FLAG_CASE(2, 0x400U);
    }
    return 0;
}

uint32_t MOTN_ProcessHeadDecelerationFlag(MotionInformationWork *motion, int32_t type, int32_t action) {
    switch (type) {
    MOTN_HEAD_FLAG_CASE(0, 0x100000U);
    MOTN_HEAD_FLAG_CASE(1, 0x40000U);
    MOTN_HEAD_FLAG_CASE(2, 0x80000U);
    }
    return 0;
}

#undef MOTN_HEAD_FLAG_CASE

static const int16_t kMotionHeadYawLimits[4] = {9102, 10012, 10922, 11832};
static const float kMotionHeadRigScales[46] = {
    1.4f, 1.0f, 1.19999994f, 1.0f, 1.19999994f, 1.0f, 1.19999994f, 1.0f, 1.04f, 1.0f, 1.19999994f, 1.0f, 1.19999994f, 1.0f,
    0.79999996f, 1.19999994f, 1.04f, 1.0f, 1.04f, 1.0f, 0.9f, 1.0f, 1.19999994f, 1.0f, 1.19999994f, 1.0f, 1.19999994f, 1.0f,
    1.19999994f, 1.0f, 1.19999994f, 1.0f, 1.19999994f, 1.0f, 1.19999994f, 1.0f, 1.19999994f, 1.0f, 1.19999994f, 1.0f, 1.19999994f, 1.5f,
    1.19999994f, 1.0f, 1.19999994f, 1.0f};

static float g_motionHeadYawLimitScale = 1.0f;

void MOTN_ClampUpperBodyYaw(int16_t *yaw) {
    if (*yaw < 0) {
        if (SHEN_FABS(((float)(*yaw))) > 8192.0f)
            *yaw = -8192;
    } else if (*yaw > 8192) {
        *yaw = 8192;
    }
}

void MOTN_ClampHeadAngles(int16_t *yaw, int16_t *pitch) {
    int32_t limitIndex;
    int32_t scaleIndex;
    if (((int16_t)g_pMotion->headLookAngleCommand & 0x8000) && ((int16_t)g_pMotion->headLookAngleCommand & 0x7fff) >= 101) {
        int32_t maximumPitch;
        if (g_pMotion->activeBasePoseAnimIndex >= 0 && g_pMotion->activeBasePoseAnimIndex <= 7)
            limitIndex = 3 - (g_pMotion->activeBasePoseAnimIndex >> 1);
        else
            limitIndex = 0;
        scaleIndex = g_pMotion->basePoseTemplateIndex * 2;
        if (scaleIndex > 42)
            scaleIndex = 42;
        if (*yaw < 0) {
            if (SHEN_FABS(((float)(*yaw))) > ((float)(kMotionHeadYawLimits[limitIndex])) * kMotionHeadRigScales[scaleIndex] * g_motionHeadYawLimitScale) {
                *yaw = ((int16_t)(((int32_t)(((float)(-kMotionHeadYawLimits[limitIndex])) * kMotionHeadRigScales[scaleIndex] * g_motionHeadYawLimitScale))));
                g_pMotion->rootAngleFlags |= 4U;
            }
        } else if (((float)(*yaw)) > ((float)(kMotionHeadYawLimits[limitIndex])) * kMotionHeadRigScales[scaleIndex] * g_motionHeadYawLimitScale) {
            *yaw = ((int16_t)(((int32_t)(((float)(kMotionHeadYawLimits[limitIndex])) * kMotionHeadRigScales[scaleIndex] * g_motionHeadYawLimitScale))));
            g_pMotion->rootAngleFlags |= 4U;
        }
        if (*pitch < 0) {
            if (SHEN_FABS(((float)(*pitch))) > kMotionHeadRigScales[scaleIndex + 1] * SHEN_FABS(CosFixed(((uint16_t)(*yaw)))) * 10922.0f) {
                *pitch = ((int16_t)(((int32_t)(-(kMotionHeadRigScales[scaleIndex + 1] * SHEN_FABS(CosFixed(((uint16_t)(*yaw)))) * 10922.0f)))));
                g_pMotion->rootAngleFlags |= 8U;
            }
        } else {
            if (g_pMotion->rootAngleFlags & 0x80U)
                maximumPitch = 2816;
            else
                maximumPitch = 5632;
            if (((float)(*pitch)) > ((float)((int16_t)(maximumPitch))) * SHEN_FABS(CosFixed(((uint16_t)(*yaw))))) {
                *pitch = ((int16_t)(((int32_t)(((float)((int16_t)(maximumPitch))) * SHEN_FABS(CosFixed(((uint16_t)(*yaw))))))));
                g_pMotion->rootAngleFlags |= 8U;
            }
        }
    } else {
        int32_t maximumYaw;
        int32_t minimumYaw;
        int32_t maximumPitch;
        if (!(g_pMotion->rootAngleFlags & 0x400000U)) {
            maximumYaw = -((int16_t)(g_pMotion->activeBasePoseAnimIndex)) * 1024 + 14336;
            minimumYaw = ((int16_t)(g_pMotion->activeBasePoseAnimIndex)) * 1024 - 14336;
            maximumPitch = -((int16_t)(g_pMotion->nextBasePoseAnimIndex)) * 512 + 4096;
        } else {
            maximumYaw = 16384;
            minimumYaw = -16384;
            maximumPitch = 4608;
        }
        if (*yaw > (int16_t)maximumYaw) {
            *yaw = (int16_t)maximumYaw;
            g_pMotion->rootAngleFlags |= 4U;
        }
        if (*yaw < (int16_t)minimumYaw) {
            *yaw = (int16_t)minimumYaw;
            g_pMotion->rootAngleFlags |= 4U;
        }
        if (*pitch > (int16_t)maximumPitch) {
            *pitch = (int16_t)maximumPitch;
            g_pMotion->rootAngleFlags |= 8U;
        }
        if (g_pMotion->rootAngleFlags & 0x10U) {
            if (g_pMotion->cachedClampedLookAngle != (int16_t)maximumYaw && g_pMotion->cachedClampedLookAngle != (int16_t)minimumYaw)
                g_pMotion->cachedClampedLookAngle = *yaw;
            *yaw = g_pMotion->cachedClampedLookAngle;
        } else {
            g_pMotion->cachedClampedLookAngle = *yaw;
        }
    }
}

void MOTN_BindHeadAngleRefs(MotionHeadAngleRefs *refs, int32_t type) {
    switch (type) {
    case 0:
#if defined(SHENMUE_S1_SHC)
        refs->acceleration = &g_pMotion->turnCurveState.acceleration;
        refs->decelerationOrigin = &g_pMotion->turnCurveState.decelerationOrigin;
        refs->velocity = &g_pMotion->turnCurveState.velocity;
#else
        refs->acceleration = &g_pMotion->turnCurveState[1];
        refs->decelerationOrigin = &g_pMotion->turnCurveState[2];
        refs->velocity = &g_pMotion->turnCurveState[0];
#endif
        refs->previousTarget = &g_pMotion->currentTurnAngle;
        refs->current = ((int16_t *)(&g_pMotion->lookAtFlags));
        break;
    case 1:
#if defined(SHENMUE_S1_SHC)
        refs->acceleration = &g_pMotion->u.headLookBlendState.acceleration;
        refs->decelerationOrigin = &g_pMotion->u.headLookBlendState.decelerationOrigin;
#else
        refs->acceleration = &g_pMotion->u.headLookBlendState[0];
        refs->decelerationOrigin = &g_pMotion->u.headLookBlendState[1];
#endif
        refs->velocity = &g_pMotion->headLookPreviousTimer;
        refs->previousTarget = &g_pMotion->headLookAngleBase;
        refs->current = &g_pMotion->headLookCurrentYaw;
        break;
    case 2:
#if defined(SHENMUE_S1_SHC)
        refs->acceleration = &g_pMotion->u1.headLookHoldState.acceleration;
        refs->decelerationOrigin = &g_pMotion->u1.headLookHoldState.decelerationOrigin;
#else
        refs->acceleration = &g_pMotion->u1.headLookHoldState[0];
        refs->decelerationOrigin = &g_pMotion->u1.headLookHoldState[1];
#endif
        refs->velocity = &g_pMotion->lookAtModeBackup;
        refs->previousTarget = &g_pMotion->lookAtMode;
        refs->current = &g_pMotion->lookAtState;
        break;
    }
}

#if defined(SHENMUE_S1_SHC)
#include "s1/motion_head_update_dc.inc"
#endif

void MOTN_UpdateLegacyHeadAngles(const int16_t *targetYaw, const int16_t *targetPitch, int16_t *yaw, int16_t *pitch) {
    if (SHEN_FABS(((float)(*targetPitch - g_pMotion->lookAtState))) <= ((float)(((int16_t)(g_pMotion->headLookAngleCommand)) >> 1))) {
        *pitch = *targetPitch;
        g_pMotion->rootAngleFlags |= 2U;
    } else if (*targetPitch - g_pMotion->lookAtState < 0)
        *pitch = ((int16_t)(g_pMotion->lookAtState - (((int16_t)(g_pMotion->headLookAngleCommand)) >> 1)));
    else
#if defined(SHENMUE_S1_SHC)
        *pitch = ((int16_t)(g_pMotion->lookAtState + (((int16_t)(g_pMotion->headLookAngleCommand)) >> 1)));
#else
        *pitch = ((int16_t)((((int16_t)(g_pMotion->headLookAngleCommand)) >> 1) + g_pMotion->lookAtState));
#endif
    if (SHEN_FABS(((float)(*targetYaw - g_pMotion->headLookCurrentYaw))) <= ((float)(((int16_t)(g_pMotion->headLookAngleCommand))))) {
        *yaw = *targetYaw;
        g_pMotion->headLookCurrentYaw = *targetYaw;
        g_pMotion->rootAngleFlags |= 1U;
    } else if (*targetYaw - g_pMotion->headLookCurrentYaw < 0)
        *yaw = ((int16_t)(g_pMotion->headLookCurrentYaw - ((int16_t)(g_pMotion->headLookAngleCommand))));
    else
        *yaw = ((int16_t)(g_pMotion->headLookCurrentYaw + ((int16_t)(g_pMotion->headLookAngleCommand))));
    g_pMotion->headLookTimer = 0;
}

void MOTN_UpdateUpperBodyLookYaw() {
    int16_t turn;
    int16_t updated;
    Vector3 targetPoint;
    MotionHeadAngleRefs refs;
    Vector3 *target;
    float *targetX;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    if (!g_framePresentationPermission)
        return;
#endif
    target = &targetPoint;
    g_pMotion->rootAngleFlags &= ~0x4000U;
    targetX = &target->x;
    if (g_pMotion->rootAngleFlags & 0x40U) {
        *targetX = g_pMotion->rootOffsetPosition.x;
        target->y = g_pMotion->rootOffsetPosition.y;
        target->z = g_pMotion->rootOffsetPosition.z;
    } else if (g_pMotion->worldTargets[2]) {
        *targetX = g_pMotion->worldTargets[2]->x;
        target->y = g_pMotion->worldTargets[2]->y;
        target->z = g_pMotion->worldTargets[2]->z;
    } else {
        g_pMotion->spineTurnCompensationAngle = 0;
        g_pMotion->targetTurnAngle = 0;
        g_pMotion->lookAtFlags = 0;
        g_pMotion->motionFlags &= ~0x400000U;
        g_pMotion->rootAngleFlags |= 0x2000U;
        return;
    }
    GetMatrix(&g_motnHeadFrame);
    WorldToMatrixLocalPoint(&g_motnHeadFrame, target);
    turn = ((int16_t)(ArcTan2Fixed(-target->z, -target->y)));
#if defined(SHENMUE_S1_SHC)
    if (SHEN_FABS((float)turn) < 8192.0f || (g_pMotion->rootAngleFlags & 0x40U))
        turn = 0;
#else
    if (SHEN_FABS(((float)(turn))) < 8192.0f)
        turn = 0;
    else if (g_pMotion->rootAngleFlags & 0x40U)
        turn = 0;
#endif
    else if (turn < 0)
        turn += 8192;
    else
        turn -= 8192;
    MOTN_ClampUpperBodyYaw(&turn);
    if (((int16_t)g_pMotion->headLookAngleCommand & 0x7fff) != 101) {
        g_pMotion->targetTurnAngle = turn;
        MOTN_BindHeadAngleRefs(&refs, 0);
        MOTN_UpdateHeadAngle(&refs, &turn, &updated, 0);
    } else {
        g_pMotion->targetTurnAngle = turn;
        updated = turn;
        g_pMotion->rootAngleFlags |= 0x2000U;
    }
    g_pMotion->lookAtFlags = ((uint16_t)(updated));
}

void MOTN_TransformHeadTarget(const Matrix4x4 *frame, const Vector3 *input, Vector3 *output) {
    Vector3 target;
    Vector3 root;
    MotionHeadAngleRefs refs;
    int16_t targetPitch;
    int16_t yaw;
    int16_t pitch;
    int16_t targetYaw;
    int16_t rootYaw;
    int32_t extended = 0;
    Vector3 *local;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    if (!g_framePresentationPermission)
        return;
#endif
    g_pMotion->rootAngleFlags &= ~0x4U;
    g_pMotion->rootAngleFlags &= ~0x8U;
    g_pMotion->rootAngleFlags &= ~0x10U;
    root.x = g_pMotion->rootOffsetPosition.x;
    root.y = g_pMotion->rootOffsetPosition.y;
    root.z = g_pMotion->rootOffsetPosition.z;
    local = &target;
    if (g_pMotion->rootAngleFlags & 0x40U) {
        local->x = g_pMotion->rootOffsetPosition.x;
        local->y = g_pMotion->rootOffsetPosition.y;
        local->z = g_pMotion->rootOffsetPosition.z;
    } else {
        local->x = input->x;
        local->y = input->y;
        local->z = input->z;
    }
    WorldToMatrixLocalPoint(frame, local);
    WorldToMatrixLocalPoint(frame, &root);
    if ((((int16_t)(g_pMotion->headLookAngleCommand)) & 0x8000) && (((int16_t)(g_pMotion->headLookAngleCommand)) & 0x7fff) >= 101)
        extended = 1;
    targetYaw = ((int16_t)(ArcTan2Fixed(-local->z, -local->y)));
    if (extended == 1) {
        if (g_pMotion->motionFlags & 0x400000U)
            targetYaw -= g_pMotion->targetTurnAngle - ((int16_t)(g_pMotion->lookAtFlags));
        g_pMotion->headLookTimer = ((int16_t)(g_pMotion->targetTurnAngle * 2));
    } else if (SHEN_FABS(((float)(targetYaw))) > 28672.0f) {
        g_pMotion->rootAngleFlags |= 0x10U;
    }
    targetPitch = ((int16_t)(-ArcTan2Fixed(local->x, SHEN_SQRT(SHEN_FMA(local->z, local->z, local->y * local->y)))));
    if (g_pMotion->motionFlags & 0x4000U)
        MOTN_ClampHeadAngles(&targetYaw, &targetPitch);
    if ((g_pMotion->headLookAngleCommand & 0x7fffU) != 101U) {
        if (extended == 1) {
            MOTN_BindHeadAngleRefs(&refs, 1);
            MOTN_UpdateHeadAngle(&refs, &targetYaw, &yaw, 1);
            MOTN_BindHeadAngleRefs(&refs, 2);
            MOTN_UpdateHeadAngle(&refs, &targetPitch, &pitch, 2);
        } else {
            MOTN_UpdateLegacyHeadAngles(&targetYaw, &targetPitch, &yaw, &pitch);
        }
    } else {
        yaw = targetYaw;
        pitch = targetPitch;
        g_pMotion->rootAngleFlags |= 0x2000U;
        g_pMotion->rootAngleFlags |= 0x2U;
    }
    rootYaw = ((int16_t)(ArcTan2Fixed(-root.z, -root.y)));
    g_pMotion->headLookCurrentYaw = yaw;
    g_pMotion->lookAtState = pitch;
    if (g_pMotion->motionFlags & 0x4000U) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(frame);
        Matrix4x4_RotateAroundX_Wrapper(yaw + 32768);
        Matrix4x4_RotateAroundZ_Wrapper(pitch);
        Matrix4x4_preTranslate(0.0f, 0.5f, 0.0f);
        GetTranslation(output);
        MATRIX_CALL(Pop)(1);
        if (extended != 1 && (g_pMotion->motionFlags & 0x400000U))
            g_pMotion->lookAtFlags = ((uint16_t)((g_pMotion->headLookCurrentYaw - rootYaw) >> 1));
    }
    if ((g_pMotion->rootAngleFlags & 0x40U) && (g_pMotion->rootAngleFlags & 0x2000U) && (g_pMotion->rootAngleFlags & 0x2U)
        && (g_pMotion->rootAngleFlags & 0x1U)) {
        g_pMotion->rootAngleFlags &= ~0x40U;
        g_pMotion->motionFlags &= ~0x800000U;
        g_pMotion->motionFlags &= ~0x400000U;
        g_pMotion->rootAngleFlags &= ~0x20000U;
        g_pMotion->rootAngleFlags &= ~0x200000U;
        g_pMotion->headLookAngleCommand = 0x800U;
    }
}

void MOTN_ApplyUpperBodyTurn() {
    int16_t savedCommand;
    int32_t addedRootTarget;
    if ((g_pMotion->rootAngleFlags & 0x40U) && !g_pMotion->lookAtFlags) {
        g_pMotion->rootAngleFlags |= 0x2000U;
        g_pMotion->motionFlags &= ~0x400000U;
    }
    if ((g_pMotion->rootAngleFlags & 0x80U) || (!(g_pMotion->motionFlags & 0x400000U) && !g_pMotion->lookAtFlags)) {
        g_pMotion->spineTurnCompensationAngle = 0;
        g_pMotion->targetTurnAngle = 0;
        g_pMotion->lookAtFlags = 0;
        g_pMotion->rootAngleFlags |= 0x2000U;
        return;
    }
    if (!(g_pMotion->motionFlags & 0x400000U) && g_pMotion->lookAtFlags) {
        savedCommand = ((int16_t)(g_pMotion->headLookAngleCommand));
        g_pMotion->headLookAngleCommand = 0x8068U;
        if (!(g_pMotion->rootAngleFlags & 0x40U)) {
            g_pMotion->rootAngleFlags |= 0x40U;
            addedRootTarget = 1;
        } else {
            addedRootTarget = 0;
        }
        MOTN_UpdateUpperBodyLookYaw();
        g_pMotion->headLookAngleCommand = ((uint16_t)(savedCommand));
        if (addedRootTarget)
            g_pMotion->rootAngleFlags &= ~0x40U;
    } else if ((((int16_t)(g_pMotion->headLookAngleCommand)) & 0x8000) && (((int16_t)(g_pMotion->headLookAngleCommand)) & 0x7fff) >= 101)
        MOTN_UpdateUpperBodyLookYaw();
    if (g_pMotion->motionFlags & 0x4000U)
        Matrix4x4_RotateAroundX_Wrapper(((int16_t)(g_pMotion->lookAtFlags)));
    g_pMotion->spineTurnCompensationAngle = ((int16_t)(g_pMotion->lookAtFlags));
}

#endif
