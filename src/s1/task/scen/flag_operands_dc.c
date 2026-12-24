#include "shenmue_dc.h"
#include "s1/task/scen/flags_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/player_stats_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/notebook_flags_dc.h"
#include "s1/subtitles_dc.h"
#include <string.h>

int32_t GetScenarioGlobalFlag(int32_t flag);

int32_t GetScenarioLocalFlag(int32_t flag);

int32_t GetScenarioCounter(int32_t counter);

int32_t SCEN_ReadValueOperand(const ScenarioValueOperand *operand) {
    switch (operand->type) {
    case 1:
    case 5:
    case 6:
        return operand->index;
    case 2:
        return GetScenarioGlobalFlag(operand->index);
    case 3:
        return GetScenarioLocalFlag(operand->index);
    case 4:
        return GetScenarioCounter(operand->index);
    default:
        return 0;
    }
}

int32_t GetScenarioFlagOrStat(int32_t mode, int16_t index) {
    ScenarioValueOperand operand;
    switch (mode) {
    case 0xb:
        operand.type = 2;
        break;
    case 0xd:
        operand.type = 3;
        break;
    case 0xf:
        operand.type = 4;
        break;
    }
    operand.index = index;
    return SCEN_ReadValueOperand(&operand);
}

#endif
