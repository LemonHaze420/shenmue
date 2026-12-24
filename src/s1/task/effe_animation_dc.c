#include "common/types_dc.h"
#include "shenmue_dc.h"
#include "s1/task/effe_animation_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

float EFFE_SampleAnimationChannel(const int32_t *channel, int32_t frame) {
    float value;
    float delta;
    const int32_t count = *channel++;
    int32_t key = 1;
    for (; key < count; ++key) {
        if (frame < channel[key * 2])
            break;
    }
    if (key == count)
        return u32AsFloat((uint32_t)(channel[(count - 1) * 2 + 1]));
    {
const int32_t *const previous = channel + (key - 1) * 2;
    const int32_t *const next = channel + key * 2;
    value = u32AsFloat((uint32_t)(previous[1]));
    delta = ((float)(frame - previous[0])) * (u32AsFloat((uint32_t)(next[1])) - value);
    return value + delta / ((float)(next[0] - previous[0]));

}
}

void EFFE_EvaluateAnimationTransform(const int32_t *animation, int32_t index, int32_t frame, Vector3 *position, Vector3i *rotation) {
    int32_t node;
    int32_t *channel;
    for (node = 0; node < index; ++node)
        animation = ((const int32_t *)(((const SHEN_BYTE *)(animation)) + *animation));
    channel = animation + 1;
    position->x = EFFE_SampleAnimationChannel(channel, frame);
    channel += *channel * 2 + 1;
    position->y = EFFE_SampleAnimationChannel(channel, frame);
    channel += *channel * 2 + 1;
    position->z = EFFE_SampleAnimationChannel(channel, frame);
    channel += *channel * 2 + 1;
    rotation->x = ((int32_t)((EFFE_SampleAnimationChannel(channel, frame) / 360.0f) * 65536.0f));
    channel += *channel * 2 + 1;
    rotation->y = ((int32_t)((EFFE_SampleAnimationChannel(channel, frame) / 360.0f) * 65536.0f));
    channel += *channel * 2 + 1;
    rotation->z = ((int32_t)((EFFE_SampleAnimationChannel(channel, frame) / 360.0f) * 65536.0f));
}

#endif
