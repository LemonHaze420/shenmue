#include "shenmue_dc.h"
#include "s1/motion_raw_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/sdk_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_fcv_dc.h"
#include "s1/motion_pose_dc.h"
#include <mathf.h>
#include "s1/motion_raw_records_dc.h"

void MOTN_ReadRawRootPosition(MotionInformationPrefix *motion, MotionRawFrameContext *context) {
    Vector3 reference;
    Vector3 root;
    root.x = SHEN_FMA(F16ToF32(context->nextRecord[0]) - F16ToF32(context->currentRecord[0]), context->fraction, F16ToF32(context->currentRecord[0]));
    root.y = SHEN_FMA(F16ToF32(context->nextRecord[1]) - F16ToF32(context->currentRecord[1]), context->fraction, F16ToF32(context->currentRecord[1]));
    root.z = SHEN_FMA(F16ToF32(context->nextRecord[2]) - F16ToF32(context->currentRecord[2]), context->fraction, F16ToF32(context->currentRecord[2]));
    if (motion->previousMotionRate < 0.0f) {
        reference.x = 0.0f;
        reference.y = 0.0f;
        reference.z = 0.0f;
    } else {
        reference.x = SHEN_FMA(F16ToF32(context->referenceNextRecord[0]) - F16ToF32(context->referenceRecord[0]), context->referenceFraction,
            F16ToF32(context->referenceRecord[0]));
        reference.y = SHEN_FMA(F16ToF32(context->referenceNextRecord[1]) - F16ToF32(context->referenceRecord[1]), context->referenceFraction,
            F16ToF32(context->referenceRecord[1]));
        reference.z = SHEN_FMA(F16ToF32(context->referenceNextRecord[2]) - F16ToF32(context->referenceRecord[2]), context->referenceFraction,
            F16ToF32(context->referenceRecord[2]));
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
