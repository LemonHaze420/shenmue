#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SCEN_FLAGS_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_SCEN_FLAGS_RETAIL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#include <stdbool.h>
#include <stdint.h>

struct ScenarioFlagTables {
    uint8_t *localFlagBits;
    uint8_t *globalFlagBits;
    uint8_t *counters;
    uint8_t *reserved0c;
};

struct ScenarioValueOperand {
    int8_t type;
    uint8_t reserved01;
    int16_t index;
};

extern SHEN_ARRAY(uint8_t, 8, g_scenarioLocalFlags);
extern SHEN_ARRAY(uint8_t, 128, g_shenmueFlags);
extern SHEN_ARRAY(uint8_t, 32, g_scenarioCounters);
void SCEN_GetFlagTablePointers(ScenarioFlagTables *tables);
void ClearScenarioFlags();
void UpdateJinguruSoundAndUIState();
bool GetFlag(int32_t flag);
int32_t GetScenarioGlobalFlag(int32_t flag);
int32_t GetScenarioLocalFlag(int32_t flag);
int32_t GetScenarioCounter(int32_t counter);
void SetScenarioLocalFlag(int32_t flag, int32_t value);
void SetScenarioCounter(int32_t counter, uint8_t value);
void SetScenarioGlobalFlag(int32_t flag, int32_t value);
int32_t SCEN_ReadValueOperand(const ScenarioValueOperand *operand);
void SCEN_WriteValueOperand(const ScenarioValueOperand *operand, int32_t value);
int32_t GetScenarioFlagOrStat(int32_t mode, int16_t index);
void SetScenarioFlagOrStat(int32_t mode, int16_t index, int32_t value);

#endif

#endif
