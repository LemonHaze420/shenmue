#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CYCLE_PROGRAM_HPP)
#define SHENMUE_S1_TASK_CYCLE_PROGRAM_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DEMO
#include "common/types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#pragma pack(push, 1)
struct TrialCycleMotionResource {
    shen_name characterId;
    char filename[12];
};
struct TrialCycleProgram {
    int32_t currentBranchOfs;
    shen_name characterId;
    shen_name programKind;
    uint32_t cycleClassCode;
    uint32_t reserved10;
    float playbackRate;
    uint32_t motionIds[10];
    TrialCycleMotionResource motionResources[8];
};




#pragma pack(pop)

#endif

#endif
