#include "shenmue_dc.h"
#include "s1/motion_raw_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/sdk_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_fcv_dc.h"
#include "s1/motion_pose_dc.h"
#include <mathf.h>

static void ResolveRecords(uint16_t animation, int32_t frame, const int16_t **current, const int16_t **next, int32_t offset) {
    int32_t count;
    int32_t stride;
    const MotnAnimationHeader *const header = MOTN_GetDataForAnimId(animation);
    if (!header) {
        *current = nullptr;
        *next = nullptr;
        return;
    }
    count = header->attribute;
    if (frame >= count)
        frame = count - 1;
    stride = ((int16_t)(header->block2Offset));
    {
const SHEN_BYTE *const bytes = ((const SHEN_BYTE *)(header));
    *current = ((const int16_t *)(bytes + offset + stride * frame));
    *next = ((const int16_t *)(bytes + offset + stride * (count - 1 <= frame ? frame : frame + 1)));

}
}

void MOTN_ResolveRawFrame(MotionRawFrameContext *context, MotionInformationPrefix *motion, int32_t secondary) {
    int32_t previousFrame;
    const float frame = secondary ? motion->secondaryFrameTimer : motion->cameraPresetMetric;
    const float reference = secondary ? 0.0f : motion->previousMotionRate;
    const uint16_t animation = secondary ? motion->secondaryAnimationId : motion->currentAnimationId;
    context->fraction = frame - ((float)(((int32_t)(frame))));
    context->referenceFraction = secondary ? 0.0f : reference - ((float)(((int32_t)(reference))));
    if (!secondary)
        context->secondaryNodeId = motion->secondaryNodeId ? ((uint8_t)(motion->secondaryNodeId)) : 0xffU;
    context->flags = 0;
    context->headLookPrevious = motion->headLookAnglePrevious;
    context->headLookBlendTimer = motion->headLookBlendTimer;
    ResolveRecords(animation, ((int32_t)(frame)), &context->currentWords[0], &context->nextWords[0], 0x14);
    ResolveRecords(motion->secondaryAnimationId, ((int32_t)(motion->secondaryFrameTimer)), &context->currentWords[1], &context->nextWords[1], 0x14);
    ResolveRecords(animation, ((int32_t)(frame)), &context->currentRecord, &context->nextRecord, 0x0e);
    ResolveRecords(animation, ((int32_t)(reference)), &context->referenceRecord, &context->referenceNextRecord, 0x0e);
    {
const MotnAnimationHeader *const previous = MOTN_GetDataForAnimId(secondary ? animation : motion->requestedAnimationId);
    previousFrame = secondary ? 0 : ((int32_t)(motion->previousFrameTimer));
    context->previousWords =
        previous ? ((const int16_t *)(((const SHEN_BYTE *)(previous)) + 0x14 + ((int16_t)(previous->block2Offset)) * previousFrame)) : nullptr;
    context->entityYaw = secondary ? 0 : motion->rootRotation.y;

}
}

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
