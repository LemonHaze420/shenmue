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

void TEJO_Draw(void *data) {
    Matrix4x4 sourceTransform;
    Matrix4x4 targetTransform;
    Vector3 first;
    Vector3 second;
    Vector3 sourcePosition;
    Vector3 targetPosition;
    TejoTaskData *const work = ((TejoTaskData *)(data));
    CuffMotionWork *const source = MOTN_getMOTM(work->source.character);
    CuffMotionWork *const target = MOTN_getMOTM(work->target.character);
    const Matrix4x4 *const sourceWrist = MOTN_GetNodeTransform(kCuffMotionNodes[work->source.nodeSelector], ((MotionNodeRuntime *)(source->previousNodes)));
    const Matrix4x4 *const targetWrist = MOTN_GetNodeTransform(kCuffMotionNodes[work->target.nodeSelector], ((MotionNodeRuntime *)(target->previousNodes)));
    MOTN_GetNodePosition(kCuffMotionNodes[work->source.nodeSelector], ((MotionNodeRuntime *)(source->previousNodes)), &sourcePosition);
    MOTN_GetNodePosition(kCuffMotionNodes[work->target.nodeSelector], ((MotionNodeRuntime *)(target->previousNodes)), &targetPosition);
    {
        Vector3 local;
        Matrix4x4_Push(nullptr);
        LoadMatrix(sourceWrist);
        GetMatrix(&sourceTransform);
        njInvertMatrix(nullptr);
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
        njInvertMatrix(nullptr);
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
