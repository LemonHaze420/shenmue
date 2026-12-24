#include "shenmue_dc.h"

#include "s1/task/vf_setup_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/task/ctrl_dc.h"
#include <stdio.h>
#include <string.h>

extern uint16_t g_vfPostBtlWaitFrms;
uint8_t g_vfEnemySlotCount = 0;
uint8_t g_vfFormationCountByTeam[2] = SHEN_ZERO;
uint8_t g_vfPlayerFormationIndex = 0;
uint32_t g_vfStageControlFlags = 0;

uint32_t vfSetAreaMask(uint8_t index, const VFAreaMask *source) {
    VFAreaMask *const destination = (&g_vfAreaMasks[0]) + index;
    if (destination->active)
        return 0;
    memcpy(destination, source, sizeof(*destination));
    destination->active = 1;
    return 1;
}

void vfSetRingBoundary(const Vector3 *position, float radius) {
    g_vfRingBoundary.y = position->x;
    g_vfRingBoundary.z = position->z;
    g_vfRingBoundary.x = radius;
}

void VFMA_ToggleBattleState(int8_t mode) {
    Task *const task = HLib_FindTaskByOrder(9, 1);
    if (!task)
        return;
    {
VFMADataPrefix *const game = ((VFMADataPrefix *)(HLib_GetTaskDataForTask(task)));
    if (game->state != 3)
        return;
    if (mode == 1) {
        game->state = 8;
        g_vfPostBtlWaitFrms = 1;
    } else {
        game->state = 6;
    }

}
}

bool vfTransitionToInactive(Character *character) {
    uint8_t index;
    VFMADataPrefix *const game = VFMA_GetWork();
    if (!game)
        return false;
    for (index = 0; index < 16; ++index) {
        VFEnemySlot *slot = &(g_vfEnemySlots[index]);
        if (slot->character != character)
            continue;
        if (slot->state != 3)
            return false;
        vfEnemySlotResetAndRestartCycle(game, &(*slot));
        vfApplyEnemySlotAxisOffsetDecay(index);
        return true;
    }
    return false;
}

void vfLoadFighterStyle(uint8_t style) {
    char directory[32];
    char filename[32];
    shen_name area;
    if (g_vfStyleData[style])
        return;

    area = g_areaId;
    if (!style)
        sprintf(directory, "fight");
    else
        sprintf(directory, "scene/%02d/%c%c%c%c", g_sceneId, ((const char *)&area)[0], ((const char *)&area)[1], ((const char *)&area)[2], ((const char *)&area)[3]);
    sprintf(filename, "EN_%s.BIN", kVfStyleNames[style]);
    g_vfStyleData[style] = ReadFile(directory, filename, SHEN_NAME4('F', 'I', 'G', 'H'));
}

void vfInitializeFightEffects() {
    {
    size_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < sizeof(g_vfFightEffectFades) / sizeof(g_vfFightEffectFades[0]); ++arrayIndex0) {
        VFFightEffectFade *effect = &g_vfFightEffectFades[arrayIndex0];
(*effect).instance = -1;
    }
}
}

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/effe_particle_instance_dc.h"
#include "s1/task/vf_stage_utils_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/texture_loader_dc.h"
#include <stdio.h>
#include <string.h>

uint8_t g_vfPlayerFormationIndex = 99;
uint8_t g_vfAnchorCount = 0;
uint32_t g_vfStageControlFlags = 0;
SHEN_ARRAY(VFRegistryEntry, 16, g_vfFightRegistry) = SHEN_ZERO;
uint16_t g_vfPostBtlWaitFrms = 0;
uint8_t g_vfHitObjectHandled = 0;

VFFightEffectFade g_vfFightEffectFades[5] = SHEN_ZERO;
int32_t g_vfFightGroundTaskSlots[5] = SHEN_ZERO;
uint8_t g_vfFightGroundEffectCount = 0;
int32_t g_vfGaugeTextures[8] = SHEN_ZERO;
PackModel *g_vfBattlePlayerModel = nullptr;
Mt5Object *g_vfBattlePlayerHierarchy = nullptr;
Mt5Object *g_vfSavedPlayerHierarchy = nullptr;
int32_t g_vfPlayerModelRestoreState = 0;
extern TaskData *g_battle70Index;
extern PackOwner *g_battle70Afs;
uint16_t g_vfRunButtonId = 64;
uint16_t g_vfConfirmButtonMask = 128;

VFMAData *VFMA_GetWork() {
    return ((VFMAData *)(VFMA_GetActiveTaskData()));
}

int32_t shenQueryFightTaskOrRegistryValue(Character *character) {
    int32_t i;
    const intptr_t query = ((intptr_t)(character));
    if (query >= -4 && query <= -1) {
        uint32_t mask;
        const VFMAData *const game = VFMA_GetWork();
        if (!game)
            return 0;
        if (query == -2)
            return ((int32_t)(game->extraValue));
        mask = query == -4 ? 0x10U : query == -3 ? 8U : 2U;
        return (game->flags & mask) != 0;
    }
    for (i = 0; i < 16; ++i)
        if (g_vfFightRegistry[i].character == character)
            return ((uint8_t)(g_vfFightRegistry[i].slot));
    return -1;
}

uint32_t vfSetAreaMask(uint8_t index, const VFAreaMask *source) {
    if (!g_pFightStage->areaMasks[index].active) {
        VFAreaMask *const destination = &(g_pFightStage->areaMasks[index]);
        memcpy(destination, source, sizeof(*destination));
        destination->active = 1;
        return 1;
    }
    return 0;
}

void vfAllocateAreaMasks(int8_t count) {
    uint8_t i;
    const uint8_t clamped = count > 64 ? 64 : ((uint8_t)(count));
    const uint8_t n = clamped >= 1 ? clamped : 1;
    g_pFightStage->areaMasks = ((VFAreaMask *)(HLib_AllocHeapMemBlock(sizeof(VFAreaMask) * n, SHEN_NAME4('F', 'C', 'E', 'L'))));
    HLib_EnableTokenCheck(g_pFightStage->areaMasks);
    g_pFightStage->areaMaskCount = n;
    for (i = 0; i < n; ++i)
        g_pFightStage->areaMasks[i].active = 0;
}

void vfLoadBattle70Pack() {
    g_battle70Index = nullptr;
    g_battle70Afs = nullptr;
    if (g_areaId == SHEN_NAME4('M', 'F', 'B', 'T')) {
        g_battle70Index = ((TaskData *)(ReadFile("scene/03/MFBT", "BATTLE70.idx", SHEN_NAME4('B', 'T', 'P', 'I'))));
        g_battle70Afs = PACK_ReadAFS("scene/03/MFBT", "BATTLE70.afs");
    }
}
#endif
