#include "shenmue_dc.h"
#include "s1/motion_raw_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_evaluation_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_secondary_pose_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_fcv_dc.h"
#include "s1/motion_rig_pose_dc.h"

#include <mathf.h>

uint32_t g_motnRawIKFlag;
uint32_t g_motnRawParentUnrotated;

#define MOTN_MATRIX(name) Matrix4x4_##name

#define MOTN_SAMPLE_RAW_EULER(euler, current, next, channel, fraction) \
    do { \
        (euler)[2] = (int32_t)SHEN_FMA((fraction), (float)(int16_t)((next)[(channel) + 2] - (current)[(channel) + 2]), (float)(current)[(channel) + 2]); \
        (euler)[1] = (int32_t)SHEN_FMA((fraction), (float)(int16_t)((next)[(channel) + 1] - (current)[(channel) + 1]), (float)(current)[(channel) + 1]); \
        (euler)[0] = (int32_t)SHEN_FMA((fraction), (float)(int16_t)((next)[(channel)] - (current)[(channel)]), (float)(current)[(channel)]); \
    } while (0)

void MOTN_EvaluateRawNode(MotionNodeRuntime *node, MotionRawFrameContext *context, const int16_t *current, const int16_t *next) {
    int32_t channel;
    int32_t child;
    int32_t euler[3];
    Vector3 position;
    const int32_t secondary = (uint16_t)g_pMotion->secondaryNodeId;
    if (((int8_t)(node->nodeId)) == secondary && secondary) {
        if (1.1920929e-07f > ((MotionNodeRuntime *)(g_pMotion->sourceNodes))->interpolationAmount && !MOTN_GetAnimationFlag(g_pMotion->secondaryAnimId)) {
            MOTN_ApplyBoneHierarchyTransform(node, node);
            return;
        }
        if (((MotionNodeRuntime *)(g_pMotion->sourceNodes))->interpolationAmount != 0.0f) {
            MOTN_EvaluateRawBlendNode(((MotionNodeRuntime *)(g_pMotion->sourceNodes)), node, context, current, next);
            return;
        }
        g_motnMirror = (g_pMotion->motionFlags & 0x100000U) ? 1 : 0;
        current = context->currentWords[1];
        next = context->nextWords[1];
    }
    node->effectorPosition.x = node->bindPosition->x;
    node->effectorPosition.y = node->bindPosition->y;
    node->effectorPosition.z = node->bindPosition->z;
    node->bindEuler.x = ((int16_t)(node->bindEulerSource->x));
    node->bindEuler.y = ((int16_t)(node->bindEulerSource->y));
    node->bindEuler.z = ((int16_t)(node->bindEulerSource->z));
    if ((int8_t)node->u.u.bindFlags & 1)
        Matrix4x4_Push(nullptr);
    Matrix4x4_preTranslate( node->bindPosition->x, node->bindPosition->y, node->bindPosition->z);
    if (node->flags) {
        GetTranslation( &position);
        UnitCurrentMatrix();
        Matrix4x4_preTranslate( position.x, position.y, position.z);
        if (g_motnEntityEuler)
            MOTN_MATRIX(SetViewMatrixFromEuler)(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
    }
    channel = g_motnMirror ? ((int8_t)(node->u.u.pairedKeyframeSlot)) : ((int8_t)(node->keyframeSlot));
    if (channel) {
        switch (((int8_t)(node->nodeId))) {
        case 10:
        case 16:
        case 25:
        case 32:
        case 41:
#if defined(SHENMUE_S1_SHC)
            euler[0] = 0;
            euler[1] = 0;
            euler[2] = current[channel] + (int16_t)(int32_t)((next[channel] - current[channel]) * context->fraction);
#else
            euler[0] = euler[1] = 0;
            euler[2] = ((int16_t)(((int32_t)(((float)(next[channel] - current[channel])) * context->fraction)))) + current[channel];
#endif
            break;
        case 36:
            g_motnRawIKFlag = 1;
#if defined(SHENMUE_S1_SHC)
            MOTN_SAMPLE_RAW_EULER(euler, current, next, channel, context->fraction);
            break;
#endif
        default:
            MOTN_SAMPLE_RAW_EULER(euler, current, next, channel, context->fraction);
            break;
        }
        if (g_motnMirror && node->nodeKind != 4) {
            if (node->nodeId == 4) {
                euler[0] = ((int32_t)(-32768.0f - ((float)(euler[0])) * 1.0f));
                euler[1] = ((int32_t)(-0.0f - ((float)(euler[1])) * 1.0f));
                euler[2] = ((int32_t)(((float)(euler[2])) * 1.0f + -0.0f));
            } else {
                euler[0] = ((int32_t)(((float)(euler[0])) * kMotionMirrorDirections[node->nodeKind][0] - kMotionMirrorDirections[node->nodeKind][3] * 65536.0f));
                euler[1] = ((int32_t)(((float)(euler[1])) * kMotionMirrorDirections[node->nodeKind][1] - kMotionMirrorDirections[node->nodeKind][4] * 65536.0f));
                euler[2] = ((int32_t)(((float)(euler[2])) * kMotionMirrorDirections[node->nodeKind][2] - kMotionMirrorDirections[node->nodeKind][5] * 65536.0f));
            }
        }
        node->bindEuler.x = ((int16_t)(euler[0]));
        node->bindEuler.y = ((int16_t)(euler[1]));
        node->bindEuler.z = ((int16_t)(euler[2]));
        if (node->nodeId == 4) {
            if (g_motnRawIKFlag) {
                MOTN_MATRIX(SetViewMatrixFromEuler)(euler[0], euler[1], euler[2]);
            } else {
                GetMatrix(&g_motnHeadFrame);
                Matrix4x4_Push(nullptr);
                Matrix4x4_RotateAroundX_Wrapper(-((int16_t)(g_pMotion->lookAtFlags)));
                MOTN_MATRIX(SetViewMatrixFromEuler)(euler[0], euler[1], euler[2]);
                Matrix4x4_preTranslate( 0.5f, 0.0f, 0.0f);
                GetTranslation( &g_pMotion->rootOffsetPosition);
                MOTN_MATRIX(Pop)(1);
                if (g_pMotion->blendScratch[3] != 0.0f) {
                    Matrix4x4_Push(nullptr);
                    UnitCurrentMatrix();
                    MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
                    GetMatrix(&g_motnRawLookEnd);
                    UnitCurrentMatrix();
                    MOTN_MATRIX(SetViewMatrixFromEuler)(euler[0], euler[1], euler[2]);
                    GetMatrix(&g_motnBlendEndFrame);
                    MOTN_MATRIX(Pop)(1);
                    MOTN_MATRIX(Multiply)(MOTN_InterpolateMatrices(g_pMotion->blendScratch[3], &g_motnRawLookBlend, &g_motnBlendEndFrame, &g_motnRawLookEnd) ?
                            &g_motnRawLookBlend :
                            &g_motnRawLookEnd);
                } else {
                    MOTN_MATRIX(SetViewMatrixFromEuler)(euler[0], euler[1], euler[2]);
                }
#if defined(SHENMUE_S1_SHC)
                MOTN_ApplyRawHeadLook(&g_pMotion->rootOffsetPosition, node);
#else
                MOTN_ApplyRawHeadLook();
#endif
            }
        } else if (node->nodeId == 1) {
            MOTN_MATRIX(SetViewMatrixFromEuler)(euler[0], euler[1], euler[2]);
            if (!g_motnRawIKFlag)
                MOTN_ApplyUpperBodyTurn();
        } else {
            MOTN_MATRIX(SetViewMatrixFromEuler)(euler[0], euler[1], euler[2]);
        }
    } else if (node->nodeId == 37 || node->nodeId == 22 || node->nodeId == 29) {
        MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
    } else if (node->nodeId == 20) {
        MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
        if (!g_motnRawIKFlag)
            MOTN_ApplyHalfUpperBodyTurn();
    }
    Matrix4x4_StoreCurrentPairs(node->transform);
    node->u.u.bindFlags |= 2U;
    if (node->nodeId == 2 && context->visible == 1 && (context->flags & 2U)) {
        if ((int8_t)node->u.u.bindFlags & 1)
            MOTN_MATRIX(Pop)(1);
        return;
    }
    for (child = 0; child < ((int8_t)(node->childCount)); ++child)
        MOTN_EvaluateRawNode(node->children[child], context, current, next);
    if ((int8_t)node->u.u.bindFlags & 1)
        MOTN_MATRIX(Pop)(1);
    g_motnMirror = (g_pMotion->motionFlags & 0x20000U) ? 1 : 0;
}

void MOTN_ReadRawRootPosition(MotionInformationWork *motion, MotionRawFrameContext *context) {
    float root[3];
    float reference[3];
    root[0] = SHEN_FMA(F16ToF32(context->nextRecord[0]) - F16ToF32(context->currentRecord[0]), context->fraction, F16ToF32(context->currentRecord[0]));
    root[1] = SHEN_FMA(F16ToF32(context->nextRecord[1]) - F16ToF32(context->currentRecord[1]), context->fraction, F16ToF32(context->currentRecord[1]));
    root[2] = SHEN_FMA(F16ToF32(context->nextRecord[2]) - F16ToF32(context->currentRecord[2]), context->fraction, F16ToF32(context->currentRecord[2]));

    if (motion->frameTimerRef < 0.0f) {
        reference[0] = 0.0f;
        reference[1] = 0.0f;
        reference[2] = 0.0f;
    } else {
        reference[0] = SHEN_FMA(F16ToF32(context->referenceNextRecord[0]) - F16ToF32(context->referenceRecord[0]), context->referenceFraction,
            F16ToF32(context->referenceRecord[0]));
        reference[1] = SHEN_FMA(F16ToF32(context->referenceNextRecord[1]) - F16ToF32(context->referenceRecord[1]), context->referenceFraction,
            F16ToF32(context->referenceRecord[1]));
        reference[2] = SHEN_FMA(F16ToF32(context->referenceNextRecord[2]) - F16ToF32(context->referenceRecord[2]), context->referenceFraction,
            F16ToF32(context->referenceRecord[2]));
    }
    context->rootPosition.x = root[0] - reference[0];
    context->rootPosition.y = root[1];
    context->rootPosition.z = root[2] - reference[2];
    if (g_motnMirror) {
        Vector3 *position = &context->rootPosition;
        position->x = -position->x;
    }
    if (motion->motionFlags & 8U) {
        context->rootPosition.x = 0.0f;
        context->rootPosition.z = 0.0f;
    }
}

#if defined(SHENMUE_S1_SHC)
#include "s1/motion_raw_root_transform_dc.inc"
#else
void MOTN_ApplyRawRootTransform(MotionInformationWork *motion, SHEN_CONST MotionRawFrameContext *context, MotionNodeRuntime *node) {
    const Vector3 *translate;
    UnitCurrentMatrix();
    translate = &(motion->rootPreTranslate);
    Matrix4x4_preTranslate(translate->x, translate->y, translate->z);
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(motion->entityEuler.y)));
    translate = &(context->rootPosition);
    Matrix4x4_preTranslate(translate->x, translate->y, translate->z);
    if (g_motnMirror) {
        const int16_t *const words = context->currentWords[0];
        const float *const mirror = kMotionMirrorDirections[node->nodeKind];
        Matrix4x4_SetViewMatrixFromEuler(((int32_t)(((float)(words[0])) * mirror[0] - mirror[3] * 65536.0f)),
            ((int32_t)(((float)(words[1])) * mirror[1] - mirror[4] * 65536.0f)), ((int32_t)(((float)(words[2])) * mirror[2] - mirror[5] * 65536.0f)));
    } else {
        const int16_t *const words = context->currentWords[0];
        Matrix4x4_SetViewMatrixFromEuler(((uint16_t)(words[0])), ((uint16_t)(words[1])), ((uint16_t)(words[2])));
    }
}
#endif

void MOTN_ResolveRawFrame(MotionInformationWork *motion, MotionRawFrameContext *context) {
    context->fraction = motion->frameTimer - ((float)(((int32_t)(motion->frameTimer))));
    context->referenceFraction = motion->frameTimerRef - ((float)(((int32_t)(motion->frameTimerRef))));
    if (motion->secondaryNodeId)
        context->secondaryNodeId = ((uint8_t)(motion->secondaryNodeId));
    else
        context->secondaryNodeId = 0xffU;
    context->flags = 0;
    MOTN_ResolveRawWords(context, motion->currentAnimId, ((int32_t)(motion->frameTimer)), 0);
    MOTN_ResolveRawWords(context, motion->secondaryAnimId, ((int32_t)(motion->secondaryFrameTimer)), 1);
    MOTN_ResolveRawRecords(context, motion->currentAnimId, ((int32_t)(motion->frameTimer)));
    MOTN_ResolveRawReferenceRecords(context, motion->currentAnimId, ((int32_t)(motion->frameTimerRef)));
    MOTN_ResolveRawPreviousWords(context, motion->requestedAnimId, ((int32_t)(motion->previousFrameTimer)));
    context->entityYaw = motion->entityEuler.y;
}

#if defined(__clang__)
__attribute__((noinline))
#endif
int32_t MOTN_TestRawRootVisibility(motion, context, stage)
MotionInformationWork *motion;
MotionRawFrameContext *context;
int8_t stage;
{
    Vector3 position;
    position.x = motion->rootPreTranslate.x + context->rootPosition.x;
    position.y = motion->rootPreTranslate.y + context->rootPosition.y;
    position.z = motion->rootPreTranslate.z + context->rootPosition.z;
    context->visible = ((uint8_t)(MT5_TestMotionClipSphere(&position, g_motnClipAngle)));
    if (!context->visible)
        context->flags |= 2U;
    else
        context->flags &= ~2U;
    if (!context->visible && stage >= 2)
        return -1;
    return 0;
}

int32_t MOTN_EvaluateRawPrimaryPose(motion, root, stage)
MotionInformationWork *motion;
MotionNodeRuntime *root;
int32_t stage;
{
    MotionRawFrameContext context;
    g_motnRawIKFlag = 0U;
    g_motnMirror = g_pMotion->motionFlags & 0x20000U ? 1U : 0U;

    MOTN_ResolveRawFrame(motion, &context);
    MOTN_ReadRawRootPosition(motion, &context);
    context.rootPosition.x *= root->timeScale;
    context.rootPosition.y *= root->timeScale;
    context.rootPosition.z *= root->timeScale;
    root->effectorPosition.x = context.rootPosition.x;
    root->effectorPosition.y = context.rootPosition.y;
    root->effectorPosition.z = context.rootPosition.z;
    root->bindEuler.x = context.currentWords[0][0];
    root->bindEuler.y = context.currentWords[0][1];
    root->bindEuler.z = context.currentWords[0][2];
    if (!MOTN_TestRawRootVisibility(motion, &context, stage)) {
        uint8_t child;
        Matrix4x4_Push(nullptr);
        MOTN_ApplyRawRootTransform(motion, &context, root);
        GetTranslation(&root->effectorPosition);
        Matrix4x4_StoreCurrentPairs(root->transform);
        root->u.u.bindFlags |= 2U;
#if defined(SHENMUE_S1_SHC)
        if (stage == 1 && (context.flags & 2U))
            child = 1;
        else
            child = 0;
#else
        child = 0;
        if (stage == 1 && (context.flags & 2U))
            child = 1;
#endif
        for (; child < ((int8_t)(root->childCount)); ++child)
            MOTN_EvaluateRawNode(root->children[child], &context, context.currentWords[0], context.nextWords[0]);
        Matrix4x4_Pop(1);
    }
    return ((int8_t)(context.visible));
}

void MOTN_EvaluateRawBlendNode(
    MotionNodeRuntime *source, MotionNodeRuntime *node, MotionRawFrameContext *context, const int16_t *current, const int16_t *next) {
    float amount;
    int32_t channel;
    int32_t child;
    int32_t euler[3];
    Vector3 position;
    Matrix4x4 blended;
    int32_t interpolated;
    const int32_t secondary = (uint16_t)g_pMotion->secondaryNodeId;
#if defined(SHENMUE_S1_SHC)
    if (source->nodeId == secondary && secondary) {
#else
    if (((int8_t)(source->nodeId)) == secondary && source->nodeId) {
#endif
        if (1.1920929e-07f > ((MotionNodeRuntime *)(g_pMotion->sourceNodes))->interpolationAmount && !MOTN_GetAnimationFlag(g_pMotion->secondaryAnimId)) {
            MOTN_ApplyBoneHierarchyTransform(node, ((MotionNodeRuntime *)(g_pMotion->sourceNodes)));
            return;
        }
        if (1.1920929e-07f > ((MotionNodeRuntime *)(g_pMotion->sourceNodes))->interpolationAmount) {
            MOTN_EvaluateRawNode(((MotionNodeRuntime *)(g_pMotion->sourceNodes)), context, current, next);
            return;
        }
        g_motnMirror = (g_pMotion->motionFlags & 0x20000U) ? 1 : 0;
        source = ((MotionNodeRuntime *)(g_pMotion->sourceNodes));
    }
    amount = source->interpolationAmount;
    node->effectorPosition.x = node->bindPosition->x;
    node->effectorPosition.y = node->bindPosition->y;
    node->effectorPosition.z = node->bindPosition->z;
    node->bindEuler.x = ((int16_t)(node->bindEulerSource->x));
    node->bindEuler.y = ((int16_t)(node->bindEulerSource->y));
    node->bindEuler.z = ((int16_t)(node->bindEulerSource->z));
    if ((int8_t)node->u.u.bindFlags & 1)
        Matrix4x4_Push(nullptr);
    Matrix4x4_preTranslate( node->bindPosition->x, node->bindPosition->y, node->bindPosition->z);
    if (g_motnRawParentUnrotated) {
        GetTranslation( &position);
        UnitCurrentMatrix();
        Matrix4x4_preTranslate( position.x, position.y, position.z);
    }
    channel = g_motnMirror ? ((int8_t)(node->u.u.pairedKeyframeSlot)) : ((int8_t)(node->keyframeSlot));
    if (channel) {
        const Vector3i *entityEuler;
#if defined(SHENMUE_S1_SHC)
        const int16_t *const nextEuler = next + channel;
        const int16_t *currentEuler;
#endif
        switch (((int8_t)(node->nodeId))) {
        case 10:
        case 16:
        case 25:
        case 32:
        case 41:
#if defined(SHENMUE_S1_SHC)
            euler[0] = 0;
            euler[1] = 0;
            euler[2] = current[channel] + (int16_t)(int32_t)((nextEuler[0] - current[channel]) * context->fraction);
#else
            euler[0] = euler[1] = 0;
            euler[2] = ((int16_t)(((int32_t)(((float)(next[channel] - current[channel])) * context->fraction)))) + current[channel];
#endif
            break;
        case 36:
            g_motnRawIKFlag = 1;
#if defined(SHENMUE_S1_SHC)
            currentEuler = current + channel;
            MOTN_SAMPLE_RAW_EULER(euler, currentEuler, nextEuler, 0, context->fraction);
            break;
        default:
            currentEuler = current + channel;
            MOTN_SAMPLE_RAW_EULER(euler, currentEuler, nextEuler, 0, context->fraction);
            break;
#else
        default:
            MOTN_SAMPLE_RAW_EULER(euler, current, next, channel, context->fraction);
            break;
#endif
        }
        if (g_motnMirror && node->nodeKind != 4) {
            if (node->nodeId == 4) {
                euler[0] = ((int32_t)(-32768.0f - ((float)(euler[0])) * 1.0f));
                euler[1] = ((int32_t)(-0.0f - ((float)(euler[1])) * 1.0f));
                euler[2] = ((int32_t)(((float)(euler[2])) * 1.0f + -0.0f));
            } else {
                euler[0] = ((int32_t)(((float)(euler[0])) * kMotionMirrorDirections[node->nodeKind][0] - kMotionMirrorDirections[node->nodeKind][3] * 65536.0f));
                euler[1] = ((int32_t)(((float)(euler[1])) * kMotionMirrorDirections[node->nodeKind][1] - kMotionMirrorDirections[node->nodeKind][4] * 65536.0f));
                euler[2] = ((int32_t)(((float)(euler[2])) * kMotionMirrorDirections[node->nodeKind][2] - kMotionMirrorDirections[node->nodeKind][5] * 65536.0f));
            }
        }
        node->bindEuler.x = ((int16_t)(euler[0]));
        node->bindEuler.y = ((int16_t)(euler[1]));
        node->bindEuler.z = ((int16_t)(euler[2]));
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        if (g_motnRawParentUnrotated && (entityEuler = g_motnEntityEuler) != nullptr)
            MOTN_MATRIX(SetViewMatrixFromEuler)(entityEuler->x, entityEuler->y, entityEuler->z);
        MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
        Matrix4x4_StoreCurrent(&g_motnBlendEndFrame);
        UnitCurrentMatrix();
        if (g_motnRawParentUnrotated && (entityEuler = g_motnNextEntityEuler) != nullptr)
            MOTN_MATRIX(SetViewMatrixFromEuler)(entityEuler->x, entityEuler->y, entityEuler->z);
        MOTN_MATRIX(SetViewMatrixFromEuler)(source->bindEuler.x, source->bindEuler.y, source->bindEuler.z);
        Matrix4x4_StoreCurrent(&g_motnBlendStartFrame);
        MOTN_MATRIX(Pop)(1);

        if (node->nodeId == 4) {
            GetMatrix(&g_motnHeadFrame);
            if (!g_motnRawIKFlag) {
                Matrix4x4_Push(nullptr);
                Matrix4x4_RotateAroundX_Wrapper(-((int16_t)(g_pMotion->lookAtFlags)));
                interpolated = MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame);
                MOTN_MATRIX(Multiply)(interpolated ? &blended : &g_motnBlendEndFrame);
                Matrix4x4_preTranslate( 0.5f, 0.0f, 0.0f);
                GetTranslation( &g_pMotion->rootOffsetPosition);
                MOTN_MATRIX(Pop)(1);
            }
            if (g_pMotion->blendScratch[3] != 0.0f) {
                if (MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame))
                    g_motnBlendEndFrame = blended;
                Matrix4x4_Push(nullptr);
                UnitCurrentMatrix();
                MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
                Matrix4x4_StoreCurrent(&g_motnBlendStartFrame);
                MOTN_MATRIX(Pop)(1);
                interpolated = MOTN_InterpolateMatrices(g_pMotion->blendScratch[3], &blended, &g_motnBlendEndFrame, &g_motnBlendStartFrame);
                MOTN_MATRIX(Multiply)(interpolated ? &blended : &g_motnBlendStartFrame);
            } else {
                interpolated = MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame);
                MOTN_MATRIX(Multiply)(interpolated ? &blended : &g_motnBlendEndFrame);
            }
            if (!g_motnRawIKFlag)
#if defined(SHENMUE_S1_SHC)
                MOTN_ApplyRawHeadLook(&g_pMotion->rootOffsetPosition, node);
        } else if (node->nodeId == 1) {
            interpolated = MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame);
            MOTN_MATRIX(Multiply)(interpolated ? &blended : &g_motnBlendEndFrame);
            if (!g_motnRawIKFlag)
                MOTN_ApplyUpperBodyTurn();
        } else {
            interpolated = MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame);
            MOTN_MATRIX(Multiply)(interpolated ? &blended : &g_motnBlendEndFrame);
        }
    } else {
        switch (node->nodeId) {
        case 37:
        case 22:
        case 29:
            MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
            break;
        case 20:
            MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
            if (!g_motnRawIKFlag)
                MOTN_ApplyHalfUpperBodyTurn();
            break;
        }
#else
                MOTN_ApplyRawHeadLook();
        } else {
            interpolated = MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame);
            MOTN_MATRIX(Multiply)(interpolated ? &blended : &g_motnBlendEndFrame);
            if (node->nodeId == 1 && !g_motnRawIKFlag)
                MOTN_ApplyUpperBodyTurn();
        }
    } else if (node->nodeId == 37 || node->nodeId == 22 || node->nodeId == 29) {
        MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
    } else if (node->nodeId == 20) {
        MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
        if (!g_motnRawIKFlag)
            MOTN_ApplyHalfUpperBodyTurn();
#endif
    }
    Matrix4x4_StoreCurrentPairs(node->transform);
    node->u.u.bindFlags |= 2U;
    if (node->nodeId == 2 && context->visible == 1 && (context->flags & 2U)) {
        if ((int8_t)node->u.u.bindFlags & 1)
            MOTN_MATRIX(Pop)(1);
        return;
    }
#if defined(SHENMUE_S1_SHC)
    g_motnRawParentUnrotated = 0;
    if (node->flags)
        g_motnRawParentUnrotated = 1;
#else
    g_motnRawParentUnrotated = node->flags != 0;
#endif
    for (child = 0; child < ((int8_t)(node->childCount)); ++child)
        MOTN_EvaluateRawBlendNode(source->children[child], node->children[child], context, current, next);
    if ((int8_t)node->u.u.bindFlags & 1)
        MOTN_MATRIX(Pop)(1);
}

void MOTN_ApplyRawBlendRoot(MotionInformationWork *motion, MotionNodeRuntime *source, MotionNodeRuntime *active, SHEN_CONST MotionRawFrameContext *context) {
    const Vector3 *position;
    const Vector3 *start;
    const Vector3i *euler;
    const Vector3s *bind;
    Matrix4x4 blended;
    Vector3 blendedPosition;
    const float amount = source->interpolationAmount;
    UnitCurrentMatrix();
    position = &motion->rootPreTranslate;
    Matrix4x4_preTranslate(position->x, position->y, position->z);
    euler = g_motnEntityEuler;
    if (euler)
        Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
    position = &context->rootPosition;
    Matrix4x4_preTranslate(position->x, position->y, position->z);
    GetTranslation(&active->effectorPosition);
    UnitCurrentMatrix();
    position = &active->effectorPosition;
    start = &source->effectorPosition;
    blendedPosition.y = SHEN_FMA(1.0f - amount, start->y, amount * position->y);
    Matrix4x4_preTranslate(position->x, blendedPosition.y, position->z);
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    euler = g_motnNextEntityEuler;
    if (euler)
        Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
    bind = &source->bindEuler;
    Matrix4x4_SetViewMatrixFromEuler(bind->x, bind->y, bind->z);
    Matrix4x4_StoreCurrent(&g_motnBlendStartFrame);
    UnitCurrentMatrix();
    if (g_motnEntityEuler)
        Matrix4x4_SetViewMatrixFromEuler(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
    bind = &active->bindEuler;
    Matrix4x4_SetViewMatrixFromEuler(bind->x, bind->y, bind->z);
    Matrix4x4_StoreCurrent(&g_motnBlendEndFrame);
    Matrix4x4_Pop(1);

    Matrix4x4_Multiply(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
    Matrix4x4_StoreCurrentPairs(active->transform);
}

int32_t MOTN_EvaluateRawBlendedPose(motion, source, active, stage)
MotionInformationWork *motion;
MotionNodeRuntime *source;
MotionNodeRuntime *active;
int32_t stage;
{
    MotionRawFrameContext context;
    g_motnRawParentUnrotated = 0;
    g_motnRawIKFlag = 0;
    g_motnMirror = g_pMotion->motionFlags & 0x20000U ? 1U : 0U;

    MOTN_ResolveRawFrame(motion, &context);
    MOTN_ReadRawRootPosition(motion, &context);
    context.rootPosition.x *= active->timeScale;
    context.rootPosition.y *= active->timeScale;
    context.rootPosition.z *= active->timeScale;
    active->effectorPosition.x = context.rootPosition.x;
    active->effectorPosition.y = context.rootPosition.y;
    active->effectorPosition.z = context.rootPosition.z;
    if (g_motnMirror) {
        active->bindEuler.x = ((int16_t)(((int32_t)(((float)(context.currentWords[0][0])) * kMotionMirrorDirections[active->nodeKind][0] -
            kMotionMirrorDirections[active->nodeKind][3] * 65536.0f))));
        active->bindEuler.y = ((int16_t)(((int32_t)(((float)(context.currentWords[0][1])) * kMotionMirrorDirections[active->nodeKind][1] -
            kMotionMirrorDirections[active->nodeKind][4] * 65536.0f))));
        active->bindEuler.z = ((int16_t)(((int32_t)(((float)(context.currentWords[0][2])) * kMotionMirrorDirections[active->nodeKind][2] -
            kMotionMirrorDirections[active->nodeKind][5] * 65536.0f))));
    } else {
        active->bindEuler.x = context.currentWords[0][0];
        active->bindEuler.y = context.currentWords[0][1];
        active->bindEuler.z = context.currentWords[0][2];
    }
    if (!MOTN_TestRawRootVisibility(motion, &context, stage)) {
        uint8_t child;
        Matrix4x4_Push(nullptr);
        MOTN_ApplyRawBlendRoot(motion, source, active, &context);
        active->u.u.bindFlags |= 2U;
        if (stage == 1 && (context.flags & 2U))
            child = 1;
        else
            child = 0;
        for (; child < ((int8_t)(source->childCount)); ++child)
            MOTN_EvaluateRawBlendNode(source->children[child], active->children[child], &context, context.currentWords[0], context.nextWords[0]);
        Matrix4x4_Pop(1);
    }
    return ((int8_t)(context.visible));
}

#endif
