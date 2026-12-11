#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_HEAD_DC_HPP)
#define SHENMUE_S1_MOTION_HEAD_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_dc.h"
struct MotionHeadAngleRefs {
    int16_t *acceleration;
    int16_t *decelerationOrigin;
    int16_t *velocity;
    int16_t *previousTarget;
    int16_t *current;
};

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/motion_dc.h"

SHEN_INLINE constexpr int16_t kMotionHeadYawLimits[4] = {9102, 10012, 10922, 11832};
SHEN_INLINE constexpr float kMotionHeadRigScales[42] = {1.19999993f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f,
    0.84f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 0.59999996f, 1.50000000f, 0.84f, 1.00000000f, 0.84f, 1.00000000f, 0.7f, 1.00000000f,
    1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f,
    1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f};
SHEN_INLINE constexpr float kMotionHeadAccelerationScales[9] = {
    1.19999993f, 1.27999997f, 1.19999993f, 1.07999992f, 1.13999999f, 1.09999990f, 1.05999994f, 1.09999990f, 1.09999990f};
SHEN_INLINE constexpr int16_t kMotionHeadAccelerationLimits[9] = {640, 1024, 336, 384, 768, 256, 336, 640, 117};
SHEN_INLINE constexpr float kMotionHeadCurveBias[3] = {0.089999996f, 0.099999994f, 0.08f};

void MOTN_BindHeadAngleRefs(MotionHeadAngleRefs *refs, int32_t type);
void MOTN_UpdateHeadAngle(MotionHeadAngleRefs *refs, SHEN_CONST int16_t *target, int16_t *output, int32_t type);
void MOTN_ClampHeadAngles(int16_t *yaw, int16_t *pitch);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
SHEN_INLINE constexpr int16_t kMotionHeadYawLimits[4] = {9102, 10012, 10922, 11832};
SHEN_INLINE constexpr float kMotionHeadRigScales[46] = {1.4f, 1.0f, 1.1999999f, 1.0f, 1.1999999f, 1.0f, 1.1999999f, 1.0f, 1.04f, 1.0f, 1.1999999f, 1.0f,
    1.1999999f, 1.0f, 0.79999995f, 1.1999999f, 1.04f, 1.0f, 1.04f, 1.0f, 0.9f, 1.0f, 1.1999999f, 1.0f, 1.1999999f, 1.0f, 1.1999999f, 1.0f, 1.1999999f, 1.0f,
    1.1999999f, 1.0f, 1.1999999f, 1.0f, 1.1999999f, 1.0f, 1.1999999f, 1.0f, 1.1999999f, 1.0f, 1.1999999f, 1.5f, 1.1999999f, 1.0f, 1.1999999f, 1.0f};
SHEN_INLINE constexpr float kMotionHeadAccelerationScales[9] = {1.1999999f, 1.28f, 1.2399999f, 1.0799999f, 1.14f, 1.1199999f, 1.06f, 1.0999999f, 1.0999999f};
SHEN_INLINE constexpr int16_t kMotionHeadAccelerationLimits[9] = {640, 1024, 512, 384, 768, 352, 336, 640, 288};
SHEN_INLINE constexpr float kMotionHeadCurveBias[3] = {0.089999996f, 0.099999994f, 0.08f};

uint32_t MOTN_ProcessHeadStopFlag(MotionInformationWork *motion, int32_t type, int32_t action);
uint32_t MOTN_ProcessHeadAccelerationFlag(MotionInformationWork *motion, int32_t type, int32_t action);
uint32_t MOTN_ProcessHeadDecelerationFlag(MotionInformationWork *motion, int32_t type, int32_t action);
void MOTN_ReadHeadAngleAcceleration(
    int32_t type, int32_t direction, int16_t target, int16_t previous, int16_t current, int16_t decelerationOrigin, int16_t *limit, float *scale);
void MOTN_BindHeadAngleRefs(MotionHeadAngleRefs *refs, int32_t type);
void MOTN_UpdateHeadAngle(MotionHeadAngleRefs *refs, SHEN_CONST int16_t *target, int16_t *output, int32_t type);
void MOTN_ClampHeadAngles(int16_t *yaw, int16_t *pitch);
void MOTN_ClampUpperBodyYaw(int16_t *yaw);
#endif

void MOTN_UpdateLegacyHeadAngles(const int16_t *targetYaw, const int16_t *targetPitch, int16_t *yaw, int16_t *pitch);

#endif
