#include "shenmue_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/task/effe_weather_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
WeatherClipSet g_weatherClipSets[2] = SHEN_ZERO;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

#include <string.h>

bool WEXE_LoadWccpClipSet(uint32_t setIndex, const void *source, uint32_t sourceCount) {
    int32_t *enabled;
    int32_t *count;
    WeatherClipRecord **records;
    const WeatherClipSource *input;
    int32_t index;
    (void)setIndex;
    enabled = &(g_weatherClipSetEnabled);
    count = &(g_weatherClipRecordCount);
    records = &(g_weatherClipRecords);

    (*enabled) = 1;
    (*count) = ((int32_t)(sourceCount));
    (*records) = ((WeatherClipRecord *)(HLib_AllocHeapMemBlock(sourceCount * sizeof(WeatherClipRecord), SHEN_NAME_VALUE(WEATHER_CLIP_ALLOCATION))));
    input = ((const WeatherClipSource *)(source));
    for (index = 0; index < (*count); ++index) {
        (*records)[index].active = 1;
        memcpy(&(*records)[index].source, input + index, sizeof(WeatherClipSource));
    }
    return true;
}

void WEXE_ReleaseWccpClipSet(uint32_t setIndex) {
    int32_t *enabled;
    int32_t *count;
    WeatherClipRecord **records;
    (void)setIndex;
    enabled = &(g_weatherClipSetEnabled);
    count = &(g_weatherClipRecordCount);
    records = &(g_weatherClipRecords);

    if ((*records)) {
        HLib_FreeTaskDataDefault(((TaskData *)((*records))));
        (*enabled) = 0;
        (*count) = 0;
        (*records) = nullptr;
    }
}

void WEXE_SetWccpClipSetEnabled(uint32_t setIndex, uint32_t value) {
    int32_t *enabled;
    WeatherClipRecord **records;
    (void)setIndex;
    enabled = &(g_weatherClipSetEnabled);
    records = &(g_weatherClipRecords);

    if ((*records))
        (*enabled) = ((int32_t)(value));
}

void WEXE_SetWccpClipRecordActive(uint32_t setIndex, int32_t index, uint32_t active) {
    int32_t *count;
    WeatherClipRecord **records;
    (void)setIndex;
    count = &(g_weatherClipRecordCount);
    records = &(g_weatherClipRecords);

    if ((*records) && index < (*count))
        (*records)[index > 0 ? index : 0].active = ((int32_t)(active));
}

#endif
