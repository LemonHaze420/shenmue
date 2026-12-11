#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/player_control_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/scen/sleep_retail_dc.h"
#endif

uint16_t CPCT_GetScriptToggle() {
    return g_pControlPadController->flags & 0x80U;
}

void CPCT_EnableScriptToggle() {
    g_pControlPadController->flags |= 0x80U;
}

void CPCT_DisableScriptToggle() {
    g_pControlPadController->flags &= 0xff7fU;
}

void CPCT_SetSleepSchedule(
    int16_t promptHour, int16_t promptMinute, int16_t transitionHour, int16_t transitionMinute, int32_t scene, shen_name area, int32_t entry) {
#if SHENMUE_IS_S1
    g_sleepPromptWindowStartMinutes = ((int16_t)(promptHour * 60 + promptMinute));
    g_sleepPromptWindowEndMinutes = ((int16_t)(g_sleepPromptWindowStartMinutes + 10));
    g_forcedSleepWindowStartMinutes = ((int16_t)(transitionHour * 60 + transitionMinute));
    g_forcedSleepWindowEndMinutes = 1919;
    g_homeAreaId = area;
    g_homeSceneId = scene;
    g_requestedEntryPoint = ((uint32_t)(entry));
#else
    PlayerSleepSchedule *const schedule = g_pControlPadController->sleepSchedule;
    schedule->promptStartMinutes = ((int16_t)(promptHour * 60 + promptMinute));
    schedule->promptEndMinutes = ((int16_t)(schedule->promptStartMinutes + 10));
    schedule->transitionStartMinutes = ((int16_t)(transitionHour * 60 + transitionMinute));
    schedule->transitionEndMinutes = ((int16_t)(schedule->transitionStartMinutes + 240));
    schedule->area = area;
    schedule->scene = scene;
    schedule->entry = entry;
#endif
}

#endif
