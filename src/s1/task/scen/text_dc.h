#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SCEN_TEXT_HPP)
#define SHENMUE_S1_TASK_SCEN_TEXT_HPP

#include "shenmue_dc.h"
#include <stdbool.h>
#include <stdint.h>

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
#endif

struct FormattedScenarioString {
    SHEN_ARRAY(char, 256, message) SHEN_DEFAULT(SHEN_ZERO);
    uint32_t substitutionLength SHEN_DEFAULT({});
};

FormattedScenarioString FormatScenarioString(uint32_t formatOffset, const uint32_t *arguments);
void ConvertScenarioMessageFromShiftJis(char *message);

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)

#endif

#endif
