#include "shenmue_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/task/effe_weather_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
WeatherClipSet g_weatherClipSets[2] = SHEN_ZERO;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

#include <string.h>

WeatherClipSet g_weatherClipSet = SHEN_ZERO;

void WEXE_LoadWccpClipSet(const void *sourceRecords, int32_t count) {
    const WeatherClipSource *source = sourceRecords;
    WeatherClipRecord *record;
    int32_t index;
    g_weatherClipSet.enabled = 1;
    g_weatherClipSet.count = count;
    record = ((WeatherClipRecord *)(HLib_AllocHeapMemBlock(count * sizeof(WeatherClipRecord), SHEN_NAME_VALUE(WEATHER_CLIP_ALLOCATION))));
    g_weatherClipSet.records = record;
    for (index = 0; index < count; ++index) {
        record->active = 1;
        memcpy(&record->source, source, sizeof(WeatherClipSource));
        ++record;
        ++source;
    }
}

void WEXE_ReleaseWccpClipSet(void) {
    if (g_weatherClipSet.records) {
        HLib_FreeTaskDataDefault(((TaskData *)(g_weatherClipSet.records)));
        g_weatherClipSet.enabled = 0;
        g_weatherClipSet.count = 0;
        g_weatherClipSet.records = nullptr;
    }
}

void WEXE_SetWccpClipSetEnabled(int32_t value) {
    if (g_weatherClipSet.records)
        g_weatherClipSet.enabled = value;
}

void WEXE_SetWccpClipRecordActive(int32_t index, int32_t active) {
    if (g_weatherClipSet.records && index < g_weatherClipSet.count) {
        WeatherClipRecord *record = g_weatherClipSet.records;
        int32_t i;
        for (i = 0; i < index; ++i)
            ++record;
        record->active = active;
    }
}

#endif
