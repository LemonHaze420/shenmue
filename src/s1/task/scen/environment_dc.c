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

void Script_SetFogFlags(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    switch (words[0]) {
    case 0:
        memcpy(g_cloudXY, ((const void *)(words[1])), sizeof(g_cloudXY));
        break;
    case 1:
        memcpy(((void *)(words[1])), g_cloudXY, sizeof(g_cloudXY));
        break;
    case 2:
        g_shouldOverrideClearColour = 1;
        g_overrideClearColour = words[1];
        break;
    case 3:
        context->stack->accumulator = g_overrideClearColour;
        break;
    case 4:
        g_shouldOverrideClearColour = words[1];
        break;
    case 5:
        context->stack->accumulator = g_shouldOverrideClearColour;
        break;
    }
}

#endif
