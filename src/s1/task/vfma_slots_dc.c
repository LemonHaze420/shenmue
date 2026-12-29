#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/vf_setup_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/lighting_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/came_dc.h"
#include <string.h>
#include <mathf.h>
#include "s1/task/btpk_dc.h"
#include "common/math_dc.h"
#include "s1/initialization_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/cloth_model_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/input_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/player_control_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/effe_instances_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/vfcl_dc.h"
#include "s1/ui_help_dc.h"
#include "s1/ui_state_retail_dc.h"

void vfm_Callback_FightTaskEntry_Callback(TaskData *data);
void vfUpdateFormationSlotFromNearestAnchor(VFFormationGroup *formation, float x, float z);
bool vfStageCheckPosNoEnemies(float x, float z);
void vfmaRecycleDefeatedEnemySlots(VFMAData *game);
void vfRecycleExcessDefeatedEnemySlots(VFMAData *game);
void vfApplyEnemySlotAxisOffsetDecay(uint8_t releasedSlot);
void vfActivateBlockedFormations(VFMAData *game, VFEnemySlot *slot);
void vfSetPairedFighter(VFMAData *game, uint8_t selfId, uint8_t pairedFighterId);
void vfAssignPrimaryTarget_s1(VFMAData *game, uint8_t index, uint8_t target);
void vfInitActorFromBattleSlot(VFMAData *game, uint8_t index);
void vfResetActorReactionQueue(FightingMotionWork *actor);
void vfResetActorCombatRuntimeState(VFMAData *game, uint8_t index);
void vfUpdateSoundTimers(VFMAData *game);
void vfFadeFightEffects();
void vfUpdateContactEffectorHeightConstraints_Callback(MotionInformationWork *motion, void *user);

VFMAData *vfQueueStartGameMain() {
    Task *const task = HLib_EnqueueTaskWithParameter(vfm_Callback_FightTaskEntry_Callback, 5, 9, sizeof(VFMAData));
    VFMAData *const game = ((VFMAData *)(HLib_GetTaskDataForTask(task)));
    game->task = task;
    return game;
}

void vfSaveEnemySlotConfig(VFEnemySlot *slot) {
    uint32_t saved;
    uint32_t bit;
    MotionInformationWork *motion = ((MotionInformationWork *)(slot->motion));
    Character *const character = slot->character;
    saved = motion->poseEvaluationStage & 3U;
    motion->poseEvaluationStage = 1;
    if (motion->motionFlags & 0x40U)
        saved |= 0x10U;
    else
        motion->motionFlags |= 0x40U;
    if (CHAR_IsComponentActive(character, SHEN_NAME4('C', 'C', 'O', 'W')) == 1) {
        CHAR_SetComponentActive(character, SHEN_NAME4('C', 'C', 'O', 'W'), 0);
        saved |= 4U;
    }
    if (MOTM_IsActive(character) == 1)
        saved |= 8U;
    else
        MOTM_SetActive(character, 1);
    slot->savedConfigFlags = saved;
    slot->unknown028 = motion->playbackRate;
    motion->playbackRate = 1.0f;
    slot->savedActiveFlag = CHAR_IsShadowVisible(character);
    slot->renderMode = CHAR_GetShadowMode(character);
    CHAR_SetShadowMode(character, 0);
    CHAR_SetShadowEnabled(character, 1);
    slot->savedLightMask = 0;
    for (bit = 0; bit < 32; ++bit) {
        const int32_t enabled = lightEnableMaskBit(character, bit);
        if (enabled)
            slot->savedLightMask |= 1 << ((int32_t)(bit));
        if (enabled)
            lightEnableMaskBit(character, bit);
        else
            lightDisableMaskBit(character, bit);
    }
    slot->savedVisibleFlag = CHAR_IsMapOcclusionBypassed(character);
    motion->rootAngleFlags |= 0x400000U;
}

void vfApplyEnemySlotConfigToCharaAndMot(VFEnemySlot *slot) {
    const uint32_t saved = slot->savedConfigFlags;
    MotionInformationWork *const motion = ((MotionInformationWork *)(slot->motion));
    Character *const character = slot->character;
    motion->poseEvaluationStage = ((uint8_t)(saved & 3U));
    if (!(saved & 0x10U))
        motion->motionFlags &= ~0x40U;
    if (saved & 4U)
        CHAR_SetComponentActive(character, SHEN_NAME4('C', 'C', 'O', 'W'), 1);
    if (!(saved & 8U))
        MOTM_SetActive(character, 0);
    motion->playbackRate = slot->unknown028;
    {
    uint32_t bit;
    CHAR_SetShadowEnabled(character, slot->savedActiveFlag);
    CHAR_SetShadowMode(character, slot->renderMode);
    for (bit = 0; bit < 32; ++bit) {
        if (bit < 3)
            lightEnableMaskBit(character, bit);
        else
            lightDisableMaskBit(character, bit);
    }
    CHAR_SetWithinVisibleDistance(character, slot->savedVisibleFlag);
    }
    motion->rootAngleFlags &= ~0x400000U;
}

void vfMonitorDrawMode(VFMAData *game) {
    uint32_t flags = 0;
    if (CAME_GetAnalogInputEnabled() == 1) {
        CAME_SetAnalogInputEnabled(0);
        flags = 0x400;
    }
    if (!(Shenmue_nPauseState & 0x20))
        flags |= 0x800;
    PAUS_ClearFreeState();
    if (game->battleType == 4) {
        if (((uint16_t)(UI_SICNQuery(2))) == 1) {
            flags |= ((uint16_t)(UI_SICNQuery(0)));
            flags |= UI_SICNQuery(1) << 16;
            flags |= 0x200;
            SICN_SetUiStateBits(0x401, 1);
        } else {
            EnqueueSICN(0x401, 1);
        }
    }
    if (game->battleType != 4) {
        if (SetCharacterDrawMode(0, 1))
            flags |= 0x1000;
        if (SetCharacterDrawMode(1, 1))
            flags |= 0x2000;
    }
    if (shenGetCanUpdate() == 1) {
        HUD_SetDefaultPromptsSuppressed(1);
        flags |= 0x4000;
    }
    game->playerFlags = flags;
}

void vfUpdateUI(VFMAData *game) {
    const uint32_t flags = game->playerFlags;
    if (flags & 0x400U)
        CAME_SetAnalogInputEnabled(1);
    if (!(flags & 0x800U))
        PAUS_SetFreeState();
    if (game->battleType == 4) {
        if (flags & 0x200U)
            SICN_SetUiStateBits(((uint8_t)(flags)), (flags >> 16U) & 1U);
        else
            UI_SICNClearAll();
    }
    SetCharacterDrawMode(0, (flags & 0x1000U) ? 1 : 0);
    SetCharacterDrawMode(1, (flags & 0x2000U) ? 1 : 0);
    if (flags & 0x4000U)
        HUD_SetDefaultPromptsSuppressed(0);
}

bool vfEnemySlotResetAndRestartCycle_s1(VFMAData *game, VFEnemySlot *slot) {
    const uint8_t team = slot->teamId;
    switch (slot->state) {
    case 0:
    case 4:
        if (!(uint8_t)vfBindEnemySlotToFormationEntry_s1(slot))
            return false;
        break;
    case 1:
        return false;
    case 2: {
        FightingMotionWork *actor;
        if (((uint16_t)(slot->tickFrames)) < 30)
            return false;
        actor = slot->fighter;
        CHAR_GetPosition(slot->character, &slot->position);
        slot->accumulatedYaw = ((int16_t)(charaGetWorldYaw(slot->character)));
        vfSelectDefaultReactionAndGuardAnims_FightingMotionWork(actor);
        vfUpdateDefaultReactionAnim_s1(slot, ((uint16_t)(actor->defaultReactionAnimationId)));
        ((MotionInformationWork *)(slot->motion))->mobjCallback = nullptr;
        vfDetachContactSlot(game, slot);
        slot->wave->state = 0;
        g_vfFightRegistry[slot->registryIndex].slot = 0;
        --g_pFightStage->activeFightersByTeam[team];
        break;
    }
    case 3:
        if (!(uint8_t)vfRestoreInactiveFormation(game, slot))
            return false;
        --g_pFightStage->cooldownByTeam[team];
        slot->unknown0b0 = -1.0f;
        CHAR_SetRenderOpacity(slot->character, 1.0f);
        vfmaAssignHmdlReferences(game, slot);
        break;
    default:
        break;
    }
    slot->quadrant = vfStageResolveQuadrantForPointXZ(slot->position.x, slot->position.z, slot->quadrant);
    slot->state = 1;
    slot->tickFrames = 0;
    ++g_pFightStage->readyEnemySlots[team];
    return true;
}

uint32_t vfRegisterContactSlot_s1(VFMAData *game, VFEnemySlot *slot) {
    VFFormationGroup *formation;
    FightingMotionWork *actor;
    MotionInformationWork *motion;
    uint8_t index;
    uint8_t team;
    Character *const character = slot->character;
    if ((index = vfFindCharacterSlot(game, nullptr)) == 99)
        return 99;
    team = slot->teamId;
    switch (slot->state) {
    case 0:
    case 4:
        if (!(uint8_t)vfBindEnemySlotToFormationEntry_s1(slot))
            return 99;
        break;
    case 1:
        if (slot->wave && slot->wave->contactType)
            return 99;
        --g_pFightStage->readyEnemySlots[team];
        break;
    case 2:
        return 99;
    case 3:
        if (!(uint8_t)vfRestoreInactiveFormation(game, slot))
            return 99;
        --g_pFightStage->cooldownByTeam[team];
        break;
    default:
        break;
    }
    formation = slot->wave;
    game->characters[index] = character;
    game->battleMeta.waves[index] = formation;
    game->battleMeta.groups[index] = slot;
    slot->state = 2;
    slot->tickFrames = 0;
    formation->state = 1;
    g_vfFightRegistry[slot->registryIndex].slot = 1;
    actor = slot->fighter;
    game->actors[index] = actor;
    slot->battleIndex = index;
    game->slotRuntime[index] = actor->slot;
    CHAR_SetShadowEnabled(character, 1);
    actor->slotIndex = index;
    actor->u13.pairedCharacter = nullptr;
    actor->targetingCharacter = nullptr;
    actor->pairedActor = nullptr;
    actor->u1.target = nullptr;
    actor->pairedFighterId = 0xff;
    actor->targetSlotIndex = -1;
    CHAR_GetPosition(character, &slot->position);
    actor->position.x = actor->u2.collisionCandidatePosition.x = slot->position.x;
    actor->position.y = actor->u2.collisionCandidatePosition.y = slot->position.y;
    actor->position.z = actor->u2.collisionCandidatePosition.z = slot->position.z;
    actor->fightStyleIndex = formation->fightStyle;
    actor->motionFlags = 0;
    actor->hitStateFlags2 = 0;
    actor->moveFlags = 0;
    actor->hitStateFlags = 0;
    actor->hitFlags = 0;
    motion = ((MotionInformationWork *)(slot->motion));
    motion->mobjCallback = ((void *)(vfclResolveContactPoseConstraints));
    motion->mobjCallbackUser = actor;
    game->u1.slotTeamId[index] = formation->teamId;
    if (!(game->slotHpPoolMode[index] = ((uint8_t)(formation->hpPoolMode))))
        game->playerSlot = ((int8_t)(index));
    ++g_pFightStage->activeFightersByTeam[team];
    return index;
}

void vfResetActorReactionStateForContact_s1(VFMAData *game, uint8_t index) {
    vfInitActorFromBattleSlot(game, index);
    vfResetActorReactionQueue(game->actors[index]);
    vfResetActorCombatRuntimeState(game, index);
    if (game->playerCharacter && game->characters[index] == game->playerCharacter)
        game->playerSlot = ((int8_t)(index));
}

bool vfTransitionEnemySlotToCooldown(VFMAData *game, VFEnemySlot *slot) {
    uint8_t team;
    uint8_t state;
    MotionInformationWork *motion;
    state = slot->state;
    team = slot->teamId;
    motion = ((MotionInformationWork *)(slot->motion));
    CHAR_GetPosition(slot->character, &slot->position);
    motion->mobjCallback = nullptr;
    switch (state) {
    case 0:
        break;
    case 1:
        --g_pFightStage->readyEnemySlots[team];
        break;
    case 2: {
        uint32_t contactMask;
        uint8_t effector;
        uint32_t flags;
        FightingMotionWork *const actor = slot->fighter;
        contactMask = 0;
        for (effector = 0; effector < 7; ++effector) {
            slot->effectorGroundOffsets[effector] = actor->effectorGroundOffsets[effector];
            if (SHEN_FABS(slot->position.y - slot->effectorGroundOffsets[effector]) > 0.00099999994f)
                slot->effectorOffsetActive[effector] = 1;
            else
                slot->effectorOffsetActive[effector] = 0;
            slot->effectorEnemyMasks[effector] = actor->effectorEnemyMasks[effector];
            contactMask |= actor->effectorEnemyMasks[effector];
        }
        slot->activeMask = contactMask;
        motion->mobjCallback = ((void *)(vfUpdateContactEffectorHeightConstraints_Callback));
        motion->mobjCallbackUser = slot;
        slot->u1.u.facingAngle = ((int16_t)(slot->fighter->facingAngleStep));
        slot->quadrant = slot->fighter->cachedQuadrant;
        {
            float *blend = slot->u.effectorHeightBlend;
            effector = 0;
            do {
                *blend++ = -10000.0f;
            } while (++effector < 7);
        }
        flags = 0;
        if (actor->hitStateFlags2 & 0x800U)
            flags = 1;
        if (actor->hitFlags & 0x4000000U) {
            if (!(actor->hitFlags & 0x800U))
                flags |= 0x10U;
            else
                flags |= 0x20U;
        }
        if (actor->moveFlags & 0x40U)
            flags |= 0x40U;
        if (slot->wave->selectFlags & 0xa0U)
            flags |= 0x80U;
        slot->triggerFlags = flags;
        vfDetachContactSlot(game, slot);
        {
            VFFightStage *const stage = g_pFightStage;
            --stage->activeFightersByTeam[team];
        }
        break;
    }
    case 3:
        return false;
    case 4:
        break;
    default:
        break;
    }
    slot->state = 3;
    slot->tickFrames = 0;
    slot->wave->state = 2;
    g_vfFightRegistry[slot->registryIndex].slot = 2;
    slot->activityCounter = g_pFightStage->cooldownByTeam[0] + g_pFightStage->cooldownByTeam[1];
    slot->unknown0b0 = 1.0f;
    ((MotionInformationWork *)(slot->motion))->motionFlags |= 8U;
    motion->previousAnimId = 0;
    ++g_pFightStage->cooldownByTeam[team];
    return true;
}

bool vfTransitionEnemySlotToInactive_s1(VFMAData *game, VFEnemySlot *slot) {
    MotionInformationWork *motion;
    const uint8_t state = slot->state;
    const uint8_t team = slot->teamId;
    switch (state) {
    case 0:
    case 4:
        return false;
    case 1:
        --g_pFightStage->readyEnemySlots[team];
        break;
    case 2:
        vfDetachContactSlot(game, slot);
        --g_pFightStage->activeFightersByTeam[team];
        break;
    case 3:
        --g_pFightStage->cooldownByTeam[team];
        break;
    default:
        break;
    }
    vfApplyEnemySlotConfigToCharaAndMot(slot);
    motion = ((MotionInformationWork *)(slot->motion));
    motion->mobjCallback = nullptr;
    motion->previousAnimId = 0;
    motion->motionFlags &= ~8U;
    motion->motionFlags &= ~0x400U;
    slot->state = 4;
    slot->tickFrames = 0;
    ++g_pFightStage->inactiveByTeam[team];
    return true;
}

void vfDetachContactSlot(VFMAData *game, VFEnemySlot *slot) {
    CHAR_SetShadowEnabled(slot->character, 0);
    CHAR_SetWithinVisibleDistance(slot->character, 0);
    game->characters[slot->battleIndex] = nullptr;
    slot->battleIndex = 0;
}

bool vfBindEnemySlotToFormationEntry_s1(VFEnemySlot *slot) {
    uint8_t index;
    uint8_t found = 0;
    VFFormationGroup *formation;
    for (index = 0; index < g_pFightStage->enemyCount; ++index) {
        formation = &(g_pFightStage->formations[index]);
        if (formation->character == slot->character && !formation->state) {
            found = 1;
            break;
        }
    }
    if (!found)
        return false;
    slot->motion = MOTN_getMOTM(slot->character);
    CHAR_GetPosition(slot->character, &slot->position);
    slot->accumulatedYaw = ((int16_t)(charaGetWorldYaw(slot->character)));
    vfSaveEnemySlotConfig(slot);
    ((MotionInformationWork *)(slot->motion))->motionFlags &= ~8U;
    ((MotionInformationWork *)(slot->motion))->motionFlags &= ~0x10U;
    slot->wave = formation;
    formation->slot = slot;
    --g_pFightStage->teamRespawnTimer[slot->teamId];
    return true;
}

bool vfRestoreInactiveFormation(VFMAData *game, VFEnemySlot *slot) {
    uint8_t index;
    uint8_t found = 0;
    int16_t yaw;
    VFFormationGroup *formation;
    for (index = 0; index < g_pFightStage->enemyCount; ++index) {
        formation = &(g_pFightStage->formations[index]);
        if (formation->character == ((Character *)(-1)) && !formation->state && formation->teamId == slot->teamId) {
            found = 1;
            break;
        }
    }
    if (!found)
        return false;
    {
    MotionInformationWork *const motion = ((MotionInformationWork *)(slot->motion));
    motion->mobjCallback = nullptr;
    motion->motionFlags &= ~8U;
    motion->motionFlags &= ~0x400U;
    }
    formation->character = slot->character;
    if (game->playerSlot != -1 && !formation->contactType) {
        const float playerX = game->actors[game->playerSlot]->position.x;
        const float playerZ = game->actors[game->playerSlot]->position.z;
        if (formation->selectFlags & 1U) {
            float dx = formation->spawnPosition.x - playerX;
            float dz = formation->spawnPosition.z - playerZ;
            if (SHEN_SQRT(dx * dx + dz * dz) < 8.0f || !vfStageCheckPosNoEnemies(formation->spawnPosition.x, formation->spawnPosition.z))
                vfUpdateFormationSlotFromNearestAnchor(formation, playerX, playerZ);
        }
        yaw = ((int16_t)(ArcTan2Fixed(formation->spawnPosition.x - playerX, formation->spawnPosition.z - playerZ)));
    } else {
        yaw = formation->spawnYaw;
    }
    CHAR_SetWorldPosition(formation->character, &formation->spawnPosition);
    slot->position = formation->spawnPosition;
    CHAR_SetWorldYaw(formation->character, yaw);
    vfUpdateDefaultReactionAnim_s1(slot, formation->animationId);
    slot->quadrant = vfStageResolveQuadrantForPointXZ(slot->position.x, slot->position.z, 0xff);
    slot->wave = formation;
    formation->slot = slot;
    --g_pFightStage->teamRespawnTimer[slot->teamId];
    slot->shouldSetPosition = 0;
    return true;
}

void vfUpdateFormationSlotFromNearestAnchor(VFFormationGroup *formation, float x, float z) {
    float biasedBest;
    uint8_t biasedIndex;
    uint8_t useCenterBias;
    uint8_t anchorIndex;
    float anchorBest;
    float battleRadius;
    float error;
    uint8_t index;
    biasedIndex = 99;
    anchorIndex = biasedIndex;
    index = 0;
    useCenterBias = g_pFightStage->useCenterBias;
    biasedBest = 999.0f;
    anchorBest = biasedBest;
    battleRadius = SHEN_SQRT((z - g_pFightStage->battleCenter.z) * (z - g_pFightStage->battleCenter.z) + (x - g_pFightStage->battleCenter.x) * (x - g_pFightStage->battleCenter.x));
    for (; index < g_vfAnchorCount; ++index) {
        float distance;
        const VFAnchor *anchor = &(g_pFightStage->anchors[index]);
        if (anchor->enabled != 1 || anchor->excludeFromSelection)
            continue;
        distance = SHEN_SQRT((z - anchor->position.z) * (z - anchor->position.z) + (x - anchor->position.x) * (x - anchor->position.x));
        if (distance <= 8.0f)
            continue;
        if (useCenterBias && SHEN_SQRT((anchor->position.z - g_pFightStage->battleCenter.z) * (anchor->position.z - g_pFightStage->battleCenter.z) +
                                       (anchor->position.x - g_pFightStage->battleCenter.x) * (anchor->position.x - g_pFightStage->battleCenter.x)) > battleRadius) {
            error = SHEN_FABS(distance - 8.0f);
            if (biasedBest > error && vfStageCheckPosNoEnemies(anchor->position.x, anchor->position.z) == 1) {
                biasedBest = error;
                biasedIndex = index;
            }
        } else {
            error = SHEN_FABS(distance - 8.0f);
            if (anchorBest > error && vfStageCheckPosNoEnemies(anchor->position.x, anchor->position.z) == 1) {
                anchorIndex = index;
                anchorBest = error;
            }
        }
    }
    if (anchorIndex == 99)
        anchorIndex = biasedIndex;
    if (anchorIndex != 99) {
        const VFAnchor *anchor = &(g_pFightStage->anchors[anchorIndex]);
        formation->spawnPosition = anchor->position;
    }
}

bool vfStageCheckPosNoEnemies(float x, float z) {
    uint8_t index;
    for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
        const VFEnemySlot *const slot = &g_pFightStage->enemySlots[index];
        if (slot->character) {
            Vector3 position;
            CHAR_GetPosition(slot->character, &position);
            if ((x - position.x) * (x - position.x) + (z - position.z) * (z - position.z) < 4.0f)
                return false;
        }
    }
    return true;
}

uint8_t vfPickOpponentSlotByPriority(VFMAData *game, uint8_t maximumPriority) {
    uint8_t priorityLimit = maximumPriority;
    uint8_t index;
    uint8_t result = 99;
    float distance = 0.099999995f;
    for (index = 0; index < 6; ++index) {
        FightingMotionWork *const actor = game->actors[index];
        if (game->characters[index] && index != game->playerSlot && game->u1.slotTeamId[index] != game->u1.slotTeamId[game->playerSlot] &&
            ((uint16_t)(game->battleMeta.groups[index]->tickFrames)) >= 15 && !(actor->moveFlags & 0x20U) &&
            !((actor->hitStateFlags2 | actor->hitFlags) & 0xc5010U) && !((actor->motionFlags | actor->hitStateFlags) & 0x800c00U)) {
            const uint8_t priority = actor->u10.u.priorityRank;
            if (priority > priorityLimit) {
                priorityLimit = priority;
                result = index;
            } else if (priority == priorityLimit) {
                const float contact = actor->u6.contactDistances[game->playerSlot];
                if (contact > distance) {
                    distance = contact;
                    result = index;
                    priorityLimit = priority;
                }
            }
        }
    }
    return result;
}

void vfUpdateDefaultReactionAnim_s1(VFEnemySlot *slot, uint16_t animation) {
    MotionInformationWork *const motion = ((MotionInformationWork *)(slot->motion));
    FightingMotionWork *const fighter = slot->fighter;
    motion->pendingAnimId = animation;
    if (fighter && slot->state == 2) {
        if (fighter->moveFlags & 0x40U)
            motion->motionFlags |= 0x80U;
        else
            motion->motionFlags &= ~0x80U;
    }
    slot->isRunning |= 1U;
}

void vfUpdateWorldTransformAndFacingAngle(VFActor *actor) {
    CHAR_GetPosition(actor->character, &actor->position);
    actor->facingAngle = charaGetWorldYaw(actor->character);
}

void vfApplyYawRecursive(VFActor *actor) {
    CHAR_SetWorldYaw(actor->character, ((int16_t)(actor->facingAngle)));
    CHAR_SetWorldPosition(actor->character, &actor->position);
}

void vfUpdateInputTimers(VFMAData *game) {
    uint8_t index;
    if (game->guardEffectTimer != 0xffffffffU && ((uint32_t)(game->state)) < 4)
        --game->guardEffectTimer;
    vfUpdateSoundTimers(game);
    vfFadeFightEffects();
    for (index = 0; index < 6; ++index) {
        if (game->characters[index] && game->actors[index]->hpRegenerationFrames < 65000)
            ++game->actors[index]->hpRegenerationFrames;
    }
    if (CVWK_IsSlotActive(nullptr) || game->voiceCodeIndex != -1)
        game->timer6 = 240;
    else if (game->timer6 > 0)
        --game->timer6;
    if (game->hpDerivedTimer > 0U)
        --game->hpDerivedTimer;
    if (game->runningCooldownFrames > 0)
        --game->runningCooldownFrames;
    if (game->runningFrames > 0 && !(g_inputState.slots[game->playerSlot].held & g_vfRunButtonId))
        --game->runningFrames;
    if (game->comboTimer > 0)
        --game->comboTimer;
}

void vfUpdateDefeatAndRecycleSlotsOnDownedActors(VFMAData *game) {
    uint8_t index;
    for (index = 0; index < 6; ++index) {
        if (game->characters[index]) {
            FightingMotionWork *const actor = game->actors[index];
            if (!actor->currentHp && !(actor->moveFlags & 0x20U))
                actor->moveFlags |= 0x20U;
            if ((actor->moveFlags & 0x20U) && !(actor->moveFlags & 4U) && !(actor->hitStateFlags2 & 0x81010U) && actor->currentAnimationEndFrame >= ((uint16_t)(actor->reactionAnimationEndFrame))) {
                VFEnemySlot *const slot = game->battleMeta.groups[index];
                vfTransitionEnemySlotToCooldown(game, slot);
                vfRecycleExcessDefeatedEnemySlots(game);
                vfActivateBlockedFormations(game, slot);
            }
        }
    }
}

void vfUpdateRenderOpacityForAll(VFMAData *game) {
    uint8_t index;
    if (((uint8_t)(g_pFightStage->cooldownByTeam[0] + g_pFightStage->cooldownByTeam[1])) != game->maxActiveEnemies)
        return;
    for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
        VFEnemySlot *slot = &(g_pFightStage->enemySlots[index]);
        if (slot->character && slot->state == 3 && !slot->activityCounter) {
            CPAM_SetEnabled(slot->character, 0);
            if (!g_pFightStage->teamRespawnTimer[slot->teamId])
                return;
            if (g_areaId != SHEN_NAME4('M', 'F', 'B', 'T') && !(slot->triggerFlags & 0x80U))
                return;
            if ((slot->unknown0b0 -= 0.03f) <= 0.0f) {
                slot->unknown0b0 = 0.0f;
                CHAR_SetRenderOpacity(slot->character, 0.0f);
                vfmaRecycleDefeatedEnemySlots(game);
            } else
                CHAR_SetRenderOpacity(slot->character, slot->unknown0b0);
            return;
        }
    }
}

void vfRecycleExcessDefeatedEnemySlots(VFMAData *game) {
    if (((uint8_t)(g_pFightStage->cooldownByTeam[0] + g_pFightStage->cooldownByTeam[1])) > game->maxActiveEnemies)
        vfmaRecycleDefeatedEnemySlots(game);
}

void vfmaRecycleDefeatedEnemySlots(VFMAData *game) {
    uint8_t index;
    for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
        VFEnemySlot *slot = &(g_pFightStage->enemySlots[index]);
        if (slot->character && slot->state == 3) {
            if (slot->activityCounter == 0) {
                if (!(slot->triggerFlags & 0x80U)) {
                    if (g_areaId == SHEN_NAME4('M', 'F', 'B', 'T')) {
                        if (slot->unknown0b0 < 1.0f) {
                            slot->unknown0b0 = 0.0f;
                            CHAR_SetRenderOpacity(slot->character, 0.0f);
                        }
                    } else {
                        CPAM_SetEnabled(slot->character, 1);
                    }
                    vfTransitionEnemySlotToInactive_s1(game, &(*slot));
                } else {
                    CHAR_SetRenderOpacity(slot->character, 1.0f);
                    CPAM_SetEnabled(slot->character, 1);
                    vfEnemySlotResetAndRestartCycle_s1(game, &(*slot));
                }
                vfApplyEnemySlotAxisOffsetDecay(index);
            } else {
                --slot->activityCounter;
            }
        }
    }
}

void vfApplyEnemySlotAxisOffsetDecay(uint8_t releasedSlot) {
    uint8_t i;
    const uint32_t bit = 1 << releasedSlot;
    for (i = 0; i < g_pFightStage->maxEnemies; ++i) {
        VFEnemySlot *slot = &(g_pFightStage->enemySlots[i]);
        if (slot->character && slot->state == 3 && (slot->activeMask & bit)) {
            uint8_t axis;
            for (axis = 0; axis < 7; ++axis) {
                if (slot->effectorEnemyMasks[axis] & bit) {
                    slot->effectorEnemyMasks[axis] &= ~bit;
                    slot->effectorGroundOffsets[axis] -= 0.12f;
                    if (axis == 2) {
                        slot->position.y -= 0.12f;
                        CHAR_SetWorldPosition(slot->character, &slot->position);
                    }
                }
            }
            slot->activeMask &= ~bit;
        }
    }
}

void vfTransitionUnteamedEnemySlotsToInactive(VFMAData *game) {
    if (game->flags & 4U) {
        uint8_t index;
        for (index = 0; index < 6; ++index) {
            if (game->characters[index] && !game->u1.slotTeamId[index] && index != game->playerSlot)
                vfTransitionEnemySlotToInactive_s1(game, game->battleMeta.groups[index]);
        }
    }
}

void vfActivateBlockedFormations(VFMAData *game, VFEnemySlot *slot) {
    uint8_t index;
    if (g_pFightStage->activeFightersByTeam[0] + g_pFightStage->activeFightersByTeam[1] == 6)
        return;
    for (index = 0; index < g_pFightStage->enemyCount; ++index) {
        VFFormationGroup *formation = &(g_pFightStage->formations[index]);
        if (!formation->state && formation->character && formation->character != ((Character *)(0xffffffffU)) && formation->slot->state == 1 &&
            formation->blockedBy == slot->character && formation->teamId == slot->teamId) {
            if (g_pFightStage->activeFightersByTeam[formation->teamId ^ 1] || g_pFightStage->teamRespawnTimer[formation->teamId ^ 1])
                vfActivateFormation(game, &(*formation));
        }
    }
}

void vfUpdateAliveCounters(VFMAData *game) {
    uint8_t alive[2];
    uint8_t normal[2];
    uint8_t index;
#if defined(SHENMUE_S1_SHC)
    uint8_t slot;
    const uint8_t *team;
    const uint8_t *activeTeam;
    FightingMotionWork **actor;
#else
    int16_t slot;
#endif
    uint8_t totalActive = g_pFightStage->activeFightersByTeam[0] + g_pFightStage->activeFightersByTeam[1];
    if (totalActive > 4) {
        while (totalActive > 4) {
            const uint8_t rank = vfPickOpponentSlotByPriority(game, 0);
            if (rank == 99)
                break;
            vfEnemySlotResetAndRestartCycle_s1(game, game->battleMeta.groups[rank]);
            --totalActive;
        }
    }
    alive[0] = alive[1] = normal[0] = normal[1] = 0;
#if defined(SHENMUE_S1_SHC)

    slot = 0;
    team = game->u1.slotTeamId;
    activeTeam = team;
    actor = game->actors;
    for (; slot < 6; ++slot, ++team, ++activeTeam, ++actor) {
        if (game->characters[slot] && !(game->actors[slot]->moveFlags & 0x20U)) {
            ++alive[*team];
            if (!((*actor)->motionFlags & 0x800U))
                ++normal[*activeTeam];
        }
    }
#else
    for (slot = 0; slot < 6; ++slot) {
        if (game->characters[((uint8_t)(slot))] && !(game->actors[((uint8_t)(slot))]->moveFlags & 0x20U)) {
            ++alive[game->u1.slotTeamId[slot]];
            if (!(game->actors[slot]->motionFlags & 0x800U))
                ++normal[game->u1.slotTeamId[slot]];
        }
    }
#endif
    for (index = 0; index < g_pFightStage->enemyCount; ++index) {
        uint8_t immediate;
        uint8_t activate;
        VFFormationGroup *formation = &(g_pFightStage->formations[index]);
        if ((!g_pFightStage->activeFightersByTeam[formation->teamId ^ 1] && !g_pFightStage->teamRespawnTimer[formation->teamId ^ 1]) || formation->state ||
            !formation->character || formation->character == ((Character *)(0xffffffffU)) || formation->blockedBy || formation->slot->state != 1 ||
            formation->contactType)
            continue;
        activate = 0;
        immediate = 0;
        if ((formation->waveFlags & 1U) && totalActive < 4)
            activate = 1;
        if (!activate && (game->battleType == 1 || game->battleType == 5) && !(formation->selectFlags & 0xa0U) && totalActive < 4)
            activate = 1;
        if (!activate && game->playerSlot != -1) {
            Vector3 position;
            float dx;
            float dz;
            float distance;
            float radius;
            if (formation->waveFlags & 8U)
                radius = 10.0f;
            else if (formation->waveFlags & 4U)
                radius = 7.0f;
            else if (formation->waveFlags & 2U)
                radius = 5.0f;
            else
                radius = 2.5f;
            CHAR_GetPosition(formation->character, &position);
            dx = position.x - game->actors[game->playerSlot]->position.x;
            dz = position.z - game->actors[game->playerSlot]->position.z;
            if ((distance = SHEN_SQRT(dx * dx + dz * dz)) < radius) {
                activate = 1;
                if (distance < 2.5f)
                    immediate = 1;
            }
        }
        if ((formation->waveFlags & 0x800U) && !normal[formation->teamId])
            activate = 1;
        if (activate != 1)
            continue;
        if (((uint8_t)(g_pFightStage->activeFightersByTeam[0] + g_pFightStage->activeFightersByTeam[1])) >= 4) {
            uint8_t rank;
            if (!immediate)
                continue;
            if ((rank = vfPickOpponentSlotByPriority(game, ((uint8_t)(formation->selectFlags)))) == 99) {
                if (g_pFightStage->activeFightersByTeam[0] + g_pFightStage->activeFightersByTeam[1] == 6)
                    continue;
            } else {
                vfEnemySlotResetAndRestartCycle_s1(game, game->battleMeta.groups[rank]);
            }
        }
        if (((uint8_t)(vfActivateFormation(game, &(*formation)))) == 1)
            ++alive[formation->teamId];
    }
    g_pFightStage->aliveByTeam[0] = alive[0];
    g_pFightStage->aliveByTeam[1] = alive[1];
}

bool vfActivateFormation(VFMAData *game, VFFormationGroup *formation) {
    const uint8_t index = ((uint8_t)(vfRegisterContactSlot_s1(game, formation->slot)));
    if (index == 99)
        return false;
    vfAssignNearestOpponents_s1(game);
    vfResetActorReactionStateForContact_s1(game, index);
    vfUpdateGuardLevel_s1(game, index);
    return true;
}

void vfAssignNearestOpponents_s1(VFMAData *game) {
    int8_t playerSlot;
    int8_t primaryEnemySlot;
    int8_t candidateSlot;
    uint8_t self;
    uint8_t other;
    int8_t pairSlots[6];
    float distances[6][6];
    int16_t relativeYaw[6][6];
    Vector2 sourcePosition;
    Vector2 targetPosition;
    playerSlot = game->playerSlot;
    primaryEnemySlot = -1;
    for (self = 0; self < 6; ++self) {
        int32_t index;
        pairSlots[self] = -1;
        for (index = 0; index < 6; ++index)
            distances[self][index] = 9999.0f;
    }
    for (self = 0; self < 6; ++self) {
        uint8_t sourceTeam;
        int16_t sourceFacing;
        FightingMotionWork *source;
        if (!game->characters[self])
            continue;
        source = game->actors[self];
        sourceTeam = game->u1.slotTeamId[self];
        sourceFacing = source->temporaryFacingAngle;
        sourcePosition.x = source->position.x;
        sourcePosition.y = source->position.z;
        if (game->u1.slotTeamId[self] == 1 && (game->battleMeta.waves[self]->selectFlags & 0xa0U) == 0)
            primaryEnemySlot = self;
        for (other = 0; other < 6; ++other) {
            if (other != self && game->characters[other] && game->u1.slotTeamId[other] != sourceTeam) {
                FightingMotionWork *target;
                target = game->actors[other];
                targetPosition.x = target->position.x;
                targetPosition.y = target->position.z;
                distances[self][other] = distances[other][self] = SHEN_SQRT((sourcePosition.x - targetPosition.x) * (sourcePosition.x - targetPosition.x) +
                    (sourcePosition.y - targetPosition.y) * (sourcePosition.y - targetPosition.y));
                relativeYaw[self][other] = sourceFacing - ArcTan2Fixed(sourcePosition.x - targetPosition.x, sourcePosition.y - targetPosition.y);
                relativeYaw[other][self] = target->temporaryFacingAngle - ArcTan2Fixed(targetPosition.x - sourcePosition.x, targetPosition.y - sourcePosition.y);
            }
        }
    }
    game->primaryTargetSlot = primaryEnemySlot;
    for (self = 0; self < 6; ++self) {
        FightingMotionWork *actor;
        uint8_t team;
        int16_t yawDelta;
        float bestDistance;
        uint8_t closeFront;
        if (!game->characters[self])
            continue;
        actor = game->actors[self];
        team = game->u1.slotTeamId[self];
        candidateSlot = -1;
        bestDistance = 9999.0f;
        closeFront = 0;
        if (self == playerSlot)
            yawDelta = game->partyFacingAngle - actor->temporaryFacingAngle;
        else
            yawDelta = 0;
        for (other = 0; other < 6; ++other) {
            float distance;
            if (!game->characters[other] || game->u1.slotTeamId[other] == team)
                continue;
            distance = distances[self][other];
            if (!yawDelta) {
                if ((game->actors[other]->moveFlags & 0x20U) != 0)
                    distance = 9998.8998f;
            }
            if ((int16_t)(relativeYaw[self][other] + yawDelta) >= -9100 && (int16_t)(relativeYaw[self][other] + yawDelta) <= 9100 && distance < 3.0f) {
                if (!closeFront || bestDistance > distance) {
                    candidateSlot = other;
                    bestDistance = distance;
                    closeFront = 1;
                }
            } else if (!closeFront && bestDistance > distance) {
                candidateSlot = other;
                bestDistance = distance;
            }
        }
        if (candidateSlot != -1) {
            if ((int8_t)actor->pairedFighterId == -1 ||
                (!(candidateSlot == (int8_t)actor->pairedFighterId && game->characters[candidateSlot] == actor->u13.pairedCharacter) &&
                    *((const uint32_t *)(&actor->deferredPairAction)) == 0 && ((actor->hitStateFlags2 | actor->hitFlags) & 0xc0000U) == 0 &&
                    ((actor->motionFlags | actor->hitStateFlags) & 0xc00U) == 0))
                vfSetPairedFighter(game, self, candidateSlot);
        }
        pairSlots[self] = actor->pairedFighterId;
    }
    for (self = 0; self < 6; ++self) {
        FightingMotionWork *actor;
        uint8_t mode;
        int8_t nearestGroundedEnemy;
        int8_t nearestAlly;
        int8_t nearestEnemy;
        float nearestGroundedEnemyDistance;
        float nearestAllyDistance;
        float nearestEnemyDistance;
        int8_t playerPair;
        if (!game->characters[self])
            continue;
        actor = game->actors[self];
        if ((actor->motionFlags & 0x2000000U) != 0 && actor->targetingCharacter && actor->u1.target && (actor->u1.target->moveFlags & 0x20U) == 0) {
            pairSlots[self] = actor->targetSlotIndex;
            continue;
        }
        if (playerSlot == -1 || !game->characters[playerSlot] || self == playerSlot)
            continue;
        if (self == primaryEnemySlot) {
            pairSlots[self] = playerSlot;
            continue;
        }
        if (game->u1.slotTeamId[self] == 1) {
            if (primaryEnemySlot == -1)
                mode = 0;
            else if (candidateSlot == playerSlot && distances[playerSlot][primaryEnemySlot] < 4.0f)
                mode = 1;
            else
                continue;
        } else {
            mode = 2;
        }
        nearestGroundedEnemy = -1;
        nearestAlly = -1;
        nearestEnemy = -1;
        nearestGroundedEnemyDistance = 9999.0f;
        nearestAllyDistance = 9999.0f;
        nearestEnemyDistance = 9999.0f;
        playerPair = game->actors[playerSlot]->pairedFighterId;
        for (other = 0; other < 6; ++other) {
            float distance;
            float playerDistance;
            if (!game->characters[other] || other == playerSlot || (game->actors[other]->moveFlags & 0x20U) != 0)
                continue;
            distance = distances[self][other];
            playerDistance = distances[playerSlot][other];
            if (game->u1.slotTeamId[other] == 1 && nearestGroundedEnemyDistance > playerDistance && (game->actors[other]->hitFlags & 0x80000U) == 0 &&
                (game->actors[other]->hitStateFlags & 0x800U) == 0) {
                nearestGroundedEnemy = other;
                nearestGroundedEnemyDistance = playerDistance;
            }
            if (!game->u1.slotTeamId[other] && nearestAllyDistance > distance) {
                nearestAllyDistance = distance;
                nearestAlly = other;
            }
            if (game->u1.slotTeamId[other] == 1 && other != playerPair && nearestEnemyDistance > distance) {
                nearestEnemyDistance = distance;
                nearestEnemy = other;
            }
        }
        switch (mode) {
        case 0:
            if (nearestGroundedEnemy != -1 && nearestAlly != -1) {
                if (self == nearestGroundedEnemy && distances[self][nearestAlly] > 1.5f)
                    pairSlots[self] = playerSlot;
                else
                    pairSlots[self] = nearestAlly;
            }
            break;
        case 1:
            if (nearestAlly != -1)
                pairSlots[self] = nearestAlly;
            break;
        case 2:
            if (nearestEnemy != -1 && distances[self][pairSlots[self]] > 1.5f)
                pairSlots[self] = nearestEnemy;
            break;
        }
    }
    for (self = 0; self < 6; ++self) {
        FightingMotionWork *actor;
        int8_t target;
        if (!game->characters[self])
            continue;
        target = pairSlots[self];
        actor = game->actors[self];
        if (target != -1 && game->characters[target] && (target != actor->targetSlotIndex || game->characters[target] != actor->targetingCharacter))
            vfAssignPrimaryTarget_s1(game, self, target);
    }
}

void vfSetPairedFighter(VFMAData *game, uint8_t selfId, uint8_t pairedFighterId) {
    VFActor *self = &(*game->actors[selfId]);
    Character *previous;
    self->pairedFighterId = pairedFighterId;
    self->pairedActor = game->actors[pairedFighterId];
    previous = self->FMW_U13 pairedCharacterCache;
    self->FMW_U13 pairedCharacterCache = game->characters[pairedFighterId];
    if (previous != self->FMW_U13 pairedCharacterCache)
        self->contactDecisionMask = 0;
}

#endif
