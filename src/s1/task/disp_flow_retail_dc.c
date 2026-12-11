#include "shenmue_dc.h"
#include "s1/task/disp_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/arcade_scores_dc.h"
#include "s1/input_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/cdtt_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/warn_dc.h"
#include "s1/task/wexe_dc.h"

void Arcade_InitDefaultRankings();

void shenResetNewGameState() {
    ClearScenarioFlags();
    ResetNotebookJingle();
    shenInitDefaultSettings();
    shenInitDefaultStats();
    shenInitDefaultCassetteInventory();
    ResetSceneClock();
    Arcade_InitDefaultRankings();
    ResetClock();
    SAVE_SelectSlot(-1);
}

bool shenSetupPlayerDefaultsNewGame() {
    const uint32_t settings = g_playerStats.settingsFlags;
    shenResetNewGameState();
    if (SAVE_AcceptNewGameBookkeeping(SAVE_LoadNewGameBookkeeping())) {
        SAVE_SetPendingMapStartStateFlag(0);
        g_playerStats.settingsFlags = settings;
        return true;
    }
    g_playerStats.settingsFlags = settings;
    return false;
}

#endif
