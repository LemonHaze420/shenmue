#include "shenmue_dc.h"
#define VFCOLLISION_COUNTER_EVENT_VALUE(name) name
#define VFSTATE_MACHINE_RESULT_VALUE(name) name
#define VFSTATE_MACHINE_RESULT_PREFIXED(name) VFStateMachineResult_##name
#define VF_RUN_REACTION_STATE_MACHINE(actor) RunReactionStateMachine(actor)
#include "enhancements/misc_mods_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vfma_dc.h"

void vfResetReactionQueueSlots(FightingMotionWorkPrefix *actor) {
    actor->reactionSlotPrimary = actor->reactionRingTail;
    actor->reactionSlotSecondary = actor->reactionRingTail;
    actor->reactionSlotCurrent = actor->reactionRingTail;
}

void vfResetActorReactionStateForContact(VFMADataPrefix *game, uint8_t index) {
    vfInitActorFromBattleSlot(game, index);
    vfResetActorReactionQueue(game->actors[index]);
    vfResetActorCombatRuntimeState(game, index);
    if (game->playerCharacter && game->characters[index] == game->playerCharacter)
        game->playerSlot = ((int8_t)(index));
}
#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/vf_internal_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
void EnqueueWZOG();

VFMAData *g_pFightMain = nullptr;

SHEN_INLINE constexpr SHEN_ARRAY(int32_t, 17, g_vfPadCommandFlags) = {0, 8, 1, 0, 0, 0, 0x4000, 0x40000000, 0, 4, 2, 0, 0x20, 0x10, 0x80, 0x40, -1};

SHEN_INLINE constexpr SHEN_ARRAY(int32_t, 17, g_vfSlotCommandFlags) = {0, 8, 1, 0, 0, 0, 0x4000, 0, 0, 4, 2, 0x100, 0x20, 0x10, 0x80, 0x40, -1};

SHEN_INLINE constexpr SHEN_ARRAY(uint16_t, 8, g_vfCameraSectors) = {0x20, 0xa0, 0x80, 0x90, 0x10, 0x50, 0x40, 0x60};

SHEN_INLINE constexpr SHEN_ARRAY(uint16_t, 16, g_vfCameraYawAngles) = {
    0x8001, 0x0000, 0x8001, 0x8001, 0x4000, 0x2000, 0x6000, 0x6000, 0xc001, 0xe001, 0xa001, 0xa001, 0x8001, 0x0000, 0x8001, 0x8001};

uint32_t vfAssignPadInfoFor(const VFActor *actor, uint8_t useSlotFlags);

uint16_t vfFindInputResponse(uint8_t slot);

void vfQueueReactionFlagsForFrame(VFActor *actor, uint8_t clearDiff);

void vfClampReactionQueueLength(VFActor *actor);

void vfUpdateDeferredReactionPriority(VFActor *actor, uint8_t index);

void vfUpdateReactionOverrideState(VFActor *actor);

void vfResetReactionProgram(VFActor *actor);

VFStateMachineResult vfHandleSavedCharRootPosReaction(VFActor *actor);

VFStateMachineResult vfRunReactionFromPrimary(VFActor *actor);

VFStateMachineResult vfHandlePriorityReactionFlags(VFActor *actor);

VFStateMachineResult vfUpdateReactionQueueState(VFActor *actor);

bool vfIsQueuedReactionReady(VFActor *actor);

VFStateMachineResult vfRunReactionFromSecondary(VFActor *actor);

bool vfIsYawWithin(int32_t yaw, int32_t center, int16_t range);

void vfSyncReactionSlotsToTail(VFActor *actor);

int8_t vfFindCameraSectorIndex(uint16_t flags);

int32_t vfGetFacingCameraSector(int16_t yaw);

int32_t vfGetMaskCameraYaw(uint16_t mask);

int32_t vfGetMaskCameraYawOffset(VFActor *actor, uint16_t mask);

void vfResetActorReactionQueue(FightingMotionWork *actor) {
    actor->u4.midFrameQueuedReactionAction = 0;
    actor->u5.endFrameQueuedReactionAction = 0;
    actor->activeContactCount = 0;
    actor->moveFlags |= 0x4000000U;
    actor->reactionStateFlags = 0;
    actor->reactionResumeProgramCounter = nullptr;
    actor->rootReactionVmProgramCounter = nullptr;
#if defined(SHENMUE_S1_SHC)
    actor->deferredPriorityPending = 0;
    actor->rewindReactionQueueTail = 0;
#else
    actor->otherPriorityFlags = 0;
#endif
    actor->delayedReactionTimer = 0;
    actor->delayedReactionFramesRemaining = 0;
    actor->delayedReactionStateActive = 0;
    actor->inputAliasMaskA = 0;
    actor->inputAliasMaskB = 0;
    actor->reactionRingHead = 1;
    actor->reactionRingTail = 1;
    actor->inputHistory[0].mask = actor->inputFlags;
    actor->inputHistory[0].sectorMask = actor->inputFlags;
    actor->inputHistory[0].directionMask = actor->inputFlags;
    vfSyncReactionSlotsToTail(actor);
}

#if defined(SHENMUE_S1_SHC)
void vfmaUpdateNextReactionCallback(VFActor *actor) {
    vfmaUpdateNextReaction(actor);
}
#endif

void vfmaUpdateNextReaction(VFActor *actor) {
    uint16_t sector;
    uint8_t selection;
    uint8_t slotIndex;
    uint8_t inputMode;
    VFMAData *game;
    uint8_t inputConsumed = false;
    actor->previousReactionAnimationId = actor->previousAnimationEndFrame = 0xffff;
    actor->pairProcessedMask = 0;
    actor->reactionQueuePhase = 0;
    game = actor->game;
    if ((game->gameFlags & 0x20U) != 0 || game->state != VFS_InBattle)
        return;
    slotIndex = actor->slotIndex;
    inputMode = game->slotHpPoolMode[slotIndex];
    if ((game->gameFlags & 0x400000U) != 0) {
        if (slotIndex == 0 && (game->flags & DisableRankUpdate) != 0 && (g_inputState.slots[0].pressedPriority & 0x606U) != 0)
            game->gameFlags &= ~0x400000U;
        else
            inputMode = 1;
    }
    switch (inputMode) {
    case 0: {
        int32_t eventStopActive;
        uint8_t sequenceStarted;
        if ((game->gameFlags & 0x40000U) != 0)
            actor->inputFlags = (uint16_t)vfAssignPadInfoFor(actor, 0);
        else
            actor->inputFlags |= vfAssignPadInfoFor(actor, 0);
        if ((actor->inputFlags & 0xf0U) == 0xf0U) {
            actor->inputFlags &= 0xff0fU;
            actor->inputFlags |= 0x4000U;
        }
        sequenceStarted = false;
        eventStopActive = GetScenarioFlagOrStat(11, 0x320);
        if ((game->flags & FreeBattleIntroActive) != 0) {
            if (((g_inputState.slots[0].pressedPriority & 0x200U) != 0 || (game->flags & ExitConfirmPending) != 0) && (game->flags & SequenceCooldown) == 0) {
                shenRefreshUI();
                EnqueueSICN(0x401, 1);
                game->flags &= ~(FreeBattleIntroActive | ExitConfirmPending);
                sequenceStarted = inputConsumed = true;
            }
        } else if (game->battleType == 4 && (game->flags & 0x3bU) == 0 && (g_inputState.slots[0].pressedPriority & g_vfConfirmButtonMask) != 0 &&
            game->frameCount > 15 && (game->flags & SequenceCooldown) == 0 && !eventStopActive) {
            CAME_SetShakeParameters(0.0f, 0.0f, 0.0f);
            EnqueueWZOG();
            figpResolveAnimID(game);
            SICN_SetUiStateBits(0x823, 1);
            game->flags |= FreeBattleIntroActive;
            sequenceStarted = true;
        }
        if ((game->flags & FreeBattleExitActive) != 0 && ((g_inputState.slots[0].pressedPriority & 0x200U) != 0 || (game->flags & ExitConfirmPending) != 0) &&
            (game->flags & SequenceCooldown) == 0) {
            EnqueueEWZO(1, 0, 0);
            game->flags &= ~(FreeBattleExitActive | ExitConfirmPending);
            PAUS_ClearFreeState();
            SICN_SetUiStateBits(0x401, 1);
            inputConsumed = true;
            CAME_SetLookAroundEnabled(1);
            sequenceStarted = true;
        }
        if (sequenceStarted == true) {
            game->flags |= SequenceCooldown;
            game->cooldownSequenceFrames = 4;
            PAUS_SetFreeState();
        } else if ((game->flags & SequenceCooldown) != 0) {
            if (((int16_t)(game->cooldownSequenceFrames)) > 0) {
                --game->cooldownSequenceFrames;
            } else {
                game->flags &= ~SequenceCooldown;
                PAUS_ClearFreeState();
            }
        }
        if ((game->flags & 0x3bU) == 0) {
            if ((actor->triggerMask & 0x100U) != 0) {
                if ((actor->inputFlags & 0xf7U) == 0)
                    actor->cameraActiveCounterFrames = ((int16_t)(actor->cameraActiveCounterFrames + 1));
                else
                    actor->cameraActiveCounterFrames = 0;
            }
            if (((actor->triggerMask & 0x100U) != 0 || actor->game->battleType == 4) && (actor->inputFlags & 0x4000000fU) == 0) {
                if ((uint16_t)actor->cameraIdleCounterFrames < 0xffff)
                    actor->cameraIdleCounterFrames = ((int16_t)(actor->cameraIdleCounterFrames + 1));
            } else {
                actor->cameraIdleCounterFrames = 0;
            }
        } else {
            actor->cameraActiveCounterFrames = 0;
            actor->cameraIdleCounterFrames = 0;
        }
        break;
    }
    case 1:
        break;
    case 2:
        actor->inputFlags = vfFindInputResponse(1);
        break;
    case 3:
        actor->inputFlags = vfFindInputResponse(2);
        break;
    case 4:
        actor->inputFlags = vfFindInputResponse(3);
        break;
    case 5:
        break;
    case 6:
        actor->inputFlags = 0;
        break;
    }
    if ((game->flags & (PlayerAggro | FreeBattleExitPrompt | FreeBattleIntroActive | FreeBattleExitActive | BattleCamUiLock)) != 0)
        actor->inputFlags = 0;
    {
        const int8_t inputSector = vfFindCameraSectorIndex(actor->inputFlags);
        const int32_t facingSector = vfGetFacingCameraSector(actor->facingYaw);
        actor->moveAngleTableIndex = (int8_t)((inputSector - facingSector + 8) & 7);
    }
    sector = actor->inputFlags;
    if ((sector & 0xf0U) != (actor->previousCameraControlFlags & 0xf0U) || (actor->hitStateFlags & 0x100U) == 0 || ((actor->hitStateFlags & 0x400U) | 0x800U) != 0 ||
        ((actor->hitStateFlags2 & 0x1d010U) | 0xe0000U) != 0)
        actor->moveState = ((int8_t)(actor->slotIndex == ((uint8_t)(game->playerSlot)) && (game->gameFlags & 0x400000U) == 0 ? actor->moveAngleTableIndex :
                                                                                                                              vfFindCameraSectorIndex(actor->inputFlags)));
    actor->cameraAngle = vfGetMaskCameraYaw(sector);
    actor->cameraYaw = vfGetMaskCameraYaw(sector) - ReturnCurrentFixed16Angle();
    actor->cameraAngleOffset = vfGetMaskCameraYawOffset(actor, sector);
    if (actor->fightStyleIndex == 0) {
        game->partyFacingAngle = ((int16_t)(actor->temporaryFacingAngle));
        if ((sector & 0xf0U) != 0) {
            if (((uint16_t)(game->partyFacingFrames)) < 30)
                ++game->partyFacingFrames;
            if (((uint16_t)(game->partyFacingFrames)) > 15)
                game->partyFacingAngle = actor->cameraYaw;
        } else if (((uint16_t)(game->partyFacingFrames)) > 0) {
            --game->partyFacingFrames;
        }
    }
    actor->reactionOverrideActive = 0;
    vfQueueReactionFlagsForFrame(&((*actor)), inputConsumed);
    vfUpdateReactionOverrideState(&((*actor)));
    actor->inputAliasMaskA = 32;
    actor->inputAliasMaskB = 16;
    vfUpdateDeferredReactionPriority(&((*actor)), 0);
    selection = (actor->hitStateFlags2 & 0x800U) == 0 ? 1U : 0U;
    if ((actor->groundContactFlags & 1) == 0)
        selection |= 2U;
    if ((actor->inputMask & 0x20) == 0)
        selection |= 4U;
    if ((actor->moveFlags & 2U) == 0)
        selection |= 8U;
    actor->hitReactionAnimSelectFlags = ((int8_t)(selection));
    if ((actor->moveFlags & 0x20U) != 0) {
        if ((actor->moveFlags & 0x10U) == 0 && (actor->hitStateFlags2 & 1U) == 0)
            *((uint32_t *)(&actor->nextAction)) = 0x1000000;
        return;
    }

    if (actor->currentAnimationEndFrame >= ((uint16_t)(actor->reactionEndFrame - 1U)) && actor->FMW_U5 endFrameQueuedReactionActionWord) {
        *((uint32_t *)(&actor->nextAction)) = actor->FMW_U5 endFrameQueuedReactionActionWord;
        actor->FMW_U4 midFrameQueuedReactionActionWord = 0;
        actor->FMW_U5 endFrameQueuedReactionActionWord = 0;
        return;
    }
    if (actor->currentAnimationEndFrame >= ((uint16_t)(actor->reactionMidFrame - 1U)) && actor->FMW_U4 midFrameQueuedReactionActionWord) {
        *((uint32_t *)(&actor->nextAction)) = actor->FMW_U4 midFrameQueuedReactionActionWord;
        actor->FMW_U4 midFrameQueuedReactionActionWord = 0;
        actor->FMW_U5 endFrameQueuedReactionActionWord = 0;
        return;
    }
    if (!(uint8_t)vfIsQueuedReactionReady(actor))
        return;
    if (vfUpdateReactionQueueState(&((*actor))) == VFSTATE_MACHINE_RESULT_PREFIXED(YieldToCaller))
        return;
    if (actor->reactionResumeProgramCounter) {
        if (actor->delayedReactionTimer != 0) {
            if (actor->delayedReactionTimer == 0x7fffU) {
                if (vfRunReactionFromPrimary(actor) == VFSTATE_MACHINE_RESULT_PREFIXED(YieldToCaller))
                    return;
                vfSyncReactionSlotsToTail(actor);
                return;
            }
            if (((uint16_t)(actor->currentAnimationEndFrame + 1U)) < actor->delayedReactionTimer)
                return;
            actor->delayedReactionTimer = 0;
            if (vfRunReactionFromPrimary(actor) == VFSTATE_MACHINE_RESULT_PREFIXED(YieldToCaller))
                return;
            vfSyncReactionSlotsToTail(actor);
            return;
        }
        if (actor->delayedReactionStateActive != 0) {
            if (vfRunReactionFromPrimary(actor) == VFSTATE_MACHINE_RESULT_PREFIXED(YieldToCaller))
                return;
            vfSyncReactionSlotsToTail(actor);
            return;
        }
    }
    if ((actor->reactionOverrideActive & 1) != 0) {
        if (!actor->rootReactionVmProgramCounter && !actor->reactionVmProgramCounter) {
            vfClampReactionQueueLength(&((*actor)));
            return;
        }
    } else if ((actor->reactionStateFlags & 4) != 0) {
        vfClampReactionQueueLength(&((*actor)));
    }
    actor->rewindReactionQueueTail = 0;
    actor->reactionQueuePhase = 1;
    while (((uint8_t)(actor->reactionRingTail)) != actor->reactionRingHead) {
        uint16_t flags;
        actor->inputMask = ((int16_t)(actor->inputHistory[((uint8_t)(actor->reactionRingTail))].mask));
        actor->inputPressed = actor->inputHistory[((uint8_t)(actor->reactionRingTail))].pressed;
        actor->field6c4 = actor->inputHistory[((uint8_t)(actor->reactionRingTail))].released;
        flags = actor->inputPressed;
        vfUpdateDeferredReactionPriority(&((*actor)), 1);
        actor->reactionRingTail = ((int8_t)((((uint8_t)(actor->reactionRingTail)) + 1) & 31));
        actor->reactionConditionFlags = 0;
        if ((actor->inputPressed & 1U) != 0)
            actor->reactionConditionFlags |= 1U;
        if ((actor->inputPressed & 2U) != 0)
            actor->reactionConditionFlags |= 2U;
        if ((actor->inputPressed & 8U) != 0)
            actor->reactionConditionFlags |= 8U;
        if ((actor->inputPressed & 4U) == 4U)
            actor->reactionConditionFlags |= 0x10U;
        if (actor->reactionConditionFlags) {
            if ((actor->inputPressed & 0x100U) == 0x100U)
                actor->reactionConditionFlags |= 4U;
            else
                actor->reactionConditionFlags &= ~4U;
        }
        if (actor->reactionConditionFlags) {
            if ((actor->moveFlags & 0x10U) != 0)
                actor->reactionConditionFlags |= 0x500U;
            if (vfHandleSavedCharRootPosReaction(&((*actor))) == VFSTATE_MACHINE_RESULT_PREFIXED(YieldToCaller))
                return;
            if (actor->reactionChainFrames > 0)
                return;
        }
        if ((actor->reactionOverrideActive & 1) == 0 && (flags & 7U) == 0 && (actor->inputPressed | actor->releasedInputMask) != 0) {
            actor->reactionConditionFlags = 0;
            if (vfRunReactionFromSecondary(actor) == VFSTATE_MACHINE_RESULT_PREFIXED(YieldToCaller))
                return;
        }
    }
    if (actor->rewindReactionQueueTail)
        actor->reactionRingTail = ((int8_t)(actor->savedReactionQueueTail));
    actor->reactionQueuePhase = 2;
    if ((actor->reactionOverrideActive & 1) != 0)
        return;
    if ((actor->hitStateFlags2 & 0x1000U) != 0)
        return;
    if ((actor->motionFlags & 0x00800000U) != 0) {
        if ((actor->inputFlags & 0x40U) != 0)
            actor->facingAngle -= 1024;
        else if ((actor->inputFlags & 0x80U) != 0)
            actor->facingAngle += 1024;
        return;
    }
    if ((actor->inputFlags & 0x1000U) != 0) {
        if ((actor->inputFlags & 0xc0U) != 0)
            *((uint32_t *)(&actor->nextAction)) = 0x2c000000U;
        else if ((actor->stateFlags & 0x0cU) != 0)
            *((uint32_t *)(&actor->nextAction)) = 0x27000000U;
        else
            *((uint32_t *)(&actor->nextAction)) = 0x01000000U;
        return;
    }
    if ((actor->inputFlags & 0x2000U) != 0) {
        *((uint32_t *)(&actor->nextAction)) = 0x2b000000U;
        return;
    }
    actor->followupState = 0;
    actor->forcedTurnState = 0;
    actor->u11.field96c = 0;
    if ((actor->motionFlags & 0x08000000U) == 0 || (actor->hitFlags & 4U) == 0) {
        uint8_t index;
        float range;
        uint8_t nearbyEnemy;
        if ((actor->inputFlags & 0x4000U) != 0 && (game->flags & 0x3bU) == 0) {
            if (actor->slotIndex == (uint8_t)game->playerSlot) {
                if (game->runningCooldownFrames != 0)
                    goto checkMotion;
                if (game->runningFrames < 0xfde8)
                    ++game->runningFrames;
                if (game->runningFrames > 300
#if SHENMUE_DC_MODS
                    && !MOD_ENABLED(InfiniteStamina)
#endif
                ) {
                    actor->followupState = 2;
                    game->runningFrames = 0;
                    game->runningCooldownFrames = 60;
                } else {
                    actor->followupState = 3;
                }
            } else {
                actor->followupState = 3;
            }
            *((uint32_t *)(&actor->nextAction)) = 0x26000000U;
            return;
        }
checkMotion:
        if ((actor->motionFlags & 0x08000000U) != 0 && (actor->hitFlags & 4U) == 0 && (actor->hitFlags & 0x400U) == 0) {
            actor->followupState = 2;
            *((uint32_t *)(&actor->nextAction)) = 0x26000000U;
            return;
        }
        range = (actor->hitStateFlags2 & 0x400U) != 0 && (actor->motionFlags & 0x08000000U) != 0 ? 3.7f : 4.0f;
        nearbyEnemy = false;
        for (index = 0; index < kBattleSlots; ++index) {
            if (index != slotIndex && game->characters[index] && game->VFMAD_U1 slotTeamId[index] != game->VFMAD_U1 slotTeamId[slotIndex] &&
                range > actor->FMW_U6 contactPoints[index]) {
                nearbyEnemy = true;
                break;
            }
        }
        if (!nearbyEnemy) {
            if ((actor->inputMask & 0xf0) == 0)
                goto idle;
            if ((actor->hitStateFlags & 0x100U) == 0) {
                actor->followupState = 1;
                *((uint32_t *)(&actor->nextAction)) = 0x26000000U;
                return;
            }
        }
        if ((actor->inputMask & 0xf0) != 0) {
            const int16_t cameraAngle =
                ((int16_t)(actor->slotIndex == ((uint8_t)(game->playerSlot)) && (game->gameFlags & 0x400000U) == 0 ? actor->cameraAngleOffset : actor->cameraAngle));
            *((uint32_t *)(&actor->nextAction)) = 0x25000000U;
            if (vfIsYawWithin(cameraAngle, -0x8000, 0x2000) && (actor->groundContactFlags & 1) != 0 &&
                4.0f > actor->FMW_U6 contactPoints[actor->targetSlotIndex]) {
                *((uint32_t *)(&actor->nextAction)) = 0x07000000U;
                actor->u9.slots.secondary = actor->reactionRingTail;
                actor->reactionSlotCurrent = ((uint8_t)(actor->reactionRingTail));
            }
            return;
        }
    }
idle:
    actor->moveAngleTableIndex2 = actor->moveAngleTableIndex;
    if ((actor->stateFlags & 0x0cU) != 0)
        *((uint32_t *)(&actor->nextAction)) = 0x27000000U;
    else
        *((uint32_t *)(&actor->nextAction)) = 0x01000000U;
}

uint32_t vfAssignPadInfoFor(const VFActor *actor, uint8_t useSlotFlags) {
    const VFMAData *game = actor->game;
    uint8_t index = 0;
    uint32_t flags = 0;
    const InputSlot *input = PADC_GetInput(game->VFMAD_U padCaptureEntry);
    uint16_t held = input->held;
    const int32_t *table;
    if (useSlotFlags)
        table = g_vfSlotCommandFlags;
    else
        table = g_vfPadCommandFlags;
    for (; table[index] != -1; ++index) {
        if ((held & 1U) != 0)
            flags |= table[index];
        held >>= 1;
    }
    return flags;
}

uint16_t vfFindInputResponse(uint8_t slot) {
    uint8_t index = 0;
    uint16_t held = g_inputState.slots[slot].held;
    uint32_t flags = 0;
    for (; g_vfSlotCommandFlags[index] != -1; ++index) {
        if ((held & 1U) != 0)
            flags |= g_vfSlotCommandFlags[index];
        held >>= 1;
    }
    return flags;
}

void vfUpdateReactionOverrideState(VFActor *actor) {
    if ((actor->moveFlags & 0x10U) != 0) {
        actor->reactionOverrideActive |= 1;
        vfResetReactionProgram(actor);
    } else {
        actor->reactionVmProgramCounter = actor->reactionResumeProgramCounter;
        if ((actor->hitStateFlags2 & 1U) != 0)
            actor->reactionOverrideActive |= 1;
        else if (!actor->reactionVmProgramCounter || (!actor->delayedReactionTimer && !actor->delayedReactionStateActive))
            vfResetReactionProgram(actor);
    }
    if ((actor->reactionStateFlags & 2) != 0)
        actor->reactionStateFlags |= 4;
    else
        actor->reactionStateFlags &= ~4;
    if ((actor->reactionOverrideActive & 1) != 0)
        actor->reactionStateFlags |= 2;
    else
        actor->reactionStateFlags &= ~2;
}

void vfQueueReactionFlagsForFrame(VFActor *actor, uint8_t clearDiff) {
    const uint8_t head = actor->reactionRingHead;
    const VFInputHistoryEntry *const previous = &(actor->inputHistory[(uint8_t)((head + 0xffU) & 31U)]);
    const uint8_t next = (head + 1U) & 31U;
    const uint8_t next2 = (head + 2U) & 31U;
    const uint16_t previousMask = previous->mask;
    const uint16_t previousSector = previous->sectorMask;
    uint16_t flags = actor->inputFlags;
    uint16_t sector;
    uint16_t pressed;
    uint16_t released;
    actor->inputMask = ((int16_t)(flags));
    pressed = actor->frameInputPressed = actor->inputPressed = ~previousMask & flags;
    actor->inputHistory[head].mask = flags;
    if (clearDiff == 1)
        actor->inputHistory[head].pressed = 0;
    else
        actor->inputHistory[head].pressed = pressed;
    released = ~flags & previousMask;
    actor->inputHistory[head].released = released;
    actor->releasedInputMask = released;
    if (flags)
        actor->inputHistory[head].directionMask = flags;
    else
        actor->inputHistory[head].directionMask = previousSector;
    sector = flags;
    if ((sector & 0xc0U) == 0)
        sector |= previousSector & 0xc0U;
    if ((sector & 0x30U) == 0)
        sector |= previousSector & 0x30U;
    actor->inputHistory[head].sectorMask = sector;
    actor->reactionRingHead = next;
    if (next == actor->u9.slots.primary)
        actor->u9.slots.primary = next2;
    if (next == ((uint8_t)(actor->u9.slots.secondary)))
        actor->u9.slots.secondary = ((int8_t)(next2));
    if (next == actor->reactionSlotCurrent)
        actor->reactionSlotCurrent = next2;
}

void vfUpdateDeferredReactionPriority(VFActor *actor, uint8_t index) {
    uint16_t pressed = actor->inputPressed & 0x30f;
    if ((*(int8_t (*)[2])(&actor->deferredPriorityPending))[index] == 0) {
        if (pressed != 0 && pressed != 0x30f) {
            (*(uint8_t (*)[2])(&actor->deferredPriorityPending))[index] = 1;
            (*(uint16_t (*)[2])(&actor->field66a))[index] = pressed;
            actor->inputPressed &= 0xfcf0;
        }
        (*(uint8_t (*)[2])(&actor->selectedReactionSlot))[index] = actor->reactionRingTail;
        actor->otherPriorityFlags = actor->reactionRingTail;
    } else {
        const uint16_t deferred = (*(uint16_t (*)[2])(&actor->field66a))[index];
        if ((actor->reactionOverrideActive & 1) == 0 && deferred == 0x100 && (((uint16_t)(actor->inputMask)) & 0x100) == 0 && pressed == 1) {
            (*(uint8_t (*)[2])(&actor->selectedReactionSlot))[index] = actor->reactionRingTail;
            actor->otherPriorityFlags = actor->reactionRingTail;
            (*(uint8_t (*)[2])(&actor->deferredPriorityPending))[index] = 0;
            actor->inputPressed |= pressed;
        } else {
            pressed |= deferred;
            if (pressed != 0x30f)
                --(*(uint8_t (*)[2])(&actor->deferredPriorityPending))[index];
            (*(uint8_t (*)[2])(&actor->deferredPriorityPending))[index] = 0;
            actor->inputPressed |= pressed;
        }
    }
}

bool vfIsQueuedReactionReady(VFActor *actor) {
    if (actor->queuedAction.state != 13 || actor->reactionResumeProgramCounter)
        return true;
    if (actor->hitPhase < 3 && actor->inputPressed != 0)
        ++actor->hitPhaseWaitFrames;
    return false;
}

VFStateMachineResult vfUpdateReactionQueueState(VFActor *actor) {
    if ((actor->hitStateFlags2 & 0x0001c000U) != 0)
        return VFSTATE_MACHINE_RESULT_VALUE(Finished);
    if ((actor->inputPressed & 0x0300U) != 0) {
        actor->reactionStateFlags &= ~1;
        actor->reactionRingTail = ((int8_t)(actor->reactionRingHead));
        if (!actor->reactionResumeProgramCounter) {
            if ((actor->reactionOverrideActive & 1) == 0 && (actor->hitStateFlags2 & 0x10U) == 0) {
                actor->reactionConditionFlags = 4;
                if (vfHandleSavedCharRootPosReaction(actor) == VFSTATE_MACHINE_RESULT_PREFIXED(YieldToCaller))
                    return VFSTATE_MACHINE_RESULT_PREFIXED(YieldToCaller);
            }
        } else if (actor->delayedReactionTimer == 0) {
            actor->reactionConditionFlags = 4;
            if (vfHandleSavedCharRootPosReaction(actor) == VFSTATE_MACHINE_RESULT_PREFIXED(YieldToCaller))
                return VFSTATE_MACHINE_RESULT_PREFIXED(YieldToCaller);
        }
        actor->u9.slots.primary = actor->selectedReactionSlot;
        actor->u9.slots.secondary = ((int8_t)(actor->selectedReactionSlot));
        actor->reactionResumeProgramCounter = nullptr;
        actor->delayedReactionTimer = 0;
        actor->delayedReactionStateActive = 0;
        if ((actor->reactionOverrideActive & 1) == 0)
            (void)vfHandlePriorityReactionFlags(actor);
        return VFSTATE_MACHINE_RESULT_PREFIXED(YieldToCaller);
    }
    if (vfHandlePriorityReactionFlags(actor) == VFSTATE_MACHINE_RESULT_PREFIXED(YieldToCaller))
        return VFSTATE_MACHINE_RESULT_PREFIXED(YieldToCaller);
    return VFSTATE_MACHINE_RESULT_VALUE(Finished);
}

VFStateMachineResult vfHandlePriorityReactionFlags(VFActor *actor) {
    if ((actor->reactionOverrideActive & 1) == 0 && (((uint16_t)(actor->inputMask)) & 0x0300) != 0) {
        uint16_t previous;
        actor->reactionStateFlags &= ~1;
        previous = (uint16_t)(actor->reactionRingHead - 1) & 31;
        if ((actor->inputHistory[previous].pressed & 0x0300U) != 0)
            actor->reactionRingTail = ((int8_t)(actor->reactionRingHead));
        if ((actor->hitStateFlags2 & 0x1000U) == 0) {
            if ((((uint16_t)(actor->inputMask)) & 0x0200) == 0)
                *(uint32_t *)&actor->nextAction = (actor->stateFlags & 0x0cU) != 0 ? 0x28000000U : 0x0a000000U;
            else
                *(uint32_t *)&actor->nextAction = (actor->stateFlags & 0x0cU) != 0 ? 0x29000000U : 0x0b000000U;
            vfClampReactionQueueLength(actor);
        }
        return VFSTATE_MACHINE_RESULT_PREFIXED(YieldToCaller);
    }
    return VFSTATE_MACHINE_RESULT_VALUE(Finished);
}

VFStateMachineResult vfHandleSavedCharRootPosReaction(VFActor *actor) {
    VFStateMachineResult result;
    actor->currentReactionFlagFilter = 0x01f0;
    actor->previousReactionFlagFilter = 0xffff;
    if (!actor->rootReactionVmProgramCounter) {
        result = vfRunReactionFromPrimary(actor);
    } else {
        VFActionDescriptor *const saved = actor->reactionVmProgramCounter;
        actor->reactionVmProgramCounter = actor->rootReactionVmProgramCounter;
        result = vfRunReactionFromPrimary(actor);
        if (result != VFSTATE_MACHINE_RESULT_PREFIXED(YieldToCaller)) {
            actor->reactionVmProgramCounter = saved;
            if (actor->reactionVmProgramCounter)
                result = vfRunReactionFromPrimary(actor);
        }
    }
    return result;
}

VFStateMachineResult vfRunReactionFromPrimary(VFActor *actor) {
    actor->reactionResumeProgramCounter = nullptr;
    *(uint8_t *)&actor->functionReactionSlotIndex = actor->u9.slots.primary;
    return VF_RUN_REACTION_STATE_MACHINE(actor);
}

VFStateMachineResult vfRunReactionFromSecondary(VFActor *actor) {
    *(uint8_t *)&actor->functionReactionSlotIndex = actor->u9.slots.secondary;
    actor->currentReactionFlagFilter = 0x01f0;
    actor->previousReactionFlagFilter = 0x00ff;
    return VF_RUN_REACTION_STATE_MACHINE(actor);
}

void vfClampReactionQueueLength(VFActor *actor) {
    int8_t length = actor->reactionRingHead - actor->reactionRingTail;
    if (length < 0)
        length += 32;
    if ((actor->hitStateFlags2 & 0x10000000U) != 0) {
        if (length > 8)
            length = 8;
    } else if (length > 6) {
        length = 6;
    }
    actor->reactionRingTail = ((int8_t)((actor->reactionRingHead - length) & 31));
}

void vfSyncReactionSlotsToTail(VFActor *actor) {
    actor->u9.slots.primary = ((uint8_t)(actor->reactionRingTail));
    actor->u9.slots.secondary = actor->reactionRingTail;
    actor->reactionSlotCurrent = ((uint8_t)(actor->reactionRingTail));
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t VF_ReturnConst_2(void) {
    return 6;
}
#endif

int32_t vfGetMaskCameraYawOffset(VFActor *actor, uint16_t mask) {
    if (actor->FMW_U6 contactPoints[actor->targetSlotIndex] < 3.0f && (actor->groundContactFlags & 1) == 0 && (actor->FMW_U1 targetActor->moveFlags & 0x20U) == 0)
        return vfGetMaskCameraYaw(mask) - ReturnCurrentFixed16Angle() - ((int16_t)(actor->contactAngles[actor->targetSlotIndex]));
    return vfGetMaskCameraYaw(mask) - ReturnCurrentFixed16Angle() - ((int16_t)(actor->facingYaw));
}

void vfResetActorAICommandSlot(VFActor *actor);

void vfUpdateMain(VFActor *actor) {
    static constexpr uint8_t defaultProgram[] = {16, 0};
    static constexpr uint8_t sparringProgram[] = {16, 42, 0};
    static constexpr uint8_t styled1[] = {51, 0};
    static constexpr uint8_t styled2[] = {51, 4, 44, 20, 0};
    static constexpr uint8_t styled3[] = {51, 4, 48, 44, 20, 0};
    static constexpr uint8_t styled4[] = {51, 44, 20, 49, 0};
    static constexpr uint8_t chai[] = {44, 3, 15, 11, 30, 35, 28, 18, 27, 2, 14, 13, 31, 1, 0};
    static constexpr uint8_t kisy20[] = {4, 44, 3, 15, 17, 27, 2, 11, 5, 26, 31, 1, 0};
    static constexpr uint8_t kisy21[] = {4, 44, 3, 15, 17, 2, 6, 21, 11, 5, 26, 31, 1, 57, 0};
    static constexpr uint8_t kisy22[] = {4, 44, 3, 15, 17, 2, 6, 21, 11, 5, 26, 31, 1, 57, 0};
    static constexpr uint8_t kisy23[] = {4, 44, 3, 15, 17, 22, 23, 32, 2, 6, 21, 11, 5, 26, 31, 1, 0};
    static constexpr uint8_t kisy24[] = {4, 3, 15, 5, 26, 31, 1, 0};
    static constexpr uint8_t kisy30[] = {4, 56, 44, 3, 22, 23, 2, 6, 21, 11, 5, 26, 31, 1, 0};
    static constexpr uint8_t kisy31[] = {4, 56, 44, 3, 22, 23, 2, 6, 21, 11, 5, 26, 31, 1, 0};
    static constexpr uint8_t kisy32[] = {4, 56, 44, 3, 2, 6, 5, 26, 31, 1, 0};
    static constexpr uint8_t kisy33[] = {4, 56, 3, 27, 5, 26, 1, 0};
    static SHEN_CONSTEXPR const uint8_t *chaiPrograms[] = {chai, chai, chai, chai};
    static SHEN_CONSTEXPR const uint8_t *kisy2[] = {kisy20, kisy21, kisy22, kisy23, kisy24};
    static SHEN_CONSTEXPR const uint8_t *kisy3[] = {kisy30, kisy31, kisy32, kisy33};
    static SHEN_CONSTEXPR const uint8_t *styled[] = {nullptr, styled1, styled2, styled3, styled4};
    int8_t selected;
    const uint8_t *program;
    VFSlotRuntimeState *slot;
    const VFActor *target;
    const VFAIProfileBE *profile;
    g_pFightMain = actor->game;
    target = g_pFightMain->actors[actor->targetSlotIndex];
    slot = g_pFightMain->slotRuntime[((int8_t)(actor->slotIndex))];
    profile = (const VFAIProfileBE *)(actor->aiProfile);
    actor->previousCameraControlFlags = actor->inputFlags;
    actor->inputFlags = 0;
    if (actor->targetSlotIndex == -1)
        return;
    if (g_pFightMain->slotHpPoolMode[((int8_t)(actor->slotIndex))] != 1 && g_pFightMain->slotHpPoolMode[((int8_t)(actor->slotIndex))] != 0)
        return;
    UpdateSlotRuntimeMetricsAndTimers(actor);
    UpdateRepeatedReactionHistory(actor);
    UpdateScenarioHpPhaseConfig(actor);
    UpdateCurrentAssistWindow(actor);
    if ((actor->hitStateFlags2 & 0x000a4000U) != 0) {
        vfResetActorAICommandSlot(actor);
        slot->VFSRS_U4_U field9a = 0;
    }
    if ((target->hitStateFlags2 & 0x00010000U) != 0 && (target->hitStateFlags2 & 0x00004000U) == 0) {
        uint8_t *random = &slot->VFSRS_U1 byte54;
        random[0] = random[1] = 0x7fU;
        slot->VFSRS_U4_U field9a = 0;
        slot->VFSRS_U4_U fieldb7 = 0;
    }
    slot->slotIndex = ((uint8_t)(actor->targetSlotIndex));
    switch (actor->fightStyleIndex) {
    case 0:
        program = g_pFightMain->battleType == 2 ? sparringProgram : defaultProgram;
        break;
    case 27:
        program = chaiPrograms[((int8_t)(slot->VFSRS_U4_U currentHpRegenerationPhase))];
        break;
    case 28:
        program = kisy2[((int8_t)(slot->VFSRS_U4_U currentHpRegenerationPhase))];
        break;
    case 29:
        program = kisy3[((int8_t)(slot->VFSRS_U4_U currentHpRegenerationPhase))];
        break;
    default:
        if (g_pFightMain->soundFlag && (g_pFightMain->soundSlots[((int8_t)(actor->slotIndex))] & 2) != 0 && g_pFightMain->soundSlotState[((int8_t)(actor->slotIndex))]) {
            program = styled[g_pFightMain->soundSlotState[((int8_t)(actor->slotIndex))]];
            if (((int8_t)(g_pFightMain->actorIndex)) != -1 && g_pFightMain->characters[((int8_t)(g_pFightMain->actorIndex))])
                slot->slotIndex = g_pFightMain->actorIndex;
        } else {
            program = profile->reaction_prog_preset_blob;
        }
        break;
    }
    while ((selected = kVFAIBehaviours[*program].select(actor, slot)) == -1)
        ++program;
    slot->VFSRS_U4_U unknown5d[3] = selected;
    if (slot->VFSRS_U4_U currentUpdateIndex != selected) {
        slot->VFSRS_U4_U currentUpdateIndex = selected;
        *(uint16_t *)&slot->VFSRS_U4_U byteaa = 0;
    }
    (void)kVFAIBehaviours[selected].publish(actor, slot);
    if ((slot->aiFlags & 1U) == 0)
        (void)vfAdvanceAICommand(actor);
}

void vfmaUpdateCollisionCounter(VFMAData *game, VFCollisionCounterEvent event, uint16_t fighterId) {
    if (game->battleType == 4U || game->battleType == 5U
    ) {
        return;
    }
    switch (event) {
    case VFCOLLISION_COUNTER_EVENT_VALUE(ContactRegistered):
        if ((uint16_t)game->skillTable[fighterId] < 0xffff)
            game->skillTable[fighterId]++;
        game->flags &= ~0x440U;
        break;
    case VFCOLLISION_COUNTER_EVENT_VALUE(HitConfirmed):
        if ((uint16_t)game->runtimeSkills[fighterId] < 0xffff && (game->flags & PadInputOverride) == 0) {
            game->runtimeSkills[fighterId]++;
            game->flags |= PadInputOverride;
        }
        break;
    case VFCOLLISION_COUNTER_EVENT_VALUE(HitSequenceEnded):
        if ((uint16_t)game->skillTable[fighterId] > 0 && game->runtimeSkills[fighterId] && (game->flags & 0x400U) == 0) {
            game->runtimeSkills[fighterId]--;
            game->flags |= 0x400U;
        }
        break;
    }
}

void vfResetActorAICommandSlot(VFActor *actor) {
    VFSlotRuntimeState *slot = actor->slot;
    uint8_t *random;
    slot->VFSRS_U4_U aiCommand = 0;
    slot->VFSRS_U4_U aiInputStep = 0;
    slot->VFSRS_U4_U aiInputWait = 0;
    slot->VFSRS_U4_U fielda8 = 0;
    slot->VFSRS_U4_U fieldb7 = 0;
    random = &slot->VFSRS_U1 byte54;
    random[0] = random[1] = 0x7fU;
    slot->aiFlags = (slot->aiFlags | 1U) & ~0x2000U;
}

int8_t vfFindCameraSectorIndex(uint16_t flags) {
    uint8_t index;
    flags &= 0xf0U;
    for (index = 0; index < 8; ++index) {
        if (g_vfCameraSectors[index] == flags)
            return index;
    }
    return -1;
}

int32_t vfGetMaskCameraYaw(uint16_t mask) {
    mask &= 0xf0U;
    mask >>= 4;
    return ((int16_t)(g_vfCameraYawAngles[mask])) - 0x8000;
}

int32_t vfGetFacingCameraSector(int16_t yaw) {
    return 7 & (((int16_t)(ReturnCurrentFixed16Angle() + yaw + 0x1000)) >> 13);
}

uint16_t vfRotateCameraSectorFlags(const VFActor *actor, uint16_t value) {
    if (value & 0xf0)
        value = (value & 0xff0f) | g_vfCameraSectors[(int8_t)(vfGetFacingCameraSector(actor->facingYaw) + vfFindCameraSectorIndex(value & 0xf0)) & 7];
    return value;
}

#if SHENMUE_IS_S1
void VF_NoOp_27(void) {
}
#endif

#if SHENMUE_IS_S1
void VF_NoOp_28(void) {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void VF_NoOp_29(void) {
}
#endif

#endif
