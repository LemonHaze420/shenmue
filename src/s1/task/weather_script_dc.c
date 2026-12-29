#include "shenmue_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/task/weather_utils_dc.h"
#include "s1/task/effe_air_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/effe_owner_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/scrl_dc.h"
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

void Weather_ApplyCurrentSchedule();
void Weather_ApplyScheduleSteps(int32_t steps);
void Weather_RequestScheduleRead();
int32_t Weather_GetScheduleReadRequested();
WeatherDateSchedule *Weather_GetDateSchedule();
void Weather_FreeActiveAir();
WeatherAirData *Weather_GetActiveAir();
void Weather_SetLightingEnabled(int32_t enabled);
int32_t Weather_GetLightingEnabled();
void Weather_SetCloudValue(float intensity);
void Weather_SetFcasValue(float intensity);
float WEXE_GetFcasIntensity();
void Weather_SetAirTable(int32_t index, const WeatherSample *samples, int32_t count);
#if SHENMUE_IS_S1
void EFFE_FreeWeatherFixc(WeatherFixc *weather);
void Weather_SetInstructionFlags(uint32_t flags);
void Weather_ClearInstructionFlags(uint32_t flags);
uint32_t Weather_GetInstructionFlags();
WeatherFixc *EFFE_AllocateCaraFixc(int32_t fieldOfView);
WeatherFixc *EFFE_AllocateVolumeFixc(const Vector3 *center, float x, float y, float z);
void EFFE_ReleaseTemporaryWeather();
void Weather_SetBudgetEnabled(int32_t enabled);
void Weather_SetCloudEnabled(int32_t enabled);
#else
void Weather_SetAirInstructionFlags(WeatherAirData *air, uint32_t flags);
void Weather_ClearAirInstructionFlags(WeatherAirData *air, uint32_t flags);
uint32_t Weather_GetAirInstructionFlags(WeatherAirData *air);
#endif

typedef union WeatherScriptArgument {
    uint32_t u;
    float f;
} WeatherScriptArgument;

void Script_WeatherTaskUtil(ScenarioContext *unused0, void *rawParams) {
#if SHENMUE_IS_DEMO
    WeatherAirData *air;
#endif
    switch (((const WeatherScriptArgument *)(rawParams))[0].u) {
    case 1:
        EFFE_InitializeAir();
        break;
    case 2:
        Weather_FreeActiveAir();
        break;
    case 3:
        Weather_SetCloudValue(((const WeatherScriptArgument *)(rawParams))[1].f);
        break;
    case 4:
        WEXE_ApplyCloudGameData(((const WeatherScriptArgument *)(rawParams))[1].f, ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)));
        break;
    case 5:
        *((float *)(((const WeatherScriptArgument *)(rawParams))[1].u)) = WEXE_GetCloudIntensity();
        break;
    case 6:
        Weather_SetFcasValue(((const WeatherScriptArgument *)(rawParams))[1].f);
        break;
    case 7:
        WEXE_ApplyFcasGameData(((const WeatherScriptArgument *)(rawParams))[1].f, ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)));
        break;
    case 8:
        *((float *)(((const WeatherScriptArgument *)(rawParams))[1].u)) = WEXE_GetFcasIntensity();
        break;
    case 9:
        break;
    case 10:
        Weather_SetAirTable(0, ((const WeatherSample *)(((const WeatherScriptArgument *)(rawParams))[1].u)), ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)));
        break;
    case 11:
        Weather_SetAirTable(1, ((const WeatherSample *)(((const WeatherScriptArgument *)(rawParams))[1].u)), ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)));
        break;
    case 12:
        Weather_SetAirTable(2, ((const WeatherSample *)(((const WeatherScriptArgument *)(rawParams))[1].u)), ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)));
        break;
    case 13:
        Weather_SetAirTable(3, ((const WeatherSample *)(((const WeatherScriptArgument *)(rawParams))[1].u)), ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)));
        break;
    case 14:
        *((WeatherAirData **)(((const WeatherScriptArgument *)(rawParams))[1].u)) = Weather_GetActiveAir();
        break;
    case 15:
        Weather_SetLightingEnabled(((int32_t)(((const WeatherScriptArgument *)(rawParams))[1].u)));
        break;
    case 17:
        *((int32_t *)(((const WeatherScriptArgument *)(rawParams))[1].u)) = Weather_GetLightingEnabled();
        break;
    case 18:
        break;
    case 19:
        break;
#if SHENMUE_IS_S1
    case 20:
        Weather_SetInstructionFlags(((const WeatherScriptArgument *)(rawParams))[1].u);
        break;
    case 21:
        Weather_ClearInstructionFlags(((const WeatherScriptArgument *)(rawParams))[1].u);
        break;
    case 22:
        *((uint32_t *)(((const WeatherScriptArgument *)(rawParams))[1].u)) = Weather_GetInstructionFlags();
        break;
    case 23:
        if (((const WeatherScriptArgument *)(rawParams))[1].u)
            Weather_SetInstructionFlags(0x780);
        else
            Weather_ClearInstructionFlags(0x780);
        break;
    case 24:
        if (((const WeatherScriptArgument *)(rawParams))[1].u)
            Weather_SetInstructionFlags(0x1800);
        else
            Weather_ClearInstructionFlags(0x1800);
        break;
    case 25:
        if (((const WeatherScriptArgument *)(rawParams))[1].u)
            Weather_SetInstructionFlags(0xc);
        else
            Weather_ClearInstructionFlags(0xc);
        break;
    case 26:
        if (((const WeatherScriptArgument *)(rawParams))[1].u)
            Weather_SetInstructionFlags(0x70);
        else
            Weather_ClearInstructionFlags(0x70);
        break;
    case 27:
        Weather_LoadSky(Weather_GetActiveAir());
        break;
    case 28:
        if (((const WeatherScriptArgument *)(rawParams))[1].u)
            Weather_SetInstructionFlags(0xf);
        else
            Weather_ClearInstructionFlags(0xf);
        break;
#else
    case 20:
        Weather_SetAirInstructionFlags(Weather_GetActiveAir(), ((const WeatherScriptArgument *)(rawParams))[1].u);
        break;
    case 21:
        Weather_ClearAirInstructionFlags(Weather_GetActiveAir(), ((const WeatherScriptArgument *)(rawParams))[1].u);
        break;
    case 22:
        air = Weather_GetActiveAir();
        *((uint32_t *)(((const WeatherScriptArgument *)(rawParams))[1].u)) = Weather_GetAirInstructionFlags(air);
        break;
    case 23:
        air = Weather_GetActiveAir();
        if (((const WeatherScriptArgument *)(rawParams))[1].u)
            Weather_SetAirInstructionFlags(air, 0x780);
        else
            Weather_ClearAirInstructionFlags(air, 0x780);
        break;
    case 24:
        air = Weather_GetActiveAir();
        if (((const WeatherScriptArgument *)(rawParams))[1].u)
            Weather_SetAirInstructionFlags(air, 0x1800);
        else
            Weather_ClearAirInstructionFlags(air, 0x1800);
        break;
    case 25:
        air = Weather_GetActiveAir();
        if (((const WeatherScriptArgument *)(rawParams))[1].u)
            Weather_SetAirInstructionFlags(air, 0x7f);
        else
            Weather_ClearAirInstructionFlags(air, 0x7f);
        break;
    case 26:
        air = Weather_GetActiveAir();
        if (((const WeatherScriptArgument *)(rawParams))[1].u)
            Weather_SetAirInstructionFlags(air, 0x70);
        else
            Weather_ClearAirInstructionFlags(air, 0x70);
        break;
#endif
    }
}

void Script_WeatherUtils_0(ScenarioContext *context, void *rawParams) {
    WeatherDateSchedule *schedule;
    uint32_t result;
#if SHENMUE_IS_S1
    uint32_t flags;
    float snow;
    float rain;
    float cloud;
    GameDateTime now;
#endif
    switch (((const WeatherScriptArgument *)rawParams)[0].u) {
    case 1:
        if (!((const WeatherScriptArgument *)rawParams)[1].u)
            Weather_ApplyCurrentSchedule();
        else
            Weather_RequestScheduleRead();
        break;
    case 2:
        if (!((const WeatherScriptArgument *)rawParams)[1].u)
            Weather_ApplyScheduleSteps((int32_t)((const WeatherScriptArgument *)rawParams)[2].u);
        break;
    case 3:
        *(int32_t *)((const WeatherScriptArgument *)rawParams)[1].u = Weather_GetScheduleReadRequested();
        break;
    case 4:
        schedule = Weather_GetDateSchedule();
        Weather_ReadScheduleDateTime(schedule,
            ((const WeatherScriptArgument *)rawParams)[1].u,
            ((const WeatherScriptArgument *)rawParams)[2].u,
            ((const WeatherScriptArgument *)rawParams)[3].u,
            ((const WeatherScriptArgument *)rawParams)[4].u,
            ((const WeatherScriptArgument *)rawParams)[5].u);
        *(float *)((const WeatherScriptArgument *)rawParams)[6].u = Weather_ReadScheduleRainIntensity(schedule);
        break;
    case 5:
        schedule = Weather_GetDateSchedule();
        Weather_ReadScheduleDateTime(schedule,
            ((const WeatherScriptArgument *)rawParams)[1].u,
            ((const WeatherScriptArgument *)rawParams)[2].u,
            ((const WeatherScriptArgument *)rawParams)[3].u,
            ((const WeatherScriptArgument *)rawParams)[4].u,
            ((const WeatherScriptArgument *)rawParams)[5].u);
        *(float *)((const WeatherScriptArgument *)rawParams)[6].u = Weather_ReadScheduleSnowIntensity(schedule);
        break;
    case 6:
        schedule = Weather_GetDateSchedule();
        Weather_ReadScheduleDateTime(schedule,
            ((const WeatherScriptArgument *)rawParams)[1].u,
            ((const WeatherScriptArgument *)rawParams)[2].u,
            ((const WeatherScriptArgument *)rawParams)[3].u,
            ((const WeatherScriptArgument *)rawParams)[4].u,
            ((const WeatherScriptArgument *)rawParams)[5].u);
        *(float *)((const WeatherScriptArgument *)rawParams)[6].u = Weather_ReadScheduleCloudIntensity(schedule);
        break;
    case 7:
        schedule = Weather_GetDateSchedule();
        Weather_ReadScheduleDateTime(schedule,
            ((const WeatherScriptArgument *)rawParams)[1].u,
            ((const WeatherScriptArgument *)rawParams)[2].u,
            ((const WeatherScriptArgument *)rawParams)[3].u,
            ((const WeatherScriptArgument *)rawParams)[4].u,
            ((const WeatherScriptArgument *)rawParams)[5].u);
        *(float *)((const WeatherScriptArgument *)rawParams)[6].u = Weather_ReadScheduleForecastIntensity(schedule);
        break;
    case 8:
        schedule = Weather_GetDateSchedule();
        Weather_ReadScheduleDateTime(schedule,
            ((const WeatherScriptArgument *)rawParams)[1].u,
            ((const WeatherScriptArgument *)rawParams)[2].u,
            ((const WeatherScriptArgument *)rawParams)[3].u,
            ((const WeatherScriptArgument *)rawParams)[4].u,
            ((const WeatherScriptArgument *)rawParams)[5].u);
        *(uint32_t *)((const WeatherScriptArgument *)rawParams)[6].u = Weather_ReadScheduleWindAngle(schedule);
        break;
    case 9:
        schedule = Weather_GetDateSchedule();
        Weather_ReadScheduleDateTime(schedule,
            ((const WeatherScriptArgument *)rawParams)[1].u,
            ((const WeatherScriptArgument *)rawParams)[2].u,
            ((const WeatherScriptArgument *)rawParams)[3].u,
            ((const WeatherScriptArgument *)rawParams)[4].u,
            ((const WeatherScriptArgument *)rawParams)[5].u);
        *(float *)((const WeatherScriptArgument *)rawParams)[6].u = Weather_ReadScheduleWindStrength(schedule);
        break;
    case 10:
#if SHENMUE_IS_S1
        shenGetCurrentDateTime(&now);
        if (((int8_t)(now.year)) == ((const WeatherScriptArgument *)rawParams)[1].u &&
            ((int8_t)(now.month)) == ((const WeatherScriptArgument *)rawParams)[2].u &&
            ((int8_t)(now.day)) == ((const WeatherScriptArgument *)rawParams)[3].u &&
            ((int8_t)(now.hours)) == ((const WeatherScriptArgument *)rawParams)[4].u &&
            ((int8_t)(now.minutes)) == ((const WeatherScriptArgument *)rawParams)[5].u) {
            snow = WEXE_GetSnowIntensity();
            rain = WEXE_GetRainIntensity();
            cloud = WEXE_GetCloudIntensity();
        } else {
            schedule = Weather_GetDateSchedule();
            Weather_ReadScheduleDateTime(schedule,
                ((const WeatherScriptArgument *)rawParams)[1].u,
                ((const WeatherScriptArgument *)rawParams)[2].u,
                ((const WeatherScriptArgument *)rawParams)[3].u,
                ((const WeatherScriptArgument *)rawParams)[4].u,
                ((const WeatherScriptArgument *)rawParams)[5].u);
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
        SCEN_WriteAccumulatorWord(context, Weather_GetForecastForDate((int32_t)((const WeatherScriptArgument *)rawParams)[1].u,
            (int32_t)((const WeatherScriptArgument *)rawParams)[2].u,
            (int32_t)((const WeatherScriptArgument *)rawParams)[3].u));
        break;
    case 12:
        flags = GetFCAS();
        result = 0;
        switch (((const WeatherScriptArgument *)rawParams)[1].u) {
        case 0:
        default:
            result = flags;
            break;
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
        }
        SCEN_WriteAccumulatorWord(context, result);
        break;
    case 13:
        WEXE_SetInterpolatedWeatherOverride((int32_t)((const WeatherScriptArgument *)rawParams)[1].u,
            (int32_t)((const WeatherScriptArgument *)rawParams)[2].u,
            (int32_t)((const WeatherScriptArgument *)rawParams)[3].u,
            ((const WeatherScriptArgument *)rawParams)[4].f);
        break;
#else
        schedule = Weather_GetDateSchedule();
        Weather_ReadScheduleDateTime(schedule,
            ((const WeatherScriptArgument *)rawParams)[1].u,
            ((const WeatherScriptArgument *)rawParams)[2].u,
            ((const WeatherScriptArgument *)rawParams)[3].u,
            ((const WeatherScriptArgument *)rawParams)[4].u,
            ((const WeatherScriptArgument *)rawParams)[5].u);
        if (Weather_ReadScheduleSnowIntensity(schedule) != 0.0f)
            result = 3;
        else if (Weather_ReadScheduleRainIntensity(schedule) != 0.0f)
            result = 2;
        else if (Weather_ReadScheduleCloudIntensity(schedule) != 0.0f)
            result = 1;
        else
            result = 0;
        SCEN_WriteAccumulatorWord(context, result);
        break;
#endif
    }
}

#if SHENMUE_IS_S1
void Script_WeatherUtils_ForFIXC(ScenarioContext *context, void *rawParams) {
    WeatherFixc *weather;
    Vector3 center;
    switch (((const uint32_t *)rawParams)[0]) {
    case 1:
        weather = EFFE_AllocateCaraFixc(((const int32_t *)rawParams)[1]);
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
        center.x = ((const float *)rawParams)[1];
        center.y = ((const float *)rawParams)[2];
        center.z = ((const float *)rawParams)[3];
        weather = EFFE_AllocateVolumeFixc(&center, ((const float *)rawParams)[4], ((const float *)rawParams)[5], ((const float *)rawParams)[6]);
        EFFE_RestoreWeather(weather);
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(weather)));
        break;
    case 7:
        EFFE_DetachWeather((WeatherFixc *)((const uint32_t *)rawParams)[1]);
        EFFE_FreeWeatherFixc((WeatherFixc *)((const uint32_t *)rawParams)[1]);
        break;
    case 8:
        weather = EFFE_AllocateWeatherCara(((const int32_t *)rawParams)[1]);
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
        Weather_SetBudgetEnabled(((const int32_t *)rawParams)[1]);
        break;
    case 13:
        Weather_SetCloudEnabled(((const int32_t *)rawParams)[1]);
        break;
    case 14:
        SetShouldLoadWeatherSprites(((const int32_t *)rawParams)[1]);
        break;
    }
}
#else

void Script_WeatherUtils_ForFIXC(ScenarioContext *context, void *rawParams) {
    EFFE_ScriptWeatherUtilsForFIXC(context, rawParams);
}
#endif

void WIND_ReleaseWeatherData();
void RegisterWind(WeatherWindData *wind);
void UnregisterWind(WeatherWindData *wind);
void EFFE_FreeWind(WeatherWindData *wind);

void Script_Weather_WindUtils(ScenarioContext *context, void *rawParams) {
    switch (((const WeatherScriptArgument *)rawParams)[0].u) {
    case 1:
        WIND_EnsureWeatherData();
        break;
    case 2:
        WIND_ReleaseWeatherData();
        break;
    case 3: {
        WeatherWindData *const wind = WIND_GetWeatherData();
        WIND_SetAngle(wind, (int32_t)((const WeatherScriptArgument *)rawParams)[1].u);
        break;
    }
    case 4:
        WIND_SetStrength(WIND_GetWeatherData(), ((const WeatherScriptArgument *)rawParams)[1].f);
        break;
    case 5:
        break;
    case 6:
        break;
    case 7:
        break;
    case 8:
        break;
    case 9: {
        WeatherWindData *const wind = EFFE_AllocateWind();
        RegisterWind(wind);
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(wind)));
        break;
    }
    case 10:
        UnregisterWind((WeatherWindData *)((const WeatherScriptArgument *)rawParams)[1].u);
        EFFE_FreeWind((WeatherWindData *)((const WeatherScriptArgument *)rawParams)[1].u);
        break;
    case 11:
        break;
    case 12:
        WIND_SetAngle((WeatherWindData *)((const WeatherScriptArgument *)rawParams)[1].u, (int32_t)((const WeatherScriptArgument *)rawParams)[2].u);
        break;
    case 13:
        WIND_SetStrength((WeatherWindData *)((const WeatherScriptArgument *)rawParams)[1].u, ((const WeatherScriptArgument *)rawParams)[2].f);
        break;
    case 14:
    case 15:
    case 16:
    case 17:
        break;
    }
}

void Script_WeatherUtils(ScenarioContext *unused0, void *rawParams) {
    Vector2 c0;
    Vector2 c1;
    Vector2 c2;
    Vector2 c3;
    Vector3 velocity;
    Vector3 range;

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
        *((float *)(((const WeatherScriptArgument *)(rawParams))[1].u)) = WEXE_GetRainIntensity();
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
        *((float *)(((const WeatherScriptArgument *)(rawParams))[1].u)) = WEXE_GetSnowIntensity();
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
#if SHENMUE_IS_DEMO || (SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC))
        Weather_SetForcedWindValue(((const WeatherScriptArgument *)(rawParams))[1].f);
#else
        WEXE_ApplyWindGameData(((const WeatherScriptArgument *)(rawParams))[1].f, 0);
#endif
        break;
    case 23:
        WEXE_ApplyWindGameData(((const WeatherScriptArgument *)(rawParams))[1].f, ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)));
        break;
    case 24:
        *((float *)(((const WeatherScriptArgument *)(rawParams))[1].u)) = WEXE_GetWindIntensity();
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
#if SHENMUE_IS_DEMO || (SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC))
        EFFE_AttachWeatherWindData();
#else
        EFFE_AttachWindData(g_weatherWindData);
#endif
        break;
    case 30:
        EFFE_DetachWeatherWindData();
        break;
    case 31:
        EFFE_AttachWindData(((void *)(((const WeatherScriptArgument *)(rawParams))[1].u)));
        break;
    case 32:
        EFFE_DetachWindData(((void *)(((const WeatherScriptArgument *)(rawParams))[1].u)));
        break;
    case 33:
        c0.x = ((const WeatherScriptArgument *)(rawParams))[1].f;
        c0.y = ((const WeatherScriptArgument *)(rawParams))[2].f;
        c1.x = ((const WeatherScriptArgument *)(rawParams))[3].f;
        c1.y = ((const WeatherScriptArgument *)(rawParams))[4].f;
        c2.x = ((const WeatherScriptArgument *)(rawParams))[5].f;
        c2.y = ((const WeatherScriptArgument *)(rawParams))[6].f;
        c3.x = ((const WeatherScriptArgument *)(rawParams))[7].f;
        c3.y = ((const WeatherScriptArgument *)(rawParams))[8].f;
        EFFE_SetRainClipQuad(&c0, &c1, &c2, &c3, ((const WeatherScriptArgument *)(rawParams))[9].f, ((const WeatherScriptArgument *)(rawParams))[10].f);
        break;
    case 34:
        c0.x = ((const WeatherScriptArgument *)(rawParams))[1].f;
        c0.y = ((const WeatherScriptArgument *)(rawParams))[2].f;
        c1.x = ((const WeatherScriptArgument *)(rawParams))[3].f;
        c1.y = ((const WeatherScriptArgument *)(rawParams))[4].f;
        c2.x = ((const WeatherScriptArgument *)(rawParams))[5].f;
        c2.y = ((const WeatherScriptArgument *)(rawParams))[6].f;
        c3.x = ((const WeatherScriptArgument *)(rawParams))[7].f;
        c3.y = ((const WeatherScriptArgument *)(rawParams))[8].f;
        EFFE_SetSnowClipQuad(&c0, &c1, &c2, &c3, ((const WeatherScriptArgument *)(rawParams))[9].f, ((const WeatherScriptArgument *)(rawParams))[10].f);
        break;
    case 35:
        c0.x = ((const WeatherScriptArgument *)(rawParams))[1].f;
        c0.y = ((const WeatherScriptArgument *)(rawParams))[2].f;
        c1.x = ((const WeatherScriptArgument *)(rawParams))[3].f;
        c1.y = ((const WeatherScriptArgument *)(rawParams))[4].f;
        c2.x = ((const WeatherScriptArgument *)(rawParams))[5].f;
        c2.y = ((const WeatherScriptArgument *)(rawParams))[6].f;
        c3.x = ((const WeatherScriptArgument *)(rawParams))[7].f;
        c3.y = ((const WeatherScriptArgument *)(rawParams))[8].f;
        EFFE_SetWindClipQuad(&c0, &c1, &c2, &c3, ((const WeatherScriptArgument *)(rawParams))[9].f, ((const WeatherScriptArgument *)(rawParams))[10].f);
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
        WEXE_LoadWccpClipSet(((const void *)(((const WeatherScriptArgument *)(rawParams))[1].u)),
            ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)));
        break;
    case 40:
        WEXE_ReleaseWccpClipSet();
        break;
    case 41:
        WEXE_SetWccpClipSetEnabled(((int32_t)(((const WeatherScriptArgument *)(rawParams))[1].u)));
        break;
    case 42:
        WEXE_SetWccpClipRecordActive(((int32_t)(((const WeatherScriptArgument *)(rawParams))[1].u)),
            ((int32_t)(((const WeatherScriptArgument *)(rawParams))[2].u)));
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

void WEATHER_NoOp_0() {
}

