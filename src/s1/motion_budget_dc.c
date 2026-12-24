#include "shenmue_dc.h"
#include "s1/motion_manager_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/task/mbst_dc.h"

uint32_t MOTM_IsBudgeted(Character *character) {
    const MotionManagerWork *const work = ((const MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    return work->flags & 2U;
}

void MOTM_SetBudgeted(Character *character, int32_t enabled) {
    MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    MBST_t *budget;
    if (enabled) {
        if (work->flags & 2U)
            return;
        work->flags |= 2U;
        budget = ((MBST_t *)(HLib_GetTaskDataForTask(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mbstTask)));
        budget->state = ((int16_t)(((uint16_t)(budget->state)) + 1U));
        MBST_RebalanceMotionStorage(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mbstTask);
    } else {
        if (!(work->flags & 2U))
            return;
#if SHENMUE_IS_S1
        if (!work->motion.activeNodes) {
#else
        if (!work->motion.cachedNodes) {
#endif
            MOTI_TransferPrimaryNodes(nullptr, &work->motion);
            work->flags &= ~2U;
            return;
        }
        budget = ((MBST_t *)(HLib_GetTaskDataForTask(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mbstTask)));
        budget->state = ((int16_t)(((uint16_t)(budget->state)) - 1U));
        work->flags &= ~2U;
        MBST_RebalanceMotionStorage(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mbstTask);
    }
}

#endif
