#include "shenmue_dc.h"
#include "s1/motion_keyframes_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

#include <mathf.h>

float MOTN_EvaluateCurveInterval(const MotnCurveInterval *interval, float time, int8_t mode) {
    MotnCurveKey first;
    MotnCurveKey second;
    switch (mode) {
    case 0:
    case 1:
        MOTN_ConstructCurveKey(&interval->second, &first);
        return F16ToF32(first.value);
    case 2:
        MOTN_ConstructCurveKey(&interval->first, &first);
        MOTN_ConstructCurveKey(&interval->second, &second);
        return MOTN_InterpolateCurveKeys(&first, &second, time);
    case 3:
    case 4:
    case 5:
        MOTN_ConstructCurveKey(&interval->first, &first);
        return F16ToF32(first.value);
    }
    return time;
}

float MOTN_CalculateKeyframeForTime(MotnKeyframeChannel *channel, float time) {
    uint16_t *data;
    uint32_t index;
    uint32_t last;
    MotnKeyReference first;
    MotnKeyReference second;
    uint16_t *cursor;
    uint32_t next;
    float distance;
    int8_t mode;
    MotnCurveInterval interval;
    const int32_t cached = channel->keyframeCount ? channel->keyframeCount - 1 : 0;
    const uint32_t cachedFrame = channel->block3Bytes ? channel->block3Bytes[cached] : channel->block3Words[cached];
    if (time < ((float)(cachedFrame)) * kMotionFrameDuration) {
        channel->block5Cursor = nullptr;
        channel->keyframeCount = 0;
    }
    data = channel->block5Begin;
    index = 0;
    if (channel->block5Cursor) {
        data = channel->block5Cursor;
        index = ((uint32_t)(channel->keyframeCount));
    }
    last = ((uint32_t)(channel->present)) - 1U;

    second.data = data;
    if (index == last)
        second.time = ((float)(((int16_t)(g_motnFrameCount)) - 1)) * kMotionFrameDuration;
    else if (index)
        second.time = ((float)(channel->block3Bytes ? channel->block3Bytes[index - 1U] : channel->block3Words[index - 1U])) * kMotionFrameDuration;
    else
        second.time = 0.0f;
    second.type = (channel->block4Data[index >> 2U] >> (6U - (index & 3U) * 2U)) & 3U;
    cursor = data + second.type;
    next = index + 1U;
    for (; next < last; cursor += second.type) {
        first = second;
        second.data = cursor;
        second.type = (channel->block4Data[next >> 2U] >> (6U - (next & 3U) * 2U)) & 3U;
        second.time = ((float)(channel->block3Bytes ? channel->block3Bytes[next - 1U] : channel->block3Words[next - 1U])) * kMotionFrameDuration;
        if (time < second.time)
            break;
        channel->block5Cursor = cursor;
        channel->keyframeCount = ((int16_t)(next++));
    }
    if (next == last) {
        first = second;
        second.data = cursor;
        second.time = ((float)(((int16_t)(g_motnFrameCount)) - 1)) * kMotionFrameDuration;
        second.type = (channel->block4Data[next >> 2U] >> (6U - (next & 3U) * 2U)) & 3U;
    }
    distance = SHEN_FABS(second.time - time);

    if (distance < 1.1920929e-07f)
        mode = 0;
    else if (time < second.time)
        mode = 2;
    else {
        first = second;
        mode = 3;
    }
    {
    struct MotnCurveInterval initialValue0 = {0};
    initialValue0.first = first;
    initialValue0.second = second;
    interval = initialValue0;
}
    return MOTN_EvaluateCurveInterval(&interval, time, mode);
}

void MOTN_ReadRootPositionAtFrame_Vector3Ptr(uint16_t animationId, int32_t rig, float frame, Vector3 *position) {
    float sourceHeight;
    float targetHeight;
    float scale;
    float time;
    MotnKeyframeChannel channel;
    const MotnAnimationHeader *const animation = MOTN_GetDataForAnimId(animationId);
    if (!animation)
        return;
    sourceHeight = kMotionRigData[animation->sourceRig & 0x7fffU].nodes[0].position.y;
    targetHeight = kMotionRigData[rig].nodes[0].position.y;
    scale = targetHeight / sourceHeight;
    {
const SHEN_BYTE *const bytes = ((const SHEN_BYTE *)(animation));
    if (animation->sourceRig & 0x8000U) {
        const int32_t count = animation->attribute;
        int32_t index;
        if (frame < 0.0f || count - 1 < ((int32_t)(frame)))
            index = count - 1;
        else
            index = ((int32_t)(frame));
        {
const int16_t *const record = ((const int16_t *)(bytes + 14 + ((int16_t)(animation->block2Offset)) * index));
        position->x = F16ToF32(record[0]) * scale;
        position->y = F16ToF32(record[1]) * scale;
        position->z = F16ToF32(record[2]) * scale;
        return;
    
}
}
    g_motnDecodeFrameCount = animation->attribute & 0x7fffU;
    g_motnFrameCount = g_motnDecodeFrameCount;
    g_motnDecodeInstructions = ((const uint16_t *)(animation + 1));
    g_motnDecodeBlock2Bytes = animation->attribute & 0x8000U ? nullptr : ((const uint8_t *)(bytes + animation->block2Offset));
    g_motnDecodeBlock2Words = animation->attribute & 0x8000U ? ((const uint16_t *)(bytes + animation->block2Offset)) : nullptr;
    g_motnDecodeBlock3Bytes = g_motnDecodeFrameCount < 256 ? ((const uint8_t *)(bytes + animation->block3Offset)) : nullptr;
    g_motnDecodeBlock3Words = g_motnDecodeFrameCount < 256 ? nullptr : ((const uint16_t *)(bytes + animation->block3Offset));
    g_motnDecodeBlock4 = ((const uint8_t *)(bytes + animation->block4Offset));
    g_motnDecodeBlock5 = ((const uint16_t *)(bytes + animation->block5Offset));
    if (frame < 0.0f || ((float)(g_motnDecodeFrameCount)) - 1.0f < frame)
        frame = ((float)(g_motnDecodeFrameCount)) - 1.0f;
    time = frame * kMotionFrameDuration;

    MOTN_ReadKeyframeData(&channel);
    position->x = MOTN_CalculateKeyframeForTime(&channel, time) * scale;
    MOTN_ReadKeyframeData(&channel);
    position->y = MOTN_CalculateKeyframeForTime(&channel, time) * scale;
    MOTN_ReadKeyframeData(&channel);
    position->z = MOTN_CalculateKeyframeForTime(&channel, time) * scale;

}
}

void MOTN_ReadRootPositionAtStart(uint16_t animationId, int32_t rig, Vector3 *position) {
    MOTN_ReadRootPositionAtFrame_Vector3Ptr(animationId, rig, 0.0f, position);
}

void MOTN_ReadRootPositionAtEnd(uint16_t animationId, int32_t rig, Vector3 *position) {
    const int32_t count = MOTN_GetFrameCountFromAnimId(animationId);
    const int32_t endMarker = MOTN_FindAnimationExtraRecord(animationId, 24) ? 1 : 0;
    MOTN_ReadRootPositionAtFrame_Vector3Ptr(animationId, rig, ((float)(count - endMarker)), position);
}

#endif
