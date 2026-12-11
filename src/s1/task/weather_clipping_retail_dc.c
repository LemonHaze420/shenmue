#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/dlst_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/task/effe_weather_dc.h"
#include "s1/task/weather_utils_dc.h"
#include <string.h>

void EFFE_SetRainClipQuad(const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    ActiveWeatherNode *node;
    minimumY -= 0.1f;
    maximumY += 0.1f;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_SetWeatherRainClip(DLST_GetValue(node), c0, c1, c2, c3, minimumY, maximumY);
}

void EFFE_SetSnowClipQuad(const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    ActiveWeatherNode *node;
    minimumY -= 0.1f;
    maximumY += 0.1f;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_SetWeatherSnowClip(DLST_GetValue(node), c0, c1, c2, c3, minimumY, maximumY);
}

void EFFE_SetWindClipQuad(const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    ActiveWeatherNode *node;
    minimumY -= 0.1f;
    maximumY += 0.1f;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_SetWeatherWindClip(DLST_GetValue(node), c0, c1, c2, c3, minimumY, maximumY);
}

void Weather_ResetWCCPClipSet0() {
    Vector2 zero;
    zero.x = zero.y = 0.0f;
    EFFE_SetRainClipQuad(&zero, &zero, &zero, &zero, 0.0f, -100000.0f);
    EFFE_SetSnowClipQuad(&zero, &zero, &zero, &zero, 0.0f, -100000.0f);
    EFFE_SetWindClipQuad(&zero, &zero, &zero, &zero, 0.0f, -100000.0f);
}

void Weather_ResetWCCPClipSet1() {
    Vector2 zero;
    zero.x = zero.y = 0.0f;
    EFFE_SetSecondaryClipQuad(&zero, &zero, &zero, &zero, 0.0f, -100000.0f);
}

void Weather_UpdateWCCPClipSet0() {
    float nearest;
    WeatherClipSource *selected;
    WeatherClipRecord *record;
    int32_t remaining;
    WeatherClipSet *const set = &g_weatherClipSets[0];
    if (!set->records || !set->enabled)
        return;
    record = set->records;
    selected = nullptr;
    remaining = set->count;
    nearest = 1.0e10f;
    while (remaining--) {
        WeatherClipSource *const source = &record->source;
        if (record->active && MT5_IsSphereWithinDistance(&source->center, source->radius, 32.0f)) {
            const float x = source->center.x - g_weatherEffectScratch.x;
            const float z = source->center.z - g_weatherEffectScratch.z;
            const float distance = SHEN_FMA(x, x, z * z);
            if (distance < nearest) {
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
    } else
        Weather_ResetWCCPClipSet0();
}

void Weather_UpdateWCCPClipSet1() {
    float nearest;
    WeatherClipSource *selected;
    WeatherClipRecord *record;
    int32_t remaining;
    WeatherClipSet *const set = &g_weatherClipSets[1];
    if (!set->records || !set->enabled)
        return;
    record = set->records;
    selected = nullptr;
    remaining = set->count;
    nearest = 1.0e10f;
    while (remaining--) {
        WeatherClipSource *const source = &record->source;
        if (record->active && MT5_IsSphereWithinDistance(&source->center, source->radius, 32.0f)) {
            const float x = source->center.x - g_weatherEffectScratch.x;
            const float z = source->center.z - g_weatherEffectScratch.z;
            const float distance = SHEN_FMA(x, x, z * z);
            if (distance < nearest) {
                selected = source;
                nearest = distance;
            }
        }
        ++record;
    }
    if (selected)
        EFFE_SetSecondaryClipQuad(&selected->corners[0], &selected->corners[1], &selected->corners[2], &selected->corners[3], selected->minimumY, selected->maximumY);
    else
        Weather_ResetWCCPClipSet1();
}

#pragma inline(GetWccpClipSet)
static WeatherClipSet *GetWccpClipSet(uint32_t setIndex) {
    return ((WeatherClipSet *)(((SHEN_BYTE *)(g_weatherClipSets)) + ((int8_t)(setIndex * sizeof(WeatherClipSet)))));
}

void WEXE_LoadWccpClipSet(const void *sourceRecords, int32_t count, uint32_t setIndex) {
    const WeatherClipSource *source = sourceRecords;
    int32_t index;
    WeatherClipRecord *record;
    ((WeatherClipSet *)(((SHEN_BYTE *)(g_weatherClipSets)) + ((int8_t)(setIndex * sizeof(WeatherClipSet)))))->enabled = 1;
    ((WeatherClipSet *)(((SHEN_BYTE *)(g_weatherClipSets)) + ((int8_t)(setIndex * sizeof(WeatherClipSet)))))->count = count;
    if (((WeatherClipSet *)(((SHEN_BYTE *)(g_weatherClipSets)) + ((int8_t)(setIndex * sizeof(WeatherClipSet)))))->records)
        HLib_FreeTaskDataDefault(((TaskData *)(((WeatherClipSet *)(((SHEN_BYTE *)(g_weatherClipSets)) + ((int8_t)(setIndex * sizeof(WeatherClipSet)))))->records)));
    record = ((WeatherClipRecord *)(HLib_AllocHeapMemBlock(count * sizeof(WeatherClipRecord), SHEN_NAME_VALUE(WEATHER_CLIP_ALLOCATION))));
    ((WeatherClipSet *)(((SHEN_BYTE *)(g_weatherClipSets)) + ((int8_t)(setIndex * sizeof(WeatherClipSet)))))->records = record;
    for (index = 0; index < count; ++index) {
        record->active = 1;
        memcpy(&record->source, source, sizeof(WeatherClipSource));
        ++record;
        ++source;
    }
}

void WEXE_SetWccpClipRecordActive(int32_t index, int32_t active, uint32_t setIndex) {
    WeatherClipSet *const set = GetWccpClipSet(setIndex);
    if (set->records && set->count > index) {
        WeatherClipRecord *record = set->records;
        int32_t i;
        for (i = 0; i < index; ++i)
            ++record;
        record->active = active;
    }
}

void WEXE_ReleaseWccpClipSet(uint32_t setIndex) {
    WeatherClipSet *const set = ((WeatherClipSet *)(((SHEN_BYTE *)(g_weatherClipSets)) + ((int8_t)(setIndex * sizeof(WeatherClipSet)))));
    if (set->records) {
        HLib_FreeTaskDataDefault(((TaskData *)(set->records)));
        set->enabled = 0;
        set->count = 0;
        set->records = nullptr;
    }
}

void WEXE_SetWccpClipSetEnabled(int32_t value, uint32_t setIndex) {
    WeatherClipSet *const set = GetWccpClipSet(setIndex);
    if (set->records)
        set->enabled = value;
}

WeatherClipRecord *WEXE_GetWccpClipRecords(uint32_t setIndex) {
    return ((WeatherClipSet *)(((SHEN_BYTE *)(g_weatherClipSets)) + ((int8_t)(setIndex * sizeof(WeatherClipSet)))))->records;
}

int32_t WEXE_GetWccpClipSetEnabled(uint32_t setIndex) {
    return ((WeatherClipSet *)(((SHEN_BYTE *)(g_weatherClipSets)) + ((int8_t)(setIndex * sizeof(WeatherClipSet)))))->enabled;
}

void EFFE_SetSecondaryClipQuad(const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    ActiveWeatherNode *node;
    minimumY -= 0.1f;
    maximumY += 0.1f;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        EFFE_SetWeatherRainSecondaryClip(DLST_GetValue(node), c0, c1, c2, c3, minimumY, maximumY);
        EFFE_SetWeatherSnowSecondaryClip(DLST_GetValue(node), c0, c1, c2, c3, minimumY, maximumY);
        EFFE_SetWeatherWindSecondaryClip(DLST_GetValue(node), c0, c1, c2, c3, minimumY, maximumY);
    }
}

#endif
