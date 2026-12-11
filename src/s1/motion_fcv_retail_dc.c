#include "shenmue_dc.h"
#include "s1/motion_fcv_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#include <mathf.h>

Vector3 g_RootMotionVector = SHEN_ZERO;

float MOTN_ReadReverseKeyframe(MotnKeyframeChannel *channel, float time) {
    const uint16_t *data;
    MotnCurveInterval interval;
    int32_t last;
    float finalTime;
    int32_t index = channel->keyframeCount ? channel->keyframeCount - 1 : 0;
    const uint32_t cachedFrame = channel->block3Bytes ? channel->block3Bytes[index] : channel->block3Words[index];
    const float cachedTime = channel->keyframeCount ? ((float)(cachedFrame)) * kMotionFrameDuration : 0.0f;
    if (!(time < cachedTime))
        channel->block5Cursor = nullptr;

    if (channel->block5Cursor) {
        data = channel->block5Cursor;
        index = channel->keyframeCount;
    } else {
        index = channel->present == 2 ? 1 : ((int16_t)(channel->present)) - 1;
        channel->keyframeCount = ((int16_t)(index));
        if (channel->present == 2)
            data = channel->block5Begin + (channel->block4Data[0] >> 6U & 3U);
        else
            data = channel->block5End - (channel->block4Data[index >> 2U] >> (6U - (index & 3U) * 2U) & 3U);
        channel->block5Cursor = data;
    }

    interval.second.data = data;
    interval.second.type = channel->block4Data[index >> 2U] >> (6U - (index & 3U) * 2U) & 3U;
    last = ((int16_t)(channel->present)) - 1;
    if (index == last)
        interval.second.time = ((float)(((int16_t)(g_motnFrameCount)) - 1)) * kMotionFrameDuration;
    else if (index)
        interval.second.time = ((float)(channel->block3Bytes ? channel->block3Bytes[index - 1] : channel->block3Words[index - 1])) * kMotionFrameDuration;
    else
        interval.second.time = 0.0f;
    if (!index)
        return MOTN_ReadCurveIntervalStart(&interval);
    --index;
    interval.first.type = channel->block4Data[index >> 2U] >> (6U - (index & 3U) * 2U) & 3U;
    data -= interval.first.type;
    interval.first.data = data;
    interval.first.time =
        index ? ((float)(channel->block3Bytes ? channel->block3Bytes[index - 1] : channel->block3Words[index - 1])) * kMotionFrameDuration : 0.0f;
    finalTime = ((float)(((int16_t)(g_motnFrameCount)) - 1)) * kMotionFrameDuration;
    if (!(time < finalTime))
        return MOTN_ReadCurveIntervalEnd(&interval);
    while (index && time < interval.first.time) {
        channel->block5Cursor = data;
        ((uint8_t *)(&channel->keyframeCount))[0] = ((uint8_t)(index));
        interval.second = interval.first;
        --index;
        interval.first.type = channel->block4Data[index >> 2U] >> (6U - (index & 3U) * 2U) & 3U;
        data -= interval.first.type;
        interval.first.data = data;
        interval.first.time =
            index ? ((float)(channel->block3Bytes ? channel->block3Bytes[index - 1] : channel->block3Words[index - 1])) * kMotionFrameDuration : 0.0f;
    }
    if (SHEN_FABS(interval.first.time - time) < 1.1920929e-07f)
        return MOTN_ReadCurveIntervalStart(&interval);
    if (interval.first.time < time && time < interval.second.time)
        return MOTN_InterpolateCurveInterval(&interval, time);
    return MOTN_ReadCurveIntervalStart(&interval);
}

void MOTN_ReadNodePosition(float frame, MotionNodeRuntime *node) {
    float (*sample)(MotnKeyframeChannel *, float);
    float *output;
    const float *root;
    float time;
    int32_t axis;
    MotnKeyframeChannel *channel = node->translationKeys;
    if (!channel || !channel->present) {
        node->effectorPosition.x = node->bindPosition->x;
        node->effectorPosition.z = node->bindPosition->y;
        node->effectorPosition.z = node->bindPosition->z;
        return;
    }
    time = frame * kMotionFrameDuration;
    sample = g_motnReverse ? MOTN_ReadReverseKeyframe : MOTN_CalculateKeyframeForTime;
    output = &node->effectorPosition.x;
    root = &g_RootMotionVector.x;
    axis = 0;
    if (g_motnMirror) {
        output[0] = root[0] - sample(channel++, time) * node->timeScale;
        ++axis;
    }
    for (; axis < 3; ++axis, ++channel)
        output[axis] = root[axis] + sample(channel, time) * node->timeScale;
}

void MOTN_ReadNodeRotation(float frame, MotionNodeRuntime *node) {
    float (*sample)(MotnKeyframeChannel *, float);
    int16_t *output;
    float time;
    MotnKeyframeChannel *channel = node->rotationKeys;
    if (!channel) {
        node->bindEuler.x = ((int16_t)(node->bindEulerSource->x));
        node->bindEuler.y = ((int16_t)(node->bindEulerSource->y));
        node->bindEuler.z = ((int16_t)(node->bindEulerSource->z));
        return;
    }
    if (!channel->present)
        return;
    time = frame * kMotionFrameDuration;
    sample = g_motnReverse ? MOTN_ReadReverseKeyframe : MOTN_CalculateKeyframeForTime;
    output = &node->bindEuler.x;
    if (g_motnMirror && node->nodeKind != 4) {
        int32_t axis;
        const float *const direction = kMotionMirrorDirections[node->nodeKind];
        for (axis = 0; axis < 3; ++axis, ++channel) {
            const float angle = sample(channel, time) * 65536.0f;
            output[axis] = ((int16_t)(((int32_t)(angle * direction[axis] - direction[axis + 3] * 65536.0f))));
        }
    } else {
        int32_t axis;
        for (axis = 0; axis < 3; ++axis, ++channel)
            output[axis] = ((int16_t)(((int32_t)(sample(channel, time) * 65536.0f))));
    }
}

#endif
