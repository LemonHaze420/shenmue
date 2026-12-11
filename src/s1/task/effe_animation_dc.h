#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_ANIMATION_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_ANIMATION_DC_HPP
#include "shenmue_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "common/math_dc.h"
float EFFE_SampleAnimationChannel(const int32_t *channel, int32_t frame);
void EFFE_EvaluateAnimationTransform(const int32_t *animation, int32_t index, int32_t frame, Vector3 *position, Vector3i *rotation);

#endif

#endif
