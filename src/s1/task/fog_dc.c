#include "s1/task/wexe_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/ninja_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/scrl_dc.h"

float g_fogR = 0.0f;
float g_fogG = 0.0f;
float g_fogB = 0.0f;
uint32_t g_fogColour = 0;
int32_t g_bFogEnabled = 0;
float g_fogIntensityTable[128] = SHEN_ZERO;

void TaskUtil_InitStaticSize(intptr_t unused) {
    {
        float *value;
        for (value = &g_fogIntensityTable[0]; value != &g_fogIntensityTable[0] + sizeof(g_fogIntensityTable) / sizeof(g_fogIntensityTable[0]); ++value)
            (*value) = 0.0f;
    }
    njSetFogTable(g_fogIntensityTable);
}

void Fog_DoFogEffectsTask(intptr_t unused) {
    if (g_bFogEnabled == 1) {
        njSetFogColor(g_fogColour);
        ComputeFogAttenuation(g_fogIntensityTable, -g_fogR, -g_fogG);
        ScaleFogIntensity(g_fogIntensityTable, g_fogB);
    }
    njSetFogTable(g_fogIntensityTable);
}

void SetFogNearDistance(float distance) {
    g_fogR = distance;
}

void SetFogFarDistance(float distance) {
    g_fogG = distance;
}

void SetFogIntensity(float intensity) {
    g_fogB = intensity;
}

void SetFogColour(uint32_t colour) {
    g_fogColour = colour;
}

#if SHENMUE_IS_S1

void ResetFogState() {
    int32_t index;
    g_fogColour = 0xffffffffU;
    g_bFogEnabled = 1;
    g_fogB = 1.0f;
    g_fogG = 800.0f;
    g_fogR = 20.0f;
    for (index = 0; index < 4; index += 2) {
        SCRL_SetCloudCornerColour(0x00ffffffU, index);
        SCRL_SetCloudCornerColour(0x00ffffffU, index + 1);
    }
}
#endif

void FOG_InitFog() {
#if SHENMUE_IS_S1
    ResetFogState();
#else
    g_fogColour = 0xffffffff;
    g_bFogEnabled = 1;
    g_fogB = 1.0f;
    g_fogG = 800.0f;
    g_fogR = 20.0f;
    g_skyScroll.cloudColours[0] = 0x00ffffffU;
    g_skyScroll.cloudColours[1] = 0x00ffffffU;
    g_skyScroll.cloudColours[2] = 0x00ffffffU;
    g_skyScroll.cloudColours[3] = 0x00ffffffU;
#endif
    HLib_QueueWeatherCallback(TaskUtil_InitStaticSize, nullptr);
    HLib_QueueWeatherCallback(Fog_DoFogEffectsTask, nullptr);
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
extern float g_configuredMapBlockScale;
void FOG_SetConfiguredMapBlockScale(float value) {
    g_configuredMapBlockScale = value;
}
#endif

#endif
