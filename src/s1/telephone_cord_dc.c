#include "shenmue_dc.h"
#include "s1/telephone_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <string.h>
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_JP)
#include "s1/initialization_dc.h"
#endif

void Vector3_AddInPlace(Vector3 *value, const Vector3 *addend);
void Vector3_Difference(Vector3 *out, const Vector3 *first, const Vector3 *second);
void Vector3_OuterProduct(const Vector3 *first, const Vector3 *second, Vector3 *out);
float Vector3_InnerProduct(const Vector3 *first, const Vector3 *second);
void Vector3_ScaleInto(Vector3 *out, const Vector3 *value, float scale);

void TELM_InitializeCord(TelephoneUiData *work, void *model, int32_t segments, float length) {
    memset(work, 0, sizeof(*work));
    work->segmentCount = segments;
    work->cordBinding = model;
    work->segmentLength = length;
    work->midpointBias.y = 100.0f;
}

void TELM_UpdateCord(TelephoneUiData *work, const Vector3 *receiver, const Vector3 *character) {
    work->receiverRotatedPosition.x = receiver->x;
    work->receiverRotatedPosition.y = receiver->y;
    work->receiverRotatedPosition.z = receiver->z;
    work->characterRotatedPosition.x = character->x;
    work->characterRotatedPosition.y = character->y;
    work->characterRotatedPosition.z = character->z;
}

void TELM_DrawCordSegments(TelephoneUiData *work) {
    Matrix4x4 frame;
    Matrix4x4 arc;
    Vector3 point;
    Vector3 along;
    Vector3 up;
#if !defined(SHENMUE_S1_SHC)
    Vector3 down;
#endif
    Vector3 side;
    Vector3 midpoint;
    Vector3 difference;
    float halfCosine;
    float length;
    float shortLength;
    int32_t halfAngle;
    float distance;
    int32_t index;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
    if (!work->cordBinding)
        return;
    Vector3_LinearCombine(&work->characterRotatedPosition, &work->receiverRotatedPosition, &midpoint, 0.5f, 0.5f);
#if defined(SHENMUE_S1_SHC)
    Vector3_Difference(&along, &work->characterRotatedPosition, &work->receiverRotatedPosition);
    up.x = 0.0f;
    up.y = -1.0f;
    up.z = 0.0f;
    Vector3_OuterProduct(&along, &up, &side);
    Vector3_OuterProduct(&side, &along, &up);
#else

    along.x = work->characterRotatedPosition.x - work->receiverRotatedPosition.x;
    along.y = work->characterRotatedPosition.y - work->receiverRotatedPosition.y;
    along.z = work->characterRotatedPosition.z - work->receiverRotatedPosition.z;
    down.x = 0.0f;
    down.y = -1.0f;
    down.z = 0.0f;
    side.x = along.y * down.z - along.z * down.y;
    side.y = along.z * down.x - along.x * down.z;
    side.z = along.x * down.y - along.y * down.x;
    up.x = side.y * along.z - side.z * along.y;
    up.y = side.z * along.x - side.x * along.z;
    up.z = side.x * along.y - side.y * along.x;
#endif
    length = CalculateDistanceBetweenPoints(&work->characterRotatedPosition, &work->receiverRotatedPosition);
    shortLength = 0.19999999f;
    if (length < shortLength) {
        const float root = SHEN_SQRT(24.0f - length * 120.0f);
        work->arcRadius = shortLength / root;
        work->arcAngle = ((int32_t)(root * 10430.378f)) & 0xffff;
        halfAngle = work->arcAngle / 2;
        halfCosine = CalculateFixedCosine(halfAngle);
    } else {
        float degrees = -(length / (((float)(work->segmentCount)) * work->segmentLength * 8.0f) * 80.0f) + 85.0f;
        if (degrees > 85.0f)
            degrees = 85.0f;
        else if (degrees < 5.0f)
            degrees = 5.0f;
        work->arcAngle = ((int32_t)(degrees * 8192.0f / 45.0f)) & 0xffff;
        halfAngle = work->arcAngle / 2;
        work->arcRadius = length / (CalculateFixedSine(halfAngle) * 2.0f);
        halfCosine = CalculateFixedCosine(halfAngle);
    }
    work->arcOffset = -(work->arcRadius * halfCosine);
    Vector3_NormalizeInPlace(&along);
    Vector3_NormalizeInPlace(&up);
    Vector3_NormalizeInPlace(&side);
    Vector3_Difference(&difference, &midpoint, &work->previousMidpoint);
    Vector3_AddInPlace(&difference, &work->midpointBias);
    work->swayAccumulator += Vector3_InnerProduct(&side, &difference);
    work->swayAccumulator *= 1.0f;
    Vector3_ScaleInto(&difference, &side, work->swayAccumulator);
    Vector3_AddInPlace(&work->previousMidpoint, &difference);
    work->previousMidpoint = midpoint;

#if defined(SHENMUE_S1_SHC)
    frame.rows[0].x = along.x;
    frame.rows[1].x = up.x;
    frame.rows[2].x = side.x;
    frame.rows[0].y = along.y;
    frame.rows[1].y = up.y;
    frame.rows[2].y = side.y;
    frame.rows[0].z = along.z;
    frame.rows[1].z = up.z;
    frame.rows[2].z = side.z;
#else
    frame.rows[0].x = along.x;
    frame.rows[0].y = up.x;
    frame.rows[0].z = side.x;
    frame.rows[1].x = along.y;
    frame.rows[1].y = up.y;
    frame.rows[1].z = side.y;
    frame.rows[2].x = along.z;
    frame.rows[2].y = up.z;
    frame.rows[2].z = side.z;
#endif
    frame.rows[0].w = 0.0f;
    frame.rows[1].w = 0.0f;
    frame.rows[2].w = 0.0f;
    frame.rows[3].w = 1.0f;
    frame.rows[3].x = work->previousMidpoint.x;
    frame.rows[3].y = work->previousMidpoint.y;
    frame.rows[3].z = work->previousMidpoint.z;

    PushUnitMatrix();
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_preTranslate(0.0f, work->arcRadius, 0.0f);
#else
    njTranslate(nullptr, 0.0f, work->arcRadius, 0.0f);
#endif

    GetMatrix(&arc);
    LoadMatrix(&frame);
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_preTranslate(0.0f, work->arcOffset, 0.0f);
#else
    njTranslate(nullptr, 0.0f, work->arcOffset, 0.0f);
#endif
    GetMatrix(&frame);
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_RotateAroundZ_Wrapper(-work->arcAngle / 2 + work->arcAngle / work->segmentCount);
#else
    Matrix4x4_RotateAroundZ_Wrapper((uint16_t)(work->arcAngle / work->segmentCount - work->arcAngle / 2));
#endif
    Matrix4x4_Multiply(&arc);

    GetTranslation(&point);
    distance = CalculateDistanceBetweenPoints(&point, &work->characterRotatedPosition);
    if (distance > work->segmentLength) {
        distance /= work->segmentLength;
        LoadMatrix(&arc);
        Matrix4x4_Scale(distance, 1.0f, 1.0f);
        GetMatrix(&arc);
    }
    GetPreviousMatrix(nullptr);
    Matrix4x4_Multiply(&frame);
    Matrix4x4_Push(nullptr);
    for (index = 0; index < work->segmentCount; ++index) {
#if defined(SHENMUE_S1_SHC)
        Matrix4x4_RotateAroundZ_Wrapper(-work->arcAngle / 2 + work->arcAngle * index / work->segmentCount);
#else
        Matrix4x4_RotateAroundZ_Wrapper((uint16_t)(work->arcAngle * index / work->segmentCount - work->arcAngle / 2));
#endif
        Matrix4x4_Multiply(&arc);
        DrawBuiltInModel(work->cordBinding);
        GetPreviousMatrix(nullptr);
    }
    Matrix4x4_Pop(1);
    Matrix4x4_Pop(1);
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/task/came_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/cpam_dc.inc"
#endif

#endif
