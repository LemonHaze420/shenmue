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
Vector3i g_eventCameraRotations[2] = SHEN_ZERO;
int32_t g_eventCameraHeldRoll = 0;
int32_t g_eventCameraHeldFieldOfView = 0;
Vector3 g_eventCameraHeldEye = SHEN_ZERO;
Vector3 g_eventCameraHeldTarget = SHEN_ZERO;

int32_t CAME_TestCameraPath(float width, const Vector3 *previousEye, const Vector3 *eye) {
    uint8_t temporary[32];
    uint8_t mask[32];
    CopyAndClearCollisionMaskBit(temporary, MAPCTRL_GetCollisionMask(), 8);
    CopyAndClearCollisionMaskBit(mask, temporary, 9);
    return ctrlCheckColi(previousEye, eye, width, mask);
}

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
    uint32_t *cursor;
    int8_t axis;
    int32_t i;
    Vector3 eye;
    Vector3 target;
    cursor = g_eventCameraSequenceData;
    g_eventCameraFlags = *cursor++;
    for (i = 0; i < 3; ++i) {
        g_eventCameraEyeReaders[i].coefficients = g_eventCameraEyeCoefficients[i];
        g_eventCameraTargetReaders[i].coefficients = g_eventCameraTargetCoefficients[i];
    }
    g_eventCameraRollReader.coefficients = g_eventCameraRollCoefficients;
    g_eventCameraFovReader.coefficients = g_eventCameraFovCoefficients;
    g_eventCameraFovReader.coefficients[0] = 0.0f;
    g_eventCameraRollReader.coefficients[0] = 0.0f;
    if (g_eventCameraFlags & ASF_UNIT_COEFFICIENT_1)
        g_eventCameraEyeReaders[2].coefficients[0] = g_eventCameraEyeReaders[1].coefficients[0] = g_eventCameraEyeReaders[0].coefficients[0] = 1.0f;
    else
        g_eventCameraEyeReaders[2].coefficients[0] = g_eventCameraEyeReaders[1].coefficients[0] = g_eventCameraEyeReaders[0].coefficients[0] = 0.0f;
    if (g_eventCameraFlags & ASF_UNIT_COEFFICIENT_2)
        g_eventCameraTargetReaders[2].coefficients[0] = g_eventCameraTargetReaders[1].coefficients[0] = g_eventCameraTargetReaders[0].coefficients[0] = 1.0f;
    else
        g_eventCameraTargetReaders[2].coefficients[0] = g_eventCameraTargetReaders[1].coefficients[0] = g_eventCameraTargetReaders[0].coefficients[0] = 0.0f;
    if (g_eventCameraFlags & ASF_USE_OBJECT_POS_ROT_1) {
        Character *const owner = g_eventCameraEyeOwner;
        if (!owner) {
            g_eventCameraAnchors[0] = g_tmp_seqdata_pos;
            if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_1)
                {
                    (&g_eventCameraRotations[0])->x = -(&g_tmp_seqdata_rot)->x;
                    (&g_eventCameraRotations[0])->y = -(&g_tmp_seqdata_rot)->y;
                    (&g_eventCameraRotations[0])->z = -(&g_tmp_seqdata_rot)->z;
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
                    (&g_eventCameraRotations[0])->z = 0;
                    (&g_eventCameraRotations[0])->x = 0;
                    if (g_eventCameraFlags & ASF_USE_OBJECT_EULER_ROT_1)
                        (&g_eventCameraRotations[0])->y = MOTI_GetNodeYaw(5, MOTN_getMOTM(owner));
                    else if (g_eventCameraFlags & ASF_USE_MOST_SIGNIFICANT_ROT_1)
                        (&g_eventCameraRotations[0])->y = MOTM_GetWorldYaw(owner);
                    else
                        (&g_eventCameraRotations[0])->y = MOTI_GetNodeYaw(0, MOTN_getMOTM(owner));
                } else {
                    CHAR_GetWorldRotation(owner, &g_eventCameraRotations[0]);
                }
            }
        }
    }
    if (g_eventCameraFlags & ASF_USE_OBJECT_POS_ROT_2) {
        Character *const owner = g_eventCameraTargetOwner;
        if (!owner) {
            g_eventCameraAnchors[1] = g_tmp_seqdata_pos;
            if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_2)
                {
                    (&g_eventCameraRotations[1])->x = -(&g_tmp_seqdata_rot)->x;
                    (&g_eventCameraRotations[1])->y = -(&g_tmp_seqdata_rot)->y;
                    (&g_eventCameraRotations[1])->z = -(&g_tmp_seqdata_rot)->z;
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
                    (&g_eventCameraRotations[1])->z = 0;
                    (&g_eventCameraRotations[1])->x = 0;
                    if (g_eventCameraFlags & ASF_USE_OBJECT_EULER_ROT_1)
                        (&g_eventCameraRotations[1])->y = MOTI_GetNodeYaw(5, MOTN_getMOTM(owner));
                    else if (g_eventCameraFlags & ASF_USE_MOST_SIGNIFICANT_ROT_1)
                        (&g_eventCameraRotations[1])->y = MOTM_GetWorldYaw(owner);
                    else
                        (&g_eventCameraRotations[1])->y = MOTI_GetNodeYaw(0, MOTN_getMOTM(owner));
                } else {
                    CHAR_GetWorldRotation(owner, &g_eventCameraRotations[1]);
                }
            }
        }
    }
    {
    for (axis = 0; axis < 3; ++axis) {
        FcvSplineReader *reader = &(g_eventCameraEyeReaders[axis]);
        reader->keyCount = ((int32_t)(*cursor++));
        reader->times = ((float *)(cursor));
        cursor += reader->keyCount;
        reader->values = ((float *)(cursor));
        cursor += reader->keyCount;
        reader->slopes = ((float *)(cursor));
        cursor += reader->keyCount;
        reader->keyOffset = 0;
    }
    }
    {
    for (axis = 0; axis < 3; ++axis) {
        FcvSplineReader *reader = &(g_eventCameraTargetReaders[axis]);
        reader->keyCount = ((int32_t)(*cursor++));
        reader->times = ((float *)(cursor));
        cursor += reader->keyCount;
        reader->values = ((float *)(cursor));
        cursor += reader->keyCount;
        reader->slopes = ((float *)(cursor));
        cursor += reader->keyCount;
        reader->keyOffset = 0;
    }
    }
    if (g_eventCameraFlags & ASF_USE_ZANGLE_ANIMATION) {
        FcvSplineReader *reader = &(g_eventCameraRollReader);
        reader->keyCount = ((int32_t)(*cursor++));
        reader->times = ((float *)(cursor));
        cursor += reader->keyCount;
        reader->values = ((float *)(cursor));
        cursor += reader->keyCount;
        reader->slopes = ((float *)(cursor));
        cursor += reader->keyCount;
        reader->keyOffset = 0;
    }
    if (g_eventCameraFlags & ASF_USE_FOV_ANIMATION) {
        FcvSplineReader *reader = &(g_eventCameraFovReader);
        reader->keyCount = ((int32_t)(*cursor++));
        reader->times = ((float *)(cursor));
        cursor += reader->keyCount;
        reader->values = ((float *)(cursor));
        cursor += reader->keyCount;
        reader->slopes = ((float *)(cursor));
        reader->keyOffset = 0;
    }

    aseqApplyCamera(&eye, &target);
    g_eventCameraFrame = 0;
    {
    for (axis = 0; axis < 3; ++axis) {
        FcvSplineReader *targetReader;
        FcvSplineReader *eyeReader = &(g_eventCameraEyeReaders[axis]);
        if ((g_eventCameraFlags & ASF_USE_CURRENT_POSITION_1) || !eyeReader->keyCount)
            ((float *)(eyeReader->values))[0] = (&eye.x)[axis];
        eyeReader->segmentKeyCount = eyeReader->keyCount > 0 ? PrepareFcvSplineSegment(&(*eyeReader)) : 1;
        targetReader = &(g_eventCameraTargetReaders[axis]);
        if ((g_eventCameraFlags & ASF_USE_CURRENT_POSITION_2) || !targetReader->keyCount) {
            CAME_ResetTargetOrbit();
            ((float *)(targetReader->values))[0] = (&target.x)[axis];
        }
        targetReader->segmentKeyCount = targetReader->keyCount > 0 ? PrepareFcvSplineSegment(&(*targetReader)) : 1;
    }
    }
    {
    for (axis = 0; axis < 3; ++axis) {
        FcvSplineReader *targetReader;
        const FcvSplineReader *eyeReader = &(g_eventCameraEyeReaders[axis]);
        HermiteSpline_InterpolateFCVKey((&eye.x) + axis, 0.0f, eyeReader->segmentKeyCount, eyeReader->times + eyeReader->keyOffset,
            eyeReader->values + eyeReader->keyOffset, eyeReader->coefficients);
        targetReader = &(g_eventCameraTargetReaders[axis]);
        HermiteSpline_InterpolateFCVKey((&target.x) + axis, 0.0f, targetReader->segmentKeyCount, targetReader->times + targetReader->keyOffset,
            targetReader->values + targetReader->keyOffset, targetReader->coefficients);
    }
    }
    ApplySequenceFlags(&eye, &target);
    if (g_eventCameraFlags & ASF_USE_ZANGLE_ANIMATION) {
        float roll;
        FcvSplineReader *reader = &(g_eventCameraRollReader);
        if ((g_eventCameraFlags & ASF_USE_ZANGLE_MODIFIER) || !reader->keyCount)
            ((float *)(reader->values))[0] = ((float)(CAME_GetRollAngle())) / 182.04444f;
        reader->segmentKeyCount = reader->keyCount > 0 ? PrepareFcvSplineSegment(&(*reader)) : 1;

        HermiteSpline_InterpolateFCVKey(
            &roll, 0.0f, reader->segmentKeyCount, reader->times + reader->keyOffset, reader->values + reader->keyOffset, reader->coefficients);
        CAME_SetRollAngle(((uint16_t)(((int32_t)((roll * 8192.0f) / 45.0f)))));
    }
    if (g_eventCameraFlags & ASF_USE_FOV_ANIMATION) {
        FcvSplineReader *reader = &(g_eventCameraFovReader);
        if (g_eventCameraFlags & ASF_USE_CURRENT_PERSPECTIVE)
            ((float *)(reader->values))[0] = ((float)(CAME_GetFieldOfView())) / 182.04444f;
        if (reader->keyCount > 0) {
            reader->segmentKeyCount = PrepareFcvSplineSegment(&(*reader));
        } else {
            ((float *)(reader->values))[0] = ((float)(CAME_GetBaseFieldOfView())) / 182.04444f;
            reader->segmentKeyCount = 1;
        }
    }
    CAME_SetEyePosition(&eye);
    CAME_SetTargetPosition(&target);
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
    int32_t axis;
    const float time = ((float)(g_eventCameraFrame)) * kCameraSequenceFrameDuration;
    if (g_eventCameraFrame < 0x6fffffff)
        g_eventCameraFrame += 2;

    if (g_eventCameraSequenceActive) {
        g_eventCameraSequenceActive = 0;
        if (g_eventCameraFlags & ASF_USE_ZANGLE_ANIMATION) {
            if (Sequence_ReadFCVKey(&g_eventCameraRollReader, time, &value) > 0)
                g_eventCameraSequenceActive = 1;
            g_eventCameraHeldRoll = ((int32_t)((value * 8192.0f) / 45.0f)) & 0xffff;
            CAME_SetRollAngle(g_eventCameraHeldRoll);
        }
        if (g_eventCameraFlags & ASF_USE_FOV_ANIMATION) {
            if (Sequence_ReadFCVKey(&g_eventCameraFovReader, time, &value) > 0)
                g_eventCameraSequenceActive = 1;
            g_eventCameraHeldFieldOfView = ((int32_t)((value * 8192.0f) / 45.0f)) & 0xffff;
            if (value > 0.0f)
                CAME_SetFieldOfView(g_eventCameraHeldFieldOfView);
        }
        for (axis = 0; axis < 3; ++axis) {
            if (Sequence_ReadFCVKey(g_eventCameraEyeReaders + axis, time, (&eye.x) + axis) > 0)
                g_eventCameraSequenceActive = 1;
            if (Sequence_ReadFCVKey(g_eventCameraTargetReaders + axis, time, (&target.x) + axis) > 0)
                g_eventCameraSequenceActive = 1;
        }
        g_eventCameraHeldEye = eye;
        g_eventCameraHeldTarget = target;
    } else {
        if (g_eventCameraFlags & ASF_USE_ZANGLE_ANIMATION)
            CAME_SetRollAngle(g_eventCameraHeldRoll);
        if ((g_eventCameraFlags & ASF_USE_FOV_ANIMATION) && g_eventCameraHeldFieldOfView > 0)
            CAME_SetFieldOfView(g_eventCameraHeldFieldOfView);
        eye = g_eventCameraHeldEye;
        target = g_eventCameraHeldTarget;
    }
    ApplySequenceFlags(&eye, &target);
    if (g_animatedCameraCollisionCheck) {
        CAME_GetEyePosition(&previousEye);
        if (CAME_TestCameraPath(0.0009999999f, &previousEye, &eye)) {
            g_eventCameraSequenceActive = 0;
            return;
        }
    }
    CAME_SetEyePosition(&eye);
    CAME_SetTargetPosition(&target);
}

void ApplySequenceFlags(Vector3 *eye, Vector3 *target) {
    Vector2 direction;
    Vector3 anchor;
    const Vector3 *const position = &g_tmp_seqdata_pos;
    if (g_eventCameraFlags & ASF_SWAP_XZ_AND_ROT_Y_1) {
        float radius;
        CalculateFixedSinCos(((int32_t)(((-eye->y - 90.0f) * 8192.0f) / 45.0f)) & 0xffff, &direction);
        radius = eye->x;
        eye->x = direction.y * radius;
        eye->y = eye->z;
        eye->z = direction.x * radius;
    }
    if (g_eventCameraFlags & ASF_SWAP_XZ_AND_ROT_Y_2) {
        float radius;
        CalculateFixedSinCos(((int32_t)(((-target->y - 90.0f) * 8192.0f) / 45.0f)) & 0xffff, &direction);
        radius = target->x;
        target->x = direction.y * radius;
        target->y = target->z;
        target->z = direction.x * radius;
    }
    if ((g_eventCameraFlags & ASF_USE_OBJECT_POS_ROT_1) && !(g_eventCameraFlags & ASF_USE_ALT_ROT_LOGIC_1)) {
        Character *const owner = g_eventCameraEyeOwner;
        if (!owner) {
            g_eventCameraAnchors[0].x = position->x;
            g_eventCameraAnchors[0].z = position->z;
            if (!(g_eventCameraFlags & ASF_DISABLE_OBJECT_POS_Y_1))
                g_eventCameraAnchors[0].y = position->y;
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
            g_eventCameraAnchors[1].x = position->x;
            g_eventCameraAnchors[1].z = position->z;
            if (!(g_eventCameraFlags & ASF_DISABLE_OBJECT_POS_Y_2))
                g_eventCameraAnchors[1].y = position->y;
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

void AllocSPLI_ForCamera(int32_t frame) {
    int8_t axis;
    const int32_t state = CAME_GetAuthorGameState();
    if (state != 6 && state != 8)
        return;
    g_eventCameraFrame = 2 * (frame / 2);
    for (axis = 0; axis < 3; ++axis) {
        FcvSplineReader *const eye = &g_eventCameraEyeReaders[axis];
        SeekCameraSplineReader(g_eventCameraFrame, eye);
        SeekCameraSplineReader(g_eventCameraFrame, &g_eventCameraTargetReaders[axis]);
        eye->segmentKeyCount = PrepareFcvSplineSegment(eye);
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
    const float time = ((float)(frame)) * kCameraSequenceFrameDuration;
    int32_t key;
    key = reader->keyOffset = 0;
    for (; key < reader->keyCount - 1; ++key) {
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
    int32_t frame;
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
        Sequence_ReadFCVKey((FcvSplineReader *)((SHEN_BYTE *)g_eventCameraEyeReaders + (int8_t)(axis * sizeof(FcvSplineReader))), 0.0f, (&eyeOut->x) + axis);
        Sequence_ReadFCVKey((FcvSplineReader *)((SHEN_BYTE *)g_eventCameraTargetReaders + (int8_t)(axis * sizeof(FcvSplineReader))), 0.0f, (&targetOut->x) + axis);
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
            if (Sequence_ReadFCVKey((FcvSplineReader *)((SHEN_BYTE *)g_eventCameraEyeReaders + (int8_t)(axis * sizeof(FcvSplineReader))), time, (&eyeOut->x) + axis) > 0)
                pending = 1;
            if (Sequence_ReadFCVKey((FcvSplineReader *)((SHEN_BYTE *)g_eventCameraTargetReaders + (int8_t)(axis * sizeof(FcvSplineReader))), time, (&targetOut->x) + axis) > 0)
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
