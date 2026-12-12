#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_weather_dc.h"

int32_t GetWeatherType(WeatherFixc *weather) {
    return weather->type;
}

int32_t WeatherHasRain(WeatherFixc *weather) {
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
#if SHENMUE_IS_DEMO
    case 2:
        break;
    case 3:
#endif
    case 6:
        SetRainCount(weather->data, intensity);
        break;
#if SHENMUE_IS_S1
    case 2:
    case 3:
#endif
    case 4:
    case 5:
        break;
    }
}

void EFFE_ApplyWeatherRainIntensity(WeatherFixc *weather, float intensity, int32_t steps) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraApplyRainIntensity(weather->data, intensity, steps);
        break;
#if SHENMUE_IS_DEMO
    case 2:
        break;
    case 3:
#endif
    case 6:
        ApplyRainIntensity(weather->data, intensity, steps);
        break;
#if SHENMUE_IS_S1
    case 2:
    case 3:
#endif
    case 4:
    case 5:
        break;
    }
}

void EFFE_SetWeatherRainSeed(WeatherFixc *weather, uint32_t seed) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetRainSeed(weather->data, seed);
        break;
#if SHENMUE_IS_DEMO
    case 2:
        break;
    case 3:
#endif
    case 6:
        NodeSetRainSeed(weather->data, seed);
        break;
#if SHENMUE_IS_S1
    case 2:
    case 3:
#endif
    case 4:
    case 5:
        break;
    }
}

void EFFE_SetWeatherRainVectors(WeatherFixc *weather, const Vector3 *velocity, const Vector3 *range) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetRainVectors(weather->data, velocity, range);
        break;
#if SHENMUE_IS_DEMO
    case 2:
        break;
    case 3:
#endif
    case 6:
        NodeSetRainVectors(weather->data, velocity, range);
        break;
#if SHENMUE_IS_S1
    case 2:
    case 3:
#endif
    case 4:
    case 5:
        break;
    }
}

void EFFE_SetWeatherRainDimensions(WeatherFixc *weather, float width, float height) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetRainDimensions(weather->data, width, height);
        break;
#if SHENMUE_IS_DEMO
    case 2:
        break;
    case 3:
#endif
    case 6:
        NodeSetRainDimensions(weather->data, width, height);
        break;
#if SHENMUE_IS_S1
    case 2:
    case 3:
#endif
    case 4:
    case 5:
        break;
    }
}

int32_t WeatherHasSnow(WeatherFixc *weather) {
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
#if SHENMUE_IS_DEMO
    case 2:
        break;
    case 3:
#endif
    case 6:
        SetSnowCount(weather->data, intensity);
        break;
#if SHENMUE_IS_S1
    case 2:
    case 3:
#endif
    case 4:
    case 5:
        break;
    }
}

void EFFE_ApplyWeatherSnowIntensity(WeatherFixc *weather, float intensity, int32_t steps) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraApplySnowIntensity(weather->data, intensity, steps);
        break;
#if SHENMUE_IS_DEMO
    case 2:
        break;
    case 3:
#endif
    case 6:
        ApplySnowIntensity(weather->data, intensity, steps);
        break;
#if SHENMUE_IS_S1
    case 2:
    case 3:
#endif
    case 4:
    case 5:
        break;
    }
}

void EFFE_SetWeatherSnowSeed(WeatherFixc *weather, uint32_t seed) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetSnowSeed(weather->data, seed);
        break;
#if SHENMUE_IS_DEMO
    case 2:
        break;
    case 3:
#endif
    case 6:
        NodeSetSnowSeed(weather->data, seed);
        break;
#if SHENMUE_IS_S1
    case 2:
    case 3:
#endif
    case 4:
    case 5:
        break;
    }
}

void EFFE_SetWeatherSnowVectors(WeatherFixc *weather, const Vector3 *velocity, const Vector3 *range) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetSnowVectors(weather->data, velocity, range);
        break;
#if SHENMUE_IS_DEMO
    case 2:
        break;
    case 3:
#endif
    case 6:
        NodeSetSnowVectors(weather->data, velocity, range);
        break;
#if SHENMUE_IS_S1
    case 2:
    case 3:
#endif
    case 4:
    case 5:
        break;
    }
}

void EFFE_SetWeatherSnowSize(WeatherFixc *weather, float size) {
    switch (weather->type) {
    case 0:
    case 1:
        CaraSetSnowSize(weather->data, size);
        break;
#if SHENMUE_IS_DEMO
    case 2:
        break;
    case 3:
#endif
    case 6:
        NodeSetSnowSize(weather->data, size);
        break;
#if SHENMUE_IS_S1
    case 2:
    case 3:
#endif
    case 4:
    case 5:
        break;
    }
}

int32_t WeatherHasRipple(WeatherFixc *weather) {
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
#if SHENMUE_IS_DEMO
        break;
    case 3:
        NodeSetRippleCount(weather->data, intensity);
        break;
#else
    case 3:
#endif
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
#if SHENMUE_IS_DEMO
        break;
    case 3:
        NodeApplyRippleIntensity(weather->data, intensity, steps);
        break;
#else
    case 3:
#endif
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
#if SHENMUE_IS_DEMO
        break;
    case 3:
        EFFE_SetRippleColour(weather->data, colour);
        break;
#else
    case 3:
#endif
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
#if SHENMUE_IS_DEMO
        break;
    case 3:
        NodeSetRippleSize(weather->data, size);
        break;
#else
    case 3:
#endif
    case 4:
        break;
    case 6:
        NodeSetRippleSize(weather->data, size);
        break;
    }
}

#endif
