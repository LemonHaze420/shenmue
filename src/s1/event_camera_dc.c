#include "shenmue_dc.h"
#include "s1/event_camera_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/ctrl_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/char_dc.h"
#include "s1/player_control_dc.h"
#include "s1/motion_dc.h"
#include "s1/collision_dc.h"
#include "s1/debug_print_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <stdio.h>

void *g_externalEventCameraFile = nullptr;
int32_t g_aseq_do_coli_check = 0;
int32_t g_eventCameraSequenceId = 0;
uint32_t *g_eventCameraSequenceData = nullptr;
uint32_t g_eventCameraFlags = 0;
FcvSplineReader g_eventCameraEyeReaders[3] = {0};
FcvSplineReader g_eventCameraTargetReaders[3] = {0};
FcvSplineReader g_eventCameraRollReader = SHEN_ZERO;
FcvSplineReader g_eventCameraFovReader = SHEN_ZERO;
float g_eventCameraEyeCoefficients[3][kCameraSequenceCoefficientCount] = {0};
float g_eventCameraTargetCoefficients[3][kCameraSequenceCoefficientCount] = {0};
float g_eventCameraRollCoefficients[kCameraSequenceCoefficientCount] = {0};
float g_eventCameraFovCoefficients[kCameraSequenceCoefficientCount] = {0};
Character *g_eventCameraEyeOwner = nullptr;
Character *g_eventCameraTargetOwner = nullptr;
Vector3 g_eventCameraAnchors[2] = SHEN_ZERO;
Vector3i g_eventCameraRotations[2] = SHEN_ZERO;
int32_t g_eventCameraDebug = 0;

void ASEQ_TransformCoordinates(Vector3 *output, float x, float y, float z) {
    Vector3 input = {0};
    input.x = x;
    input.y = y;
    input.z = z;
    njCalcPoint(nullptr, &input, output);
}

void aseqApplyCamera(Vector3 *eye, Vector3 *target) {
    CAME_GetEyePosition(eye);
    CAME_GetTargetPosition(target);
    if (g_eventCameraFlags & ASF_USE_OBJECT_POS_ROT_1) {
        if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_1) {
            UnitCurrentMatrix();
            Matrix4x4_RotateAroundZ_Wrapper(-g_eventCameraRotations[0].z);
            Matrix4x4_RotateAroundY_Wrapper(-g_eventCameraRotations[0].y);
            Matrix4x4_RotateAroundX_Wrapper(-g_eventCameraRotations[0].x);
            Matrix4x4_preTranslate(-g_eventCameraAnchors[0].x, -g_eventCameraAnchors[0].y, -g_eventCameraAnchors[0].z);
        } else {
            UnitCurrentMatrix();
            Matrix4x4_preTranslate(-g_eventCameraAnchors[0].x, -g_eventCameraAnchors[0].y, -g_eventCameraAnchors[0].z);
        }
        ASEQ_TransformCoordinates(eye, eye->x, eye->y, eye->z);
    }
    if (g_eventCameraFlags & ASF_SWAP_XZ_AND_ROT_Y_1) {
        const float radius = CalculatePlanarMagnitude(eye->x, eye->z);
        const float degrees = ((float)((int16_t)(-ArcTan2Fixed(eye->z, eye->x) - 0x4000))) / kCameraSequenceFixedPerDegree;
        eye->z = eye->y;
        eye->x = radius;
        eye->y = degrees;
    }
    if (g_eventCameraFlags & ASF_USE_OBJECT_POS_ROT_2) {
        if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_2) {
            UnitCurrentMatrix();
            Matrix4x4_RotateAroundZ_Wrapper(-g_eventCameraRotations[1].z);
            Matrix4x4_RotateAroundY_Wrapper(-g_eventCameraRotations[1].y);
            Matrix4x4_RotateAroundX_Wrapper(-g_eventCameraRotations[1].x);
            Matrix4x4_preTranslate(-g_eventCameraAnchors[1].x, -g_eventCameraAnchors[1].y, -g_eventCameraAnchors[1].z);
        } else {
            UnitCurrentMatrix();
            Matrix4x4_preTranslate(-g_eventCameraAnchors[1].x, -g_eventCameraAnchors[1].y, -g_eventCameraAnchors[1].z);
        }
        ASEQ_TransformCoordinates(target, target->x, target->y, target->z);
    }
    if (g_eventCameraFlags & ASF_SWAP_XZ_AND_ROT_Y_2) {
        const float radius = CalculatePlanarMagnitude(target->x, target->z);
        const float degrees = ((float)((int16_t)(-ArcTan2Fixed(target->z, target->x) - 0x4000))) / kCameraSequenceFixedPerDegree;
        target->z = target->y;
        target->x = radius;
        target->y = degrees;
    }
}

void ApplySequenceFlags(Vector3 *eye, Vector3 *target) {
    Vector2 direction;
    Vector3 anchor;
    Vector3 *destination;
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
        destination = &g_eventCameraAnchors[0];
        if (!owner) {
            if (g_eventCameraFlags & ASF_DISABLE_OBJECT_POS_Y_1) {
                destination->x = g_tmp_seqdata_pos.x;
                destination->z = g_tmp_seqdata_pos.z;
            } else {
                *destination = g_tmp_seqdata_pos;
            }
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
            destination = &g_eventCameraAnchors[0];
            if (g_eventCameraFlags & ASF_DISABLE_OBJECT_POS_Y_1) {
                destination->x = anchor.x;
                destination->z = anchor.z;
            } else {
                *destination = anchor;
            }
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
        destination = &g_eventCameraAnchors[1];
        if (!owner) {
            if (g_eventCameraFlags & ASF_DISABLE_OBJECT_POS_Y_2) {
                destination->x = g_tmp_seqdata_pos.x;
                destination->z = g_tmp_seqdata_pos.z;
            } else {
                *destination = g_tmp_seqdata_pos;
            }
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
            destination = &g_eventCameraAnchors[1];
            if (g_eventCameraFlags & ASF_DISABLE_OBJECT_POS_Y_2) {
                destination->x = anchor.x;
                destination->z = anchor.z;
            } else {
                *destination = anchor;
            }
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
            Matrix4x4_RotateAroundX_Wrapper(g_eventCameraRotations[0].x);
            Matrix4x4_RotateAroundY_Wrapper(g_eventCameraRotations[0].y);
            Matrix4x4_RotateAroundZ_Wrapper(g_eventCameraRotations[0].z);
        }
        Matrix4x4_TransformPoint(eye, eye);
        Matrix4x4_Pop(1);
    }
    if (g_eventCameraFlags & ASF_USE_OBJECT_POS_ROT_2) {
        PushUnitMatrix();
        TranslateVector(&g_eventCameraAnchors[1]);
        if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_2) {
            Matrix4x4_RotateAroundX_Wrapper(g_eventCameraRotations[1].x);
            Matrix4x4_RotateAroundY_Wrapper(g_eventCameraRotations[1].y);
            Matrix4x4_RotateAroundZ_Wrapper(g_eventCameraRotations[1].z);
        }
        Matrix4x4_TransformPoint(target, target);
        Matrix4x4_Pop(1);
    }
}

int32_t ASEQ_GetPlayer(Character **character) {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    *character = control->ryo;
    return *character ? 1 : 0;
}

#if SHENMUE_IS_DEMO
void authClearMapControlTask() {
    g_mapControlTask = 0;
}
#endif

void authUpdate(int32_t index, Character *eyeOwner, Character *targetOwner) {
    Character *player;
    g_eventCameraSequenceId = index;
    g_eventCameraEyeOwner = eyeOwner;
    g_eventCameraTargetOwner = targetOwner;
    g_eventCameraSequenceData = ((uint32_t *)(FindEventCameraSequence(index)));

    ASEQ_GetPlayer(&player);
    if (player)
        navRequestSpecialControl(0);
    InitializeAuthCameraSequence();
}

void StartAnimatedCamera(void *chunk, Character *eyeOwner, Character *targetOwner) {
    g_eventCameraSequenceId = 0;
    g_eventCameraEyeOwner = eyeOwner;
    g_eventCameraTargetOwner = targetOwner;
    g_eventCameraSequenceData = ((uint32_t *)(chunk));
    InitializeAuthCameraSequence();
}

void InitializeAuthCameraSequence() {
    uint32_t *cursor;
    int32_t axis;
    float eyeMode;
    float targetMode;
    Vector3 eye;
    Vector3 target;
    Matrix4x4_Push(nullptr);
    g_eventCameraFlags = *g_eventCameraSequenceData;
    cursor = g_eventCameraSequenceData + 1;
    for (axis = 0; axis < 3; ++axis) {
        g_eventCameraEyeReaders[axis].coefficients = g_eventCameraEyeCoefficients[axis];
        g_eventCameraTargetReaders[axis].coefficients = g_eventCameraTargetCoefficients[axis];
    }
    g_eventCameraRollReader.coefficients = g_eventCameraRollCoefficients;
    g_eventCameraFovReader.coefficients = g_eventCameraFovCoefficients;
    g_eventCameraFovCoefficients[0] = 0.0f;
    g_eventCameraRollCoefficients[0] = 0.0f;
    eyeMode = (g_eventCameraFlags & ASF_UNIT_COEFFICIENT_1) ? 1.0f : 0.0f;
    g_eventCameraEyeCoefficients[2][0] = eyeMode;
    g_eventCameraEyeCoefficients[1][0] = eyeMode;
    g_eventCameraEyeCoefficients[0][0] = eyeMode;
    targetMode = (g_eventCameraFlags & ASF_UNIT_COEFFICIENT_2) ? 1.0f : 0.0f;
    g_eventCameraTargetCoefficients[2][0] = targetMode;
    g_eventCameraTargetCoefficients[1][0] = targetMode;
    g_eventCameraTargetCoefficients[0][0] = targetMode;
    if (g_eventCameraFlags & ASF_USE_OBJECT_POS_ROT_1) {
        Character *const owner = g_eventCameraEyeOwner;
        if (!owner) {
            g_eventCameraAnchors[0] = g_tmp_seqdata_pos;
            if (g_eventCameraFlags & ASF_INVERT_OBJECT_ROT_1)
                {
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
                if (!MOTM_HasComponent(owner)) {
                    CHAR_GetWorldRotation(owner, &g_eventCameraRotations[0]);
                } else {
                    g_eventCameraRotations[0].z = 0;
                    g_eventCameraRotations[0].x = 0;
                    if (g_eventCameraFlags & ASF_USE_OBJECT_EULER_ROT_1)
                        g_eventCameraRotations[0].y = MOTI_GetNodeYaw(5, MOTN_getMOTM(owner));
                    else if (g_eventCameraFlags & ASF_USE_MOST_SIGNIFICANT_ROT_1)
                        g_eventCameraRotations[0].y = MOTM_GetWorldYaw(owner);
                    else
                        g_eventCameraRotations[0].y = MOTI_GetNodeYaw(0, MOTN_getMOTM(owner));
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
                if (!MOTM_HasComponent(owner)) {
                    CHAR_GetWorldRotation(owner, &g_eventCameraRotations[1]);
                } else {
                    g_eventCameraRotations[1].z = 0;
                    g_eventCameraRotations[1].x = 0;
                    if (g_eventCameraFlags & ASF_USE_OBJECT_EULER_ROT_1)
                        g_eventCameraRotations[1].y = MOTI_GetNodeYaw(5, MOTN_getMOTM(owner));
                    else if (g_eventCameraFlags & ASF_USE_MOST_SIGNIFICANT_ROT_1)
                        g_eventCameraRotations[1].y = MOTM_GetWorldYaw(owner);
                    else
                        g_eventCameraRotations[1].y = MOTI_GetNodeYaw(0, MOTN_getMOTM(owner));
                }
            }
        }
    }
    { int32_t axis = 0;
for (; axis < 3; ++axis) {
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
    { int32_t axis = 0;
for (; axis < 3; ++axis) {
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
    { int32_t axis = 0;
for (; axis < 3; ++axis) {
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
    { int32_t axis = 0;
for (; axis < 3; ++axis) {
        FcvSplineReader *targetReader;
        const FcvSplineReader *eyeReader = &(g_eventCameraEyeReaders[axis]);
        HermiteSpline_InterpolateFCVKey((&eye.x) + axis, ((float)(g_eventCameraFrame)) / 60.0f, eyeReader->segmentKeyCount,
            eyeReader->times + eyeReader->keyOffset, eyeReader->values + eyeReader->keyOffset, eyeReader->coefficients);
        targetReader = &(g_eventCameraTargetReaders[axis]);
        HermiteSpline_InterpolateFCVKey((&target.x) + axis, ((float)(g_eventCameraFrame)) / 60.0f, targetReader->segmentKeyCount,
            targetReader->times + targetReader->keyOffset, targetReader->values + targetReader->keyOffset, targetReader->coefficients);
    }
}
    ApplySequenceFlags(&eye, &target);
    if (g_eventCameraFlags & ASF_USE_ZANGLE_ANIMATION) {
        float roll;
        FcvSplineReader *reader = &(g_eventCameraRollReader);
        if ((g_eventCameraFlags & ASF_USE_ZANGLE_MODIFIER) || !reader->keyCount)
            ((float *)(reader->values))[0] = ((float)(CAME_GetRollAngle())) / kCameraSequenceFixedPerDegree;
        reader->segmentKeyCount = reader->keyCount > 0 ? PrepareFcvSplineSegment(&(*reader)) : 1;

        HermiteSpline_InterpolateFCVKey(&roll, ((float)(g_eventCameraFrame)) / 60.0f, reader->segmentKeyCount, reader->times + reader->keyOffset,
            reader->values + reader->keyOffset, reader->coefficients);
        CAME_SetRollAngle(((uint16_t)(((int32_t)((roll * 8192.0f) / 45.0f)))));
    }
    if (g_eventCameraFlags & ASF_USE_FOV_ANIMATION) {
        FcvSplineReader *reader = &(g_eventCameraFovReader);
        if (g_eventCameraFlags & ASF_USE_CURRENT_PERSPECTIVE)
            ((float *)(reader->values))[0] = ((float)(CAME_GetFieldOfView())) / kCameraSequenceFixedPerDegree;
        if (reader->keyCount > 0) {
            reader->segmentKeyCount = PrepareFcvSplineSegment(&(*reader));
        } else {
            ((float *)(reader->values))[0] = ((float)(CAME_GetBaseFieldOfView())) / kCameraSequenceFixedPerDegree;
            reader->segmentKeyCount = 1;
        }
    }
    CAME_SetEyePosition(&eye);
    CAME_SetTargetPosition(&target);
    g_eventCameraSequenceActive = 1;
    Matrix4x4_Pop(1);
}

void SeekCameraSplineReader(int32_t frame, FcvSplineReader *reader) {
    float time;
    int32_t key;
    reader->keyOffset = 0;
    time = ((float)(frame)) / 60.0f;
    for (key = 0; key < reader->keyCount - 1; ++key) {
        if (reader->times[key] > time)
            return;
        if (reader->times[key] == reader->times[key + 1])
            reader->keyOffset = key + 1;
    }
}

void AllocSPLI_ForCamera(int32_t frame) {
    int32_t axis;
    const int32_t author = CAME_GetAuthorGameState();
    if (author != 6 && author != 8)
        return;
    g_eventCameraFrame = 2 * (frame / 2);
    for (axis = 0; axis < 3; ++axis) {
        FcvSplineReader *const eye = g_eventCameraEyeReaders + axis;
        FcvSplineReader *const target = g_eventCameraTargetReaders + axis;
        SeekCameraSplineReader(g_eventCameraFrame, eye);
        SeekCameraSplineReader(g_eventCameraFrame, target);
        eye->segmentKeyCount = PrepareFcvSplineSegment(eye);
        target->segmentKeyCount = PrepareFcvSplineSegment(target);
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

void ReadCameraSequenceKeyframes() {
    Vector3 eye;
    Vector3 target;
    int32_t eyeResults[3];
    int32_t targetResults[3];
    int32_t axis;
    int32_t rollResult;
    float value;
    int32_t fovResult;
    PushUnitMatrix();

    for (axis = 0; axis <= 2; ++axis) {
        eyeResults[axis] = Sequence_ReadFCVKey(g_eventCameraEyeReaders + axis, ((float)(g_eventCameraFrame)) / 60.0f, (&eye.x) + axis);
        targetResults[axis] = Sequence_ReadFCVKey(g_eventCameraTargetReaders + axis, ((float)(g_eventCameraFrame)) / 60.0f, (&target.x) + axis);
    }
    ApplySequenceFlags(&eye, &target);
    if (g_aseq_do_coli_check) {
        Vector3 previousEye;
        CollisionQuery query;
        COLS_SelectCharacterMapQuery(CAME_GetEyeNode());

        CAME_GetEyePosition(&previousEye);

        query.mode = CQ_Capsule;
        {
    query.shape.line.end.x = previousEye.x;
    query.shape.line.end.y = previousEye.z;
}
        {
    query.shape.line.start.x = eye.x;
    query.shape.line.start.y = eye.z;
}
        query.shape.line.width = 0.0009999999f;
        if (((int8_t)(ExecuteMathFnWrapper(((const CollisionLineQuery *)(&query)), nullptr)))) {
            g_eventCameraSequenceActive = 0;
            Matrix4x4_Pop(1);
            return;
        }
    }
    rollResult = -1;

    if (g_eventCameraFlags & ASF_USE_ZANGLE_ANIMATION) {
        rollResult = Sequence_ReadFCVKey(&g_eventCameraRollReader, ((float)(g_eventCameraFrame)) / 60.0f, &value);
        CAME_SetRollAngle(((uint16_t)(((int32_t)((value * 8192.0f) / 45.0f)))));
    }
    fovResult = -1;
    if (g_eventCameraFlags & ASF_USE_FOV_ANIMATION) {
        fovResult = Sequence_ReadFCVKey(&g_eventCameraFovReader, ((float)(g_eventCameraFrame)) / 60.0f, &value);
        if ((((int32_t)((value * 8192.0f) / 45.0f)) & 0xffff) > 0) {
            CAME_SetFieldOfView(((uint16_t)(((int32_t)((value * 8192.0f) / 45.0f)))));
        } else {
            set_debug_text_position(0, 8);
            DrawText_Debug("check perspectivedata of motion-data\n");
            DrawText_Debug("or please call maehara.\n");
        }
    }
    CAME_SetEyePosition(&eye);
    CAME_SetTargetPosition(&target);
    if (g_eventCameraDebug) {
        set_debug_text_position(0, 3);
        DrawText_Debug("int %3.2f %3.2f %3.2f \n", target.x, target.y, target.z);
    }
    g_eventCameraFrame += 2;
    if (rollResult > 0 || fovResult > 0) {
        g_eventCameraSequenceActive = 1;
    } else {
        g_eventCameraSequenceActive = 0;
        {
        for (axis = 0; axis < 3; ++axis) {
            if (eyeResults[axis] > 0 || targetResults[axis] > 0) {
                g_eventCameraSequenceActive = 1;
                break;
            }
        }
}
    }
    Matrix4x4_Pop(1);
}

void ASEQ_SetCollisionCheck(int32_t enabled) {
    g_aseq_do_coli_check = enabled;
}

int32_t ASEQ_GetCollisionCheck() {
    return g_aseq_do_coli_check;
}

void ResetEventCameraFile() {
    g_externalEventCameraFile = nullptr;
}

void *FindEventCameraSequence(int32_t index) {
    char name[16];
    void *entries;
    if (index < 10000) {
        const MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SHEN_BYTE *const chunk = MAPINFO_FindNativeChunk(&MAPINFO_ECAM, control->mapInfo);
        if (!chunk)
            return nullptr;
        entries = chunk + 8;
    } else {
        if (!g_externalEventCameraFile)
            return nullptr;
        index -= 10000;
        entries = g_externalEventCameraFile;
    }

    sprintf(name, "%04d", index);
    {
SHEN_BYTE *const chunk = MAPINFO_FindNativeChunk(((const shen_name *)(name)), entries);
    return chunk ? chunk + 8 : nullptr;

}
}

#endif
