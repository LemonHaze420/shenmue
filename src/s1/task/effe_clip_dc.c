#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/effe_weather_dc.h"
#include "s1/task/weather_utils_dc.h"
#include "s1/dlst_dc.h"
#include "s1/task/came_dc.h"
#include "s1/dynamic_map_dc.h"
#include <mathf.h>

void EFFE_SetRainClipQuad(const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_SetWeatherRainClip(DLST_GetValue(node), c0, c1, c2, c3, minimumY, maximumY);
}

void EFFE_SetSnowClipQuad(const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_SetWeatherSnowClip(DLST_GetValue(node), c0, c1, c2, c3, minimumY, maximumY);
}

void EFFE_SetWindClipQuad(const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_SetWeatherWindClip(DLST_GetValue(node), c0, c1, c2, c3, minimumY, maximumY);
}

void Weather_ResetWCCPClipSet0() {
    Vector2 zero;
    zero.x = zero.y = 0.0f;
    EFFE_SetRainClipQuad(&zero, &zero, &zero, &zero, 0.0f, 0.0f);
    EFFE_SetSnowClipQuad(&zero, &zero, &zero, &zero, 0.0f, 0.0f);
    EFFE_SetWindClipQuad(&zero, &zero, &zero, &zero, 0.0f, 0.0f);
}

void EFFE_UpdateWeatherClipSelection() {
    Vector3 eye;
    WeatherClipRecord *record;
    WeatherClipSource *selected;
    int32_t remaining;
    float nearest;
    if (!g_weatherClipSet.records || !g_weatherClipSet.enabled)
        return;
    CAME_GetEyePosition(&eye);
    record = g_weatherClipSet.records;
    remaining = g_weatherClipSet.count;
    selected = nullptr;
    nearest = 10000.0f;
    while (remaining--) {
        WeatherClipSource *const source = &record->source;
        if (record->active && MT5_TestPrimaryClipSphere(&source->center, source->radius)) {
            const float dx = source->center.x - eye.x;
            const float dz = source->center.z - eye.z;
            const float distance = SHEN_FMA(dx, dx, dz * dz);
            if (nearest > distance) {
                selected = source;
                nearest = distance;
            }
        }
        ++record;
    }
    if (selected) {
        EFFE_SetRainClipQuad(&selected->corners[0], &selected->corners[1], &selected->corners[2], &selected->corners[3], selected->minimumY, selected->maximumY);
        EFFE_SetSnowClipQuad(&selected->corners[0], &selected->corners[1], &selected->corners[2], &selected->corners[3], selected->minimumY, selected->maximumY);
        EFFE_SetWindClipQuad(&selected->corners[0], &selected->corners[1], &selected->corners[2], &selected->corners[3], selected->minimumY, selected->maximumY);
    } else {
        Weather_ResetWCCPClipSet0();
    }
}

#endif
