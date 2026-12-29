#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "s1/task/weather_utils_dc.h"
#include "s1/dlst_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include <string.h>
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include <mathf.h>
#endif

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
WeatherWindData *g_weatherWindData = nullptr;
#endif
#if SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)
WeatherWindLink *g_weatherWindLinks = nullptr;
ActiveWeatherNode *g_activeWeatherNodes = nullptr;
#endif

#if !SHENMUE_IS_S1
WeatherWindData *EFFE_AllocateWind() {
    WeatherWindData *const wind = ((WeatherWindData *)(HLib_AllocHeapMemBlock(0x3c, SHEN_NAME_VALUE(WEATHER_WIND))));
    if (!wind)
        return nullptr;
    EFFE_ClearWords(((int32_t *)(wind)), &wind->gustFramesRemaining);
    WIND_SetStrengthDivisor(wind, 55.651398f);
    return wind;
}
#endif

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

int32_t WIND_IsAttached(WeatherFixc *weather, WeatherWindData *wind) {
    if (DLST_FindValue(weather->windLinks, wind))
        return 1;
    return 0;
}

int32_t WIND_IsRegistered(WeatherWindData *wind) {
    if (DLST_FindValue(g_weatherWindLinks, wind))
        return 1;
    return 0;
}

WeatherWindData *WIND_GetWeatherData() {
    return g_weatherWindData;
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

void EFFE_DetachWindData(void *wind) {
    ActiveWeatherNode *node;
    if (!wind)
        return;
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

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
static float WIND_WeibullDensity(float shape, float scale, float value);

void WIND_BuildSakuraKernel(float *kernel, uint32_t count, float shape, float range) {
    float index;
    float length = (float)count;
    for (index = 0.0f; index < length; index += 1.0f) {
        float t;
        if (SHEN_FABS(range) < 1.1920929e-07f)
            t = 0.0f;
        else {
            t = index / length;
            if (SHEN_FABS(t) < 1.1920929e-07f)
                t = 0.0f;
            else {
                t *= range;
                if (SHEN_FABS(t) < 1.1920929e-07f)
                    t = 0.0f;
            }
        }
        *kernel = WIND_WeibullDensity(shape, 1.0f, t);
        ++kernel;
    }
}

static float WIND_WeibullDensity(float shape, float scale, float value) {
    float ratio;
    float exponent;
    float power;
    float factor;
    float falloff;
    if (SHEN_FABS(shape) < 1.1920929e-07f || SHEN_FABS(scale) < 1.1920929e-07f || SHEN_FABS(value) < 1.1920929e-07f)
        return 0.0f;
    ratio = value / scale;
    if (SHEN_FABS(ratio) < 1.1920929e-07f)
        return 0.0f;
    exponent = shape - 1.0f;
    if (SHEN_FABS(exponent) < 1.1920929e-07f)
        return 0.0f;
    power = fast_powf_approx(ratio, exponent);
    if (SHEN_FABS(power) < 1.1920929e-07f)
        return 0.0f;
    factor = shape / scale;
    if (SHEN_FABS(factor) < 1.1920929e-07f)
        return 0.0f;
    factor *= power;
    if (SHEN_FABS(factor) < 1.1920929e-07f)
        return 0.0f;
    power = -power;
    ratio *= power;
    if (SHEN_FABS(ratio) < 1.1920929e-07f)
        return 0.0f;
    falloff = fast_expf_approx(ratio);
    if (SHEN_FABS(falloff) < 1.1920929e-07f)
        return 0.0f;
    return falloff * factor;
}
#endif

#endif
