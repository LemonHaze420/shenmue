#include "shenmue_dc.h"
#include "s1/task/srch_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/input_dc.h"
#include "s1/player_control_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/ui_state_retail_dc.h"

void SRCH_InitEx(SHEN_CONST SearchEntry *entries) {
    volatile uint8_t *const flags = ((volatile uint8_t *)(&g_searchLockOnFlags)) + 3;
    *flags = ((uint8_t)(*flags & 0x7fU));
    *flags = ((uint8_t)(*flags & 0xbfU));
    *flags = ((uint8_t)(*flags & 0xdfU));
    g_searchEntries = entries;
    g_searchLockSelection.pendingSelectedIdentifier = -1;
    g_searchCandidateId = -1;
    g_searchCandidateYawConeWidth = 0x6aaa;
    g_maxCharacterSearchExtent = 2.5f;
    g_fallbackSearchExtent = 2.5f;
    g_searchTargetDistance = 0.59999997f;
    g_searchAnyInputPressedLatched = 0;
    g_searchAPressedLatched = 0;
    g_currentSearchState = 0;
    g_searchCurrentIdentifier = -1;
    g_searchEntrySelectorFilter = -1;
    g_searchPendingExplicitMapInfoId = 0;
    g_searchCameraTransitionActive = 0;
    g_searchAccumulatedOffset = 0.0f;
    g_searchTemporaryFocusedCharacter = 0;
    g_searchFocusedAction = nullptr;
    g_searchFocusPhase = 0;
    SetScenarioFlagOrStat(15, 7, 0);
}

#endif
