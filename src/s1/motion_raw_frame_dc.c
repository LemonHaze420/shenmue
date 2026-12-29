#include "shenmue_dc.h"
#include "s1/motion_raw_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_fcv_dc.h"
#include "s1/motion_pose_dc.h"
#include <mathf.h>
#include "s1/motion_raw_records_dc.h"

void MOTN_ReadRawRootPosition(MotionInformationPrefix *motion, MotionRawFrameContext *context) {
    float root[3];
    float reference[3];
    root[0] = SHEN_FMA(F16ToF32(context->nextRecord[0]) - F16ToF32(context->currentRecord[0]), context->fraction, F16ToF32(context->currentRecord[0]));
    root[1] = SHEN_FMA(F16ToF32(context->nextRecord[1]) - F16ToF32(context->currentRecord[1]), context->fraction, F16ToF32(context->currentRecord[1]));
    root[2] = SHEN_FMA(F16ToF32(context->nextRecord[2]) - F16ToF32(context->currentRecord[2]), context->fraction, F16ToF32(context->currentRecord[2]));
    if (motion->previousMotionRate < 0.0f) {
        reference[0] = 0.0f;
        reference[1] = 0.0f;
        reference[2] = 0.0f;
    } else {
        reference[0] = SHEN_FMA(F16ToF32(context->referenceNextRecord[0]) - F16ToF32(context->referenceRecord[0]), context->referenceFraction,
            F16ToF32(context->referenceRecord[0]));
        reference[1] = SHEN_FMA(F16ToF32(context->referenceNextRecord[1]) - F16ToF32(context->referenceRecord[1]), context->referenceFraction,
            F16ToF32(context->referenceRecord[1]));
        reference[2] = SHEN_FMA(F16ToF32(context->referenceNextRecord[2]) - F16ToF32(context->referenceRecord[2]), context->referenceFraction,
            F16ToF32(context->referenceRecord[2]));
    }
    context->rootPosition.x = root[0] - reference[0];
    context->rootPosition.y = root[1];
    context->rootPosition.z = root[2] - reference[2];
    if (g_motnMirror) {
        Vector3 *position = &context->rootPosition;
        position->x = -position->x;
    }
    if (motion->motionFlags & 8U) {
        context->rootPosition.x = 0.0f;
        context->rootPosition.z = 0.0f;
    }
}

int32_t MOTN_TestRawRootVisibility(MotionInformationPrefix *motion, MotionRawFrameContext *context, int8_t stage) {
    Vector3 position;
    position.x = motion->rootReferencePosition.x + context->rootPosition.x;
    position.y = motion->rootReferencePosition.y + context->rootPosition.y;
    position.z = motion->rootReferencePosition.z + context->rootPosition.z;
    context->visible = ((uint8_t)(MT5_TestPrimaryClipSphere(&position, 1.0f)));
    if (!context->visible)
        context->flags |= 2U;
    else
        context->flags &= ~2U;
    if (!context->visible && stage >= 2)
        return -1;
    return 0;
}

#if SHENMUE_IS_DEMO
void MOTN_NoOp_7(void) {
}
#endif

#if defined(SHENMUE_S1_SHC)
#include "s1/motion_raw_root_transform_dc.inc"
#else
void MOTN_ApplyRawRootTransform(MotionInformationPrefix *motion, SHEN_CONST MotionRawFrameContext *context, MotionNodeRuntime *node) {
    njUnitMatrix(nullptr);
    njTranslate(nullptr, motion->rootReferencePosition.x, motion->rootReferencePosition.y, motion->rootReferencePosition.z);
    njRotateY(nullptr, ((int16_t)(motion->rootRotation.y)));
    njTranslate(nullptr, context->rootPosition.x, context->rootPosition.y, context->rootPosition.z);
    {
const int16_t *const words = context->currentWords[0];
    if (g_motnMirror)
        Matrix4x4_SetViewMatrixFromEuler(
            MOTN_MirrorRawAxis(words[0], node->kind, 0), MOTN_MirrorRawAxis(words[1], node->kind, 1), MOTN_MirrorRawAxis(words[2], node->kind, 2));
    else
        Matrix4x4_SetViewMatrixFromEuler(words[0], words[1], words[2]);

}
}
#endif

#endif
