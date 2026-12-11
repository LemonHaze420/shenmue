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

uint32_t vfConfigureFormationGroup(Character *character, int8_t mode, uint32_t flags, uint32_t value) {
    uint8_t index;
    VFFormationGroup *formation;
    VFMADataPrefix *game;
    if (flags == 0x80000000U) {
        if (!g_bIsFighting)
            return 0;
        game = VFMA_GetWork();
        if (mode == 1) {
            game->timer2 &= ~1U;
        } else {
            game->timer2 |= 1U;
            game->formationControlParameter = ((uint16_t)(value));
        }
    }

    if (((uintptr_t)(character)) == 0xffffffffU && g_vfPlayerFormationIndex != 99) {
        index = g_vfPlayerFormationIndex;
    } else {
        int16_t current;
        index = ((uint8_t)(flags));
        for (current = 126; current >= 0; --current) {
            if (g_vfFormationGroups[current].character == character) {
                index = ((uint8_t)(current));
                break;
            }
        }
        if (index == 99)
            return 0;
    }
    formation = &(g_vfFormationGroups[index]);
    if (mode == 1) {
        formation->actorFlags &= ~flags;
        return 1;
    }
    formation->actorFlags |= flags;
    switch (flags) {
    case 1:
        formation->soundHpFloor = ((int16_t)(value));
        break;
    case 2:
    case 4:
    case 0x80000:
        formation->requiredFighterRank = ((uint16_t)(value));
        break;
    case 0x100:
        formation->activeTriggerFrames = ((int16_t)(value));
        break;
    case 0x200:
        formation->idleTriggerFrames = ((int16_t)(value));
        break;
    case 0x400:
        if (formation->fighterRankMin == -1)
            formation->fighterRankMin = ((int16_t)(value));
        else
            formation->fighterRankMax = ((int16_t)(value));
        break;
    case 0x20000:
        formation->groupHpFloor = ((uint16_t)(value));
        break;
    case 0x40000:
        formation->hpRegenRate = ((int8_t)(value));
        break;
    case 0x100000:
        formation->hpRegenOffset = ((int8_t)(value));
        break;
    case 0x200000:
        formation->waveFlags |= value;
        break;
    case 0x400000:
        formation->selectFlags |= value & 0xffU;
        break;
    case 0x800000:
        formation->contactType = 2;
        formation->stageObjectIndex = ((int8_t)(value));
        break;
    case 0x1000000:
        formation->contactType = 1;
        formation->stageObjectIndex = ((int8_t)(value));
        formation->scriptParameter = 2;
        formation->animationId = 0x468;
        break;
    case 0x2000000:
        formation->contactType = 3;
        break;
    case 0x4000000:
        formation->contactType = 4;
        break;
    case 0x10000000:
        formation->startType = ((int8_t)(value));
        break;
    default:
        break;
    }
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

uint32_t vfStageSetupUtil(uintptr_t command, Character *blockedBy, int8_t hpPoolMode, uint8_t team, uint16_t hp, uint8_t style, int16_t animation, int16_t yaw,
    float x, float y, float z) {
    uint8_t count;
    VFFormationGroup *formation;
    if (command == 0xfffffffeU) {
        VFAnchor *anchor = &(g_vfAnchors[g_vfAnchorCount]);
        anchor->enabled = 1;
        anchor->excludeFromSelection = 0;
        anchor->position.x = x;
        anchor->position.y = y;
        anchor->position.z = z;
        ++g_vfAnchorCount;
        return 1;
    }
    if (command == 0xfffffffcU) {
        g_vfUseCenterBias = 1;
        g_vfBattleCenter.x = x;
        g_vfBattleCenter.y = y;
        g_vfBattleCenter.z = z;
        return 1;
    }
    if (command == 0xfffffffbU) {
        vfLoadFighterStyle(style);
        return 1;
    }
    if (g_vfEnemySlotCount > 15)
        return 0;
    count = ((uint8_t)(g_vfFormationCountByTeam[0] + g_vfFormationCountByTeam[1]));
    if (count > 126)
        return 0;
    formation = &(g_vfFormationGroups[count]);
    formation->character = ((Character *)(command));
    formation->blockedBy = blockedBy;
    formation->hpCurrent = hp;
    formation->hpTotal = hp;
    formation->fightStyle = style;
    formation->hpPoolMode = hpPoolMode;
    formation->teamId = team;
    formation->state = 0;
    formation->actorFlags = 0;
    formation->waveFlags = 0;
    formation->selectFlags = 0;
    if (command == 0xffffffffU) {
        g_vfPlayerFormationIndex = count;
        formation->slot = nullptr;
        formation->animationId = ((uint16_t)(animation));
        formation->spawnYaw = yaw;
        formation->spawnPosition.x = x;
        formation->spawnPosition.y = y;
        formation->spawnPosition.z = z;
    } else {
        bool found = false;
        {
    size_t arrayIndex2;
    for (arrayIndex2 = 0; arrayIndex2 < sizeof(g_vfEnemySlots) / sizeof(g_vfEnemySlots[0]); ++arrayIndex2) {
        VFEnemySlot *slot = &g_vfEnemySlots[arrayIndex2];

            if ((*slot).character == formation->character) {
                formation->slot = &(*slot);
                found = true;
                break;
            }
        
    }
}
        if (!found) {
            VFEnemySlot *slot = &(g_vfEnemySlots[g_vfEnemySlotCount]);
            formation->slot = &(*slot);
            slot->character = formation->character;
            slot->wave = nullptr;
            slot->fighter = nullptr;
            slot->slotIndex = 0;
            slot->state = 0;
            slot->tickFrames = 0;
            slot->updateFlags = 0;
            slot->teamId = team;
            ++g_vfEnemySlotCount;
        }
    }
    vfLoadFighterStyle(style);
    ++g_vfFormationCountByTeam[team];
    ++g_vfRemainingByTeam[team];
    return 1;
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

void vfInitializeStage() {
    uint8_t team;
    uint32_t bytes;
    {
    size_t arrayIndex1;
    for (arrayIndex1 = 0; arrayIndex1 < sizeof(g_vfEnemySlots) / sizeof(g_vfEnemySlots[0]); ++arrayIndex1) {
        VFEnemySlot *slot = &g_vfEnemySlots[arrayIndex1];
(*slot).character = nullptr;
    }
}
    {
    size_t arrayIndex1;
    for (arrayIndex1 = 0; arrayIndex1 < sizeof(g_vfFormationGroups) / sizeof(g_vfFormationGroups[0]); ++arrayIndex1) {
        VFFormationGroup *formation = &g_vfFormationGroups[arrayIndex1];

        (*formation).character = nullptr;
        (*formation).contactType = 0;
        (*formation).stageObjectIndex = -1;
        (*formation).scriptParameter = 0;
        (*formation).fighterRankMin = -1;
        (*formation).fighterRankMax = -1;
        (*formation).pairedSlotIndex = 0xff;
        (*formation).startType = -1;
    
    }
}
    g_vfRingBoundary.x = 0.0f;
    g_vfRingBoundary.y = 0.0f;
    g_vfRingBoundary.z = 0.0f;
    g_vfEnemySlotCount = 0;
    for (team = 0; team < 2; ++team) {
        g_vfFormationCountByTeam[team] = 0;
        g_vfReadyByTeam[team] = 0;
        g_vfInactiveByTeam[team] = 0;
        g_vfActiveByTeam[team] = 0;
        g_vfRespawnByTeam[team] = 0;
        g_vfAliveByTeam[team] = 0;
        g_vfRemainingByTeam[team] = 0;
    }
    g_vfUseCenterBias = 0;
    {
    size_t arrayIndex3;
    for (arrayIndex3 = 0; arrayIndex3 < sizeof(g_vfAnchors) / sizeof(g_vfAnchors[0]); ++arrayIndex3) {
        VFAnchor *anchor = &g_vfAnchors[arrayIndex3];
(*anchor).enabled = 0;
    }
}
    g_vfAnchorCount = 0;
    {
    size_t arrayIndex3;
    for (arrayIndex3 = 0; arrayIndex3 < sizeof(g_vfStyleData) / sizeof(g_vfStyleData[0]); ++arrayIndex3) {
        void * *style = &g_vfStyleData[arrayIndex3];
(*style) = nullptr;
    }
}
    vfInitializeFightEffects();
    {
    size_t arrayIndex3;
    for (arrayIndex3 = 0; arrayIndex3 < sizeof(g_vfAreaMasks) / sizeof(g_vfAreaMasks[0]); ++arrayIndex3) {
        VFAreaMask *area = &g_vfAreaMasks[arrayIndex3];
(*area).active = 0;
    }
}
    g_vfStageControlFlags = 0;
    vfInitializeStageObjects();
    g_vfPlayerFormationIndex = 99;
    bytes = ((uint32_t)(shenOpenFile("sprite", "ENERGY.SPR")));
    {
void *const data = HLib_AllocHeapMemBlock(bytes, SHEN_NAME4('E', 'N', 'R', 'G'));
    shenLoadFile("sprite", "ENERGY.SPR", data, ((int32_t)(bytes)));
    LoadSpriteTextureListSized(data, bytes, g_vfGaugeTextures);
    HLib_FreeTaskDataDefault(((TaskData *)(data)));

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

Mt5Object *PAKF_CloneModel(PackModel *model) {
    return MT5_CloneInstance(((Mt5Object *)(model->model)));
}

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

uint32_t shenStartFGST(uint8_t enemies, uint8_t groups, int8_t masks, uint8_t anchors) {
    void *energy;
    uint16_t i;
    int32_t bytes;
    vfInitializeStage();
    vfAllocateEnemySlots(enemies);
    vfAllocateFormationGroups(groups);
    vfAllocateAreaMasks(masks);
    vfAllocateAnchors(anchors);
    for (i = 0; i < 16; ++i)
        g_vfFightRegistry[i].character = nullptr;
    vfInitializeFightEffects();
    g_vfStageControlFlags = 0;
    vfInitializeStageObjects();
    bytes = shenOpenFile("sprite", "ENERGY.SPR");
    energy = ReadFile("sprite", "ENERGY.SPR", SHEN_NAME4('E', 'N', 'R', 'G'));
    LoadSpriteTextureListSized(energy, ((uint32_t)(bytes)), g_vfGaugeTextures);
    HLib_FreeTaskDataDefault(((TaskData *)(energy)));
    g_vfPlayerModelRestoreState = 0;
    g_vfBattlePlayerHierarchy = nullptr;
    g_vfSavedPlayerHierarchy = nullptr;
    g_vfBattlePlayerModel = nullptr;
    if (g_sceneId == 3 && (g_areaId == SHEN_NAME4('M', 'F', 'B', 'T') || g_areaId == SHEN_NAME4('M', 'F', 'S', 'Y'))) {
        PakChunkHeader *const file = ((PakChunkHeader *)(ReadFile("scene/03/model/chara", "BYR_L.MT5", SHEN_NAME4('F', 'L', 'M', '0'))));
        g_vfBattlePlayerModel = PAKF_ReadStandalone(file);
        if (g_vfBattlePlayerModel) {
            MapControlData *map;
            g_vfBattlePlayerHierarchy = PAKF_CloneModel(g_vfBattlePlayerModel);
            map = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            g_vfSavedPlayerHierarchy = ((Mt5Object *)(map->ryo->model));
        }
    }
    vfLoadBattle70Pack();
    g_vfRunButtonId = 0x40;
    g_vfConfirmButtonMask = 0x80;
    return 1;
}

uint32_t vfStageSetupUtil(uintptr_t command, Character *blockedBy, int8_t hpPoolMode, uint8_t team, uint16_t hp, uint8_t style, int16_t animation, int16_t yaw,
    float x, float y, float z) {
    uint8_t count;
    uint8_t slotIndex;
    VFFormationGroup *formation;
    switch (command) {
    case 0xfffffffeU: {
        VFAnchor *const anchor = &(g_pFightStage->anchors[g_vfAnchorCount]);
        anchor->enabled = 1;
        anchor->excludeFromSelection = 0;
        anchor->position.x = x;
        anchor->position.y = y;
        anchor->position.z = z;
        ++g_vfAnchorCount;
        return 1;
    }
    case 0xfffffffcU:
        g_pFightStage->useCenterBias = 1;
        g_pFightStage->battleCenter.x = x;
        g_pFightStage->battleCenter.y = y;
        g_pFightStage->battleCenter.z = z;
        return 1;
    }
    slotIndex = g_pFightStage->enemySlotCount;
    if (slotIndex >= g_pFightStage->maxEnemies)
        return 0;
    count = ((uint8_t)(g_pFightStage->formationCount[0] + g_pFightStage->formationCount[1]));
    if (count >= g_pFightStage->enemyCount)
        return 0;
    formation = &(g_pFightStage->formations[count]);
    formation->character = ((Character *)(command));
    formation->blockedBy = blockedBy;
    formation->hpTotal = formation->hpCurrent = hp;
    formation->fightStyle = style;
    formation->hpPoolMode = hpPoolMode;
    formation->teamId = team;
    formation->state = 0;
    formation->actorFlags = 0;
    formation->waveFlags = 0;
    formation->selectFlags = 0;
    if (team == 1)
        g_pFightStage->accumulatedHp += hp;
    if (command == 0xffffffffU) {
        g_vfPlayerFormationIndex = count;
        formation->slot = nullptr;
        formation->animationId = ((uint16_t)(animation));
        formation->spawnYaw = yaw;
        formation->spawnPosition.x = x;
        formation->spawnPosition.y = y;
        formation->spawnPosition.z = z;
    } else {
        uint8_t i;
        uint8_t found = 0;
        for (i = 0; i < g_pFightStage->maxEnemies; ++i) {
            if (g_pFightStage->enemySlots[i].character == ((Character *)(command))) {
                formation->slot = g_pFightStage->enemySlots + i;
                found = 1;
                break;
            }
        }
        if (!found) {
            VFRegistryEntry *registry;
            VFEnemySlot *slot = &(g_pFightStage->enemySlots[slotIndex]);
            formation->slot = &(*slot);
            slot->character = ((Character *)(command));
            slot->wave = nullptr;
            slot->fighter = nullptr;
            slot->battleIndex = 0;
            slot->state = 0;
            slot->tickFrames = 0;
            slot->isRunning = 0;
            slot->teamId = team;
            slot->unknown0b0 = 1.0f;
            slot->modelSlotIndex = -1;
            slot->model = nullptr;
            slot->registryIndex = slotIndex;
            slot->quadrant = -1;
            slot->unknown0b4 = 0.0f;
            slot->unknown0b8 = 0.0f;
            slot->unknown0bc = 0.0f;
            slot->unknown0c0 = 0.0f;
            registry = &(g_vfFightRegistry[slotIndex]);
            registry->character = ((Character *)(command));
            registry->slot = 0;
            registry->health = 1.0f;
            ++g_pFightStage->enemySlotCount;
        }
    }
    vfLoadFighterStyle(style);
    ++g_pFightStage->formationCount[team];
    ++g_pFightStage->teamRespawnTimer[team];
    return 1;
}

uint32_t vfConfigureFormationGroup(Character *character, int8_t mode, uint32_t flags, uint32_t value) {
    VFFormationGroup *formation;
    uint8_t index;
    VFFightStage *const stage = g_pFightStage;
    if (((uintptr_t)(character)) == 0xffffffffU && g_vfPlayerFormationIndex != 99) {
        index = g_vfPlayerFormationIndex;
    } else {
        int8_t current;
        index = ((uint8_t)(((uintptr_t)(character))));
        for (current = stage->enemyCount - 1; current >= 0; --current) {
            if (stage->formations[current].character == character) {
                index = current;
                break;
            }
        }
        if (index == 99)
            return 0;
    }
    formation = &(stage->formations[index]);
    if (mode == 1) {
        formation->actorFlags &= ~flags;
        return 1;
    }
    formation->actorFlags |= flags;
    switch (flags) {
    case 1:
        formation->soundHpFloor = ((int16_t)(value));
        break;
    case 2:
    case 4:
    case 0x80000:
        formation->requiredFighterRank = ((uint16_t)(value));
        break;
    case 0x100:
        formation->activeTriggerFrames = ((int16_t)(value));
        break;
    case 0x200:
        formation->idleTriggerFrames = ((int16_t)(value));
        break;
    case 0x400:
        if (formation->fighterRankMin == -1)
            formation->fighterRankMin = ((int16_t)(value));
        else
            formation->fighterRankMax = ((int16_t)(value));
        break;
    case 0x20000:
        formation->groupHpFloor = ((uint16_t)(value));
        break;
    case 0x40000:
        formation->hpRegenRate = ((int8_t)(value));
        break;
    case 0x100000:
        formation->hpRegenOffset = ((int8_t)(value));
        break;
    case 0x200000:
        formation->waveFlags |= value;
        break;
    case 0x400000:
        formation->selectFlags |= value & 0xffU;
        break;
    case 0x800000:
        formation->contactType = 2;
        formation->stageObjectIndex = ((int8_t)(value));
        break;
    case 0x1000000:
        formation->contactType = 1;
        formation->stageObjectIndex = ((int8_t)(value));
        formation->scriptParameter = 2;
        formation->animationId = 0x468;
        break;
    case 0x2000000:
        formation->contactType = 3;
        break;
    case 0x10000000:
        formation->startType = ((int8_t)(value));
        break;
    case 0x20000000:
        formation->contactType = 5;
        break;
    default:
        break;
    }
    return 1;
}

void vfInitializeStage() {
    uint8_t i;
    g_pFightStage = ((VFFightStage *)(HLib_AllocHeapMemBlock(sizeof(VFFightStage), SHEN_NAME4('F', 'G', 'S', 'T'))));
    HLib_EnableTokenCheck(g_pFightStage);
    g_pFightStage->ringBoundary.y = 0.0f;
    g_pFightStage->ringBoundary.z = 0.0f;
    g_pFightStage->ringBoundary.x = 0.0f;
    g_pFightStage->enemySlotCount = 0;
    g_pFightStage->formationCount[0] = g_pFightStage->formationCount[1] = 0;
    g_pFightStage->readyEnemySlots[0] = g_pFightStage->readyEnemySlots[1] = 0;
    g_pFightStage->activeFightersByTeam[0] = g_pFightStage->activeFightersByTeam[1] = 0;
    g_pFightStage->groupCounters[0] = g_pFightStage->groupCounters[1] = 0;
    g_pFightStage->groupCounters[2] = g_pFightStage->groupCounters[3] = 0;
    g_pFightStage->teamRespawnTimer[0] = g_pFightStage->teamRespawnTimer[1] = 0;
    g_pFightStage->tail[0] = g_pFightStage->tail[1] = (SHEN_BYTE)0;
    g_pFightStage->useCenterBias = 0;
    g_pFightStage->accumulatedHp = 0;
    for (i = 0; i < 64; ++i)
        g_pFightStage->styles[i] = nullptr;
}

void vfAllocateEnemySlots(uint8_t count) {
    uint8_t i;
    const uint8_t clamped = count > 16 ? 16 : count;
    const uint8_t n = clamped >= 1 ? clamped : 1;
    g_pFightStage->enemySlots = ((VFEnemySlot *)(HLib_AllocHeapMemBlock(sizeof(VFEnemySlot) * n, SHEN_NAME4('F', 'C', 'M', 'G'))));
    HLib_EnableTokenCheck(g_pFightStage->enemySlots);
    g_pFightStage->maxEnemies = n;
    for (i = 0; i < n; ++i)
        g_pFightStage->enemySlots[i].character = nullptr;
}

void vfAllocateFormationGroups(uint8_t count) {
    uint8_t i;
    const uint8_t clamped = count > 127 ? 127 : count;
    const uint8_t n = clamped >= 1 ? clamped : 1;
    g_pFightStage->formations = ((VFFormationGroup *)(HLib_AllocHeapMemBlock(sizeof(VFFormationGroup) * n, SHEN_NAME4('F', 'R', 'M', 'G'))));
    HLib_EnableTokenCheck(g_pFightStage->formations);
    g_pFightStage->enemyCount = n;
    for (i = 0; i < n; ++i) {
        VFFormationGroup *formation = &(g_pFightStage->formations[i]);
        formation->character = nullptr;
        formation->contactType = 0;
        formation->stageObjectIndex = -1;
        formation->scriptParameter = 0;
        formation->fighterRankMax = -1;
        formation->fighterRankMin = -1;
        formation->pairedSlotIndex = 0xff;
        formation->startType = -1;
    }
    g_vfPlayerFormationIndex = 99;
}

void vfAllocateAnchors(uint8_t count) {
    uint8_t i;
    const uint8_t clamped = count > 127 ? 127 : count;
    const uint8_t n = clamped >= 1 ? clamped : 1;
    g_pFightStage->anchors = ((VFAnchor *)(HLib_AllocHeapMemBlock(sizeof(VFAnchor) * n, SHEN_NAME4('F', 'G', 'E', 'N'))));
    HLib_EnableTokenCheck(g_pFightStage->anchors);
    g_pFightStage->unknown013 = n;
    for (i = 0; i < n; ++i)
        g_pFightStage->anchors[i].enabled = 0;
    g_vfAnchorCount = 0;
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
