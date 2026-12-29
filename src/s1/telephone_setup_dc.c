#include "shenmue_dc.h"
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/telephone_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/player_control_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/ui_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#include "s1/ui_state_retail_dc.h"
#endif
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

#include "s1/telephone_setup_dc.inc"

#endif
#endif
