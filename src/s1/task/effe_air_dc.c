#include "shenmue_dc.h"
#include "s1/task/effe_air_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/lighting_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "s1/task/effe_weather_dc.h"
#include "s1/task/scrl_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/weather_utils_dc.h"

#include <stdio.h>
#include <mathf.h>
#include <string.h>

#if SHENMUE_IS_DEMO
static int32_t AdvanceDirection(WeatherDirectionInterpolation *value) {
    if (value->currentStep == value->maxStepCount)
        return 0;
    ++value->currentStep;
    if (value->currentStep == value->maxStepCount) {
        value->current = value->target;
        return 2;
    }
    value->current.x += value->step.x;
    value->current.y += value->step.y;
    value->current.z += value->step.z;
    return 1;
}

static int32_t AdvanceColour(WeatherColourInterpolation *value) {
    if (value->currentStep == value->maxStepCount)
        return 0;
    ++value->currentStep;
    if (value->currentStep == value->maxStepCount) {
        value->current = value->target;
        return 2;
    }
    value->current.x += value->step.x;
    value->current.y += value->step.y;
    value->current.z += value->step.z;
    value->current.w += value->step.w;
    return 1;
}

#endif

static uint32_t PackColour(Vector4 *colour);

static void ReadDateTime(WeatherAirData *air) {
    GameDateTime time;
    shenGetCurrentDateTime(&time);
    air->month = ((int8_t)(time.month));
    air->day = ((int8_t)(time.day));
    air->hour = ((int8_t)(time.hours));
    air->minute = ((int8_t)(time.minutes));
    air->second = ((int8_t)(time.seconds));
    air->seconds = air->hour * 3600 + air->minute * 60 + air->second;
}

static void ReadIntensities(WeatherAirData *air) {
#if SHENMUE_IS_S1
    air->cloud = WEXE_GetCloudIntensity();
    air->rain = WEXE_GetRainIntensity();
    air->snow = WEXE_GetSnowIntensity();
    if (SHEN_FABS(g_fcasGameData->intensity) < kWeatherInterpolationEpsilon)
        g_fcasGameData->intensity = 0.0f;
    air->forecast = g_fcasGameData->intensity;
#else
    air->cloud = g_cloudGameData->intensity;
    air->rain = g_activeRainEntry->intensity;
    air->snow = g_activeSnowEntry->intensity;
    air->forecast = g_fcasGameData->intensity;
#endif
}

static void PublishParticleColours(WeatherAirData *air) {
    ActiveWeatherNode *node;
    uint32_t snow;
    uint32_t ripple;
    const uint32_t rain = PackColour(&(air->particleColours[0]->current));
    for (node = g_activeWeatherNodes; node; node = node->next)
        EFFE_SetWeatherRainSeed(node->weather, rain);
    g_rainEffectOffset = rain;
    snow = PackColour(&(air->particleColours[1]->current));
    for (node = g_activeWeatherNodes; node; node = node->next)
        EFFE_SetWeatherSnowSeed(node->weather, snow);
    g_rainUpdateOffset = snow;
    ripple = PackColour(&(air->particleColours[2]->current));
    for (node = g_activeWeatherNodes; node; node = node->next)
        EFFE_SetWeatherRippleColour(node->weather, ripple);
    g_weatherColourRampValue = ripple;
}

static WeatherSkyMode ClearSkyMode(int32_t hour, int32_t minute) {
    const int32_t minutes = hour * 60 + minute;
    if (minutes > 329) {
        if (minutes < 450)
            return ClearMorning;
        if (minutes < 990)
            return ClearDay;
        if (minutes < 1080)
            return ClearSunset;
    }
    return ClearNight;
}

static WeatherSkyMode SkyMode(const WeatherAirData *air) {
    return air->rainOrSnow ? RainOrSnow : air->overcast ? Overcast : ClearSkyMode(air->hour, air->minute);
}

WeatherAirData *Weather_AllocateAir(uint32_t lightIndex, const WeatherTableDescriptor *tables, int32_t count) {
#if SHENMUE_IS_S1
    GameDateTime time;
#else
    uint32_t index;
#endif
    WeatherAirData *const air = ((WeatherAirData *)(HLib_AllocHeapMemBlock(sizeof(WeatherAirData), SHEN_NAME_VALUE(WEATHER_WAIR))));
    air->lightIndex = lightIndex;
    air->tables = tables;
    air->tableCount = count;
    air->instructionFlags = 0x1fff;
#if SHENMUE_IS_S1
    shenGetCurrentDateTime(&time);
    air->month = ((int8_t)(time.month));
    air->day = ((int8_t)(time.day));
    air->hour = ((int8_t)(time.hours));
    air->minute = ((int8_t)(time.minutes));
    air->second = ((int8_t)(time.seconds));
    air->seconds = air->hour * 3600 + air->minute * 60 + air->second;
#else
    ReadDateTime(air);
#endif
    air->forecast = 0.0f;
    air->snow = 0.0f;
    air->rain = 0.0f;
    air->cloud = 0.0f;
    air->rainOrSnow = 0;
    air->overcast = 0;
    air->skyMode = ((WeatherSkyMode)(-1));
#if SHENMUE_IS_S1
    air->particleColours[0] = Weather_AllocateColourInterpolation();
    air->particleColours[1] = Weather_AllocateColourInterpolation();
    air->particleColours[2] = Weather_AllocateColourInterpolation();
    air->fogNear = Weather_AllocateInterpolation();
    air->fogFar = Weather_AllocateInterpolation();
    air->fogColour = Weather_AllocateColourInterpolation();
    air->cloudColours[0] = Weather_AllocateColourInterpolation();
    air->cloudColours[1] = Weather_AllocateColourInterpolation();
#else
    air->direction = ((WeatherDirectionInterpolation *)(HLib_AllocHeapMemBlock(sizeof(WeatherDirectionInterpolation), WEATHER_LINV)));
    memset(air->direction, 0, sizeof(*air->direction));
    air->colour = ((WeatherColourInterpolation *)(HLib_AllocHeapMemBlock(sizeof(WeatherColourInterpolation), WEATHER_LRGB)));
    memset(air->colour, 0, sizeof(*air->colour));
    air->ambient = Weather_AllocateInterpolation();
    air->intensity = Weather_AllocateInterpolation();
    for (index = 0; index < 3; ++index) {
        air->particleColours[index] =
            ((WeatherColourInterpolation *)(HLib_AllocHeapMemBlock(sizeof(WeatherColourInterpolation), SHEN_NAME_VALUE(WEATHER_LRGB))));
        memset(air->particleColours[index], 0, sizeof(*air->particleColours[index]));
    }
    air->fogNear = Weather_AllocateInterpolation();
    air->fogFar = Weather_AllocateInterpolation();
    air->fogColour = ((WeatherColourInterpolation *)(HLib_AllocHeapMemBlock(sizeof(WeatherColourInterpolation), SHEN_NAME_VALUE(WEATHER_LRGB))));
    memset(air->fogColour, 0, sizeof(*air->fogColour));
    for (index = 0; index < 2; ++index) {
        air->cloudColours[index] = ((WeatherColourInterpolation *)(HLib_AllocHeapMemBlock(sizeof(WeatherColourInterpolation), SHEN_NAME_VALUE(WEATHER_LRGB))));
        memset(air->cloudColours[index], 0, sizeof(*air->cloudColours[index]));
    }
#endif
    return air;
}

#if SHENMUE_IS_S1
void Weather_FreeColourInterpolation(void *value);
void Weather_FreeInterpolation(void *value);
#endif

void Weather_FreeAir(WeatherAirData *air) {
#if SHENMUE_IS_S1
    Weather_FreeColourInterpolation(air->particleColours[0]);
    Weather_FreeColourInterpolation(air->particleColours[1]);
    Weather_FreeColourInterpolation(air->particleColours[2]);
    Weather_FreeInterpolation(air->fogNear);
    Weather_FreeInterpolation(air->fogFar);
    Weather_FreeColourInterpolation(air->fogColour);
    Weather_FreeColourInterpolation(air->cloudColours[0]);
    Weather_FreeColourInterpolation(air->cloudColours[1]);
    HLib_FreeTaskDataDefault(((TaskData *)(air)));
#else
    uint32_t index;
#if SHENMUE_IS_DEMO
    HLib_FreeTaskData(((TaskData *)(air->direction)), WEATHER_LINV);
    HLib_FreeTaskData(((TaskData *)(air->colour)), WEATHER_LRGB);
    HLib_FreeTaskData(((TaskData *)(air->ambient)), TASK_LFLT);
    HLib_FreeTaskData(((TaskData *)(air->intensity)), TASK_LFLT);
#endif
    for (index = 0; index < 3; ++index)
        HLib_FreeTaskData(((TaskData *)(air->particleColours[index])), SHEN_NAME_VALUE(WEATHER_LRGB));
    HLib_FreeTaskData(((TaskData *)(air->fogNear)), SHEN_NAME_VALUE(TASK_LFLT));
    HLib_FreeTaskData(((TaskData *)(air->fogFar)), SHEN_NAME_VALUE(TASK_LFLT));
    HLib_FreeTaskData(((TaskData *)(air->fogColour)), SHEN_NAME_VALUE(WEATHER_LRGB));
    HLib_FreeTaskData(((TaskData *)(air->cloudColours[0])), SHEN_NAME_VALUE(WEATHER_LRGB));
    HLib_FreeTaskData(((TaskData *)(air->cloudColours[1])), SHEN_NAME_VALUE(WEATHER_LRGB));
    HLib_FreeTaskDataDefault(((TaskData *)(air)));
#endif
}

#if SHENMUE_IS_DEMO
void Weather_PublishAir(WeatherAirData *air) {
    if (AdvanceDirection(air->direction))
        SetEffectTransformByIndex(air->lightIndex, &air->direction->current);
    if (AdvanceColour(air->colour))
        SetRGBStruct(air->lightIndex, &air->colour->current);
    if (Weather_AdvanceInterpolation(air->ambient)) {
        const float ambient = air->ambient->intensity;
        Vector4 colour;
        colour.x = ambient;
        colour.y = ambient;
        colour.z = ambient;
        colour.w = ambient;
        lightSetGlobalSceneLighting(&colour);
    }
    if (Weather_AdvanceInterpolation(air->intensity))
        SetLightIntensity(air->lightIndex, air->intensity->intensity);
    AdvanceColour(air->particleColours[0]);
    AdvanceColour(air->particleColours[1]);
    AdvanceColour(air->particleColours[2]);
    if (Weather_AdvanceInterpolation(air->fogNear)) {
        g_fogR = air->fogNear->intensity;
        SetFogMode(1);
    }
    if (Weather_AdvanceInterpolation(air->fogFar)) {
        g_fogG = air->fogFar->intensity;
        SetFogMode(1);
    }
    if (AdvanceColour(air->fogColour)) {
        const Vector4 *colour = &(air->fogColour->current);
        g_fogB = colour->x;
        g_fogColour = (((uint32_t)(((int32_t)(colour->y)))) << 16U) | (((uint32_t)(((int32_t)(colour->z)))) << 8U) | ((uint32_t)(((int32_t)(colour->w))));
        SetFogMode(1);
    }
    if (AdvanceColour(air->cloudColours[0])) {
        const uint32_t colour = PackColour(&air->cloudColours[0]->current);
        g_cloudXY[0] = colour;
        g_cloudXY[1] = colour;
    }
    if (AdvanceColour(air->cloudColours[1])) {
        const uint32_t colour = PackColour(&air->cloudColours[1]->current);
        g_cloudXY[2] = colour;
        g_cloudXY[3] = colour;
    }
}

#endif

#if SHENMUE_IS_S1

void Weather_SetAirDateTime(WeatherAirData *air, int32_t month, int32_t day, int32_t hour, int32_t minute, int32_t second) {
    air->month = month;
    air->day = day;
    air->hour = hour;
    air->minute = minute;
    air->second = second;
    air->seconds = hour * 3600 + minute * 60 + second;
}

#endif

void Weather_LoadSky(WeatherAirData *air) {
    float threshold;
    WeatherSkyMode mode;
#if SHENMUE_IS_S1
    char filename[16];
#endif
#if SHENMUE_IS_S1
    if (!air)
        return;
#endif
#if SHENMUE_IS_S1
    threshold = 0.1f;
    if (!(air->rain < threshold && air->snow < threshold))
        air->rainOrSnow = 1;
    else
        air->rainOrSnow = 0;
    if (0.25f < air->cloud)
        air->overcast = 1;
    else
        air->overcast = 0;
    if (air->rainOrSnow)
        mode = RainOrSnow;
    else if (air->overcast)
        mode = Overcast;
    else
        mode = ClearSkyMode(air->hour, air->minute);
#else
    threshold = 0.1f;
    air->rainOrSnow = !(air->rain < threshold && air->snow < threshold);
    air->overcast = air->cloud > 0.25f;
    mode = SkyMode(air);
#endif
#if SHENMUE_IS_S1

    sprintf(filename, "%s.SPR", kWeatherSkyNames[mode]);
    SCRL_ReadSprite(kSkySpriteDirectory, filename);
    air->skyMode = mode;
#else
    if (air->skyMode != mode) {
        char filename[20];
        sprintf(filename, "%s.SPR", kWeatherSkyNames[mode]);
        SCRL_ReadSprite("scroll", filename);
        air->skyMode = mode;
    }
#endif
}

void Weather_UpdateSky(WeatherAirData *air, int32_t frames) {
    WeatherSkyMode mode;
    if (air->rainOrSnow == 0) {
        if (!(0.099999994f > air->rain && 0.099999994f > air->snow))
            air->rainOrSnow = 1;
    } else if (air->rainOrSnow == 1) {
        if (air->rain < 0.05f && air->snow < 0.05f)
            air->rainOrSnow = 0;
    }
    if (air->overcast == 0) {
        if (!(0.25f > air->cloud))
            air->overcast = 1;
    } else if (air->overcast == 1 && air->cloud < 0.19999999f) {
        air->overcast = 0;
    }
#if SHENMUE_IS_S1
    if (air->rainOrSnow)
        mode = RainOrSnow;
    else if (air->overcast)
        mode = Overcast;
    else
        mode = ClearSkyMode(air->hour, air->minute);
#else
    mode = SkyMode(air);
#endif
    if (air->skyMode != mode) {
#if SHENMUE_IS_S1
        GameDateTime time;
#endif
#if SHENMUE_IS_S1
        char filename[16];
#endif
        if (g_skyMode)
            RefreshAndFreeCurrentSkyScroll();
#if SHENMUE_IS_S1

        shenGetCurrentDateTime(&time);
        if ((((int8_t)(time.hours)) >= 18 || ((int8_t)(time.hours)) <= 4) && air->skyMode <= 3 && (mode == RainOrSnow || mode == Overcast))
            frames = 800;

        sprintf(filename, "%s.SPR", kWeatherSkyNames[mode]);
        if (SCRL_LoadSprite(kSkySpriteDirectory, filename, frames))
#else
        if (SCRL_LoadSprite("scroll", kWeatherSkyNames[mode], frames))
#endif
            air->skyMode = mode;
    }
}

static uint32_t PackColour(Vector4 *colour) 
#if SHENMUE_IS_S1
{
    return (int)colour->x << 0x18 | (int)colour->y << 0x10 | (int)colour->z << 8 | (int)colour->w;
}
#else
{
    return (((uint32_t)(((int32_t)(colour->x)))) << 24U) | (((uint32_t)(((int32_t)(colour->y)))) << 16U) | (((uint32_t)(((int32_t)(colour->z)))) << 8U) |
        ((uint32_t)(((int32_t)(colour->w))));
}
#endif

void EFFE_InitializeAir() {
    if (!g_weatherAir) {
#if SHENMUE_IS_S1
        GameDateTime time;
#endif
        g_weatherAir = Weather_AllocateAir(0, g_defaultWeatherTables, 4);
#if SHENMUE_IS_S1
        EFFE_EnsureTemporaryWeather();
#endif
        g_weatherLightingEnabled = 1;
#if SHENMUE_IS_S1

        shenGetCurrentDateTime(&time);
        Weather_SetAirDateTime(
            g_weatherAir, ((int8_t)(time.month)), ((int8_t)(time.day)), ((int8_t)(time.hours)), ((int8_t)(time.minutes)), ((int8_t)(time.seconds)));
        Weather_ReadScheduleDateTime(
            g_weatherDateSchedule, ((int8_t)(time.year)), ((int8_t)(time.month)), ((int8_t)(time.day)), ((int8_t)(time.hours)), ((int8_t)(time.minutes)));
        Weather_ApplyWeatherEntry(g_cloudGameData, Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule), -1);
        Weather_ApplyWeatherEntry(g_fcasGameData, Weather_ReadScheduleForecastIntensity(g_weatherDateSchedule), -1);
        Weather_SetForcedRainValue(Weather_ReadScheduleRainIntensity(g_weatherDateSchedule));
        Weather_SetForcedSnowValue(Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule));
#else
        ReadDateTime(g_weatherAir);
#endif
        ReadIntensities(g_weatherAir);
        if (g_weatherFogEnabled == 1)
            Weather_ApplyLightingAndFog(g_weatherAir);
        if (g_weatherCloudEnabled == 1)
            Weather_LoadSky(g_weatherAir);
#if SHENMUE_IS_DEMO
        Weather_PublishAir(g_weatherAir);
#endif
        if (g_weatherLightingEnabled == 1)
            PublishParticleColours(g_weatherAir);
    }
}

void EFFE_UpdateWeatherAir() {
    if (!g_weatherAir)
        return;
    Weather_AdvanceInterpolation(g_cloudGameData);
    Weather_AdvanceInterpolation(g_fcasGameData);
    ReadDateTime(g_weatherAir);
    ReadIntensities(g_weatherAir);
    if (g_weatherFogEnabled == 1)
        Weather_ApplyLightingAndFog(g_weatherAir);
    if (g_weatherCloudEnabled == 1)
        Weather_UpdateSky(g_weatherAir, SHENMUE_IS_S1 ? 500 : 450);
#if SHENMUE_IS_DEMO
    Weather_PublishAir(g_weatherAir);
#endif
    if (g_weatherLightingEnabled == 1)
        PublishParticleColours(g_weatherAir);
}

#if SHENMUE_IS_S1
void Weather_SetAirTableEntry(WeatherAirData *air, int32_t index, const WeatherSample *samples, int32_t count) {
#if MATCHING
    WeatherTableDescriptor *table;
    if (*((const int32_t *)(samples))) {
    }
    table = &(((WeatherTableDescriptor *)(air->tables))[index]);
    table->samples = samples;
    (*(&table))->count = count;
#else
    WeatherTableDescriptor *const table = &(((WeatherTableDescriptor *)(air->tables))[index]);
    table->samples = samples;
    table->count = count;
#endif
}
#endif

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const char kWeatherSkyNames[6][9] = {"SCROLL60", "SCROLL61", "SCROLL66", "SCROLL63", "SCROLL64", "SCROLL65"};
#endif
