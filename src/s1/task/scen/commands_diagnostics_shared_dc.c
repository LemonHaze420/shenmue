#include "shenmue_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/scen/text_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/runtime_dc.h"
#include "s1/debug_print_dc.h"
#include "s1/initialization_dc.h"
#endif

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

void Script_PrintDebugString(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    char formatted[256];
    const DebugStringParameters *params = (const DebugStringParameters *)rawParams;
    if (!g_bDebugLog)
        return;
    set_debug_text_position(params->x, params->y);
    shenmue_sdk_vsprintf(formatted, (const char *)params->formatOffset, params->arguments);
    DrawText_Debug(formatted);
#endif
}

