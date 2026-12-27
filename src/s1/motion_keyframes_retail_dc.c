#include "shenmue_dc.h"
#include "s1/motion_keyframes_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/motion_registry_dc.h"
#include <mathf.h>

int32_t g_motnHasYValue = 0;
int32_t g_motnHoldShortIntervals = 0;

float MOTN_InterpolateCurveInterval(const MotnCurveInterval *interval, float time) {
    MotnCurveKey first;
    MotnCurveKey second;
    MOTN_ConstructCurveKey(&interval->first, &first);
    MOTN_ConstructCurveKey(&interval->second, &second);
    return MOTN_InterpolateCurveKeys(&first, &second, time);
}

float MOTN_ReadCurveIntervalEnd(const MotnCurveInterval *interval) {
    MotnCurveKey key;
    MOTN_ConstructCurveKey(&interval->second, &key);
    return F16ToF32(key.value);
}

float MOTN_ReadCurveIntervalStart(const MotnCurveInterval *interval) {
    MotnCurveKey key;
    MOTN_ConstructCurveKey(&interval->first, &key);
    return F16ToF32(key.value);
}

float MOTN_CalculateKeyframeForTime(MotnKeyframeChannel *channel, float time) {
    const uint16_t *data;
    uint32_t index;
    int32_t last;
    MotnKeyReference first;
    MotnKeyReference second;
    const uint16_t *cursor;
    uint32_t next;
    MotnCurveInterval interval;
    MotnCurveInterval finalInterval;
    const int32_t cached = channel->keyframeCount ? channel->keyframeCount - 1 : 0;
#if MATCHING
    const uint32_t cachedFrame = channel->block3Bytes ? channel->block3Bytes[index] : channel->block3Words[index];
#else
    const uint32_t cachedFrame = channel->block3Bytes ? channel->block3Bytes[cached] : channel->block3Words[cached];
#endif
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
    last = ((int16_t)(channel->present)) - 1;

    second.data = data;
    if (((int32_t)(index)) == last)
        second.time = ((float)(((int16_t)(g_motnFrameCount)) - 1)) * kMotionFrameDuration;
    else if (index)
        second.time = ((float)(channel->block3Bytes ? channel->block3Bytes[index - 1U] : channel->block3Words[index - 1U])) * kMotionFrameDuration;
    else
        second.time = 0.0f;
    second.type = (channel->block4Data[index >> 2U] >> (6U - (index & 3U) * 2U)) & 3U;
    cursor = data + second.type;
    next = index + 1U;
    for (; ((int32_t)(next)) < last; cursor += second.type) {
        first = second;
        second.data = cursor;
        second.type = (channel->block4Data[next >> 2U] >> (6U - (next & 3U) * 2U)) & 3U;
        second.time = ((float)(channel->block3Bytes ? channel->block3Bytes[next - 1U] : channel->block3Words[next - 1U])) * kMotionFrameDuration;
        if (time < second.time)
            break;
        channel->block5Cursor = cursor;
        channel->keyframeCount = ((int16_t)(next++));
    }
    if (((int32_t)(next)) == last) {
        first = second;
        second.data = cursor;
        second.time = ((float)(((int16_t)(g_motnFrameCount)) - 1)) * kMotionFrameDuration;
        second.type = (channel->block4Data[next >> 2U] >> (6U - (next & 3U) * 2U)) & 3U;
    }
    interval.first = first;
    interval.second = second;
    if (SHEN_FABS(second.time - time) < 1.1920929e-07f)
        return MOTN_ReadCurveIntervalEnd(&interval);
    if (time < second.time)
        return MOTN_InterpolateCurveInterval(&interval, time);
    finalInterval.first = second;
    finalInterval.second = second;
    return MOTN_ReadCurveIntervalStart(&finalInterval);
}

float MOTN_InterpolateCurveSlope(const MotnCurveKey *first, const MotnCurveKey *second, float time) {
    const float firstValue = F16ToF32(first->value);
    const float firstSlope = F16ToF32(first->rightSlope);
    const float secondSlope = F16ToF32(second->leftSlope);
    const float secondValue = F16ToF32(second->value);
    const float difference = firstValue - secondValue;
    const float elapsed = time - first->time;
    const float inverse = 1.0f / (second->time - first->time);
    const float square = elapsed * elapsed;
    const float inverseSquare = inverse * inverse;
    const float normalizedSquare = square * inverseSquare;
    const float tripledSquare = (normalizedSquare + normalizedSquare) + normalizedSquare;
    const float normalizedTime = elapsed * inverse;
    const float doubledTime = normalizedTime + normalizedTime;
    const float secondTangent = (tripledSquare - doubledTime) * secondSlope;
    const float firstTangent = ((tripledSquare - doubledTime) - doubledTime + 1.0f) * firstSlope;
    const float cubeDerivative = (square * inverseSquare) * inverse;
    const float tripledCubeDerivative = (cubeDerivative + cubeDerivative) + cubeDerivative;
    const float sixCube = tripledCubeDerivative + tripledCubeDerivative;
    const float squareDerivative = inverseSquare * elapsed;
    const float tripledSquareDerivative = (squareDerivative + squareDerivative) + squareDerivative;
    const float sixSquare = tripledSquareDerivative + tripledSquareDerivative;
    return (secondTangent + firstTangent) + (sixCube - sixSquare) * difference;
}

float MOTN_ReadCurveIntervalSlope(const MotnCurveInterval *interval, float time, int32_t mode) {
    const MotnKeyReference *const end = &interval->second;
    MotnCurveKey first;
    MotnCurveKey second;
    float slope;
    switch (mode) {
    case 0:
        MOTN_ConstructCurveKey(end, &first);
        slope = (F16ToF32(first.leftSlope) + F16ToF32(first.rightSlope)) / 2.0f;
        break;
    case 1:
        MOTN_ConstructCurveKey(end, &first);
        slope = F16ToF32(first.rightSlope);
        break;
    case 2:
        MOTN_ConstructCurveKey(((const MotnKeyReference *)(interval)), &first);
        MOTN_ConstructCurveKey(end, &second);
        slope = MOTN_InterpolateCurveSlope(&first, &second, time);
        break;
    case 3:
        MOTN_ConstructCurveKey(((const MotnKeyReference *)(interval)), &first);
        slope = F16ToF32(first.leftSlope);
        break;
    default:
        slope = time;
        break;
    }
    return slope;
}

float MOTN_EvaluateKeyframeSlope(MotnKeyframeChannel *channel, float time) {
    const uint16_t *data;
    uint16_t index;
    float distance;
    int8_t mode;
    MotnKeyReference keys[2];
    data = channel->block5Begin;
    if (!channel->keyframeCount)
        index = 0;
    else
        index = channel->keyframeCount - 1;
    keys[0].time = ((float)(*(int32_t *)&channel->block3Bytes ? channel->block3Bytes[index] : channel->block3Words[index])) * 0.033333335f;
    index = 0;
    if (time < keys[0].time) {
        channel->block5Cursor = nullptr;
        channel->keyframeCount = 0;
    }
    if (channel->block5Cursor) {
        index = channel->keyframeCount;
        data = channel->block5Cursor;
    }
    if (index == channel->present - 1)
        keys[1].time = ((float)(g_motnFrameCount - 1)) * 0.033333335f;
    else if (!index)
        keys[1].time = 0.0f;
    else
        keys[1].time = ((float)(*(int32_t *)&channel->block3Bytes ? channel->block3Bytes[index - 1] : channel->block3Words[index - 1])) * 0.033333335f;
    keys[1].data = data;
    keys[1].type = 3 & (channel->block4Data[index / 4] >> (6 - (index % 4) * 2));
    index++;
    data += (int8_t)keys[1].type;
    while (index < (uint16_t)(channel->present - 1)) {
        keys[0] = keys[1];
        keys[1].type = 3 & (channel->block4Data[index / 4] >> (6 - (index % 4) * 2));
        keys[1].data = data;
        keys[1].time = ((float)(*(int32_t *)&channel->block3Bytes ? channel->block3Bytes[index - 1] : channel->block3Words[index - 1])) * 0.033333335f;
        if (time < keys[1].time)
            break;
        channel->block5Cursor = data;
        channel->keyframeCount = index++;
        data += (int8_t)keys[1].type;
    }
    if (index == channel->present - 1) {
        keys[0] = keys[1];
        keys[1].time = ((float)(g_motnFrameCount - 1)) * 0.033333335f;
        keys[1].data = data;
        keys[1].type = 3 & (channel->block4Data[index / 4] >> (6 - (index % 4) * 2));
    }
    distance = keys[1].time - time < 0.0f ? -keys[1].time - time : keys[1].time - time;
    if (distance < 1.1920929e-07f) {
        mode = 0;
    } else if (time < keys[1].time) {
        mode = 2;
    } else {
        mode = 3;
        keys[0] = keys[1];
    }
    return MOTN_ReadCurveIntervalSlope((MotnCurveInterval *)keys, time, mode);
}

void MOTN_ReadRootPosition(uint16_t animationId, int32_t rig, float frame, Vector3 *position) {
    float scale;
    uint16_t channels;
    MotnKeyframeChannel channel;
    const MotnAnimationHeader *animation;
    const SHEN_BYTE *bytes;
    position->x = 0.0f;
    position->y = 0.0f;
    position->z = 0.0f;
    animation = MOTN_GetDataForAnimId(animationId);
    if (!animation)
        return;
    if (rig >= 0 && rig < 21)
        scale = kMotionRigRootHeights[rig] / kMotionRigRootHeights[animation->sourceRig & 0x7fffU];
    else
        scale = 1.0f;
    bytes = (const SHEN_BYTE *)animation;
    if (animation->sourceRig & 0x8000U) {
        const int32_t count = animation->attribute;
        int32_t index;
        const int16_t *record;
        if (frame < 0.0f || count - 1 < ((int32_t)(frame)))
            index = count - 1;
        else
            index = ((int32_t)(frame));
        record = (const int16_t *)(bytes + 14 + ((int16_t)(animation->block2Offset)) * index);
        position->x = F16ToF32(record[0]) * scale;
        if (g_motnHasYValue)
            position->y = F16ToF32(record[1]) * scale;
        position->z = F16ToF32(record[2]) * scale;
        return;
    }
    g_motnDecodeFrameCount = animation->attribute & 0x7fffU;
    g_motnFrameCount = g_motnDecodeFrameCount;
    g_motnDecodeInstructions = ((const uint16_t *)(animation + 1));
    channels = *g_motnDecodeInstructions;
    if (!(channels & 0x100U) || !(channels & 0x80U) || !(channels & 0x40U))
        return;
    g_motnDecodeBlock2Words = (const uint16_t *)(bytes + animation->block2Offset);
    g_motnDecodeBlock3Words = (const uint16_t *)(bytes + animation->block3Offset);
    if (animation->attribute & 0x8000U) {
        g_motnDecodeBlock2Bytes = nullptr;
    } else {
        g_motnDecodeBlock2Bytes = (const uint8_t *)g_motnDecodeBlock2Words;
        g_motnDecodeBlock2Words = nullptr;
    }
    if (g_motnDecodeFrameCount > 255) {
        g_motnDecodeBlock3Bytes = nullptr;
    } else {
        g_motnDecodeBlock3Bytes = (const uint8_t *)g_motnDecodeBlock3Words;
        g_motnDecodeBlock3Words = nullptr;
    }
    g_motnDecodeBlock4 = ((const uint8_t *)(bytes + animation->block4Offset));
    g_motnDecodeBlock5 = ((const uint16_t *)(bytes + animation->block5Offset));
    if (frame < 0.0f || ((float)(g_motnDecodeFrameCount)) - 1.0f < frame)
        frame = ((float)(g_motnDecodeFrameCount)) - 1.0f;
    frame *= 0.033333335f;
    MOTN_ReadKeyframeData(&channel);
    position->x = MOTN_CalculateKeyframeForTime(&channel, frame) * scale;
    MOTN_ReadKeyframeData(&channel);
    if (g_motnHasYValue)
        position->y = MOTN_CalculateKeyframeForTime(&channel, frame) * scale;
    MOTN_ReadKeyframeData(&channel);
    position->z = MOTN_CalculateKeyframeForTime(&channel, frame) * scale;
}

#if SHENMUE_IS_S1
void MOTN_NoOp_0(void) {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_US)
uint32_t MOTN_FreeTaskDataDefault(TaskData *taskData) {
    return HLib_FreeTaskDataDefault(taskData);
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_JP)
uint32_t MOTN_FreeTaskDataDefault(TaskData *taskData) {
    return HLib_FreeTaskDataDefault(taskData);
}
#endif

void MOTN_ReadRootPositionAtStart(uint16_t animationId, int32_t rig, Vector3 *position) {
    g_motnHasYValue = 0;
    MOTN_ReadRootPosition(animationId, rig, 0.0f, position);
}

void MOTN_ReadRootPositionAtStart3D(uint16_t animationId, int32_t rig, Vector3 *position) {
    g_motnHasYValue = 1;
    MOTN_ReadRootPosition(animationId, rig, 0.0f, position);
}

void MOTN_ReadRootPositionAtEnd(uint16_t animationId, int32_t rig, Vector3 *position) {
    const int32_t count = MOTN_GetFrameCountFromAnimId(((uint16_t)(animationId)));
    const int32_t endMarker = motnGetRootMotionEndMarker(((uint16_t)(animationId)));
    const float frame = ((float)(count - endMarker)) - 1.0f;
    g_motnHasYValue = 0;
    MOTN_ReadRootPosition(animationId, rig, frame, position);
}

void MOTN_ReadRootPositionAtEnd3D(uint16_t animationId, int32_t rig, Vector3 *position) {
    const int32_t count = MOTN_GetFrameCountFromAnimId(((uint16_t)(animationId)));
    const int32_t endMarker = motnGetRootMotionEndMarker(((uint16_t)(animationId)));
    const float frame = ((float)(count - endMarker)) - 1.0f;
    g_motnHasYValue = 1;
    MOTN_ReadRootPosition(animationId, rig, frame, position);
}

void MOTN_ReadRootPositionAtFrame_Vector3Ptr(uint16_t animationId, uint32_t rig, float frame, Vector3 *position) {
    g_motnHasYValue = 0;
    MOTN_ReadRootPosition(animationId, ((int32_t)(rig)), frame, position);
}

void MOTN_ReadRootPositionAtFrame3D(uint16_t animationId, int32_t rig, float frame, Vector3 *position) {
    g_motnHasYValue = 1;
    MOTN_ReadRootPosition(animationId, rig, frame, position);
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && !(SHENMUE_IS_DEMO)
const float kMotionRigRootHeights[21] = {1.1503999f, 1.3195349f, 1.120971f, 1.181201f, 0.90831095f, 1.2891729f, 1.18f, 1.0243429f, 0.722532f,
    1.199471f, 1.18f, 1.1453999f, 1.1078509f, 1.1503999f, 1.155605f, 1.0527239f, 0.28838798f, 0.44407398f, 0.39999998f, 1.048932f, 0.11971f};
#endif
