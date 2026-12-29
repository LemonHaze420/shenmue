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

uint32_t LegacyReturnZero(void *param) {
    return 0;
}

uint32_t GeneralMemset(uint32_t destination, uint32_t value, uint32_t size, uint32_t unused) {
    uint32_t index;
    uint8_t *output = ((uint8_t *)(destination));
    for (index = 0; index < size; ++index)
        *output++ = ((uint8_t)(value));
    return destination;
}

uint32_t GeneralMemcpy(uint32_t destination, uint32_t source, uint32_t size, uint32_t unused) {
#if SHENMUE_IS_DEMO
    return ((uintptr_t)(memcpy(((void *)(destination)), ((const void *)(source)), size)));
#else
    uint32_t index;
    uint8_t *output;
    const uint8_t *input;
    if (destination == source)
        return destination;
    if (destination < source) {
        output = ((uint8_t *)(destination));
        input = ((const uint8_t *)(source));
        for (index = 0; index < size; ++index)
            *output++ = *input++;
    } else {
        output = ((uint8_t *)(destination)) + size;
        input = ((const uint8_t *)(source)) + size;
        for (index = 0; index < size; ++index)
            *--output = *--input;
    }
    return destination;
#endif
}

uint32_t GeneralStrcpy(uint32_t destination, uint32_t source, uint32_t unused, uint32_t unused2) {
    return ((uintptr_t)(strcpy(((char *)(destination)), ((const char *)(source)))));
}

int32_t SCNF_WaitFrames(ScenarioContext *context, void *params) {
    uint32_t *frames = ((uint32_t *)(params));
    const uint32_t previous = (*frames)--;
    return previous ? 0 : 0x10000;
}

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
uint32_t GeneralNoOp(uint32_t unused, uint32_t unused2, uint32_t unused3, uint32_t unused4) {
    return kGeneralNoOpMemoryResult;
}
#endif

#if !SHENMUE_IS_DEMO
SHEN_ARRAY(LegacyScenarioFunction, kLegacyScenarioFunctionCount, LegacyFunctions) = {SHEN_ARRAY_BEGIN LegacyReturnZero SHEN_ARRAY_END};
SHEN_ARRAY(GeneralScenarioFunction, kGeneralScenarioFunctionCount, GeneralPurposeFuncs) = {
    SHEN_ARRAY_BEGIN GeneralNoOp, GeneralMemset, GeneralMemcpy, GeneralStrcpy, GeneralGetDebugLogFlag SHEN_ARRAY_END};
#endif

#endif
