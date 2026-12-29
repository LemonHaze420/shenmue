#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_WEATHER_UTILS_DC_HPP)
#define SHENMUE_S1_TASK_WEATHER_UTILS_DC_HPP
#include "shenmue_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/effe_owner_dc.h"
#include "s1/task/effe_weather_dc.h"
#include "s1/task/scen/scen_dc.h"
#define WEATHER_FIX4 ((shen_name)(SHEN_NAME4('F', 'I', 'X', '4')))
#define WEATHER_FIXG ((shen_name)(SHEN_NAME4('F', 'I', 'X', 'G')))
#define WEATHER_FV4 ((shen_name)(SHEN_NAME4('F', 'V', '4', '_')))
void EFFE_AttachWindData(void *wind);
void EFFE_DetachWindData(void *wind);
void EFFE_DetachWeatherWindData();
void Weather_SetForcedRainValue(float intensity);
void Weather_SetForcedSnowValue(float intensity);

WeatherSnowPrism *EFFE_AllocateWeatherPrism(const Vector2 *corners, float minimumY, float maximumY);
void EFFE_BuildPrismBounds(WeatherSnowPrism *, const Vector2 *, const Vector2 *, const Vector2 *, const Vector2 *, float, float);
void EFFE_ProcessWeather(float intensity);
void EFFE_FreeRainRenderData();
void EFFE_FreeSnowRenderData();
void EFFE_FreeRippleRenderData();
void Weather_TickPerSystemValues(float intensity);
void SetRainEffectOffset(uint32_t colour);
void Weather_UpdateRainOffset(uint32_t colour);
void Weather_UpdateColourRamp(uint32_t colour);
void EFFE_SetRainParticleSize(float width, float height);
void EFFE_SetRippleParticleSize(float size);
void EFFE_SetRainEffectVectors(const Vector3 *velocity, const Vector3 *range);
void EFFE_AttachWeatherWindData();
void Weather_SetForcedWindValue(float intensity);

void EFFE_ScriptWeatherUtilsForFIXC(ScenarioContext *context, void *rawParams);
void EFFE_FreeWeatherFixc(WeatherFixc *weather);
void AllocFIXC();

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/math_dc.h"
#include "s1/task/scen/scen_dc.h"
void Weather_SetSystemAvailable(int32_t available);
int32_t Weather_GetSystemAvailable();
void EFFE_ScriptWeatherUtilsForFIXC(ScenarioContext *context, void *rawParams);
void EFFE_ProcessWeather(float intensity);
void EFFE_FreeRainRenderData();
void Weather_SetForcedRainValue(float intensity);
void SetRainEffectOffset(uint32_t colour);
void EFFE_SetRainParticleSize(float width, float height);
void EFFE_InitializeSnowWeatherSystems(float intensity);
void EFFE_FreeSnowRenderData();
void Weather_SetForcedSnowValue(float intensity);
void Weather_UpdateRainOffset(uint32_t colour);
void EFFE_SetSnowSize(float size);
void Weather_TickPerSystemValues(float intensity);
void EFFE_FreeRippleRenderData();
#if defined(SHENMUE_S1_SHC)
void Weather_SetForcedWindValue(float intensity);
void EFFE_AttachWeatherWindData();
#endif
void Weather_UpdateColourRamp(uint32_t colour);
void EFFE_SetRippleParticleSize(float size);
void EFFE_AttachWindData(void *wind);
void EFFE_DetachWindData(void *wind);
void EFFE_DetachWeatherWindData();
void EFFE_SetSecondaryClipQuad(const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);

void EFFE_SetRainEffectVectors(const Vector3 *velocity, const Vector3 *range);
void EFFE_SetSnowVectors(const Vector3 *velocity, const Vector3 *range);

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void EFFE_SetRainClipQuad(const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetSnowClipQuad(const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetWindClipQuad(const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
#endif

#endif
