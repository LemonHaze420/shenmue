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
void vfUpdateWorldTransformAndFacingAngle(FightingMotionWork *actor);
void vfUpdateMain(FightingMotionWork *actor);
void vfmaUpdateNextReaction(FightingMotionWork *actor);
void vfResolvePairInteraction(FightingMotionWork *actor);
void vfUpdatePoseWithSfx(FightingMotionWork *actor);
void vfApplyYawRecursive(FightingMotionWork *actor);

int16_t g_lcdmScoreBlinkTimer = 0;
uint8_t g_lcdmScoreBlinkPhase = 0;
int32_t g_vfLcdmEndShown = 0;
uint8_t g_b70MBState = 0;
extern uint8_t g_prevHelpIconFlag;
extern uint32_t g_mfbtCurrentDefeatedEnemies;
void vfUpdateRenderOpacityForAll(VFMAData *game);
void MFBT_ReleaseResources();
void MFBT_DrawFightResultTransition(void *parameter);
void vfUpdateInputTimers(VFMAData *game);
void vfUpdateSoundTimers(VFMAData *game);
void vfUpdateDefeatAndRecycleSlotsOnDownedActors(VFMAData *game);
void vfUpdateEnemySlotFormationAndYaw(VFMAData *game);
void vfUpdateAliveCounters(VFMAData *game);
void vfSetupRefb(VFMAData *game);
void vfmaUpdateActorTriggerFlags(VFMAData *game);
void vfmaUpdateEnemyPriority(VFMAData *game);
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

void UpdateFightDrawMode(void *unused0);
void SetFightResultHelp(uint8_t visible, uint8_t frames, int16_t x, int16_t y);

extern uint32_t g_70mbBestTimesTicks[5];

#pragma inline(vfmaAddSaturated16)
static uint32_t vfmaAddSaturated16(uint32_t total) {
    if (total > 0xffffU)
        return 0xffffU;
    return (uint16_t)total;
}

void vfFreeStageObjects();

void vfUpdateUI(VFMAData *game);

void vfTransitionUnteamedEnemySlotsToInactive(VFMAData *game);
void MFBT_ReleaseTextSurfaces();

void EnablePalPresentationOverride();
void ClearPalPresentationOverride();
void vfRequestBattlePackActivation(VFMAData *game);
void vfDeactivateEnemySlots(VFMAData *game);
void vfReleaseFightGroundEffects();
void vfFreeFighterSlotData(void *data);
void vfFreeFighterWork(void *data);
void vfFreeAreaMasks();
Matrix4x4 *IMGM_SetSelectedModelTransform(Character *character, Matrix4x4 *transform);
void CLMD_RequestRebind(Character *character);
void vfFreeFightStage();
void vfFreeEnemySlots();
void vfFreeFormations();
void vfFreeAnchors();
void vfFreeFighterStyles();

#endif

void Script_vfSetup(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_S1
    const int8_t result = ((int8_t)(shenStartFGST(((uint8_t)(((const uint32_t *)(rawParams))[1])), ((uint8_t)(((const uint32_t *)(rawParams))[2])), ((int8_t)(((const uint32_t *)(rawParams))[3])), ((uint8_t)(((const uint32_t *)(rawParams))[4])))));
    context->stack->accumulator = ((int32_t)(result));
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
    switch (command) {
    case 0xffffffffU:
        yaw = ((int16_t)(params->yaw));
        animation = params->animation;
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

void vfm_Callback_FightTaskEntry_Callback(VFMAData *game) {
    uint8_t index;
    uint8_t subIndex;
    uint8_t rank;
    uint8_t results[2];
    int8_t playerSlot;
    uint16_t animation;
    int32_t result;
    FightingMotionWork *actor;
    Task *film;
    VFFormationGroup *formation;
    VFEnemySlot *slot;
    Vector3 scratch;
    MotionInformationWork *motion;
    int32_t stat;
    float health;
    FightingMotionWork *fighter;
    static void (*const callbacks[7])(FightingMotionWork *) = {
        vfUpdateWorldTransformAndFacingAngle, vfUpdateMain, vfmaUpdateNextReaction, vfResolvePairInteraction, vfUpdatePoseWithSfx, vfApplyYawRecursive, nullptr};
    for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
        slot = &(g_pFightStage->enemySlots[index]);
        if (slot->character)
            slot->isRunning &= ~1U;
    }
    for (index = 0; index < 6; ++index) {
        if (game->characters[index])
            game->actors[index]->triggerState &= ~0xf00U;
    }
    game->extraValue = 0;
    if (game->state < 4) {
        for (subIndex = 0; callbacks[subIndex]; ++subIndex) {
            for (index = 0; index < 6; ++index) {
                if (game->characters[index])
                    callbacks[subIndex](game->actors[index]);
            }
        }
    }
    vfUpdateInputTimers(game);
    film = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask;
    switch (game->state) {
    case 0:
        if ((game->u2.savedFilmExtent = FILM_GetExtent(film)) != 0.0f)
            FILM_SetExtent(film, 0, ((int32_t)(game->u2.savedFilmExtent)));
        game->state = 1;
        game->helpIconId = ((uint8_t)(UI_GetDefaultHelp(1)));
        if (game->battleType == 2)
            UI_SetDefaultHelp(55, 0);
        else if (game->helpIconId != 15)
            UI_SetDefaultHelp(20, 0);
        if (g_areaId == SHEN_NAME4('M', 'F', 'B', 'T') && game->battleType != 3 && (g_inputState.slots[3].held & 0xc0U) == 0xc0U) {
            game->gameFlags |= 0x400000U;
            game->flags |= 0x200U;
        }
#if !defined(SHENMUE_TARGET_S1_DC_JP)
        if (((int8_t)(GetVideoMode())) == 'P')
            EnablePalPresentationOverride();
#endif
        SHEN_ATTR(fallthrough);
    case 1:
        game->state = 2;
        vfRequestBattlePackActivation(game);
        SHEN_ATTR(fallthrough);
    case 2:
        InitVFGW_s1();
        if (FILM_GetExtent(film) != 0.0f)
            break;
        for (index = 0; index < 6; ++index) {
            if (game->characters[index])
                vfUpdateGuardLevel_s1(game, index);
        }
        game->state = 3;
        SHEN_ATTR(fallthrough);
    case 3:
        vfUpdateRenderOpacityForAll(game);
        vfUpdateDefeatAndRecycleSlotsOnDownedActors(game);
        vfUpdateEnemySlotFormationAndYaw(game);
        vfTransitionUnteamedEnemySlotsToInactive(game);
        vfUpdateAliveCounters(game);
        SubmitRenderCallback(((RenderCallback)(vfSetupRefb)), game);
        if ((!g_pFightStage->activeFightersByTeam[0] && !g_pFightStage->teamRespawnTimer[0]) ||
            (!g_pFightStage->activeFightersByTeam[1] && !g_pFightStage->teamRespawnTimer[1])) {
            for (index = 0; index < g_pFightStage->enemyCount; ++index) {
                formation = &(g_pFightStage->formations[index]);
                if (formation->character && formation->state == 1) {
                    formation->state = 3;
                    g_vfFightRegistry[formation->slot->registryIndex].slot = 3;
                }
            }
            game->state = 4;
        } else if (!game->guardEffectTimer) {
            if (!g_pFightStage->aliveByTeam[1]) {
                if (!g_pFightStage->aliveByTeam[0]) {
                    results[0] = 4;
                    results[1] = 4;
                } else {
                    results[0] = 3;
                    results[1] = 2;
                }
            } else if (!g_pFightStage->aliveByTeam[0]) {
                results[0] = 2;
                results[1] = 3;
            } else if (g_pFightStage->activeFightersByTeam[0] > g_pFightStage->activeFightersByTeam[1]) {
                results[0] = 6;
                results[1] = 5;
            } else if (g_pFightStage->activeFightersByTeam[0] < g_pFightStage->activeFightersByTeam[1]) {
                results[0] = 5;
                results[1] = 6;
            } else {
                results[0] = results[1] = 7;
            }
            for (index = 0; index < g_pFightStage->enemyCount; ++index) {
                formation = &(g_pFightStage->formations[index]);
                if (formation->character && formation->state == 1) {
                    formation->state = results[formation->teamId];
                    g_vfFightRegistry[formation->slot->registryIndex].slot = results[formation->teamId];
                }
            }
            game->state = 4;
        } else {
            vfAssignNearestOpponents_s1(game);
            vfUpdateBattleCamTargets(game);
        }
        vfmaUpdateActorTriggerFlags(game);
        vfmaUpdateEnemyPriority(game);
        for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
            slot = &(g_pFightStage->enemySlots[index]);
            if (slot->character && slot->state == 3) {
                slot->triggerFlags &= ~8U;
                if (slot->triggerFlags & 4U)
                    slot->triggerFlags |= 8U;
                slot->triggerFlags &= ~4U;
            }
        }
        if (g_areaId == SHEN_NAME4('M', 'F', 'B', 'T') && game->defeatedEnemies != g_mfbtCurrentDefeatedEnemies) {
            if (game->battleType == 1)
                lcdmSetValues(((int8_t)(g_defaultHpRegenProfile)), game->defeatedEnemies);
            else if (game->battleType == 5)
                lcdmSetValues(0, game->defeatedEnemies);
        }
        if (g_vfStageControlFlags && !(game->flags & 1U))
            MFBT_DrawElapsedTime(game->runtimeTicks);
        for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
            slot = &(g_pFightStage->enemySlots[index]);
            if (slot->character) {
                fighter = slot->fighter;
                switch (slot->state) {
                case 2:
                    if (fighter->maximumHp) {
                        health = ((float)(fighter->currentHp)) / ((float)(fighter->maximumHp));
                        if (SHEN_FABS(health) < 1.1920929e-07f)
                            health = 0.0f;
                    } else {
                        health = 0.0f;
                    }
                    break;
                case 3:
                case 4:
                    health = 0.0f;
                    break;
                default:
                    health = 1.0f;
                    break;
                }
                g_vfFightRegistry[index].health = health;
            }
        }
        SubmitRenderCallback(((RenderCallback)(vfgwUpdateGauge_FightingMotionWork)), game->actors[game->playerSlot]);
        if (game->battleType == 4 && !(game->flags & 2U)) {
            SubmitRenderCallback(UpdateFightDrawMode, game);
            stat = GetScenarioFlagOrStat(11, 800);
            if ((!PAUS_GetMenuPauseState() && g_prevHelpIconFlag == 1) || (game->activeBattleFrames && game->activeBattleFrames % 1920U == 0) ||
                game->actors[game->playerSlot]->cameraIdleCounterFrames > 320 || stat) {
                if (!(game->flags & 0x18U)) {
                    game->flags |= 2U;
                    shenUpdateInputsInto(((PadCaptureEntry *)(game->inputBuffer)));
                    ryoBlockControl();
                    game->actors[game->playerSlot]->cameraActiveCounterFrames = 0;
                    game->actors[game->playerSlot]->cameraIdleCounterFrames = 0;
                }
                g_prevHelpIconFlag = 0;
            }
        }
        if (!(game->flags & 1U))
            ++game->runtimeTicks;
        break;
    case 4:
        PAUS_SetFreeState();
        if (shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 3) {
            rank = 99;
            if (g_vfStageControlFlags) {
                MFBT_DrawElapsedTime(game->runtimeTicks);
                if (game->flags & 0x200U)
                    rank = 99;
                else
                    rank = MFBT_InsertTime(game->runtimeTicks);
            }
            playerSlot = game->playerSlot;
            if (playerSlot != -1 && !(game->actors[playerSlot]->hitStateFlags2 & 0x1d010U) && game->actors[playerSlot]->previousHitStateFlags != 4) {
                slot = game->battleMeta.groups[playerSlot];
                motion = ((MotionInformationWork *)(slot->motion));
                motion->motionFlags &= ~8U;
                motion->mobjCallback = nullptr;
                if (rank == 0) {
                    animation = 0x4eb;
                } else {
                    switch (game->frameCount % 3U) {
                    case 0:
                        animation = 0x4ac;
                        break;
                    case 1:
                        animation = 0x4ae;
                        break;
                    case 2:
                        animation = 0x482;
                        break;
                    }
                }
                vfUpdateDefaultReactionAnim_s1(slot, animation);
                FIGP_SetMode(slot->character, 0);
            }
        }
        g_vfPostBtlWaitFrms = 0;
#if !defined(SHENMUE_TARGET_S1_DC_JP) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        if (game->battleType == 5) {
            if (g_vfStageControlFlags && shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 3 && rank < 5)
                g_b70MBState = 5;
            else
                g_b70MBState = 6;
        } else {
            g_b70MBState = 0;
        }
#endif
        SubmitRenderCallback(((RenderCallback)(vfSetupRefb)), game);
        SubmitRenderCallback(((RenderCallback)(vfgwUpdateGauge_FightingMotionWork)), game->actors[game->playerSlot]);
        game->state = 5;
        break;
    case 5:
        SubmitRenderCallback(((RenderCallback)(vfSetupRefb)), game);
        SubmitRenderCallback(((RenderCallback)(vfgwUpdateGauge_FightingMotionWork)), game->actors[game->playerSlot]);
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        if (g_vfStageControlFlags && shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 3) {
            MFBT_DrawElapsedTime(game->runtimeTicks);
            if (!(game->flags & 0x200U))
                MFBT_DrawRankResult();
            if (++g_vfPostBtlWaitFrms > 90)
                game->state = 6;
        } else {
            game->state = 6;
        }
#else
        switch (g_b70MBState) {
        case 1:
            if (!(game->flags & 0x200U))
                MFBT_DrawElapsedTime(game->runtimeTicks);
            if (!g_vfPostBtlWaitFrms)
                shenLoadSprite(1, 30, 6);
            if (++g_vfPostBtlWaitFrms > 105) {
                g_b70MBState = 2;
                g_vfPostBtlWaitFrms = 0;
            }
            break;
        case 2:
            if (!g_vfPostBtlWaitFrms)
                shenLoadSprite(0, 30, 6);
            if (++g_vfPostBtlWaitFrms > 30) {
                g_b70MBState = game->runtimeTicks < 5400 ? 5 : 6;
                g_vfPostBtlWaitFrms = 0;
            }
            break;
        case 3:
            if (!g_vfPostBtlWaitFrms)
                shenLoadSprite(1, 30, 1);
            if (++g_vfPostBtlWaitFrms > 105) {
                g_b70MBState = 4;
                g_vfPostBtlWaitFrms = 0;
            }
            break;
        case 4:
            if (!g_vfPostBtlWaitFrms)
                shenLoadSprite(0, 30, 1);
            if (++g_vfPostBtlWaitFrms > 30) {
                g_b70MBState = 6;
                g_vfPostBtlWaitFrms = 0;
            }
            break;
        case 5:
            MFBT_DrawRankResult();
            if (++g_vfPostBtlWaitFrms > 90)
                game->state = 6;
            break;
        case 6:
            MFBT_DrawResult();
            if (++g_vfPostBtlWaitFrms > 90)
                game->state = 6;
            break;
        default:
            game->state = 6;
            break;
        }
#endif
        break;
    case 6:
        PAUS_SetFreeState();
        game->state = 7;
        g_vfPostBtlWaitFrms = 0;
        SubmitRenderCallback(((RenderCallback)(vfSetupRefb)), game);
        SubmitRenderCallback(((RenderCallback)(vfgwUpdateGauge_FightingMotionWork)), game->actors[game->playerSlot]);
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        if (g_vfStageControlFlags && shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 3) {
            MFBT_DrawElapsedTime(game->runtimeTicks);
            if (!(game->flags & 0x200U))
                MFBT_DrawRankResult();
        }
#else
        if (game->battleType == 5) {
            if (g_vfStageControlFlags && shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 3) {
                MFBT_DrawElapsedTime(game->runtimeTicks);
                if (!(game->flags & 0x200U))
                    MFBT_DrawRankResult();
            } else {
                MFBT_DrawResult();
            }
        }
#endif
        break;
    case 7:
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        if (g_vfStageControlFlags && shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 3) {
            MFBT_DrawElapsedTime(game->runtimeTicks);
            if (!(game->flags & 0x200U))
                MFBT_DrawRankResult();
        }
#else
        if (game->battleType == 5) {
            if (g_vfStageControlFlags && shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 3) {
                MFBT_DrawElapsedTime(game->runtimeTicks);
                if (!(game->flags & 0x200U))
                    MFBT_DrawRankResult();
            } else {
                MFBT_DrawResult();
            }
        }
#endif
        subIndex = 0;
        for (index = 0; index < 6; ++index) {
            if (!game->characters[index]) {
                ++subIndex;
            } else {
                actor = game->actors[index];
                if (!(MOTN_getMOTM(game->characters[index])->motionFlags & 0x400U)) {
                    if (!(actor->hitStateFlags2 & 0x40000U) ||
                        !(((MotionInformationWork *)(actor->motion))->frameEnd > ((MotionInformationWork *)(actor->motion))->frameTimer))
                        ++subIndex;
                }
            }
        }
        if (subIndex == 6 || ++g_vfPostBtlWaitFrms > 90) {
            game->state = 8;
            g_vfPostBtlWaitFrms = 60;
            if (g_vfStageControlFlags)
                SetFightResultHelp(1, 0, 342, 128);
        }
        if (g_areaId == SHEN_NAME4('M', 'F', 'B', 'T') && (game->battleType == 1 || game->battleType == 5)) {
            LCDM_SetVibrationPattern(1);
            g_vfPostBtlWaitFrms = 90;
            g_lcdmScoreBlinkTimer = 15;
            g_vfLcdmEndShown = 0;
            g_lcdmScoreBlinkPhase = 0;
            for (index = 0; index < g_pFightStage->enemyCount; ++index) {
                formation = &(g_pFightStage->formations[index]);
                if (formation->character == game->playerCharacter) {
                    if (formation->state == 3) {
                        g_vfLcdmEndShown = 1;
                        LCDM_ShowFightEndText();
                    }
                    break;
                }
            }
        }
        SubmitRenderCallback(((RenderCallback)(vfSetupRefb)), game);
        SubmitRenderCallback(((RenderCallback)(vfgwUpdateGauge_FightingMotionWork)), game->actors[game->playerSlot]);
        break;
    case 8:
        PAUS_SetFreeState();
        if (--g_vfPostBtlWaitFrms == 0) {
            vfmaAccumulatePlayerCombatStats(game);
            if (game->battleType == 5)
                SAVE_OpenDisplayModule(7);
            game->state = 9;
            LCDM_SetVibrationPattern(0);
            result = shenQueryFightTaskOrRegistryValue(game->playerCharacter);
            g_playerStats.vfHpRegenerationProfile = g_defaultHpRegenProfile;
            switch (game->battleType) {
            case 2:
            case 4:
            case 5:
                g_defaultHpRegenProfile = 0;
                break;
            default:
                if (result == 2 || result == 5)
                    ++g_activeHpRegenProfile;
                else
                    g_defaultHpRegenProfile = 0;
                break;
            }
        }
        if (g_areaId == SHEN_NAME4('M', 'F', 'B', 'T') && (game->battleType == 1 || game->battleType == 5) && !g_vfLcdmEndShown) {
            if (--g_lcdmScoreBlinkTimer < 0) {
                g_lcdmScoreBlinkTimer = 15;
                if (++g_lcdmScoreBlinkPhase > 3)
                    g_lcdmScoreBlinkPhase = 0;
            }
            switch (g_lcdmScoreBlinkPhase) {
            case 0:
                lcdmInit(((uintptr_t)(g_lcdmBlankBitmap)));
                ++g_lcdmScoreBlinkPhase;
                break;
            case 2:
                if (game->battleType == 5)
                    lcdmSetValues(0, game->defeatedEnemies);
                else
                    lcdmSetValues(g_defaultHpRegenProfile, game->defeatedEnemies);
                ++g_lcdmScoreBlinkPhase;
                break;
            }
        }
        if (g_vfStageControlFlags)
            SubmitRenderCallback(MFBT_DrawFightResultTransition, nullptr);
        shenRefreshUI();
        break;
    case 9:
        if (g_vfStageControlFlags) {
            MFBT_ReleaseResources();
            MFBT_ReleaseTextSurfaces();
            SetFightResultHelp(1, 0, 0, 0);
        }
        g_vfStageControlFlags = 0;
        CAME_SetCombatCameraActive(0);
        SetNewAuthorGameState(9);
        SetNewAuthorGameState(0);
        shenUpdateInputsInto(((PadCaptureEntry *)(game->inputBuffer)));
        PADC_ReleaseEntry(game->u.padCapture);
        if (game->inputLockOnStart == 1)
            ryoReleaseControlBlock();
        vfDeactivateEnemySlots(game);
        vfReleaseFightGroundEffects();
        vfFreeStageObjects();
        vfFreeFighterStyles();
        vfReleaseGauge();
        vfFreeBattlePack(game);
        if (g_vfBattlePlayerModel) {
            PAKF_ReleaseCharacterModel(g_vfBattlePlayerModel);
            g_vfBattlePlayerModel = nullptr;
        }
        if (g_vfBattlePlayerHierarchy) {
            PAKF_ReleaseModelInstance(g_vfBattlePlayerHierarchy);
            g_vfBattlePlayerHierarchy = nullptr;
        }
        if (g_vfSavedPlayerHierarchy) {
            MHND_Disable(game->playerCharacter);
            CLMD_RestoreVertexBindings(game->playerCharacter);
            game->playerCharacter->model = g_vfSavedPlayerHierarchy;
            if (g_vfPlayerModelRestoreState) {
                IMGM_SetSelectedModelTransform(game->playerCharacter, ((Matrix4x4 *)(g_vfPlayerModelRestoreState)));
                g_vfPlayerModelRestoreState = 0;
            }
            CLMD_RequestRebind(game->playerCharacter);
            g_vfSavedPlayerHierarchy = nullptr;
        }
        CAME_SetLookAroundEnabled(1);
        vfUpdateUI(game);
        if (game->battleType == 5)
            UI_SICNClearAll();
        g_motionSoundEnabled = 1;
        g_bIsFighting = 0;
        UI_SetDefaultHelp(((int8_t)(game->helpIconId)), 0);
        lcdmInit(0);
        if (game->u2.savedFilmExtent != 0.0f)
            FILM_SetExtent(film, 1, ((int32_t)(game->u2.savedFilmExtent)));
#if !defined(SHENMUE_TARGET_S1_DC_JP)
        if (((int8_t)(GetVideoMode())) == 'P')
            ClearPalPresentationOverride();
#endif
        HLib_DestroyTask(game->gameInfoTask);
        HLib_DestroyTask(game->collisionTask);
        HLib_DestroyCurrentTask();
        vfFreeEnemySlots();
        vfFreeFormations();
        vfFreeAreaMasks();
        vfFreeAnchors();
        vfFreeFightStage();
        return;
    default:
        break;
    }
    ++game->frameCount;
    if (!(game->flags & 0x18U))
        ++game->activeBattleFrames;
    g_mfbtCurrentDefeatedEnemies = ((int32_t)(game->defeatedEnemies));
    for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
        slot = &(g_pFightStage->enemySlots[index]);
        if (slot->character) {
            if (((uint16_t)(slot->tickFrames)) < 65500)
                ++slot->tickFrames;
            if (slot->isRunning & 1U) {
                if (slot->fighter && slot->state == 2)
                    motCalcDeltaXZFromAnimTime(((MotionInformationWork *)(slot->motion)), slot->fighter->knockbackStrength * 1.0f, &slot->fighter->moveDelta);
                else
                    motCalcDeltaXZFromAnimTime(((MotionInformationWork *)(slot->motion)), 1.0f, &scratch);
            }
        }
    }
    vfQueueVoiceReaction_VFMADataPtr(game);
    HLib_TransferTaskData(game->task, game->gameInfoTask);
}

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

bool VFAreaCanReachQuadrant(int8_t facingQuadrant, int8_t quadrant);

void vfmaWarpEntityToFormationAnchor(VFMAData *game, VFEnemySlot *slot, VFFormationGroup *formation) {
    FightingMotionWork *player;
    int8_t resolved;
    if (game->playerSlot == -1 || !(formation->selectFlags & 0x80U))
        return;
    resolved = vfStageResolveQuadrantForPointXZ(slot->position.x, slot->position.z, slot->quadrant);
    player = game->actors[game->playerSlot];
    if (((uint8_t)(VFAreaCanReachQuadrant(((int8_t)(player->cachedQuadrant)), resolved))) != 1)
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
        uint16_t defeated;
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
