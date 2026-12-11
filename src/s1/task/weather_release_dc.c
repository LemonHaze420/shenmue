#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_weather_dc.h"
#include "s1/texture_loader_dc.h"

static void UnlinkWeatherNode(WeatherNodeData *node) {
    WeatherNodeData *const previous = node->previous;
    WeatherNodeData *const next = node->next;
    if (!previous)
        g_weatherNodeHead = next;
    if (previous)
        previous->next = nullptr;
    node->previous = nullptr;
    node->next = nullptr;
    if (next)
        next->previous = nullptr;
    if (previous)
        previous->next = next;
    if (next)
        next->previous = previous;
#if SHENMUE_IS_S1
    g_effectsTaskState = ((int32_t)(((uint32_t)(g_effectsTaskState)) - 1U));
#else
    --g_effectsTaskState;
#endif
}

void EFFE_FreeRainPool(WeatherNodeData *node) {
    if (!node || !node->rain.pool.records)
        return;
    HLib_FreeTaskDataDefault(((TaskData *)(node->rain.pool.fade)));
    HLib_FreeTaskDataDefault(((TaskData *)(node->rain.pool.records)));
    node->rain.pool.records = nullptr;
    node->rain.flags = 0;
}

void EFFE_FreeSnowPool(WeatherNodeData *node) {
    if (!node || !node->snow.pool.records)
        return;
    HLib_FreeTaskDataDefault(((TaskData *)(node->snow.pool.fade)));
    HLib_FreeTaskDataDefault(((TaskData *)(node->snow.pool.records)));
    if (node->snow.textureReference) {
#if SHENMUE_IS_DEMO
        ReleaseCachedTextureSurface(((int32_t)(node->snow.textureReference)), 0);
#endif
        node->snow.textureReference = nullptr;
    }
    node->snow.pool.records = nullptr;
    node->snow.flags = 0;
}

void EFFE_FreeRipplePool(WeatherNodeData *node) {
    if (!node)
        return;
    if (node->ripple.colourRamp)
        HLib_FreeTaskDataDefault(((TaskData *)(node->ripple.colourRamp)));
    if (!node->ripple.pool.records)
        return;
    HLib_FreeTaskDataDefault(((TaskData *)(node->ripple.pool.fade)));
    HLib_FreeTaskDataDefault(((TaskData *)(node->ripple.pool.records)));
    if (node->ripple.textureReference) {
#if SHENMUE_IS_DEMO
        ReleaseCachedTextureSurface(((int32_t)(node->ripple.textureReference)), 1);
#endif
        node->ripple.textureReference = nullptr;
    }
    node->ripple.pool.records = nullptr;
    node->ripple.flags = 0;
}

#if SHENMUE_IS_S1

void EFFE_FreeSnowNode(WeatherNodeData *node) {
    if (!node)
        return;
    UnlinkWeatherNode(node);
    EFFE_FreeSnowPool(node);
    HLib_FreeTaskDataDefault(((TaskData *)(node)));
}

#endif

void EFFE_FreeWeatherNode(WeatherNodeData *node) {
    if (!node)
        return;
    UnlinkWeatherNode(node);
    EFFE_FreeSnowPool(node);
    HLib_FreeTaskDataDefault(((TaskData *)(node)));
}

#if SHENMUE_IS_DEMO
void EFFE_FreeRainSystems(WeatherFixc *weather) {
    if (weather->type == 0 || weather->type == 1) {
        WeatherCaraData *const camera = ((WeatherCaraData *)(weather->data));
        EFFE_FreeRainPool(camera->rainPrimary);
        EFFE_FreeRainPool(camera->rainSecondary);
    } else if ((SHENMUE_IS_DEMO && weather->type == 3) || weather->type == 6) {
        EFFE_FreeRainPool(((WeatherNodeData *)(weather->data)));
    }
}
#endif

void EFFE_FreeSnowSystems(WeatherFixc *weather) {
    if (weather->type == 0 || weather->type == 1) {
        WeatherCaraData *const camera = ((WeatherCaraData *)(weather->data));
        EFFE_FreeSnowPool(camera->snowPrimary);
#if SHENMUE_IS_S1
        camera->snowPrimary = nullptr;
#endif
        EFFE_FreeSnowPool(camera->snowSecondary);
#if SHENMUE_IS_S1
        camera->snowSecondary = nullptr;
#endif
    } else if ((SHENMUE_IS_DEMO && weather->type == 3) || weather->type == 6) {
        EFFE_FreeSnowPool(((WeatherNodeData *)(weather->data)));
    }
}

#if SHENMUE_IS_DEMO
void EFFE_FreeRippleSystems(WeatherFixc *weather) {
    if (weather->type == 0 || weather->type == 1) {
        WeatherCaraData *const camera = ((WeatherCaraData *)(weather->data));
        EFFE_FreeRipplePool(camera->windSystem);
        camera->windSystem = nullptr;
    } else if ((SHENMUE_IS_DEMO && weather->type == 3) || weather->type == 6) {
        EFFE_FreeRipplePool(((WeatherNodeData *)(weather->data)));
    }
}
#endif

#endif
