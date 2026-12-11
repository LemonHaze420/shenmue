#include "shenmue_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/task/weather_utils_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/effe_owner_dc.h"
#include "s1/task/effe_air_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/scrl_dc.h"
#endif

#if !SHENMUE_IS_S1
static void WeatherApplyClipQuad(const uint32_t *params, uint32_t setIndex, uint32_t groupMask) {
    float minimumY;
    float maximumY;
    Vector2 corners[4];
    corners[0].x = u32AsFloat(params[1]);
    corners[0].y = u32AsFloat(params[2]);
    corners[1].x = u32AsFloat(params[3]);
    corners[1].y = u32AsFloat(params[4]);
    corners[2].x = u32AsFloat(params[5]);
    corners[2].y = u32AsFloat(params[6]);
    corners[3].x = u32AsFloat(params[7]);
    corners[3].y = u32AsFloat(params[8]);
    minimumY = u32AsFloat(params[9]);
    maximumY = u32AsFloat(params[10]);
    EFFE_ApplyWccpClipQuad(setIndex, groupMask, corners, minimumY, maximumY);
}
#endif

#if !SHENMUE_IS_S1
static void WeatherStoreFloat(const uint32_t *params, float result) {
    float *const output = ((float *)(params[1]));
    if (output)
        *output = result;
}
#endif

void Script_GetSetWeatherSettings(ScenarioContext *context, void *rawParams) {
    const uint32_t *const params = ((const uint32_t *)(rawParams));
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#else
    int32_t *setting;
#endif
#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
    if (!context || !params)
        return;
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    switch (*((const uint32_t *)(rawParams))) {
    case 1:
        Weather_SetSystemAvailable(*((const int32_t *)(rawParams) + 1));
        break;
    case 2:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(Weather_GetSystemAvailable())));
        break;
    }
#else
    setting = &(g_isWeatherSystemAvailable);
    if (params[0] == 1)
        (*setting) = ((int32_t)(params[1]));
    else if (params[0] == 2)
        SCEN_WriteAccumulatorWord(context, ((uint32_t)((*setting))));
#endif
}

#if SHENMUE_IS_S1
void EFFE_FreeWeatherFixc(WeatherFixc *weather);
void Weather_FreeActiveAir();
WeatherAirData *Weather_GetActiveAir();
void Weather_SetLightingEnabled(int32_t enabled);
int32_t Weather_GetLightingEnabled();
void Weather_SetCloudValue(float intensity);
void Weather_SetFcasValue(float intensity);
float WEXE_GetFcasIntensity();
void Weather_SetAirTable(int32_t index, const WeatherSample *samples, int32_t count);
void Weather_SetInstructionFlags(uint32_t flags);
void Weather_ClearInstructionFlags(uint32_t flags);
uint32_t Weather_GetInstructionFlags();
void Weather_ApplyCurrentSchedule();
void Weather_ApplyScheduleSteps(int32_t steps);
void Weather_RequestScheduleRead();
int32_t Weather_GetScheduleReadRequested();
WeatherDateSchedule *Weather_GetDateSchedule();
WeatherFixc *EFFE_AllocateCaraFixc(int32_t fieldOfView);
WeatherFixc *EFFE_AllocateVolumeFixc(const Vector3 *center, float x, float y, float z);
void EFFE_ReleaseTemporaryWeather();
void Weather_SetBudgetEnabled(int32_t enabled);
void Weather_SetCloudEnabled(int32_t enabled);

void Script_WeatherTaskUtil(ScenarioContext *unused0, void *rawParams) {
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    switch (params[0]) {
    case 1:
        EFFE_InitializeAir();
        break;
    case 2:
        Weather_FreeActiveAir();
        break;
    case 3:
        Weather_SetCloudValue(((const float *)(params))[1]);
        break;
    case 4:
        WEXE_ApplyCloudGameData(((const float *)(params))[1], ((int32_t)(params[2])));
        break;
    case 5:
        *((float *)(params[1])) = WEXE_GetCloudIntensity();
        break;
    case 6:
        Weather_SetFcasValue(((const float *)(params))[1]);
        break;
    case 7:
        WEXE_ApplyFcasGameData(((const float *)(params))[1], ((int32_t)(params[2])));
        break;
    case 8:
        *((float *)(params[1])) = WEXE_GetFcasIntensity();
        break;
    case 9:
        break;
    case 10:
        Weather_SetAirTable(0, ((const WeatherSample *)(params[1])), ((int32_t)(params[2])));
        break;
    case 11:
        Weather_SetAirTable(1, ((const WeatherSample *)(params[1])), ((int32_t)(params[2])));
        break;
    case 12:
        Weather_SetAirTable(2, ((const WeatherSample *)(params[1])), ((int32_t)(params[2])));
        break;
    case 13:
        Weather_SetAirTable(3, ((const WeatherSample *)(params[1])), ((int32_t)(params[2])));
        break;
    case 14:
        *((WeatherAirData **)(params[1])) = Weather_GetActiveAir();
        break;
    case 15:
        Weather_SetLightingEnabled(((int32_t)(params[1])));
        break;
    case 17:
        *((int32_t *)(params[1])) = Weather_GetLightingEnabled();
        break;
    case 18:
        break;
    case 19:
        break;
    case 20:
        Weather_SetInstructionFlags(params[1]);
        break;
    case 21:
        Weather_ClearInstructionFlags(params[1]);
        break;
    case 22:
        *((uint32_t *)(params[1])) = Weather_GetInstructionFlags();
        break;
    case 23:
        if (params[1])
            Weather_SetInstructionFlags(0x780);
        else
            Weather_ClearInstructionFlags(0x780);
        break;
    case 24:
        if (params[1])
            Weather_SetInstructionFlags(0x1800);
        else
            Weather_ClearInstructionFlags(0x1800);
        break;
    case 25:
        if (params[1])
            Weather_SetInstructionFlags(0xc);
        else
            Weather_ClearInstructionFlags(0xc);
        break;
    case 26:
        if (params[1])
            Weather_SetInstructionFlags(0x70);
        else
            Weather_ClearInstructionFlags(0x70);
        break;
    case 27:
        Weather_LoadSky(Weather_GetActiveAir());
        break;
    case 28:
        if (params[1])
            Weather_SetInstructionFlags(0xf);
        else
            Weather_ClearInstructionFlags(0xf);
        break;
    }
}

void Script_WeatherUtils_0(ScenarioContext *context, void *rawParams) {
    WeatherDateSchedule *schedule;
    uint32_t result;
    uint32_t flags;
    float snow;
    float rain;
    float cloud;
    GameDateTime now;
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    const uint32_t *const a1 = &params[1];
    const uint32_t *const a2 = &params[2];
    const uint32_t *const a3 = &params[3];
    const uint32_t *const a4 = &params[4];
    const uint32_t *const a5 = &params[5];
    const uint32_t *const a6 = &params[6];
    switch (params[0]) {
    case 1:
        if (!*a1)
            Weather_ApplyCurrentSchedule();
        else
            Weather_RequestScheduleRead();
        break;
    case 2:
        if (!*a1)
            Weather_ApplyScheduleSteps(((int32_t)(*a2)));
        break;
    case 3:
        *((int32_t *)(*a1)) = Weather_GetScheduleReadRequested();
        break;
    case 4:
        schedule = Weather_GetDateSchedule();
        Weather_ReadScheduleDateTime(schedule, *a1, *a2, *a3, *a4, *a5);
        *((float *)(*a6)) = Weather_ReadScheduleRainIntensity(schedule);
        break;
    case 5:
        schedule = Weather_GetDateSchedule();
        Weather_ReadScheduleDateTime(schedule, *a1, *a2, *a3, *a4, *a5);
        *((float *)(*a6)) = Weather_ReadScheduleSnowIntensity(schedule);
        break;
    case 6:
        schedule = Weather_GetDateSchedule();
        Weather_ReadScheduleDateTime(schedule, *a1, *a2, *a3, *a4, *a5);
        *((float *)(*a6)) = Weather_ReadScheduleCloudIntensity(schedule);
        break;
    case 7:
        schedule = Weather_GetDateSchedule();
        Weather_ReadScheduleDateTime(schedule, *a1, *a2, *a3, *a4, *a5);
        *((float *)(*a6)) = Weather_ReadScheduleForecastIntensity(schedule);
        break;
    case 8:
        schedule = Weather_GetDateSchedule();
        Weather_ReadScheduleDateTime(schedule, *a1, *a2, *a3, *a4, *a5);
        *((uint32_t *)(*a6)) = Weather_ReadScheduleWindAngle(schedule);
        break;
    case 9:
        schedule = Weather_GetDateSchedule();
        Weather_ReadScheduleDateTime(schedule, *a1, *a2, *a3, *a4, *a5);
        *((float *)(*a6)) = Weather_ReadScheduleWindStrength(schedule);
        break;
    case 10:
        shenGetCurrentDateTime(&now);
        if (((int8_t)(now.year)) == *a1 && ((int8_t)(now.month)) == *a2 && ((int8_t)(now.day)) == *a3 && ((int8_t)(now.hours)) == *a4 &&
            ((int8_t)(now.minutes)) == *a5) {
            snow = WEXE_GetSnowIntensity();
            rain = WEXE_GetRainIntensity();
            cloud = WEXE_GetCloudIntensity();
        } else {
            schedule = Weather_GetDateSchedule();
            Weather_ReadScheduleDateTime(schedule, *a1, *a2, *a3, *a4, *a5);
            snow = Weather_ReadScheduleSnowIntensity(schedule);
            rain = Weather_ReadScheduleRainIntensity(schedule);
            cloud = Weather_ReadScheduleCloudIntensity(schedule);
        }
        if (snow > 0.0f)
            result = 3;
        else if (rain > 0.0f)
            result = 2;
        else if (cloud > 0.0f)
            result = 1;
        else
            result = 0;
        SCEN_WriteAccumulatorWord(context, result);
        break;
    case 11:
        SCEN_WriteAccumulatorWord(context, Weather_GetForecastForDate(((int32_t)(*a1)), ((int32_t)(*a2)), ((int32_t)(*a3))));
        break;
    case 12:
        flags = GetFCAS();
        result = 0;
        switch (*a1) {
        case 1:
            if (!flags)
                result = 1;
            break;
        case 2:
            if (flags & 1U)
                result = 1;
            break;
        case 3:
            if (flags & 2U)
                result = 1;
            break;
        case 4:
            if (flags & 4U)
                result = 1;
            break;
        case 5:
            if (flags & 8U)
                result = 1;
            break;
        case 0:
        default:
            result = flags;
            break;
        }
        SCEN_WriteAccumulatorWord(context, result);
        break;
    case 13:
        WEXE_SetInterpolatedWeatherOverride(((int32_t)(*a1)), ((int32_t)(*a2)), ((int32_t)(*a3)), *((const float *)(a4)));
        break;
    }
}

void Script_WeatherUtils_ForFIXC(ScenarioContext *context, void *rawParams) {
    WeatherFixc *weather;
    Vector3 center;
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    switch (params[0]) {
    case 1:
        weather = EFFE_AllocateCaraFixc(((int32_t)(params[1])));
        EFFE_RestoreWeather(weather);
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(weather)));
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    case 6:
        center.x = ((const float *)(params))[1];
        center.y = ((const float *)(params))[2];
        center.z = ((const float *)(params))[3];
        weather = EFFE_AllocateVolumeFixc(&center, ((const float *)(params))[4], ((const float *)(params))[5], ((const float *)(params))[6]);
        EFFE_RestoreWeather(weather);
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(weather)));
        break;
    case 7:
        EFFE_DetachWeather(((WeatherFixc *)(params[1])));
        EFFE_FreeWeatherFixc(((WeatherFixc *)(params[1])));
        break;
    case 8:
        weather = EFFE_AllocateWeatherCara(((int32_t)(params[1])));
        EFFE_RestoreWeather(weather);
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(weather)));
        break;
    case 9:
        EFFE_ReleaseTemporaryWeather();
        break;
    case 10:
        EFFE_DetachTemporaryWeather();
        break;
    case 11:
        EFFE_EnsureTemporaryWeather();
        break;
    case 12:
        Weather_SetBudgetEnabled(((int32_t)(params[1])));
        break;
    case 13:
        Weather_SetCloudEnabled(((int32_t)(params[1])));
        break;
    case 14:
        SetShouldLoadWeatherSprites(((int32_t)(params[1])));
        break;
    }
}
#else

void Script_WeatherTaskUtil(ScenarioContext *unused0, void *rawParams) {
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    if (params)
        WEXE_WeatherTaskUtil(params[0], params[1], params[2]);
}

void Script_WeatherUtils_0(ScenarioContext *context, void *rawParams) {
    uint32_t result;
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    if (!params)
        return;
    result = 0;
    if (WEXE_WeatherDataUtil(params[0], params[1], params[2], params[3], params[4], params[5], ((int32_t)(params[6])), &(result)) && context && context->stack)
        context->stack->accumulator = result;
}

void Script_WeatherUtils_ForFIXC(ScenarioContext *context, void *rawParams) {
    EFFE_ScriptWeatherUtilsForFIXC(context, rawParams);
}
#endif

typedef union WeatherScriptArgument {
    uint32_t u;
    float f;
} WeatherScriptArgument;

void Script_WeatherUtils(ScenarioContext *unused0, void *rawParams) {
#if SHENMUE_IS_S1
    Vector2 c0;
    Vector2 c1;
    Vector2 c2;
    Vector2 c3;
#endif
    Vector3 velocity;
    Vector3 range;
#if !SHENMUE_IS_S1
    const uint32_t *const params = ((const uint32_t *)(rawParams));
#endif
#if !SHENMUE_IS_S1
    if (!params)
        return;
#endif

    switch (((const WeatherScriptArgument *)(rawParams))[0].u) {
    case 2:
        EFFE_ProcessWeather(((const WeatherScriptArgument *)(rawParams))[1].f);
        break;
    case 3:
        EFFE_FreeRainRenderData();
        break;
    case 4:
        Weather_SetForcedRainValue(((const WeatherScriptArgument *)(rawParams))[1].f);
        break;
    case 5:
        WEXE_ApplyRainGameData(((const WeatherScriptArgument *)(rawParams))[1].f, ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)));
        break;
    case 6:
#if SHENMUE_IS_S1
        *((float *)(((const WeatherScriptArgument *)(rawParams))[1].u)) = WEXE_GetRainIntensity();
#else
        WeatherStoreFloat(params, WEXE_GetRainIntensity());
#endif
        break;
    case 7:
        SetRainEffectOffset(((const WeatherScriptArgument *)(rawParams))[1].u);
        break;
    case 8:
        break;
    case 9:
        EFFE_SetRainParticleSize(((const WeatherScriptArgument *)(rawParams))[1].f, ((const WeatherScriptArgument *)(rawParams))[2].f);
        break;
    case 10:
        break;
    case 11:
        EFFE_InitializeSnowWeatherSystems(((const WeatherScriptArgument *)(rawParams))[1].f);
        break;
    case 12:
        EFFE_FreeSnowRenderData();
        break;
    case 13:
        Weather_SetForcedSnowValue(((const WeatherScriptArgument *)(rawParams))[1].f);
        break;
    case 14:
        WEXE_ApplySnowGameData(((const WeatherScriptArgument *)(rawParams))[1].f, ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)));
        break;
    case 15:
#if SHENMUE_IS_S1
        *((float *)(((const WeatherScriptArgument *)(rawParams))[1].u)) = WEXE_GetSnowIntensity();
#else
        WeatherStoreFloat(params, WEXE_GetSnowIntensity());
#endif
        break;
    case 16:
        Weather_UpdateRainOffset(((const WeatherScriptArgument *)(rawParams))[1].u);
        break;
    case 17:
        break;
    case 18:
        EFFE_SetSnowSize(((const WeatherScriptArgument *)(rawParams))[1].f);
        break;
    case 19:
        break;
    case 20:
        Weather_TickPerSystemValues(((const WeatherScriptArgument *)(rawParams))[1].f);
        break;
    case 21:
        EFFE_FreeRippleRenderData();
        break;
    case 22:
        WEXE_ApplyWindGameData(((const WeatherScriptArgument *)(rawParams))[1].f, 0);
        break;
    case 23:
        WEXE_ApplyWindGameData(((const WeatherScriptArgument *)(rawParams))[1].f, ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)));
        break;
    case 24:
#if SHENMUE_IS_S1
        *((float *)(((const WeatherScriptArgument *)(rawParams))[1].u)) = WEXE_GetWindIntensity();
#else
        WeatherStoreFloat(params, WEXE_GetWindIntensity());
#endif
        break;
    case 25:
        Weather_UpdateColourRamp(((const WeatherScriptArgument *)(rawParams))[1].u);
        break;
    case 26:
        break;
    case 27:
        EFFE_SetRippleParticleSize(((const WeatherScriptArgument *)(rawParams))[1].f);
        break;
    case 28:
        break;
    case 29:
        EFFE_AttachWindData(g_weatherWindData);
        break;
    case 30:
#if SHENMUE_IS_S1
        EFFE_DetachWeatherWindData();
#else
        EFFE_DetachWindData(g_weatherWindData);
#endif
        break;
    case 31:
        EFFE_AttachWindData(((void *)(((const WeatherScriptArgument *)(rawParams))[1].u)));
        break;
    case 32:
#if SHENMUE_IS_S1
        EFFE_DetachWindData(((void *)(((const WeatherScriptArgument *)(rawParams))[1].u)));
#else
        if (((const WeatherScriptArgument *)(rawParams))[1].u)
            EFFE_DetachWindData(((void *)(((const WeatherScriptArgument *)(rawParams))[1].u)));
#endif
        break;
    case 33:
#if SHENMUE_IS_S1
        c0.x = ((const WeatherScriptArgument *)(rawParams))[1].f;
        c0.y = ((const WeatherScriptArgument *)(rawParams))[2].f;
        c1.x = ((const WeatherScriptArgument *)(rawParams))[3].f;
        c1.y = ((const WeatherScriptArgument *)(rawParams))[4].f;
        c2.x = ((const WeatherScriptArgument *)(rawParams))[5].f;
        c2.y = ((const WeatherScriptArgument *)(rawParams))[6].f;
        c3.x = ((const WeatherScriptArgument *)(rawParams))[7].f;
        c3.y = ((const WeatherScriptArgument *)(rawParams))[8].f;
        EFFE_SetRainClipQuad(&c0, &c1, &c2, &c3, ((const WeatherScriptArgument *)(rawParams))[9].f, ((const WeatherScriptArgument *)(rawParams))[10].f);
#else
        WeatherApplyClipQuad(params, 0, 1U);
#endif
        break;
    case 34:
#if SHENMUE_IS_S1
        c0.x = ((const WeatherScriptArgument *)(rawParams))[1].f;
        c0.y = ((const WeatherScriptArgument *)(rawParams))[2].f;
        c1.x = ((const WeatherScriptArgument *)(rawParams))[3].f;
        c1.y = ((const WeatherScriptArgument *)(rawParams))[4].f;
        c2.x = ((const WeatherScriptArgument *)(rawParams))[5].f;
        c2.y = ((const WeatherScriptArgument *)(rawParams))[6].f;
        c3.x = ((const WeatherScriptArgument *)(rawParams))[7].f;
        c3.y = ((const WeatherScriptArgument *)(rawParams))[8].f;
        EFFE_SetSnowClipQuad(&c0, &c1, &c2, &c3, ((const WeatherScriptArgument *)(rawParams))[9].f, ((const WeatherScriptArgument *)(rawParams))[10].f);
#else
        WeatherApplyClipQuad(params, 0, 2U);
#endif
        break;
    case 35:
#if SHENMUE_IS_S1
        c0.x = ((const WeatherScriptArgument *)(rawParams))[1].f;
        c0.y = ((const WeatherScriptArgument *)(rawParams))[2].f;
        c1.x = ((const WeatherScriptArgument *)(rawParams))[3].f;
        c1.y = ((const WeatherScriptArgument *)(rawParams))[4].f;
        c2.x = ((const WeatherScriptArgument *)(rawParams))[5].f;
        c2.y = ((const WeatherScriptArgument *)(rawParams))[6].f;
        c3.x = ((const WeatherScriptArgument *)(rawParams))[7].f;
        c3.y = ((const WeatherScriptArgument *)(rawParams))[8].f;
        EFFE_SetWindClipQuad(&c0, &c1, &c2, &c3, ((const WeatherScriptArgument *)(rawParams))[9].f, ((const WeatherScriptArgument *)(rawParams))[10].f);
#else
        WeatherApplyClipQuad(params, 0, 4U);
#endif
        break;
    case 36:
        velocity.x = ((const WeatherScriptArgument *)(rawParams))[1].f;
        velocity.y = ((const WeatherScriptArgument *)(rawParams))[2].f;
        velocity.z = ((const WeatherScriptArgument *)(rawParams))[3].f;
        range.x = ((const WeatherScriptArgument *)(rawParams))[4].f;
        range.y = ((const WeatherScriptArgument *)(rawParams))[5].f;
        range.z = ((const WeatherScriptArgument *)(rawParams))[6].f;
        EFFE_SetRainEffectVectors(&velocity, &range);
        break;
    case 37:
        velocity.x = ((const WeatherScriptArgument *)(rawParams))[1].f;
        velocity.y = ((const WeatherScriptArgument *)(rawParams))[2].f;
        velocity.z = ((const WeatherScriptArgument *)(rawParams))[3].f;
        range.x = ((const WeatherScriptArgument *)(rawParams))[4].f;
        range.y = ((const WeatherScriptArgument *)(rawParams))[5].f;
        range.z = ((const WeatherScriptArgument *)(rawParams))[6].f;
        EFFE_SetSnowVectors(&velocity, &range);
        break;
    case 38:
#if SHENMUE_IS_S1
        c0.x = ((const WeatherScriptArgument *)(rawParams))[1].f;
        c0.y = ((const WeatherScriptArgument *)(rawParams))[2].f;
        c1.x = ((const WeatherScriptArgument *)(rawParams))[3].f;
        c1.y = ((const WeatherScriptArgument *)(rawParams))[4].f;
        c2.x = ((const WeatherScriptArgument *)(rawParams))[5].f;
        c2.y = ((const WeatherScriptArgument *)(rawParams))[6].f;
        c3.x = ((const WeatherScriptArgument *)(rawParams))[7].f;
        c3.y = ((const WeatherScriptArgument *)(rawParams))[8].f;
        EFFE_SetRainClipQuad(&c0, &c1, &c2, &c3, ((const WeatherScriptArgument *)(rawParams))[9].f, ((const WeatherScriptArgument *)(rawParams))[10].f);
        EFFE_SetSnowClipQuad(&c0, &c1, &c2, &c3, ((const WeatherScriptArgument *)(rawParams))[9].f, ((const WeatherScriptArgument *)(rawParams))[10].f);
        EFFE_SetWindClipQuad(&c0, &c1, &c2, &c3, ((const WeatherScriptArgument *)(rawParams))[9].f, ((const WeatherScriptArgument *)(rawParams))[10].f);
#else
        WeatherApplyClipQuad(params, 0, 1U);
        WeatherApplyClipQuad(params, 0, 2U);
        WeatherApplyClipQuad(params, 0, 4U);
#endif
        break;
#if SHENMUE_IS_S1
    case 39:
        WEXE_LoadWccpClipSet(((const void *)(((const WeatherScriptArgument *)(rawParams))[1].u)),
            ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)), 0);
        break;
    case 40:
        WEXE_ReleaseWccpClipSet(0);
        break;
    case 41:
        WEXE_SetWccpClipSetEnabled(((int32_t)(((const WeatherScriptArgument *)(rawParams))[1].u)), 0);
        break;
    case 42:
        WEXE_SetWccpClipRecordActive(((int32_t)(((const WeatherScriptArgument *)(rawParams))[1].u)),
            ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)), 0);
        break;
#else
    case 39:
        WEXE_LoadWccpClipSet(0, ((const SHEN_BYTE *)(((const WeatherScriptArgument *)(rawParams))[1].u)), ((const WeatherScriptArgument *)(rawParams))[2].u);
        break;
    case 40:
        WEXE_ReleaseWccpClipSet(0);
        break;
    case 41:
        WEXE_SetWccpClipSetEnabled(0, ((const WeatherScriptArgument *)(rawParams))[1].u);
        break;
    case 42:
        WEXE_SetWccpClipRecordActive(0, ((int32_t)(((const WeatherScriptArgument *)(rawParams))[1].u)), ((const WeatherScriptArgument *)(rawParams))[2].u);
        break;
#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
    case 43:
        c0.x = ((const WeatherScriptArgument *)(rawParams))[1].f;
        c0.y = ((const WeatherScriptArgument *)(rawParams))[2].f;
        c1.x = ((const WeatherScriptArgument *)(rawParams))[3].f;
        c1.y = ((const WeatherScriptArgument *)(rawParams))[4].f;
        c2.x = ((const WeatherScriptArgument *)(rawParams))[5].f;
        c2.y = ((const WeatherScriptArgument *)(rawParams))[6].f;
        c3.x = ((const WeatherScriptArgument *)(rawParams))[7].f;
        c3.y = ((const WeatherScriptArgument *)(rawParams))[8].f;
        EFFE_SetSecondaryClipQuad(&c0, &c1, &c2, &c3, ((const WeatherScriptArgument *)(rawParams))[9].f, ((const WeatherScriptArgument *)(rawParams))[10].f);
        break;
    case 44:
        WEXE_LoadWccpClipSet(((const void *)(((const WeatherScriptArgument *)(rawParams))[1].u)),
            ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)), 1);
        break;
    case 45:
        WEXE_ReleaseWccpClipSet(1);
        break;
    case 46:
        WEXE_SetWccpClipSetEnabled(((int32_t)(((const WeatherScriptArgument *)(rawParams))[1].u)), 1);
        break;
    case 47:
        WEXE_SetWccpClipRecordActive(((int32_t)(((const WeatherScriptArgument *)(rawParams))[1].u)),
            ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)), 1);
        break;
    case 48:
        Weather_ResetWCCPClipSet0();
        break;
    case 49:
        Weather_ResetWCCPClipSet1();
        break;

#endif
    default:
        break;
    }
}

