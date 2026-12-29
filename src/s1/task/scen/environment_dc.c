#include "shenmue_dc.h"
#include "s1/task/scen/scen_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/lighting_dc.h"
#include "s1/task/scrl_dc.h"
#include "s1/task/wexe_dc.h"

#include <string.h>

void Script_GetLightPosition(ScenarioContext *context, void *params) {
    GetLightPosition(*((const uint32_t *)(params)), *((Vector3 *const *)((const uint32_t *)(params) + 1)));
}

void Script_SetFogColour(ScenarioContext *context, void *params) {
    const SHEN_BYTE *const colour = ((const SHEN_BYTE *)(*((const uint32_t *)(params))));
    memcpy(&g_fogR, colour, 4);
    memcpy(&g_fogG, colour + 4, 4);
    memcpy(&g_fogB, colour + 8, 4);
    memcpy(&g_fogColour, colour + 12, 4);
    SetFogMode(1);
}

void Script_GetFogColour(ScenarioContext *context, void *params) {
    SHEN_BYTE *const colour = ((SHEN_BYTE *)(*((const uint32_t *)(params))));
    memcpy(colour, &g_fogR, 4);
    memcpy(colour + 4, &g_fogG, 4);
    memcpy(colour + 8, &g_fogB, 4);
    memcpy(colour + 12, &g_fogColour, 4);
}

void Script_SetFogEnabled(ScenarioContext *context, void *params) {
    int32_t enabled;
    if (*((const uint32_t *)(params)))
        enabled = 1;
    else
        enabled = 0;
    SetFogMode(enabled);
}

#if SHENMUE_IS_S1
void Script_SetFogFlags(ScenarioContext *context, void *params) {
    const uint32_t *words = (const uint32_t *)params + 1;
    switch (*(const uint32_t *)params) {
    case 0:
        SCRL_SetCloudCornerColour(((const uint32_t *)(*words))[0], 0);
        SCRL_SetCloudCornerColour(((const uint32_t *)(*words))[1], 1);
        SCRL_SetCloudCornerColour(((const uint32_t *)(*words))[2], 2);
        SCRL_SetCloudCornerColour(((const uint32_t *)(*words))[3], 3);
        break;
    case 1:
        ((uint32_t *)(*words))[0] = SCRL_GetCloudCornerColour(0);
        ((uint32_t *)(*words))[1] = SCRL_GetCloudCornerColour(1);
        ((uint32_t *)(*words))[2] = SCRL_GetCloudCornerColour(2);
        ((uint32_t *)(*words))[3] = SCRL_GetCloudCornerColour(3);
        break;
    case 2:
        SCRL_SetOverrideClearColour(*words);
        break;
    case 3:
        SCEN_WriteAccumulatorWord(context, SCRL_GetOverrideClearColour());
        break;
    case 4:
        SCRL_SetShouldOverrideClearColour(*words);
        break;
    case 5:
        SCEN_WriteAccumulatorWord(context, SCRL_GetShouldOverrideClearColour());
        break;
    }
}
#else
void Script_SetFogFlags(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    switch (words[0]) {
    case 0:
        memcpy(g_skyScroll.cloudColours, ((const void *)(words[1])), sizeof(g_skyScroll.cloudColours));
        break;
    case 1:
        memcpy(((void *)(words[1])), g_skyScroll.cloudColours, sizeof(g_skyScroll.cloudColours));
        break;
    case 2:
        g_skyScroll.shouldOverrideClearColour = 1;
        g_skyScroll.overrideClearColour = words[1];
        break;
    case 3:
        context->stack->accumulator = g_skyScroll.overrideClearColour;
        break;
    case 4:
        g_skyScroll.shouldOverrideClearColour = words[1];
        break;
    case 5:
        context->stack->accumulator = g_skyScroll.shouldOverrideClearColour;
        break;
    }
}
#endif

#endif
