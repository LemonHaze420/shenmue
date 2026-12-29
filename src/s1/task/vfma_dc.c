#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vfma_dc.h"
#include "s1/player_control_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/came_dc.h"
#include "common/float_bits_dc.h"

uint32_t VFMA_GetRemainingFrames() {
    Task *const task = HLib_FindTaskByOrder(9, 1);
    if (task) {
        const VFMADataPrefix *const game = ((const VFMADataPrefix *)(HLib_GetTaskDataForTask(task)));
        if (game->guardEffectTimer != 0xffffffffU)
            return game->guardEffectTimer / 30U;
    }
    return 0xffffffffU;
}

uint32_t VFMA_GetCharacterFightFlags(Character *character) {
    uint8_t index;
    Task *const task = HLib_FindTaskByOrder(9, 1);
    if (!task)
        return 0;
    {
const VFMADataPrefix *const game = ((const VFMADataPrefix *)(HLib_GetTaskDataForTask(task)));
    if (!game)
        return 0;
    for (index = 0; index < 4; ++index) {
        if (game->characters[index] == character)
            return character ? game->actors[index]->triggerState : 0;
    }
    return 0;

}
}

void VFMA_SetBattleType(uint8_t type) {
    Task *const task = HLib_FindTaskByOrder(9, 1);
    if (!task)
        return;
    {
VFMADataPrefix *const game = ((VFMADataPrefix *)(HLib_GetTaskDataForTask(task)));
    game->battleType = type;
    CAME_SetCombatCameraActive(1);
    if (game->battleType == 1) {
        CAME_SetCombatCameraAvailability(((uintptr_t)(game->actors[game->playerSlot]->targetingCharacter)));
        SetNewAuthorGameState(0);
    } else {
        SetNewAuthorGameState(10);
    }

}
}

void SCN_SetFightBattleType(ScenarioContext *scenarioContext, void *params) {
    VFMA_SetBattleType(((uint8_t)(*((const uint32_t *)(params)))));
}

SHEN_ARRAY(VFEnemySlot, 16, g_vfEnemySlots) = SHEN_ZERO;
SHEN_ARRAY(VFFormationGroup, 127, g_vfFormationGroups) = SHEN_ZERO;
Vector3 g_vfRingBoundary = SHEN_ZERO;
uint8_t g_vfReadyByTeam[2] = SHEN_ZERO;
uint8_t g_vfActiveByTeam[2] = SHEN_ZERO;
uint8_t g_vfAliveByTeam[2] = SHEN_ZERO;
uint8_t g_vfRespawnByTeam[2] = SHEN_ZERO;
uint8_t g_vfRemainingByTeam[2] = SHEN_ZERO;
uint8_t g_vfBattleSoundMode = 0;
uint16_t g_vfBattleSoundParameter = 0;
int32_t g_vfHitObjectHandled = 0;
void *g_vfStyleData[64] = SHEN_ZERO;

void vfFreeFightStyles() {
    {
        void * *style;
        for (style = &g_vfStyleData[0]; style != &g_vfStyleData[0] + sizeof(g_vfStyleData) / sizeof(g_vfStyleData[0]); ++style) {
            if ((*style))
                HLib_FreeTaskDataDefault(((TaskData *)((*style))));
        }
    }
}

int8_t shenQueryFightTaskOrRegistryValue(Character *character) {
    {
        VFEnemySlot *slot;
        for (slot = &g_vfEnemySlots[0]; slot != &g_vfEnemySlots[0] + sizeof(g_vfEnemySlots) / sizeof(g_vfEnemySlots[0]); ++slot) {
            if ((*slot).character != character)
                continue;
            switch ((*slot).state) {
            case 0:
            case 1:
                return 0;
            case 2:
                return g_bIsFighting ? 1 : (*slot).wave->state;
            case 3:
                return 2;
            case 4:
                return (*slot).wave->state;
            default:
                break;
            }
        }
    }
    return -1;
}

Task *EnqueueVFCL(VFMADataPrefix *game) {
    Task *const task = HLib_EnqueueTaskWithParameter(VFCL_Callback, 8, 2, sizeof(VFCLTaskDataPrefix));
    VFCLTaskDataPrefix *const work = ((VFCLTaskDataPrefix *)(HLib_GetTaskDataForTask(task)));
    work->name = TASK_FCOL;
    work->owner = game;
    game->collisionData = work;
    return task;
}

void vfUpdateWorldTransformAndFacingAngle(FightingMotionWorkPrefix *actor) {
    CHAR_GetPosition(actor->character, &actor->u1.position);
    actor->facingAngle = ((uint16_t)(charaGetWorldYaw(actor->character)));
}

void vfApplyYawRecursive(FightingMotionWorkPrefix *actor) {
    CHAR_SetWorldYaw(actor->character, ((int16_t)(actor->facingAngle)));
    CHAR_SetWorldPosition(actor->character, &actor->u1.position);
}

void vfSetBattleSoundMode(uint8_t mode, uint16_t parameter) {
    g_vfBattleSoundMode = mode;
    g_vfBattleSoundParameter = parameter;
}

VFMADataPrefix *vfQueueStartGameMain() {
    Task *const task = HLib_EnqueueTaskWithParameter(vfm_Callback_FightTaskEntry_Callback, 5, 9, sizeof(VFMADataPrefix));
    VFMADataPrefix *const game = ((VFMADataPrefix *)(HLib_GetTaskDataForTask(task)));
    game->task = task;
    return game;
}

void vfResetFightSound(VFMADataPrefix *game) {
    int32_t index;
    game->soundFlag = 0;
    game->soundFrames = 0;
    game->soundTimer = 0;
    game->soundResetTimer = 0;
    for (index = 0; index < 3; ++index) {
        game->soundSlots[index] = -1;
        game->soundChannelState[index] = 0;
    }
    { int32_t index = 0;
for (; index < 4; ++index) {
        game->soundSlotOrder[index] = 0xff;
        game->soundSlotState[index] = 0;
    }
}
}

uint32_t EnqueueVFGI(uint8_t startSlot, uint8_t maximumEnemies, float knockbackAmount, uint8_t battleType, uint32_t guardEffectSeconds) {
    uint8_t registered;
    uint8_t index;
    vfSetBattleSoundMode(0, 0);
    {
VFMADataPrefix *const game = vfQueueStartGameMain();
    g_bIsFighting = 1;
    game->name = TASK_FGHT;
    game->playerSlot = -1;
    game->playerCharacter = nullptr;
    game->retained88 = 0;
    game->state = 0;
    game->knockbackSlideDragScale = 10.0f;
    game->floorIntersectionY = -0.5f;
    game->cameraResponse = 0.59999996f;
    game->knockbackGravityScale = 0.010888887f;
    game->guardEffectSeconds = guardEffectSeconds;
    game->maxActiveEnemies = maximumEnemies > 16 ? 16 : maximumEnemies;
    game->battleType = battleType;
    game->playerReactionCameraScale = ((float)(((int16_t)(g_playerStats.cameraShakeAmount)))) / 100.0f;
    game->playerAssistScale = ((float)(((int16_t)(g_playerStats.fightAssistScale)))) / 100.0f;
    if (knockbackAmount < 0.19999999f)
        knockbackAmount = 0.19999999f;
    else if (knockbackAmount > 1.0f)
        knockbackAmount = 1.0f;
    game->knockbackAmount = knockbackAmount;
    game->knockbackDragScale = 0.5f;
    game->u.flags = 0;
    game->cameraTargetToggled = 0;
    game->secondaryCameraTarget = nullptr;
    game->primaryCameraTarget = nullptr;
    game->ringBoundary.x = g_vfRingBoundary.x;
    game->ringBoundary.y = g_vfRingBoundary.y;
    game->ringBoundary.z = g_vfRingBoundary.z;
    {
        Character * *character;
        for (character = &game->characters[0]; character != &game->characters[0] + sizeof(game->characters) / sizeof(game->characters[0]); ++character)
            (*character) = nullptr;
    }
    vfResetFightSound(game);
    vfSetupAreaMaskTable();
    {
        VFEnemySlot *slot;
        for (slot = &g_vfEnemySlots[0]; slot != &g_vfEnemySlots[0] + sizeof(g_vfEnemySlots) / sizeof(g_vfEnemySlots[0]); ++slot) {
            if (!(*slot).character)
                continue;
            vfEnemySlotResetAndRestartCycle(game, &(*slot));
            (*slot).shouldSetPosition = 0;
        }
    }
    if (startSlot == 0)
        startSlot = 1;
    if (startSlot > 4)
        startSlot = 4;
    g_vfAliveByTeam[0] = 0;
    g_vfAliveByTeam[1] = 0;
    registered = 0;
    {
        VFFormationGroup *formation;
        for (formation = &g_vfFormationGroups[0]; formation != &g_vfFormationGroups[0] + sizeof(g_vfFormationGroups) / sizeof(g_vfFormationGroups[0]); ++formation) {
            if ((*formation).character && ((uintptr_t)((*formation).character)) != 0xffffffffU && !(*formation).blockedBy &&
                ((uint8_t)(vfRegisterContactSlot(game, (*formation).slot))) != 99) {
                ++g_vfAliveByTeam[(*formation).slot->teamId];
                ++registered;
            }
            if (registered == startSlot)
                break;
        }
    }
    vfInitReactTable(game);
    game->timer2 = 0;
    g_vfHitObjectHandled = 0;
    game->collisionTask = EnqueueVFCL(game);
    game->gameInfoTask = HLib_EnqueueTaskWithoutParameter(vfg_Callback_GameInfoEntry, 8, 10);
    for (index = 0; index < 4; ++index) {
        if (game->characters[index])
            vfUpdateActorAnimation(game, index);
    }
    {
MapControlData *const map = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    game->playerCharacter = map->ryo;
    { uint8_t index = 0;
for (; index < 4; ++index) {
        if (game->characters[index])
            vfResetActorReactionStateForContact(game, index);
    }
}
    if (ShouldRun()) {
        game->inputLockOnStart = 1;
        ryoBlockControl();
    } else {
        game->inputLockOnStart = 0;
    }
    game->padCapture = AllocateClearedPADCEntry();
    game->inputBuffer = shenUpdateInputsInto(game->padCapture);
    game->playerAssistScale += ((float)(g_playerStats.vfHpRegenerationProfile)) * 8.0f / 100.0f;
    if (game->playerAssistScale > 1.0f)
        game->actors[game->playerSlot]->triggerMask |= 0x10000;
    return 1;

}

}
}

void SCN_Enqueue_VFGI(ScenarioContext *context, void *params) {
    const uint32_t *const arguments = ((const uint32_t *)(params));
    const int8_t result = ((int8_t)(EnqueueVFGI(((uint8_t)(arguments[0])), ((uint8_t)(arguments[1])), SHEN_DC_BITS_FLOAT(arguments[2]), ((uint8_t)(arguments[3])), arguments[4])));

    context->stack->accumulator = ((uint32_t)(((int32_t)(result))));
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/vf_setup_dc.h"
#include "s1/task/vfcl_dc.h"
#include "s1/task/btpk_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/player_control_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/cloth_model_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/model_loader_dc.h"
#include <string.h>
#define vfInitAnimTypeLUT vfInitAnimTypeLUTForGame

uint8_t g_prevHelpIconFlag;
uint32_t g_mfbtCurrentDefeatedEnemies;
uint32_t g_70mbBestTimesTicks[5];
uint8_t g_vfMoveAnimTypeLut[3][20];

void vfm_Callback_FightTaskEntry_Callback(TaskData *data);
void vfg_Callback_GameInfoEntry(TaskData *data);
void vfInitReactTable(VFMAData *game);
void vfInitAnimTypeLUT(VFMAData *game);
void vfSetupAreaMaskTable();
void MFBT_ResetSurfaceIds();
void MFBT_Init();
void LCDM_ClearFightText();
void vfReplacePlayerModelForBattle(VFMAData *game);

void vfReplacePlayerModelForBattle(VFMAData *game) {
    PackModel *model;
    MHND_Disable(game->playerCharacter);
    CLMD_RestoreVertexBindings(game->playerCharacter);
    game->playerCharacter->model = g_vfBattlePlayerHierarchy;
    model = IMGM_GetSelectedModel(game->playerCharacter);
    g_vfPlayerModelRestoreState = 0;
    if (model && model->model) {
        Mt5Object *const hierarchy = ((Mt5Object *)(model->model));
        g_vfPlayerModelRestoreState = ((uintptr_t)(hierarchy->transform));
        hierarchy->transform = ((Matrix4x4 *)(SHEN_NAME4('B', 'Y', 'R', 'L')));
    }
    CLMD_Flag(game->playerCharacter);
}

VFMAData *vfQueueStartGameMain();

void vfMonitorDrawMode(VFMAData *game);

void vfResetFightSound(VFMAData *game) {
    uint8_t index;
    game->soundFlag = 0;
    game->soundFrames = 0;
    game->soundResetTimer = 0;
    game->soundTimer = 0;
    for (index = 0; index < 6; ++index) {
        game->soundSlotOrder[index] = 0;
        game->soundSlots[index] = 0;
        game->soundSlotState[index] = 0;
        if (game->characters[index])
            *((int8_t *)(&game->actors[index]->slot->slotIndex)) = -1;
    }
}

void vfUpdateSoundTimers(VFMAData *game) {
    if (game->soundTimer > 0)
        --game->soundTimer;
    if (game->soundResetTimer > 0)
        --game->soundResetTimer;
}

void vfmaUpdateEnemyPriority(VFMAData *game) {
    const FightingMotionWork *actor;
    uint8_t slots[6];
    float distances[6];
    uint8_t index;
    uint8_t selected;
    uint8_t slot;
    float distance;
    uint8_t count;
    uint8_t rank;
    const uint8_t *cursor;
    int8_t value;
    static constexpr uint8_t kEngagementGroups[16] = {3, 3, 2, 2, 3, 1, 2, 3, 2, 1, 2, 1, 1, 1, 1, 0};
    game->remainingEnemies = ((uint8_t)(g_pFightStage->activeFightersByTeam[1] + g_pFightStage->readyEnemySlots[1] + g_pFightStage->teamRespawnTimer[1]));
    if (game->playerSlot == -1) {
        for (index = 0; index < 6; ++index)
            game->enemyRanks[index] = 1;
        return;
    }
    actor = game->actors[game->playerSlot];
    for (index = 0; index < 6; ++index) {
        game->enemyRanks[index] = 0;
        slots[index] = index;
        if (!game->characters[index])
            distances[index] = 9999.9f;
        else if (index == game->playerSlot)
            distances[index] = 9998.9f;
        else if (index == game->primaryTargetSlot)
            distances[index] = 0.1f;
        else if (index == actor->targetSlotIndex)
            distances[index] = 0.19999999f;
        else
            distances[index] = actor->u6.contactPoints[index];
    }
    for (selected = 0; selected < 6; ++selected) {
        for (index = selected + 1; index < 6; ++index) {
            if (distances[selected] > distances[index]) {
                distance = distances[selected];
                distances[selected] = distances[index];
                distances[index] = distance;
                slot = slots[selected];
                slots[selected] = slots[index];
                slots[index] = slot;
            }
        }
    }
    if (game->comboTimer > 0)
        count = 0;
    else if (!game->remainingEnemies)
        count = kEngagementGroups[0];
    else
        count = kEngagementGroups[game->remainingEnemies / 5];
    game->engagedEnemies = ((int8_t)(count));
    cursor = slots;
    value = 1;
    for (rank = 0; rank < count; ++rank)
        game->enemyRanks[*cursor++] = value++;
}

#endif
