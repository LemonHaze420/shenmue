#include "shenmue_dc.h"
#include "s1/task/effe_air_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/lighting_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "s1/task/effe_weather_dc.h"
#include "s1/task/scrl_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/weather_utils_dc.h"
#include "enhancements/misc_mods_dc.h"

#include <stdio.h>
#include <mathf.h>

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

#if SHENMUE_IS_S1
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
    air->cloud = WEXE_GetCloudIntensity();
    air->rain = WEXE_GetRainIntensity();
    air->snow = WEXE_GetSnowIntensity();
    if (SHEN_FABS(g_fcasGameData->intensity) < kWeatherInterpolationEpsilon)
        g_fcasGameData->intensity = 0.0f;
    air->forecast = g_fcasGameData->intensity;
}

static void PublishParticleColours(WeatherAirData *air) {
    ActiveWeatherNode *node;
    uint32_t snow;
    uint32_t ripple;
    const uint32_t rain = PackColour(&(air->rainColour->current));
    for (node = g_activeWeatherNodes; node; node = node->next)
        EFFE_SetWeatherRainSeed(node->weather, rain);
    g_rainEffectOffset = rain;
    snow = PackColour(&(air->snowColour->current));
    for (node = g_activeWeatherNodes; node; node = node->next)
        EFFE_SetWeatherSnowSeed(node->weather, snow);
    g_rainUpdateOffset = snow;
    ripple = PackColour(&(air->rippleColour->current));
    for (node = g_activeWeatherNodes; node; node = node->next)
        EFFE_SetWeatherRippleColour(node->weather, ripple);
    g_weatherColourRampValue = ripple;
}

#endif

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
    GameDateTime time;
    WeatherAirData *const air = ((WeatherAirData *)(HLib_AllocHeapMemBlock(sizeof(WeatherAirData), SHEN_NAME_VALUE(WEATHER_WAIR))));
    air->lightIndex = lightIndex;
    air->tables = tables;
    air->tableCount = count;
    air->instructionFlags = 0x1fff;
    shenGetCurrentDateTime(&time);
    air->month = ((int8_t)(time.month));
    air->day = ((int8_t)(time.day));
    air->hour = ((int8_t)(time.hours));
    air->minute = ((int8_t)(time.minutes));
    air->second = ((int8_t)(time.seconds));
    air->seconds = air->hour * 3600 + air->minute * 60 + air->second;
    air->cloud = air->rain = air->snow = air->forecast = 0.0f;
    air->overcast = air->rainOrSnow = 0;
    air->skyMode = ((WeatherSkyMode)(-1));
#if SHENMUE_IS_DEMO
    air->direction = Weather_AllocateDirectionInterpolation();
    air->colour = Weather_AllocateColourInterpolation();
    air->ambient = Weather_AllocateInterpolation();
    air->intensity = Weather_AllocateInterpolation();
#endif
    air->rainColour = Weather_AllocateColourInterpolation();
    air->snowColour = Weather_AllocateColourInterpolation();
    air->rippleColour = Weather_AllocateColourInterpolation();
    air->fogNear = Weather_AllocateInterpolation();
    air->fogFar = Weather_AllocateInterpolation();
    air->fogColour = Weather_AllocateColourInterpolation();
    air->cloudColour01 = Weather_AllocateColourInterpolation();
    air->cloudColour23 = Weather_AllocateColourInterpolation();
    return air;
}

void Weather_FreeInterpolation(void *value);

void Weather_FreeAir(WeatherAirData *air) {
#if SHENMUE_IS_DEMO
    Weather_FreeDirectionInterpolation(air->direction);
    Weather_FreeColourInterpolation(air->colour);
    Weather_FreeInterpolation(air->ambient);
    Weather_FreeInterpolation(air->intensity);
#endif
    Weather_FreeColourInterpolation(air->rainColour);
    Weather_FreeColourInterpolation(air->snowColour);
    Weather_FreeColourInterpolation(air->rippleColour);
    Weather_FreeInterpolation(air->fogNear);
    Weather_FreeInterpolation(air->fogFar);
    Weather_FreeColourInterpolation(air->fogColour);
    Weather_FreeColourInterpolation(air->cloudColour01);
    Weather_FreeColourInterpolation(air->cloudColour23);
    HLib_FreeTaskDataDefault(((TaskData *)(air)));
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
    AdvanceColour(air->rainColour);
    AdvanceColour(air->snowColour);
    AdvanceColour(air->rippleColour);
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
    if (AdvanceColour(air->cloudColour01)) {
        const uint32_t colour = PackColour(&air->cloudColour01->current);
        g_skyScroll.cloudColours[0] = colour;
        g_skyScroll.cloudColours[1] = colour;
    }
    if (AdvanceColour(air->cloudColour23)) {
        const uint32_t colour = PackColour(&air->cloudColour23->current);
        g_skyScroll.cloudColours[2] = colour;
        g_skyScroll.cloudColours[3] = colour;
    }
}

#endif

void Weather_SetAirDateTime(WeatherAirData *air, int32_t month, int32_t day, int32_t hour, int32_t minute, int32_t second) {
    air->month = month;
    air->day = day;
    air->hour = hour;
    air->minute = minute;
    air->second = second;
    air->seconds = hour * 3600 + minute * 60 + second;
}

#if SHENMUE_IS_DEMO
void Weather_SetAirCloud(WeatherAirData *air, float intensity) {
    air->cloud = intensity;
}

void Weather_SetAirRain(WeatherAirData *air, float intensity) {
    air->rain = intensity;
}

void Weather_SetAirSnow(WeatherAirData *air, float intensity) {
    air->snow = intensity;
}

void Weather_SetAirForecast(WeatherAirData *air, float intensity) {
    air->forecast = intensity;
}

uint32_t Weather_GetAirRainColour(WeatherAirData *air) {
    Vector4 colour;
    return PackColour(Weather_GetInterpolationColour(air->rainColour, &colour));
}

uint32_t Weather_GetAirSnowColour(WeatherAirData *air) {
    Vector4 colour;
    return PackColour(Weather_GetInterpolationColour(air->snowColour, &colour));
}

uint32_t Weather_GetAirRippleColour(WeatherAirData *air) {
    Vector4 colour;
    return PackColour(Weather_GetInterpolationColour(air->rippleColour, &colour));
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
        if (g_skyScroll.mode)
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
        GameDateTime time;
        g_weatherAir = Weather_AllocateAir(0, g_defaultWeatherTables, 4);
#if SHENMUE_IS_S1
        EFFE_EnsureTemporaryWeather();
#endif
        g_weatherLightingEnabled = 1;
        shenGetCurrentDateTime(&time);
        Weather_SetAirDateTime(
            g_weatherAir, ((int8_t)(time.month)), ((int8_t)(time.day)), ((int8_t)(time.hours)), ((int8_t)(time.minutes)), ((int8_t)(time.seconds)));
#if SHENMUE_IS_S1
        Weather_ReadScheduleDateTime(
            g_weatherDateSchedule, ((int8_t)(time.year)), ((int8_t)(time.month)), ((int8_t)(time.day)), ((int8_t)(time.hours)), ((int8_t)(time.minutes)));
#if SHENMUE_DC_MODS
        WEXE_ApplyCloudGameData(Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule), -1);
#else
        Weather_ApplyWeatherEntry(g_cloudGameData, Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule), -1);
#endif
        Weather_ApplyWeatherEntry(g_fcasGameData, Weather_ReadScheduleForecastIntensity(g_weatherDateSchedule), -1);
        Weather_SetForcedRainValue(Weather_ReadScheduleRainIntensity(g_weatherDateSchedule));
        Weather_SetForcedSnowValue(Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule));
        ReadIntensities(g_weatherAir);
#else
        Weather_SetAirCloud(g_weatherAir, Weather_GetInterpolationValue(g_cloudGameData));
        Weather_SetAirRain(g_weatherAir, Weather_GetInterpolationValue(g_activeRainEntry));
        Weather_SetAirSnow(g_weatherAir, Weather_GetInterpolationValue(g_activeSnowEntry));
        Weather_SetAirForecast(g_weatherAir, Weather_GetInterpolationValue(g_fcasGameData));
#endif
        if (g_weatherFogEnabled == 1)
            Weather_ApplyLightingAndFog(g_weatherAir);
        if (g_weatherCloudEnabled == 1)
            Weather_LoadSky(g_weatherAir);
#if SHENMUE_IS_DEMO
        Weather_PublishAir(g_weatherAir);
        if (g_weatherLightingEnabled == 1) {
            SetRainEffectOffset(Weather_GetAirRainColour(g_weatherAir));
            Weather_UpdateRainOffset(Weather_GetAirSnowColour(g_weatherAir));
            Weather_UpdateColourRamp(Weather_GetAirRippleColour(g_weatherAir));
        }
#else
        if (g_weatherLightingEnabled == 1)
            PublishParticleColours(g_weatherAir);
#endif
    }
}

void EFFE_UpdateWeatherAir() {
#if SHENMUE_IS_DEMO
    GameDateTime time;
#endif
    if (!g_weatherAir)
        return;
    Weather_AdvanceInterpolation(g_cloudGameData);
    Weather_AdvanceInterpolation(g_fcasGameData);
#if SHENMUE_IS_DEMO
    shenGetCurrentDateTime(&time);
    Weather_SetAirDateTime(
        g_weatherAir, ((int8_t)(time.month)), ((int8_t)(time.day)), ((int8_t)(time.hours)), ((int8_t)(time.minutes)), ((int8_t)(time.seconds)));
    Weather_SetAirCloud(g_weatherAir, Weather_GetInterpolationValue(g_cloudGameData));
    Weather_SetAirRain(g_weatherAir, Weather_GetInterpolationValue(g_activeRainEntry));
    Weather_SetAirSnow(g_weatherAir, Weather_GetInterpolationValue(g_activeSnowEntry));
    Weather_SetAirForecast(g_weatherAir, Weather_GetInterpolationValue(g_fcasGameData));
#else
    ReadDateTime(g_weatherAir);
    ReadIntensities(g_weatherAir);
#endif
    if (g_weatherFogEnabled == 1)
        Weather_ApplyLightingAndFog(g_weatherAir);
    if (g_weatherCloudEnabled == 1)
        Weather_UpdateSky(g_weatherAir, SHENMUE_IS_S1 ? 500 : 450);
#if SHENMUE_IS_DEMO
    Weather_PublishAir(g_weatherAir);
    if (g_weatherLightingEnabled == 1) {
        SetRainEffectOffset(Weather_GetAirRainColour(g_weatherAir));
        Weather_UpdateRainOffset(Weather_GetAirSnowColour(g_weatherAir));
        Weather_UpdateColourRamp(Weather_GetAirRippleColour(g_weatherAir));
    }
#else
    if (g_weatherLightingEnabled == 1)
        PublishParticleColours(g_weatherAir);
#endif
}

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

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const char kWeatherSkyNames[6][9] = {"SCROLL60", "SCROLL61", "SCROLL66", "SCROLL63", "SCROLL64", "SCROLL65"};
#endif
