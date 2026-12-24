#if !defined(__cplusplus) && !defined(SHENMUE_S1_DYNAMIC_ANIMATION_HPP)
#define SHENMUE_S1_DYNAMIC_ANIMATION_HPP
#include "common/math_dc.h"

#include <stdbool.h>
#include <stdint.h>

float InterpolateDynamicAnimationChannel(const int32_t *channel, int32_t frame);
void InterpolateDynamicAnimation(const int32_t *entry, int32_t group, int32_t frame, Vector3 *position, Vector3i *rotation);
void Script_InterpolateAndScaleAngles(ScenarioContext *context, void *rawParams);

#endif
