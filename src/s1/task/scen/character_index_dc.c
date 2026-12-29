#include "shenmue_dc.h"
#include "s1/task/scen/scen_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/task/scen/character_index_dc.inc"
#endif

#endif
