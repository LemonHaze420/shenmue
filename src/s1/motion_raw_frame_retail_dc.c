#include "shenmue_dc.h"
#include "s1/motion_raw_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_fcv_dc.h"
#include "s1/motion_manager_dc.h"
#include <mathf.h>
#include "s1/motion_raw_records_dc.h"

void MOTN_ReadRawRootPosition(MotionInformationWork *motion, MotionRawFrameContext *context) {
    Vector3 reference;
    Vector3 root;
    root.x = SHEN_FMA(F16ToF32(context->nextRecord[0]) - F16ToF32(context->currentRecord[0]), context->fraction, F16ToF32(context->currentRecord[0]));
    root.y = SHEN_FMA(F16ToF32(context->nextRecord[1]) - F16ToF32(context->currentRecord[1]), context->fraction, F16ToF32(context->currentRecord[1]));
    root.z = SHEN_FMA(F16ToF32(context->nextRecord[2]) - F16ToF32(context->currentRecord[2]), context->fraction, F16ToF32(context->currentRecord[2]));

    if (motion->frameTimerRef < 0.0f) {
        reference.x = 0.0f;
        reference.y = 0.0f;
        reference.z = 0.0f;
    } else {
        reference.x =
            SHEN_FMA(F16ToF32(context->referenceNextRecord[0]) - F16ToF32(context->referenceRecord[0]), context->referenceFraction, F16ToF32(context->referenceRecord[0]));
        reference.y =
            SHEN_FMA(F16ToF32(context->referenceNextRecord[1]) - F16ToF32(context->referenceRecord[1]), context->referenceFraction, F16ToF32(context->referenceRecord[1]));
        reference.z =
            SHEN_FMA(F16ToF32(context->referenceNextRecord[2]) - F16ToF32(context->referenceRecord[2]), context->referenceFraction, F16ToF32(context->referenceRecord[2]));
    }
    context->rootPosition.x = root.x - reference.x;
    context->rootPosition.y = root.y;
    context->rootPosition.z = root.z - reference.z;
    if (g_motnMirror)
        context->rootPosition.x = -context->rootPosition.x;
    if (motion->motionFlags & 8U) {
        context->rootPosition.x = 0.0f;
        context->rootPosition.z = 0.0f;
    }
}

int32_t MOTN_TestRawRootVisibility(motion, context, stage)
MotionInformationWork *motion;
MotionRawFrameContext *context;
int8_t stage;
{
    Vector3 position;
    position.x = motion->rootPreTranslate.x + context->rootPosition.x;
    position.y = motion->rootPreTranslate.y + context->rootPosition.y;
    position.z = motion->rootPreTranslate.z + context->rootPosition.z;
    context->visible = ((uint8_t)(MT5_TestPrimaryClipSphere(&position, g_motnClipAngle)));
    if (!context->visible)
        context->flags |= 2U;
    else
        context->flags &= ~2U;
    if (!context->visible && stage >= 2)
        return -1;
    return 0;
}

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
