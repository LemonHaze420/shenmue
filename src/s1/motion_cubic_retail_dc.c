#include "shenmue_dc.h"
#include "s1/motion_cubic_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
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

float g_motnSequenceRootLift;
float g_motnSequenceLeadHandLift;
float g_motnSequenceTrailHandLift;
float g_motnSequenceActiveFrame;
float g_motnSequencePreviousFrame;
MotnKeyframeChannel g_motnSequenceLiftCurve;
int32_t g_motnCubicAngleDifference;
float g_motnCubicAngleSine;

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
    const float activeTime = g_motnSequenceActiveFrame * 0.03333333f;
    const float sourceTime = g_motnSequencePreviousFrame * 0.03333333f;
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
    rise = (active->effectorPosition.y - g_pMotion->rootPreTranslate.y) - (source->effectorPosition.y - g_pMotion->rootBlendScratch[1]);
    if ((kMotionRigData[g_pMotion->basePoseTemplateIndex].nodes[0].position.y * 0.5f) / kMotionRigData[0].nodes[0].position.y > rise) {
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
    g_motnBlendStartFrame.rows[3].x = 0.0f;
    g_motnBlendStartFrame.rows[3].y = 0.0f;
    g_motnBlendStartFrame.rows[3].z = 0.0f;
    g_motnBlendEndFrame = g_motnCurrentRootFrame;
    g_motnCurrentRootFrame.rows[3].x = ((MotionNodeRuntime *)(g_pMotion->activeNodes))->effectorPosition.x;
    g_motnCurrentRootFrame.rows[3].y = ((MotionNodeRuntime *)(g_pMotion->activeNodes))->effectorPosition.y;
    g_motnCurrentRootFrame.rows[3].z = ((MotionNodeRuntime *)(g_pMotion->activeNodes))->effectorPosition.z;
    g_motnBlendEndFrame.rows[3].x = 0.0f;
    g_motnBlendEndFrame.rows[3].y = 0.0f;
    g_motnBlendEndFrame.rows[3].z = 0.0f;
    njInvertMatrix(&g_motnPreviousRootFrame);
    njInvertMatrix(&g_motnBlendStartFrame);
    njInvertMatrix(&g_motnCurrentRootFrame);
    njInvertMatrix(&g_motnBlendEndFrame);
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
                    if ((kMotionRigData[g_pMotion->basePoseTemplateIndex].nodes[0].position.y * 0.5f) / kMotionRigData[0].nodes[0].position.y > rise) {
                        startFactor = g_pMotion->rootTransformBlend;
                        endFactor = 1.0f - g_pMotion->rootTransformBlend;
                    } else {
                        if (g_pMotion->rootTransformBlend > 0.5f)
                            startFactor = (g_pMotion->rootTransformBlend - 0.5f) * 2.0f;
                        else
                            startFactor = 0.0f;
                        if (0.5f > g_pMotion->rootTransformBlend)
                            endFactor = (0.5f - g_pMotion->rootTransformBlend) * 2.0f;
                        else
                            endFactor = 0.0f;
                    }
                    MOTN_InterpolateCubicPosition(startFactor, &root, source, active);
                    startRotation.rows[3].x = root.x;
                    startRotation.rows[3].y = root.y;
                    startRotation.rows[3].z = root.z;
                    startBasis.rows[3].x = 0.0f;
                    startBasis.rows[3].y = 0.0f;
                    startBasis.rows[3].z = 0.0f;
                    njInvertMatrix(&startRotation);
                    njInvertMatrix(&startBasis);
                    MOTN_InterpolateCubicPosition(endFactor, &root, source, active);
                    endRotation.rows[3].x = root.x;
                    endRotation.rows[3].y = root.y;
                    endRotation.rows[3].z = root.z;
                    endBasis.rows[3].x = 0.0f;
                    endBasis.rows[3].y = 0.0f;
                    endBasis.rows[3].z = 0.0f;
                    njInvertMatrix(&endRotation);
                    njInvertMatrix(&endBasis);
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

void MOTN_InterpolateCubicPosition(float amount, Vector3 *output, MotionNodeRuntime *source, MotionNodeRuntime *active) {
    MotionSequenceCurveKey keys[2];
    Vector3 start;
    Vector3 end;
    MotionSequenceCurveKey *key;
    int32_t i;
    int32_t j;
    int32_t k;
    int8_t slot;
    float lift;
    if (amount < 1.1920929e-07f) {
        for (i = 0; i < 3; i++)
            (&output->x)[i] = (&source->effectorPosition.x)[i];
        return;
    }
    if (1.0f - amount < 1.1920929e-07f) {
        for (i = 0; i < 3; i++)
            (&output->x)[i] = (&active->effectorPosition.x)[i];
        return;
    }
    if (g_motnArmBlendMode == 2 && (source->nodeId == 11 || source->nodeId == 17)) {
        if (source->nodeId == 11) {
            for (i = 0; i < 3; i++)
                (&output->x)[i] = (&g_motnLeftAnkleCubic.x)[i];
        }
        if (source->nodeId == 17) {
            for (i = 0; i < 3; i++)
                (&output->x)[i] = (&g_motnRightAnkleCubic.x)[i];
        }
        return;
    }
    key = keys;
    key->time = 0.0f;
    key->inSlope = 0.0f;
    key++;
    key->time = 0.3333333f;
    key->outSlope = 0.0f;
    if (!source->translationKeys || !active->translationKeys) {
        for (j = 0; j < 3; j++) {
            keys[0].outSlope = 0.0f;
            keys[0].value = (&source->bindPosition->x)[j];
            keys[1].inSlope = 0.0f;
            keys[1].value = (&active->bindPosition->x)[j];
            (&output->x)[j] = MOTN_EvaluateCubicSegment(keys[1].time * amount, &keys[0], &keys[1]);
        }
        return;
    }
    slot = (int8_t)(uintptr_t)active;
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
            (&start.x)[i] = (&g_motnCubicScratch->startAnchor[0].x)[i];
            (&end.x)[i] = (&g_motnCubicScratch->endAnchor[0].x)[i];
        }
    } else if (source->nodeId == 11) {
        for (i = 0; i < 3; i++) {
            (&start.x)[i] = (&g_motnCubicScratch->startAnchor[0].x)[i + 3];
            (&end.x)[i] = (&g_motnCubicScratch->endAnchor[0].x)[i + 3];
        }
    } else if (source->nodeId == 33) {
        for (i = 0; i < 3; i++) {
            (&start.x)[i] = (&g_motnCubicScratch->startAnchor[0].x)[i + 6];
            (&end.x)[i] = (&g_motnCubicScratch->endAnchor[0].x)[i + 6];
        }
    } else if (source->nodeId == 26) {
        for (i = 0; i < 3; i++) {
            (&start.x)[i] = (&g_motnCubicScratch->startAnchor[0].x)[i + 9];
            (&end.x)[i] = (&g_motnCubicScratch->endAnchor[0].x)[i + 9];
        }
    } else if (source->nodeId == 6) {
        for (i = 0; i < 3; i++) {
            (&start.x)[i] = (&g_motnCubicScratch->startAnchor[0].x)[i + 12];
            (&end.x)[i] = (&g_motnCubicScratch->endAnchor[0].x)[i + 12];
        }
    } else {
        for (i = 0; i < 3; i++) {
            (&start.x)[i] = (&source->effectorPosition.x)[i];
            (&end.x)[i] = (&active->effectorPosition.x)[i];
        }
    }
    for (k = 0; k < 3; k++) {
        keys[0].outSlope = (&g_motnCubicScratch->startTangent[slot].x)[k];
        keys[0].value = (&start.x)[k];
        keys[1].inSlope = (&g_motnCubicScratch->endTangent[slot].x)[k];
        keys[1].value = (&end.x)[k];
        (&output->x)[k] = MOTN_EvaluateCubicSegment(keys[1].time * amount, &keys[0], &keys[1]);
    }
    if (source->nodeId == 0) {
        output->y += g_motnSequenceRootLift;
    } else if (source->nodeId == 6) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(((MotionNodeRuntime *)(g_pMotion->activeNodes))->transform);
        Matrix4x4_preTranslate(output->x, output->y, output->z);
        GetTranslation(output);
        Matrix4x4_Pop(1);
    } else if (source->nodeId == 11 || source->nodeId == 17) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(((MotionNodeRuntime *)(g_pMotion->activeNodes))->transform);
        Matrix4x4_preTranslate(output->x, output->y, output->z);
        GetTranslation(output);
        Matrix4x4_Pop(1);
    } else if (source->nodeId == 26 || source->nodeId == 33) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(((MotionNodeRuntime *)(g_pMotion->activeNodes))->transform);
        Matrix4x4_preTranslate(output->x, output->y, output->z);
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

#pragma inline(MOTN_TranslateCubicVector)
static void MOTN_TranslateCubicVector(const Vector3 *translation) {
    Matrix4x4_preTranslate(translation->x, translation->y, translation->z);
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
        const Vector3i *const euler = g_motnNextEntityEuler;
        if (euler)
            Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
    }
    MOTN_RotateCubicEuler(&source->bindEuler);
    Matrix4x4_StoreCurrent(&g_motnBlendStartFrame);
    UnitCurrentMatrix();
    if (g_motnNeedsEntityRotation) {
        const Vector3i *const euler = g_motnEntityEuler;
        if (euler)
            Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
    }
    MOTN_RotateCubicEuler(&active->bindEuler);
    Matrix4x4_StoreCurrent(&g_motnBlendEndFrame);
    Matrix4x4_Pop(1);
    if (!g_motnNeedsEntityRotation)
        Matrix4x4_Multiply(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
    else
        Matrix4x4_Multiply(MOTN_InterpolateTurnMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
    g_motnNeedsEntityRotation = 0;
}

void MOTN_SolveCubicBoneHierarchy(float amount, MotionNodeRuntime *source, MotionNodeRuntime *active) {
    Matrix4x4 *(*const getMatrix)(Matrix4x4 *) = GetMatrix;
    MotionNodeRuntime *sourceNodes[2];
    MotionNodeRuntime *activeNodes[2];
    Vector3 positionStore;
    Vector3 *const position = &positionStore;
    Vector3 sourceLocal;
    Vector3 activeLocal;
    Vector3 *const sourcePoint = &sourceLocal;
    Vector3 *activePoint;
    Matrix4x4 frame;
    Vector2 angle;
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
        break;
    case 2:
        sourceNodes[0] = source->children[0];
        sourceNodes[1] = sourceNodes[0]->children[0];
        activeNodes[0] = active->children[0];
        sourceTarget = sourceNodes[1]->children[0];
        activeNodes[1] = activeNodes[0]->children[0];
        target = activeNodes[1]->children[0];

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
        activePoint->x = sourcePoint->x = position->x;
        activePoint->y = sourcePoint->y = position->y;
        activePoint->z = sourcePoint->z = position->z;
        MOTN_TranslateCubicVector(&source->effectorPosition);
        Matrix4x4_Push(nullptr);
        MOTN_RotateCubicEuler(&source->bindEuler);

        getMatrix(&frame);
        WorldToMatrixLocalPoint(&frame, sourcePoint);
        UnitCurrentMatrix();
        MOTN_RotateCubicEuler(&source->bindEuler);
        Matrix4x4_RotateZY(sourcePoint);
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

        Matrix4x4_Multiply(MOTN_InterpolateMatrices(amount, &frame, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &frame : &g_motnBlendEndFrame);
        Matrix4x4_Push(nullptr);

        if (target->translationKeys) {
            Matrix4x4_preTranslate(activeNodes[0]->bindPosition->x, activeNodes[0]->bindPosition->y, activeNodes[0]->bindPosition->z);
            getMatrix(&frame);
            WorldToMatrixLocalPoint(&frame, position);
            distance = Vector3_CalcMagnitude(position);
            Matrix4x4_RotateZY(position);
            MOTN_CalculateJointSinCos(activeNodes[1]->bindPosition->x, distance, target->bindPosition->x, activeNodes[1]->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, angle.y);
        } else {
            MOTN_BlendCubicNodeTranslationRotation(amount, sourceNodes[0], activeNodes[0]);
        }
        Matrix4x4_StoreCurrentPairs(activeNodes[0]->transform);
        if (target->translationKeys) {
            Matrix4x4_preTranslate(activeNodes[1]->bindPosition->x, activeNodes[1]->bindPosition->y, activeNodes[1]->bindPosition->z);
            MOTN_CalculateJointSinCos(activeNodes[1]->bindPosition->x, target->bindPosition->x, distance, 1 - activeNodes[1]->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, -angle.y);
        } else {
            MOTN_BlendCubicNodeTranslationRotation(amount, sourceNodes[1], activeNodes[1]);
        }
        Matrix4x4_StoreCurrentPairs(activeNodes[1]->transform);
        break;
    default:
        return;
    }
    Matrix4x4_Pop(1);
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
    if (templateNode->u.u.bindFlags & 1U)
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
            Matrix4x4_Multiply(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
            MOTN_ApplyUpperBodyTurn();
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
            njInvertMatrix(nullptr);
            Matrix4x4_Multiply(&g_motnBlendStartFrame);
            GetMatrix(&g_motnBlendStartFrame);
            Matrix4x4_Pop(1);
            Matrix4x4_Push(nullptr);
            Matrix4x4_Push(nullptr);
            MOTN_ApplyRotationAim(active, pos);
            GetMatrix(&g_motnBlendEndFrame);
            Matrix4x4_Pop(1);
            njInvertMatrix(nullptr);
            Matrix4x4_Multiply(&g_motnBlendEndFrame);
            GetMatrix(&g_motnBlendEndFrame);
            Matrix4x4_Pop(1);
            if (g_pMotion->blendScratch[3] == 0.0f) {
                Matrix4x4_Multiply(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
            } else {
                if (MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame))
                    g_motnBlendEndFrame = blended;
                Matrix4x4_Push(nullptr);
                Matrix4x4_Push(nullptr);
                MOTN_ApplyBindRotationAim(active, pos);
                GetMatrix(&g_motnBlendStartFrame);
                Matrix4x4_Pop(1);
                njInvertMatrix(nullptr);
                Matrix4x4_Multiply(&g_motnBlendStartFrame);
                GetMatrix(&g_motnBlendStartFrame);
                Matrix4x4_Pop(1);
                Matrix4x4_Multiply(MOTN_InterpolateMatrices(g_pMotion->blendScratch[3], &blended, &g_motnBlendEndFrame, &g_motnBlendStartFrame) ?
                        &blended :
                        &g_motnBlendStartFrame);
            }
        } else {
            MOTN_SolveCubicBoneHierarchy(amount, source, active);
            break;
        }
        Matrix4x4_StoreCurrentPairs(templateNode->children[0]->transform);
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
    if (!g_pMotion->updateMode || templateNode->nodeId != 3) {
        for (; child < ((int8_t)(templateNode->childCount)); ++child)
            MOTN_RecursiveCubicBlend(templateNode->children[child], source->children[child]);
    }
    if (templateNode->u.u.bindFlags & 1U)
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

void MOTN_InitializeSequenceLiftCurve() {
    g_motnSequenceLiftCurve.present = 5;
    g_motnSequenceLiftCurve.block5Begin = kMotionSequenceLiftValues;
    g_motnSequenceLiftCurve.keyframeCount = 0;
    g_motnSequenceLiftCurve.block3Bytes = kMotionSequenceLiftFrames;
    g_motnSequenceLiftCurve.block4Data = kMotionSequenceLiftTypes;
    g_motnSequenceLiftCurve.block5Cursor = nullptr;
    g_motnSequenceLiftCurve.block5End = nullptr;
}

void MOTN_ProcessSequenceInterpolation(MotionInformationWork *motion) {
    Vector3 delta;
    MotionNodeRuntime *active;
    MotionNodeRuntime *firstLeg;
    MotionNodeRuntime *blend;
    MotionNodeRuntime *leadArm;
    MotionNodeRuntime *head;
    MotionNodeRuntime *secondLeg;
    MotionNodeRuntime *trailArm;
    float total;
    float progress;
    float rootDistance;
    float blendRise;
    float activeRise;
    float riseDifference;
    float threshold;
    float amount;
    float half;
    float limb;
    float blendWindow;
    float armProgress;
    float trail;
    float distanceScale;
    float distance;
    float root;
    float lead;
    float trailing;
    MOTN_InitializeSequenceLiftCurve();
    g_motnSequenceRootLift = 0.0f;
    total = ((float)(motion->blendFramesTotal));
    progress = ((total - ((float)(motion->blendFramesRemaining))) / total) * 2.0f;
    active = ((MotionNodeRuntime *)(motion->activeNodes));
    blend = ((MotionNodeRuntime *)(motion->blendTargetNodes));
    delta.x = active->effectorPosition.x - blend->effectorPosition.x;
    delta.y = active->effectorPosition.y - blend->effectorPosition.y;
    delta.z = active->effectorPosition.z - blend->effectorPosition.z;
    g_motnSequenceTrailHandLift = g_motnSequenceRootLift;
    g_motnSequenceLeadHandLift = g_motnSequenceRootLift;
    rootDistance = Vector3_CalcMagnitude(&delta);
    head = MOTN_FindBranchNode(4, blend);
    firstLeg = MOTN_FindBranchNode(g_cubicSequenceDirection ? 14 : 8, blend);
    secondLeg = MOTN_FindBranchNode(g_cubicSequenceDirection ? 8 : 14, blend);
    leadArm = MOTN_FindBranchNode(g_cubicSequenceDirection ? 30 : 23, blend);
    trailArm = MOTN_FindBranchNode(g_cubicSequenceDirection ? 23 : 30, blend);
    if (g_initializeCubicSequence) {
        MOTN_FindBranchNode(6, active)->effectorPosition = motion->rootOffsetPosition;
        MOTN_FindBranchNode(6, blend)->effectorPosition = motion->previousRootOffsetPosition;
    }
    blendRise = blend->effectorPosition.y - motion->rootBlendScratch[1];
    activeRise = active->effectorPosition.y - motion->rootPreTranslate.y;
    riseDifference = SHEN_FABS(blendRise - activeRise);
    threshold = (kMotionRigRootHeights[motion->basePoseTemplateIndex] * 0.5f) / 1.1503999f;

    if (threshold > riseDifference) {
        amount = progress * 0.5f;
        if (amount > 1.0f)
            amount = 1.0f;
        MOTN_SetNodeInterpolation(amount, blend);
    } else {
        if (activeRise - blendRise >= 0.0f) {
            if (g_initializeCubicSequence) {
                motion->blendFrameCount = ((uint16_t)(motion->blendFrameCount * 3U));
                motion->blendFramesTotal = motion->blendFrameCount;
                motion->blendFramesRemaining = motion->blendFramesTotal;
                if (motion->blendFramesRemaining)
                    --motion->blendFramesRemaining;
                progress = ((((float)(motion->blendFramesTotal)) - ((float)(motion->blendFramesRemaining))) / ((float)(motion->blendFramesTotal))) * 2.0f;
            }
            amount = progress - 1.0f;
            if (amount < 0.0f)
                amount = 0.0f;
        } else {
            if (g_initializeCubicSequence) {
                motion->blendFrameCount = ((uint16_t)(((int32_t)(((float)(motion->blendFrameCount)) * 1.5f))));
                motion->blendFramesTotal = motion->blendFrameCount;
                motion->blendFramesRemaining = motion->blendFramesTotal;
                if (motion->blendFramesRemaining)
                    --motion->blendFramesRemaining;
                progress = ((((float)(motion->blendFramesTotal)) - ((float)(motion->blendFramesRemaining))) / ((float)(motion->blendFramesTotal))) * 2.0f;
            }
            amount = progress * 0.5f;
            if (amount > 1.0f)
                amount = 1.0f;
        }
        MOTN_SetNodeInterpolation(amount, blend);
    }
    half = progress * 0.5f;
    limb = half > 1.0f ? 1.0f : half;
    MOTN_SetBranchInterpolation(limb, head);
    MOTN_SetBranchInterpolation(limb, firstLeg);
    MOTN_SetBranchInterpolation(limb, secondLeg);
    blendWindow = motion->rootTransformBlend * 2.0f;
    armProgress = progress / blendWindow;
    MOTN_SetBranchInterpolation(armProgress > 1.0f ? 1.0f : armProgress, leadArm);
    trail = armProgress - (2.0f - blendWindow) / blendWindow;
    MOTN_SetBranchInterpolation(trail < 0.0f ? 0.0f : trail, trailArm);
    distanceScale = rootDistance > 0.7f ? 1.0f : rootDistance / 0.7f;
    distance = g_cubicSequenceDistance * distanceScale;
    root = MOTN_CalculateKeyframeForTime(&g_motnSequenceLiftCurve, blend->interpolationAmount * 0.67499995f);
    g_motnSequenceRootLift = SHEN_FMA(0.29999998f, root + -0.13999999f, -0.01f) * distance;
    lead = MOTN_CalculateKeyframeForTime(&g_motnSequenceLiftCurve, leadArm->interpolationAmount * 0.67499995f);
    g_motnSequenceLeadHandLift = SHEN_FMA(0.29999998f, lead + -0.13999999f, -0.01f) * distance;
    trailing = MOTN_CalculateKeyframeForTime(&g_motnSequenceLiftCurve, trailArm->interpolationAmount * 0.67499995f);
    g_motnSequenceTrailHandLift = SHEN_FMA(0.29999998f, trailing + -0.13999999f, -0.01f) * distance;
    g_motnSequencePreviousFrame = motion->previousFrameTimer;
    g_motnSequenceActiveFrame = motion->frameTimer;
}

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

int32_t MOTN_InterpolateTurnMatrices(float amount, Matrix4x4 *output, const Matrix4x4 *source, const Matrix4x4 *active) {
    Vector3 start;
    Vector3 end;
    Vector3 cross;
    Matrix4x4 unturned;
    float magnitude;
    float cosine;
    int32_t angle;
    float length;
    start.x = source->rows[0].x;
    start.y = 0.0f;
    start.z = source->rows[2].x;
    length = Vector3_CalcMagnitude(&start);
    if (length < 1.1920929e-07f)
        return 0;
    start.x /= length;
    start.z /= length;
    end.x = active->rows[0].x;
    end.y = 0.0f;
    end.z = active->rows[2].x;
    length = Vector3_CalcMagnitude(&end);
    if (length < 1.1920929e-07f)
        return 0;
    end.x /= length;
    end.z /= length;
    cross.x = 0.0f;
    cross.y = start.z * end.x - start.x * end.z;
    cross.z = 0.0f;
    magnitude = SHEN_FABS(cross.y);
    cosine = SHEN_FMA(end.x, start.x, start.z * end.z);

    if (SHEN_FABS(magnitude) > 1.1920929e-07f) {
        angle = Shenmue_Atan2Fixed(magnitude, cosine);
    } else if (cosine > 0.0f) {
        angle = 0;
    } else {
        angle = 0x8000;
        cross.y = 1.0f;
    }
    if (!g_motnNeedsEntityRotation) {
        g_motnCubicAngleDifference = angle;
        g_motnCubicAngleSine = cross.y;
    }
    if (angle > 0x4000 && source->rows[1].y * active->rows[1].y < 0.0f)
        angle -= 0x8000;
    if (g_motnNeedsEntityRotation && g_motnCubicAngleDifference > 0x5000 && g_motnCubicAngleSine * cross.y < 0.0f)
        angle += -0x10000;
    if (cross.y < 0.0f)
        angle = -angle;
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    Matrix4x4_SetViewMatrixFromEuler(0, -angle, 0);
    Matrix4x4_Multiply(source);

    GetMatrix(&unturned);
    MOTN_InterpolateMatrices(amount, output, &unturned, active);
    UnitCurrentMatrix();
    Matrix4x4_SetViewMatrixFromEuler(0, ((int32_t)((1.0f - amount) * ((float)(angle)))), 0);
    Matrix4x4_Multiply(output);
    GetMatrix(output);
    Matrix4x4_Pop(1);
    return 1;
}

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
