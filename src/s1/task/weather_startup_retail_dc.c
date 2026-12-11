#include "shenmue_dc.h"

#define ENUM_VALUE(type, name) name

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/wexe_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/cold_storage_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/task/time_dc.h"

int32_t g_weatherMode = 0;
int32_t g_wdatFileSize = 0;
void *g_wdatRoot = nullptr;
void *g_cloudNode = nullptr;
void *g_rainNode = nullptr;
void *g_snowNode = nullptr;
int32_t g_cloudCount = 0;
int32_t g_rainCount = 0;
int32_t g_snowCount = 0;
void *g_forecastNode = nullptr;
int32_t g_forecastCount = 0;

void Weather_ReadChunks(void *fileData) {
    WeatherChunkHeader *chunk;
    g_wdatRoot = fileData;
    MAPINFO_FindNativeChunk(&WEATHER_DATABASE, fileData);
    chunk = ((WeatherChunkHeader *)(MAPINFO_FindNativeChunk(&WEATHER_CLOUD, fileData)));
    g_cloudNode = chunk + 1;
    g_cloudCount = chunk->size / 4 - 2;
    chunk = ((WeatherChunkHeader *)(MAPINFO_FindNativeChunk(&WEATHER_RAIN, fileData)));
    g_rainNode = chunk + 1;
    g_rainCount = chunk->size / 4 - 2;
    chunk = ((WeatherChunkHeader *)(MAPINFO_FindNativeChunk(&WEATHER_SNOW, fileData)));
    g_snowNode = chunk + 1;
    g_snowCount = chunk->size / 4 - 2;
    chunk = ((WeatherChunkHeader *)(MAPINFO_FindNativeChunk(&WEATHER_FORECAST, fileData)));
    g_forecastCount = chunk->size / 4 - 2;
    g_forecastNode = chunk + 1;
}

void AllocateWEDT() {
    void *const data = AllocateColdStorageAsset(ENUM_VALUE(ColdStorageAsset, Weather), 1, TASK_WEDT);
    g_wdatFileSize = HLib_GetAllocationSize(data);
    Weather_ReadChunks(data);
}

void Weather_SetWeatherDataByMode(int32_t mode) {
    const char *filename;
    if (mode == g_weatherMode)
        return;
    filename = mode != 0 ? "WEAT_ORG.BIN" : "WEATHER.BIN";
    if (mode != 0)
        ((void)(shenOpenFile("sprite", filename)));
    ((void)(shenLoadFile("sprite", filename, g_wdatRoot, g_wdatFileSize)));
    Weather_ReadChunks(g_wdatRoot);
    g_weatherMode = mode;
}

void InitializeWeatherStartup() {
    g_weatherMode = 0;
    g_wdatRoot = nullptr;
    g_cloudNode = nullptr;
    g_rainNode = nullptr;
    g_snowNode = nullptr;
    g_cloudCount = 0;
    g_rainCount = 0;
    g_snowCount = 0;
    g_forecastNode = nullptr;
    g_forecastCount = 0;
    AllocateWEDT();
}

uint8_t GetFCAS() {
    GameDateTime time;
    int8_t year;
    const int32_t count = g_forecastCount;

    shenGetCurrentDateTime(&time);
    year = ((int8_t)(((uint8_t)(time.year - 86U))));
    if (year >= 0) {
        int32_t index;
        const uint32_t date = (((uint32_t)(year)) << 26U) | (((uint32_t)(((int8_t)(time.month)))) << 21U) | (((uint32_t)(((int8_t)(time.day)))) << 16U);
        for (index = 0; index < count; ++index) {
            if ((((const uint32_t *)(g_forecastNode))[index] & 0xbfff0000U) == date)
                return ((uint8_t)((((const uint32_t *)(g_forecastNode))[index] & 0xff00U) >> 8U));
        }
    }
    return 0;
}

#endif
