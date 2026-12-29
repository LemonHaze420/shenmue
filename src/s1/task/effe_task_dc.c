#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_weather_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/effe_air_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/came_dc.h"
#include "s1/game_display_dc.h"
#endif
#include "enhancements/misc_mods_dc.h"

#if SHENMUE_DC_MODS
static int32_t modWeatherSettings[5];

static float GetModWeather(float intensity, int32_t level) {
    if (MOD_ENABLED(DisableWeather))
        return 0.0f;
    return MOD_ENABLED(WeatherOverride) ? (float)level / 100.0f : intensity;
}

static void RefreshModWeather(void) {
    int32_t settings[5];
    int32_t index;
    int32_t changed = 0;
    settings[0] = MOD_VALUE(DisableWeather);
    settings[1] = MOD_VALUE(WeatherOverride);
    settings[2] = MOD_VALUE(CloudLevel);
    settings[3] = MOD_VALUE(RainLevel);
    settings[4] = MOD_VALUE(SnowLevel);
    for (index = 0; index < 5; ++index) {
        if (modWeatherSettings[index] != settings[index]) {
            modWeatherSettings[index] = settings[index];
            changed = 1;
        }
    }
    if (changed)
        g_weatherLastMinute = -1;
}
#endif

void EFFE_UpdateWeatherTask(TaskData *taskData) {
    if (!g_isWeatherSystemAvailable)
        return;
#if SHENMUE_IS_S1
    g_rainVisualBlend = 1.0f;
    g_rainSpawnScale = 0.049999997f;
#endif
#if SHENMUE_DC_MODS
    RefreshModWeather();
#endif
    if (!g_shouldReadWeatherForDateTime) {
#if SHENMUE_IS_S1
        int32_t year;
        int32_t month;
        int32_t day;
#endif
        GameDateTime time;
        shenGetCurrentDateTime(&time);
#if SHENMUE_IS_S1
        year = ((int8_t)(time.year));
        month = ((int8_t)(time.month));
        day = ((int8_t)(time.day));

        if (g_weatherLastYear != year || g_weatherLastMonth != month || g_weatherLastDay != day) {
#else
        if (g_weatherLastYear != time.year || g_weatherLastMonth != time.month || g_weatherLastDay != time.day) {
#endif
            if (g_weatherWindData) {
#if SHENMUE_IS_S1
                Weather_ReadScheduleDateTime(g_weatherDateSchedule, year, month, day, ((int8_t)(time.hours)), ((int8_t)(time.minutes)));
#else
                Weather_ReadScheduleDateTime(g_weatherDateSchedule, time.year, time.month, time.day, time.hours, time.minutes);
#endif
                WIND_SetAngle(g_weatherWindData, ((int32_t)(Weather_ReadScheduleWindAngle(g_weatherDateSchedule))));
                WIND_SetStrength(g_weatherWindData, Weather_ReadScheduleWindStrength(g_weatherDateSchedule) / 30.0f);
            }
#if SHENMUE_IS_S1
            g_weatherLastYear = year;
            g_weatherLastMonth = month;
            g_weatherLastDay = day;
#else
            g_weatherLastYear = time.year;
            g_weatherLastMonth = time.month;
            g_weatherLastDay = time.day;
#endif
        }
#if SHENMUE_IS_S1
        if (g_pendingWeatherOverrides & kWeatherOverrideCloud) {
            WEXE_InterpolateWeatherOverride(0);
            WEXE_ApplyCloudGameData(g_cloudOverrideInterpolation.curr, 0);
        }
        if (!(g_pendingWeatherOverrides & kWeatherOverrideDual)) {
            if (g_pendingWeatherOverrides & kWeatherOverrideRain) {
                WEXE_InterpolateWeatherOverride(1);
                WEXE_ApplyRainGameData(g_rainOverrideInterpolation.curr, 0);
                WEXE_ApplyWindGameData(g_rainOverrideInterpolation.curr, 0);
            }
            if (g_pendingWeatherOverrides & kWeatherOverrideSnow) {
                WEXE_InterpolateWeatherOverride(2);
                WEXE_ApplySnowGameData(g_snowOverrideInterpolation.curr, 0);
            }
        } else {
            WEXE_InterpolateWeatherOverride(3);
            WEXE_ApplyRainGameData(g_rainOverrideInterpolation.curr, 0);
            WEXE_ApplyWindGameData(g_rainOverrideInterpolation.curr, 0);
            WEXE_ApplySnowGameData(g_snowOverrideInterpolation.curr, 0);
        }
#endif
#if SHENMUE_IS_S1
        if (g_weatherLastHour != ((int8_t)(time.hours)) || g_weatherLastMinute != ((int8_t)(time.minutes))) {
#else
        if (g_weatherLastHour != time.hours || g_weatherLastMinute != time.minutes) {
#endif
            GameDateTime increment;
            increment.year = 0;
            increment.month = 0;
            increment.day = 0;
            increment.hours = 0;
            increment.minutes = 1;
            increment.seconds = 0;
            IncrementCurrentDateTime(&(time), &increment);
#if SHENMUE_IS_S1
            Weather_ReadScheduleDateTime(
                g_weatherDateSchedule, ((int8_t)(time.year)), ((int8_t)(time.month)), ((int8_t)(time.day)), ((int8_t)(time.hours)), ((int8_t)(time.minutes)));
#else
            Weather_ReadScheduleDateTime(g_weatherDateSchedule, time.year, time.month, time.day, time.hours, time.minutes);
#endif
#if SHENMUE_IS_S1
            if (!(g_pendingWeatherOverrides & kWeatherOverrideCloud))
                WEXE_ApplyCloudGameData(Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule), 120);
            if (!(g_pendingWeatherOverrides & kWeatherOverrideDual)) {
                if (!(g_pendingWeatherOverrides & kWeatherOverrideRain)) {
                    WEXE_ApplyRainGameData(Weather_ReadScheduleRainIntensity(g_weatherDateSchedule), 120);
                    WEXE_ApplyWindGameData(Weather_ReadScheduleRainIntensity(g_weatherDateSchedule), 120);
                }
                if (!(g_pendingWeatherOverrides & kWeatherOverrideSnow))
                    WEXE_ApplySnowGameData(Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule), 120);
            }
            WEXE_ApplyFcasGameData(Weather_ReadScheduleForecastIntensity(g_weatherDateSchedule), 120);
#else
            Weather_ApplyWeatherEntry(g_cloudGameData, g_weatherDateSchedule->cloud->intensity, 70);
            Weather_ApplyWeatherEntry(g_fcasGameData, g_weatherDateSchedule->forecast->intensity, 70);
            WEXE_ApplyRainGameData(g_weatherDateSchedule->rain->intensity, 70);
            WEXE_ApplyWindGameData(g_weatherDateSchedule->rain->intensity, 70);
            WEXE_ApplySnowGameData(g_weatherDateSchedule->snow->intensity, 70);
#endif
#if SHENMUE_IS_S1
            g_weatherLastHour = ((int8_t)(time.hours));
            g_weatherLastMinute = ((int8_t)(time.minutes));
#else
            g_weatherLastHour = time.hours;
            g_weatherLastMinute = time.minutes;
#endif
        }
    }
    if (g_weatherWindData)
        Weather_Wind_UpdateFromWDAT(g_weatherWindData);
    EFFE_UpdateWeatherWindLinks();
    EFFE_UpdateWeatherAir();
#if SHENMUE_IS_S1
    CAME_GetEyePosition(&g_weatherEffectScratch);
    Weather_UpdateWCCPClipSet0();
    Weather_UpdateWCCPClipSet1();
#endif
    WEXE_UpdateWeatherCameraPosition();
    EFFE_UpdateWeatherNodes();
#if SHENMUE_IS_S1
    EFFE_UpdateWeatherDrawBits(g_bShouldDraw);
#else
    EFFE_UpdateWeatherClipSelection();
#endif
}

WeatherDateSchedule *Weather_GetDateSchedule() {
    return g_weatherDateSchedule;
}

void Weather_FreeActiveAir() {
    if (g_weatherAir) {
        Weather_FreeAir(g_weatherAir);
        g_weatherAir = nullptr;
        g_weatherLightingEnabled = 0;
    }
}

WeatherAirData *Weather_GetActiveAir() {
    return g_weatherAir;
}

#if SHENMUE_IS_S1
void Weather_SetFogEnabled(int32_t enabled) {
    g_weatherFogEnabled = enabled;
}

int32_t Weather_GetFogEnabled() {
    return g_weatherFogEnabled;
}

void Weather_SetCloudEnabled(int32_t enabled) {
    g_weatherCloudEnabled = enabled;
}

int32_t Weather_GetCloudEnabled() {
    return g_weatherCloudEnabled;
}
#endif

void Weather_SetLightingEnabled(int32_t enabled) {
    g_weatherLightingEnabled = enabled;
}

int32_t Weather_GetLightingEnabled() {
    return g_weatherLightingEnabled;
}

void Weather_SetCloudValue(float intensity) {
#if SHENMUE_DC_MODS
    intensity = GetModWeather(intensity, MOD_VALUE(CloudLevel));
#endif
    Weather_ResetInterpolation(g_cloudGameData, intensity);
}

void Weather_SetFcasValue(float intensity) {
    Weather_ResetInterpolation(g_fcasGameData, intensity);
}

void Weather_SetAirTableEntry(WeatherAirData *air, int32_t index, const WeatherSample *samples, int32_t count);

void Weather_SetAirTable(int32_t index, const WeatherSample *samples, int32_t count) {
    if (g_weatherAir)
        Weather_SetAirTableEntry(g_weatherAir, index, samples, count);
}

uint32_t Weather_GetRainEffectOffset() {
    return g_rainEffectOffset;
}

#endif

#if SHENMUE_IS_S1
#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "s1/dlst_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/weather_utils_dc.h"
#include "s1/task/effe_weather_dc.h"

#if SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)
uint32_t g_rainEffectOffset = 0, g_rainUpdateOffset = 0;
float g_rainParticleWidth = 0.0f, g_rainParticleHeight = 0.0f, g_snowParticleSize = 0.0f, g_rippleParticleSize = 0.0f;
Vector3 g_rainEffectVector0 = SHEN_ZERO, g_rainEffectVector1 = SHEN_ZERO, g_snowEffectVector0 = SHEN_ZERO, g_snowEffectVector1 = SHEN_ZERO;
uint32_t g_weatherColourRampValue = 0;
#endif

void WEXE_ApplyCloudGameData(float intensity, int32_t steps) {
#if SHENMUE_DC_MODS
    intensity = GetModWeather(intensity, MOD_VALUE(CloudLevel));
#endif
    Weather_ApplyWeatherEntry(g_cloudGameData, intensity, steps);
}

float WEXE_GetCloudIntensity() {
    return Weather_GetInterpolationValue(g_cloudGameData);
}

void WEXE_ApplyFcasGameData(float intensity, int32_t steps) {
    Weather_ApplyWeatherEntry(g_fcasGameData, intensity, steps);
}

float WEXE_GetFcasIntensity() {
    return Weather_GetInterpolationValue(g_fcasGameData);
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void WIND_UpdateWeatherData() {
    if (g_weatherWindData)
        Weather_Wind_UpdateFromWDAT(g_weatherWindData);
}
#endif

void EFFE_UpdateWeatherWindLinks() {
    WeatherWindLink *node;
    for (node = g_weatherWindLinks; node; node = DLST_GetNext(node))
        Weather_Wind_UpdateFromWDAT(DLST_GetValue(node));
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
int32_t WIND_GetRegisteredWinds(WeatherWindData **values) {
    WeatherWindLink *node;
    int32_t count = 0;
    for (node = g_weatherWindLinks; node; node = DLST_GetNext(node), ++count)
        values[count] = DLST_GetValue(node);
    return count;
}

int32_t WIND_CountRegisteredWinds() {
    WeatherWindLink *node;
    int32_t count = 0;
    for (node = g_weatherWindLinks; node; node = DLST_GetNext(node), ++count) {
    }
    return count;
}

static int32_t IsWeatherActive(WeatherFixc *weather);
#else
static int32_t IsWeatherActive(WeatherFixc *weather) {
    if (DLST_FindValue(g_activeWeatherNodes, weather))
        return 1;
    return 0;
}
#endif

void EFFE_RestoreWeather(WeatherFixc *weather) {
    void *added;
    void *head;
    if (IsWeatherActive(weather))
        return;
    added = DLST_Create(GetWeatherType(weather), weather);
    head = g_activeWeatherNodes;
#if defined(SHENMUE_S1_SHC)
    if (!head)
        g_activeWeatherNodes = ((ActiveWeatherNode *)(added));
    else
        DLST_Link(DLST_GetTail(head), added);
#else
    if (head)
        DLST_Link(DLST_GetTail(head), added);
    else
        g_activeWeatherNodes = ((ActiveWeatherNode *)(added));
#endif
    if (WeatherHasRain(weather)) {
        EFFE_SetWeatherRainCount(weather, Weather_GetInterpolationValue(g_activeRainEntry));
        if (IsWeatherEntryInterpolating(g_activeRainEntry))
            EFFE_ApplyWeatherRainIntensity(weather, Weather_GetInterpolationTarget(g_activeRainEntry), Weather_GetInterpolationStepsRemaining(g_activeRainEntry));
        EFFE_SetWeatherRainSeed(weather, g_rainEffectOffset);
        EFFE_SetWeatherRainDimensions(weather, g_rainParticleWidth, g_rainParticleHeight);
        EFFE_SetWeatherRainVectors(weather, &g_rainEffectVector0, &g_rainEffectVector1);
    }
    if (WeatherHasSnow(weather)) {
        EFFE_SetWeatherSnowCount(weather, Weather_GetInterpolationValue(g_activeSnowEntry));
        if (IsWeatherEntryInterpolating(g_activeSnowEntry))
            EFFE_ApplyWeatherSnowIntensity(weather, Weather_GetInterpolationTarget(g_activeSnowEntry), Weather_GetInterpolationStepsRemaining(g_activeSnowEntry));
        EFFE_SetWeatherSnowSeed(weather, g_rainUpdateOffset);
        EFFE_SetWeatherSnowSize(weather, g_snowParticleSize);
        EFFE_SetWeatherSnowVectors(weather, &g_snowEffectVector0, &g_snowEffectVector1);
    }
    if (WeatherHasRipple(weather)) {
        EFFE_SetWeatherRippleCount(weather, Weather_GetInterpolationValue(g_activeWindEntry));
        if (IsWeatherEntryInterpolating(g_activeWindEntry))
            EFFE_ApplyWeatherRippleIntensity(weather, Weather_GetInterpolationTarget(g_activeWindEntry), Weather_GetInterpolationStepsRemaining(g_activeWindEntry));
        EFFE_SetWeatherRippleColour(weather, g_weatherColourRampValue);
        EFFE_SetWeatherRippleSize(weather, g_rippleParticleSize);
    }
    if (g_weatherWindData)
        AttachWind(weather, g_weatherWindData);
}

void EFFE_DetachWeather(WeatherFixc *weather) {
    void *node = DLST_FindValue(g_activeWeatherNodes, weather);
    if (node) {
        if (g_activeWeatherNodes == node)
            g_activeWeatherNodes = DLST_GetNext(node);
        DLST_Unlink(node);
        DLST_Destroy(node);
    }
    EFFE_DetachWeatherWind(weather, g_weatherWindData);
}

void EFFE_UpdateWeatherNodes() {
    ActiveWeatherNode *node;
    Weather_AdvanceInterpolation(g_activeRainEntry);
    Weather_AdvanceInterpolation(g_activeSnowEntry);
    Weather_AdvanceInterpolation(g_activeWindEntry);
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_UpdateWeatherOwner(DLST_GetValue(node));
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
int32_t EFFE_GetActiveWeather(WeatherFixc **values) {
    ActiveWeatherNode *node;
    int32_t count = 0;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        values[count] = DLST_GetValue(node);
        ++count;
    }
    return count;
}

int32_t EFFE_CountActiveWeather() {
    ActiveWeatherNode *node;
    int32_t count = 0;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        ++count;
    return count;
}

int32_t EFFE_CountWeatherType(int32_t type) {
    ActiveWeatherNode *node;
    int32_t count = 0;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        if (GetWeatherType(DLST_GetValue(node)) == type)
            ++count;
    }
    return count;
}

static int32_t IsWeatherActive(WeatherFixc *weather) {
    if (DLST_FindValue(g_activeWeatherNodes, weather))
        return 1;
    return 0;
}
#endif

void EFFE_ProcessWeather(float intensity) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_InitializeRainSystems(DLST_GetValue(node), intensity);
}

void EFFE_FreeRainRenderData() {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_FreeRainSystems(DLST_GetValue(node));
}

void Weather_SetForcedRainValue(float intensity) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
#if SHENMUE_DC_MODS
    intensity = GetModWeather(intensity, MOD_VALUE(RainLevel));
#endif
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherRainCount(weather, intensity);
    }
    Weather_ResetInterpolation(g_activeRainEntry, intensity);
}

void WEXE_ApplyRainGameData(float intensity, int32_t steps) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
#if SHENMUE_DC_MODS
    intensity = GetModWeather(intensity, MOD_VALUE(RainLevel));
#endif
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_ApplyWeatherRainIntensity(weather, intensity, steps);
    }
    Weather_ApplyWeatherEntry(g_activeRainEntry, intensity, steps);
}

float WEXE_GetRainIntensity() {
    return Weather_GetInterpolationValue(g_activeRainEntry);
}

void SetRainEffectOffset(uint32_t colour) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherRainSeed(weather, colour);
    }
    g_rainEffectOffset = colour;
}

void EFFE_SetRainParticleSize(float width, float height) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_SetWeatherRainDimensions(DLST_GetValue(node), width, height);
    g_rainParticleWidth = width;
    g_rainParticleHeight = height;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void EFFE_GetRainParticleSize(float *width, float *height) {
    *width = g_rainParticleWidth;
    *height = g_rainParticleHeight;
}
#endif

void EFFE_SetRainEffectVectors(const Vector3 *velocity, const Vector3 *range) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherRainVectors(weather, velocity, range);
    }
    g_rainEffectVector0.x = velocity->x;
    g_rainEffectVector0.y = velocity->y;
    g_rainEffectVector0.z = velocity->z;
    g_rainEffectVector1.x = range->x;
    g_rainEffectVector1.y = range->y;
    g_rainEffectVector1.z = range->z;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void EFFE_GetRainEffectVectors(Vector3 *velocity, Vector3 *range) {
    velocity->x = g_rainEffectVector0.x;
    velocity->y = g_rainEffectVector0.y;
    velocity->z = g_rainEffectVector0.z;
    range->x = g_rainEffectVector1.x;
    range->y = g_rainEffectVector1.y;
    range->z = g_rainEffectVector1.z;
}
#endif

void EFFE_InitializeSnowWeatherSystems(float intensity) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_InitializeSnowSystems(DLST_GetValue(node), intensity);
}

void EFFE_FreeSnowRenderData() {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_FreeSnowSystems(DLST_GetValue(node));
}

void Weather_SetForcedSnowValue(float intensity) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
#if SHENMUE_DC_MODS
    intensity = GetModWeather(intensity, MOD_VALUE(SnowLevel));
#endif
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherSnowCount(weather, intensity);
    }
    Weather_ResetInterpolation(g_activeSnowEntry, intensity);
}

void WEXE_ApplySnowGameData(float intensity, int32_t steps) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
#if SHENMUE_DC_MODS
    intensity = GetModWeather(intensity, MOD_VALUE(SnowLevel));
#endif
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_ApplyWeatherSnowIntensity(weather, intensity, steps);
    }
    Weather_ApplyWeatherEntry(g_activeSnowEntry, intensity, steps);
}

float WEXE_GetSnowIntensity() {
    return Weather_GetInterpolationValue(g_activeSnowEntry);
}

void Weather_UpdateRainOffset(uint32_t colour) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherSnowSeed(weather, colour);
    }
    g_rainUpdateOffset = colour;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
uint32_t Weather_GetRainUpdateOffset() {
    return g_rainUpdateOffset;
}
#endif

void EFFE_SetSnowSize(float size) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherSnowSize(weather, size);
    }
    g_snowParticleSize = size;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
float EFFE_GetSnowSize() {
    return g_snowParticleSize;
}
#endif

void EFFE_SetSnowVectors(const Vector3 *velocity, const Vector3 *range) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherSnowVectors(weather, velocity, range);
    }
    g_snowEffectVector0.x = velocity->x;
    g_snowEffectVector0.y = velocity->y;
    g_snowEffectVector0.z = velocity->z;
    g_snowEffectVector1.x = range->x;
    g_snowEffectVector1.y = range->y;
    g_snowEffectVector1.z = range->z;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void EFFE_GetSnowVectors(Vector3 *velocity, Vector3 *range) {
    velocity->x = g_snowEffectVector0.x;
    velocity->y = g_snowEffectVector0.y;
    velocity->z = g_snowEffectVector0.z;
    range->x = g_snowEffectVector1.x;
    range->y = g_snowEffectVector1.y;
    range->z = g_snowEffectVector1.z;
}
#endif

void Weather_TickPerSystemValues(float intensity) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_InitializeRippleSystems(DLST_GetValue(node), intensity);
}

void EFFE_FreeRippleRenderData() {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_FreeRippleSystems(DLST_GetValue(node));
}

#if SHENMUE_IS_DEMO || (SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC))
void Weather_SetForcedWindValue(float intensity) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_SetWeatherRippleCount(DLST_GetValue(node), intensity);
    Weather_ResetInterpolation(g_activeWindEntry, intensity);
}
#endif

void WEXE_ApplyWindGameData(float intensity, int32_t steps) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_ApplyWeatherRippleIntensity(weather, intensity, steps);
    }
    Weather_ApplyWeatherEntry(g_activeWindEntry, intensity, steps);
}

float WEXE_GetWindIntensity() {
    return Weather_GetInterpolationValue(g_activeWindEntry);
}

void Weather_UpdateColourRamp(uint32_t colour) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherRippleColour(weather, colour);
    }
    g_weatherColourRampValue = colour;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
uint32_t Weather_GetColourRamp() {
    return g_weatherColourRampValue;
}
#endif

void EFFE_SetRippleParticleSize(float size) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherRippleSize(weather, size);
    }
    g_rippleParticleSize = size;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
float EFFE_GetRippleParticleSize() {
    return g_rippleParticleSize;
}
#endif

#if SHENMUE_IS_DEMO || (SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC))
void EFFE_AttachWeatherWindData() {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        AttachWind(DLST_GetValue(node), g_weatherWindData);
}
#endif

void EFFE_DetachWeatherWindData() {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_DetachWeatherWind(DLST_GetValue(node), g_weatherWindData);
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
WeatherFixc *EFFE_FindWeatherType(int32_t type) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        if (GetWeatherType(DLST_GetValue(node)) == type)
            return DLST_GetValue(node);
    }
    return nullptr;
}
#endif

#endif
#endif
