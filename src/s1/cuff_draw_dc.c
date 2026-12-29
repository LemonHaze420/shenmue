#include "s1/cuff_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "shenmue_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <mathf.h>
#include <string.h>

extern const Vector3 kTejoTrackedLift;

void Vector3_AddInPlace(Vector3 *value, const Vector3 *addend);
void Vector3_Difference(Vector3 *out, const Vector3 *first, const Vector3 *second);
void Vector3_OuterProduct(const Vector3 *first, const Vector3 *second, Vector3 *out);
float Vector3_Distance(const Vector3 *first, const Vector3 *second);
float Vector3_InnerProduct(const Vector3 *first, const Vector3 *second);
void Vector3_ScaleInto(Vector3 *out, const Vector3 *value, float scale);

void TEJO_CalculateCurve(float distance, TejoCurve *curve) {
    if (distance < 0.11f) {
        const float root = SHEN_SQRT(24.0f - distance * 218.18181f);
        curve->angle = ((int32_t)(root * 10430.378f)) & 0xffff;
        curve->radius = 0.11f / root;
        curve->height = -(curve->radius * CalculateFixedCosine(curve->angle / 2));
    } else {
        int32_t angle = 12743;
        const float radius = distance / (SinFixed(6371) * 2.0f);
        const float height = -(radius * CosFixed(6371));
        curve->angle = angle;
        curve->radius = radius;
        curve->height = height;
    }
}

void TEJO_BuildSegmentTransform(const Vector3 *first, const Vector3 *second, Matrix4x4 *matrix) {
    Vector3 direction;
    Vector3 orthogonal;
    Vector3 axis;
    Vector3 midpoint;
    Vector3 offset;
    Vector3_LinearCombine(first, second, &midpoint, 0.5f, 0.5f);
    Vector3_Difference(&direction, first, second);
    Vector3_Difference(&orthogonal, &midpoint, &g_tejoTrackedPosition);
    Vector3_OuterProduct(&direction, &orthogonal, &axis);
    Vector3_OuterProduct(&axis, &direction, &orthogonal);
    TEJO_CalculateCurve(Vector3_Distance(first, second), &g_tejoCurve);
    Vector3_NormalizeInPlace(&direction);
    Vector3_NormalizeInPlace(&orthogonal);
    Vector3_NormalizeInPlace(&axis);
    Vector3_Difference(&offset, &midpoint, &g_tejoTrackedPosition);
    Vector3_AddInPlace(&offset, &kTejoTrackedLift);
    g_tejoAccumulatedOffset += Vector3_InnerProduct(&axis, &offset);
    g_tejoAccumulatedOffset *= 1.0f;
    Vector3_ScaleInto(&offset, &axis, g_tejoAccumulatedOffset);
    Vector3_AddInPlace(&g_tejoTrackedPosition, &offset);
    g_tejoMidpoint = midpoint;
    matrix->rows[0].x = direction.x;
    matrix->rows[1].x = orthogonal.x;
    matrix->rows[2].x = axis.x;
    matrix->rows[0].y = direction.y;
    matrix->rows[1].y = orthogonal.y;
    matrix->rows[2].y = axis.y;
    matrix->rows[0].z = direction.z;
    matrix->rows[1].z = orthogonal.z;
    matrix->rows[2].z = axis.z;
    matrix->rows[0].w = 0.0f;
    matrix->rows[1].w = 0.0f;
    matrix->rows[2].w = 0.0f;
    matrix->rows[3].w = 1.0f;
    matrix->rows[3].x = g_tejoMidpoint.x;
    matrix->rows[3].y = g_tejoMidpoint.y;
    matrix->rows[3].z = g_tejoMidpoint.z;
}

void TEJO_Draw(void *data) {
    Matrix4x4 sourceTransform;
    Matrix4x4 targetTransform;
    Vector3 first;
    Vector3 second;
    Vector3 sourcePosition;
    Vector3 targetPosition;
    TejoTaskData *const work = ((TejoTaskData *)(data));
    const TejoMotionCommand *const sourceCommand = &work->source;
    const TejoMotionCommand *const targetCommand = &work->target;
    CuffMotionWork *const source = MOTN_getMOTM(sourceCommand->character);
    CuffMotionWork *const target = MOTN_getMOTM(targetCommand->character);
    const Matrix4x4 *const sourceWrist = MOTN_GetNodeTransform(kCuffMotionNodes[sourceCommand->nodeSelector], ((MotionNodeRuntime *)(source->previousNodes)));
    const Matrix4x4 *const targetWrist = MOTN_GetNodeTransform(kCuffMotionNodes[targetCommand->nodeSelector], ((MotionNodeRuntime *)(target->previousNodes)));
    MOTN_GetNodePosition(kCuffMotionNodes[sourceCommand->nodeSelector], ((MotionNodeRuntime *)(source->previousNodes)), &sourcePosition);
    MOTN_GetNodePosition(kCuffMotionNodes[targetCommand->nodeSelector], ((MotionNodeRuntime *)(target->previousNodes)), &targetPosition);
    {
        Vector3 local;
        Matrix4x4_Push(nullptr);
        LoadMatrix(sourceWrist);
        GetMatrix(&sourceTransform);
        Matrix4x4_Invert(nullptr);
        Matrix4x4_TransformPoint(&targetPosition, &local);
        g_tejoRelativeYaw = Shenmue_Atan2Fixed(local.y, local.z);
        LoadMatrix(&sourceTransform);
        Matrix4x4_RotateAroundY_Wrapper(0x4000);
        Matrix4x4_RotateAroundZ_Wrapper(0x4000 - g_tejoRelativeYaw);
        Matrix4x4_TransformPoint(&work->segmentOffset, &first);
        GetMatrix(&sourceTransform);
        Matrix4x4_Pop(1);
        Matrix4x4_Push(nullptr);
        Matrix4x4_Multiply(&sourceTransform);
        MT5_DrawBuiltInOpaque(work->model);
        Matrix4x4_Pop(1);
    }
    {
        Vector3 local;
        Matrix4x4_Push(nullptr);
        LoadMatrix(targetWrist);
        GetMatrix(&targetTransform);
        Matrix4x4_Invert(nullptr);
        Matrix4x4_TransformPoint(&sourcePosition, &local);
        g_tejoRelativeYaw = Shenmue_Atan2Fixed(local.y, local.z);
        LoadMatrix(&targetTransform);
        Matrix4x4_RotateAroundY_Wrapper(0x4000);
        Matrix4x4_RotateAroundZ_Wrapper(0x4000 - g_tejoRelativeYaw);
        Matrix4x4_TransformPoint(&work->segmentOffset, &second);
        GetMatrix(&targetTransform);
        Matrix4x4_Pop(1);
        Matrix4x4_Push(nullptr);
        Matrix4x4_Multiply(&targetTransform);
        MT5_DrawBuiltInOpaque(work->model);
        Matrix4x4_Pop(1);
    }
    {
        Matrix4x4 segmentMatrix;
        Matrix4x4 radial;
        int32_t index;
        TEJO_BuildSegmentTransform(&first, &second, &segmentMatrix);
        Matrix4x4_Push(nullptr);
        LoadMatrix(&segmentMatrix);
        Matrix4x4_preTranslate(0.0f, g_tejoCurve.height, 0.0f);
        GetMatrix(&segmentMatrix);
        UnitCurrentMatrix();
        Matrix4x4_preTranslate(0.0f, g_tejoCurve.radius, 0.0f);
        Matrix4x4_RotateAroundZ_Wrapper(0x4000);
        GetMatrix(&radial);
        Matrix4x4_Pop(1);
        for (index = 0; index <= work->segmentCount; ++index) {
            Matrix4x4_Push(nullptr);
            Matrix4x4_Multiply(&segmentMatrix);
            Matrix4x4_RotateAroundZ_Wrapper(-g_tejoCurve.angle / 2 + g_tejoCurve.angle * index / work->segmentCount);
            Matrix4x4_Multiply(&radial);
            Matrix4x4_RotateAroundY_Wrapper(((int32_t)(((float)((index + 1) * 0xb4000)) / 45.0f)) & 0xffff);
            MT5_DrawBuiltInOpaque(work->segment);
            Matrix4x4_Pop(1);
        }
    }
}

void TEJO_Callback(TaskData *data) {
    TejoTaskData *const work = ((TejoTaskData *)(data));
    if (work->active == 1 && work->model)
        SubmitRenderCallback(TEJO_Draw, work);
}

#endif
