#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "s1/task/weather_utils_dc.h"
#include "s1/dlst_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include <string.h>

WeatherWindData *g_weatherWindData = nullptr;
#if SHENMUE_IS_S1
WeatherWindLink *g_weatherWindLinks = nullptr;
ActiveWeatherNode *g_activeWeatherNodes = nullptr;
#endif

WeatherWindData *EFFE_AllocateWind() {
    WeatherWindData *const wind = ((WeatherWindData *)(HLib_AllocHeapMemBlock(0x3c, SHEN_NAME_VALUE(WEATHER_WIND))));
    if (!wind)
        return nullptr;
    EFFE_ClearWords(((int32_t *)(wind)), &wind->gustFramesRemaining);
    WIND_SetStrengthDivisor(wind, 55.651398f);
    return wind;
}

void EFFE_FreeWind(WeatherWindData *wind) {
    if (wind)
        HLib_FreeTaskDataDefault(((TaskData *)(wind)));
}

void WIND_Reset(WeatherWindData *wind) {
    if (wind) {
        wind->targetAngle = 0;
        wind->currentAngle = 0;
        wind->gustAngle = 0;
        wind->angleFramesRemaining = 0;
        wind->targetStrength = 0.0f;
        wind->currentStrength = 0.0f;
        wind->gustStrength = 0.0f;
        wind->gustFramesRemaining = 0;
        wind->gustVector.x = 0.0f;
        wind->gustVector.y = 0.0f;
        wind->gustVector.z = 0.0f;
    }
}

void WIND_GetGustVector(WeatherWindData *wind, Vector3 *vector) {
    *vector = wind->gustVector;
}

int32_t WIND_GetCurrentAngle(WeatherWindData *wind) {
    if (!wind)
        return 0;
    return wind->currentAngle;
}

float WIND_GetCurrentStrength(WeatherWindData *wind) {
    if (!wind)
        return 0.0f;
    return wind->currentStrength;
}

int32_t WIND_GetGustAngle(WeatherWindData *wind) {
    if (!wind)
        return 0;
    return wind->gustAngle;
}

float WIND_GetGustStrength(WeatherWindData *wind) {
    if (!wind)
        return 0.0f;
    return wind->gustStrength;
}

void WIND_SetStrengthDivisor(WeatherWindData *wind, float divisor) {
    if (wind)
        wind->strengthDivisor = divisor;
}

void WIND_SetAngle(WeatherWindData *wind, int32_t angle) {
    WIND_SetAngleOverFrames(wind, angle, 10);
    wind->gustFramesRemaining = 0;
}

void WIND_SetStrength(WeatherWindData *wind, float strength) {
    WIND_SetStrengthOverFrames(wind, strength, 1);
    wind->gustFramesRemaining = 0;
}

void WIND_SetAngleOverFrames(WeatherWindData *wind, int32_t angle, int32_t frames) {
    if (wind) {
        wind->targetAngle = angle;
        wind->angleFramesRemaining = frames;
#if SHENMUE_IS_S1
        wind->angleStep = ((int32_t)(((uint32_t)(angle)) - ((uint32_t)(wind->currentAngle)))) / frames;
#else
        wind->angleStep = (angle - wind->currentAngle) / frames;
#endif
    }
}

void WIND_SetStrengthOverFrames(WeatherWindData *wind, float strength, int32_t frames) {
    if (wind) {
        wind->targetStrength = strength;
        wind->strengthFramesRemaining = frames;
        wind->strengthDelta = (strength - wind->currentStrength) / ((float)(frames));
    }
}

#if SHENMUE_IS_S1
int32_t WIND_IsAttached(WeatherFixc *weather, WeatherWindData *wind);

void AttachWind(WeatherFixc *weather, WeatherWindData *wind) {
    void *node;
    if (!wind)
        return;
    if (WIND_IsAttached(weather, wind))
        return;
    node = DLST_Create(0, wind);
    if (!weather->windLinks)
        weather->windLinks = node;
    else
        DLST_Link(DLST_GetTail(weather->windLinks), node);
}

void EFFE_DetachWeatherWind(WeatherFixc *weather, WeatherWindData *wind) {
    void *node = DLST_FindValue(weather->windLinks, wind);
    if (node) {
        if (weather->windLinks == node)
            weather->windLinks = DLST_GetNext(node);
        DLST_Unlink(node);
        DLST_Destroy(node);
    }
}

int32_t WIND_IsAttached(WeatherFixc *weather, WeatherWindData *wind) {
    if (DLST_FindValue(weather->windLinks, wind))
        return 1;
    return 0;
}
#else
void AttachWind(WeatherFixc *weather, WeatherWindData *wind) {
    WeatherWindLink *tail;
    WeatherWindLink *link;
    if (!wind)
        return;
    tail = ((WeatherWindLink *)(weather->windLinks));
    for (link = tail; link; link = link->next) {
        if (link->wind == wind)
            return;
        tail = link;
    }
    {
    WeatherWindLink *const added = ((WeatherWindLink *)(HLib_AllocHeapMemBlock(sizeof(WeatherWindLink), SHEN_NAME_VALUE(WEATHER_WIND_LINK))));
    added->previous = tail;
    added->next = nullptr;
    added->type = 0;
    added->wind = wind;
    if (tail)
        tail->next = added;
    else
        weather->windLinks = added;
}
}

void EFFE_DetachWeatherWind(WeatherFixc *weather, WeatherWindData *wind) {
    WeatherWindLink *link = ((WeatherWindLink *)(weather->windLinks));
    while (link && link->wind != wind)
        link = link->next;
    if (!link)
        return;
    if (link->previous)
        link->previous->next = link->next;
    else
        weather->windLinks = link->next;
    if (link->next)
        link->next->previous = link->previous;
    HLib_FreeTaskDataDefault(((TaskData *)(link)));
}
#endif

int32_t WIND_IsRegistered(WeatherWindData *wind) {
    if (DLST_FindValue(g_weatherWindLinks, wind))
        return 1;
    return 0;
}

void RegisterWind(WeatherWindData *wind) {
    void *node;
    if (WIND_IsRegistered(wind))
        return;
    node = DLST_Create(0, wind);
    if (!g_weatherWindLinks)
        g_weatherWindLinks = node;
    else
        DLST_Link(DLST_GetTail(g_weatherWindLinks), node);
}

void UnregisterWind(WeatherWindData *wind) {
    uint8_t *node;
    EFFE_DetachWindData(wind);
    node = DLST_FindValue(g_weatherWindLinks,wind);
    if (node != (uint8_t *)0x0) {
        if (g_weatherWindLinks == node) {
            g_weatherWindLinks = (uint8_t *)DLST_GetNext(node);
        }
        DLST_Unlink(node);
        DLST_Destroy(node);
        return;
    }
}

void EFFE_AttachWindData(void *wind) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        AttachWind(DLST_GetValue(node), ((WeatherWindData *)(wind)));
}

void EFFE_DetachWindData(void *wind) {
    ActiveWeatherNode *node;
#if SHENMUE_IS_S1
    if (!wind)
        return;
#endif
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_DetachWeatherWind(DLST_GetValue(node), ((WeatherWindData *)(wind)));
}

#if SHENMUE_IS_S1
void WIND_EnsureWeatherData()
#else
WeatherWindData *WIND_EnsureWeatherData()
#endif
{
    if (!g_weatherWindData)
        g_weatherWindData = EFFE_AllocateWind();
#if !SHENMUE_IS_S1
    return g_weatherWindData;
#endif
}

void WIND_ReleaseWeatherData() {
    if (g_weatherWindData) {
        EFFE_DetachWeatherWindData();
        EFFE_FreeWind(g_weatherWindData);
        g_weatherWindData = nullptr;
    }
}

WeatherWindData *WIND_GetWeatherData() {
    return g_weatherWindData;
}

void Script_Weather_WindUtils(ScenarioContext *context, void *rawParams) {
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    switch (params[0]) {
    case 1:
        WIND_EnsureWeatherData();
        break;
    case 2:
        WIND_ReleaseWeatherData();
        break;
    case 3:
        WIND_SetAngle(WIND_GetWeatherData(), ((int32_t)(params[1])));
        break;
    case 4:
        WIND_SetStrength(WIND_GetWeatherData(), ((const float *)(params))[1]);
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
#if SHENMUE_IS_S1
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(wind)));
#else
        context->stack->accumulator = ((uint32_t)(wind));
#endif
        break;
    }
    case 10:
        UnregisterWind(((WeatherWindData *)(params[1])));
        EFFE_FreeWind(((WeatherWindData *)(params[1])));
        break;
    case 11:
        break;
    case 12:
        WIND_SetAngle(((WeatherWindData *)(params[1])), ((int32_t)(params[2])));
        break;
    case 13:
        WIND_SetStrength(((WeatherWindData *)(params[1])), ((const float *)(params))[2]);
        break;
    case 14:
    case 15:
    case 16:
    case 17:
        break;
    }
}

#endif
