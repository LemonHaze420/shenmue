#include "shenmue_dc.h"
#include "s1/party_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_keyframes_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <string.h>

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/party_follow_script_dc.inc"

#include "s1/party_tuning_script_dc.inc"
#endif

#endif
