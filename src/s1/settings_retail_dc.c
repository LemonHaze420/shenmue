#include "s1/player_stats_dc.h"
#include "s1/arcade_scores_dc.h"
#include "s1/weather_textures_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

void SCRL_SetLuminanceEnabled(uint32_t enabled);
void SCRL_SetLuminanceChannels(uint16_t first, uint16_t second, uint16_t third);
void SCRL_ResetPendingRead();
void InternalInit();
void Arcade_InitDefaultRankings();

void InitSettings() {
    shenInitDefaultSettings();
    shenInitDefaultStats();
    shenInitDefaultCassetteInventory();
    SCRL_SetLuminanceEnabled(0);
    SCRL_SetLuminanceChannels(0, 0, 0);
    InitializeWeatherTextureSurfaces();
    SCRL_ResetPendingRead();
    InternalInit();
    Arcade_InitDefaultRankings();
}

#endif
