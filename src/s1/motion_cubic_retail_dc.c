#include "shenmue_dc.h"
#include "s1/motion_cubic_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_PASSPORT) || defined(SHENMUE_TARGET_S1_DC_EU))
#include "s1/initialization_dc.h"
#endif
#include "s1/motion_contact_dc.h"
#include "s1/motion_evaluation_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_rig_pose_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/motion_rigs_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_sequence_dc.h"
#include <mathf.h>

#if defined(SHENMUE_S1_SHC)
#define CUBIC_BLEND_MATRICES(amount, out, a, b) MOTN_BlendRotateByAngle((out), (amount), (a), (b))
#else
#define CUBIC_BLEND_MATRICES MOTN_InterpolateMatrices
#endif

float g_motnSequenceRootLift;
float g_motnSequenceLeadHandLift;
float g_motnSequenceTrailHandLift;
float g_motnSequenceActiveFrame;
float g_motnSequencePreviousFrame;
MotnKeyframeChannel g_motnSequenceLiftCurve;
int32_t g_motnCubicAngleDifference;
float g_motnCubicAngleSine;

float MOTN_ReadCurveIntervalSlope(const MotnCurveInterval *interval, float time, int32_t mode) {
    const MotnKeyReference *const end = &interval->second;
    MotnCurveKey first;
    MotnCurveKey second;
    float slope = time;
    switch (mode) {
    case 0:
        MOTN_ConstructCurveKey(end, &first);
        slope = (F16ToF32(first.leftSlope) + F16ToF32(first.rightSlope)) / 2.0f;
        break;
    case 1:
        MOTN_ConstructCurveKey(end, &first);
        slope = F16ToF32(first.rightSlope);
        break;
    case 2:
        MOTN_ConstructCurveKey(((const MotnKeyReference *)(interval)), &first);
        MOTN_ConstructCurveKey(end, &second);
        slope = MOTN_InterpolateCurveSlope(&first, &second, time);
        break;
    case 3:
        MOTN_ConstructCurveKey(((const MotnKeyReference *)(interval)), &first);
        slope = F16ToF32(first.leftSlope);
        break;
    }
    return slope;
}

float MOTN_EvaluateKeyframeSlope(MotnKeyframeChannel *channel, register float time) {
    const uint16_t *data;
    uint16_t index;
    float distance;
    int8_t mode;
    MotnKeyReference keys[2];
    data = channel->block5Begin;
    if (!channel->keyframeCount)
        index = 0;
    else
        index = channel->keyframeCount - 1;
    keys[0].time = ((float)(*(int32_t *)&channel->block3Bytes ? channel->block3Bytes[index] : channel->block3Words[index])) * 0.033333335f;
    index = 0;
    if (time < keys[0].time) {
        channel->block5Cursor = nullptr;
        channel->keyframeCount = 0;
    }
    if (channel->block5Cursor) {
        index = channel->keyframeCount;
        data = channel->block5Cursor;
    }
    if (index == channel->present - 1)
        keys[1].time = ((float)(g_motnFrameCount - 1)) * 0.033333335f;
    else if (!index)
        keys[1].time = 0.0f;
    else
        keys[1].time = ((float)(*(int32_t *)&channel->block3Bytes ? channel->block3Bytes[index - 1] : channel->block3Words[index - 1])) * 0.033333335f;
    keys[1].data = data;
    keys[1].type = 3 & (channel->block4Data[index / 4] >> (6 - (index % 4) * 2));
    index++;
    data += (int8_t)keys[1].type;
    while (index < (uint16_t)(channel->present - 1)) {
        keys[0] = keys[1];
        keys[1].type = 3 & (channel->block4Data[index / 4] >> (6 - (index % 4) * 2));
        keys[1].data = data;
        keys[1].time = ((float)(*(int32_t *)&channel->block3Bytes ? channel->block3Bytes[index - 1] : channel->block3Words[index - 1])) * 0.033333335f;
        if (time < keys[1].time)
            break;
        channel->block5Cursor = data;
        channel->keyframeCount = index++;
        data += (int8_t)keys[1].type;
    }
    if (index == channel->present - 1) {
        keys[0] = keys[1];
        keys[1].time = ((float)(g_motnFrameCount - 1)) * 0.033333335f;
        keys[1].data = data;
        keys[1].type = 3 & (channel->block4Data[index / 4] >> (6 - (index % 4) * 2));
    }
    distance = keys[1].time - time < 0.0f ? -keys[1].time - time : keys[1].time - time;
    if (distance < 1.1920929e-07f) {
        mode = 0;
    } else if (time < keys[1].time) {
        mode = 2;
    } else {
        mode = 3;
        keys[0] = keys[1];
    }
    return MOTN_ReadCurveIntervalSlope((MotnCurveInterval *)keys, time, mode);
}

#pragma inline(MOTN_SetCubicOrigin)
static void MOTN_SetCubicOrigin(Matrix4x4 *frame, const Vector3 *point) {
    frame->rows[3].x = point->x;
    frame->rows[3].y = point->y;
    frame->rows[3].z = point->z;
}

void MOTN_UpdateCubicSequenceNodes(MotionNodeRuntime *source, MotionNodeRuntime *active) {
    Vector3 root;
    Matrix4x4 translation;
    Matrix4x4 startRotation;
    Matrix4x4 startBasis;
    Matrix4x4 endRotation;
    Matrix4x4 endBasis;
    Matrix4x4 sourceEntityFrame;
    Matrix4x4 activeEntityFrame;
    float rise;
    float startFactor;
    float endFactor;
    int32_t slot;
    int32_t anchor;
    int32_t axis;
    int32_t tangentOffset;
    int32_t anchorOffset;
    MotnKeyframeChannel *sourceKeys;
    MotnKeyframeChannel *activeKeys;
    const Vector3s *euler;
    const Vector3i *entityEuler;
    const float activeTime = g_motnSequenceActiveFrame * 0.033333333f;
    const float sourceTime = g_motnSequencePreviousFrame * 0.033333333f;
    UnitCurrentMatrix();
    if ((entityEuler = g_motnNextEntityEuler))
        Matrix4x4_SetViewMatrixFromEuler(entityEuler->x, entityEuler->y, entityEuler->z);
    GetMatrix(&sourceEntityFrame);
    euler = &source->bindEuler;
    Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
    GetMatrix(&g_motnPreviousRootFrame);
    UnitCurrentMatrix();
    if ((entityEuler = g_motnEntityEuler))
        Matrix4x4_SetViewMatrixFromEuler(entityEuler->x, entityEuler->y, entityEuler->z);
    GetMatrix(&activeEntityFrame);
    euler = &active->bindEuler;
    Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
    GetMatrix(&g_motnCurrentRootFrame);
    slot = ((int32_t)(((uintptr_t)(g_pMotion))));
    rise = active->effectorPosition.y - g_pMotion->rootPreTranslate.y;
    rise -= source->effectorPosition.y - g_pMotion->rootBlendScratch[1];
    if ((((const MotionRigData *)kMotionRigData)[g_pMotion->basePoseTemplateIndex].nodes[0].position.y * 0.5f) / kMotionRigData[0].nodes[0].position.y > rise) {
        MOTN_InterpolateTurnMatrices(g_pMotion->rootTransformBlend, &startRotation, &g_motnPreviousRootFrame, &g_motnCurrentRootFrame);
        endFactor = -g_pMotion->rootTransformBlend + 1.0f;
    } else {
        if (g_pMotion->rootTransformBlend > 0.5f)
            startFactor = (g_pMotion->rootTransformBlend - 0.5f) * 2.0f;
        else
            startFactor = 0.0f;
        if (0.5f > g_pMotion->rootTransformBlend)
            endFactor = (0.5f - g_pMotion->rootTransformBlend) * 2.0f;
        else
            endFactor = 0.0f;
        MOTN_InterpolateTurnMatrices(startFactor, &startRotation, &g_motnPreviousRootFrame, &g_motnCurrentRootFrame);
    }
    MOTN_InterpolateTurnMatrices(endFactor, &endRotation, &g_motnPreviousRootFrame, &g_motnCurrentRootFrame);
    startBasis = startRotation;
    endBasis = endRotation;
    g_motnBlendStartFrame = g_motnPreviousRootFrame;
    g_motnPreviousRootFrame.rows[3].x = ((MotionNodeRuntime *)(g_pMotion->blendTargetNodes))->effectorPosition.x;
    g_motnPreviousRootFrame.rows[3].y = ((MotionNodeRuntime *)(g_pMotion->blendTargetNodes))->effectorPosition.y;
    g_motnPreviousRootFrame.rows[3].z = ((MotionNodeRuntime *)(g_pMotion->blendTargetNodes))->effectorPosition.z;
#if defined(SHENMUE_S1_SHC)
    g_motnBlendStartFrame.rows[3].x = g_motnBlendStartFrame.rows[3].y = g_motnBlendStartFrame.rows[3].z = 0.0f;
#else
    g_motnBlendStartFrame.rows[3].x = 0.0f;
    g_motnBlendStartFrame.rows[3].y = 0.0f;
    g_motnBlendStartFrame.rows[3].z = 0.0f;
#endif
    g_motnBlendEndFrame = g_motnCurrentRootFrame;
    g_motnCurrentRootFrame.rows[3].x = ((MotionNodeRuntime *)(g_pMotion->activeNodes))->effectorPosition.x;
    g_motnCurrentRootFrame.rows[3].y = ((MotionNodeRuntime *)(g_pMotion->activeNodes))->effectorPosition.y;
    g_motnCurrentRootFrame.rows[3].z = ((MotionNodeRuntime *)(g_pMotion->activeNodes))->effectorPosition.z;
    g_motnBlendEndFrame.rows[3].x = 0.0f;
    g_motnBlendEndFrame.rows[3].y = 0.0f;
    g_motnBlendEndFrame.rows[3].z = 0.0f;
    Matrix4x4_Invert(&g_motnPreviousRootFrame);
    Matrix4x4_Invert(&g_motnBlendStartFrame);
    Matrix4x4_Invert(&g_motnCurrentRootFrame);
    Matrix4x4_Invert(&g_motnBlendEndFrame);
    while (source->nodeId != -1) {
        sourceKeys = source->translationKeys;
        activeKeys = active->translationKeys;
        if (source->templateParentOrMode == 6 || source->templateParentOrMode == 4) {
            switch (source->nodeId) {
            case 0:
                slot = 0;
                break;
            case 3:
                slot = 1;
                break;
            case 6:
                slot = 2;
                break;
            case 11:
                slot = 3;
                break;
            case 17:
                slot = 4;
                break;
            case 21:
                slot = 5;
                break;
            case 26:
                slot = 6;
                break;
            case 33:
                slot = 7;
                break;
            case 38:
                slot = 8;
                break;
            case 42:
                slot = 9;
                break;
            }
            if (sourceKeys && activeKeys) {
                g_motnFrameCount = MOTN_GetFrameCountFromAnimId(g_pMotion->requestedAnimId);
                axis = 0;
                tangentOffset = ((int8_t)(slot * sizeof(Vector3)));
                do {
                    if (sourceKeys->present)
                        ((float *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))[axis] = MOTN_EvaluateKeyframeSlope(sourceKeys, sourceTime);
                    else
                        ((float *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))[axis] = 0.0f;
                    if (!axis && (g_pMotion->motionFlags & 0x40000U))
                        ((float *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))[axis] =
                            -((float *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))[axis];
                    ++axis;
                    ++sourceKeys;
                } while (axis < 3);
                g_motnFrameCount = MOTN_GetFrameCountFromAnimId(g_pMotion->currentAnimId);
                axis = 0;
                do {
                    if (activeKeys->present)
                        ((float *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))[axis] = MOTN_EvaluateKeyframeSlope(activeKeys, activeTime);
                    else
                        ((float *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))[axis] = 0.0f;
                    if (!axis && (g_pMotion->motionFlags & 0x20000U))
                        ((float *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))[axis] =
                            -((float *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))[axis];
                    ++axis;
                    ++activeKeys;
                } while (axis < 3);
                LoadMatrix(&sourceEntityFrame);
                Matrix4x4_preTranslate(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))->x, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))->y, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))->z);
                GetTranslation(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset)));
                LoadMatrix(&activeEntityFrame);
                Matrix4x4_preTranslate(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))->x, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))->y, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))->z);
                GetTranslation(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset)));
                if (!source->nodeId) {
                    if (!((((const MotionRigData *)kMotionRigData)[g_pMotion->basePoseTemplateIndex].nodes[0].position.y * 0.5f) / kMotionRigData[0].nodes[0].position.y > rise)) {
                        if (g_pMotion->rootTransformBlend > 0.5f)
                            startFactor = (g_pMotion->rootTransformBlend - 0.5f) * 2.0f;
                        else
                            startFactor = 0.0f;
                        if (0.5f > g_pMotion->rootTransformBlend)
                            endFactor = (0.5f - g_pMotion->rootTransformBlend) * 2.0f;
                        else
                            endFactor = 0.0f;
                    } else {
                        startFactor = g_pMotion->rootTransformBlend;
                        endFactor = 1.0f - g_pMotion->rootTransformBlend;
                    }
                    MOTN_InterpolateCubicPosition(startFactor, &root, source, active);
                    MOTN_SetCubicOrigin(&startRotation, &root);
                    startBasis.rows[3].x = 0.0f;
                    startBasis.rows[3].y = 0.0f;
                    startBasis.rows[3].z = 0.0f;
                    Matrix4x4_Invert(&startRotation);
                    Matrix4x4_Invert(&startBasis);
                    MOTN_InterpolateCubicPosition(endFactor, &root, source, active);
                    MOTN_SetCubicOrigin(&endRotation, &root);
                    endBasis.rows[3].x = 0.0f;
                    endBasis.rows[3].y = 0.0f;
                    endBasis.rows[3].z = 0.0f;
                    Matrix4x4_Invert(&endRotation);
                    Matrix4x4_Invert(&endBasis);
                }
                if (source->nodeId == 11 || source->nodeId == 6 || source->nodeId == 17) {
                    if (source->nodeId == 17)
                        anchor = 0;
                    else if (source->nodeId == 11)
                        anchor = 1;
                    else if (source->nodeId == 6)
                        anchor = 4;
                    UnitCurrentMatrix();
                    Matrix4x4_preTranslate(source->effectorPosition.x, source->effectorPosition.y, source->effectorPosition.z);
                    GetMatrix(&translation);
                    LoadMatrix(&g_motnPreviousRootFrame);
                    Matrix4x4_Multiply(&translation);
                    GetTranslation(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startAnchor)) + ((int8_t)(anchor * sizeof(Vector3))))));
                    UnitCurrentMatrix();
                    Matrix4x4_preTranslate(active->effectorPosition.x, active->effectorPosition.y, active->effectorPosition.z);
                    GetMatrix(&translation);
                    LoadMatrix(&g_motnCurrentRootFrame);
                    Matrix4x4_Multiply(&translation);
                    GetTranslation(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endAnchor)) + ((int8_t)(anchor * sizeof(Vector3))))));
                    for (axis = 0; axis < 3; ++axis) {
                        ((float *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))[axis] -= (&g_motnCubicScratch->startTangent[0].x)[axis];
                        ((float *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))[axis] -= (&g_motnCubicScratch->endTangent[0].x)[axis];
                    }
                    UnitCurrentMatrix();
                    Matrix4x4_preTranslate(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))->x, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))->y, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))->z);
                    GetMatrix(&translation);
                    LoadMatrix(&g_motnBlendStartFrame);
                    Matrix4x4_Multiply(&translation);
                    GetTranslation(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset)));
                    UnitCurrentMatrix();
                    Matrix4x4_preTranslate(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))->x, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))->y, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))->z);
                    GetMatrix(&translation);
                    LoadMatrix(&g_motnBlendEndFrame);
                    Matrix4x4_Multiply(&translation);
                    GetTranslation(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset)));
                }
                if (source->nodeId == 26 || source->nodeId == 33) {
                    if (source->nodeId == 33)
                        anchor = 2;
                    else if (source->nodeId == 26)
                        anchor = 3;
                    anchorOffset = ((int8_t)(anchor * sizeof(Vector3)));
                    if ((g_cubicSequenceDirection && source->nodeId == 33) || (!g_cubicSequenceDirection && source->nodeId == 26)) {
                        UnitCurrentMatrix();
                        Matrix4x4_preTranslate(source->effectorPosition.x, source->effectorPosition.y, source->effectorPosition.z);
                        GetMatrix(&translation);
                        LoadMatrix(&g_motnPreviousRootFrame);
                        Matrix4x4_Multiply(&translation);
                        GetTranslation(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startAnchor)) + anchorOffset)));
                        UnitCurrentMatrix();
                        Matrix4x4_preTranslate(active->effectorPosition.x, active->effectorPosition.y, active->effectorPosition.z);
                        GetMatrix(&translation);
                        LoadMatrix(&startRotation);
                        Matrix4x4_Multiply(&translation);
                    } else {
                        UnitCurrentMatrix();
                        Matrix4x4_preTranslate(source->effectorPosition.x, source->effectorPosition.y, source->effectorPosition.z);
                        GetMatrix(&translation);
                        LoadMatrix(&endRotation);
                        Matrix4x4_Multiply(&translation);
                        GetTranslation(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startAnchor)) + anchorOffset)));
                        UnitCurrentMatrix();
                        Matrix4x4_preTranslate(active->effectorPosition.x, active->effectorPosition.y, active->effectorPosition.z);
                        GetMatrix(&translation);
                        LoadMatrix(&g_motnCurrentRootFrame);
                        Matrix4x4_Multiply(&translation);
                    }
                    GetTranslation(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endAnchor)) + anchorOffset)));
                    for (axis = 0; axis < 3; ++axis) {
                        ((float *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))[axis] -= (&g_motnCubicScratch->startTangent[0].x)[axis];
                        ((float *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))[axis] -= (&g_motnCubicScratch->endTangent[0].x)[axis];
                    }
                    if ((g_cubicSequenceDirection && source->nodeId == 33) || (!g_cubicSequenceDirection && source->nodeId == 26)) {
                        UnitCurrentMatrix();
                        Matrix4x4_preTranslate(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))->x, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))->y, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))->z);
                        GetMatrix(&translation);
                        LoadMatrix(&g_motnBlendStartFrame);
                        Matrix4x4_Multiply(&translation);
                        GetTranslation(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset)));
                        UnitCurrentMatrix();
                        Matrix4x4_preTranslate(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))->x, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))->y, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))->z);
                        GetMatrix(&translation);
                        LoadMatrix(&startBasis);
                        Matrix4x4_Multiply(&translation);
                    } else {
                        UnitCurrentMatrix();
                        Matrix4x4_preTranslate(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))->x, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))->y, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset))->z);
                        GetMatrix(&translation);
                        LoadMatrix(&endBasis);
                        Matrix4x4_Multiply(&translation);
                        GetTranslation(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->startTangent)) + tangentOffset)));
                        UnitCurrentMatrix();
                        Matrix4x4_preTranslate(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))->x, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))->y, ((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset))->z);
                        GetMatrix(&translation);
                        LoadMatrix(&g_motnBlendEndFrame);
                        Matrix4x4_Multiply(&translation);
                    }
                    GetTranslation(((Vector3 *)(((SHEN_BYTE *)(g_motnCubicScratch->endTangent)) + tangentOffset)));
                }
            }
        }
        ++source;
        ++active;
    }
}

#pragma inline(MOTN_TranslateCubicVector)
static void MOTN_TranslateCubicVector(const Vector3 *translation) {
    Matrix4x4_preTranslate(translation->x, translation->y, translation->z);
}

void MOTN_InterpolateCubicPosition(float amount, Vector3 *output, MotionNodeRuntime *source, MotionNodeRuntime *active) {
    MotionSequenceCurveKey keys[2];
    float start[3];
    float end[3];
    MotionSequenceCurveKey *key;
    int32_t i;
    int32_t j;
    int32_t k;
    int8_t slot = (int8_t)(uintptr_t)active;
    float lift;
    if (amount < 1.1920929e-07f) {
        for (i = 0; i < 3; i++)
            ((float *)output)[i] = (&source->effectorPosition.x)[i];
        return;
    }
    if (1.0f - amount < 1.1920929e-07f) {
        for (i = 0; i < 3; i++)
            ((float *)output)[i] = (&active->effectorPosition.x)[i];
        return;
    }
    if (g_motnArmBlendMode == 2 && (source->nodeId == 11 || source->nodeId == 17)) {
        if (source->nodeId == 11) {
            for (i = 0; i < 3; ++i) {
                const float component = (&g_motnLeftAnkleCubic.x)[i];
                ((float *)output)[i] = component;
            }
        }
        if (source->nodeId == 17) {
            for (i = 0; i < 3; ++i) {
                const float component = (&g_motnRightAnkleCubic.x)[i];
                ((float *)output)[i] = component;
            }
        }
        return;
    }
    key = keys;
    key->time = 0.0f;
    key->inSlope = 0.0f;
    key++;
    key->time = 0.33333332f;
    key->outSlope = 0.0f;
    if (!source->translationKeys || !active->translationKeys) {
        for (j = 0; j < 3; j++) {
            keys[0].outSlope = 0.0f;
            keys[0].value = (&source->bindPosition->x)[j];
            keys[1].inSlope = 0.0f;
            keys[1].value = (&active->bindPosition->x)[j];
            ((float *)output)[j] = MOTN_EvaluateCubicSegment(keys[1].time * amount, &keys[0], &keys[1]);
        }
        return;
    }
    switch (source->nodeId) {
    case 0:
        slot = 0;
        break;
    case 3:
        slot = 1;
        break;
    case 6:
        slot = 2;
        break;
    case 11:
        slot = 3;
        break;
    case 17:
        slot = 4;
        break;
    case 21:
        slot = 5;
        break;
    case 26:
        slot = 6;
        break;
    case 33:
        slot = 7;
        break;
    case 38:
        slot = 8;
        break;
    case 42:
        slot = 9;
        break;
    }
    if (source->nodeId == 17) {
        for (i = 0; i < 3; i++) {
            start[i] = (&g_motnCubicScratch->startAnchor[0].x)[i];
            end[i] = (&g_motnCubicScratch->endAnchor[0].x)[i];
        }
    } else if (source->nodeId == 11) {
        for (i = 0; i < 3; i++) {
            start[i] = (&g_motnCubicScratch->startAnchor[0].x)[i + 3];
            end[i] = (&g_motnCubicScratch->endAnchor[0].x)[i + 3];
        }
    } else if (source->nodeId == 33) {
        for (i = 0; i < 3; i++) {
            start[i] = (&g_motnCubicScratch->startAnchor[0].x)[i + 6];
            end[i] = (&g_motnCubicScratch->endAnchor[0].x)[i + 6];
        }
    } else if (source->nodeId == 26) {
        for (i = 0; i < 3; i++) {
            start[i] = (&g_motnCubicScratch->startAnchor[0].x)[i + 9];
            end[i] = (&g_motnCubicScratch->endAnchor[0].x)[i + 9];
        }
    } else if (source->nodeId == 6) {
        for (i = 0; i < 3; i++) {
            start[i] = (&g_motnCubicScratch->startAnchor[0].x)[i + 12];
            end[i] = (&g_motnCubicScratch->endAnchor[0].x)[i + 12];
        }
    } else {
        for (i = 0; i < 3; i++) {
            start[i] = (&source->effectorPosition.x)[i];
            end[i] = (&active->effectorPosition.x)[i];
        }
    }
    for (k = 0; k < 3; k++) {
        keys[0].outSlope = (&g_motnCubicScratch->startTangent[slot].x)[k];
        keys[0].value = start[k];
        keys[1].inSlope = (&g_motnCubicScratch->endTangent[slot].x)[k];
        keys[1].value = end[k];
        ((float *)output)[k] = MOTN_EvaluateCubicSegment(keys[1].time * amount, &keys[0], &keys[1]);
    }
    if (source->nodeId == 0) {
        output->y += g_motnSequenceRootLift;
    } else if (source->nodeId == 6) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(((MotionNodeRuntime *)(g_pMotion->activeNodes))->transform);
        MOTN_TranslateCubicVector(output);
        GetTranslation(output);
        Matrix4x4_Pop(1);
    } else if (source->nodeId == 11 || source->nodeId == 17) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(((MotionNodeRuntime *)(g_pMotion->activeNodes))->transform);
        MOTN_TranslateCubicVector(output);
        GetTranslation(output);
        Matrix4x4_Pop(1);
    } else if (source->nodeId == 26 || source->nodeId == 33) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(((MotionNodeRuntime *)(g_pMotion->activeNodes))->transform);
        MOTN_TranslateCubicVector(output);
        GetTranslation(output);
        Matrix4x4_Pop(1);
        if ((g_cubicSequenceDirection && source->nodeId == 33) || (!g_cubicSequenceDirection && source->nodeId == 26))
            lift = g_motnSequenceLeadHandLift;
        else
            lift = g_motnSequenceTrailHandLift;
        output->y += lift;
    }
}

#pragma inline(MOTN_RotateCubicEuler)
static void MOTN_RotateCubicEuler(const Vector3s *euler) {
    Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
}

void MOTN_BlendCubicNodeTranslationRotation(amount, source, active)
float amount;
MotionNodeRuntime *source;
MotionNodeRuntime *active;
{
    float translation[3];
    Matrix4x4 blended;
    MOTN_BlendPosition(amount, ((Vector3 *)(translation)), &source->effectorPosition, &active->effectorPosition);
    Matrix4x4_preTranslate(translation[0], translation[1], translation[2]);
    if (g_motnNeedsEntityRotation) {
        GetTranslation(((Vector3 *)(&translation[0])));
        UnitCurrentMatrix();
        Matrix4x4_preTranslate(translation[0], translation[1], translation[2]);
    }
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    if (g_motnNeedsEntityRotation) {
        register const Vector3i *const euler = g_motnNextEntityEuler;
        if (euler)
            Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
    }
    MOTN_RotateCubicEuler(&source->bindEuler);
    Matrix4x4_StoreCurrent(&g_motnBlendStartFrame);
    UnitCurrentMatrix();
    if (g_motnNeedsEntityRotation) {
        register const Vector3i *const euler = g_motnEntityEuler;
        if (euler)
            Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
    }
    MOTN_RotateCubicEuler(&active->bindEuler);
    Matrix4x4_StoreCurrent(&g_motnBlendEndFrame);
    Matrix4x4_Pop(1);
    if (!g_motnNeedsEntityRotation)
        Matrix4x4_Multiply(CUBIC_BLEND_MATRICES(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
    else
        Matrix4x4_Multiply(MOTN_InterpolateTurnMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
    g_motnNeedsEntityRotation = 0;
}

void MOTN_SolveCubicBoneHierarchy(float amount, MotionNodeRuntime *source, MotionNodeRuntime *active) {
    Matrix4x4 *(*const getMatrix)(Matrix4x4 *) = GetMatrix;
    MotionNodeRuntime *sourceNodes[2];
    MotionNodeRuntime *activeNodes[2];
    Vector3 positionStore;
    Vector3 *position;
    Vector3 sourceLocal;
    Vector3 activeLocal;
    Vector3 *activePoint;
    Matrix4x4 frame;
#if defined(SHENMUE_S1_SHC)
    float cosine;
    float sine;
#else
    Vector2 angle;
#endif
    MotionNodeRuntime *sourceTarget;
    MotionNodeRuntime *target;
    float distance;
    distance = 0.0f;
    switch ((int8_t)active->flipFlags) {
    case 1:
        sourceNodes[0] = source->children[0];
        sourceTarget = sourceNodes[0]->children[0];
        activeNodes[0] = active->children[0];
        target = activeNodes[0]->children[0];
        MOTN_BlendCubicNodeTranslationRotation(amount, source, active);
        Matrix4x4_Push(nullptr);

        position = &positionStore;
        MOTN_InterpolateCubicPosition(amount, position, sourceTarget, target);
        if (target->translationKeys) {
            Matrix4x4_preTranslate(activeNodes[0]->bindPosition->x, activeNodes[0]->bindPosition->y, activeNodes[0]->bindPosition->z);

            getMatrix(&frame);
            WorldToMatrixLocalPoint(&frame, position);
            Matrix4x4_RotateZY(position);
        } else {
            MOTN_BlendCubicNodeTranslationRotation(amount, sourceNodes[0], activeNodes[0]);
        }
        if (active->nodeId == 19)
            MOTN_ApplyHalfUpperBodyTurn();
        Matrix4x4_StoreCurrentPairs(activeNodes[0]->transform);
        Matrix4x4_Pop(1);
        break;
    case 2:
        sourceNodes[0] = source->children[0];
        sourceNodes[1] = sourceNodes[0]->children[0];
        activeNodes[0] = active->children[0];
        sourceTarget = sourceNodes[1]->children[0];
        activeNodes[1] = activeNodes[0]->children[0];
        target = activeNodes[1]->children[0];

        position = &positionStore;
        MOTN_InterpolateCubicPosition(amount, position, sourceTarget, target);
        if (sourceTarget->nodeId == 11 || sourceTarget->nodeId == 17)
            MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, position, position);
        if (sourceTarget->nodeId == 17) {
            if (g_pMotion->worldTargets[4]) {
                g_motnAnkleKnee = &g_motnRightKnee;
                g_motnAnkleReach = sourceTarget->bindPosition->x + sourceNodes[1]->bindPosition->x;
                g_motnAnkleKneeValid = g_motnRightKneeValid;
                MOTN_ApplyAnkleWorldTarget(g_pMotion->worldTargets[4], position, &g_pMotion->rightAnkleTargetBlendFrames);
            } else if (g_pMotion->rightAnkleTargetBlendFrames) {
                g_motnAnkleRelease = &g_motnRightAnkle;
                g_motnAnkleReleaseValid = g_motnRightAnkleValid;
                MOTN_ApplyAnkleReleaseTarget(position, &g_pMotion->rightAnkleTargetBlendFrames);
            }
        } else if (sourceTarget->nodeId == 11) {
            if (g_pMotion->worldTargets[3]) {
                g_motnAnkleKnee = &g_motnLeftKnee;
                g_motnAnkleReach = sourceTarget->bindPosition->x + sourceNodes[1]->bindPosition->x;
                g_motnAnkleKneeValid = g_motnLeftKneeValid;
                MOTN_ApplyAnkleWorldTarget(g_pMotion->worldTargets[3], position, &g_pMotion->leftAnkleTargetBlendFrames);
            } else if (g_pMotion->leftAnkleTargetBlendFrames) {
                g_motnAnkleRelease = &g_motnLeftAnkle;
                g_motnAnkleReleaseValid = g_motnLeftAnkleValid;
                MOTN_ApplyAnkleReleaseTarget(position, &g_pMotion->leftAnkleTargetBlendFrames);
            }
        }
        activePoint = &activeLocal;
        activePoint->x = sourceLocal.x = position->x;
        activePoint->y = sourceLocal.y = position->y;
        activePoint->z = sourceLocal.z = position->z;
        MOTN_TranslateCubicVector(&source->effectorPosition);
        Matrix4x4_Push(nullptr);
        MOTN_RotateCubicEuler(&source->bindEuler);

        getMatrix(&frame);
        WorldToMatrixLocalPoint(&frame, &sourceLocal);
        UnitCurrentMatrix();
        MOTN_RotateCubicEuler(&source->bindEuler);
        Matrix4x4_RotateZY(&sourceLocal);
        getMatrix(&g_motnBlendStartFrame);
        Matrix4x4_Pop(1);
        Matrix4x4_Push(nullptr);
        MOTN_RotateCubicEuler(&active->bindEuler);
        getMatrix(&frame);
        WorldToMatrixLocalPoint(&frame, activePoint);
        UnitCurrentMatrix();
        Matrix4x4_SetViewMatrixFromEuler(active->bindEuler.x, active->bindEuler.y, active->bindEuler.z);
        Matrix4x4_RotateZY(activePoint);
        getMatrix(&g_motnBlendEndFrame);
        Matrix4x4_Pop(1);

        Matrix4x4_Multiply(CUBIC_BLEND_MATRICES(amount, &frame, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &frame : &g_motnBlendEndFrame);
        Matrix4x4_Push(nullptr);

        if (target->translationKeys) {
            Matrix4x4_preTranslate(activeNodes[0]->bindPosition->x, activeNodes[0]->bindPosition->y, activeNodes[0]->bindPosition->z);
            getMatrix(&frame);
            WorldToMatrixLocalPoint(&frame, position);
            distance = Vector3_CalcMagnitude(position);
            Matrix4x4_RotateZY(position);
#if defined(SHENMUE_S1_SHC)
            MOTN_CalculateJointSinCos(activeNodes[1]->bindPosition->x, distance, target->bindPosition->x, activeNodes[1]->flipFlags, &sine, &cosine);
            RotateZSinCos(sine, cosine);
#else
            MOTN_CalculateJointSinCos(activeNodes[1]->bindPosition->x, distance, target->bindPosition->x, activeNodes[1]->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, angle.y);
#endif
        } else {
            MOTN_BlendCubicNodeTranslationRotation(amount, sourceNodes[0], activeNodes[0]);
        }
        Matrix4x4_StoreCurrentPairs(activeNodes[0]->transform);
        if (target->translationKeys) {
            Matrix4x4_preTranslate(activeNodes[1]->bindPosition->x, activeNodes[1]->bindPosition->y, activeNodes[1]->bindPosition->z);
#if defined(SHENMUE_S1_SHC)
            MOTN_CalculateJointSinCos(activeNodes[1]->bindPosition->x, target->bindPosition->x, distance, 1 - activeNodes[1]->flipFlags, &sine, &cosine);
            RotateZSinCos(sine, -cosine);
#else
            MOTN_CalculateJointSinCos(activeNodes[1]->bindPosition->x, target->bindPosition->x, distance, 1 - activeNodes[1]->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, -angle.y);
#endif
        } else {
            MOTN_BlendCubicNodeTranslationRotation(amount, sourceNodes[1], activeNodes[1]);
        }
        Matrix4x4_StoreCurrentPairs(activeNodes[1]->transform);
        Matrix4x4_Pop(1);
        break;
    default:
        return;
    }
}

void MOTN_RecursiveCubicBlend(MotionNodeRuntime *templateNode, MotionNodeRuntime *source) {
    Vector3 *pos;
    const Vector3 *effector;
    const Vector3s *euler;
    const Vector3i *entityEuler;
    Vector3 position;
    Matrix4x4 blended;
    Vector3 sourceLocal;
    Vector3 activeLocal;
    int32_t child;
    MotionNodeRuntime *active;
    float amount;
    if (source->nodeId == ((uint16_t)(g_pMotion->secondaryNodeId)) && source->nodeId) {
        MOTN_ApplyBlendedHierarchyTransform(templateNode, source);
        return;
    }
    amount = source->interpolationAmount;
    active = source->pairedSourceNode;
    if ((int8_t)templateNode->u.u.bindFlags & 1U)
        Matrix4x4_Push(nullptr);
    child = 0;
    pos = &position;
    switch (templateNode->templateParentOrMode) {
    case 6:
        MOTN_InterpolateCubicPosition(amount, pos, source, active);
        if (g_pMotion->motionFlags & 8U) {
            pos->x = active->effectorPosition.x;
            pos->z = active->effectorPosition.z;
        }
        Matrix4x4_preTranslate(pos->x, pos->y, pos->z);
        GetMatrix(&g_motnRootTranslationFrame);
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        if ((entityEuler = g_motnNextEntityEuler))
            Matrix4x4_SetViewMatrixFromEuler(entityEuler->x, entityEuler->y, entityEuler->z);
        euler = &source->bindEuler;
        Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
        Matrix4x4_StoreCurrent(&g_motnBlendStartFrame);
        g_motnPreviousRootFrame = g_motnBlendStartFrame;
        UnitCurrentMatrix();
        if ((entityEuler = g_motnEntityEuler))
            Matrix4x4_SetViewMatrixFromEuler(entityEuler->x, entityEuler->y, entityEuler->z);
        euler = &active->bindEuler;
        Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
        Matrix4x4_StoreCurrent(&g_motnBlendEndFrame);
        g_motnCurrentRootFrame = g_motnBlendEndFrame;
        Matrix4x4_Pop(1);
        Matrix4x4_Multiply(MOTN_InterpolateTurnMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
        g_motnNeedsEntityRotation = 0;
        if (g_pMotion->updateMode)
            child = 1;
        break;
    case 0:
    case 1:
        MOTN_BlendCubicNodeTranslationRotation(amount, source, active);
        break;
    case 2:
        if (templateNode->nodeId == 1) {
            MOTN_InterpolateCubicPosition(amount, pos, source->children[0]->children[0], active->children[0]->children[0]);
            activeLocal.x = sourceLocal.x = pos->x;
            activeLocal.y = sourceLocal.y = pos->y;
            activeLocal.z = sourceLocal.z = pos->z;
            Matrix4x4_Push(nullptr);
            effector = &source->effectorPosition;
            Matrix4x4_preTranslate(effector->x, effector->y, effector->z);
            euler = &source->bindEuler;
            Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
            GetMatrix(&blended);
            WorldToMatrixLocalPoint(&blended, &sourceLocal);
            UnitCurrentMatrix();
            euler = &source->bindEuler;
            Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
            Matrix4x4_RotateZY(&sourceLocal);
            GetMatrix(&g_motnBlendStartFrame);
            Matrix4x4_Pop(1);
            Matrix4x4_Push(nullptr);
            effector = &active->effectorPosition;
            Matrix4x4_preTranslate(effector->x, effector->y, effector->z);
            euler = &active->bindEuler;
            Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
            GetMatrix(&blended);
            WorldToMatrixLocalPoint(&blended, &activeLocal);
            UnitCurrentMatrix();
            euler = &active->bindEuler;
            Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
            Matrix4x4_RotateZY(&activeLocal);
            GetMatrix(&g_motnBlendEndFrame);
            Matrix4x4_Pop(1);
            Matrix4x4_Multiply(CUBIC_BLEND_MATRICES(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
            MOTN_ApplyUpperBodyTurn();
#if defined(SHENMUE_S1_SHC)
            Matrix4x4_StoreCurrentPairs(templateNode->children[0]->transform);
#endif
        } else if (templateNode->nodeId == 4) {
            MOTN_InterpolateCubicPosition(amount, pos, source, active);
            Matrix4x4_preTranslate((*(float (*)[3])(pos))[0], (*(float (*)[3])(pos))[1], (*(float (*)[3])(pos))[2]);
            MOTN_InterpolateCubicPosition(amount, pos, source->children[0]->children[0], active->children[0]->children[0]);
            g_pMotion->rootOffsetPosition.x = (*(float (*)[3])(pos))[0];
            g_pMotion->rootOffsetPosition.y = (*(float (*)[3])(pos))[1];
            g_pMotion->rootOffsetPosition.z = (*(float (*)[3])(pos))[2];
            if (g_pMotion->worldTargets[2]) {
                pos->x = g_pMotion->worldTargets[2]->x;
                pos->y = g_pMotion->worldTargets[2]->y;
                pos->z = g_pMotion->worldTargets[2]->z;
            }
            MOTN_TransformHeadTarget(&g_motnHeadFrame, pos, pos);
            Matrix4x4_Push(nullptr);
            Matrix4x4_Push(nullptr);
            MOTN_ApplyRotationAim(source, pos);
            GetMatrix(&g_motnBlendStartFrame);
            Matrix4x4_Pop(1);
            Matrix4x4_Invert(nullptr);
            Matrix4x4_Multiply(&g_motnBlendStartFrame);
            GetMatrix(&g_motnBlendStartFrame);
            Matrix4x4_Pop(1);
            Matrix4x4_Push(nullptr);
            Matrix4x4_Push(nullptr);
            MOTN_ApplyRotationAim(active, pos);
            GetMatrix(&g_motnBlendEndFrame);
            Matrix4x4_Pop(1);
            Matrix4x4_Invert(nullptr);
            Matrix4x4_Multiply(&g_motnBlendEndFrame);
            GetMatrix(&g_motnBlendEndFrame);
            Matrix4x4_Pop(1);
            if (g_pMotion->blendScratch[3] == 0.0f) {
                Matrix4x4_Multiply(CUBIC_BLEND_MATRICES(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
            } else {
                if (CUBIC_BLEND_MATRICES(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame))
                    g_motnBlendEndFrame = blended;
                Matrix4x4_Push(nullptr);
                Matrix4x4_Push(nullptr);
                MOTN_ApplyBindRotationAim(active, pos);
                GetMatrix(&g_motnBlendStartFrame);
                Matrix4x4_Pop(1);
                Matrix4x4_Invert(nullptr);
                Matrix4x4_Multiply(&g_motnBlendStartFrame);
                GetMatrix(&g_motnBlendStartFrame);
                Matrix4x4_Pop(1);
                Matrix4x4_Multiply(CUBIC_BLEND_MATRICES(g_pMotion->blendScratch[3], &blended, &g_motnBlendEndFrame, &g_motnBlendStartFrame) ?
                        &blended :
                        &g_motnBlendStartFrame);
            }
#if defined(SHENMUE_S1_SHC)
            Matrix4x4_StoreCurrentPairs(templateNode->children[0]->transform);
        } else {
            MOTN_SolveCubicBoneHierarchy(amount, source, active);
        }
#else
        } else {
            MOTN_SolveCubicBoneHierarchy(amount, source, active);
            break;
        }
        Matrix4x4_StoreCurrentPairs(templateNode->children[0]->transform);
#endif
        break;
    case 3:
        Matrix4x4_LoadCurrentPairs(templateNode->transform);
        break;
    case 4:
        effector = templateNode->bindPosition;
        Matrix4x4_preTranslate(effector->x, effector->y, effector->z);
        if (templateNode->flags)
            g_motnNeedsEntityRotation = 1;
        if (templateNode->nodeId == 3 && !(g_pMotion->rootAngleFlags & 0x80U)) {
            GetMatrix(&g_motnHeadFrame);
            MOTN_ApplyArmTargetsAndLengthClamp(((MotionNodeRuntime *)(g_pMotion->blendTargetNodes)), ((MotionNodeRuntime *)(g_pMotion->activeNodes)));
        }
        if (templateNode->nodeId == 38 && (g_pMotion->rootAngleFlags & 0x80U))
            GetMatrix(&g_motnHeadFrame);
        break;
    case 5:
        break;
    }
    Matrix4x4_StoreCurrentPairs(templateNode->transform);
    templateNode->u.u.bindFlags |= 2U;
#if defined(SHENMUE_S1_SHC)
    if (g_pMotion->updateMode && templateNode->nodeId == 3) {
        if ((int8_t)templateNode->u.u.bindFlags & 1U)
            Matrix4x4_Pop(1);
        return;
    }
    for (; child < ((int8_t)(templateNode->childCount)); ++child)
        MOTN_RecursiveCubicBlend(templateNode->children[child], source->children[child]);
#else
    if (!g_pMotion->updateMode || templateNode->nodeId != 3) {
        for (; child < ((int8_t)(templateNode->childCount)); ++child)
            MOTN_RecursiveCubicBlend(templateNode->children[child], source->children[child]);
    }
#endif
    if ((int8_t)templateNode->u.u.bindFlags & 1U)
        Matrix4x4_Pop(1);
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void MOTN_NoOp_3() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void MOTN_NoOp_4() {
}
#endif

#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#include "s1/motion_sequence_interpolation_dc.inc"
#endif

#if !defined(SHENMUE_S1_SHC)
float MOTN_EvaluateCubicSegment(float time, const MotionSequenceCurveKey *first, const MotionSequenceCurveKey *second) {
    float elapsed;
    float inverse;
    float square;
    float cube;
    float inverseSquare;
    float hermite;
    float squareTerm;
    float value;
    float result;
    float slope;
    float squareSpan;
    float weighted;
    elapsed = time - first->time;
    inverse = 1.0f / (second->time - first->time);
    square = elapsed * elapsed;
    cube = square * elapsed;
    inverseSquare = inverse * inverse;
    hermite = inverseSquare * inverse;
    hermite *= cube;
    hermite += hermite;
    squareTerm = inverseSquare * square;
    squareTerm = squareTerm + squareTerm + squareTerm;
    value = first->value;
    hermite -= squareTerm;
    hermite *= value - second->value;
    result = hermite;
    result += value;
    slope = cube * inverseSquare;
    squareSpan = square * inverse;
    slope -= squareSpan;
    weighted = second->inSlope;
    weighted *= slope;
    result += weighted;
    slope -= squareSpan;
    slope += elapsed;
    weighted = first->outSlope;
    weighted *= slope;
    return result + weighted;
}
#endif

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const uint16_t kMotionSequenceLiftValues[15] = {
    0x0000, 0xace7, 0x2f7c, 0x363f, 0x363f, 0x318f, 0xb4d1, 0xb4d1, 0x34bc, 0xb408, 0xb455, 0x3140, 0xace7, 0xace7, 0x2f7c};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const uint8_t kMotionSequenceLiftFrames[5] = {0, 15, 21, 30, 36};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const uint8_t kMotionSequenceLiftTypes[2] = {0xff, 0xff};
#endif
