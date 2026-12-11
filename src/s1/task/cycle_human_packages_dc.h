#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CYCLE_HUMAN_PACKAGES_DC_HPP)
#define SHENMUE_S1_TASK_CYCLE_HUMAN_PACKAGES_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define CYCLE_BINARY ((shen_name)(SHEN_NAME4('B', 'I', 'N', ' ')))
struct HumansEntry {
    int32_t count;
    shen_name identifiers[1];
};
struct CyclePackName {
    shen_name identifier;
    char extension[5];
};



extern HumansEntry *HumansIndexTable;
extern PackOwner *HUMANS_AFS_Ptr;
extern CyclePackName g_cyclePackName;
extern uint32_t g_scriptHumanCharacterId;
int32_t GetHumanIndex(uint32_t identifier);
const char *MakePackName(uint32_t identifier);

#endif

#endif
