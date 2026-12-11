#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vfma_dc.h"
#include "s1/motion_dc.h"
#include "s1/player_control_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/ui_dc.h"
#include "platform/dc/particles_dc.h"
#include "s1/task/effe_instances_dc.h"

Character *g_vfWantsCamera = nullptr;
uint16_t g_vfPostBtlWaitFrms = 0;
VFFightEffectFade g_vfFightEffectFades[10] = {0};

void vfReleaseFightEffects() {
    {
    size_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < sizeof(g_vfFightEffectFades) / sizeof(g_vfFightEffectFades[0]); ++arrayIndex0) {
        VFFightEffectFade *effect = &g_vfFightEffectFades[arrayIndex0];

        if ((*effect).instance != -1) {
            const uint8_t index = ((uint8_t)((*effect).instance));
            EFFE_StopInstance(0, index);
            EFFE_ReleaseInstance(0, index);
        }
    
    }
}
}

void vfFadeFightEffects() {
    {
    size_t arrayIndex1;
    for (arrayIndex1 = 0; arrayIndex1 < sizeof(g_vfFightEffectFades) / sizeof(g_vfFightEffectFades[0]); ++arrayIndex1) {
        VFFightEffectFade *effect = &g_vfFightEffectFades[arrayIndex1];

        uint8_t index;
        if ((*effect).instance == -1)
            continue;
        (*effect).opacity -= 0.024999999f;
        if ((*effect).opacity < 0.0f)
            (*effect).opacity = 0.0f;
        --(*effect).frames;
        index = ((uint8_t)((*effect).instance));
        if (!(*effect).frames) {
            EFFE_StopInstance(0, index);
            EFFE_ReleaseInstance(0, index);
            (*effect).instance = -1;
        } else {
            EFFE_SetInstanceSpawnProbability(0, index, (*effect).opacity);
        }
    
    }
}
}

void vfUpdateInputTimers(VFMADataPrefix *game) {
    uint8_t index;
    if (game->guardEffectTimer != 0xffffffffU && ((uint32_t)(game->state)) < 4)
        --game->guardEffectTimer;
    if (g_vfBattleSoundParameter)
        --g_vfBattleSoundParameter;
    if (game->soundResetTimer)
        --game->soundResetTimer;
    if (game->soundTimer)
        --game->soundTimer;
    if (game->soundFrames)
        --game->soundFrames;
    vfFadeFightEffects();
    for (index = 0; index < 4; ++index) {
        if (game->characters[index] && game->actors[index]->hpRegenerationFrames < 65000)
            ++game->actors[index]->hpRegenerationFrames;
    }
}

void vfm_Callback_FightTaskEntry_Callback(TaskData *data) {
    int32_t index;
    VFMADataPrefix *const game = ((VFMADataPrefix *)(data));
    MapControlData * map;
    Task * film;

    {
        VFEnemySlot *slot;
        for (slot = &g_vfEnemySlots[0]; slot != &g_vfEnemySlots[0] + sizeof(g_vfEnemySlots) / sizeof(g_vfEnemySlots[0]); ++slot) {
            if (slot->character)
                slot->updateFlags &= 0xfeU;
        }
    }
    for (index = 0; index < 4; ++index) {
        if (game->characters[index])
            game->actors[index]->triggerState &= 0xfffff0ffU;
    }
    if (((uint32_t)(game->state)) < 4) {
        {
            size_t callbackIndex;
            for (callbackIndex = 0; callbackIndex < sizeof(kFightActorCallbacks) / sizeof(kFightActorCallbacks[0]); ++callbackIndex) {
                VFActorCallback callback = kFightActorCallbacks[callbackIndex];
            { int32_t index = 0;
for (; index < 4; ++index) {
                if (game->characters[index])
                    callback(game->actors[index]);
            }
}
        }
    }
        }
    vfUpdateInputTimers(game);
    map = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    film = map->filmTask;
    switch (game->state) {
    case 0:
        game->frameCount = 0;
        game->u.flags = 0;
        game->guardEffectTimer = game->guardEffectSeconds == 0xffffffffU ? 0xffffffffU : game->guardEffectSeconds * 30U;
        game->savedFilmExtent = FILM_GetExtent(film);
        if (game->savedFilmExtent != 0.0f)
            FILM_SetExtent(film, 0, ((int32_t)(game->savedFilmExtent)));
        game->state = 1;
        game->helpIconId = ((uint8_t)(UI_GetDefaultHelp(1)));
        if (game->helpIconId != 16)
            UI_SetDefaultHelp(21, 0);
        SHEN_ATTR(fallthrough);
    case 1:
        game->state = 2;
        vfgwResetGauge(game->actors[game->playerSlot]);
        SHEN_ATTR(fallthrough);
    case 2:
        if (FILM_GetExtent(film) != 0.0f)
            break;
        { uint8_t index = 0;
for (; index < 4; ++index) {
            if (game->characters[index])
                vfUpdateGuardLevel(game, index);
        }
}
        game->state = 3;
        SHEN_ATTR(fallthrough);
    case 3:
        vfUpdateRenderOpacityForAll(game);
        vfUpdateDefeatAndRecycleSlotsOnDownedActors(game);
        vfUpdateReadyFormations(game);
        { uint8_t index = 0;
for (; index < 4; ++index) {
            if (game->characters[index] && !(game->actors[index]->moveFlags & 0x20U))
                vfUpdateActorAnimation(game, index);
        }
}
        vfUpdateBattleCamTargets(game);
        if ((!g_vfActiveByTeam[0] && !g_vfRemainingByTeam[0]) || (!g_vfActiveByTeam[1] && !g_vfRemainingByTeam[1])) {
            {
    size_t arrayIndex2;
    for (arrayIndex2 = 0; arrayIndex2 < sizeof(g_vfFormationGroups) / sizeof(g_vfFormationGroups[0]); ++arrayIndex2) {
        VFFormationGroup *formation = &g_vfFormationGroups[arrayIndex2];

                if ((*formation).character && (*formation).state == 1)
                    (*formation).state = 3;
            
    }
}
            game->state = 4;
        } else if (!game->guardEffectTimer) {
            uint8_t results[2];
            if (!g_vfAliveByTeam[1]) {
                results[0] = g_vfAliveByTeam[0] ? 3 : 4;
                results[1] = g_vfAliveByTeam[0] ? 2 : 4;
            } else if (!g_vfAliveByTeam[0]) {
                results[0] = 2;
                results[1] = 3;
            } else if (g_vfActiveByTeam[0] > g_vfActiveByTeam[1]) {
                results[0] = 6;
                results[1] = 5;
            } else if (g_vfActiveByTeam[0] < g_vfActiveByTeam[1]) {
                results[0] = 5;
                results[1] = 6;
            } else {
                results[0] = 7;
                results[1] = 7;
            }
            {
    size_t arrayIndex2;
    for (arrayIndex2 = 0; arrayIndex2 < sizeof(g_vfFormationGroups) / sizeof(g_vfFormationGroups[0]); ++arrayIndex2) {
        VFFormationGroup *formation = &g_vfFormationGroups[arrayIndex2];

                if ((*formation).character && (*formation).state == 1)
                    (*formation).state = results[(*formation).teamId];
            
    }
}
            game->state = 4;
        }
        vfmaUpdateActorTriggerFlags(game);
        {
    size_t arrayIndex2;
    for (arrayIndex2 = 0; arrayIndex2 < sizeof(g_vfEnemySlots) / sizeof(g_vfEnemySlots[0]); ++arrayIndex2) {
        VFEnemySlot *slot = &g_vfEnemySlots[arrayIndex2];

            if ((*slot).character && (*slot).state == 3) {
                (*slot).activeMask &= ~8U;
                if ((*slot).activeMask & 4U)
                    (*slot).activeMask |= 8U;
                (*slot).activeMask &= ~4U;
            }
        
    }
}
        vfUpdateEnemySlotFormationAndYaw(game);
        vfgwUpdateGauge(game->actors[game->playerSlot]);
        break;
    case 4:
        vfgwUpdateGauge(game->actors[game->playerSlot]);
        game->state = 5;
        break;
    case 5:
        vfgwUpdateGauge(game->actors[game->playerSlot]);
        game->state = 6;
        break;
    case 6:
        game->state = 7;
        vfgwUpdateGauge(game->actors[game->playerSlot]);
        break;
    case 7: {
        uint8_t settled = 0;
        { int32_t index = 0;
for (; index < 4; ++index) {
            if (!game->characters[index]) {
                ++settled;
                continue;
            }
            {
const FightingMotionWorkPrefix *const actor = game->actors[index];
            const MotionInformationPrefix *const motion = MOTN_getMOTM(game->characters[index]);
            if (!(motion->motionFlags & 0x400U) &&
                (!(actor->u10.cameraStateFlags & 0x40000U) || actor->motion->primaryEndFrame <= actor->motion->cameraPresetMetric))
                ++settled;
        
}
}
}
        if (settled == 4) {
            game->state = 8;
            g_vfPostBtlWaitFrms = 30;
        }
        vfgwUpdateGauge(game->actors[game->playerSlot]);
        break;
    }
    case 8:
        if (--g_vfPostBtlWaitFrms == 0) {
            game->state = 9;
            if (shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 1)
                g_playerStats.vfHpRegenerationProfile = 0;
            else
                ++g_playerStats.vfHpRegenerationProfile;
        }
        break;
    case 9:
        g_vfWantsCamera = nullptr;
        CAME_SetLookAtEnabled(0);
        SetNewAuthorGameState(9);
        SetNewAuthorGameState(0);
        shenUpdateInputsInto(game->inputBuffer);
        PADC_ReleaseEntry(game->padCapture);
        if (game->inputLockOnStart == 1)
            ryoReleaseControlBlock();
        vfRestoreFightCharacters(game);
        vfReleaseFightEffects();
        vfFreeStageObjects();
        vfFreeFightStyles();
        ReleaseParticleChannelTextures();
        HLib_DestroyTask(game->gameInfoTask);
        HLib_DestroyTask(game->collisionTask);
        HLib_DestroyCurrentTask();
        g_bIsFighting = 0;
        UI_SetDefaultHelp(((int8_t)(game->helpIconId)), 0);
        if (game->savedFilmExtent != 0.0f)
            FILM_SetExtent(film, 1, ((int32_t)(game->savedFilmExtent)));
        return;
    default:
        break;
    }
    ++game->frameCount;
    {
    size_t arrayIndex3;
    for (arrayIndex3 = 0; arrayIndex3 < sizeof(g_vfEnemySlots) / sizeof(g_vfEnemySlots[0]); ++arrayIndex3) {
        VFEnemySlot *slot = &g_vfEnemySlots[arrayIndex3];

        if (!(*slot).character)
            continue;
        if ((*slot).tickFrames < 65500)
            ++(*slot).tickFrames;
        if ((*slot).updateFlags & 1U) {
            if ((*slot).fighter) {
                motCalcDeltaXZFromAnimTime((*slot).motion, (*slot).fighter->knockbackStrength * 1.0f, &(*slot).fighter->moveDelta);
            } else {
                Vector3 scratch;
                motCalcDeltaXZFromAnimTime((*slot).motion, 1.0f, &scratch);
            }
        }
    
    }
}
    vfQueueVoiceReaction(game);
    HLib_TransferTaskData(game->task, game->gameInfoTask);
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const VFActorCallback kFightActorCallbacks[] = {
    vfUpdateWorldTransformAndFacingAngle, vfUpdateMain, vfmaUpdateNextReaction, vfResolvePairInteraction, vfUpdatePoseWithSfx, vfApplyYawRecursive};
#endif
