#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scen/scen_dc.h"
#include "s1/task/qte_dc.h"
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/scen_dc.h"
#include "s1/ui_state_retail_dc.h"
#endif

