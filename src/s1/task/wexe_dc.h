#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_WEXE_HPP)
#define SHENMUE_S1_TASK_WEXE_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "common/math_dc.h"

#define FOG_CHUNK ((shen_name)(SHEN_NAME4('F', 'O', 'G', ' ')))
#define FOG_BACKGROUND ((shen_name)(SHEN_NAME4('B', 'A', 'C', 'K')))
enum { kFogTableEntrySize = 0x50 };
struct FogTableFogChunk {
    uint32_t token;
    uint32_t next;
    float red;
    float green;
    float blue;
    uint32_t colour;
    int32_t mode;
};
struct FogTableBackgroundChunk {
    uint32_t token;
    uint32_t next;
    uint32_t cloudColours[4];
    uint32_t overrideClearColour;
    uint32_t showSkyTexture;
    uint32_t shouldOverrideClearColour;
    uint32_t scrollTextureReference;
};


void Weather_ProcessFogMode(const SHEN_BYTE *entry);
void SetFogMode(int32_t mode);

#if SHENMUE_IS_PC || (SHENMUE_IS_DC && SHENMUE_IS_S1)
extern const uint32_t kWeatherFcasInterpolation[2];
#endif
#if SHENMUE_IS_PC || (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))

struct WeatherScheduleCursor {
    const uint32_t *records;
    const uint32_t *current;
    uint32_t count;
    float fraction;
    float intensity;
};
struct WeatherWindMonth {
    const uint8_t *days;
    uint32_t count;
};
struct WeatherWindYear {
    const WeatherWindMonth *months;
    uint32_t count;
};
struct WeatherDateSchedule {
    int32_t baseYear;
    int32_t year;
    int32_t month;
    int32_t day;
    WeatherScheduleCursor *cloud;
    WeatherScheduleCursor *rain;
    WeatherScheduleCursor *snow;
    WeatherScheduleCursor *forecast;
    const WeatherWindYear *wind;
    uint32_t windYears;
    uint32_t retained28;
    float retained2c;
#if SHENMUE_IS_S1
    const uint32_t *forecastRecords;
    uint32_t forecastRecordCount;
#endif
};

SHEN_INLINE constexpr uint8_t kWeatherWindDays[90] = {0x09, 0x07, 0x07, 0x07, 0x08, 0x08, 0x07, 0x05, 0xb8, 0x0a, 0x09, 0xf9, 0xf9, 0x15, 0xf4, 0xa7, 0xbc,
    0x06, 0x08, 0x18, 0x15, 0x07, 0xab, 0xac, 0x0a, 0x07, 0x54, 0x53, 0xb7, 0x16, 0x19, 0x08, 0xf7, 0xe7, 0x09, 0x04, 0x54, 0x04, 0x06, 0x04, 0x75, 0xbc, 0xad,
    0x35, 0xa9, 0x06, 0x08, 0x15, 0x08, 0x09, 0x07, 0x16, 0x07, 0xf5, 0xaa, 0xbc, 0xb9, 0xb8, 0x06, 0xf9, 0x07, 0xa4, 0xba, 0xb7, 0xbb, 0x09, 0x08, 0x0b, 0x0e,
    0x08, 0x45, 0xf5, 0xa9, 0x08, 0x06, 0x06, 0x0a, 0x34, 0x08, 0x46, 0x04, 0x05, 0xac, 0xad, 0x08, 0x87, 0x56, 0x07, 0x9a, 0x0b};
SHEN_INLINE constexpr WeatherWindMonth kWeatherWindMonths[12] = {{kWeatherWindDays, 31}, {kWeatherWindDays + 31, 28}, {kWeatherWindDays + 59, 31},
    {kWeatherWindDays, 31}, {kWeatherWindDays + 59, 31}, {kWeatherWindDays, 31}, {kWeatherWindDays + 59, 31}, {kWeatherWindDays, 31},
    {kWeatherWindDays + 59, 31}, {kWeatherWindDays, 31}, {kWeatherWindDays + 59, 31}, {kWeatherWindDays, 31}};
extern const WeatherWindYear kWeatherWindYears[3];
#define WEATHER_WDAT ((shen_name)(SHEN_NAME4('W', 'D', 'A', 'T')))
#define WEATHER_WIT1 ((shen_name)(SHEN_NAME4('W', 'I', 'T', '1')))
#define WEATHER_WIT2 ((shen_name)(SHEN_NAME4('W', 'I', 'T', '2')))
#define WEATHER_WIT3 ((shen_name)(SHEN_NAME4('W', 'I', 'T', '3')))
#define WEATHER_WIT4 ((shen_name)(SHEN_NAME4('W', 'I', 'T', '4')))
#endif

struct WeatherDataEntry {
    float intensity;
    float targetIntensity;
    float incrementStep;
    int32_t currentStep;
    int32_t maxStepCount;
};




#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#define TASK_LFLT ((shen_name)(SHEN_NAME4('L', 'F', 'L', 'T')))
SHEN_INLINE constexpr float kWeatherInterpolationEpsilon = 1.1920929e-07f;
extern int32_t g_weatherBudgetEnabled;
float Weather_GetInterpolationValue(WeatherDataEntry *entry);
float Weather_InterpolateFloat(float first, float second, float amount);
float Weather_GetInterpolationTarget(WeatherDataEntry *entry);
int32_t IsWeatherEntryInterpolating(const WeatherDataEntry *entry);
int32_t Weather_GetInterpolationStepsRemaining(const WeatherDataEntry *entry);
WeatherDataEntry *Weather_AllocateInterpolation();
int32_t Weather_AdvanceInterpolation(WeatherDataEntry *entry);
#endif

extern int32_t g_weatherMode;
extern int32_t g_wdatFileSize;
extern void *g_wdatRoot;
extern void *g_cloudNode;
extern void *g_rainNode;
extern void *g_snowNode;
extern int32_t g_cloudCount;
extern int32_t g_rainCount;
extern int32_t g_snowCount;
extern void *g_forecastNode;
extern int32_t g_forecastCount;
extern int32_t g_weatherForecastValue;
extern int32_t g_disableWeather;
extern int32_t g_shouldReadWeatherForDateTime;
extern uint32_t g_weatherPreviousOperand;
extern Task *g_weatherExecuteTask;
extern WeatherDataEntry *g_cloudGameData;
extern WeatherDataEntry *g_fcasGameData;
extern WeatherDataEntry *g_activeRainEntry;
extern WeatherDataEntry *g_activeSnowEntry;
extern WeatherDataEntry *g_activeWindEntry;
extern float g_rainSpawnScale;
extern float g_rainVisualBlend;
extern int32_t g_activeWeatherOverrides;
extern int32_t g_pendingWeatherOverrides;
extern int32_t g_pendingWeatherClearOverrides;
extern int32_t g_allowWeatherOverrideValues;
extern float g_overrideCloudIntensity;
extern float g_overrideRainIntensity;
extern float g_overrideSnowIntensity;

struct WeatherCameraState {
    Vector3 previousEye;
    Vector3 previousTarget;
    Vector3 previousDirection;
    Vector3 eye;
    Vector3 target;
    Vector3 direction;
};



extern WeatherCameraState *g_weatherCameraState;
WeatherCameraState *ICAR();
extern uint32_t g_weatherWccpClipSet0;
extern uint32_t g_weatherWccpClipSet1;
void WEXE_UpdateWeatherCameraPosition();
#if SHENMUE_IS_DC && SHENMUE_IS_S1
void WEXE_LoadWccpClipSet(const void *sourceRecords, int32_t count, uint32_t setIndex);
void WEXE_ReleaseWccpClipSet(uint32_t setIndex);
void WEXE_SetWccpClipSetEnabled(int32_t value, uint32_t setIndex);
void WEXE_SetWccpClipRecordActive(int32_t recordIndex, int32_t value, uint32_t setIndex);
WeatherClipRecord *WEXE_GetWccpClipRecords(uint32_t setIndex);
int32_t WEXE_GetWccpClipSetEnabled(uint32_t setIndex);
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
void WEXE_LoadWccpClipSet(const void *sourceRecords, int32_t count);
void WEXE_ReleaseWccpClipSet(void);
void WEXE_SetWccpClipSetEnabled(int32_t value);
void WEXE_SetWccpClipRecordActive(int32_t recordIndex, int32_t value);
#else
bool WEXE_LoadWccpClipSet(uint32_t setIndex, const void *sourceRecords, uint32_t count);
void WEXE_ReleaseWccpClipSet(uint32_t setIndex);
void WEXE_SetWccpClipSetEnabled(uint32_t setIndex, uint32_t value);
void WEXE_SetWccpClipRecordActive(uint32_t setIndex, int32_t recordIndex, uint32_t value);
#endif
void WEXE_SetWccpClipSet0(uint32_t value);
void WEXE_SetWccpClipSet1(uint32_t value);
void Weather_ResetWCCPClipSet0();
void Weather_ResetWCCPClipSet1();

struct WeatherOverrideInterpolation {
    int32_t stepsRemain;
    float curr;
    float step;
    float target;
};

extern WeatherOverrideInterpolation g_cloudOverrideInterpolation;
extern WeatherOverrideInterpolation g_rainOverrideInterpolation;
extern WeatherOverrideInterpolation g_snowOverrideInterpolation;

enum { kWeatherOverrideCloud = 1 };
enum { kWeatherOverrideRain = 2 };
enum { kWeatherOverrideSnow = 4 };
enum { kWeatherOverrideDual = 8 };

void WEXE_ReadDataForDateTime(uint32_t year, uint32_t month, uint32_t day, uint32_t hour, uint32_t minute);
void WEXE_SetInterpolatedWeatherOverride(int32_t weatherType, int32_t allowOverrides, int32_t stepsRemain, float targetIntensity);
void TaskUtil_InitStaticSize(intptr_t taskData);

extern float g_fogR;
extern float g_fogG;
extern float g_fogB;
extern uint32_t g_fogColour;
extern int32_t g_bFogEnabled;
extern uint32_t g_cloudXY[4];
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
extern float g_fogIntensityTable[128];
void FOG_InitFog();
void EFFE_InitializeMapParticleBudget(void *chunk);
void SetFogNearDistance(float distance);
void SetFogFarDistance(float distance);
void SetFogIntensity(float intensity);
void SetFogColour(uint32_t colour);
#endif
extern float g_fogRenderNearDistance;
extern float g_fogRenderFarDistance;
extern float g_fogMaximumDistance;
extern uint32_t g_lastSetFogColour;
extern Vector3 g_normalizedFogColour;

void Weather_SetWeatherDataByMode(int32_t mode);
Task *WEXE_Init();
void WEXE_Destroy();
void Weather_Tick(TaskData *taskData);
int32_t Weather_AdvanceWeatherEntry(WeatherDataEntry *entry);
void Weather_ResetInterpolation(WeatherDataEntry *entry, float intensity);
void Weather_ApplyWeatherEntry(WeatherDataEntry *entry, float intensity, int32_t stepCount);
void WEXE_ApplyCloudGameData(float intensity, int32_t stepCount);
void WEXE_ApplyRainGameData(float intensity, int32_t stepCount);
void WEXE_ApplySnowGameData(float intensity, int32_t stepCount);
void WEXE_ApplyWindGameData(float intensity, int32_t stepCount);
void WEXE_ApplyFcasGameData(float intensity, int32_t stepCount);
float WEXE_GetCloudIntensity();

float Weather_GetCLUDIntensity();
float WEXE_GetRainIntensity();
float WEXE_GetSnowIntensity();
float WEXE_GetWindIntensity();
int32_t Weather_GetCurrentWeatherEffectMode();
void Fog_DoFogEffectsTask(intptr_t taskData);
void Script_ProcessFogFromTable(ScenarioContext *context, void *rawParams);
void AllocateWEDT();
void Weather_ReadChunks(void *fileData);
int32_t GetFCAS();

void Fog_ApplySpecialSettings();

#if SHENMUE_IS_DC && SHENMUE_IS_S1
SHEN_INLINE constexpr shen_name WEATHER_DATABASE = SHEN_NAME4('W', 'D', 'A', 'T');
SHEN_INLINE constexpr shen_name WEATHER_CLOUD = SHEN_NAME4('C', 'L', 'U', 'D');
SHEN_INLINE constexpr shen_name WEATHER_RAIN = SHEN_NAME4('R', 'A', 'I', 'N');
SHEN_INLINE constexpr shen_name WEATHER_SNOW = SHEN_NAME4('S', 'N', 'O', 'W');
SHEN_INLINE constexpr shen_name WEATHER_FORECAST = SHEN_NAME4('F', 'C', 'A', 'S');
#define TASK_WEDT ((shen_name)(SHEN_NAME4('W', 'E', 'D', 'T')))
struct WeatherChunkHeader {
    shen_name tag;
    int32_t size;
};

void InitializeWeatherStartup();

#endif

#endif
