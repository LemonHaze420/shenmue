#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SCEN_CHARACTER_NAMES_DC_HPP)
#define SHENMUE_S1_TASK_SCEN_CHARACTER_NAMES_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/types_dc.h"
#include <stdbool.h>
#include <stdint.h>

uint32_t ResolveScenCharacterIndex(uint32_t value, int32_t reverse);

#endif

#endif
