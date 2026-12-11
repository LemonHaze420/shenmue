#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/effe_weather_dc.h"
#include "s1/task/came_dc.h"
#include "s1/dynamic_map_dc.h"
#include <mathf.h>

int32_t g_weatherClipSetEnabled = 0;
int32_t g_weatherClipRecordCount = 0;
WeatherClipRecord *g_weatherClipRecords = nullptr;

static void ApplyVolumeClip(WeatherNodeData *node, const WeatherClipSource *clip) {
    int32_t index;
    if (!node)
        return;
    {
WeatherClippedVolume *const volume = ((WeatherClippedVolume *)(node));
    node->u.bounds.dimensionZ = clip->maximumY;
    volume->clipMinimumY = clip->minimumY;
    for (index = 0; index < 4; ++index) {
        volume->clipCornerX[index] = clip->corners[index].x;
        volume->clipCornerZ[index] = clip->corners[index].y;
    }

}
}

static void ApplySnowClip(WeatherNodeData *node, const WeatherClipSource *clip) {
    WeatherClipBounds *bounds;
    int32_t index;
    if (!node)
        return;
    bounds = &(((WeatherClippedSnowSphere *)(node))->clip);
    bounds->maximumY = clip->maximumY;
    bounds->minimumY = clip->minimumY;
    for (index = 0; index < 4; ++index) {
        bounds->cornerX[index] = clip->corners[index].x;
        bounds->cornerZ[index] = clip->corners[index].y;
    }
}

void EFFE_ApplyWeatherClip(const WeatherClipSource *clip) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = node->next) {
        if (node->weather->type != 1)
            continue;
        {
WeatherCaraData *const camera = ((WeatherCaraData *)(node->weather->data));
        ApplyVolumeClip(camera->rainPrimary, clip);
        ApplyVolumeClip(camera->rainSecondary, clip);
    
}
}
    { ActiveWeatherNode *node = g_activeWeatherNodes;
for (; node; node = node->next) {
        if (node->weather->type != 1)
            continue;
        {
WeatherCaraData *const camera = ((WeatherCaraData *)(node->weather->data));
        ApplySnowClip(camera->snowPrimary, clip);
        ApplySnowClip(camera->snowSecondary, clip);
    
}
}
}
    { ActiveWeatherNode *node = g_activeWeatherNodes;
for (; node; node = node->next) {
        if (node->weather->type == 1)
            ApplyVolumeClip(((WeatherCaraData *)(node->weather->data))->windSystem, clip);
    }
}
}

void EFFE_UpdateWeatherClipSelection() {
    Vector3 eye;
    WeatherClipSource *selected;
    float nearest;
    int32_t index;
    if (!g_weatherClipRecords || !g_weatherClipSetEnabled)
        return;

    CAME_GetEyePosition(&eye);
    selected = nullptr;
    nearest = 10000.0f;
    for (index = 0; index < g_weatherClipRecordCount; ++index) {
        float dx;
        float dz;
        float distance;
        const WeatherClipRecord *record = &(g_weatherClipRecords[index]);
        if (!record->active || !MT5_TestPrimaryClipSphere(&record->source.center, record->source.radius))
            continue;
        dx = record->source.center.x - eye.x;
        dz = record->source.center.z - eye.z;
        distance = SHEN_FMA(dx, dx, dz * dz);
        if (nearest > distance) {
            selected = &record->source;
            nearest = distance;
        }
    }
    if (selected) {
        EFFE_ApplyWeatherClip(selected);
    } else {
        const WeatherClipSource cleared = SHEN_ZERO;
        EFFE_ApplyWeatherClip(&cleared);
    }
}

#endif
