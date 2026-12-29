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

void MOTN_BindHeadAngleRefs(MotionHeadAngleRefs *refs, int32_t type);
void MOTN_UpdateHeadAngle(MotionHeadAngleRefs *refs, SHEN_CONST int16_t *target, int16_t *output, int32_t type);
void MOTN_ClampHeadAngles(int16_t *yaw, int16_t *pitch);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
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
