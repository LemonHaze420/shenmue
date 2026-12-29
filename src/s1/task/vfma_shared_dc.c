#include "common/types_dc.h"
#include "shenmue_dc.h"
#define FLOAT_BITS(t, x) (*((const t *)(&(x))))

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/vfma_base_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/vf_setup_dc.h"
#include "s1/task/vf_stage_utils_dc.h"
#include "s1/task/scen/arguments_dc.h"
#if SHENMUE_IS_S1
#include "s1/player_stats_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/task/effe_instances_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/cloth_model_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_image_dc.h"
#include "common/math_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/came_dc.h"
#include <string.h>
#include <mathf.h>
#include "s1/task/ctrl_dc.h"
#include "s1/player_control_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/motion_dc.h"
#include "s1/input_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/film_dc.h"
#include "s1/ui_help_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/btpk_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/initialization_dc.h"
#include "platform/dc/sdk_dc.h"
#endif

#if SHENMUE_IS_S1
int16_t g_lcdmScoreBlinkTimer = 0;
uint8_t g_lcdmScoreBlinkPhase = 0;
int32_t g_vfLcdmEndShown = 0;
uint8_t g_b70MBState = 0;
extern uint8_t g_prevHelpIconFlag;
extern uint32_t g_mfbtCurrentDefeatedEnemies;
void vfUpdateRenderOpacityForAll(VFMAData *game);
void vfUpdateSoundTimers(VFMAData *game);
void vfUpdateEnemySlotFormationAndYaw(VFMAData *game);
void vfmaUpdateActorTriggerFlags(VFMAData *game);
void vfmaAccumulatePlayerCombatStats(VFMAData *game);
void vfMonitorDrawMode(VFMAData *game);

void vfFadeFightEffects();

void vfmaRecycleDefeatedEnemySlots(VFMAData *game);
void vfUpdateContactEffectorHeightConstraints_Callback(MotionInformationWork *motion, void *user);

bool vfTransitionEnemySlotToCooldown(VFMAData *game, VFEnemySlot *slot);

void vfActivateBlockedFormations(VFMAData *game, VFEnemySlot *slot);

void vfmaUpdateActorTriggerFlags(VFMAData *game) {
    uint8_t index;
#if MATCHING
    volatile uint8_t slot = 0;
#endif
    FightingMotionWork *actor;
    uint32_t mask;
    for (index = 0; index < 6; ++index) {
        if (game->characters[index]) {
            actor = game->actors[index];
            mask = actor->triggerMask;
            if ((mask & 0x10U) != 0 && (int8_t)actor->fighterRankId != -1)
                actor->triggerState |= 0x10U;
            if ((mask & 0x4U) != 0 && (int8_t)actor->fighterRankId == (int16_t)actor->requiredFighterRank)
                actor->triggerState |= 0x4U;
            if ((mask & 0x40U) != 0 && (actor->hitStateFlags2 & 0x2000U) != 0)
                actor->triggerState |= 0x40U;
            if ((mask & 0x80U) != 0 && (actor->hitStateFlags2 & 0x4000U) != 0)
                actor->triggerState |= 0x80U;
            if ((mask & 0x100U) != 0 && actor->cameraActiveCounterFrames == actor->cameraActiveTriggerFrames) {
                actor->triggerState |= 0x100U;
                actor->cameraActiveCounterFrames = 0;
            }
            if ((mask & 0x200U) != 0 && actor->cameraIdleCounterFrames == actor->cameraIdleTriggerFrames) {
                actor->triggerState |= 0x200U;
                actor->cameraIdleCounterFrames = 0;
            }
        }
#if MATCHING
        ++slot;
#endif
    }
}

void vfUpdateFormationSlotFromNearestAnchor(VFFormationGroup *formation, float x, float z);

void vfmaWarpEntityToFormationAnchor(VFMAData *game, VFEnemySlot *slot, VFFormationGroup *formation);

struct AggroReaction {
    uint8_t enemies;
    uint8_t retained01;
    uint16_t first;
    uint16_t second;
};

void vfHandleAggroStateChange(VFMAData *game, VFEnemySlot *slot, VFFormationGroup *formation);

void vfUpdateFormationGroupRenderOpacity(VFEnemySlot *slot);

extern uint32_t g_70mbBestTimesTicks[5];

#pragma inline(vfmaAddSaturated16)
static uint32_t vfmaAddSaturated16(uint32_t total) {
    if (total > 0xffffU)
        return 0xffffU;
    return (uint16_t)total;
}

void vfFreeFighterSlotData(void *data);
void vfFreeFighterWork(void *data);
void vfFreeFightStage();
void vfFreeEnemySlots();
void vfFreeFormations();
void vfFreeAnchors();
void vfFreeFighterStyles();

#endif

void Script_vfSetup(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC)
    const uint32_t *params = (const uint32_t *)rawParams;
    SCEN_WriteAccumulatorWord(context, (int8_t)shenStartFGST(params[0], params[1], params[2], params[3], params[4]));
#else
    const int8_t result = ((int8_t)(shenStartFGST(((uint8_t)(((const uint32_t *)(rawParams))[1])), ((uint8_t)(((const uint32_t *)(rawParams))[2])), ((int8_t)(((const uint32_t *)(rawParams))[3])), ((uint8_t)(((const uint32_t *)(rawParams))[4])))));
    context->stack->accumulator = ((int32_t)(result));
#endif
#else
    vfInitializeStage();
#endif
}

#if SHENMUE_IS_S1
void vfSetHpRegenProfile(uint8_t profile);
void vfRecordHpRegenProfile(uint8_t index);
uint8_t vfGetActiveHpRegenProfile();
#endif

void Script_vfUtils(ScenarioContext *context, void *rawParams) {
    Character *blocked;
    uintptr_t command;
#if SHENMUE_IS_S1
    int32_t animation;
#else
    int16_t animation;
#endif
    int16_t yaw;
    int8_t hpPoolMode;
    uint8_t team;
    uint16_t hp;
    uint8_t style;
    float x;
    float y;
    float z;
    const VFStageSetupParameters *const params = *((const VFStageSetupParameters **)(rawParams));
#if MATCHING
    (void)&style;
    (void)&hp;
    (void)&team;
    (void)&hpPoolMode;
    (void)&yaw;
#endif
    command = params->command;

#if SHENMUE_IS_S1
    switch (params->command) {
    case 0xffffffffU:
        animation = params->animation;
        yaw = ((int16_t)(params->yaw));
        x = params->position.x;
        y = params->position.y;
        z = params->position.z;
        break;
    case 0xfffffffcU:
        x = params->position.x;
        z = params->position.z;
        break;
    case 0xfffffffeU:
        x = params->position.x;
        y = params->position.y;
        z = params->position.z;
        break;
    case 0xfffffff9U:
        vfSetHpRegenProfile(((uint8_t)(params->style)));
        SCEN_WriteAccumulatorWord(context, 1);
        return;
    case 0xfffffffaU:
        vfRecordHpRegenProfile(((uint8_t)(params->style)));
        SCEN_WriteAccumulatorWord(context, 1);
        return;
    case 0xfffffffbU:
        vfLoadFighterStyle(((uint8_t)(params->style)));
        SCEN_WriteAccumulatorWord(context, 1);
        return;
    default:
        command = ((uintptr_t)(SCEN_FindCharacterByFunctionId(context, params->command)));
        animation = x = y = z = 0.0f;
        break;
    }
#else
    switch (command) {
    case 0xfffffffcU:
        x = params->position.x;
        z = params->position.z;
        break;
    case 0xffffffffU:
        animation = ((int16_t)(params->animation));
        yaw = ((int16_t)(params->yaw));
        SHEN_ATTR(fallthrough);
    case 0xfffffffeU:
        x = params->position.x;
        y = params->position.y;
        z = params->position.z;
        break;
    case 0xfffffffbU:
        break;
    default:
        command = ((uintptr_t)(SCEN_FindCharacterByFunctionId(context, params->command)));
        z = 0.0f;
        animation = z;
        x = z;
        y = z;
        break;
    }
#endif
    if (!params->blockedCharacter)
        blocked = nullptr;
    else
        blocked = SCEN_FindCharacterByFunctionId(context, params->blockedCharacter);
    hpPoolMode = ((int8_t)(params->hpPoolMode));
    team = ((uint8_t)(params->team));
    hp = ((uint16_t)(params->hp));
    style = ((uint8_t)(params->style));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(((int32_t)(((int8_t)(vfStageSetupUtil(command, blocked, hpPoolMode, team, hp, style, animation, yaw, x, y, z))))))));
}

#if SHENMUE_IS_S1
void Script_vfConfigureFormationGroup(ScenarioContext *context, void *rawParams) {
    Character *character;
    int8_t mode;
    uint32_t flags;
    uint32_t value;

    if (*((const uint32_t *)(rawParams)) != 0xffffffffU)
        character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    else
        character = ((Character *)(0xffffffffU));
    mode = ((const int8_t *)(rawParams))[4];
    flags = ((const uint32_t *)(rawParams))[2];
    value = ((const uint32_t *)(rawParams))[3];
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(((int32_t)(((int8_t)(vfConfigureFormationGroup(character, mode, flags, value))))))));
}
#else
void Script_vfConfigureFormationGroup(ScenarioContext *context, void *rawParams) {
    int8_t result;
    Character *const character = *((const uint32_t *)(rawParams)) == 0xffffffffU ? ((Character *)(0xffffffffU)) : SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    result = ((int8_t)(vfConfigureFormationGroup(character, ((int8_t)(((const uint32_t *)(rawParams))[1])), ((const uint32_t *)(rawParams))[2], ((const uint32_t *)(rawParams))[3])));
    context->stack->accumulator = ((uint32_t)(((int32_t)(result))));
}
#endif

#if SHENMUE_IS_S1

void Script_vfStartFight(ScenarioContext *context, void *rawParams) {
    const uint8_t startSlot = ((uint8_t)(*((const uint32_t *)(rawParams))));
    const uint8_t maximumEnemies = ((const uint8_t *)(rawParams))[4];
    const float knockbackAmount = BITS_TO_FLOAT(((const uint32_t *)(rawParams))[2]);
    const uint8_t battleType = ((uint8_t)(((const uint32_t *)(rawParams))[3]));
    const uint32_t guardEffectSeconds = ((const uint32_t *)(rawParams))[4];

    SCEN_WriteAccumulatorWord(context, ((uint32_t)(((int32_t)(((int8_t)(EnqueueVFGI(startSlot, maximumEnemies, knockbackAmount, battleType, guardEffectSeconds))))))));
}

#endif

void Script_GetFightingStats(ScenarioContext *context, void *rawParams) {
    const uint8_t mode = ((const uint8_t *)(rawParams))[4];
#if SHENMUE_IS_S1
    switch (mode) {
    case 0:
        SCEN_WriteAccumulatorWord(context, shenQueryFightTaskOrRegistryValue(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)))));
        return;
    case 1:
        SCEN_WriteAccumulatorWord(context, ((int32_t)(((int8_t)(g_vfHitObjectHandled)))));
        return;
    case 2:
        SCEN_WriteAccumulatorWord(context, shenQueryFightTaskOrRegistryValue(((Character *)(*((const uint32_t *)(rawParams))))));
        return;
    case 3:
        SCEN_WriteAccumulatorWord(context, shenQueryFightTaskOrRegistryValue(((Character *)(*((const uint32_t *)(rawParams))))));
        return;
    case 4:
        SCEN_WriteAccumulatorFloat(context, vfGetCharacterHealthRatio(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)))));
        return;
    case 5:
        SCEN_WriteAccumulatorWord(context, vfGetActiveHpRegenProfile());
        return;
    case 6:
        FREE_70MB();
        return;
    default:
        return;
    }
#else
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    int8_t result;
    switch (mode) {
    case 0:
        result = shenQueryFightTaskOrRegistryValue(character);
        break;
    case 1:
        result = ((int8_t)(g_vfHitObjectHandled));
        break;
    default:
        return;
    }
    context->stack->accumulator = ((uint32_t)(((int32_t)(result))));
#endif
}

void Script_vfToggleBattleState(ScenarioContext *unused0, void *rawParams) {
    VFMA_ToggleBattleState(((int8_t)(*((const uint32_t *)(rawParams)))));
}

void Script_FGTM_Utils(ScenarioContext *context, void *rawParams) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(((int8_t)(vfActivateCharacter(character))))));
}

void Script_vfStageAssignRingBoundary(ScenarioContext *unused0, void *rawParams) {
    vfSetRingBoundary(((const Vector3 *)(*((const uint32_t *)(rawParams)))), BITS_TO_FLOAT(((const uint32_t *)(rawParams))[1]));
}

void Script_vfTransitionToInactive(ScenarioContext *context, void *rawParams) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(((int8_t)(vfTransitionToInactive(character))))));
}

void Script_vfSetupAreaMasks(ScenarioContext *context, void *rawParams) {
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(((int8_t)(vfSetAreaMask(((uint8_t)(*((const uint32_t *)(rawParams)))), ((const VFAreaMask *)(((const uint32_t *)(rawParams))[1]))))))));
}

void Script_vfStageObjectUtils(ScenarioContext *context, void *rawParams) {
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    switch (params[0]) {
    case 0:
        vfSetStageAnimationIndex(((VFStageIndex)(params[1])), ((int8_t)(params[2])));
        break;
    case 1:
#if SHENMUE_IS_DEMO
        vfSetupVOBJFromDYNA(((VFStageIndex)(params[1])), ((const shen_name *)(params[2])), ((int32_t)(params[3])), ((const int32_t *)(params[4])), params[5], ((int32_t)(params[6])),
            params[7], params[8]);
#else
        vfSetupVOBJFromDYNA(((VFStageIndex)(params[1])), ((const shen_name *)(params[2])), ((int32_t)(params[3])), ((const int16_t *)(params[4])), params[5], ((int32_t)(params[6])),
            params[7], params[8]);
#endif
        break;
    case 2: {
        VFStageObjectShape shape;
        shape.type = params[3];
        switch (shape.type) {
        case 1:
            shape.values[0] = BITS_TO_FLOAT(params[4]);
            shape.values[1] = BITS_TO_FLOAT(params[5]);
            shape.values[2] = BITS_TO_FLOAT(params[6]);
            shape.values[3] = BITS_TO_FLOAT(params[7]);
            break;
        case 2:
            shape.values[0] = BITS_TO_FLOAT(params[4]);
            shape.values[1] = BITS_TO_FLOAT(params[5]);
            shape.values[2] = BITS_TO_FLOAT(params[6]);
            shape.values[3] = BITS_TO_FLOAT(params[7]);
            shape.values[4] = BITS_TO_FLOAT(params[8]);
            shape.values[5] = BITS_TO_FLOAT(params[9]);
            break;
        }
        vfAddStageObjectShape(((VFStageIndex)(params[1])), params[2], &shape);
        break;
    }
    case 3:
        vfSetStageObjectReaction(((VFStageIndex)(params[1])), ((int8_t)(params[2])), ((int8_t)(params[3])), ((int16_t)(params[4])), ((int32_t)(params[5])));
        break;
    case 4:
#if SHENMUE_IS_S1
        vfSetStageObjectResponse(((VFStageIndex)(params[1])), ((int32_t)(params[2])), params[3], ((int32_t)(params[4])), ((int32_t)(params[5])), params[6],
            BITS_TO_FLOAT(params[7]), BITS_TO_FLOAT(params[8]));
#else
        vfSetStageObjectResponse(((VFStageIndex)(params[1])), ((int32_t)(params[2])), params[3], ((int32_t)(params[4])), ((int32_t)(params[5])), u32AsFloat((uint32_t)(params[6])),
            u32AsFloat((uint32_t)(params[7])));
#endif
        break;
    case 5:
        vfSetStageObjectAttachment(((VFStageIndex)(params[1])), ((int8_t)(params[2])), ((const Vector3 *)(params[3])), ((const Vector3i *)(params[4])));
        break;
    case 20:
        vfSetStageAnimationFlags(((VFStageIndex)(params[1])), params[2]);
        break;
    case 7:
        vfCreateStageObject(((VFStageIndex)(params[1])), SCEN_FindCharacterByFunctionId(context, params[2]), ((int32_t)(params[3])));
        break;
    case 8:
        vfAssignStageObjectByChara(((VFStageIndex)(params[1])), SCEN_FindCharacterByFunctionId(context, params[2]), params[3]);
        break;
    case 9:
        vfSetStageObjectPosition(((VFStageIndex)(params[1])), BITS_TO_FLOAT(params[2]), BITS_TO_FLOAT(params[3]), BITS_TO_FLOAT(params[4]));
        break;
    case 10:
        vfSetStageObjectRotation(((VFStageIndex)(params[1])), params[2], params[3], params[4]);
        break;
    case 11:
        vfSetStageObjectFlags(((VFStageIndex)(params[1])), params[2]);
        break;
    case 12:
        vfSetStageObjectControlFlags(((VFStageIndex)(params[1])), params[2]);
        break;
    case 13:
        vfUpdateAdvanceAllStageObjects();
        break;
    case 14:
        vfSetStageObjectHit(((VFStageIndex)(params[1])), SCEN_FindCharacterByFunctionId(context, params[2]));
        break;
    case 15:
        vfSetStageObjectVelocity(((VFStageIndex)(params[1])), BITS_TO_FLOAT(params[2]), BITS_TO_FLOAT(params[3]), BITS_TO_FLOAT(params[4]));
        break;
    case 16: {
#if SHENMUE_IS_DEMO
        uint32_t result;
        if (params[2] == 0)
            result = vfStageObjectHasCharacterContact(((VFStageIndex)(params[1])), SCEN_FindCharacterByFunctionId(context, params[3]));
        else if (params[2] == 1U)
            result = vfStageObjectHasSlotContact(((VFStageIndex)(params[1])), ((int32_t)(params[3])));
        else
            result = 0;
        context->stack->accumulator = result ? 0xffffffffU : 0;
#endif
        break;
    }
    case 17:
        g_vfStageControlFlags = params[1];
        break;
    default:
        break;
    }
}

#if SHENMUE_IS_S1

#if SHENMUE_IS_S1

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
    g_pFightStage->cooldownByTeam[0] = g_pFightStage->cooldownByTeam[1] = 0;
    g_pFightStage->inactiveByTeam[0] = g_pFightStage->inactiveByTeam[1] = 0;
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

#endif

void vfFreeFightStage() {
    HLib_DisableTokenCheck(g_pFightStage);
    HLib_FreeTaskDataDefault(((TaskData *)(g_pFightStage)));
    g_pFightStage = nullptr;
}

void vfFreeEnemySlots() {
    uint8_t index;
    for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
        if (g_pFightStage->enemySlots[index].character) {
            FightingMotionWork *const actor = g_pFightStage->enemySlots[index].fighter;
            vfFreeFighterSlotData(actor->slot);
            vfFreeFighterWork(actor);
        }
    }
    HLib_DisableTokenCheck(g_pFightStage->enemySlots);
    HLib_FreeTaskDataDefault(((TaskData *)(g_pFightStage->enemySlots)));
    g_pFightStage->enemySlots = nullptr;
}

void vfFreeFormations() {
    HLib_DisableTokenCheck(g_pFightStage->formations);
    HLib_FreeTaskDataDefault(((TaskData *)(g_pFightStage->formations)));
    g_pFightStage->formations = nullptr;
}

void vfFreeAnchors() {
    HLib_DisableTokenCheck(g_pFightStage->anchors);
    HLib_FreeTaskDataDefault(((TaskData *)(g_pFightStage->anchors)));
    g_pFightStage->anchors = nullptr;
}

void vfFreeFighterStyles() {
    uint8_t index;
    for (index = 0; index < 64; ++index) {
        if (g_pFightStage->styles[index])
            HLib_FreeTaskDataDefault(((TaskData *)(g_pFightStage->styles[index])));
    }
}

void vfFadeFightEffects() {
    uint8_t index;
    for (index = 0; index < 5; ++index) {
        if (g_vfFightEffectFades[index].instance != -1) {
            g_vfFightEffectFades[index].opacity -= 0.024999999f;
            if (g_vfFightEffectFades[index].opacity < 0.0f)
                g_vfFightEffectFades[index].opacity = 0.0f;
            --g_vfFightEffectFades[index].frames;
            if (((int16_t)(g_vfFightEffectFades[index].frames)) == 0) {
                --g_vfFightGroundEffectCount;
                g_vfFightEffectFades[index].instance = -1;
            } else {
                EFFE_SetInstanceSpawnProbability(0, ((uint8_t)(g_vfFightEffectFades[index].instance)), g_vfFightEffectFades[index].opacity);
            }
        }
    }
}

void vfUpdateEnemySlotFormationAndYaw(VFMAData *game) {
    uint8_t index;
    for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
        VFFormationGroup *formation;
        VFEnemySlot *slot = &(g_pFightStage->enemySlots[index]);
        if (!slot->character || !slot->wave || slot->state != 1)
            continue;
        CHAR_GetPosition(slot->character, &slot->position);
        formation = slot->wave;
        switch (formation->contactType) {
        case 0:
            vfmaWarpEntityToFormationAnchor(game, &(*slot), formation);
            break;
        case 1:
        case 2:
            break;
        case 3:
        case 4:
        case 5:
            vfHandleAggroStateChange(game, &(*slot), formation);
            break;
        }
        vfUpdateFormationGroupRenderOpacity(&(*slot));
        slot->accumulatedYaw = ((int16_t)(charaGetWorldYaw(slot->character)));
    }
}

void vfUpdateFormationGroupRenderOpacity(VFEnemySlot *slot) {
    float alpha;
    if (slot->unknown0b0 >= 1.0f)
        return;
    alpha = slot->unknown0b0 + 0.03f;
    if (alpha > 1.0f) {
        CPAM_SetEnabled(slot->character, 1);
        alpha = 1.0f;
    }
    slot->unknown0b0 = alpha;
    CHAR_SetRenderOpacity(slot->character, alpha < 0.0f ? 0.0f : alpha);
}

#if defined(SHENMUE_S1_SHC)
bool vfCanWarpBetweenQuadrants(int8_t first, int8_t second);
#else
bool VFAreaCanReachQuadrant(int8_t facingQuadrant, int8_t quadrant);
#endif

void vfmaWarpEntityToFormationAnchor(VFMAData *game, VFEnemySlot *slot, VFFormationGroup *formation) {
    FightingMotionWork *player;
    int8_t resolved;
    if (game->playerSlot == -1 || !(formation->selectFlags & 0x80U))
        return;
    resolved = vfStageResolveQuadrantForPointXZ(slot->position.x, slot->position.z, slot->quadrant);
    player = game->actors[game->playerSlot];
#if defined(SHENMUE_S1_SHC)
    if ((uint8_t)vfCanWarpBetweenQuadrants((int8_t)player->cachedQuadrant, resolved) != 1)
#else
    if (((uint8_t)(VFAreaCanReachQuadrant(((int8_t)(player->cachedQuadrant)), resolved))) != 1)
#endif
        return;
    vfUpdateFormationSlotFromNearestAnchor(formation, player->position.x, player->position.z);
    CHAR_SetWorldPosition(formation->character, &formation->spawnPosition);
    slot->position.x = formation->spawnPosition.x;
    slot->position.z = formation->spawnPosition.z;
    CHAR_SetWorldYaw(formation->character, ArcTan2Fixed(formation->spawnPosition.x - player->position.x, formation->spawnPosition.z - player->position.z));
    slot->shouldSetPosition = 0;
    slot->unknown0b0 = 0.0f;
    CHAR_SetRenderOpacity(slot->character, slot->unknown0b0);
    CPAM_SetEnabled(slot->character, 1);
}

void vfHandleAggroStateChange(VFMAData *game, VFEnemySlot *slot, VFFormationGroup *formation) {
    static const AggroReaction reactions[3] = {{5, 0, 0x997, 0x9bd}, {31, 0, 0x8f3, 0x95b}, {51, 0, 0x9dc, 0x9dd}};
    const MotionInformationWork *motion;
    uint8_t reaction;
    const AggroReaction *entry;
    if (!game->playerCharacter)
        return;

    if (formation->fightStyle == 33)
        reaction = 0;
    if (formation->fightStyle == 17)
        reaction = 1;
    if (formation->fightStyle == 13)
        reaction = 2;
    entry = &(reactions[reaction]);
    switch (formation->scriptParameter) {
    case 0:
        if (game->remainingEnemies >= entry->enemies)
            return;
        if (game->actors[game->playerSlot]->currentHp <= 0)
            return;
        if (game->actors[game->playerSlot]->moveFlags & 0x20U)
            return;
        vfUpdateDefaultReactionAnim_s1(slot, entry->first);
        ++formation->scriptParameter;
        if (reaction == 0)
            game->flags |= 5U;
        else
            game->flags |= 1U;
        if (reaction == 2)
            CHAR_SetMotionFlags(slot->character, 3, 1);
        g_motionSoundEnabled = 0;
        break;
    case 1:
        motion = ((MotionInformationWork *)(slot->motion));
        if (motion->frameTimer < motion->frameEnd)
            return;
        vfUpdateDefaultReactionAnim_s1(slot, entry->second);
        ++formation->scriptParameter;
        break;
    case 2:
        motion = ((MotionInformationWork *)(slot->motion));
        if (motion->frameTimer < motion->frameEnd)
            return;
        formation->contactType = 0;
        vfActivateCharacter(slot->character);
        game->flags &= ~1U;
        g_motionSoundEnabled = 1;
        break;
    }
}

void vfmaAccumulatePlayerCombatStats(VFMAData *game) {
    PlayerStatsPages *stats;
    g_vfRuntimeAccumFightTicks += game->runtimeTicks;
    stats = &(g_playerStats.pages);
    switch (game->battleType) {
    case 2:
    case 4:
        return;
    case 5: {
        int32_t defeated;
        uint32_t time;
        uint8_t index;
        if (game->flags & 0x200U)
            return;
        defeated = ((uint16_t)(game->defeatedEnemies));
        if (defeated)
            stats->totalDefeated70MB = vfmaAddSaturated16(stats->totalDefeated70MB + defeated);
        stats->attemptCount70MB = vfmaAddSaturated16(stats->attemptCount70MB + 1);
        time = *(uint32_t *)&stats->u3.timeAccum70MB[0] + g_vfRuntimeAccumFightTicks;
        *(uint32_t *)&stats->u3.timeAccum70MB[0] = time > 1080000000U ? 1080000000U : time;
        for (index = 0; index < 5; ++index) {
            if (index == 0) {
                if (((uint32_t *)(stats->save70MBSamples))[0] <= 100) {
                    if (shenQueryFightTaskOrRegistryValue(game->playerCharacter) != 3) {
                        if (defeated > ((uint32_t *)(stats->save70MBSamples))[0])
                            ((uint32_t *)(stats->save70MBSamples))[0] = defeated;
                    } else {
                        ((uint32_t *)(stats->save70MBSamples))[0] = g_70mbBestTimesTicks[0];
                        stats->stateTick70MB = game->runtimeTicks;
                    }
                } else {
                    ((uint32_t *)(stats->save70MBSamples))[0] = g_70mbBestTimesTicks[0];
                }
            } else {
                ((uint32_t *)(stats->save70MBSamples))[index] = g_70mbBestTimesTicks[index];
            }
        }
        if (((uint32_t *)(stats->save70MBSamples))[0] > 100 && shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 3 &&
            game->runtimeTicks < stats->stateTick70MB)
            stats->stateTick70MB = game->runtimeTicks;
        break;
    }
    default: {
        uint8_t index;
        uint16_t defeated;
        uint16_t count;
        for (index = 0; index < 128; ++index) {
            if (index != 81 && index != 82 && index != 83) {
                count = ((uint16_t)(game->skillTable[index]));
                if (count)
                    stats->playerCombatContactCounts[index] = vfmaAddSaturated16(stats->playerCombatContactCounts[index] + count);
                count = ((uint16_t)(game->runtimeSkills[index]));
                if (count)
                    stats->playerCombatConfirmedHitCounts[index] = vfmaAddSaturated16(stats->playerCombatConfirmedHitCounts[index] + count);
            }
        }
        defeated = ((uint16_t)(game->defeatedEnemies - ((int8_t)(game->previousDefeatedEnemies))));
        if (defeated)
            stats->totalDefeatsDeltaAccum = vfmaAddSaturated16(stats->totalDefeatsDeltaAccum + defeated);
    }
    }
}

void vfRecordHpRegenProfile(uint8_t index) {
    PlayerStatsPages *const stats = &(g_playerStats.pages);
    stats->vfHpRegenProfiles[index] = g_playerStats.vfHpRegenerationProfile;
    if (!stats->vfBestFightTicks[index] || g_vfRuntimeAccumFightTicks < stats->vfBestFightTicks[index])
        stats->vfBestFightTicks[index] = g_vfRuntimeAccumFightTicks;
    ApplyMoveUsageSkillProgression(CommitProgress | EaseProgress);
}

void vfSetHpRegenProfile(uint8_t profile) {
    g_defaultHpRegenProfile = profile;
    g_activeHpRegenProfile = profile;
    g_playerStats.vfHpRegenerationProfile = profile;
}

uint8_t vfGetActiveHpRegenProfile() {
    return g_activeHpRegenProfile;
}

#if SHENMUE_IS_S1
void VF_NoOp_10() {
}
#endif

#endif

void SCN_GetIsFighting(ScenarioContext *context, void *unused1) {
    context->stack->accumulator = ((uint32_t)(((int32_t)(((int8_t)(VFMA_GetFightState()))))));
}

#if SHENMUE_IS_DEMO

FightingMotionWorkPrefix *FGTM_GetWork(Character *character) {
    return ((FightingMotionWorkPrefix *)(GetHeapMemoryForMODL(character, COMPONENT_FGTM)));
}

#endif

#endif
