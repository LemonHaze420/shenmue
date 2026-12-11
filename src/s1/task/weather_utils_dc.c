#include "shenmue_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/task/weather_utils_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#define WEATHER_AS_FLOAT(value) (*((const float *)(&(value))))
#include "s1/task/effe_air_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "s1/task/effe_weather_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/time_dc.h"
#include <mathf.h>
#include <string.h>

#if SHENMUE_IS_DEMO
int32_t g_shouldReadWeatherForDateTime = 0;
#endif

#if SHENMUE_IS_S1
typedef struct WeatherInstructionState {
    uint32_t flags;
} WeatherInstructionState;

void Weather_SetInstructionFlags(uint32_t flags) {
    ((WeatherInstructionState *)(&g_weatherInstructionFlags))->flags |= flags;
}

void Weather_ClearInstructionFlags(uint32_t flags) {
    ((WeatherInstructionState *)(&g_weatherInstructionFlags))->flags &= ~flags;
}

uint32_t Weather_GetInstructionFlags() {
    return (&g_weatherInstructionFlags)[0];
}
#else
void WEXE_WeatherTaskUtil(uint32_t mode, uint32_t operand, uint32_t value) {
    switch (mode) {
    case 1:
        EFFE_InitializeAir();
        break;
    case 2:
        if (g_weatherAir) {
            Weather_FreeAir(g_weatherAir);
            g_weatherAir = nullptr;
            g_weatherLightingEnabled = 0;
        }
        break;
    case 3:
        Weather_ApplyWeatherEntry(g_cloudGameData, WEATHER_AS_FLOAT(operand), -1);
        break;
    case 4:
        WEXE_ApplyCloudGameData(WEATHER_AS_FLOAT(operand), ((int32_t)(value)));
        break;
    case 5:
        *((float *)(operand)) = g_cloudGameData->intensity;
        break;
    case 6:
        Weather_ApplyWeatherEntry(g_fcasGameData, WEATHER_AS_FLOAT(operand), -1);
        break;
    case 7:
        WEXE_ApplyFcasGameData(WEATHER_AS_FLOAT(operand), ((int32_t)(value)));
        break;
    case 8:
        *((float *)(operand)) = g_fcasGameData->intensity;
        break;
    case 10:
    case 11:
    case 12:
    case 13:
        if (g_weatherAir) {
            WeatherTableDescriptor *table = &(((WeatherTableDescriptor *)(g_weatherAir->tables))[mode - 10]);
            table->samples = ((const WeatherSample *)(operand));
            table->count = ((int32_t)(value));
        }
        break;
    case 14:
        *((WeatherAirData **)(operand)) = g_weatherAir;
        break;
    case 15:
        g_weatherLightingEnabled = ((int32_t)(operand));
        break;
    case 17:
        *((int32_t *)(operand)) = g_weatherLightingEnabled;
        break;
    case 20:
        if (g_weatherAir)
            g_weatherAir->instructionFlags |= operand;
        break;
    case 21:
        if (g_weatherAir)
            g_weatherAir->instructionFlags &= ~operand;
        break;
    case 22:
        *((uint32_t *)(operand)) = g_weatherAir ? g_weatherAir->instructionFlags : 0;
        break;
    case 23:
    case 24:
    case 25:
    case 26:
        if (g_weatherAir) {
            const uint32_t mask = mode == 23 ? 0x780U : mode == 24 ? 0x1800U : mode == 25 ? 0x7fU : 0x70U;
            if (operand)
                g_weatherAir->instructionFlags |= mask;
            else
                g_weatherAir->instructionFlags &= ~mask;
        }
        break;
    }
}
#endif

#if SHENMUE_IS_DEMO
void EFFE_ApplyWccpClipQuad(uint32_t unused, uint32_t mask, const Vector2 *corners, float minimumY, float maximumY) {
    if (mask & 1U) {
        ActiveWeatherNode *link;
        for (link = g_activeWeatherNodes; link; link = link->next) {
            if (link->weather->type != 1)
                continue;
            {
            WeatherCaraData *const camera = ((WeatherCaraData *)(link->weather->data));
            WeatherNodeData *layers[2];
            int32_t layer;
            layers[0] = camera->rainPrimary;
            layers[1] = camera->rainSecondary;
            for (layer = 0; layer < 2; ++layer) {
                WeatherNodeData *node = layers[layer];
                WeatherClippedVolume *clip;
                int32_t index;
                if (!node)
                    continue;
                clip = ((WeatherClippedVolume *)(node));
                node->u.bounds.dimensionZ = maximumY;
                clip->clipMinimumY = minimumY;
                for (index = 0; index < 4; ++index) {
                    clip->clipCornerX[index] = corners[index].x;
                    clip->clipCornerZ[index] = corners[index].y;
                }
            }
            }
        }
    }
    if (mask & 2U) {
        ActiveWeatherNode *link;
        for (link = g_activeWeatherNodes; link; link = link->next) {
            if (link->weather->type != 1)
                continue;
            {
            WeatherCaraData *const camera = ((WeatherCaraData *)(link->weather->data));
            WeatherNodeData *layers[2];
            int32_t layer;
            layers[0] = camera->snowPrimary;
            layers[1] = camera->snowSecondary;
            for (layer = 0; layer < 2; ++layer) {
                WeatherNodeData *node = layers[layer];
                WeatherClipBounds *clip;
                int32_t index;
                if (!node)
                    continue;
                clip = &(((WeatherClippedSnowSphere *)(node))->clip);
                clip->maximumY = maximumY;
                clip->minimumY = minimumY;
                for (index = 0; index < 4; ++index) {
                    clip->cornerX[index] = corners[index].x;
                    clip->cornerZ[index] = corners[index].y;
                }
            }
            }
        }
    }
    if (mask & 4U) {
        ActiveWeatherNode *link;
        for (link = g_activeWeatherNodes; link; link = link->next) {
            if (link->weather->type != 1)
                continue;
            {
            WeatherCaraData *const camera = ((WeatherCaraData *)(link->weather->data));
            WeatherNodeData *layers[2];
            int32_t layer;
            layers[0] = camera->windSystem;
            layers[1] = camera->windSecondary;
            for (layer = 0; layer < 2; ++layer) {
                WeatherNodeData *node = layers[layer];
                WeatherClippedVolume *clip;
                int32_t index;
                if (!node)
                    continue;
                clip = ((WeatherClippedVolume *)(node));
                node->u.bounds.dimensionZ = maximumY;
                clip->clipMinimumY = minimumY;
                for (index = 0; index < 4; ++index) {
                    clip->clipCornerX[index] = corners[index].x;
                    clip->clipCornerZ[index] = corners[index].y;
                }
            }
            }
        }
    }
}
#endif

#endif
