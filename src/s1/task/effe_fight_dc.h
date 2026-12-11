#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_FIGHT_HPP)
#define SHENMUE_S1_TASK_EFFE_FIGHT_HPP

#include "shenmue_dc.h"
#include "common/math_dc.h"
#include <stdbool.h>
#include <stdint.h>

#include <string.h>

struct VFFightGroundEffectRecord {
    int16_t taskSlot SHEN_DEFAULT(-1);
    uint16_t framesRemaining SHEN_DEFAULT(0);
    float probability SHEN_DEFAULT(0.0f);
};


struct VFFightGroundEffectConfig {
    float velocityRange;
    float unused;
    float probability;
    uint8_t particleCount;
    uint8_t variant;
};

#if SHENMUE_IS_DC && SHENMUE_IS_S1
SHEN_INLINE constexpr SHEN_ARRAY(VFFightGroundEffectConfig, 6, kVFFightGroundEffectConfigs) = {SHEN_ARRAY_BEGIN{0.01f, 0.02f, 0.19999999f, 10, 75},
    {0.01f, 0.02f, 0.19999999f, 10, 75}, {0.01f, 0.02f, 0.19999999f, 10, 75}, {0.005f, 0.17999999f, 0.29999998f, 25, 40}, {0.02f, 0.08f, 0.19999999f, 20, 40},
    {0.0139999995f, 0.0139999995f, 0.19999999f, 8, 80} SHEN_ARRAY_END};
#else
SHEN_INLINE constexpr SHEN_ARRAY(VFFightGroundEffectConfig, 6, kVFFightGroundEffectConfigs) = {SHEN_ARRAY_BEGIN{0.01f, 0.02f, 0.2f, 10, 75},
    {0.01f, 0.02f, 0.2f, 10, 75}, {0.01f, 0.02f, 0.2f, 10, 75}, {0.005f, 0.18f, 0.3f, 25, 40}, {0.02f, 0.08f, 0.2f, 20, 40},
    {0.014f, 0.014f, 0.2f, 8, 80} SHEN_ARRAY_END};

#endif

SHEN_INLINE constexpr SHEN_ARRAY(Vector3, 10, kVFFightGroundEffectColours) = {SHEN_ARRAY_BEGIN{0.0f, 0.0f, 0.0f}, {3.0f, 3.0f, 3.0f}, {5.0f, 5.0f, 5.0f},
    {8.0f, 8.0f, 7.0f}, {6.0f, 6.0f, 6.0f}, {5.0f, 4.0f, 3.0f}, {5.0f, 4.0f, 2.0f}, {10.0f, 10.0f, 9.0f}, {8.0f, 8.0f, 7.0f},
    {6.0f, 6.0f, 5.0f} SHEN_ARRAY_END};

extern const SHEN_ARRAY(uint8_t, 12, kVFFightGroundEffectColourByTimeAndArea);

#endif
