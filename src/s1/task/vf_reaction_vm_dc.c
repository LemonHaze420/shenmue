#include "shenmue_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/vf_internal_dc.h"
#define VFREACT_RESPONSE_VALUE(name) VFREACT_RESPONSE_C_##name
#define VFREACT_RESPONSE_C_Continue VFReactResponse_Continue
#define VFREACT_RESPONSE_C_YieldToCaller VFReactResponse_YieldToCaller
#define VFREACT_RESPONSE_C_Custom2 Custom2
#define VFREACT_RESPONSE_C_PopState PopState
#define VFREACT_RESPONSE_C_ContinuePriorityScan ContinuePriorityScan
#define VFREACT_RESPONSE_C_CheckPriorityWindow CheckPriorityWindow
#define VFREACT_RESPONSE_C_EndAndResetChain EndAndResetChain
#define VFREACT_RESPONSE_C_End VFReactResponse_End
#define VFREACT_RESPONSE_C_Custom8 Custom8
#define VFREACT_RESPONSE_C_Custom9 Custom9
#define VFREACT_RESPONSE_C_Custom10 Custom10
#define VFCOLLISION_COUNTER_EVENT_VALUE(name) name
#define VFSTATE_MACHINE_RESULT_VALUE(name) VFSTATE_MACHINE_RESULT_C_##name
#define VFSTATE_MACHINE_RESULT_C_Finished Finished
#define VFSTATE_MACHINE_RESULT_C_YieldToCaller VFStateMachineResult_YieldToCaller
#define VFREACT_BYTE(value) ((uint8_t)(value))

#define VFREACT_WORD(op, offset) \
    ((int16_t)((uint8_t)((const int8_t *)(op))[(offset) + 1] | ((uint32_t)((const int8_t *)(op))[offset] << 8)))
#define VFREACT_OPERAND(actor) VFREACT_WORD((actor)->reactionVmProgramCounter, 2)
#define VFREACT_PARAMETER(op) ((uint16_t)VFREACT_WORD(op, 6) | ((uint32_t)VFREACT_WORD(op, 4) << 16))
#define VFREACT_HAS_FLAGS(actor, flags) ((VFREACT_PARAMETER((actor)->reactionVmProgramCounter) & (flags)) != 0)
#define VFREACT_INDEX(actor) ((int8_t)(actor)->reactionVmProgramCounter->index)
#define VFREACT_AFTER_WORD(actor) ((VFActionDescriptor *)((SHEN_BYTE *)(actor)->reactionVmProgramCounter + sizeof(VFActionStorage)))

#define VFREACT_BRANCH(actor, offset) ((VFActionDescriptor *)((SHEN_BYTE *)(actor)->reactionScriptBase + (offset)))
#define VFREACT_APPLY_ALIAS(actor, operand, mask) \
    do { \
        if ((operand) & 0x400U) \
            (mask) |= (actor)->inputAliasMaskA; \
        if ((operand) & 0x800U) \
            (mask) |= (actor)->inputAliasMaskB; \
    } while (0)

#if defined(SHENMUE_S1_SHC)
#define VFREACT_SCALED_FRAMES(actor, frames) ((uint8_t)(int32_t)(1.0f / (actor)->timeScale * (frames) + 0.5f))
#else
#define VFREACT_SCALED_FRAMES(actor, frames) vfReactScaleFrames(actor, frames)
#endif

bool vfIsYawWithin(int32_t yaw, int32_t center, int16_t range);
int32_t vfGetMaskCameraYaw(uint16_t mask);
int32_t vfGetMaskCameraYawOffset(VFActor *actor, uint16_t mask);
void vfSyncReactionSlotsToTail(VFActor *actor);
#if defined(SHENMUE_S1_SHC)
bool vfHasSkillFlags(uint32_t flags);
#pragma inline(vfReactOperand, vfReactS16, vfReactU32, vfReactBranch)
#endif
uint16_t vfReactOperand(const VFActionDescriptor *instruction) {
    return ((uint16_t)(instruction->state | (instruction->resolve << 8)));
}

int16_t vfReactS16(const SHEN_BYTE *bytes) {
    return ((int16_t)((VFREACT_BYTE(bytes[0]) << 8) | VFREACT_BYTE(bytes[1])));
}

uint32_t vfReactU32(const SHEN_BYTE *bytes) {
    const uint16_t low = (bytes[2] << 8) | bytes[3];
    const uint16_t high = (bytes[0] << 8) | bytes[1];
    return low | ((uint32_t)high << 16);
}

VFActionDescriptor *vfReactBranch(const VFActor *actor, int32_t offset) {
    return VFREACT_BRANCH(actor, offset);
}

void vfReactStoreAction(VFActionStorage *destination, uint32_t word) {
    const uint32_t value = word;
    memcpy(destination, &value, sizeof(value));
}

uint8_t vfReactScaleFrames(const VFActor *actor, int32_t frames) {
    const double value = 1.0 / ((double)(actor->timeScale)) * ((double)(frames)) + 0.5;
    return value > -9.2233720368547758e18 && value < 9.2233720368547758e18 ? ((uint8_t)(((int32_t)(value)))) : 0;
}

int16_t vfReactContactYaw(const VFActor *actor, uint16_t sectorMask) {
    const int8_t target = actor->targetSlotIndex;
    const bool useContact =
        actor->FMW_U6 contactPoints[target] < 3.0f && (actor->groundContactFlags & 1) == 0 && (actor->FMW_U1 targetActor->moveFlags & 0x20U) == 0;
    const uint16_t facing = useContact ? actor->contactAngles[target] : actor->facingYaw;
    return ((int16_t)(g_vfCameraYawAngles[(sectorMask >> 4U) & 0x0fU] - facing));
}

float vfReactAbsYaw(int32_t yaw) {
    return SHEN_FABS(((float)(((int16_t)(yaw)))));
}

bool PopReactionState(VFActor *actor) {
    const VFReactionStateStackEntry *entry;
    if (--actor->reactionStateStackDepth < 0)
        return false;
    entry = &(actor->reactionStateStack[((uint8_t)(actor->reactionStateStackDepth))]);
    if (entry->skipPriorityRestore == 0) {
        actor->inputPressed = entry->savedInputPressed;
        actor->inputMask = ((int16_t)(entry->savedInputMask));
        actor->lastInputMaskSnapshot = entry->savedLastInputMask;
        actor->inputHistoryIndex = entry->savedInputHistoryIndex;
        actor->inputWindowAllowedMask = entry->savedWindowAllowedMask;
        actor->inputWindowFramesRemaining = entry->savedWindowFramesRemaining;
        actor->inputScanCounter = ((uint32_t)(entry->savedInputScanCounter));
    }
    actor->reactionVmProgramCounter = entry->savedProgramCounter;
    return actor->reactionVmProgramCounter != nullptr;
}

VFReactResponse vfReactAdvanceIfPrioFlagsAndMaskMatch(VFActor *actor) {
    uint16_t mask;
    uint16_t operand;
    if (!actor->inputPressed)
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    mask = (int8_t)actor->reactionVmProgramCounter->state;
    operand = (uint16_t)VFREACT_OPERAND(actor);
    VFREACT_APPLY_ALIAS(actor, operand, mask);
    if ((uint8_t)mask != actor->inputPressed || (uint8_t)mask != (uint16_t)actor->inputMask)
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->lastInputMaskSnapshot = (uint8_t)mask;
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactAdvanceIfPrioMaskMatches(VFActor *actor) {
    const uint16_t operand = (uint16_t)VFREACT_OPERAND(actor);
    uint16_t mask = actor->reactionVmProgramCounter->state;
    VFREACT_APPLY_ALIAS(actor, operand, mask);
    if (mask == (uint16_t)actor->inputMask) {
        actor->lastInputMaskSnapshot = mask;
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Custom2);
    }
    if ((uint16_t)actor->inputMask == actor->lastInputMaskSnapshot)
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    return VFREACT_RESPONSE_VALUE(CheckPriorityWindow);
}

VFReactResponse vfReactAdvanceIfPrioMaskIntersects(VFActor *actor) {
    uint16_t mask;
    const uint16_t operand = (uint16_t)VFREACT_OPERAND(actor);
    if (operand & 0x400U)
        mask = actor->inputAliasMaskA;
    else if (operand & 0x800U)
        mask = actor->inputAliasMaskB;
    else
        mask = operand;
    if ((mask & (uint16_t)actor->inputMask) != 0) {
        actor->lastInputMaskSnapshot = (uint16_t)actor->inputMask;
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Custom2);
    }
    if ((uint16_t)actor->inputMask == actor->lastInputMaskSnapshot)
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    return VFREACT_RESPONSE_VALUE(CheckPriorityWindow);
}

VFReactResponse vfReactOpenPriorityWindow(VFActor *actor) {
    uint16_t mask = (int8_t)actor->reactionVmProgramCounter->state;
    const uint16_t operand = (uint16_t)VFREACT_OPERAND(actor);
    VFREACT_APPLY_ALIAS(actor, operand, mask);
    actor->inputWindowFramesRemaining = VFREACT_SCALED_FRAMES(actor, VFREACT_INDEX(actor));
    actor->inputWindowAllowedMask = (uint8_t)mask;
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    if (actor->lastInputMaskSnapshot != (uint16_t)actor->inputMask && (~(uint8_t)mask & (uint16_t)actor->inputMask) != 0)
        return VFREACT_RESPONSE_VALUE(PopState);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfUpdateReactionStateDelay(VFActor *actor) {
    if (!actor->delayedReactionStateActive) {
        const uint16_t midFrame = actor->reactionMidFrame;
        const uint16_t current = actor->currentAnimationEndFrame;
        const uint8_t delay = VFREACT_SCALED_FRAMES(actor, VFREACT_OPERAND(actor));
        if (current > (uint16_t)(midFrame + delay)) {
            actor->delayedReactionStateActive = 0;
            actor->delayedReactionFramesRemaining = 0;
            ++actor->reactionVmProgramCounter;
            return VFREACT_RESPONSE_VALUE(Continue);
        }
        actor->delayedReactionFramesRemaining = midFrame + delay - current;
        actor->delayedReactionStateActive = -1;
    }
    if (actor->delayedReactionFramesRemaining) {
        --actor->delayedReactionFramesRemaining;
        actor->reactionResumeProgramCounter = actor->reactionVmProgramCounter;
        return VFREACT_RESPONSE_VALUE(YieldToCaller);
    }
    actor->delayedReactionStateActive = 0;
    actor->delayedReactionFramesRemaining = 0;
    ++actor->reactionVmProgramCounter;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactBeginIndefiniteDelay(VFActor *actor) {
    actor->reactionResumeProgramCounter = actor->reactionVmProgramCounter;
    actor->delayedReactionTimer = 0x7fff;
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactClearDelayAndAdvance(VFActor *actor) {
    actor->reactionResumeProgramCounter = nullptr;
    actor->delayedReactionTimer = 0;
    actor->delayedReactionStateActive = 0;
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactBranchByScannedDirection(VFActor *actor) {
    const uint32_t mask2 = actor->inputHistory[actor->inputHistoryIndex].sectorMask;
    if ((mask2 & actor->inputAliasMaskA) != 0)
        actor->reactionVmProgramCounter = VFREACT_BRANCH(actor, VFREACT_OPERAND(actor));
    else if ((mask2 & ((uint32_t)(actor->inputAliasMaskB))) != 0)
        actor->reactionVmProgramCounter = VFREACT_BRANCH(actor, VFREACT_WORD(actor->reactionVmProgramCounter, 4));
    else
        actor->reactionVmProgramCounter = VFREACT_BRANCH(actor, VFREACT_WORD(actor->reactionVmProgramCounter, 6));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactSetPriorityScanDuration(VFActor *actor) {
    actor->inputScanCounter = VFREACT_SCALED_FRAMES(actor, VFREACT_INDEX(actor));
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfOnNewReactionAction(VFActor *actor) {
    uint8_t ryoStyle;
    VFMAData *game = actor->game;
    uint8_t fighterId;
#if defined(SHENMUE_S1_SHC)
    *(VFActionBitsType *)&actor->nextAction = VFREACT_PARAMETER(actor->reactionVmProgramCounter);
#else
    vfReactStoreAction(&actor->nextAction, VFREACT_PARAMETER(actor->reactionVmProgramCounter));
#endif
    fighterId = actor->fighterRankId;
    ryoStyle = false;
    if (actor->fightStyleIndex == 0) {
        ryoStyle = true;
        if (game->battleType != 5)
            vfRegisterAnimSetMoveUsage(fighterId);
        vfmaUpdateCollisionCounter(game, VFCOLLISION_COUNTER_EVENT_VALUE(ContactRegistered), fighterId);
        if (game->battleType == 4)
            vfUnlockFreeBattleMove(game, fighterId);
        if (fighterId != 87)
            actor->fighterIdAlt = fighterId;
        if (fighterId < 80)
            actor->fighterIdAlt2 = fighterId;
    }
    if (actor->nextAction.state == 16) {
        uint8_t index;
        if (ryoStyle == true)
            vfmaUpdateCollisionCounter(game, VFCOLLISION_COUNTER_EVENT_VALUE(HitConfirmed), fighterId);
        if ((actor->triggerMask & 0x400U) != 0) {
            if (fighterId == actor->fighterRankMin)
                actor->triggerState |= 0x400U;
            else if (fighterId == actor->fighterRankMax)
                actor->triggerState |= 0x800U;
        }
        if (actor->fightStyleIndex == 0x1c) {
            uint8_t advancePhase = false;
            if ((int8_t)fighterId >= 22 && (int8_t)fighterId <= 25) {
                uint32_t phaseFlag = 2 << ((fighterId - 22) * 2);
                if (actor->FMW_U1 targetActor->moveFlags & 0x400U)
                    phaseFlag *= 2;
                game->extraValue |= phaseFlag;
                advancePhase = true;
            }
            if (advancePhase == true) {
                VFSlotRuntimeState *slot = actor->slot;
                VFActor *target = actor->FMW_U1 targetActor;
                switch ((int8_t)slot->VFSRS_U4_U currentHpRegenerationPhase) {
                case 0:
                    ++slot->VFSRS_U4_U currentHpRegenerationPhase;
                    actor->stateFlags &= ~4U;
                    target->stateFlags &= ~4U;
                    actor->stateFlags |= 8U;
                    target->stateFlags |= 8U;
                    if (fighterId == 22)
                        (void)vfAssignVoiceFor(game, 0);
                    else if (fighterId == 24)
                        (void)vfAssignVoiceFor(game, 13);
                    slot->VFSRS_U4_U hpPhaseIncrement = (uint16_t)(actor->currentHp + 450);
                    break;
                case 2:
                    ++slot->VFSRS_U4_U currentHpRegenerationPhase;
                    if (fighterId == 23)
                        (void)vfAssignVoiceFor(game, 7);
                    else if (fighterId == 25)
                        (void)vfAssignVoiceFor(game, 17);
                    slot->VFSRS_U4_U hpPhaseIncrement = (uint16_t)(actor->currentHp + 450);
                    break;
                }
            }
        }
        for (index = 0; index < kBattleSlots; ++index) {
            if (game->characters[index])
                game->actors[index]->contactDecisionMask &= 0x300U;
        }
    } else if (game->reactionTypeIndex == 0 && (fighterId == 14 || fighterId == 43)) {
        vfSelectHitReactionSequence(actor, 2);
    }
    actor->delayedReactionTimer = 0;
    actor->delayedReactionStateActive = 0;
    vfSyncReactionSlotsToTail(actor);
    return VFREACT_RESPONSE_VALUE(YieldToCaller);
}

VFReactResponse vfReactQueueActionAndYield(VFActor *actor) {
    if ((actor->motionFlags & 0x40000U) == 0) {
        const uint32_t word = vfReactU32(actor->reactionVmProgramCounter->parameters);
        actor->u9.slots.secondary = actor->reactionRingTail;
        actor->reactionSlotCurrent = ((uint8_t)(actor->reactionRingTail));
        vfReactStoreAction(&(actor->nextAction), word);
    }
    return VFREACT_RESPONSE_VALUE(YieldToCaller);
}

#if defined(SHENMUE_S1_SHC)
#pragma inline(vfReactAdvancePastOperand)
#endif
static VFReactResponse vfReactAdvancePastOperand(VFActor *actor) {
    ++actor->reactionVmProgramCounter;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactSetStatePtrAndAdvanceInline(VFActor *actor) {
    actor->reactionResumeProgramCounter = VFREACT_BRANCH(actor, VFREACT_OPERAND(actor));
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactBranchIfConditionFlagsMatch(VFActor *actor) {
    const int32_t condition = VFREACT_OPERAND(actor);
    if ((uint32_t)condition == actor->reactionConditionFlags)
        actor->reactionVmProgramCounter = VFREACT_BRANCH(actor, VFREACT_WORD(actor->reactionVmProgramCounter, 4));
    else
        ++actor->reactionVmProgramCounter;
    return VFREACT_RESPONSE_VALUE(Continue);
}

#define VFREACT_SAVE_WINDOW(actor, depth) \
    { \
        (actor)->reactionStateStack[(depth)].savedInputPressed = (actor)->inputPressed; \
        (actor)->reactionStateStack[(depth)].savedInputMask = (uint16_t)(actor)->inputMask; \
        (actor)->reactionStateStack[(depth)].savedLastInputMask = (actor)->lastInputMaskSnapshot; \
        (actor)->reactionStateStack[(depth)].savedInputHistoryIndex = (actor)->inputHistoryIndex; \
        (actor)->reactionStateStack[(depth)].savedWindowAllowedMask = (actor)->inputWindowAllowedMask; \
        (actor)->reactionStateStack[(depth)].savedWindowFramesRemaining = VFREACT_SCALED_FRAMES(actor, (actor)->inputWindowFramesRemaining); \
    }

VFReactResponse vfReactPushState(VFActor *actor) {
    const uint8_t depth = (uint8_t)actor->reactionStateStackDepth;
    VFREACT_SAVE_WINDOW(actor, depth);
    actor->reactionStateStack[depth].savedProgramCounter = VFREACT_BRANCH(actor, VFREACT_OPERAND(actor));
    actor->reactionStateStack[depth].savedInputScanCounter = (int32_t)actor->inputScanCounter;
    actor->reactionStateStack[depth].skipPriorityRestore = 0;
    ++actor->reactionStateStackDepth;
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactEndAndResetChain(VFActor *actor) {
    return VFREACT_RESPONSE_VALUE(EndAndResetChain);
}

VFReactResponse vfReactJump(VFActor *actor) {
    actor->reactionVmProgramCounter = VFREACT_BRANCH(actor, VFREACT_OPERAND(actor));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactYieldUntilReactionFrame(VFActor *actor) {
    uint16_t timer;
    switch ((uint8_t)VFREACT_OPERAND(actor)) {
    case 0:
        timer = actor->reactionMidFrame;
        break;
    case 1:
        timer = actor->reactionEndFrame;
        break;
    case 2:
        timer = actor->reactionState02EndFrame;
        break;
    default:
        timer = actor->reactionEndFrame;
        break;
    }
    timer += VFREACT_SCALED_FRAMES(actor, VFREACT_INDEX(actor));
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    if ((uint16_t)(actor->currentAnimationEndFrame + 1) >= timer)
        return VFREACT_RESPONSE_VALUE(Continue);
    actor->delayedReactionTimer = timer;
    actor->reactionResumeProgramCounter = actor->reactionVmProgramCounter;
    vfSyncReactionSlotsToTail(actor);
    return VFREACT_RESPONSE_VALUE(YieldToCaller);
}

VFReactResponse vfReactRandomThreshold(VFActor *actor) {
    if (RandomFloat() <= (float)(int32_t)VFREACT_PARAMETER(actor->reactionVmProgramCounter) / 65536.0f)
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireHpPhaseSettled(VFActor *actor) {
    const VFSlotRuntimeState *slot = actor->slot;
    if (slot->VFSRS_U4_U currentHpRegenerationPhase == actor->reactionVmProgramCounter->index && slot->VFSRS_U4_U hpPhaseIncrement == 0) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactScheduleRootReaction(VFActor *actor) {
    const int16_t yaw = VFREACT_OPERAND(actor);
    const uint8_t delay = VFREACT_SCALED_FRAMES(actor, VFREACT_INDEX(actor));
    register VFActionDescriptor *const program = VFREACT_BRANCH(actor, VFREACT_WORD(actor->reactionVmProgramCounter, 4));
    if (yaw) {
        actor->scheduledReactionYaw = yaw;
        actor->alternateRootReactionDelayFrames = delay;
        actor->pendingAlternateRootReactionProgram = program;
    } else {
        actor->rootReactionDelayFrames = delay;
        actor->rootReactionVmProgramCounter = program;
    }
    ++actor->reactionVmProgramCounter;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireConditionFlags(VFActor *actor) {
    const int32_t condition = VFREACT_OPERAND(actor);
    if (actor->reactionConditionFlags == (uint32_t)condition) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactClearRootReactPcAndAdvance(VFActor *actor) {
    actor->rootReactionVmProgramCounter = nullptr;
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireTargetDistanceAtLeast(VFActor *actor) {
    if (actor->FMW_U6 contactPoints[actor->targetSlotIndex] >= (float)(int32_t)VFREACT_PARAMETER(actor->reactionVmProgramCounter) / 65536.0f)
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireTargetDistanceBelow(VFActor *actor) {
    if (actor->FMW_U6 contactPoints[actor->targetSlotIndex] < (float)(int32_t)VFREACT_PARAMETER(actor->reactionVmProgramCounter) / 65536.0f)
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireQueuedActionFlags(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    uint32_t queued = 0;
    memcpy(&queued, &actor->queuedAction, sizeof(queued));
    if ((vfReactU32(instruction->parameters) & queued) == 0)
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = instruction + 1;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireBeforeReactionMidFrame(VFActor *actor) {
    uint16_t limit = actor->reactionMidFrame;
    limit += VFREACT_SCALED_FRAMES(actor, VFREACT_INDEX(actor));
    if ((uint16_t)(actor->currentAnimationEndFrame + 1) <= limit) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactAdvanceIfPrioFlagsIntersect(VFActor *actor) {
    if (actor->inputPressed & VFREACT_OPERAND(actor)) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        actor->lastInputMaskSnapshot = (uint16_t)actor->inputMask;
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
}

#define VFREACT_SYNC_SLOTS(actor, head) \
    do { \
        (actor)->reactionRingTail = (int8_t)(head); \
        (actor)->u9.slots.primary = (head); \
        (actor)->u9.slots.secondary = (int8_t)(head); \
        (actor)->reactionSlotCurrent = (head); \
    } while (0)

#if defined(SHENMUE_S1_SHC)
void vfSyncReactionSlotsToHead(VFActor *actor) {
    VFREACT_SYNC_SLOTS(actor, actor->reactionRingHead);
}
#endif

VFReactResponse vfReactAdvance(VFActor *actor) {
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactSelectScanStopSlot(VFActor *actor) {
    if (!actor->reactionVmProgramCounter->index)
        *(uint8_t *)&actor->functionReactionSlotIndex = actor->u9.slots.primary;
    else
        *(uint8_t *)&actor->functionReactionSlotIndex = actor->u9.slots.secondary;
    actor->reactionVmProgramCounter = (VFActionDescriptor *)actor->reactionVmProgramCounter->parameters;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactPopState(VFActor *actor) {
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactPopState60(VFActor *actor) {
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactSetReactionStateFlags(VFActor *actor) {
    actor->reactionStateFlags |= (int32_t)VFREACT_PARAMETER(actor->reactionVmProgramCounter);
    return vfReactAdvancePastOperand(actor);
}

VFReactResponse vfReactRequireReactionStateFlags(VFActor *actor) {
    if (VFREACT_HAS_FLAGS(actor, actor->reactionStateFlags))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireTargetReactionState(VFActor *actor) {
    if (actor->FMW_U1 targetActor->reactionStateId == VFREACT_WORD(actor->reactionVmProgramCounter, 4)) {
        ++actor->reactionVmProgramCounter;
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireGuardStatAtLeast(VFActor *actor) {
    if ((uint8_t)actor->guardStat >= actor->reactionVmProgramCounter->index) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactSavePriorityWindowContext(VFActor *actor) {
    const uint8_t depth = (uint8_t)actor->reactionStateStackDepth;
    VFREACT_SAVE_WINDOW(actor, depth);
    actor->reactionStateStack[depth].savedProgramCounter = nullptr;
    actor->reactionStateStack[depth].savedInputScanCounter = (int32_t)actor->inputScanCounter;
    actor->reactionStateStack[depth].skipPriorityRestore = 1;
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactPushStateWithoutPriorityRestore(VFActor *actor) {
    actor->reactionStateStack[actor->reactionStateStackDepth].savedProgramCounter = VFREACT_BRANCH(actor, VFREACT_OPERAND(actor));
    actor->reactionStateStack[actor->reactionStateStackDepth].skipPriorityRestore = 1;
    ++actor->reactionStateStackDepth;
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRejectTargetHitStateFlags2(VFActor *actor) {
    if (!VFREACT_HAS_FLAGS(actor, actor->FMW_U1 targetActor->hitStateFlags2))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireTargetHitStateFlags2(VFActor *actor) {
    if (VFREACT_HAS_FLAGS(actor, actor->FMW_U1 targetActor->hitStateFlags2))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactAdvanceIfPrioMaskExcludes(VFActor *actor) {
    uint16_t mask;
    const uint16_t operand = (uint16_t)VFREACT_OPERAND(actor);
    if (operand & 0x400U)
        mask = actor->inputAliasMaskA;
    else if (operand & 0x800U)
        mask = actor->inputAliasMaskB;
    else
        mask = operand;
    if ((mask & (uint16_t)actor->inputMask) == 0) {
        actor->lastInputMaskSnapshot = (uint16_t)actor->inputMask;
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Custom2);
    }
    if ((uint16_t)actor->inputMask == actor->lastInputMaskSnapshot)
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    return VFREACT_RESPONSE_VALUE(CheckPriorityWindow);
}

#define VFREACT_COUNTER(actor, index) (((int8_t *)(actor) + offsetof(VFActor, reactionCounters))[(int8_t)(index)])

int8_t *vfReactCounter(VFActor *actor, uint8_t index) {
    return &VFREACT_COUNTER(actor, index);
}

VFReactResponse vfReactCounterSet(VFActor *actor) {
    VFREACT_COUNTER(actor, actor->reactionVmProgramCounter->resolve) = (int8_t)actor->reactionVmProgramCounter->index;
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactCounterIncrement(VFActor *actor) {
    ++VFREACT_COUNTER(actor, actor->reactionVmProgramCounter->index);
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactCounterDecrement(VFActor *actor) {
    --VFREACT_COUNTER(actor, actor->reactionVmProgramCounter->index);
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactBranchIfCounterGreater(VFActor *actor) {
    if (VFREACT_COUNTER(actor, actor->reactionVmProgramCounter->resolve) > (int8_t)actor->reactionVmProgramCounter->index) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactBranchIfCounterEqual(VFActor *actor) {
    if (VFREACT_COUNTER(actor, actor->reactionVmProgramCounter->resolve) == (int8_t)actor->reactionVmProgramCounter->index) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactBranchIfCounterLess(VFActor *actor) {
    if (VFREACT_COUNTER(actor, actor->reactionVmProgramCounter->resolve) < (int8_t)actor->reactionVmProgramCounter->index) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

bool vfReactFollowupWindowOpen(const VFActor *actor, uint16_t animationId) {
    int16_t frame;
    const uint8_t *record;
    if ((actor->hitStateFlags2 & 0x10U) == 0)
        return false;
    record = shenLookupAnimationIndex(((uint16_t)(animationId & 0x0fffU)), 3);
    if (!record)
        return false;
    frame = 0;
    memcpy(&frame, record + 6, sizeof(frame));
    return ((int16_t)(actor->currentAnimationEndFrame)) < vfReactScaleFrames(actor, frame);
}

VFReactResponse vfReactQueueFollowupIfWindowOpen(VFActor *actor) {
    if ((uint8_t)vfReactFollowupWindowOpen(actor, (uint16_t)VFREACT_OPERAND(actor)) == 1) {
        vfReactStoreAction(&actor->nextAction, VFREACT_PARAMETER(actor->reactionVmProgramCounter));
        actor->delayedReactionTimer = 0;
        actor->delayedReactionStateActive = 0;
        vfSyncReactionSlotsToTail(actor);
        return VFREACT_RESPONSE_VALUE(YieldToCaller);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactSetFallbackFighterId(VFActor *actor) {
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(actor->reactionVmProgramCounter->parameters));
    actor->fighterIdAlt2 = 80;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactResetQueueCursorAndAdvance(VFActor *actor) {
#if defined(SHENMUE_S1_SHC)
    vfSyncReactionSlotsToHead(actor);
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
#else
    const uint8_t head = actor->reactionRingHead;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(actor->reactionVmProgramCounter->parameters));
    VFREACT_SYNC_SLOTS(actor, head);
#endif
    return VFREACT_RESPONSE_VALUE(Continue);
}
#undef VFREACT_SYNC_SLOTS

VFReactResponse vfReactRequireBattleTypeMatch(VFActor *actor) {
    const bool matches = actor->game->battleType == (int8_t)actor->reactionVmProgramCounter->resolve;
    if ((uint8_t)(actor->reactionVmProgramCounter->index ^ (matches ? 1U : 0U)) == 1) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse VF_FlagCheck(VFActor *actor) {
#if defined(SHENMUE_S1_SHC)
    if ((uint8_t)vfHasSkillFlags(VFREACT_PARAMETER(actor->reactionVmProgramCounter)))
#else
    const uint32_t flags = VFREACT_PARAMETER(actor->reactionVmProgramCounter);
    if (((uint32_t)g_playerStats.currentVfSkill[flags >> 30U] & flags & 0x3fffffffU) != 0)
#endif
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactSetStatePtrAndEnd(VFActor *actor) {
    actor->reactionChainFrames = -1;
    actor->reactionResumeProgramCounter = VFREACT_BRANCH(actor, VFREACT_OPERAND(actor));
    return VFREACT_RESPONSE_VALUE(End);
}

VFReactResponse vfReactAdvanceIfCurrentReactAnimMatches(VFActor *actor) {
    if (VFREACT_OPERAND(actor) == actor->currentReactionAnimation) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireContactDecisionFlags(VFActor *actor) {
    if (VFREACT_HAS_FLAGS(actor, actor->contactDecisionMask))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRejectContactDecisionFlags(VFActor *actor) {
    if (!VFREACT_HAS_FLAGS(actor, actor->contactDecisionMask))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireTargetBeforeFrame(VFActor *actor) {
    const uint8_t frame = VFREACT_SCALED_FRAMES(actor, VFREACT_OPERAND(actor));
    if (frame >= actor->FMW_U1 targetActor->currentAnimationEndFrame) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireContactActionFlags(VFActor *actor) {
    if (VFREACT_HAS_FLAGS(actor, actor->contactActionMask))
        return vfReactAdvancePastOperand(actor);
    ++actor->reactionVmProgramCounter;
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactAdvance63(VFActor *actor) {
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequirePairContactUnlatched(VFActor *actor) {
    if ((actor->latchedPairContactPriority & 1) == 0) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequirePairContactPriority(VFActor *actor) {
    if (VFREACT_HAS_FLAGS(actor, actor->latchedPairContactPriority))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactLatchPairContact(VFActor *actor) {
    actor->latchedPairContactPriority |= 1;
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfOnCounterHitFollowup(VFActor *actor) {
    VFMAData *game;
    VFActor *source = &(*actor->FMWP_U hitSourceActor);
    vfReactStoreAction(&(actor->nextAction), ((uint16_t)(source->FMW_U3_U pairFollowupActionWord)) + 0x1b000000U);
    game = &(*actor->game);
    if (game->playerSlot != -1 && source->slotIndex == ((uint8_t)(game->playerSlot)))
        vfmaUpdateCollisionCounter(&((*game)), VFCOLLISION_COUNTER_EVENT_VALUE(HitSequenceEnded), ((uint16_t)(((int8_t)(source->fighterRankId)))));
    actor->delayedReactionTimer = 0;
    actor->delayedReactionStateActive = 0;
    actor->u9.slots.primary = ((uint8_t)(actor->reactionRingTail));
    actor->u9.slots.secondary = actor->reactionRingTail;
    actor->reactionSlotCurrent = ((uint8_t)(actor->reactionRingTail));
    return VFREACT_RESPONSE_VALUE(YieldToCaller);
}

VFReactResponse vfReactRequireTargetGuardCoversHp(VFActor *actor) {
    if ((int16_t)actor->FMW_U1 targetActor->hitDamage >= actor->currentHp) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireGroundContactFlags(VFActor *actor) {
    if (VFREACT_HAS_FLAGS(actor, actor->groundContactFlags))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRejectGroundContactFlags(VFActor *actor) {
    if (!VFREACT_HAS_FLAGS(actor, actor->groundContactFlags))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireMoveFlags(VFActor *actor) {
    if (VFREACT_HAS_FLAGS(actor, actor->moveFlags))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRejectMoveFlags(VFActor *actor) {
    if (!VFREACT_HAS_FLAGS(actor, actor->moveFlags))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireHitStateFlags2(VFActor *actor) {
    if (VFREACT_HAS_FLAGS(actor, actor->hitStateFlags2))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRejectHitStateFlags2(VFActor *actor) {
    if (!VFREACT_HAS_FLAGS(actor, actor->hitStateFlags2))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfStoreQueuedReactionActionWord(VFActor *actor) {
    if (!actor->reactionVmProgramCounter->index)
        actor->FMW_U4 midFrameQueuedReactionActionWord = (int32_t)VFREACT_PARAMETER(actor->reactionVmProgramCounter);
    else
        actor->FMW_U5 endFrameQueuedReactionActionWord = VFREACT_PARAMETER(actor->reactionVmProgramCounter);
    ++actor->reactionVmProgramCounter;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactBranchByAnimSelectFlags(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint8_t row = ((uint8_t)((instruction->index & ((uint8_t)(actor->hitReactionAnimSelectFlags))) << 2));
    const SHEN_BYTE *const table = ((const SHEN_BYTE *)(vfReactBranch(actor, ((int16_t)(vfReactOperand(instruction))))));
    actor->reactionVmProgramCounter = vfReactBranch(actor, ((int32_t)(vfReactU32(table + 4U * row))));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactSetFighterRankId(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    actor->fighterRankId = instruction->index;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactAdvanceIfPrioMaskCameraYawWithinParam(VFActor *actor) {
    int16_t cameraYaw;
    int32_t yaw;
    const uint16_t operand = (uint16_t)VFREACT_OPERAND(actor);
    uint16_t mask = actor->reactionVmProgramCounter->state;
    VFREACT_APPLY_ALIAS(actor, operand, mask);
    if (!actor->inputMask) {
        if (!mask) {
            actor->lastInputMaskSnapshot = (uint16_t)actor->inputMask;
            ++actor->reactionVmProgramCounter;
            return VFREACT_RESPONSE_VALUE(Custom2);
        }
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    }
    if (!mask)
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    if ((uint16_t)actor->inputMask & 0xfc0fU)
        return VFREACT_RESPONSE_VALUE(PopState);
    cameraYaw = (int16_t)vfGetMaskCameraYaw(mask);
    yaw = vfGetMaskCameraYawOffset(actor, actor->inputMask);
    if (vfIsYawWithin(yaw, cameraYaw, VFREACT_WORD(actor->reactionVmProgramCounter, 4))) {
        actor->lastInputMaskSnapshot = (uint16_t)actor->inputMask;
        ++actor->reactionVmProgramCounter;
        return VFREACT_RESPONSE_VALUE(Custom2);
    }
    if (actor->lastInputMaskSnapshot == (uint16_t)actor->inputMask)
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    return VFREACT_RESPONSE_VALUE(CheckPriorityWindow);
}

VFReactResponse vfReactAdvanceIfPrioMaskCameraAndFacingYawWithinParam(VFActor *actor) {
    int32_t cameraYaw;
    int32_t yaw;
    int16_t limit;
    uint16_t operand;
    uint16_t mask;
    if (!actor->inputPressed)
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    if (actor->inputPressed & 0xfe0fU)
        return VFREACT_RESPONSE_VALUE(PopState);
    operand = (uint16_t)VFREACT_OPERAND(actor);
    mask = actor->reactionVmProgramCounter->state;
    VFREACT_APPLY_ALIAS(actor, operand, mask);
    cameraYaw = vfGetMaskCameraYaw(mask);
    yaw = vfGetMaskCameraYawOffset(actor, actor->inputPressed);
    limit = VFREACT_WORD(actor->reactionVmProgramCounter, 4);
    if (!vfIsYawWithin(yaw, cameraYaw, limit))
        return VFREACT_RESPONSE_VALUE(PopState);
    yaw = vfGetMaskCameraYawOffset(actor, actor->inputMask);
    if (!vfIsYawWithin(yaw, cameraYaw, limit))
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->lastInputMaskSnapshot = (uint16_t)actor->inputMask;
    ++actor->reactionVmProgramCounter;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactBranchIfPrioMaskCameraYawWithin90Deg(VFActor *actor) {
    int16_t cameraYaw;
    int32_t yaw;
    const uint16_t operand = (uint16_t)VFREACT_OPERAND(actor);
    uint16_t mask = actor->reactionVmProgramCounter->state;
    VFREACT_APPLY_ALIAS(actor, operand, mask);
    if (!actor->inputMask) {
        if (!mask) {
            actor->lastInputMaskSnapshot = (uint16_t)actor->inputMask;
            actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
            return VFREACT_RESPONSE_VALUE(Custom2);
        }
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    }
    if (!mask)
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    if ((uint16_t)actor->inputMask & 0xfc0fU)
        return VFREACT_RESPONSE_VALUE(PopState);
    cameraYaw = (int16_t)vfGetMaskCameraYaw(mask);
    yaw = vfGetMaskCameraYawOffset(actor, actor->inputMask);
    if (vfIsYawWithin(yaw, cameraYaw, 0x4000)) {
        actor->lastInputMaskSnapshot = (uint16_t)actor->inputMask;
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Custom2);
    }
    if (actor->lastInputMaskSnapshot == (uint16_t)actor->inputMask)
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    return VFREACT_RESPONSE_VALUE(CheckPriorityWindow);
}

VFReactResponse vfReactAdvanceIfPrioMaskCameraYawOutside90Deg(VFActor *actor) {
    int16_t cameraYaw;
    int32_t yaw;
    const uint16_t operand = (uint16_t)VFREACT_OPERAND(actor);
    uint16_t mask = actor->reactionVmProgramCounter->state;
    VFREACT_APPLY_ALIAS(actor, operand, mask);
    cameraYaw = (int16_t)vfGetMaskCameraYaw(mask);
    yaw = vfGetMaskCameraYawOffset(actor, actor->inputMask);
    if (!vfIsYawWithin(yaw, cameraYaw, 0x4000)) {
        actor->lastInputMaskSnapshot = (uint16_t)actor->inputMask;
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Custom2);
    }
    if (actor->lastInputMaskSnapshot == (uint16_t)actor->inputMask)
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    return VFREACT_RESPONSE_VALUE(CheckPriorityWindow);
}

VFReactResponse vfReactBranchByScannedCameraYaw(VFActor *actor) {
    const uint16_t sector = actor->inputHistory[actor->inputHistoryIndex].directionMask;
    const int32_t yaw = vfReactContactYaw(actor, sector) - ((int16_t)(VFReactionCameraYaw())) + 0x8000;
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const SHEN_BYTE *const bytes = ((const SHEN_BYTE *)(instruction));
    if (((float)(vfReactS16(bytes + 8))) >= vfReactAbsYaw(yaw))
        actor->reactionVmProgramCounter = vfReactBranch(actor, ((int16_t)(vfReactOperand(instruction))));
    else if (((float)(vfReactS16(bytes + 10))) >= vfReactAbsYaw(yaw - 0x8000))
        actor->reactionVmProgramCounter = vfReactBranch(actor, vfReactS16(instruction->parameters));
    else
        actor->reactionVmProgramCounter = vfReactBranch(actor, vfReactS16(instruction->parameters + 2));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactOpenCameraYawPriorityWindow(VFActor *actor) {
    int32_t yaw;
    uint16_t inputMask;
    int16_t limit;
    const uint16_t operand = (uint16_t)VFREACT_OPERAND(actor);
    uint16_t mask = operand & 0xf0U;
    VFREACT_APPLY_ALIAS(actor, operand, mask);
    actor->inputWindowFramesRemaining = VFREACT_SCALED_FRAMES(actor, VFREACT_INDEX(actor));
    actor->inputWindowAllowedMask = mask;
    ++actor->reactionVmProgramCounter;
    yaw = vfGetMaskCameraYawOffset(actor, actor->inputMask);
    limit = VFREACT_WORD(actor->reactionVmProgramCounter, 4);
    inputMask = (uint16_t)actor->inputMask;
    if (inputMask == actor->lastInputMaskSnapshot)
        return VFREACT_RESPONSE_VALUE(Continue);
    if ((inputMask & 0xf0U) == 0)
        return VFREACT_RESPONSE_VALUE(PopState);
    if (vfIsYawWithin(yaw, -0x8000, (int16_t)(0x8000 - limit)))
        return VFREACT_RESPONSE_VALUE(PopState);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactAdvance78(VFActor *actor) {
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactSelectStageHitObjectSide(VFActor *actor) {
    VFStageObject *object;
    uint8_t side = actor->reactionVmProgramCounter->state;
    for (object = g_vfObjectRoot; object; object = object->next) {
        if ((object->VFSO_U3 stateFlags & 1U) != 0 && object->VFSO_U12 character == actor->character)
            return VFREACT_RESPONSE_VALUE(PopState);
    }
    for (object = g_vfObjectRoot; object; object = object->next) {
        uint16_t yaw;
        if (object->VFSO_U1 state != 0 || (object->VFSO_U3 stateFlags & 1U) != 0 || (object->flags & 0xb00000U) != 0xb00000U ||
            ((object->VFSO_U5 environmentFlags >> actor->slotIndex) & 1) == 0) {
            continue;
        }
        if (object->VFSO_U2 object->VFSAW_U state == 2) {
            Vector3 otherPosition;
            uint16_t towardActor;
            int32_t difference;
            int32_t absolute;
            int16_t otherYaw = 0;
            if (object->VFSO_U10 otherCharacter) {
                otherPosition = GetPositionForEntity(&object->VFSO_U10 otherCharacter->entity.node);
            } else {
                otherPosition.x = 0.0f;
                otherPosition.y = 0.0f;
                otherPosition.z = 0.0f;
            }
            if (object->VFSO_U10 otherCharacter) {
                const CharacterNode *node;
                for (node = &object->VFSO_U10 otherCharacter->entity.node; node; node = node->child)
                    otherYaw = ((int16_t)(otherYaw + node->rotation.y));
            }
            towardActor =
                Shenmue_Atan2Fixed(actor->FMWP_U2 contactCurrentPosition.x - otherPosition.x, actor->FMWP_U2 contactCurrentPosition.z - otherPosition.z);
            difference = otherYaw - ((int32_t)(towardActor));
            absolute = ((int32_t)(SHEN_FABS(((double)(((float)(difference)))))));
            if (((uint16_t)(absolute - 10241)) <= 12286U) {
                if (((int32_t)(actor->stageHitObjectIndex)) == object->VFSO_U objectIndex)
                    actor->stageHitObjectIndex = -1;
                continue;
            }
        }
        yaw =
            Shenmue_Atan2Fixed(actor->FMWP_U2 contactCurrentPosition.x - object->position.x, actor->FMWP_U2 contactCurrentPosition.z - object->position.z);
        if ((((uint16_t)(0x4000U - actor->temporaryFacingAngle + yaw)) & 0x8000U) != 0)
            side ^= 1U;
        if (side == 0) {
            actor->reactionVmProgramCounter = ((VFActionDescriptor *)(actor->reactionVmProgramCounter->parameters));
            actor->stageHitObjectIndex = ((int8_t)(object->VFSO_U objectIndex));
            return VFREACT_RESPONSE_VALUE(Continue);
        }
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireMotionFlags(VFActor *actor) {
    if (VFREACT_HAS_FLAGS(actor, actor->motionFlags))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireMotionFlags81(VFActor *actor) {
    if (VFREACT_HAS_FLAGS(actor, actor->motionFlags))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireHitFlags(VFActor *actor) {
    if (VFREACT_HAS_FLAGS(actor, actor->hitFlags))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRejectHitFlags(VFActor *actor) {
    if (!VFREACT_HAS_FLAGS(actor, actor->hitFlags))
        return vfReactAdvancePastOperand(actor);
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireTargetHpAtMost(VFActor *actor) {
    if (actor->FMW_U1 targetActor->currentHp <= VFREACT_OPERAND(actor)) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireTargetFightStyle(VFActor *actor) {
    if (actor->FMW_U1 targetActor->fightStyleIndex == VFREACT_INDEX(actor)) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

uint8_t vfReadMoveAnimType(uint8_t moveId) {
    uint8_t local;
    static constexpr SHEN_ARRAY(uint8_t, 5, kAnimSetTypes) = {0, 0, 32, 64, 80};
    uint8_t bank = 1;
    while (moveId >= kAnimSetTypes[bank + 1]) {
        if (++bank >= 4)
            return 0xff;
    }
    local = ((uint8_t)(moveId - kAnimSetTypes[bank]));
    if (local == 0xff)
        return 0xff;
    return (&g_vfMoveAnimTypeLut[0][0])[20 * (bank - 1) + local];
}

VFReactResponse vfReactRequireMoveAnimTypeAtLeast(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint8_t type = vfReadMoveAnimType(instruction->index);
    if (type == 0xff || type < instruction->resolve)
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireHpRegenerationPhase(VFActor *actor) {
    if (actor->slot->VFSRS_U4_U currentHpRegenerationPhase == actor->reactionVmProgramCounter->index) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequireTargetGuardState(VFActor *actor) {
    if (actor->FMW_U1 targetActor->guardState == VFREACT_INDEX(actor)) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactBranchByConditionClass(VFActor *actor) {
    const uint16_t condition = (uint16_t)actor->reactionConditionFlags;
    if ((uint32_t)VFREACT_OPERAND(actor) == (condition & 0xff00U) && (condition & 0x1fU) != 0)
        actor->reactionVmProgramCounter = VFREACT_BRANCH(actor, VFREACT_WORD(actor->reactionVmProgramCounter, 4));
    else
        ++actor->reactionVmProgramCounter;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireTargetStateFlagBit(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint8_t bit = ((uint8_t)(vfReactU32(instruction->parameters))) & 31U;
    if ((actor->FMW_U1 targetActor->stateFlags2 & (1U << bit)) == 0)
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = instruction + 1;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactStoreNestedActorChara(VFActor *actor) {
    actor->savedNestedActorCharacter = actor->FMW_U1 targetActor->character;
    actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactAdvanceIfNestedActorCharaMatches(VFActor *actor) {
    if (actor->savedNestedActorCharacter == actor->FMW_U1 targetActor->character) {
        actor->reactionVmProgramCounter = VFREACT_AFTER_WORD(actor);
        return VFREACT_RESPONSE_VALUE(Continue);
    }
    return VFREACT_RESPONSE_VALUE(PopState);
}

SHEN_INLINE constexpr VFReactResponse (*g_vfReactCallbacks[93])(VFActor *) = {vfReactAdvanceIfPrioFlagsAndMaskMatch, vfReactAdvanceIfPrioMaskMatches,
    vfReactAdvanceIfPrioMaskIntersects, vfReactOpenPriorityWindow, vfReactSetPriorityScanDuration, vfOnNewReactionAction, vfReactQueueActionAndYield,
    vfReactRequireGroundContactFlags, vfReactRequireMoveFlags, vfReactRequireHitStateFlags2, vfReactRejectGroundContactFlags, vfReactRejectMoveFlags,
    vfReactRejectHitStateFlags2, vfReactSetStatePtrAndAdvanceInline, vfReactBranchIfConditionFlagsMatch, vfReactPushState, vfReactEndAndResetChain, vfReactJump,
    vfReactYieldUntilReactionFrame, vfReactRandomThreshold, vfReactRequireHpPhaseSettled, vfReactScheduleRootReaction, vfReactRequireConditionFlags,
    vfReactBeginIndefiniteDelay, vfReactClearDelayAndAdvance, vfReactClearRootReactPcAndAdvance, vfReactRequireTargetDistanceAtLeast,
    vfReactRequireTargetDistanceBelow, vfReactRequireQueuedActionFlags, vfReactRequireBeforeReactionMidFrame, vfReactAdvanceIfPrioFlagsIntersect,
    vfReactAdvance, vfReactSelectScanStopSlot, vfReactPopState, vfReactSetReactionStateFlags, vfReactRequireReactionStateFlags,
    vfReactRequireTargetReactionState, vfReactRequireGuardStatAtLeast, vfReactSavePriorityWindowContext, vfReactPushStateWithoutPriorityRestore,
    vfReactBranchByScannedDirection, vfReactRejectTargetHitStateFlags2, vfReactRequireTargetHitStateFlags2, vfReactAdvanceIfPrioMaskExcludes, vfReactCounterSet,
    vfReactCounterIncrement, vfReactCounterDecrement, vfReactBranchIfCounterGreater, vfReactBranchIfCounterEqual, vfReactBranchIfCounterLess,
    vfReactQueueFollowupIfWindowOpen, vfReactSetFallbackFighterId, vfReactResetQueueCursorAndAdvance, vfReactRequireBattleTypeMatch, VF_FlagCheck,
    vfReactSetStatePtrAndEnd, vfReactAdvanceIfCurrentReactAnimMatches, vfUpdateReactionStateDelay, vfReactRequireContactDecisionFlags,
    vfReactRejectContactDecisionFlags, vfReactPopState60, vfReactRequireTargetBeforeFrame, vfReactRequireContactActionFlags, vfReactAdvance63,
    vfReactRequirePairContactPriority, vfReactRequirePairContactUnlatched, vfReactLatchPairContact, vfOnCounterHitFollowup, vfReactRequireTargetGuardCoversHp,
    vfStoreQueuedReactionActionWord, vfReactBranchByAnimSelectFlags, vfReactSetFighterRankId, vfReactAdvanceIfPrioMaskCameraYawWithinParam,
    vfReactAdvanceIfPrioMaskCameraAndFacingYawWithinParam, vfReactBranchIfPrioMaskCameraYawWithin90Deg, vfReactAdvanceIfPrioMaskCameraYawOutside90Deg,
    vfReactBranchByScannedCameraYaw, vfReactOpenCameraYawPriorityWindow, vfReactAdvance78, vfReactSelectStageHitObjectSide, vfReactRequireMotionFlags,
    vfReactRequireMotionFlags81, vfReactRequireHitFlags, vfReactRejectHitFlags, vfReactRequireTargetHpAtMost, vfReactRequireTargetFightStyle,
    vfReactRequireMoveAnimTypeAtLeast, vfReactRequireHpRegenerationPhase, vfReactRequireTargetGuardState, vfReactBranchByConditionClass,
    vfReactRequireTargetStateFlagBit, vfReactStoreNestedActorChara, vfReactAdvanceIfNestedActorCharaMatches};

VFStateMachineResult RunReactionStateMachine(VFActor *actor) {
    int16_t savedInputMask;
    uint16_t savedLastInputMask;
    uint16_t savedInputPressed;
    VFActionDescriptor *savedProgramCounter;
    int32_t savedOverride;
    uint16_t scanMask;
    if (!actor->reactionVmProgramCounter)
        return VFSTATE_MACHINE_RESULT_VALUE(Finished);
    savedInputMask = actor->inputMask;
    savedLastInputMask = actor->lastInputMaskSnapshot;
    savedInputPressed = actor->inputPressed;
    savedProgramCounter = actor->reactionVmProgramCounter;
    savedOverride = actor->reactionOverrideActive;
    actor->reactionStateStackDepth = 0;
    actor->inputHistoryIndex = ((uint8_t)((((uint8_t)(actor->reactionRingTail)) - 1U) & 31U));
    scanMask = actor->queuedAction.state == 13 ? 0x01f2U : 0x00f0U;
    actor->inputMask = ((int16_t)(((uint16_t)(actor->inputMask)) & scanMask));
    actor->inputPressed &= scanMask;
    actor->lastInputMaskSnapshot = ((uint16_t)(actor->inputMask));
    actor->inputScanCounter = (actor->inputHistoryIndex - ((uint8_t)(actor->otherPriorityFlags))) & 31U;
    actor->inputWindowFramesRemaining = 0;
    actor->inputWindowAllowedMask = 0;
    for (;;) {
        VFReactResponse response = g_vfReactCallbacks[actor->reactionVmProgramCounter->opcode](actor);
        if (response == VFREACT_RESPONSE_VALUE(CheckPriorityWindow)) {
            if (actor->inputWindowAllowedMask != 0) {
                const uint16_t remaining = actor->inputWindowFramesRemaining;
                actor->inputWindowFramesRemaining = ((uint16_t)(remaining - 1U));
                if (remaining == 0) {
                    response = VFREACT_RESPONSE_VALUE(PopState);
                } else {
                    actor->lastInputMaskSnapshot = ((uint16_t)(actor->inputMask));
                    if (actor->inputMask != 0 && ((~actor->inputWindowAllowedMask & ((uint16_t)(actor->inputMask))) != 0)) {
                        response = VFREACT_RESPONSE_VALUE(PopState);
                    } else {
                        if (actor->inputMask != 0) {
                            actor->inputWindowAllowedMask = ((uint16_t)(actor->inputMask));
                        }
                        response = VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
                    }
                }
            } else {
                response = actor->inputMask != ((int16_t)(actor->lastInputMaskSnapshot)) ? VFREACT_RESPONSE_VALUE(ContinuePriorityScan) : VFREACT_RESPONSE_VALUE(PopState);
            }
        }
        if (response == VFREACT_RESPONSE_VALUE(Continue) || response == VFREACT_RESPONSE_VALUE(Custom2)) {
            continue;
        }
        if (response == VFREACT_RESPONSE_VALUE(ContinuePriorityScan)) {
            uint8_t stopIndex;
            bool pop;
            const int32_t scanCounter = ((int32_t)(actor->inputScanCounter));
            --actor->inputScanCounter;
            stopIndex = ((uint8_t)(actor->functionReactionSlotIndex));
            pop = scanCounter < 0 || actor->inputHistoryIndex == stopIndex;
            if (!pop) {
                const VFInputHistoryEntry *priority;
                uint8_t wrapped;
                uint8_t windowCount;
                uint8_t position;
                const uint8_t oldestIndex = ((uint8_t)(actor->otherPriorityFlags));
                const uint8_t index = ((uint8_t)((actor->inputHistoryIndex - 1U) & 31U));
                actor->inputHistoryIndex = index;
                priority = &(actor->inputHistory[index]);
                actor->inputMask = ((int16_t)(priority->mask & 0xf0U));
                wrapped = oldestIndex >= index ? 1U : 0U;
                windowCount = stopIndex <= oldestIndex ? wrapped : ((uint8_t)(wrapped + 1U));
                position = stopIndex <= index ? windowCount : ((uint8_t)(windowCount - 1U));
                if (((int8_t)(position)) < 1) {
                    actor->inputPressed = priority->pressed & actor->currentReactionFlagFilter;
                    pop = (priority->pressed & actor->previousReactionFlagFilter) != actor->inputPressed;
                } else {
                    actor->inputPressed = priority->pressed & 0xf0U;
                }
            }
            if (pop && !PopReactionState(actor)) {
                actor->reactionChainFrames = 0;
                break;
            }
            continue;
        }
        if (response == VFREACT_RESPONSE_VALUE(PopState)) {
            if (!PopReactionState(actor)) {
                actor->reactionChainFrames = 0;
                break;
            }
            continue;
        }
        if (response == VFREACT_RESPONSE_VALUE(YieldToCaller)) {
            return VFSTATE_MACHINE_RESULT_VALUE(YieldToCaller);
        }
        if (response == VFREACT_RESPONSE_VALUE(EndAndResetChain)) {
            actor->reactionChainFrames = 0;
        }
        if (response == VFREACT_RESPONSE_VALUE(End) || response == VFREACT_RESPONSE_VALUE(EndAndResetChain)) {
            break;
        }
    }
    actor->lastInputMaskSnapshot = savedLastInputMask;
    actor->inputMask = savedInputMask;
    actor->inputPressed = savedInputPressed;
    actor->reactionVmProgramCounter = savedProgramCounter;
    actor->reactionOverrideActive = savedOverride;
    return VFSTATE_MACHINE_RESULT_VALUE(Finished);
}

int32_t VFReactionCameraYaw() {
    return ReturnCurrentFixed16Angle();
}

bool vfIsYawWithin(int32_t yaw, int32_t center, int16_t range) {
    if (!(SHEN_FABS((float)((int16_t)(yaw - center))) > (float)range))
        return true;
    return false;
}

void vfResetReactionProgram(VFActor *actor) {
    actor->reactionResumeProgramCounter = nullptr;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(((SHEN_BYTE *)(((const SHEN_BYTE *)(actor->reactionScriptBase))))));
    actor->delayedReactionTimer = 0;
    actor->delayedReactionStateActive = 0;
}

#endif
