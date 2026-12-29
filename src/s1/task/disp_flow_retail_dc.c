#include "shenmue_dc.h"
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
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

#endif
#endif
