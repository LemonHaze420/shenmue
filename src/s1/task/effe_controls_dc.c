#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_weather_dc.h"
#include "s1/dlst_dc.h"
#include <string.h>

void EFFE_SetRippleColour(WeatherNodeData *node, uint32_t colour);

static void SetRainCount(WeatherNodeData *node, float intensity) {
    float count;
    if (!node || !node->rain.pool.records)
        return;
    count = ((float)(((int32_t)(((float)(node->rain.pool.capacity)) * intensity))));
    node->rain.fallHeight = node->u.bounds.maximumY - node->u.bounds.minimumY;
    Weather_ApplyWeatherEntry(node->rain.pool.fade, count, -1);
    node->rain.flags |= 1U;
}

static void ApplyRainIntensity(WeatherNodeData *node, float intensity, int32_t steps) {
    float count;
    int32_t target;
    if (!node || !node->rain.pool.records)
        return;
    count = ((float)(node->rain.pool.capacity)) * intensity;
    count /= node->u.bounds.maximumY - node->u.bounds.minimumY;
    count *= node->rain.velocity.y;
    target = ((int32_t)(-count));
    node->rain.fallHeight = -node->rain.velocity.y;
    Weather_ApplyWeatherEntry(node->rain.pool.fade, ((float)(target)), steps);
    node->rain.flags &= ~1U;
}

static void SetSnowCount(WeatherNodeData *node, float intensity, bool sphere) {
    if (!node)
        return;
    if (sphere) {
        Weather_ApplyWeatherEntry(node->snow.pool.fade, ((WeatherSnowSphere *)(node))->density * intensity, -1);
    } else if (node->snow.pool.records) {
        const float count = ((float)(((int32_t)(((float)(node->snow.pool.capacity)) * intensity))));
        node->snow.fallHeight = node->u.bounds.maximumY - node->u.bounds.minimumY;
        Weather_ApplyWeatherEntry(node->snow.pool.fade, count, -1);
        node->snow.flags |= 1U;
    }
}

static void ApplySnowIntensity(WeatherNodeData *node, float intensity, int32_t steps, bool sphere) {
    if (!node)
        return;
    if (sphere) {
        Weather_ApplyWeatherEntry(node->snow.pool.fade, ((WeatherSnowSphere *)(node))->density * intensity, steps);
    } else if (node->snow.pool.records) {
        int32_t target;
        float count = ((float)(node->snow.pool.capacity)) * intensity;
        count /= node->u.bounds.maximumY - node->u.bounds.minimumY;
        count *= node->snow.velocity.y;
        target = ((int32_t)(-count));
        node->snow.fallHeight = -node->snow.velocity.y;
        Weather_ApplyWeatherEntry(node->snow.pool.fade, ((float)(target)), steps);
        node->snow.flags &= ~1U;
    }
}

#if SHENMUE_IS_S1
static int32_t NodeHasRain(WeatherNodeData *node) {
    if (!node)
        return 0;
    return node->rain.flags;
}

static void NodeSetRainSeed(WeatherNodeData *node, uint32_t seed) {
    if (node)
        node->rain.colour = seed;
}

static void NodeSetRainVectors(WeatherNodeData *node, const Vector3 *velocity, const Vector3 *range) {
    if (node) {
        node->rain.velocity = *velocity;
        node->rain.velocityRange = *range;
    }
}

static void NodeSetRainDimensions(WeatherNodeData *node, float width, float height) {
    if (node) {
        node->rain.width = width;
        node->rain.height = height;
    }
}

static int32_t NodeHasSnow(WeatherNodeData *node) {
    if (!node)
        return 0;
    return node->snow.flags;
}

static void NodeSetSnowSeed(WeatherNodeData *node, uint32_t seed) {
    if (node)
        node->snow.colour = seed;
}

static void NodeSetSnowVectors(WeatherNodeData *node, const Vector3 *velocity, const Vector3 *range) {
    if (node) {
        node->snow.velocity = *velocity;
        node->snow.velocityRange = *range;
    }
}

static void NodeSetSnowSize(WeatherNodeData *node, float size) {
    if (node)
        node->snow.size = size;
}

static int32_t NodeHasRipple(WeatherNodeData *node) {
    if (!node)
        return 0;
    return node->ripple.flags;
}

static void NodeSetRippleCount(WeatherNodeData *node, float intensity) {
    if (node && node->ripple.pool.records) {
        const int32_t count = ((int32_t)(((float)(node->ripple.pool.capacity)) * intensity));
        Weather_ApplyWeatherEntry(node->ripple.pool.fade, ((float)(count)), -1);
    }
}

static void NodeApplyRippleIntensity(WeatherNodeData *node, float intensity, int32_t steps) {
    if (node && node->ripple.pool.records) {
        const int32_t count = ((int32_t)(((float)(node->ripple.pool.capacity)) * intensity));
        Weather_ApplyWeatherEntry(node->ripple.pool.fade, ((float)(count)), steps);
    }
}

static void NodeSetRippleSize(WeatherNodeData *node, float size) {
    if (node)
        node->ripple.size = size;
}

static int32_t CaraHasRain(WeatherCaraData *cara) {
    return NodeHasRain(cara->rainPrimary);
}

static void CaraSetRainCount(WeatherCaraData *cara, float intensity) {
    SetRainCount(cara->rainPrimary, intensity);
    SetRainCount(cara->rainSecondary, intensity);
}

static void CaraApplyRainIntensity(WeatherCaraData *cara, float intensity, int32_t steps) {
    ApplyRainIntensity(cara->rainPrimary, intensity, steps);
    ApplyRainIntensity(cara->rainSecondary, intensity, steps);
}

static void CaraSetRainSeed(WeatherCaraData *cara, uint32_t seed) {
    NodeSetRainSeed(cara->rainPrimary, seed);
    NodeSetRainSeed(cara->rainSecondary, seed);
}

static void CaraSetRainVectors(WeatherCaraData *cara, const Vector3 *velocity, const Vector3 *range) {
    NodeSetRainVectors(cara->rainPrimary, velocity, range);
    NodeSetRainVectors(cara->rainSecondary, velocity, range);
}

static void CaraSetRainDimensions(WeatherCaraData *cara, float width, float height) {
    NodeSetRainDimensions(cara->rainPrimary, width, height);
    NodeSetRainDimensions(cara->rainSecondary, width, (height * 0.16999999f) / 0.152f);
}

static int32_t CaraHasSnow(WeatherCaraData *cara) {
    return NodeHasSnow(cara->snowPrimary);
}

static void CaraSetSnowCount(WeatherCaraData *cara, float intensity) {
    SetSnowCount(cara->snowPrimary, intensity, true);
    SetSnowCount(cara->snowSecondary, intensity, true);
}

static void CaraApplySnowIntensity(WeatherCaraData *cara, float intensity, int32_t steps) {
    ApplySnowIntensity(cara->snowPrimary, intensity, steps, true);
    ApplySnowIntensity(cara->snowSecondary, intensity, steps, true);
}

static void CaraSetSnowSeed(WeatherCaraData *cara, uint32_t seed) {
    NodeSetSnowSeed(cara->snowPrimary, seed);
    NodeSetSnowSeed(cara->snowSecondary, seed);
}

static void CaraSetSnowVectors(WeatherCaraData *cara, const Vector3 *velocity, const Vector3 *range) {
    NodeSetSnowVectors(cara->snowPrimary, velocity, range);
    NodeSetSnowVectors(cara->snowSecondary, velocity, range);
}

static void CaraSetSnowSize(WeatherCaraData *cara, float size) {
    NodeSetSnowSize(cara->snowPrimary, size);
    NodeSetSnowSize(cara->snowSecondary, size);
}

static int32_t CaraHasRipple(WeatherCaraData *cara) {
    return NodeHasRipple(cara->windSystem);
}

static void CaraSetRippleCount(WeatherCaraData *cara, float intensity) {
    NodeSetRippleCount(cara->windSystem, intensity);
}

static void CaraApplyRippleIntensity(WeatherCaraData *cara, float intensity, int32_t steps) {
    NodeApplyRippleIntensity(cara->windSystem, intensity, steps);
}

static void CaraSetRippleColour(WeatherCaraData *cara, uint32_t colour) {
    EFFE_SetRippleColour(cara->windSystem, colour);
}

static void CaraSetRippleSize(WeatherCaraData *cara, float size) {
    NodeSetRippleSize(cara->windSystem, size);
}

static int32_t GetWeatherType(WeatherFixc *weather) {
    return weather->type;
}

static int32_t IsWeatherActive(WeatherFixc *weather) {
    if (DLST_FindValue(g_activeWeatherNodes, weather))
        return 1;
    return 0;
}

static int32_t IsWeatherEntryInterpolating(const WeatherDataEntry *entry) {
    return entry->maxStepCount != entry->currentStep;
}

static int32_t WeatherHasRain(WeatherFixc *weather) {
    switch (weather->type) {
    case 0:
        return CaraHasRain(weather->data);
    case 1:
        return CaraHasRain(weather->data);
    default:
        return NodeHasRain(weather->data);
    }
}

void EFFE_SetWeatherRainCount(WeatherFixc *weather, float intensity) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetRainCount(weather->data, intensity);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        SetRainCount(weather->data, intensity);
        break;
    }
}

void EFFE_ApplyWeatherRainIntensity(WeatherFixc *weather, float intensity, int32_t steps) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraApplyRainIntensity(weather->data, intensity, steps);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        ApplyRainIntensity(weather->data, intensity, steps);
        break;
    }
}

void EFFE_SetWeatherRainSeed(WeatherFixc *weather, uint32_t seed) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetRainSeed(weather->data, seed);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        NodeSetRainSeed(weather->data, seed);
        break;
    }
}

void EFFE_SetWeatherRainVectors(WeatherFixc *weather, const Vector3 *velocity, const Vector3 *range) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetRainVectors(weather->data, velocity, range);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        NodeSetRainVectors(weather->data, velocity, range);
        break;
    }
}

void EFFE_SetWeatherRainDimensions(WeatherFixc *weather, float width, float height) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetRainDimensions(weather->data, width, height);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        NodeSetRainDimensions(weather->data, width, height);
        break;
    }
}

static int32_t WeatherHasSnow(WeatherFixc *weather) {
    switch (weather->type) {
    case 0:
        return CaraHasSnow(weather->data);
    case 1:
        return CaraHasSnow(weather->data);
    default:
        return NodeHasSnow(weather->data);
    }
}

void EFFE_SetWeatherSnowCount(WeatherFixc *weather, float intensity) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetSnowCount(weather->data, intensity);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        SetSnowCount(weather->data, intensity, false);
        break;
    }
}

void EFFE_ApplyWeatherSnowIntensity(WeatherFixc *weather, float intensity, int32_t steps) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraApplySnowIntensity(weather->data, intensity, steps);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        ApplySnowIntensity(weather->data, intensity, steps, false);
        break;
    }
}

void EFFE_SetWeatherSnowSeed(WeatherFixc *weather, uint32_t seed) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetSnowSeed(weather->data, seed);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        NodeSetSnowSeed(weather->data, seed);
        break;
    }
}

void EFFE_SetWeatherSnowVectors(WeatherFixc *weather, const Vector3 *velocity, const Vector3 *range) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetSnowVectors(weather->data, velocity, range);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        NodeSetSnowVectors(weather->data, velocity, range);
        break;
    }
}

void EFFE_SetWeatherSnowSize(WeatherFixc *weather, float size) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetSnowSize(weather->data, size);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        NodeSetSnowSize(weather->data, size);
        break;
    }
}

static int32_t WeatherHasRipple(WeatherFixc *weather) {
    switch (weather->type) {
    case 0:
        return CaraHasRipple(weather->data);
    case 1:
        return CaraHasRipple(weather->data);
    default:
        return NodeHasRipple(weather->data);
    }
}

void EFFE_SetWeatherRippleCount(WeatherFixc *weather, float intensity) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetRippleCount(weather->data, intensity);
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 6:
        NodeSetRippleCount(weather->data, intensity);
        break;
    }
}

void EFFE_ApplyWeatherRippleIntensity(WeatherFixc *weather, float intensity, int32_t steps) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraApplyRippleIntensity(weather->data, intensity, steps);
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 6:
        NodeApplyRippleIntensity(weather->data, intensity, steps);
        break;
    }
}

void EFFE_SetWeatherRippleColour(WeatherFixc *weather, uint32_t colour) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetRippleColour(weather->data, colour);
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 6:
        EFFE_SetRippleColour(weather->data, colour);
        break;
    }
}

void EFFE_SetWeatherRippleSize(WeatherFixc *weather, float size) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetRippleSize(weather->data, size);
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 6:
        NodeSetRippleSize(weather->data, size);
        break;
    }
}

void EFFE_RestoreWeather(WeatherFixc *weather) {
    void *added;
    void *head;
    if (IsWeatherActive(weather))
        return;
    added = DLST_Create(GetWeatherType(weather), weather);
    head = g_activeWeatherNodes;
    if (head)
        DLST_Link(DLST_GetTail(head), added);
    else
        g_activeWeatherNodes = ((ActiveWeatherNode *)(added));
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

#else
void EFFE_SetWeatherRainCount(WeatherFixc *weather, float intensity) {
    if (weather->type == 0 || weather->type == 1) {
        WeatherCaraData *const cara = ((WeatherCaraData *)(weather->data));
        SetRainCount(cara->rainPrimary, intensity);
        SetRainCount(cara->rainSecondary, intensity);
    } else if ((SHENMUE_IS_DEMO && weather->type == 3) || weather->type == 6) {
        SetRainCount(((WeatherNodeData *)(weather->data)), intensity);
    }
}

void EFFE_ApplyWeatherSnowIntensity(WeatherFixc *weather, float intensity, int32_t steps) {
    if (weather->type == 0 || weather->type == 1) {
        WeatherCaraData *const cara = ((WeatherCaraData *)(weather->data));
        ApplySnowIntensity(cara->snowPrimary, intensity, steps, true);
        ApplySnowIntensity(cara->snowSecondary, intensity, steps, true);
    } else if ((SHENMUE_IS_DEMO && weather->type == 3) || weather->type == 6) {
        ApplySnowIntensity(((WeatherNodeData *)(weather->data)), intensity, steps, false);
    }
}

void EFFE_SetWeatherRainDimensions(WeatherFixc *weather, float width, float height) {
    if (weather->type == 0 || weather->type == 1) {
        float secondaryHeight;
        WeatherCaraData *const cara = ((WeatherCaraData *)(weather->data));
        if (cara->rainPrimary) {
            cara->rainPrimary->rain.width = width;
            cara->rainPrimary->rain.height = height;
        }
        secondaryHeight = (height * 0.16999999f) / 0.152f;
        if (cara->rainSecondary) {
            cara->rainSecondary->rain.width = width;
            cara->rainSecondary->rain.height = secondaryHeight;
        }
    } else if (((SHENMUE_IS_DEMO && weather->type == 3) || weather->type == 6) && weather->data) {
        WeatherNodeData *const node = ((WeatherNodeData *)(weather->data));
        node->rain.width = width;
        node->rain.height = height;
    }
}

void EFFE_SetWeatherRainSeed(WeatherFixc *weather, uint32_t seed) {
    if (weather->type == 0 || weather->type == 1) {
        WeatherCaraData *const cara = ((WeatherCaraData *)(weather->data));
        if (cara->rainPrimary)
            cara->rainPrimary->rain.colour = seed;
        if (cara->rainSecondary)
            cara->rainSecondary->rain.colour = seed;
    } else if (((SHENMUE_IS_DEMO && weather->type == 3) || weather->type == 6) && weather->data) {
        ((WeatherNodeData *)(weather->data))->rain.colour = seed;
    }
}

void EFFE_SetWeatherSnowSeed(WeatherFixc *weather, uint32_t seed) {
    if (weather->type == 0 || weather->type == 1) {
        WeatherCaraData *const cara = ((WeatherCaraData *)(weather->data));
        if (cara->snowPrimary)
            cara->snowPrimary->snow.colour = seed;
        if (cara->snowSecondary)
            cara->snowSecondary->snow.colour = seed;
    } else if (((SHENMUE_IS_DEMO && weather->type == 3) || weather->type == 6) && weather->data) {
        ((WeatherNodeData *)(weather->data))->snow.colour = seed;
    }
}

void EFFE_SetWeatherSnowSize(WeatherFixc *weather, float size) {
    if (weather->type == 0 || weather->type == 1) {
        WeatherCaraData *const cara = ((WeatherCaraData *)(weather->data));
        if (cara->snowPrimary)
            cara->snowPrimary->snow.size = size;
        if (cara->snowSecondary)
            cara->snowSecondary->snow.size = size;
    } else if (((SHENMUE_IS_DEMO && weather->type == 3) || weather->type == 6) && weather->data) {
        ((WeatherNodeData *)(weather->data))->snow.size = size;
    }
}

static WeatherNodeData *RippleNode(WeatherFixc *weather) {
    if (weather->type == 0 || weather->type == 1)
        return ((WeatherCaraData *)(weather->data))->windSystem;
    if ((SHENMUE_IS_DEMO && weather->type == 3) || weather->type == 6)
        return ((WeatherNodeData *)(weather->data));
    return nullptr;
}

void EFFE_SetWeatherRippleCount(WeatherFixc *weather, float intensity) {
    WeatherNodeData *const node = RippleNode(weather);
    if (node && node->ripple.pool.records) {
        const int32_t count = ((int32_t)(((float)(node->ripple.pool.capacity)) * intensity));
        Weather_ApplyWeatherEntry(node->ripple.pool.fade, ((float)(count)), -1);
    }
}

void EFFE_ApplyWeatherRippleIntensity(WeatherFixc *weather, float intensity, int32_t steps) {
    WeatherNodeData *const node = RippleNode(weather);
    if (node && node->ripple.pool.records) {
        const int32_t count = ((int32_t)(((float)(node->ripple.pool.capacity)) * intensity));
        Weather_ApplyWeatherEntry(node->ripple.pool.fade, ((float)(count)), steps);
    }
}

void EFFE_SetWeatherRippleSize(WeatherFixc *weather, float size) {
    WeatherNodeData *const node = RippleNode(weather);
    if (node)
        node->ripple.size = size;
}

void EFFE_SetWeatherRippleColour(WeatherFixc *weather, uint32_t colour) {
    switch (weather->type) {
    case 0:
    case 1:
        EFFE_SetRippleColour(((WeatherCaraData *)(weather->data))->windSystem, colour);
        break;
    case 2:
    case 4:
        break;
    case 3:
    case 6:
        EFFE_SetRippleColour(((WeatherNodeData *)(weather->data)), colour);
        break;
    }
}

void EFFE_ApplyWeatherRainIntensity(WeatherFixc *weather, float intensity, int32_t steps) {
    if (weather->type == 0 || weather->type == 1) {
        WeatherCaraData *const cara = ((WeatherCaraData *)(weather->data));
        ApplyRainIntensity(cara->rainPrimary, intensity, steps);
        ApplyRainIntensity(cara->rainSecondary, intensity, steps);
    } else if ((SHENMUE_IS_DEMO && weather->type == 3) || weather->type == 6) {
        ApplyRainIntensity(((WeatherNodeData *)(weather->data)), intensity, steps);
    }
}

void EFFE_RestoreWeather(WeatherFixc *weather) {
    ActiveWeatherNode *added;
    WeatherCaraData *data;
    WeatherNodeData *rain;
    WeatherNodeData *snow;
    WeatherNodeData *ripple;
    ActiveWeatherNode *node;
    bool cara;
    for (node = g_activeWeatherNodes; node; node = node->next) {
        if (node->weather == weather)
            return;
    }
    added = ((ActiveWeatherNode *)(HLib_AllocHeapMemBlock(sizeof(ActiveWeatherNode), SHEN_NAME4('D', 'L', 'S', 'T'))));
    added->previous = nullptr;
    added->next = nullptr;
    added->type = weather->type;
    added->weather = weather;
    if (g_activeWeatherNodes) {
        ActiveWeatherNode *tail = g_activeWeatherNodes;
        while (tail->next)
            tail = tail->next;
        tail->next = added;
        added->previous = tail;
    } else {
        g_activeWeatherNodes = ((ActiveWeatherNode *)(added));
    }
    cara = weather->type == 0 || weather->type == 1;
    data = cara ? ((WeatherCaraData *)(weather->data)) : nullptr;
    rain = cara ? data->rainPrimary : ((WeatherNodeData *)(weather->data));
    if (rain && rain->rain.flags) {
        EFFE_SetWeatherRainCount(weather, g_activeRainEntry->intensity);
        if (g_activeRainEntry->maxStepCount != g_activeRainEntry->currentStep) {
            EFFE_ApplyWeatherRainIntensity(weather, g_activeRainEntry->targetIntensity, g_activeRainEntry->maxStepCount - g_activeRainEntry->currentStep);
        }
        EFFE_SetWeatherRainSeed(weather, g_rainEffectOffset);
        EFFE_SetWeatherRainDimensions(weather, g_rainParticleWidth, g_rainParticleHeight);
        EFFE_SetWeatherRainVectors(weather, &g_rainEffectVector0, &g_rainEffectVector1);
    }
    snow = cara ? data->snowPrimary : ((WeatherNodeData *)(weather->data));
    if (snow && snow->snow.flags) {
        EFFE_SetWeatherSnowCount(weather, g_activeSnowEntry->intensity);
        if (g_activeSnowEntry->maxStepCount != g_activeSnowEntry->currentStep) {
            EFFE_ApplyWeatherSnowIntensity(weather, g_activeSnowEntry->targetIntensity, g_activeSnowEntry->maxStepCount - g_activeSnowEntry->currentStep);
        }
        EFFE_SetWeatherSnowSeed(weather, g_rainUpdateOffset);
        EFFE_SetWeatherSnowSize(weather, g_snowParticleSize);
        EFFE_SetWeatherSnowVectors(weather, &g_snowEffectVector0, &g_snowEffectVector1);
    }
    ripple = cara ? data->windSystem : ((WeatherNodeData *)(weather->data));
    if (ripple && ripple->ripple.flags) {
        EFFE_SetWeatherRippleCount(weather, g_activeWindEntry->intensity);
        if (g_activeWindEntry->maxStepCount != g_activeWindEntry->currentStep) {
            EFFE_ApplyWeatherRippleIntensity(weather, g_activeWindEntry->targetIntensity, g_activeWindEntry->maxStepCount - g_activeWindEntry->currentStep);
        }
        EFFE_SetWeatherRippleColour(weather, g_weatherColourRampValue);
        EFFE_SetWeatherRippleSize(weather, g_rippleParticleSize);
    }
    if (g_weatherWindData) {
        WeatherWindLink *head = ((WeatherWindLink *)(weather->windLinks));
    WeatherWindLink * link;

        { WeatherWindLink *node = head;
for (; node; node = node->next) {
            if (node->wind == g_weatherWindData)
                return;
        }
}
        link = ((WeatherWindLink *)(HLib_AllocHeapMemBlock(sizeof(WeatherWindLink), SHEN_NAME4('D', 'L', 'S', 'T'))));
        link->previous = nullptr;
        link->next = nullptr;
        link->type = 0;
        link->wind = g_weatherWindData;
        if (head) {
            while (head->next)
                head = head->next;
            head->next = link;
            link->previous = head;
        } else {
            weather->windLinks = link;
        }
    }
}

void EFFE_SetWeatherSnowCount(WeatherFixc *weather, float intensity) {
    if (weather->type == 0 || weather->type == 1) {
        WeatherCaraData *const cara = ((WeatherCaraData *)(weather->data));
        SetSnowCount(cara->snowPrimary, intensity, true);
        SetSnowCount(cara->snowSecondary, intensity, true);
    } else if ((SHENMUE_IS_DEMO && weather->type == 3) || weather->type == 6) {
        SetSnowCount(((WeatherNodeData *)(weather->data)), intensity, false);
    }
}

void EFFE_SetWeatherRainVectors(WeatherFixc *weather, const Vector3 *velocity, const Vector3 *range) {
    if (weather->type == 0 || weather->type == 1) {
        WeatherCaraData *const cara = ((WeatherCaraData *)(weather->data));
        if (cara->rainPrimary) {
            cara->rainPrimary->rain.velocity = *velocity;
            cara->rainPrimary->rain.velocityRange = *range;
        }
        if (cara->rainSecondary) {
            cara->rainSecondary->rain.velocity = *velocity;
            cara->rainSecondary->rain.velocityRange = *range;
        }
    } else if (((SHENMUE_IS_DEMO && weather->type == 3) || weather->type == 6) && weather->data) {
        WeatherNodeData *const node = ((WeatherNodeData *)(weather->data));
        node->rain.velocity = *velocity;
        node->rain.velocityRange = *range;
    }
}

void EFFE_SetWeatherSnowVectors(WeatherFixc *weather, const Vector3 *velocity, const Vector3 *range) {
    if (weather->type == 0 || weather->type == 1) {
        WeatherCaraData *const cara = ((WeatherCaraData *)(weather->data));
        if (cara->snowPrimary) {
            cara->snowPrimary->snow.velocity = *velocity;
            cara->snowPrimary->snow.velocityRange = *range;
        }
        if (cara->snowSecondary) {
            cara->snowSecondary->snow.velocity = *velocity;
            cara->snowSecondary->snow.velocityRange = *range;
        }
    } else if (((SHENMUE_IS_DEMO && weather->type == 3) || weather->type == 6) && weather->data) {
        WeatherNodeData *const node = ((WeatherNodeData *)(weather->data));
        node->snow.velocity = *velocity;
        node->snow.velocityRange = *range;
    }
}

#endif

#endif
