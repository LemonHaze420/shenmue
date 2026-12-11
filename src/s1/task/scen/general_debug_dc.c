#include "shenmue_dc.h"
#include "s1/task/scen/vm_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/initialization_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <string.h>
#if SHENMUE_IS_S1
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/scen/text_dc.h"
#include "platform/dc/runtime_dc.h"
#include "s1/debug_print_dc.h"
#include <stdarg.h>
#include <stdio.h>
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/compass_dc.h"
#include "s1/task/time_dc.h"
#include "s1/player_control_dc.h"
#include "s1/motion_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/boot_dc.h"
#include "s1/task/mdlm_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/player_stats_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/task/scen/sleep_retail_dc.h"
#include "s1/task/cdtt_retail_dc.h"
#include "s1/inventory_retail_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/modu_dc.h"
#include "s1/task/cycle_shutter_retail_dc.h"
#include "s1/lighting_dc.h"
#include "s1/modules/arcade_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/character_control_dc.h"
#include "s1/collision_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/ui_state_retail_dc.h"
#endif

uint32_t GeneralGetDebugLogFlag(uint32_t unused, uint32_t unused2, uint32_t unused3, uint32_t unused4) {
    return g_bDebugLog;
}

#if !MATCHING
int32_t shenmue_sdk_vsprintf(char *destination, const char *format, const void *arguments);
void ConvertScenarioMessageFromShiftJis(char *message);
#endif

void Script_sprintf(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    int32_t length;
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SHEN_ARRAY(char, 256, message);
    length = shenmue_sdk_vsprintf((&message[0]), ((const char *)(*((const uint32_t *)(rawParams)))), ((const uint32_t *)(rawParams)) + 1);
    ConvertScenarioMessageFromShiftJis(message);
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(length)));
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    SHEN_ARRAY(char, 256, message);
    const int32_t length = shenmue_sdk_vsprintf((&message[0]), ((const char *)(words[0])), words + 1);
    ConvertScenarioMessageFromShiftJis(message);
    context->stack->accumulator = ((uint32_t)(length));
#endif
}

#if SHENMUE_IS_S1

void Script_NoOp_300(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

#endif

void Script_scenCheckCharaExist(ScenarioContext *context, void *params) {
    SCEN_WriteAccumulatorBoolean(context, SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params))) != 0);
}

#endif
