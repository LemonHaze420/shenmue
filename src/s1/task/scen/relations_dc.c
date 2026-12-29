#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include <string.h>

ScenarioRelationQueue *g_scenarioRelationQueues = nullptr;

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/task/scen/relations_dc.inc"
#endif

#endif
