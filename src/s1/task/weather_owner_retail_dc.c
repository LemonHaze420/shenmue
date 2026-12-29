#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/effe_weather_dc.h"
#include "s1/task/weather_utils_dc.h"

#if defined(SHENMUE_S1_SHC)
struct WeatherState g_weatherState = SHEN_ZERO;
#else
int32_t g_shouldReadWeatherForDateTime = 0;
Task *g_weatherExecuteTask = nullptr;
int32_t g_weatherLastYear = 0, g_weatherLastMonth = 0, g_weatherLastDay = 0, g_weatherLastHour = 0, g_weatherLastMinute = 0;
WeatherAirData *g_weatherAir = nullptr;
int32_t g_weatherFogEnabled = 0, g_weatherCloudEnabled = 0, g_weatherLightingEnabled = 0;
#endif
WeatherFixc *g_tmpWeatherData = nullptr;
int32_t g_effeWeatherFlag = 0;
uint32_t g_weatherInstructionFlags = 0;
int32_t g_weatherBudgetEnabled = 0;
#if defined(SHENMUE_S1_SHC)
struct WeatherOverrideState g_weatherOverrides = SHEN_ZERO;
#else
int32_t g_pendingWeatherOverrides = 0, g_pendingWeatherClearOverrides = 0;
WeatherOverrideInterpolation g_cloudOverrideInterpolation = SHEN_ZERO, g_rainOverrideInterpolation = SHEN_ZERO, g_snowOverrideInterpolation = SHEN_ZERO;
#endif
Vector3 g_weatherEffectScratch = SHEN_ZERO;
#if defined(SHENMUE_S1_SHC)
static struct {
    float ambient;
    float intensity;
} s_weatherPublished = SHEN_ZERO;
#else
float g_weatherPublishedAmbient = 0.0f, g_weatherPublishedIntensity = 0.0f;
#endif
float g_rainSpawnScale = 0.0f, g_rainVisualBlend = 0.0f;

#if defined(SHENMUE_S1_SHC)
float Weather_GetPublishedAmbient(void) {
    return s_weatherPublished.ambient;
}

void Weather_SetPublishedAmbient(float ambient) {
    s_weatherPublished.ambient = ambient;
}

float Weather_GetPublishedIntensity(void) {
    return s_weatherPublished.intensity;
}

void Weather_SetPublishedIntensity(float intensity) {
    s_weatherPublished.intensity = intensity;
}
#endif

void Weather_ResetInterpolatedOverrides() {
    g_pendingWeatherOverrides = 0;
    g_pendingWeatherClearOverrides = 0;
#if defined(SHENMUE_S1_SHC)
    g_cloudOverrideInterpolation.stepsRemain = 0;
    g_cloudOverrideInterpolation.curr = 0.0f;
    g_cloudOverrideInterpolation.step = 0.0f;
    g_cloudOverrideInterpolation.target = 0.0f;
    g_rainOverrideInterpolation.stepsRemain = 0;
    g_rainOverrideInterpolation.curr = 0.0f;
    g_rainOverrideInterpolation.step = 0.0f;
    g_rainOverrideInterpolation.target = 0.0f;
    g_snowOverrideInterpolation.stepsRemain = 0;
    g_snowOverrideInterpolation.curr = 0.0f;
    g_snowOverrideInterpolation.step = 0.0f;
    g_snowOverrideInterpolation.target = 0.0f;
#else
    g_cloudOverrideInterpolation.stepsRemain = 0;
    g_cloudOverrideInterpolation.target = 0.0f;
    g_rainOverrideInterpolation.stepsRemain = 0;
    g_rainOverrideInterpolation.target = 0.0f;
    g_snowOverrideInterpolation.stepsRemain = 0;
    g_snowOverrideInterpolation.target = 0.0f;
    g_cloudOverrideInterpolation.curr = g_cloudOverrideInterpolation.target;
    g_cloudOverrideInterpolation.step = g_cloudOverrideInterpolation.target;
    g_rainOverrideInterpolation.curr = g_rainOverrideInterpolation.target;
    g_rainOverrideInterpolation.step = g_rainOverrideInterpolation.target;
    g_snowOverrideInterpolation.curr = g_snowOverrideInterpolation.target;
    g_snowOverrideInterpolation.step = g_snowOverrideInterpolation.target;
#endif
}

#include "s1/task/time_dc.h"

#if defined(SHENMUE_S1_SHC)
#define WEATHER_MIN_RAIN 0.3f
#else
#define WEATHER_MIN_RAIN 0.29999998f
#define Weather_AllowScheduleOverrides(allow) (g_allowWeatherOverrideValues = (allow))

void WEXE_InterpolateWeatherOverride(int32_t channel) {
    WeatherOverrideInterpolation *entry;
    int32_t mask;
    switch (channel) {
    case 0:
        entry = &g_cloudOverrideInterpolation;
        mask = kWeatherOverrideCloud;
        break;
    case 1:
        entry = &g_rainOverrideInterpolation;
        mask = kWeatherOverrideRain;
        break;
    case 2:
        entry = &g_snowOverrideInterpolation;
        mask = kWeatherOverrideSnow;
        break;
    case 3:
        g_rainOverrideInterpolation.stepsRemain = ((int32_t)(((uint32_t)(g_rainOverrideInterpolation.stepsRemain)) - 1U));
        g_snowOverrideInterpolation.stepsRemain = ((int32_t)(((uint32_t)(g_snowOverrideInterpolation.stepsRemain)) - 1U));
        if (g_rainOverrideInterpolation.stepsRemain < 1) {
            g_rainOverrideInterpolation.stepsRemain = 0;
            g_snowOverrideInterpolation.stepsRemain = 0;
            g_snowOverrideInterpolation.curr = g_snowOverrideInterpolation.target;
            g_rainOverrideInterpolation.curr = g_rainOverrideInterpolation.target;
            if (g_pendingWeatherClearOverrides & kWeatherOverrideDual) {
                g_pendingWeatherClearOverrides &= ~kWeatherOverrideDual;
                g_pendingWeatherOverrides &= ~kWeatherOverrideDual;
                Weather_SetScheduleOverride(1, 0, 0.0f);
                Weather_SetScheduleOverride(2, 0, 0.0f);
                return;
            }
        } else {
            g_rainOverrideInterpolation.curr += g_rainOverrideInterpolation.step;
            g_snowOverrideInterpolation.curr += g_snowOverrideInterpolation.step;
        }
        Weather_SetScheduleOverride(1, 1, g_rainOverrideInterpolation.curr);
        Weather_SetScheduleOverride(2, 1, g_snowOverrideInterpolation.curr);
        return;
    default:
        return;
    }
    entry->stepsRemain = ((int32_t)(((uint32_t)(entry->stepsRemain)) - 1U));
    if (entry->stepsRemain < 1) {
        entry->stepsRemain = 0;
        entry->curr = entry->target;
        if (g_pendingWeatherClearOverrides & mask) {
            g_pendingWeatherClearOverrides &= ~mask;
            g_pendingWeatherOverrides &= ~mask;
            Weather_SetScheduleOverride(channel, 0, 0.0f);
            return;
        }
    } else {
        entry->curr += entry->step;
    }
    Weather_SetScheduleOverride(channel, 1, entry->curr);
}
#endif

void WEXE_SetInterpolatedWeatherOverride(register int32_t weatherType, int32_t allowOverrides, int32_t stepsRemain, float targetIntensity) {
    int32_t futureMinutes;
    int32_t pending;
    float rainTarget;
    float snowTarget;
    float rainStep;
    float snowStep;
    float steps;
    GameDateTime now;
    shenGetCurrentDateTime(&now);
    Weather_ReadScheduleDateTime(g_weatherDateSchedule, now.year, now.month, now.day, now.hours, now.minutes);
    if (targetIntensity < 0.0f)
        targetIntensity = 0.0f;
    else if (targetIntensity > 1.0f)
        targetIntensity = 1.0f;
    futureMinutes = stepsRemain / 120 + 1;
    steps = ((float)(stepsRemain));
    pending = g_pendingWeatherOverrides;
    switch (weatherType) {
    case 0:
        g_pendingWeatherOverrides |= kWeatherOverrideCloud;
        g_cloudOverrideInterpolation.stepsRemain = stepsRemain;
        g_cloudOverrideInterpolation.curr = Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule);
        if (allowOverrides) {
            g_pendingWeatherClearOverrides |= kWeatherOverrideCloud;
            Weather_AllowScheduleOverrides(0);
            Weather_ReadScheduleDateTime(g_weatherDateSchedule, now.year, now.month, now.day, now.hours, now.minutes + futureMinutes);
            targetIntensity = Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule);
            Weather_AllowScheduleOverrides(1);
        } else {
            g_pendingWeatherClearOverrides &= ~kWeatherOverrideCloud;
        }
        g_cloudOverrideInterpolation.target = targetIntensity;
        g_cloudOverrideInterpolation.step = stepsRemain ? (g_cloudOverrideInterpolation.target - g_cloudOverrideInterpolation.curr) / steps : 0.0f;
        WEXE_InterpolateWeatherOverride(0);
        Weather_ApplyWeatherEntry(g_cloudGameData, g_cloudOverrideInterpolation.curr, 0);
        break;
    case 1:
        if (pending & kWeatherOverrideDual)
            break;
        g_pendingWeatherOverrides |= kWeatherOverrideRain;
        g_rainOverrideInterpolation.stepsRemain = stepsRemain;
        g_rainOverrideInterpolation.curr = Weather_ReadScheduleRainIntensity(g_weatherDateSchedule);
        if (allowOverrides) {
            g_pendingWeatherClearOverrides |= kWeatherOverrideRain;
            Weather_AllowScheduleOverrides(0);
            Weather_ReadScheduleDateTime(g_weatherDateSchedule, now.year, now.month, now.day, now.hours, now.minutes + futureMinutes);
            targetIntensity = Weather_ReadScheduleRainIntensity(g_weatherDateSchedule);
            Weather_AllowScheduleOverrides(1);
        } else {
            g_pendingWeatherClearOverrides &= ~kWeatherOverrideRain;
        }
        g_rainOverrideInterpolation.target = targetIntensity;
        g_rainOverrideInterpolation.step = stepsRemain ? (g_rainOverrideInterpolation.target - g_rainOverrideInterpolation.curr) / steps : 0.0f;
        WEXE_InterpolateWeatherOverride(1);
        WEXE_ApplyRainGameData(g_rainOverrideInterpolation.curr, 0);
        WEXE_ApplyWindGameData(g_rainOverrideInterpolation.curr, 0);
        break;
    case 2:
        if (pending & kWeatherOverrideDual)
            break;
        g_pendingWeatherOverrides |= kWeatherOverrideSnow;
        g_snowOverrideInterpolation.stepsRemain = stepsRemain;
        g_snowOverrideInterpolation.curr = Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule);
        if (allowOverrides) {
            g_pendingWeatherClearOverrides |= kWeatherOverrideSnow;
            Weather_AllowScheduleOverrides(0);
            Weather_ReadScheduleDateTime(g_weatherDateSchedule, now.year, now.month, now.day, now.hours, now.minutes + futureMinutes);
            targetIntensity = Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule);
            Weather_AllowScheduleOverrides(1);
        } else {
            g_pendingWeatherClearOverrides &= ~kWeatherOverrideSnow;
        }
        g_snowOverrideInterpolation.target = targetIntensity;
        g_snowOverrideInterpolation.step = stepsRemain ? (g_snowOverrideInterpolation.target - g_snowOverrideInterpolation.curr) / steps : 0.0f;
        WEXE_InterpolateWeatherOverride(2);
        WEXE_ApplySnowGameData(g_snowOverrideInterpolation.curr, 0);
        break;
    case 3:
        if (pending & kWeatherOverrideRain)
            break;
        if (pending & kWeatherOverrideSnow)
            break;
        g_pendingWeatherOverrides |= kWeatherOverrideDual;
        g_rainOverrideInterpolation.stepsRemain = stepsRemain;
        g_rainOverrideInterpolation.curr = Weather_ReadScheduleRainIntensity(g_weatherDateSchedule);
        g_snowOverrideInterpolation.stepsRemain = stepsRemain;
        g_snowOverrideInterpolation.curr = Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule);
        Weather_ReadScheduleDateTime(g_weatherDateSchedule, now.year, now.month, now.day, now.hours, now.minutes + futureMinutes);
        Weather_AllowScheduleOverrides(0);
        rainTarget = Weather_ReadScheduleRainIntensity(g_weatherDateSchedule);
        snowTarget = Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule);
        Weather_AllowScheduleOverrides(1);
        if (allowOverrides) {
            g_pendingWeatherClearOverrides |= kWeatherOverrideDual;
            g_rainOverrideInterpolation.target = rainTarget;
            g_snowOverrideInterpolation.target = snowTarget;
        } else {
            g_pendingWeatherClearOverrides &= ~kWeatherOverrideDual;
            if (snowTarget > rainTarget)
                rainTarget = snowTarget;
            if (rainTarget > 0.0f && rainTarget < WEATHER_MIN_RAIN)
                rainTarget = 0.7f;
            g_rainOverrideInterpolation.target = 0.0f;
            g_snowOverrideInterpolation.target = rainTarget;
        }
        if (stepsRemain) {
            rainStep = (g_rainOverrideInterpolation.target - g_rainOverrideInterpolation.curr) / steps;
            snowStep = (g_snowOverrideInterpolation.target - g_snowOverrideInterpolation.curr) / steps;
        } else {
            snowStep = 0.0f;
            rainStep = 0.0f;
        }
        g_rainOverrideInterpolation.step = rainStep;
        g_snowOverrideInterpolation.step = snowStep;
        WEXE_InterpolateWeatherOverride(3);
        WEXE_ApplyRainGameData(g_rainOverrideInterpolation.curr, 0);
        WEXE_ApplyWindGameData(g_rainOverrideInterpolation.curr, 0);
        WEXE_ApplySnowGameData(g_snowOverrideInterpolation.curr, 0);
        break;
    }
}

#if defined(SHENMUE_S1_SHC)

#define WEATHER_STEP_OVERRIDE(id, mask, track)                             \
    do {                                                                   \
        (track).stepsRemain = (int32_t)((uint32_t)(track).stepsRemain - 1U);\
        if ((track).stepsRemain <= 0) {                                    \
            (track).stepsRemain = 0;                                       \
            (track).curr = (track).target;                                 \
            if (g_pendingWeatherClearOverrides & (mask)) {                 \
                g_pendingWeatherClearOverrides &= ~(mask);                 \
                g_pendingWeatherOverrides &= ~(mask);                      \
                Weather_SetScheduleOverride(id, 0, 0.0f);                  \
            } else {                                                       \
                Weather_SetScheduleOverride(id, 1, (track).curr);          \
            }                                                              \
        } else {                                                           \
            (track).curr += (track).step;                                  \
            Weather_SetScheduleOverride(id, 1, (track).curr);              \
        }                                                                  \
    } while (0)

void WEXE_InterpolateWeatherOverride(int32_t channel) {
    switch (channel) {
    case 0:
        WEATHER_STEP_OVERRIDE(0, kWeatherOverrideCloud, g_cloudOverrideInterpolation);
        break;
    case 1:
        WEATHER_STEP_OVERRIDE(1, kWeatherOverrideRain, g_rainOverrideInterpolation);
        break;
    case 2:
        WEATHER_STEP_OVERRIDE(2, kWeatherOverrideSnow, g_snowOverrideInterpolation);
        break;
    case 3:
        g_rainOverrideInterpolation.stepsRemain = ((int32_t)(((uint32_t)(g_rainOverrideInterpolation.stepsRemain)) - 1U));
        g_snowOverrideInterpolation.stepsRemain = ((int32_t)(((uint32_t)(g_snowOverrideInterpolation.stepsRemain)) - 1U));
        if (g_rainOverrideInterpolation.stepsRemain <= 0) {
            g_rainOverrideInterpolation.stepsRemain = 0;
            g_snowOverrideInterpolation.stepsRemain = 0;
            g_rainOverrideInterpolation.curr = g_rainOverrideInterpolation.target;
            g_snowOverrideInterpolation.curr = g_snowOverrideInterpolation.target;
            if (g_pendingWeatherClearOverrides & kWeatherOverrideDual) {
                g_pendingWeatherClearOverrides &= ~kWeatherOverrideDual;
                g_pendingWeatherOverrides &= ~kWeatherOverrideDual;
                Weather_SetScheduleOverride(1, 0, 0.0f);
                Weather_SetScheduleOverride(2, 0, 0.0f);
            } else {
                Weather_SetScheduleOverride(1, 1, g_rainOverrideInterpolation.curr);
                Weather_SetScheduleOverride(2, 1, g_snowOverrideInterpolation.curr);
            }
        } else {
            g_rainOverrideInterpolation.curr += g_rainOverrideInterpolation.step;
            g_snowOverrideInterpolation.curr += g_snowOverrideInterpolation.step;
            Weather_SetScheduleOverride(1, 1, g_rainOverrideInterpolation.curr);
            Weather_SetScheduleOverride(2, 1, g_snowOverrideInterpolation.curr);
        }
        break;
    }
}

#undef WEATHER_STEP_OVERRIDE
#endif

#undef WEATHER_MIN_RAIN

void EFFE_RestoreTemporaryWeather() {
    EFFE_RestoreWeather(g_tmpWeatherData);
    g_effeWeatherFlag = 1;
    EFFE_ProcessWeather(1.5f);
    EFFE_InitializeSnowWeatherSystems(1.15f);
    Weather_TickPerSystemValues(0.95f);
}

void EFFE_Init() {
    uint32_t index;
    g_rainSpawnScale = 0.049999997f;
    g_rainVisualBlend = 1.0f;
    EFFE_InitializeWeatherCamera(2.5f, 4.0f, 4.0f, 0.29999998f);
    Weather_ResetScheduleOverrides();
    Weather_ResetInterpolatedOverrides();
#if defined(SHENMUE_S1_SHC)
    s_weatherPublished.ambient = 0.0f;
    s_weatherPublished.intensity = 0.0f;
#else
    g_weatherPublishedIntensity = 0.0f;
    g_weatherPublishedAmbient = g_weatherPublishedIntensity;
#endif
    EFFE_InitializeWeatherTables();
    g_isWeatherSystemAvailable = 0;
    g_shouldReadWeatherForDateTime = 1;
    g_weatherExecuteTask = HLib_EnqueueTaskWithoutParameter(EFFE_UpdateWeatherTask, 13, 8);
    g_weatherDateSchedule = Weather_CreateDateSchedule(86);
    g_weatherLastMinute = 0;
    g_weatherLastHour = 0;
    g_weatherLastDay = 0;
    g_weatherLastMonth = 0;
    g_weatherLastYear = 0;
    g_weatherAir = nullptr;
    g_weatherFogEnabled = 1;
    g_weatherCloudEnabled = 1;
    g_weatherLightingEnabled = 1;
    g_cloudGameData = Weather_AllocateInterpolation();
    g_fcasGameData = Weather_AllocateInterpolation();
    g_weatherWindData = nullptr;
    g_weatherWindLinks = nullptr;
    g_activeWeatherNodes = nullptr;
    g_activeRainEntry = Weather_AllocateInterpolation();
#if defined(SHENMUE_S1_SHC)
    g_rainEffectOffset = Weather_GetDefaultRainColour();
    Weather_GetDefaultRainDimensions(&g_rainParticleWidth, &g_rainParticleHeight);
    Weather_GetDefaultRainVelocity(&g_rainEffectVector0);
    Weather_GetDefaultRainVelocityRange(&g_rainEffectVector1);
    g_activeSnowEntry = Weather_AllocateInterpolation();
    g_rainUpdateOffset = Weather_GetDefaultSnowColour();
    g_snowParticleSize = Weather_GetDefaultSnowSize();
    Weather_GetDefaultSnowVelocity(&g_snowEffectVector0);
    Weather_GetDefaultSnowVelocityRange(&g_snowEffectVector1);
    g_activeWindEntry = Weather_AllocateInterpolation();
    g_weatherColourRampValue = Weather_GetDefaultRippleColour();
    g_rippleParticleSize = Weather_GetDefaultRippleSize();
#else
    g_rainEffectOffset = 0x15b7b9bbU;
    g_rainParticleWidth = 0.0034999999f;
    g_rainParticleHeight = 0.14999999f;
    g_rainEffectVector0.x = 0.0f;
    g_rainEffectVector0.y = -0.27999997f;
    g_rainEffectVector0.z = 0.0f;
    g_rainEffectVector1.x = 0.0f;
    g_rainEffectVector1.y = 0.0f;
    g_rainEffectVector1.z = 0.0f;
    g_activeSnowEntry = Weather_AllocateInterpolation();
    g_rainUpdateOffset = 0xe8cdc8d1U;
    g_snowParticleSize = 0.08f;
    g_snowEffectVector0.x = 0.0f;
    g_snowEffectVector0.y = -0.095f;
    g_snowEffectVector0.z = 0.0f;
    g_snowEffectVector1.x = 0.012999999f;
    g_snowEffectVector1.y = 0.02f;
    g_snowEffectVector1.z = 0.012999999f;
    g_activeWindEntry = Weather_AllocateInterpolation();
    g_weatherColourRampValue = 0xa0ffffffU;
    g_rippleParticleSize = 0.14999999f;
#endif
    g_weatherInstructionFlags = 0x1fff;
    for (index = 0; index < 2; ++index) {
        WeatherClipSet *set = &g_weatherClipSets[index];
        set->enabled = 0;
        set->count = 0;
        set->records = nullptr;
    }
    WIND_InitializeSakuraWindState();
    if (!g_weatherWindData)
        g_weatherWindData = EFFE_AllocateWind();
    g_tmpWeatherData = nullptr;
    g_effeWeatherFlag = 0;
    EFFE_EnsureTemporaryWeather();
    EFFE_DetachTemporaryWeather();
}

void EFFE_FreeWeatherFixc(WeatherFixc *weather);

void EFFE_ReleaseTemporaryWeather() {
    if (g_tmpWeatherData) {
        EFFE_DetachWeather(g_tmpWeatherData);
        EFFE_FreeWeatherFixc(g_tmpWeatherData);
        g_tmpWeatherData = nullptr;
        g_effeWeatherFlag = 0;
    }
}

void EFFE_EnsureTemporaryWeather() {
    if (!g_tmpWeatherData) {
        if (g_effeWeatherFlag)
            return;
        g_tmpWeatherData = EFFE_AllocateWeatherCara(0x38e3);
    } else if (g_effeWeatherFlag) {
        return;
    }
    EFFE_RestoreTemporaryWeather();
}

void EFFE_DetachTemporaryWeather() {
    if (g_tmpWeatherData && g_effeWeatherFlag) {
        EFFE_DetachWeather(g_tmpWeatherData);
        g_effeWeatherFlag = 0;
    }
}

#endif
