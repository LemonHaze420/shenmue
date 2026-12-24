#include "shenmue_dc.h"
#include "s1/motion_fcv_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

#include <mathf.h>

Vector3 g_RootMotionVector;
uint32_t g_motnMirror;
uint32_t g_motnReverse;

float MOTN_ReadReverseKeyframe(MotnKeyframeChannel *channel, float time) {
    uint16_t *data;
    MotnCurveInterval interval;
    int32_t last;
    float finalTime;
    float distance;
    int8_t mode;
    int32_t index = channel->keyframeCount ? channel->keyframeCount - 1 : 0;
    const uint32_t cachedFrame = channel->block3Bytes ? channel->block3Bytes[index] : channel->block3Words[index];
    const float cachedTime = channel->keyframeCount ? ((float)(cachedFrame)) * kMotionFrameDuration : 0.0f;
    if (!(time < cachedTime))
        channel->block5Cursor = nullptr;

    if (channel->block5Cursor) {
        data = channel->block5Cursor;
        index = channel->keyframeCount;
    } else {
        index = channel->present == 2 ? 1 : channel->present - 1;
        channel->keyframeCount = ((int16_t)(index));
        if (channel->present == 2)
            data = channel->block5Begin + (channel->block4Data[0] >> 6U & 3U);
        else
            data = channel->block5End - (channel->block4Data[index >> 2U] >> (6U - (index & 3U) * 2U) & 3U);
        channel->block5Cursor = data;
    }

    interval.second.data = data;
    interval.second.type = channel->block4Data[index >> 2U] >> (6U - (index & 3U) * 2U) & 3U;
    last = channel->present - 1;
    if (index == last)
        interval.second.time = ((float)(((int16_t)(g_motnFrameCount)) - 1)) * kMotionFrameDuration;
    else if (index)
        interval.second.time = ((float)(channel->block3Bytes ? channel->block3Bytes[index - 1] : channel->block3Words[index - 1])) * kMotionFrameDuration;
    else
        interval.second.time = 0.0f;
    if (!index)
        return MOTN_EvaluateCurveInterval(&interval, time, 4);
    --index;
    interval.first.type = channel->block4Data[index >> 2U] >> (6U - (index & 3U) * 2U) & 3U;
    data -= interval.first.type;
    interval.first.data = data;
    interval.first.time =
        index ? ((float)(channel->block3Bytes ? channel->block3Bytes[index - 1] : channel->block3Words[index - 1])) * kMotionFrameDuration : 0.0f;
    finalTime = ((float)(((int16_t)(g_motnFrameCount)) - 1)) * kMotionFrameDuration;
    if (!(time < finalTime))
        return MOTN_EvaluateCurveInterval(&interval, time, 0);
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
    distance = SHEN_FABS(interval.first.time - time);
    mode = distance < 1.1920929e-07f ? 4 : interval.first.time < time && time < interval.second.time ? 2 : 5;
    return MOTN_EvaluateCurveInterval(&interval, time, mode);
}

void MOTN_ReadNodePosition(float frame, MotionNodeRuntime *node) {
    int32_t axis;
    const float time = frame * kMotionFrameDuration;
    MotnKeyframeChannel *channel = node->translationKeys;
    float *output;
    const float *bind;
    const float *rootMotion;
    if (!channel) {
        node->effectorPosition = *node->bindPosition;
        return;
    }
    output = &node->effectorPosition.x;
    bind = &node->bindPosition->x;
    rootMotion = &g_RootMotionVector.x;
    for (axis = 0; axis < 3; ++axis, ++channel) {
        if (!channel->present) {
            output[axis] = bind[axis];
            continue;
        }
        if (!g_motnReverse) {
            const float value = MOTN_CalculateKeyframeForTime(channel, time) * node->timeScale;
            output[axis] = !axis && g_motnMirror ? rootMotion[axis] - value : rootMotion[axis] + value;
        } else {
            float value = MOTN_ReadReverseKeyframe(channel, time) * node->timeScale;
            output[axis] = value;
            if (g_motnMirror && !axis) {
                value = -value;
                output[axis] = value;
            }
            output[axis] = rootMotion[axis] + value;
        }
    }
}

void MOTN_ReadDefaultNodeRotation(float unused0, MotionNodeRuntime *node) {
    node->bindEuler.x = ((int16_t)(node->bindEulerSource->x));
    node->bindEuler.y = ((int16_t)(node->bindEulerSource->y));
    node->bindEuler.z = ((int16_t)(node->bindEulerSource->z));
}

void MOTN_ReadNodeRotation(float frame, MotionNodeRuntime *node) {
    int32_t axis;
    const float time = frame * kMotionFrameDuration;
    MotnKeyframeChannel *channel = node->rotationKeys;
    int16_t *output;
    if (!channel) {
        MOTN_ReadDefaultNodeRotation(frame, node);
        return;
    }
    output = &node->bindEuler.x;
    for (axis = 0; axis < 3; ++axis, ++channel) {
        float sample;
        if (!channel->present)
            continue;
        sample = g_motnReverse ? MOTN_ReadReverseKeyframe(channel, time) : MOTN_CalculateKeyframeForTime(channel, time);
        output[axis] = ((int16_t)(((int32_t)(sample * 65536.0f))));
        if (g_motnMirror && node->kind != 4) {
            const float *const direction = kMotionMirrorDirections[node->kind];
            output[axis] = ((int16_t)(((int32_t)(((float)(output[axis])) * direction[axis] - direction[axis + 3] * 65536.0f))));
        }
    }
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const float kMotionMirrorDirections[4][6] = {{1, -1, -1, 0, 0, 0}, {-1, -1, -1, 0, 0.5f, 0}, {1, -1, 1, 0, -0.5f, 0}, {-1, -1, 1, 0, 0, 0}};
#endif
