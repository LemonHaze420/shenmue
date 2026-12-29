#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_SIMULATION_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_SIMULATION_DC_HPP
#include "shenmue_dc.h"

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "s1/task/effe_weather_dc.h"

int32_t EFFE_GetRainCountMode(const WeatherNodeData *node);
void UpdateRainDrift(WeatherNodeData *node, const Vector3 *forces);
void UpdateRainOrientation(WeatherNodeData *node, const Vector3 *previousTarget, const Vector3 *target);
void UpdateClippedRainParameters(WeatherNodeData *node, float intensity, int32_t layer);
void UpdateClippedRippleParameters(float intensity);

void UpdateCameraRain(WeatherNodeData *node, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *forces);
void UpdateCameraRippleBudget(WeatherNodeData *node, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *forces);
void UpdateClippedCameraRain(WeatherNodeData *node, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *forces, int32_t layer);
void UpdateRippleBucket(WeatherNodeData *node, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *forces);

#pragma inline(SetRippleCameraHeight)
static void SetRippleCameraHeight(WeatherNodeData *node, float eyeY) {
    node->ripple.cameraEyeY = eyeY;
}
#endif

#endif
