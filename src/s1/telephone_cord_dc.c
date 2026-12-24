#include "shenmue_dc.h"
#include "s1/telephone_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

void TELM_UpdateCord(TelephoneUiData *work, const Vector3 *receiver, const Vector3 *character) {
    work->receiverRotatedPosition = *receiver;
    work->characterRotatedPosition = *character;
}

void TELM_DrawCordSegments(TelephoneUiData *work) {
    Vector3 difference;
    Vector3 *receiver;
    Vector3 *character;
    Vector3 along;
    Vector3 down;
    Vector3 side;
    Vector3 up;
    float length;
    float shortLength;
    Matrix4x4 arc;
    Matrix4x4 frame;
    Vector3 midpoint;
    Vector3 point;
    Vector3 delta;
    float distance;
    int32_t index;
    if (!work->cordBinding)
        return;
    receiver = &(work->receiverRotatedPosition);
    character = &(work->characterRotatedPosition);
    midpoint.x = SHEN_FMA(receiver->x, 0.5f, character->x * 0.5f);
    midpoint.y = SHEN_FMA(receiver->y, 0.5f, character->y * 0.5f);
    midpoint.z = SHEN_FMA(receiver->z, 0.5f, character->z * 0.5f);
    along.x = character->x - receiver->x;
    along.y = character->y - receiver->y;
    along.z = character->z - receiver->z;
    down.x = 0.0f;
    down.y = -1.0f;
    down.z = 0.0f;
    side.x = along.y * down.z - along.z * down.y;
    side.y = along.z * down.x - along.x * down.z;
    side.z = along.x * down.y - along.y * down.x;
    up.x = side.y * along.z - side.z * along.y;
    up.y = side.z * along.x - side.x * along.z;
    up.z = side.x * along.y - side.y * along.x;
    length = njScalor(&along);
    shortLength = 0.19999999f;
    if (length < shortLength) {
        const float root = SHEN_SQRT(24.0f - length * 120.0f);
        work->arcAngle = ((int32_t)(root * 10430.378f)) & 0xffff;
        work->arcRadius = shortLength / root;
    } else {
        float degrees = -(length / (((float)(work->segmentCount)) * work->segmentLength * 8.0f) * 80.0f) + 85.0f;
        if (degrees > 85.0f)
            degrees = 85.0f;
        else if (degrees < 5.0f)
            degrees = 5.0f;
        work->arcAngle = ((int32_t)(degrees * 8192.0f / 45.0f)) & 0xffff;
        work->arcRadius = length / (CalculateFixedSine(work->arcAngle / 2) * 2.0f);
    }
    work->arcOffset = -(work->arcRadius * CalculateFixedCosine(work->arcAngle / 2));
    njUnitVector(&along);
    njUnitVector(&up);
    njUnitVector(&side);
    difference.x = (midpoint.x - work->previousMidpoint.x) + work->midpointBias.x;
    difference.y = (midpoint.y - work->previousMidpoint.y) + work->midpointBias.y;
    difference.z = (midpoint.z - work->previousMidpoint.z) + work->midpointBias.z;
    work->swayAccumulator = (work->swayAccumulator + njInnerProduct(&side, &difference)) * 1.0f;
    difference.x = side.x * work->swayAccumulator;
    difference.y = side.y * work->swayAccumulator;
    difference.z = side.z * work->swayAccumulator;
    work->previousMidpoint.x += difference.x;
    work->previousMidpoint.y += difference.y;
    work->previousMidpoint.z += difference.z;
    work->previousMidpoint = midpoint;
    frame.rows[0].x = along.x;
    frame.rows[0].y = up.x;
    frame.rows[0].z = side.x;
    frame.rows[0].w = 0.0f;
    frame.rows[1].x = along.y;
    frame.rows[1].y = up.y;
    frame.rows[1].z = side.y;
    frame.rows[1].w = 0.0f;
    frame.rows[2].x = along.z;
    frame.rows[2].y = up.z;
    frame.rows[2].z = side.z;
    frame.rows[2].w = 0.0f;
    frame.rows[3].x = work->previousMidpoint.x;
    frame.rows[3].y = work->previousMidpoint.y;
    frame.rows[3].z = work->previousMidpoint.z;
    frame.rows[3].w = 1.0f;
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    njTranslate(nullptr, 0.0f, work->arcRadius, 0.0f);

    GetMatrix(&arc);
    LoadMatrix(&frame);
    njTranslate(nullptr, 0.0f, work->arcOffset, 0.0f);
    GetMatrix(&frame);
    Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(work->arcAngle / work->segmentCount - work->arcAngle / 2)));
    Matrix4x4_Multiply(&arc);

    GetTranslation(&point);
    delta.x = point.x - character->x;
    delta.y = point.y - character->y;
    delta.z = point.z - character->z;
    distance = njScalor(&delta);
    if (distance > work->segmentLength) {
        const float stretch = distance / work->segmentLength;
        LoadMatrix(&arc);
        Matrix4x4_Scale(stretch, 1.0f, 1.0f);
        GetMatrix(&arc);
    }
    LoadMatrix(g_matrixStack.top.stack - 1);
    Matrix4x4_Multiply(&frame);
    Matrix4x4_Push(nullptr);
    for (index = 0; index < work->segmentCount; ++index) {
        Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(work->arcAngle * index / work->segmentCount - work->arcAngle / 2)));
        Matrix4x4_Multiply(&arc);
        DrawBuiltInModel(work->cordBinding);
        LoadMatrix(g_matrixStack.top.stack - 1);
    }
    Matrix4x4_Pop(1);
    Matrix4x4_Pop(1);
}

#endif
