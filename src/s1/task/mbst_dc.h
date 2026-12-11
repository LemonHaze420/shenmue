#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_MBST_HPP)
#define SHENMUE_S1_TASK_MBST_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/hlib_dc.h"
#include "s1/motion_dc.h"

struct MBST_t {
    shen_name taskToken;
    int16_t capacity;
    int16_t state;
};


struct MBSTSelectionEntry {
    MotionManagerWork *motion;
    float distanceSquared;
};

#define TASK_MTMW ((shen_name)(SHEN_NAME4('M', 'T', 'M', 'W')))

Task *MBST_Init(int16_t queue);
void MBST_SetCapacity(Task *task, int32_t capacity);
void MBST_Callback(TaskData *data);
void MBST_ResetMotionStorage(MBST_t *work);
int32_t MBST_SelectMotionCandidates(MBST_t *work, MBSTSelectionEntry *entries, MotionManagerWork *excluded);
void MBST_CommitMotionCandidates(MBST_t *work, const MBSTSelectionEntry *entries, int32_t count, int32_t releaseUnselected);
void MBST_RebalanceMotionStorage(Task *task);
void MBST_PrepareMotionManagerCleanup(Task *task, MotionManagerWork *excluded);

#endif

#endif
