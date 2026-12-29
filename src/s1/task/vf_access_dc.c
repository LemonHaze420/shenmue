#include "s1/task/vfma_base_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
#include "s1/hlib_dc.h"
#include "s1/task/came_dc.h"
#if SHENMUE_IS_S1
#include "s1/player_stats_dc.h"
#endif

uint8_t g_bIsFighting;

void *VFMA_GetActiveTaskData() {
    Task *const task = HLib_FindTaskByOrder(9, 1);
    if (!task)
        return nullptr;
    return HLib_GetTaskDataForTask(task);
}

#if SHENMUE_IS_S1

uint8_t g_defaultHpRegenProfile;
uint8_t g_activeHpRegenProfile;
uint32_t g_vfRuntimeAccumFightTicks;

VFFightStage *g_pFightStage;

#endif

#if SHENMUE_IS_DEMO
int32_t VFMA_GetFightState() {
    if (!g_bIsFighting)
        return 2;
    return 1;
}
#endif

#if SHENMUE_IS_S1

void ResetVfHpRegenProfiles() {
    g_defaultHpRegenProfile = 0;
    g_activeHpRegenProfile = 0;
    g_playerStats.vfHpRegenerationProfile = 0;
    g_vfRuntimeAccumFightTicks = 0;
}

FightingMotionWork *FGTM_GetWork(Character *character) {
    FightingMotionWork *work = nullptr;
    uint8_t index;
    for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
        if (g_pFightStage->enemySlots[index].character == character) {
            work = g_pFightStage->enemySlots[index].fighter;
            break;
        }
    }
    return work;
}

#endif

#endif
