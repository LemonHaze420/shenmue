#include "shenmue_dc.h"
#include "s1/task/weather_utils_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#define WEATHER_AS_FLOAT(value) (*((const float *)(&(value))))
#include "s1/task/scrl_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "s1/task/scen/arguments_dc.h"

WeatherFixc *EFFE_AllocateWeatherCara(int32_t fieldOfView) {
    WeatherFixc *const weather = ((WeatherFixc *)(HLib_AllocHeapMemBlock(sizeof(WeatherFixc), SHEN_NAME_VALUE(WEATHER_FIXC))));
    weather->type = 1;
    weather->data = EFFE_AllocateCara(fieldOfView);
    weather->windLinks = nullptr;
    return weather;
}

#if SHENMUE_IS_S1
void EFFE_FreeCaraData(WeatherCaraData *camera);
void EFFE_FreeWeatherCara(WeatherCaraData *camera);
void EFFE_FreeWeatherVolume(WeatherNodeData *node);

WeatherFixc *EFFE_AllocateCaraFixc(int32_t fieldOfView) {
    WeatherFixc *const weather = ((WeatherFixc *)(HLib_AllocHeapMemBlock(sizeof(WeatherFixc), SHEN_NAME_VALUE(WEATHER_FIXC))));
    weather->type = 0;
    weather->data = EFFE_AllocateCara(fieldOfView);
    weather->windLinks = nullptr;
    return weather;
}

WeatherFixc *EFFE_AllocateVolumeFixc(const Vector3 *center, float x, float y, float z) {
    WeatherFixc *const weather = ((WeatherFixc *)(HLib_AllocHeapMemBlock(sizeof(WeatherFixc), SHEN_NAME4('F', 'I', 'X', 'G'))));
    weather->type = 6;
    weather->data = EFFE_AllocateWeatherVolume(center, x, y, z);
    weather->windLinks = nullptr;
    return weather;
}

void EFFE_FreeWeatherFixc(WeatherFixc *weather) {
    if (!weather)
        return;
    switch (weather->type) {
    case 0:
        EFFE_FreeCaraData(((WeatherCaraData *)(weather->data)));
        break;
    case 1:
        EFFE_FreeWeatherCara(((WeatherCaraData *)(weather->data)));
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        EFFE_FreeWeatherVolume(((WeatherNodeData *)(weather->data)));
        break;
    }
    HLib_FreeTaskDataDefault(((TaskData *)(weather)));
}
#else
void EFFE_FreeWeatherFixc(WeatherFixc *weather) {
    if (!weather)
        return;
    if (weather->type == 0 || weather->type == 1) {
        WeatherCaraData *const camera = ((WeatherCaraData *)(weather->data));
        EFFE_FreeWeatherNode(camera->rainPrimary);
        EFFE_FreeWeatherNode(camera->rainSecondary);
        EFFE_FreeWeatherNode(camera->snowPrimary);
        EFFE_FreeWeatherNode(camera->snowSecondary);
        EFFE_FreeWeatherNode(camera->windSystem);
        HLib_FreeTaskDataDefault(((TaskData *)(camera)));
    } else if ((SHENMUE_IS_DEMO && weather->type == 3) || weather->type == 6) {
        EFFE_FreeWeatherNode(((WeatherNodeData *)(weather->data)));
    }
    HLib_FreeTaskDataDefault(((TaskData *)(weather)));
}
#endif

#if SHENMUE_IS_DEMO

void AllocFIXC() {
    Vector3 velocity;
    Vector3 range;
    EFFE_RestoreWeather(g_tmpWeatherData);
    g_effeWeatherFlag = 1;
    EFFE_InitializeSnowWeatherSystems(1.5f);
    EFFE_SetSnowSize(0.065f);
    {
    struct Vector3 initialValue0 = {0};
    initialValue0.x = 0.0f;
    initialValue0.y = -0.077f;
    initialValue0.z = 0.0f;
    velocity = initialValue0;
}
    {
    struct Vector3 initialValue1 = {0};
    initialValue1.x = 0.02f;
    initialValue1.y = 0.02f;
    initialValue1.z = 0.02f;
    range = initialValue1;
}
    EFFE_SetSnowVectors(&velocity, &range);
}

#endif

#if SHENMUE_IS_DEMO
void EFFE_ScriptWeatherUtilsForFIXC(ScenarioContext *context, void *rawParams) {
    WeatherFixc *weather;
    const uint32_t *const params = ((const uint32_t *)(rawParams));

    switch (params[0]) {
    case 1:
        weather = ((WeatherFixc *)(HLib_AllocHeapMemBlock(sizeof(WeatherFixc), SHEN_NAME_VALUE(WEATHER_FIXC))));
        weather->type = 0;
        weather->data = EFFE_AllocateCara(((int32_t)(params[1])));
        weather->windLinks = nullptr;
        EFFE_RestoreWeather(weather);

        context->stack->accumulator = ((uint32_t)(weather));
        break;
    case 3: {
        Vector2 corners[4] = {0};
    corners[0].x = WEATHER_AS_FLOAT(params[1]);
    corners[0].y = WEATHER_AS_FLOAT(params[2]);
    corners[1].x = WEATHER_AS_FLOAT(params[3]);
    corners[1].y = WEATHER_AS_FLOAT(params[4]);
    corners[2].x = WEATHER_AS_FLOAT(params[5]);
    corners[2].y = WEATHER_AS_FLOAT(params[6]);
    corners[3].x = WEATHER_AS_FLOAT(params[7]);
    corners[3].y = WEATHER_AS_FLOAT(params[8]);
        weather = ((WeatherFixc *)(HLib_AllocHeapMemBlock(sizeof(WeatherFixc), WEATHER_FIX4)));
        weather->type = 3;
        weather->data = EFFE_AllocateWeatherPrism(corners, WEATHER_AS_FLOAT(params[9]), WEATHER_AS_FLOAT(params[10]));
        weather->windLinks = nullptr;
        EFFE_RestoreWeather(weather);

        context->stack->accumulator = ((uint32_t)(weather));
        break;
    }
    case 6: {
        Vector3 center;
        center.x = WEATHER_AS_FLOAT(params[1]);
        center.y = WEATHER_AS_FLOAT(params[2]);
        center.z = WEATHER_AS_FLOAT(params[3]);
        weather = ((WeatherFixc *)(HLib_AllocHeapMemBlock(sizeof(WeatherFixc), SHEN_NAME_VALUE(WEATHER_FIXG))));
        weather->type = 6;
        weather->data = EFFE_AllocateWeatherVolume(&center, WEATHER_AS_FLOAT(params[4]), WEATHER_AS_FLOAT(params[5]), WEATHER_AS_FLOAT(params[6]));

        weather->windLinks = nullptr;
        EFFE_RestoreWeather(weather);

        context->stack->accumulator = ((uint32_t)(weather));
        break;
    }
    case 7:
        weather = ((WeatherFixc *)(params[1]));
        EFFE_DetachWeather(weather);
        EFFE_FreeWeatherFixc(weather);
        break;
    case 8:
        weather = EFFE_AllocateWeatherCara(((int32_t)(params[1])));
        EFFE_RestoreWeather(weather);

        context->stack->accumulator = ((uint32_t)(weather));
        break;
    case 9:
        if (g_tmpWeatherData) {
            EFFE_DetachWeather(g_tmpWeatherData);
            EFFE_FreeWeatherFixc(g_tmpWeatherData);
            g_tmpWeatherData = nullptr;
        }
        break;
    case 10:
        if (g_tmpWeatherData && g_effeWeatherFlag) {
            EFFE_DetachWeather(g_tmpWeatherData);
            g_effeWeatherFlag = 0;
        }
        break;
    case 11:
        if (g_tmpWeatherData && !g_effeWeatherFlag)
            AllocFIXC();
        break;
    case 12:
        g_weatherBudgetEnabled = ((int32_t)(params[1]));
        break;
    case 13:
        g_weatherCloudEnabled = ((int32_t)(params[1]));
        break;
    case 14:
        SetShouldLoadWeatherSprites(((int32_t)(params[1])));
        break;
    }
}
#endif

#endif
