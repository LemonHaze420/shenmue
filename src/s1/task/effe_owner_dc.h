#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_OWNER_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_OWNER_DC_HPP
#include "shenmue_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/wind_dc.h"
#include "s1/task/wexe_dc.h"

#define WEATHER_ICAR ((shen_name)(SHEN_NAME4('I', 'C', 'A', 'R')))
WeatherDateSchedule *Weather_CreateDateSchedule(int32_t baseYear);
#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
extern WeatherDateSchedule *g_weatherDateSchedule;
#endif
#if SHENMUE_IS_S1
void Weather_ResetScheduleOverrides();
uint32_t Weather_GetForecastForDate(int32_t year, int32_t month, int32_t day);
void WEXE_InterpolateWeatherOverride(int32_t channel);
extern Vector3 g_weatherEffectScratch;
void EFFE_UpdateWeatherDrawBits(int32_t enabled);
void Weather_UpdateWCCPClipSet0();
void Weather_UpdateWCCPClipSet1();
void Weather_SetScheduleOverride(int32_t channel, int32_t enabled, float value);
#endif
float Weather_ReadScheduleCloudIntensity(SHEN_CONST WeatherDateSchedule *schedule);
float Weather_ReadScheduleRainIntensity(SHEN_CONST WeatherDateSchedule *schedule);
float Weather_ReadScheduleSnowIntensity(SHEN_CONST WeatherDateSchedule *schedule);
float Weather_ReadScheduleForecastIntensity(SHEN_CONST WeatherDateSchedule *schedule);
void Weather_ReadScheduleDateTime(WeatherDateSchedule *schedule, int32_t year, int32_t month, int32_t day, int32_t hour, int32_t minute);
void Weather_ReadScheduleCursor(WeatherScheduleCursor *cursor, uint32_t dateTime);
uint32_t Weather_ReadScheduleWindAngle(SHEN_CONST WeatherDateSchedule *schedule);
float Weather_ReadScheduleWindStrength(SHEN_CONST WeatherDateSchedule *schedule);

struct WeatherFixc {
    int32_t type;
    void *data;
    void *windLinks;
};
struct ActiveWeatherNode {
    ActiveWeatherNode *previous;
    ActiveWeatherNode *next;
    int32_t type;
    WeatherFixc *weather;
};
struct WeatherWindLink {
    WeatherWindLink *previous;
    WeatherWindLink *next;
    int32_t type;
    WeatherWindData *wind;
};

#define WEATHER_WIND ((shen_name)(SHEN_NAME4('W', 'I', 'N', 'D')))
#define WEATHER_WIND_LINK ((shen_name)(SHEN_NAME4('D', 'L', 'S', 'T')))
#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
extern WeatherWindLink *g_weatherWindLinks;
extern ActiveWeatherNode *g_activeWeatherNodes;
#endif
void EFFE_ClearWords(int32_t *word, int32_t *last);
void WIND_SetStrengthDivisor(WeatherWindData *wind, float divisor);
WeatherWindData *EFFE_AllocateWind();
void AttachWind(WeatherFixc *weather, WeatherWindData *wind);
void WIND_SetAngle(WeatherWindData *wind, int32_t angle);
void WIND_SetStrength(WeatherWindData *wind, float strength);
void WIND_SetAngleOverFrames(WeatherWindData *wind, int32_t angle, int32_t frames);
void WIND_SetStrengthOverFrames(WeatherWindData *wind, float strength, int32_t frames);
void EFFE_DetachWeatherWind(WeatherFixc *weather, WeatherWindData *wind);

struct WeatherCaraData {
    WeatherNodeData *rainPrimary;
    WeatherNodeData *rainSecondary;
    WeatherNodeData *snowPrimary;
    WeatherNodeData *snowSecondary;
    WeatherNodeData *windSystem;
    WeatherNodeData *windSecondary;
    int32_t fieldOfView;
};

#define WEATHER_FIXC ((shen_name)(SHEN_NAME4('F', 'I', 'X', 'C')))
#define WEATHER_CARA ((shen_name)(SHEN_NAME4('C', 'A', 'R', 'A')))

extern WeatherNodeData *g_weatherNodeHead;
extern int32_t g_effePauseState;
extern Task *g_effeTask;
extern int32_t g_effectsTaskState;
extern float g_weatherFarRange, g_weatherNearRange, g_weatherCameraHeight, g_weatherFrameStep;
void EFFE_UpdateWeatherGeometry(TaskData *);
void EFFE_InitializeWeatherCamera(float nearRange, float farRange, float height, float step);
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_DC_MODS)
#if SHENMUE_DC_MODS

#define EFFE_DrawWeatherNodes EFFE_DrawModdedWeatherNodes
#endif
#endif
void EFFE_DrawWeatherNodes(void *nodes);
WeatherFixc *EFFE_AllocateWeatherCara(int32_t fieldOfView);
WeatherCaraData *EFFE_AllocateCara(int32_t fieldOfView);
extern WeatherFixc *g_tmpWeatherData;
extern int32_t g_effeWeatherFlag;
#if SHENMUE_IS_S1
void EFFE_Init();
void EFFE_RestoreTemporaryWeather();
void EFFE_EnsureTemporaryWeather();
void EFFE_DetachTemporaryWeather();
#if defined(SHENMUE_S1_SHC)
float Weather_GetPublishedAmbient(void);
void Weather_SetPublishedAmbient(float ambient);
float Weather_GetPublishedIntensity(void);
void Weather_SetPublishedIntensity(float intensity);
#else
extern float g_weatherPublishedAmbient, g_weatherPublishedIntensity;
#endif
extern uint32_t g_weatherInstructionFlags;
#endif
#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
extern int32_t g_isWeatherSystemAvailable;
extern int32_t g_weatherLastYear, g_weatherLastMonth, g_weatherLastDay, g_weatherLastHour, g_weatherLastMinute;
extern WeatherAirData *g_weatherAir;
extern int32_t g_weatherFogEnabled, g_weatherCloudEnabled, g_weatherLightingEnabled;
#endif
void EFFE_InitializeWeatherTables();
void EFFE_RestoreWeather(WeatherFixc *weather);
void EFFE_DetachWeather(WeatherFixc *weather);
void EFFE_UpdateWeatherTask(TaskData *);
void EFFE_UpdateWeatherWindLinks();
void EFFE_UpdateWeatherNodes();
void EFFE_UpdateWeatherAir();

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
extern uint32_t g_rainEffectOffset, g_rainUpdateOffset;
extern float g_rainParticleWidth, g_rainParticleHeight, g_snowParticleSize, g_rippleParticleSize;
extern Vector3 g_rainEffectVector0, g_rainEffectVector1, g_snowEffectVector0, g_snowEffectVector1;
extern uint32_t g_weatherColourRampValue;
#endif
void EFFE_InitializeRainSystems(WeatherFixc *weather, float intensity);
void EFFE_InitializeSnowSystems(WeatherFixc *weather, float intensity);
void EFFE_InitializeRippleSystems(WeatherFixc *weather, float intensity);
void EFFE_FreeRainPool(WeatherNodeData *node);
void EFFE_FreeSnowPool(WeatherNodeData *node);
void EFFE_FreeRipplePool(WeatherNodeData *node);
void EFFE_FreeWeatherNode(WeatherNodeData *node);
#if SHENMUE_IS_S1
void EFFE_FreeSnowNode(WeatherNodeData *node);
#endif
void EFFE_FreeRainSystems(WeatherFixc *weather);
void EFFE_FreeSnowSystems(WeatherFixc *weather);
void EFFE_FreeRippleSystems(WeatherFixc *weather);
void EFFE_SetWeatherRainCount(WeatherFixc *weather, float intensity);
void EFFE_SetWeatherSnowCount(WeatherFixc *weather, float intensity);
void EFFE_SetWeatherRippleCount(WeatherFixc *weather, float intensity);
void EFFE_ApplyWeatherRainIntensity(WeatherFixc *weather, float intensity, int32_t steps);
void EFFE_ApplyWeatherSnowIntensity(WeatherFixc *weather, float intensity, int32_t steps);
void EFFE_ApplyWeatherRippleIntensity(WeatherFixc *weather, float intensity, int32_t steps);
void EFFE_SetWeatherRainSeed(WeatherFixc *weather, uint32_t colour);
void EFFE_SetWeatherSnowSeed(WeatherFixc *weather, uint32_t colour);
void EFFE_SetWeatherRippleColour(WeatherFixc *weather, uint32_t colour);
void EFFE_SetWeatherRainDimensions(WeatherFixc *weather, float width, float height);
void EFFE_SetWeatherSnowSize(WeatherFixc *weather, float size);
void EFFE_SetWeatherRippleSize(WeatherFixc *weather, float size);
void EFFE_SetWeatherRainVectors(WeatherFixc *weather, const Vector3 *velocity, const Vector3 *range);
void EFFE_SetWeatherSnowVectors(WeatherFixc *weather, const Vector3 *velocity, const Vector3 *range);
void EFFE_LinkWeatherNode(WeatherNodeData *node);
WeatherNodeData *EFFE_AllocateCameraVolume(const Vector3 *center, float extent, float volumeFactor, bool clipped);
WeatherNodeData *EFFE_AllocateWeatherVolume(const Vector3 *center, float x, float y, float z);
void EFFE_UpdateWeatherOwner(WeatherFixc *weather);
#if SHENMUE_IS_S1
#define WEATHER_FIXG ((shen_name)(SHEN_NAME4('F', 'I', 'X', 'G')))
#endif

extern const uint32_t kWeatherParticleCosts[2][2];
extern const uint32_t kWeatherParticleRates[2][2];

extern const uint32_t kWeatherAngleWeights[16][9];
#define WEATHER_TMP0 ((shen_name)(SHEN_NAME4('T', 'M', 'P', '0')))
#define WEATHER_TMP1 ((shen_name)(SHEN_NAME4('T', 'M', 'P', '1')))

#endif
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/wexe_dc.h"
#include "s1/task/wind_dc.h"

#define g_weatherAirMode g_weatherLightingEnabled
Task *EFFE_Init();

#endif

#endif
