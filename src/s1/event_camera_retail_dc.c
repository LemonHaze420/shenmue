#include "shenmue_dc.h"

#include "s1/event_camera_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
#include "s1/initialization_dc.h"
#endif
#include <stdio.h>

uint32_t *g_eventCameraSequenceData = nullptr;
Character *g_eventCameraEyeOwner = nullptr;
Character *g_eventCameraTargetOwner = nullptr;
uint32_t g_eventCameraFlags = 0;
FcvSplineReader g_eventCameraEyeReaders[3] = SHEN_ZERO;
FcvSplineReader g_eventCameraTargetReaders[3] = SHEN_ZERO;
FcvSplineReader g_eventCameraRollReader = SHEN_ZERO;
FcvSplineReader g_eventCameraFovReader = SHEN_ZERO;
float g_eventCameraEyeCoefficients[3][kCameraSequenceCoefficientCount] = SHEN_ZERO;
float g_eventCameraTargetCoefficients[3][kCameraSequenceCoefficientCount] = SHEN_ZERO;
float g_eventCameraRollCoefficients[kCameraSequenceCoefficientCount] = SHEN_ZERO;
float g_eventCameraFovCoefficients[kCameraSequenceCoefficientCount] = SHEN_ZERO;
Vector3 g_eventCameraAnchors[2] = SHEN_ZERO;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
static Vector3 g_eventCameraPreviousAnchors[2];
#endif
Vector3i g_eventCameraRotations[2] = SHEN_ZERO;
int32_t g_eventCameraHeldRoll = 0;
int32_t g_eventCameraHeldFieldOfView = 0;
Vector3 g_eventCameraHeldEye = SHEN_ZERO;
Vector3 g_eventCameraHeldTarget = SHEN_ZERO;

void *FindEventCameraSequence(int32_t index) {
    char name[8];
    SHEN_BYTE *const table = MAPINFO_FindNativeChunk(&MAPINFO_ECAM, MAPCTRL_GetMapInfo());
    if (!table)
        return nullptr;

    sprintf(name, "%04d", ((int)(index)));
    {
    SHEN_BYTE *const sequence = MAPINFO_FindNativeChunk(((const shen_name *)(name)), table + 8);
    return sequence ? sequence + 8 : nullptr;
}
}

void authUpdate(int32_t index, Character *eyeOwner, Character *targetOwner) {
    g_eventCameraEyeOwner = eyeOwner;
    g_eventCameraTargetOwner = targetOwner;
    g_eventCameraSequenceData = ((uint32_t *)(FindEventCameraSequence(index)));
    if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo)
        ryoRequestNewMode(0);
    InitializeAuthCameraSequence();
}

void StartAnimatedCamera(void *chunk, Character *eyeOwner, Character *targetOwner) {
    g_eventCameraEyeOwner = eyeOwner;
    g_eventCameraTargetOwner = targetOwner;
    g_eventCameraSequenceData = ((uint32_t *)(chunk));
    InitializeAuthCameraSequence();
}

void InitializeAuthCameraSequence() {
    register uint32_t *cursor;
    register int32_t count;
    register int32_t axis;
    float *zCoefficients;
    Vector3 eye;
    Vector3 target;
    Vector3 *eyeOut;
    Vector3 *targetOut;

    cursor = g_eventCameraSequenceData;
    g_eventCameraFlags = *cursor++;
    for (axis = 0; axis <= 2; ++axis) {
        g_eventCameraEyeReaders[axis].coefficients = g_eventCameraEyeCoefficients[axis];
        g_eventCameraTargetReaders[axis].coefficients = g_eventCameraTargetCoefficients[axis];
    }
    g_eventCameraRollReader.coefficients = g_eventCameraRollCoefficients;
    g_eventCameraFovReader.coefficients = g_eventCameraFovCoefficients;
    g_eventCameraFovReader.coefficients[0] = 0.0f;
    g_eventCameraRollReader.coefficients[0] = 0.0f;
    zCoefficients = g_eventCameraEyeReaders[2].coefficients;
    if (g_eventCameraFlags & ASF_UNIT_COEFFICIENT_1)
        *zCoefficients = g_eventCameraEyeReaders[1].coefficients[0] = g_eventCameraEyeReaders[0].coefficients[0] = 1.0f;
    else
        *zCoefficients = g_eventCameraEyeReaders[1].coefficients[0] = g_eventCameraEyeReaders[0].coefficients[0] = 0.0f;
    zCoefficients = g_eventCameraTargetReaders[2].coefficients;
    if (g_eventCameraFlags & ASF_UNIT_COEFFICIENT_2)
        *zCoefficients = g_eventCameraTargetReaders[1].coefficients[0] = g_eventCameraTargetReaders[0].coefficients[0] = 1.0f;
    else
        *zCoefficients = g_eventCameraTargetReaders[1].coefficients[0] = g_eventCameraTargetReaders[0].coefficients[0] = 0.0f;
    if (g_eventCameraFlags & ASF_USE_OBJECT_POS_ROT_1) {
        register Character *const owner = g_eventCameraEyeOwner;
        if (!owner) {
            g_eventCameraAnchors[0] = g_tmp_seqdata_pos;
            if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_1) {
                g_eventCameraRotations[0].x = -g_tmp_seqdata_rot.x;
                g_eventCameraRotations[0].y = -g_tmp_seqdata_rot.y;
                g_eventCameraRotations[0].z = -g_tmp_seqdata_rot.z;
            }
        } else {
            if (g_eventCameraFlags & ASF_USE_OBJECT_EULER_ROT_1)
                mtwkGetCharaBonePosition(owner, 5, &g_eventCameraAnchors[0]);
            else if (g_eventCameraFlags & ASF_USE_MOST_SIGNIFICANT_ROT_1)
                CHAR_GetPosition(owner, &g_eventCameraAnchors[0]);
            else
                mtwkGetCharaBonePosition(owner, 0, &g_eventCameraAnchors[0]);
            if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_1) {
                if (MOTM_HasComponent(owner)) {
                    g_eventCameraRotations[0].x = g_eventCameraRotations[0].z = 0;
                    if (g_eventCameraFlags & ASF_USE_OBJECT_EULER_ROT_1)
                        g_eventCameraRotations[0].y = MOTI_GetNodeYaw(5, MOTN_getMOTM(owner));
                    else if (g_eventCameraFlags & ASF_USE_MOST_SIGNIFICANT_ROT_1)
                        g_eventCameraRotations[0].y = MOTM_GetWorldYaw(owner);
                    else
                        g_eventCameraRotations[0].y = MOTI_GetNodeYaw(0, MOTN_getMOTM(owner));
                } else {
                    CHAR_GetWorldRotation(owner, &g_eventCameraRotations[0]);
                }
            }
        }
    }
    if (g_eventCameraFlags & ASF_USE_OBJECT_POS_ROT_2) {
        register Character *const owner = g_eventCameraTargetOwner;
        if (!owner) {
            g_eventCameraAnchors[1] = g_tmp_seqdata_pos;
            if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_2) {
                g_eventCameraRotations[1].x = -g_tmp_seqdata_rot.x;
                g_eventCameraRotations[1].y = -g_tmp_seqdata_rot.y;
                g_eventCameraRotations[1].z = -g_tmp_seqdata_rot.z;
            }
        } else {
            if (g_eventCameraFlags & ASF_USE_OBJECT_EULER_ROT_2)
                mtwkGetCharaBonePosition(owner, 5, &g_eventCameraAnchors[1]);
            else if (g_eventCameraFlags & ASF_USE_MOST_SIGNIFICANT_ROT_2)
                CHAR_GetPosition(owner, &g_eventCameraAnchors[1]);
            else
                mtwkGetCharaBonePosition(owner, 0, &g_eventCameraAnchors[1]);
            if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_2) {
                if (MOTM_HasComponent(owner)) {
                    g_eventCameraRotations[1].x = g_eventCameraRotations[1].z = 0;
                    if (g_eventCameraFlags & ASF_USE_OBJECT_EULER_ROT_1)
                        g_eventCameraRotations[1].y = MOTI_GetNodeYaw(5, MOTN_getMOTM(owner));
                    else if (g_eventCameraFlags & ASF_USE_MOST_SIGNIFICANT_ROT_1)
                        g_eventCameraRotations[1].y = MOTM_GetWorldYaw(owner);
                    else
                        g_eventCameraRotations[1].y = MOTI_GetNodeYaw(0, MOTN_getMOTM(owner));
                } else {
                    CHAR_GetWorldRotation(owner, &g_eventCameraRotations[1]);
                }
            }
        }
    }
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    g_eventCameraPreviousAnchors[0] = g_eventCameraAnchors[0];
    g_eventCameraPreviousAnchors[1] = g_eventCameraAnchors[1];
#endif
    for (axis = 0; axis <= 2; ++axis) {
        count = g_eventCameraEyeReaders[axis].keyCount = (int32_t)*cursor++;
        g_eventCameraEyeReaders[axis].times = (float *)cursor;
        cursor += count;
        g_eventCameraEyeReaders[axis].values = (float *)cursor;
        cursor += count;
        g_eventCameraEyeReaders[axis].slopes = (float *)cursor;
        cursor += count;
        g_eventCameraEyeReaders[axis].keyOffset = 0;
    }
    for (axis = 0; axis <= 2; ++axis) {
        count = g_eventCameraTargetReaders[axis].keyCount = (int32_t)*cursor++;
        g_eventCameraTargetReaders[axis].times = (float *)cursor;
        cursor += count;
        g_eventCameraTargetReaders[axis].values = (float *)cursor;
        cursor += count;
        g_eventCameraTargetReaders[axis].slopes = (float *)cursor;
        cursor += count;
        g_eventCameraTargetReaders[axis].keyOffset = 0;
    }
    if (g_eventCameraFlags & ASF_USE_ZANGLE_ANIMATION) {
        count = g_eventCameraRollReader.keyCount = (int32_t)*cursor++;
        g_eventCameraRollReader.times = (float *)cursor;
        cursor += count;
        g_eventCameraRollReader.values = (float *)cursor;
        cursor += count;
        g_eventCameraRollReader.slopes = (float *)cursor;
        cursor += count;
        g_eventCameraRollReader.keyOffset = 0;
    }
    if (g_eventCameraFlags & ASF_USE_FOV_ANIMATION) {
        count = g_eventCameraFovReader.keyCount = (int32_t)*cursor++;
        g_eventCameraFovReader.times = (float *)cursor;
        cursor += count;
        g_eventCameraFovReader.values = (float *)cursor;
        cursor += count;
        g_eventCameraFovReader.slopes = (float *)cursor;
        g_eventCameraFovReader.keyOffset = 0;
    }

    eyeOut = &eye;
    targetOut = &target;
    aseqApplyCamera(eyeOut, targetOut);
    g_eventCameraFrame = 0;
    for (axis = 0; axis <= 2; ++axis) {
        FcvSplineReader *targetReader;
#if defined(SHENMUE_S1_SHC)
        FcvSplineReader *eyeReader;
        if ((g_eventCameraFlags & ASF_USE_CURRENT_POSITION_1) || !g_eventCameraEyeReaders[axis].keyCount)
            ((float *)(g_eventCameraEyeReaders[axis].values))[0] = (&eye.x)[axis];
        eyeReader = &g_eventCameraEyeReaders[axis];
#else
        FcvSplineReader *eyeReader = &g_eventCameraEyeReaders[axis];
        if ((g_eventCameraFlags & ASF_USE_CURRENT_POSITION_1) || !eyeReader->keyCount)
            ((float *)(eyeReader->values))[0] = (&eye.x)[axis];
#endif
        if (eyeReader->keyCount > 0)
            eyeReader->segmentKeyCount = PrepareFcvSplineSegment(eyeReader);
        else
            eyeReader->segmentKeyCount = 1;
#if defined(SHENMUE_S1_SHC)
        if ((g_eventCameraFlags & ASF_USE_CURRENT_POSITION_2) || !g_eventCameraTargetReaders[axis].keyCount) {
            CAME_ResetTargetOrbit();
            ((float *)(g_eventCameraTargetReaders[axis].values))[0] = (&target.x)[axis];
        }
        targetReader = &g_eventCameraTargetReaders[axis];
#else
        targetReader = &g_eventCameraTargetReaders[axis];
        if ((g_eventCameraFlags & ASF_USE_CURRENT_POSITION_2) || !targetReader->keyCount) {
            CAME_ResetTargetOrbit();
            ((float *)(targetReader->values))[0] = (&target.x)[axis];
        }
#endif
        if (targetReader->keyCount > 0)
            targetReader->segmentKeyCount = PrepareFcvSplineSegment(targetReader);
        else
            targetReader->segmentKeyCount = 1;
    }
    for (axis = 0; axis <= 2; ++axis) {
        FcvSplineReader *targetReader;
        const FcvSplineReader *eyeReader = &g_eventCameraEyeReaders[axis];
        HermiteSpline_InterpolateFCVKey((&eyeOut->x) + axis, 0.0f, eyeReader->segmentKeyCount, eyeReader->times + eyeReader->keyOffset,
            eyeReader->values + eyeReader->keyOffset, eyeReader->coefficients);
        targetReader = &g_eventCameraTargetReaders[axis];
        HermiteSpline_InterpolateFCVKey((&target.x) + axis, 0.0f, targetReader->segmentKeyCount, targetReader->times + targetReader->keyOffset,
            targetReader->values + targetReader->keyOffset, targetReader->coefficients);
    }
    ApplySequenceFlags(eyeOut, targetOut);
    if (g_eventCameraFlags & ASF_USE_ZANGLE_ANIMATION) {
        float roll;
        if ((g_eventCameraFlags & ASF_USE_ZANGLE_MODIFIER) || !g_eventCameraRollReader.keyCount)
            ((float *)(g_eventCameraRollReader.values))[0] = ((float)(CAME_GetRollAngle())) / 182.04444f;
        if (g_eventCameraRollReader.keyCount > 0)
            g_eventCameraRollReader.segmentKeyCount = PrepareFcvSplineSegment(&g_eventCameraRollReader);
        else
            g_eventCameraRollReader.segmentKeyCount = 1;

        HermiteSpline_InterpolateFCVKey(&roll, 0.0f, g_eventCameraRollReader.segmentKeyCount, g_eventCameraRollReader.times + g_eventCameraRollReader.keyOffset,
            g_eventCameraRollReader.values + g_eventCameraRollReader.keyOffset, g_eventCameraRollReader.coefficients);
        CAME_SetRollAngle(((int32_t)((roll * 8192.0f) / 45.0f)) & 0xffff);
    }
    if (g_eventCameraFlags & ASF_USE_FOV_ANIMATION) {
        if (g_eventCameraFlags & ASF_USE_CURRENT_PERSPECTIVE)
            ((float *)(g_eventCameraFovReader.values))[0] = ((float)(CAME_GetFieldOfView())) / 182.04444f;
        if (g_eventCameraFovReader.keyCount > 0) {
            g_eventCameraFovReader.segmentKeyCount = PrepareFcvSplineSegment(&g_eventCameraFovReader);
        } else {
            ((float *)(g_eventCameraFovReader.values))[0] = ((float)(CAME_GetBaseFieldOfView())) / 182.04444f;
            g_eventCameraFovReader.segmentKeyCount = 1;
        }
    }
    CAME_SetEyePosition(eyeOut);
    CAME_SetTargetPosition(targetOut);
    g_eventCameraSequenceActive = 1;
}

void aseqApplyCamera(Vector3 *eye, Vector3 *target) {
    CAME_GetEyePosition(eye);
    CAME_GetTargetPosition(target);
    if (g_eventCameraFlags & ASF_USE_OBJECT_POS_ROT_1) {
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_1) {
            MATRIX_CALL(RotateAroundZ_Wrapper)(-g_eventCameraRotations[0].z);
            MATRIX_CALL(RotateAroundY_Wrapper)(-g_eventCameraRotations[0].y);
            MATRIX_CALL(RotateAroundX_Wrapper)(-g_eventCameraRotations[0].x);
        }
        MATRIX_CALL(preTranslate)(-g_eventCameraAnchors[0].x, -g_eventCameraAnchors[0].y, -g_eventCameraAnchors[0].z);
        MATRIX_CALL(TransformPoint)(eye, eye);
        MATRIX_CALL(Pop)(1);
    }
    if (g_eventCameraFlags & ASF_SWAP_XZ_AND_ROT_Y_1) {
        const float radius = CalculatePlanarMagnitude(eye->x, eye->z);
        const float degrees = ((float)((int16_t)(-ArcTan2Fixed(eye->z, eye->x) - 0x4000))) / 182.04444f;
        eye->z = eye->y;
        eye->x = radius;
        eye->y = degrees;
    }
    if (g_eventCameraFlags & ASF_USE_OBJECT_POS_ROT_2) {
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_2) {
            MATRIX_CALL(RotateAroundZ_Wrapper)(-g_eventCameraRotations[1].z);
            MATRIX_CALL(RotateAroundY_Wrapper)(-g_eventCameraRotations[1].y);
            MATRIX_CALL(RotateAroundX_Wrapper)(-g_eventCameraRotations[1].x);
        }
        MATRIX_CALL(preTranslate)(-g_eventCameraAnchors[1].x, -g_eventCameraAnchors[1].y, -g_eventCameraAnchors[1].z);
        MATRIX_CALL(TransformPoint)(target, target);
        MATRIX_CALL(Pop)(1);
    }
    if (g_eventCameraFlags & ASF_SWAP_XZ_AND_ROT_Y_2) {
        const float radius = CalculatePlanarMagnitude(target->x, target->z);
        const float degrees = ((float)((int16_t)(-ArcTan2Fixed(target->z, target->x) - 0x4000))) / 182.04444f;
        target->z = target->y;
        target->x = radius;
        target->y = degrees;
    }
}

void ReadCameraSequenceKeyframes() {
    float value;
    Vector3 previousEye;
    Vector3 target;
    Vector3 eye;
    register Vector3 *eyeOut;
    register Vector3 *targetOut;
    int32_t axis;
    const float time = ((float)(g_eventCameraFrame)) * 0.016666666f;
    if (g_eventCameraFrame < 0x6fffffff)
        g_eventCameraFrame += 2;

    eyeOut = &eye;
    targetOut = &target;
    if (g_eventCameraSequenceActive) {
        g_eventCameraSequenceActive = 0;
        if (g_eventCameraFlags & ASF_USE_ZANGLE_ANIMATION) {
            if (Sequence_ReadRotationFCVKey(&g_eventCameraRollReader, time, &value) > 0)
                g_eventCameraSequenceActive = 1;
            g_eventCameraHeldRoll = ((int32_t)((value * 8192.0f) / 45.0f)) & 0xffff;
            CAME_SetRollAngle(g_eventCameraHeldRoll);
        }
        if (g_eventCameraFlags & ASF_USE_FOV_ANIMATION) {
            if (Sequence_ReadRotationFCVKey(&g_eventCameraFovReader, time, &value) > 0)
                g_eventCameraSequenceActive = 1;
            g_eventCameraHeldFieldOfView = ((int32_t)((value * 8192.0f) / 45.0f)) & 0xffff;
            if (value > 0.0f)
                CAME_SetFieldOfView(g_eventCameraHeldFieldOfView);
        }
        for (axis = 0; axis <= 2; ++axis) {
            if (Sequence_ReadTranslationFCVKey(&g_eventCameraEyeReaders[axis], time, (&eyeOut->x) + axis) > 0)
                g_eventCameraSequenceActive = 1;
            if (Sequence_ReadTranslationFCVKey(&g_eventCameraTargetReaders[axis], time, (&targetOut->x) + axis) > 0)
                g_eventCameraSequenceActive = 1;
        }
        g_eventCameraHeldEye = *eyeOut;
        g_eventCameraHeldTarget = *targetOut;
    } else {
        if (g_eventCameraFlags & ASF_USE_ZANGLE_ANIMATION)
            CAME_SetRollAngle(g_eventCameraHeldRoll);
        if ((g_eventCameraFlags & ASF_USE_FOV_ANIMATION) && g_eventCameraHeldFieldOfView > 0)
            CAME_SetFieldOfView(g_eventCameraHeldFieldOfView);
        *eyeOut = g_eventCameraHeldEye;
        *targetOut = g_eventCameraHeldTarget;
    }
    ApplySequenceFlags(eyeOut, targetOut);
    if (g_animatedCameraCollisionCheck) {
        CAME_GetEyePosition(&previousEye);
        if (CAME_TestCameraPath(0.0009999999f, &previousEye, eyeOut)) {
            g_eventCameraSequenceActive = 0;
            return;
        }
    }
    CAME_SetEyePosition(eyeOut);
    CAME_SetTargetPosition(targetOut);
}

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
#define ADJUST_SEQUENCE_ANCHOR(owner, anchor, index) do { \
    if (g_framePresentationPermission >= 0) { \
        Vector3 delta; \
        MotionInformationWork *motion = MOTN_getMOTM(owner); \
        if (motion) \
            MOTI_GetRootDisplacement(motion, &delta); \
        else { \
            delta.x = (anchor).x - g_eventCameraPreviousAnchors[index].x; \
            delta.y = (anchor).y - g_eventCameraPreviousAnchors[index].y; \
            delta.z = (anchor).z - g_eventCameraPreviousAnchors[index].z; \
            g_eventCameraPreviousAnchors[index] = (anchor); \
        } \
        if (g_framePresentationPermission == 2) { \
            delta.x /= 0.0625f; \
            delta.y /= 0.0625f; \
            delta.z /= 0.0625f; \
        } else { \
            delta.x /= 1.1875f; \
            delta.y /= 1.1875f; \
            delta.z /= 1.1875f; \
        } \
        if (g_framePresentationPermission == 1) { \
            delta.x *= -0.9375f; \
            delta.y *= -0.9375f; \
            delta.z *= -0.9375f; \
        } else { \
            delta.x *= 0.1875f; \
            delta.y *= 0.1875f; \
            delta.z *= 0.1875f; \
        } \
        (anchor).x += delta.x; \
        (anchor).y += delta.y; \
        (anchor).z += delta.z; \
    } \
} while (0)
#endif

void ApplySequenceFlags(Vector3 *eye, Vector3 *target) {
    Vector2 direction[1];
    Vector3 anchor;
    if (g_eventCameraFlags & ASF_SWAP_XZ_AND_ROT_Y_1) {
        float radius;
        CalculateFixedSinCos(((int32_t)(((-eye->y - 90.0f) * 8192.0f) / 45.0f)) & 0xffff, direction);
        radius = eye->x;
        eye->x = direction->y * radius;
        eye->y = eye->z;
        eye->z = direction->x * radius;
    }
    if (g_eventCameraFlags & ASF_SWAP_XZ_AND_ROT_Y_2) {
        float radius;
        CalculateFixedSinCos(((int32_t)(((-target->y - 90.0f) * 8192.0f) / 45.0f)) & 0xffff, direction);
        radius = target->x;
        target->x = direction->y * radius;
        target->y = target->z;
        target->z = direction->x * radius;
    }
    if ((g_eventCameraFlags & ASF_USE_OBJECT_POS_ROT_1) && !(g_eventCameraFlags & ASF_USE_ALT_ROT_LOGIC_1)) {
        Character *const owner = g_eventCameraEyeOwner;
        if (!owner) {
            g_eventCameraAnchors[0].x = g_tmp_seqdata_pos.x;
            g_eventCameraAnchors[0].z = g_tmp_seqdata_pos.z;
            if (!(g_eventCameraFlags & ASF_DISABLE_OBJECT_POS_Y_1))
                g_eventCameraAnchors[0].y = g_tmp_seqdata_pos.y;
            if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_1) {
                g_eventCameraRotations[0].x = -g_tmp_seqdata_rot.x;
                g_eventCameraRotations[0].y = -g_tmp_seqdata_rot.y;
                g_eventCameraRotations[0].z = -g_tmp_seqdata_rot.z;
            }
        } else {
            if (g_eventCameraFlags & ASF_USE_OBJECT_EULER_ROT_1)
                mtwkGetCharaBonePosition(owner, 5, &anchor);
            else if (g_eventCameraFlags & ASF_USE_MOST_SIGNIFICANT_ROT_1)
                CHAR_GetPosition(owner, &anchor);
            else
                mtwkGetCharaBonePosition(owner, 0, &anchor);
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
            ADJUST_SEQUENCE_ANCHOR(owner, anchor, 0);
#endif
            g_eventCameraAnchors[0].x = anchor.x;
            g_eventCameraAnchors[0].z = anchor.z;
            if (!(g_eventCameraFlags & ASF_DISABLE_OBJECT_POS_Y_1))
                g_eventCameraAnchors[0].y = anchor.y;
            if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_1) {
                if (MOTM_HasComponent(owner)) {
                    g_eventCameraRotations[0].z = 0;
                    g_eventCameraRotations[0].x = 0;
                    if (g_eventCameraFlags & ASF_USE_OBJECT_EULER_ROT_1)
                        g_eventCameraRotations[0].y = MOTI_GetNodeYaw(5, MOTN_getMOTM(owner));
                    else if (g_eventCameraFlags & ASF_USE_MOST_SIGNIFICANT_ROT_1)
                        g_eventCameraRotations[0].y = MOTM_GetWorldYaw(owner);
                    else
                        g_eventCameraRotations[0].y = MOTI_GetNodeYaw(0, MOTN_getMOTM(owner));
                } else {
                    CHAR_GetWorldRotation(owner, &g_eventCameraRotations[0]);
                }
            }
        }
    }
    if ((g_eventCameraFlags & ASF_USE_OBJECT_POS_ROT_2) && !(g_eventCameraFlags & ASF_USE_ALT_ROT_LOGIC_2)) {
        Character *const owner = g_eventCameraTargetOwner;
        if (!owner) {
            g_eventCameraAnchors[1].x = g_tmp_seqdata_pos.x;
            g_eventCameraAnchors[1].z = g_tmp_seqdata_pos.z;
            if (!(g_eventCameraFlags & ASF_DISABLE_OBJECT_POS_Y_2))
                g_eventCameraAnchors[1].y = g_tmp_seqdata_pos.y;
            if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_2) {
                g_eventCameraRotations[1].x = -g_tmp_seqdata_rot.x;
                g_eventCameraRotations[1].y = -g_tmp_seqdata_rot.y;
                g_eventCameraRotations[1].z = -g_tmp_seqdata_rot.z;
            }
        } else {
            if (g_eventCameraFlags & ASF_USE_OBJECT_EULER_ROT_2)
                mtwkGetCharaBonePosition(owner, 5, &anchor);
            else if (g_eventCameraFlags & ASF_USE_MOST_SIGNIFICANT_ROT_2)
                CHAR_GetPosition(owner, &anchor);
            else
                mtwkGetCharaBonePosition(owner, 0, &anchor);
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
            ADJUST_SEQUENCE_ANCHOR(owner, anchor, 1);
#endif
            g_eventCameraAnchors[1].x = anchor.x;
            g_eventCameraAnchors[1].z = anchor.z;
            if (!(g_eventCameraFlags & ASF_DISABLE_OBJECT_POS_Y_2))
                g_eventCameraAnchors[1].y = anchor.y;
            if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_2) {
                if (MOTM_HasComponent(owner)) {
                    g_eventCameraRotations[1].z = 0;
                    g_eventCameraRotations[1].x = 0;
                    if (g_eventCameraFlags & ASF_USE_OBJECT_EULER_ROT_1)
                        g_eventCameraRotations[1].y = MOTI_GetNodeYaw(5, MOTN_getMOTM(owner));
                    else if (g_eventCameraFlags & ASF_USE_MOST_SIGNIFICANT_ROT_1)
                        g_eventCameraRotations[1].y = MOTM_GetWorldYaw(owner);
                    else
                        g_eventCameraRotations[1].y = MOTI_GetNodeYaw(0, MOTN_getMOTM(owner));
                } else {
                    CHAR_GetWorldRotation(owner, &g_eventCameraRotations[1]);
                }
            }
        }
    }
    if (g_eventCameraFlags & ASF_USE_OBJECT_POS_ROT_1) {
        PushUnitMatrix();
        TranslateVector(&g_eventCameraAnchors[0]);
        if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_1) {
            MATRIX_CALL(RotateAroundX_Wrapper)(g_eventCameraRotations[0].x);
            MATRIX_CALL(RotateAroundY_Wrapper)(g_eventCameraRotations[0].y);
            MATRIX_CALL(RotateAroundZ_Wrapper)(g_eventCameraRotations[0].z);
        }
        MATRIX_CALL(TransformPoint)(eye, eye);
        MATRIX_CALL(Pop)(1);
    }
    if (g_eventCameraFlags & ASF_USE_OBJECT_POS_ROT_2) {
        PushUnitMatrix();
        TranslateVector(&g_eventCameraAnchors[1]);
        if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_2) {
            MATRIX_CALL(RotateAroundX_Wrapper)(g_eventCameraRotations[1].x);
            MATRIX_CALL(RotateAroundY_Wrapper)(g_eventCameraRotations[1].y);
            MATRIX_CALL(RotateAroundZ_Wrapper)(g_eventCameraRotations[1].z);
        }
        MATRIX_CALL(TransformPoint)(target, target);
        MATRIX_CALL(Pop)(1);
    }
}
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
#undef ADJUST_SEQUENCE_ANCHOR
#endif

void AllocSPLI_ForCamera(int32_t frame) {
    int32_t axis;
    const int32_t state = CAME_GetAuthorGameState();
    if (state != 6 && state != 8)
        return;
    g_eventCameraFrame = 2 * (frame / 2);
    for (axis = 0; axis < 3; ++axis) {
        SeekCameraSplineReader(g_eventCameraFrame, &g_eventCameraEyeReaders[axis]);
        SeekCameraSplineReader(g_eventCameraFrame, &g_eventCameraTargetReaders[axis]);
        g_eventCameraEyeReaders[axis].segmentKeyCount = PrepareFcvSplineSegment(&g_eventCameraEyeReaders[axis]);
        g_eventCameraTargetReaders[axis].segmentKeyCount = PrepareFcvSplineSegment(&g_eventCameraTargetReaders[axis]);
    }
    if (g_eventCameraFlags & ASF_USE_ZANGLE_ANIMATION) {
        SeekCameraSplineReader(g_eventCameraFrame, &g_eventCameraRollReader);
        g_eventCameraRollReader.segmentKeyCount = PrepareFcvSplineSegment(&g_eventCameraRollReader);
    }
    if (g_eventCameraFlags & ASF_USE_FOV_ANIMATION) {
        SeekCameraSplineReader(g_eventCameraFrame, &g_eventCameraFovReader);
        g_eventCameraFovReader.segmentKeyCount = PrepareFcvSplineSegment(&g_eventCameraFovReader);
    }
}

void SeekCameraSplineReader(int32_t frame, FcvSplineReader *reader) {
    const float time = ((float)(frame)) * 0.016666666f;
    int32_t key;
    reader->keyOffset = 0;
    for (key = reader->keyOffset; key < reader->keyCount - 1; ++key) {
        if (reader->times[key] > time)
            return;
        if (reader->times[key] == reader->times[key + 1])
            reader->keyOffset = key + 1;
    }
}

uint32_t EventCam_Spline_ReadFCVKey(int32_t index, Character *eyeOwner, Character *targetOwner, Character *character) {
    Vector3 eye;
    Vector3 target;
    Vector3 characterPosition;
    int32_t axis;
    Vector3 previousEye;
#if MATCHING
    volatile int32_t active = 1;
#endif
    uint32_t result = 0;
    register int32_t frame;
    int32_t pending;
    Vector3 *eyeOut;
    Vector3 *targetOut;
    float duration;
    authUpdate(index, eyeOwner, targetOwner);

    if (character)
        CHAR_GetPosition(character, &characterPosition);
    AllocSPLI_ForCamera(0);
    targetOut = &target;
    eyeOut = &eye;
    for (axis = 0; axis != 3; ++axis) {
        Sequence_ReadTranslationFCVKey((FcvSplineReader *)((SHEN_BYTE *)g_eventCameraEyeReaders + (int8_t)(axis * sizeof(FcvSplineReader))), 0.0f, (&eyeOut->x) + axis);
        Sequence_ReadTranslationFCVKey((FcvSplineReader *)((SHEN_BYTE *)g_eventCameraTargetReaders + (int8_t)(axis * sizeof(FcvSplineReader))), 0.0f, (&targetOut->x) + axis);
    }
    ApplySequenceFlags(eyeOut, targetOut);
    previousEye = *eyeOut;
    frame = 15;
    duration = kCameraSequenceFrameDuration;

    do {
        float time;
        pending = 0;
        AllocSPLI_ForCamera(frame);
        time = ((float)(frame)) * duration;
        {
        int32_t axis = 0;
        for (; axis != 3; ++axis) {
            if (Sequence_ReadTranslationFCVKey((FcvSplineReader *)((SHEN_BYTE *)g_eventCameraEyeReaders + (int8_t)(axis * sizeof(FcvSplineReader))), time, (&eyeOut->x) + axis) > 0)
                pending = 1;
            if (Sequence_ReadTranslationFCVKey((FcvSplineReader *)((SHEN_BYTE *)g_eventCameraTargetReaders + (int8_t)(axis * sizeof(FcvSplineReader))), time, (&targetOut->x) + axis) > 0)
                pending = 1;
        }
        }
        ApplySequenceFlags(eyeOut, targetOut);
        if (CAME_TestCameraPath(0.0f, &previousEye, eyeOut) || (character && CAME_TestCameraPath(0.0f, &characterPosition, eyeOut))) {
            result = 1;
            break;
        }
        previousEye = *eyeOut;
        frame = ((int32_t)(((uint32_t)(frame)) + 15U));
    } while (pending);
    g_eventCameraSequenceActive = 0;
    return result;
}

#if SHENMUE_IS_S1
void EventCam_NoOp_0() {
}
#endif

#endif
