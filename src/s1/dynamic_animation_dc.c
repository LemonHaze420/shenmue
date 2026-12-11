#include "shenmue_dc.h"
#include "s1/dynamic_animation_dc.h"
#include "s1/task/scen/arguments_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/pack_retail_dc.h"
#else
#include "s1/task/pack_base_dc.h"
#endif
#endif

#include <string.h>
#include "common/float_bits_dc.h"

#define DYNA_FLOAT(value) (*((const float *)(&(value))))

typedef struct DynamicAnimationKey {
    int32_t frame;
    float value;
} DynamicAnimationKey;

float InterpolateDynamicAnimationChannel(const int32_t *channel, int32_t frame) {
    int32_t key;
    const int32_t count = *channel++;
    const DynamicAnimationKey *const keys = ((const DynamicAnimationKey *)(channel));
    for (key = 1; key < count; ++key) {
        if (!(frame >= keys[key].frame))
            break;
    }
    if (key == count)
        return keys[count - 1].value;
    return keys[key - 1].value +
           ((float)(frame - keys[key - 1].frame)) * (keys[key].value - keys[key - 1].value) / ((float)(keys[key].frame - keys[key - 1].frame));
}

void InterpolateDynamicAnimation(const int32_t *entry, int32_t group, int32_t frame, Vector3 *position, Vector3i *rotation) {
    int32_t index;
    for (index = 0; index < group; ++index)
        entry = ((const int32_t *)(((const SHEN_BYTE *)(entry)) + entry[0]));
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    ++entry;
    position->x = InterpolateDynamicAnimationChannel(entry, frame);
    entry = entry + entry[0] * 2 + 1;
    position->y = InterpolateDynamicAnimationChannel(entry, frame);
    entry = entry + entry[0] * 2 + 1;
    position->z = InterpolateDynamicAnimationChannel(entry, frame);
    entry = entry + entry[0] * 2 + 1;
    rotation->x = ((int32_t)(InterpolateDynamicAnimationChannel(entry, frame) / 360.0f * 65536.0f));
    entry = entry + entry[0] * 2 + 1;
    rotation->y = ((int32_t)(InterpolateDynamicAnimationChannel(entry, frame) / 360.0f * 65536.0f));
    entry = entry + entry[0] * 2 + 1;
    rotation->z = ((int32_t)(InterpolateDynamicAnimationChannel(entry, frame) / 360.0f * 65536.0f));
#endif
}

void Script_InterpolateAndScaleAngles(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    const SHEN_BYTE *entry;
    entry = ((const SHEN_BYTE *)(PACK_GetCurrentDYNAChunk()));
    entry = MAPINFO_FindNativeChunk(((shen_name *)(words[4])), ((SHEN_BYTE *)(entry + 8)));
    InterpolateDynamicAnimation(((const int32_t *)(entry + 8)), ((int32_t)(words[0])), ((int32_t)(words[1])), ((Vector3 *)(words[2])),
        ((Vector3i *)(words[3])));
#endif
}

