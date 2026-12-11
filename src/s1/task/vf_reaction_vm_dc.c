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

uint16_t vfReactOperand(const VFActionDescriptor *instruction) {
    return ((uint16_t)(instruction->state | (instruction->resolve << 8)));
}

int16_t vfReactS16(const SHEN_BYTE *bytes) {
    return ((int16_t)((VFREACT_BYTE(bytes[0]) << 8) | VFREACT_BYTE(bytes[1])));
}

uint32_t vfReactU32(const SHEN_BYTE *bytes) {
    return (((uint32_t)(VFREACT_BYTE(bytes[0]))) << 24U) | (((uint32_t)(VFREACT_BYTE(bytes[1]))) << 16U) |
        (((uint32_t)(VFREACT_BYTE(bytes[2]))) << 8U) | VFREACT_BYTE(bytes[3]);
}

VFActionDescriptor *vfReactBranch(const VFActor *actor, int32_t offset) {
    return ((VFActionDescriptor *)(((SHEN_BYTE *)(((const SHEN_BYTE *)(actor->reactionScriptBase)))) + offset));
}

void vfReactStoreAction(VFActionStorage *destination, uint32_t word) {
    const uint32_t value = word;
    memcpy(destination, &value, sizeof(value));
}

uint8_t vfReactScaleFrames(const VFActor *actor, int32_t frames) {
    const double value = 1.0 / ((double)(actor->timeScale)) * ((double)(frames)) + 0.5;
    return value > -9.2233720368547758e18 && value < 9.2233720368547758e18 ? ((uint8_t)(((int32_t)(value)))) : 0;
}

uint16_t vfReactAliasMask(const VFActor *actor, uint16_t operand, uint16_t mask) {
    if ((operand & 0x400U) != 0)
        mask = ((uint16_t)(mask | actor->inputAliasMaskA));
    if ((operand & 0x800U) != 0)
        mask = ((uint16_t)(mask | actor->inputAliasMaskB));
    return mask;
}

uint32_t vfReactSelectAliasMask(const VFActor *actor, uint16_t operand) {
    if ((operand & 0x400U) != 0)
        return actor->inputAliasMaskA;
    if ((operand & 0x800U) != 0)
        return ((uint32_t)(actor->inputAliasMaskB));
    return operand;
}

int16_t vfReactContactYaw(const VFActor *actor, uint16_t sectorMask) {
    const int8_t target = actor->targetSlotIndex;
    const bool useContact =
        actor->FMW_U6 contactPoints[target] < 3.0f && (actor->groundContactFlags & 1) == 0 && (actor->FMW_U1 targetActor->moveFlags & 0x20U) == 0;
    const uint16_t facing = useContact ? actor->contactAngles[target] : actor->facingYaw;
    return ((int16_t)(g_vfCameraYawAngles[(sectorMask >> 4U) & 0x0fU] - facing));
}

int16_t vfCalcFacingYawDelta(const VFActor *actor, uint16_t sectorMask) {
    return ((int16_t)(vfReactContactYaw(actor, sectorMask) + 0x8000 - ((int16_t)(VFReactionCameraYaw()))));
}

float vfReactAbsYaw(int32_t yaw) {
    return SHEN_FABS(((float)(((int16_t)(yaw)))));
}

VFReactResponse vfReactContinueOrScan(const VFActor *actor, uint16_t inputMask) {
    return inputMask != actor->lastInputMaskSnapshot ? VFREACT_RESPONSE_VALUE(CheckPriorityWindow) : VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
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
    VFActionDescriptor *instruction;
    uint16_t mask;
    const uint16_t flags = actor->inputPressed;
    if (!flags)
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    instruction = actor->reactionVmProgramCounter;
    mask = ((uint8_t)(vfReactAliasMask(actor, vfReactOperand(instruction), instruction->state)));
    if (mask != flags || mask != ((uint16_t)(actor->inputMask)))
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->lastInputMaskSnapshot = mask;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactAdvanceIfPrioMaskMatches(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint16_t operand = vfReactOperand(instruction);
    const uint16_t mask = vfReactAliasMask(actor, operand, operand & 0xffU);
    const uint16_t inputMask = ((uint16_t)(actor->inputMask));
    if (mask != inputMask)
        return vfReactContinueOrScan(actor, inputMask);
    actor->lastInputMaskSnapshot = mask;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Custom2);
}

VFReactResponse vfReactAdvanceIfPrioMaskIntersects(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint16_t inputMask = ((uint16_t)(actor->inputMask));
    if ((vfReactSelectAliasMask(actor, vfReactOperand(instruction)) & inputMask) == 0)
        return vfReactContinueOrScan(actor, inputMask);
    actor->lastInputMaskSnapshot = inputMask;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Custom2);
}

VFReactResponse vfReactOpenPriorityWindow(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint8_t mask = ((uint8_t)(vfReactAliasMask(actor, vfReactOperand(instruction), instruction->state)));
    const uint8_t frames = vfReactScaleFrames(actor, ((int8_t)(instruction->index)));
    uint16_t inputMask;
    actor->inputWindowAllowedMask = mask;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    inputMask = ((uint16_t)(actor->inputMask));
    actor->inputWindowFramesRemaining = frames;
    if (actor->lastInputMaskSnapshot != inputMask && (~((uint32_t)(mask)) & inputMask) != 0)
        return VFREACT_RESPONSE_VALUE(PopState);
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactSetPriorityScanDuration(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint8_t frames = vfReactScaleFrames(actor, ((int8_t)(instruction->index)));
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    actor->inputScanCounter = frames;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfOnNewReactionAction(VFActor *actor);

VFReactResponse vfReactQueueActionAndYield(VFActor *actor) {
    if ((actor->motionFlags & 0x40000U) == 0) {
        const uint32_t word = vfReactU32(actor->reactionVmProgramCounter->parameters);
        actor->u9.slots.secondary = actor->reactionRingTail;
        actor->reactionSlotCurrent = ((uint8_t)(actor->reactionRingTail));
        vfReactStoreAction(&(actor->nextAction), word);
    }
    return VFREACT_RESPONSE_VALUE(YieldToCaller);
}

VFReactResponse vfReactRequireFlags(VFActor *actor, uint32_t value, bool require) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    if (((vfReactU32(instruction->parameters) & value) != 0) != require)
        return VFREACT_RESPONSE_VALUE(PopState);

    actor->reactionVmProgramCounter = instruction + 1;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireGroundContactFlags(VFActor *actor) {
    return vfReactRequireFlags(actor, ((uint32_t)(actor->groundContactFlags)), true);
}

VFReactResponse vfReactRequireMoveFlags(VFActor *actor) {
    return vfReactRequireFlags(actor, actor->moveFlags, true);
}

VFReactResponse vfReactRequireHitStateFlags2(VFActor *actor) {
    return vfReactRequireFlags(actor, actor->hitStateFlags2, true);
}

VFReactResponse vfReactRejectGroundContactFlags(VFActor *actor) {
    return vfReactRequireFlags(actor, ((uint32_t)(actor->groundContactFlags)), false);
}

VFReactResponse vfReactRejectMoveFlags(VFActor *actor) {
    return vfReactRequireFlags(actor, actor->moveFlags, false);
}

VFReactResponse vfReactRejectHitStateFlags2(VFActor *actor) {
    return vfReactRequireFlags(actor, actor->hitStateFlags2, false);
}

VFReactResponse vfReactSetStatePtrAndAdvanceInline(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    VFActionDescriptor *const resume = vfReactBranch(actor, ((int16_t)(vfReactOperand(instruction))));
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    actor->reactionResumeProgramCounter = resume;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactBranchIfConditionFlagsMatch(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const int32_t condition = ((int16_t)(vfReactOperand(instruction)));
    if (((uint32_t)(condition)) == actor->reactionConditionFlags)
        actor->reactionVmProgramCounter = vfReactBranch(actor, vfReactS16(instruction->parameters));
    else
        actor->reactionVmProgramCounter = instruction + 1;
    return VFREACT_RESPONSE_VALUE(Continue);
}

void vfReactSaveStackEntry(VFActor *actor, VFReactionStateStackEntry *entry) {
    entry->savedInputPressed = actor->inputPressed;
    entry->savedInputMask = ((uint16_t)(actor->inputMask));
    entry->savedLastInputMask = actor->lastInputMaskSnapshot;
    entry->savedInputHistoryIndex = actor->inputHistoryIndex;
    entry->savedWindowAllowedMask = actor->inputWindowAllowedMask;
    entry->savedWindowFramesRemaining = vfReactScaleFrames(actor, actor->inputWindowFramesRemaining);
}

VFReactResponse vfReactPushState(VFActor *actor) {
    VFReactionStateStackEntry *entry = &(actor->reactionStateStack[((uint8_t)(actor->reactionStateStackDepth))]);
    vfReactSaveStackEntry(&((*actor)), &((*entry)));
    entry->savedProgramCounter = vfReactBranch(actor, ((int16_t)(vfReactOperand(actor->reactionVmProgramCounter))));
    entry->savedInputScanCounter = ((int32_t)(actor->inputScanCounter));
    entry->skipPriorityRestore = 0;
    ++actor->reactionStateStackDepth;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(actor->reactionVmProgramCounter->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactEndAndResetChain(VFActor *actor) {
    return VFREACT_RESPONSE_VALUE(EndAndResetChain);
}

VFReactResponse vfReactJump(VFActor *actor) {
    actor->reactionVmProgramCounter = vfReactBranch(actor, ((int16_t)(vfReactOperand(actor->reactionVmProgramCounter))));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactYieldUntilReactionFrame(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    uint16_t reference = actor->reactionEndFrame;
    VFActionDescriptor *next;
    uint16_t timer;
    if (instruction->state == 0)
        reference = actor->reactionMidFrame;
    else if (instruction->state == 2)
        reference = actor->reactionState02EndFrame;
    next = ((VFActionDescriptor *)(instruction->parameters));
    actor->reactionVmProgramCounter = next;
    timer = ((uint16_t)(vfReactScaleFrames(actor, ((int8_t)(instruction->index))) + reference));
    if (((uint16_t)(actor->currentAnimationEndFrame + 1)) >= timer)
        return VFREACT_RESPONSE_VALUE(Continue);
    actor->u9.slots.primary = ((uint8_t)(actor->reactionRingTail));
    actor->u9.slots.secondary = actor->reactionRingTail;
    actor->reactionSlotCurrent = ((uint8_t)(actor->reactionRingTail));
    actor->delayedReactionTimer = timer;
    actor->reactionResumeProgramCounter = next;
    return VFREACT_RESPONSE_VALUE(YieldToCaller);
}

VFReactResponse vfReactRandomThreshold(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const float roll = ((float)(((double)(NextVFFrameEventRandomWord())) * 0.000030517578125));
    const float threshold = ((float)(((int32_t)(vfReactU32(instruction->parameters))))) * 1.5258789e-05f;
    if (threshold < roll)
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = instruction + 1;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireHpPhaseSettled(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const VFSlotRuntimeState *slot = &(*actor->slot);
    if (slot->VFSRS_U4_U currentHpRegenerationPhase != instruction->index || slot->VFSRS_U4_U hpPhaseIncrement != 0)
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactScheduleRootReaction(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const int16_t yaw = ((int16_t)(vfReactOperand(instruction)));
    const uint8_t delay = vfReactScaleFrames(actor, ((int8_t)(instruction->index)));
    VFActionDescriptor *const program = vfReactBranch(actor, vfReactS16(instruction->parameters));
    if (yaw) {
        actor->scheduledReactionYaw = yaw;
        actor->reactionVmProgramCounter = instruction + 1;
        actor->alternateRootReactionDelayFrames = delay;
        actor->pendingAlternateRootReactionProgram = program;
    } else {
        actor->rootReactionDelayFrames = delay;
        actor->reactionVmProgramCounter = instruction + 1;
        actor->rootReactionVmProgramCounter = program;
    }
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireConditionFlags(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const int32_t condition = ((int16_t)(vfReactOperand(instruction)));
    if (actor->reactionConditionFlags != ((uint32_t)(condition)))
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactBeginIndefiniteDelay(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    actor->reactionResumeProgramCounter = instruction;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    actor->delayedReactionTimer = 0x7fff;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactClearDelayAndAdvance(VFActor *actor) {
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(actor->reactionVmProgramCounter->parameters));
    actor->reactionResumeProgramCounter = nullptr;
    actor->delayedReactionTimer = 0;
    actor->delayedReactionStateActive = 0;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactClearRootReactPcAndAdvance(VFActor *actor) {
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(actor->reactionVmProgramCounter->parameters));
    actor->rootReactionVmProgramCounter = nullptr;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireTargetDistanceAtLeast(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const float threshold = ((float)(((int32_t)(vfReactU32(instruction->parameters))))) * 1.5258789e-05f;
    if (!(actor->FMW_U6 contactPoints[actor->targetSlotIndex] >= threshold))
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = instruction + 1;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireTargetDistanceBelow(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const float threshold = ((float)(((int32_t)(vfReactU32(instruction->parameters))))) * 1.5258789e-05f;
    if (!(threshold > actor->FMW_U6 contactPoints[actor->targetSlotIndex]))
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = instruction + 1;
    return VFREACT_RESPONSE_VALUE(Continue);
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
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint16_t limit = ((uint16_t)(vfReactScaleFrames(actor, ((int8_t)(instruction->index))) + actor->reactionMidFrame));
    if (((uint16_t)(actor->currentAnimationEndFrame + 1)) > limit)
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactAdvanceIfPrioFlagsIntersect(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    if ((vfReactOperand(instruction) & actor->inputPressed) == 0)
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    actor->lastInputMaskSnapshot = ((uint16_t)(actor->inputMask));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactAdvance(VFActor *actor) {
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(actor->reactionVmProgramCounter->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactSelectScanStopSlot(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint8_t slot = instruction->index ? ((uint8_t)(actor->u9.slots.secondary)) : actor->u9.slots.primary;
    actor->functionReactionSlotIndex = ((int16_t)((actor->functionReactionSlotIndex & 0xff00) | slot));
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactPopState(VFActor *actor) {
    return VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactSetReactionStateFlags(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    actor->reactionStateFlags |= ((int32_t)(vfReactU32(instruction->parameters)));
    actor->reactionVmProgramCounter = instruction + 1;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireReactionStateFlags(VFActor *actor) {
    return vfReactRequireFlags(actor, ((uint32_t)(actor->reactionStateFlags)), true);
}

VFReactResponse vfReactRequireTargetReactionState(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    if (((int32_t)(actor->FMW_U1 targetActor->reactionStateId)) != vfReactS16(instruction->parameters))
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = instruction + 1;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireGuardStatAtLeast(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    if (((uint8_t)(actor->guardStat)) < instruction->index)
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactSavePriorityWindowContext(VFActor *actor) {
    VFReactionStateStackEntry *entry = &(actor->reactionStateStack[((uint8_t)(actor->reactionStateStackDepth))]);
    vfReactSaveStackEntry(&((*actor)), &((*entry)));
    entry->savedProgramCounter = nullptr;
    entry->skipPriorityRestore = 1;
    entry->savedInputScanCounter = ((int32_t)(actor->inputScanCounter));
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(actor->reactionVmProgramCounter->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactPushStateWithoutPriorityRestore(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    actor->reactionStateStack[actor->reactionStateStackDepth].savedProgramCounter = vfReactBranch(actor, ((int16_t)(vfReactOperand(instruction))));
    actor->reactionStateStack[actor->reactionStateStackDepth].skipPriorityRestore = 1;
    ++actor->reactionStateStackDepth;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactBranchByScannedDirection(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint32_t mask2 = actor->inputHistory[actor->inputHistoryIndex].sectorMask;
    if ((mask2 & actor->inputAliasMaskA) != 0)
        actor->reactionVmProgramCounter = vfReactBranch(actor, ((int16_t)(vfReactOperand(instruction))));
    else if ((mask2 & ((uint32_t)(actor->inputAliasMaskB))) != 0)
        actor->reactionVmProgramCounter = vfReactBranch(actor, vfReactS16(instruction->parameters));
    else
        actor->reactionVmProgramCounter = vfReactBranch(actor, vfReactS16(instruction->parameters + 2));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRejectTargetHitStateFlags2(VFActor *actor) {
    return vfReactRequireFlags(actor, actor->FMW_U1 targetActor->hitStateFlags2, false);
}

VFReactResponse vfReactRequireTargetHitStateFlags2(VFActor *actor) {
    return vfReactRequireFlags(actor, actor->FMW_U1 targetActor->hitStateFlags2, true);
}

VFReactResponse vfReactAdvanceIfPrioMaskExcludes(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint16_t inputMask = ((uint16_t)(actor->inputMask));
    if ((vfReactSelectAliasMask(actor, vfReactOperand(instruction)) & inputMask) != 0)
        return vfReactContinueOrScan(actor, inputMask);
    actor->lastInputMaskSnapshot = inputMask;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Custom2);
}

int8_t *vfReactCounter(VFActor *actor, uint8_t index) {
    return ((int8_t *)(actor)) + offsetof(VFActor, reactionCounters) + ((int8_t)(index));
}

VFReactResponse vfReactCounterSet(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    *vfReactCounter(actor, instruction->resolve) = ((int8_t)(instruction->index));
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactCounterIncrement(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    ++*vfReactCounter(actor, instruction->index);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactCounterDecrement(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    --*vfReactCounter(actor, instruction->index);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactBranchIfCounterGreater(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    if (*vfReactCounter(actor, instruction->resolve) <= ((int8_t)(instruction->index)))
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactBranchIfCounterEqual(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    if (*vfReactCounter(actor, instruction->resolve) != ((int8_t)(instruction->index)))
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactBranchIfCounterLess(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    if (*vfReactCounter(actor, instruction->resolve) >= ((int8_t)(instruction->index)))
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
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
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    if (!vfReactFollowupWindowOpen(actor, vfReactOperand(instruction)))
        return VFREACT_RESPONSE_VALUE(PopState);
    vfReactStoreAction(&(actor->nextAction), vfReactU32(instruction->parameters));
    actor->delayedReactionTimer = 0;
    actor->delayedReactionStateActive = 0;
    actor->u9.slots.primary = ((uint8_t)(actor->reactionRingTail));
    actor->u9.slots.secondary = actor->reactionRingTail;
    actor->reactionSlotCurrent = ((uint8_t)(actor->reactionRingTail));
    return VFREACT_RESPONSE_VALUE(YieldToCaller);
}

VFReactResponse vfReactSetFallbackFighterId(VFActor *actor) {
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(actor->reactionVmProgramCounter->parameters));
    actor->fighterIdAlt2 = 80;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactResetQueueCursorAndAdvance(VFActor *actor) {
    const uint8_t head = actor->reactionRingHead;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(actor->reactionVmProgramCounter->parameters));
    actor->reactionRingTail = ((int8_t)(head));
    actor->u9.slots.primary = head;
    actor->u9.slots.secondary = ((int8_t)(head));
    actor->reactionSlotCurrent = head;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireBattleTypeMatch(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const bool matches = ((int32_t)(actor->game->battleType)) == ((int8_t)(instruction->resolve));
    if (((uint8_t)(instruction->index ^ (matches ? 1U : 0U))) != 1)
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse VF_FlagCheck(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint32_t flags = vfReactU32(instruction->parameters);
    if ((((uint32_t)(g_playerStats.currentVfSkill[flags >> 30U])) & flags & 0x3fffffffU) == 0)
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = instruction + 1;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactSetStatePtrAndEnd(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    actor->reactionChainFrames = -1;
    actor->reactionResumeProgramCounter = vfReactBranch(actor, ((int16_t)(vfReactOperand(instruction))));
    return VFREACT_RESPONSE_VALUE(End);
}

VFReactResponse vfReactAdvanceIfCurrentReactAnimMatches(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    if (((int16_t)(vfReactOperand(instruction))) != ((int32_t)(actor->currentReactionAnimation)))
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfUpdateReactionStateDelay(VFActor *actor) {
    if (!actor->delayedReactionStateActive) {
        VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
        const uint16_t midFrame = actor->reactionMidFrame;
        const uint16_t frame = actor->currentAnimationEndFrame;
        const uint8_t delay = vfReactScaleFrames(actor, ((int16_t)(vfReactOperand(instruction))));
        if (frame > ((uint16_t)(midFrame + delay))) {
            actor->delayedReactionFramesRemaining = 0;
            actor->reactionVmProgramCounter = instruction + 1;
            actor->delayedReactionStateActive = 0;
            return VFREACT_RESPONSE_VALUE(Continue);
        }
        actor->delayedReactionStateActive = -1;
        actor->delayedReactionFramesRemaining = ((uint16_t)(delay - frame + midFrame));
    }
    if (actor->delayedReactionFramesRemaining) {
        --actor->delayedReactionFramesRemaining;
        actor->reactionResumeProgramCounter = actor->reactionVmProgramCounter;
        return VFREACT_RESPONSE_VALUE(YieldToCaller);
    }
    ++actor->reactionVmProgramCounter;
    actor->delayedReactionFramesRemaining = 0;
    actor->delayedReactionStateActive = 0;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireContactDecisionFlags(VFActor *actor) {
    return vfReactRequireFlags(actor, actor->contactDecisionMask, true);
}

VFReactResponse vfReactRejectContactDecisionFlags(VFActor *actor) {
    return vfReactRequireFlags(actor, actor->contactDecisionMask, false);
}

VFReactResponse vfReactRequireTargetBeforeFrame(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint8_t frame = vfReactScaleFrames(actor, ((int16_t)(vfReactOperand(instruction))));
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return frame < actor->FMW_U1 targetActor->currentAnimationEndFrame ? VFREACT_RESPONSE_VALUE(PopState) : VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireContactActionFlags(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint32_t flags = vfReactU32(instruction->parameters);
    actor->reactionVmProgramCounter = instruction + 1;
    return (actor->contactActionMask & flags) != 0 ? VFREACT_RESPONSE_VALUE(Continue) : VFREACT_RESPONSE_VALUE(PopState);
}

VFReactResponse vfReactRequirePairContactPriority(VFActor *actor) {
    return vfReactRequireFlags(actor, ((uint32_t)(actor->latchedPairContactPriority)), true);
}

VFReactResponse vfReactRequirePairContactUnlatched(VFActor *actor) {
    if ((actor->latchedPairContactPriority & 1) != 0)
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(actor->reactionVmProgramCounter->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactLatchPairContact(VFActor *actor) {
    actor->latchedPairContactPriority |= 1;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(actor->reactionVmProgramCounter->parameters));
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
    if (((int16_t)(actor->FMW_U1 targetActor->hitDamage)) < actor->currentHp)
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(actor->reactionVmProgramCounter->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfStoreQueuedReactionActionWord(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint32_t word = vfReactU32(instruction->parameters);
    if (instruction->index)
        actor->FMW_U5 endFrameQueuedReactionActionWord = word;
    else
        actor->FMW_U4 midFrameQueuedReactionActionWord = ((int32_t)(word));
    actor->reactionVmProgramCounter = instruction + 1;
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
    int32_t yaw;
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint16_t operand = vfReactOperand(instruction);
    const uint16_t mask = vfReactAliasMask(actor, operand, operand & 0xffU);
    const uint16_t inputMask = ((uint16_t)(actor->inputMask));
    if (!inputMask) {
        if (mask)
            return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
        actor->lastInputMaskSnapshot = 0;
        actor->reactionVmProgramCounter = instruction + 1;
        return VFREACT_RESPONSE_VALUE(Custom2);
    }
    if (!mask)
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    if ((inputMask & 0xfc0fU) != 0)
        return VFREACT_RESPONSE_VALUE(PopState);
    yaw = vfReactContactYaw(actor, inputMask) - ((int16_t)(VFReactionCameraYaw())) - g_vfCameraYawAngles[(mask >> 4U) & 0x0fU];
    if (!(((float)(vfReactS16(instruction->parameters))) >= vfReactAbsYaw(yaw)))
        return vfReactContinueOrScan(actor, inputMask);
    actor->lastInputMaskSnapshot = inputMask;
    actor->reactionVmProgramCounter = instruction + 1;
    return VFREACT_RESPONSE_VALUE(Custom2);
}

VFReactResponse vfReactAdvanceIfPrioMaskCameraAndFacingYawWithinParam(VFActor *actor) {
    uint16_t inputMask;
    float limit;
    int32_t yaw;
    uint16_t cameraYaw;
    uint16_t mask;
    uint16_t operand;
    VFActionDescriptor *instruction;
    const uint16_t flags = actor->inputPressed;
    if (!flags)
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    if ((flags & 0xfe0fU) != 0)
        return VFREACT_RESPONSE_VALUE(PopState);
    instruction = actor->reactionVmProgramCounter;
    operand = vfReactOperand(instruction);
    mask = vfReactAliasMask(actor, operand, operand & 0xffU);
    cameraYaw = ((uint16_t)(g_vfCameraYawAngles[(mask >> 4U) & 0x0fU] + 0x8000U));
    yaw = vfReactContactYaw(actor, flags) - ((int16_t)(VFReactionCameraYaw())) - cameraYaw;
    limit = ((float)(vfReactS16(instruction->parameters)));
    if (!(limit >= vfReactAbsYaw(yaw - 0x8000)))
        return VFREACT_RESPONSE_VALUE(PopState);
    inputMask = ((uint16_t)(actor->inputMask));
    if (!(limit >= vfReactAbsYaw(vfCalcFacingYawDelta(actor, inputMask) - cameraYaw)))
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = instruction + 1;
    actor->lastInputMaskSnapshot = inputMask;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactBranchIfPrioMaskCameraYawWithin90Deg(VFActor *actor) {
    int32_t yaw;
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint16_t operand = vfReactOperand(instruction);
    const uint16_t mask = vfReactAliasMask(actor, operand, operand & 0xffU);
    const uint16_t inputMask = ((uint16_t)(actor->inputMask));
    if (!inputMask) {
        if (mask)
            return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
        actor->lastInputMaskSnapshot = 0;
        actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
        return VFREACT_RESPONSE_VALUE(Custom2);
    }
    if (!mask)
        return VFREACT_RESPONSE_VALUE(ContinuePriorityScan);
    if ((inputMask & 0xfc0fU) != 0)
        return VFREACT_RESPONSE_VALUE(PopState);
    yaw = vfReactContactYaw(actor, inputMask) - ((int16_t)(VFReactionCameraYaw())) - g_vfCameraYawAngles[(mask >> 4U) & 0x0fU];
    if (!(16384.0f >= vfReactAbsYaw(yaw)))
        return vfReactContinueOrScan(actor, inputMask);
    actor->lastInputMaskSnapshot = inputMask;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Custom2);
}

VFReactResponse vfReactAdvanceIfPrioMaskCameraYawOutside90Deg(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint16_t operand = vfReactOperand(instruction);
    const uint16_t mask = vfReactAliasMask(actor, operand, operand & 0xffU);
    const uint16_t inputMask = ((uint16_t)(actor->inputMask));
    const int32_t yaw = vfReactContactYaw(actor, inputMask) - ((int16_t)(VFReactionCameraYaw())) - g_vfCameraYawAngles[(mask >> 4U) & 0x0fU];
    if (16384.0f >= vfReactAbsYaw(yaw))
        return vfReactContinueOrScan(actor, inputMask);
    actor->lastInputMaskSnapshot = inputMask;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Custom2);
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
    float limit;
    int32_t yaw;
    uint16_t inputMask;
    VFActionDescriptor *next;
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint16_t operand = vfReactOperand(instruction);
    actor->inputWindowAllowedMask = vfReactAliasMask(actor, operand, operand & 0xf0U);
    next = instruction + 1;
    actor->reactionVmProgramCounter = next;
    actor->inputWindowFramesRemaining = vfReactScaleFrames(actor, ((int8_t)(instruction->index)));
    inputMask = ((uint16_t)(actor->inputMask));
    yaw = vfReactContactYaw(actor, inputMask) - ((int16_t)(VFReactionCameraYaw()));
    if (inputMask == actor->lastInputMaskSnapshot)
        return VFREACT_RESPONSE_VALUE(Continue);
    if ((inputMask & 0xf0U) == 0)
        return VFREACT_RESPONSE_VALUE(PopState);
    limit = ((float)(((int16_t)(0x8000 - vfReactS16(next->parameters)))));
    return limit < vfReactAbsYaw(yaw) ? VFREACT_RESPONSE_VALUE(Continue) : VFREACT_RESPONSE_VALUE(PopState);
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
    return vfReactRequireFlags(actor, actor->motionFlags, true);
}

VFReactResponse vfReactRequireHitFlags(VFActor *actor) {
    return vfReactRequireFlags(actor, actor->hitFlags, true);
}

VFReactResponse vfReactRejectHitFlags(VFActor *actor) {
    return vfReactRequireFlags(actor, actor->hitFlags, false);
}

VFReactResponse vfReactRequireTargetHpAtMost(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    if (actor->FMW_U1 targetActor->currentHp > ((int16_t)(vfReactOperand(instruction))))
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireTargetFightStyle(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    if (((int32_t)(actor->FMW_U1 targetActor->fightStyleIndex)) != ((int8_t)(instruction->index)))
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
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
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    if (actor->slot->VFSRS_U4_U currentHpRegenerationPhase != instruction->index)
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactRequireTargetGuardState(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    if (((int32_t)(actor->FMW_U1 targetActor->guardState)) != ((int8_t)(instruction->index)))
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(instruction->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactBranchByConditionClass(VFActor *actor) {
    VFActionDescriptor *const instruction = actor->reactionVmProgramCounter;
    const uint32_t condition = actor->reactionConditionFlags;
    const int32_t conditionClass = ((int16_t)(vfReactOperand(instruction)));
    if (((uint32_t)(conditionClass)) == (condition & 0xff00U) && (condition & 0x1fU) != 0)
        actor->reactionVmProgramCounter = vfReactBranch(actor, vfReactS16(instruction->parameters));
    else
        actor->reactionVmProgramCounter = instruction + 1;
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
    Character *const character = actor->FMW_U1 targetActor->character;
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(actor->reactionVmProgramCounter->parameters));
    actor->savedNestedActorCharacter = character;
    return VFREACT_RESPONSE_VALUE(Continue);
}

VFReactResponse vfReactAdvanceIfNestedActorCharaMatches(VFActor *actor) {
    if (actor->savedNestedActorCharacter != actor->FMW_U1 targetActor->character)
        return VFREACT_RESPONSE_VALUE(PopState);
    actor->reactionVmProgramCounter = ((VFActionDescriptor *)(actor->reactionVmProgramCounter->parameters));
    return VFREACT_RESPONSE_VALUE(Continue);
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
    vfReactRejectContactDecisionFlags, vfReactPopState, vfReactRequireTargetBeforeFrame, vfReactRequireContactActionFlags, vfReactAdvance,
    vfReactRequirePairContactPriority, vfReactRequirePairContactUnlatched, vfReactLatchPairContact, vfOnCounterHitFollowup, vfReactRequireTargetGuardCoversHp,
    vfStoreQueuedReactionActionWord, vfReactBranchByAnimSelectFlags, vfReactSetFighterRankId, vfReactAdvanceIfPrioMaskCameraYawWithinParam,
    vfReactAdvanceIfPrioMaskCameraAndFacingYawWithinParam, vfReactBranchIfPrioMaskCameraYawWithin90Deg, vfReactAdvanceIfPrioMaskCameraYawOutside90Deg,
    vfReactBranchByScannedCameraYaw, vfReactOpenCameraYawPriorityWindow, vfReactAdvance, vfReactSelectStageHitObjectSide, vfReactRequireMotionFlags,
    vfReactRequireMotionFlags, vfReactRequireHitFlags, vfReactRejectHitFlags, vfReactRequireTargetHpAtMost, vfReactRequireTargetFightStyle,
    vfReactRequireMoveAnimTypeAtLeast, vfReactRequireHpRegenerationPhase, vfReactRequireTargetGuardState, vfReactBranchByConditionClass,
    vfReactRequireTargetStateFlagBit, vfReactStoreNestedActorChara, vfReactAdvanceIfNestedActorCharaMatches};

VFReactResponse vfOnNewReactionAction(VFActor *actor) {
    bool ryoStyle = false;
    VFMAData *game = &(*actor->game);
    const uint8_t fighterId = actor->fighterRankId;
    vfReactStoreAction(&(actor->nextAction), vfReactU32(actor->reactionVmProgramCounter->parameters));
    if (actor->fightStyleIndex == 0) {
        ryoStyle = true;
        if (game->battleType != 5)
            vfRegisterAnimSetMoveUsage(fighterId);
        vfmaUpdateCollisionCounter(&((*game)), VFCOLLISION_COUNTER_EVENT_VALUE(ContactRegistered), fighterId);
        if (game->battleType == 4)
            vfUnlockFreeBattleMove(&((*game)), fighterId);
        if (fighterId != 87)
            actor->fighterIdAlt = fighterId;
        if (fighterId < 80)
            actor->fighterIdAlt2 = fighterId;
    }
    if (actor->nextAction.state == 16) {
        uint8_t index;
        if (ryoStyle)
            vfmaUpdateCollisionCounter(&((*game)), VFCOLLISION_COUNTER_EVENT_VALUE(HitConfirmed), fighterId);
        if ((actor->triggerMask & 0x400U) != 0) {
            if (fighterId == actor->fighterRankMin)
                actor->triggerState |= 0x400U;
            else if (fighterId == actor->fighterRankMax)
                actor->triggerState |= 0x800U;
        }
        if (actor->fightStyleIndex == 0x1c && ((uint8_t)(fighterId - 22)) <= 3) {
            VFSlotRuntimeState *slot;
            VFActor *target;
            uint8_t phase;
            uint32_t phaseFlag = 2U << ((2 * fighterId - 44) & 31);
            if ((actor->FMW_U1 targetActor->moveFlags & 0x400U) != 0)
                phaseFlag *= 2;
            game->extraValue |= phaseFlag;
            slot = &(*actor->slot);
            target = &(*actor->FMW_U1 targetActor);
            phase = slot->VFSRS_U4_U currentHpRegenerationPhase;
            if (phase == 0 || phase == 2) {
                slot->VFSRS_U4_U currentHpRegenerationPhase = ((uint8_t)(phase + 1));
                if (phase == 0) {
                    actor->stateFlags &= ~4U;
                    target->stateFlags &= ~4U;
                    actor->stateFlags |= 8U;
                    target->stateFlags |= 8U;
                    if (fighterId == 22)
                        (void)vfAssignVoiceFor(&((*game)), 0);
                    else if (fighterId == 24)
                        (void)vfAssignVoiceFor(&((*game)), 13);
                } else if (fighterId == 23) {
                    (void)vfAssignVoiceFor(&((*game)), 7);
                } else if (fighterId == 25) {
                    (void)vfAssignVoiceFor(&((*game)), 17);
                }
                slot->VFSRS_U4_U hpPhaseIncrement = ((uint16_t)(actor->currentHp + 450));
            }
        }
        for (index = 0; index < kBattleSlots; ++index) {
            if (game->characters[index])
                game->actors[index]->contactDecisionMask &= 0x300U;
        }
    } else if (game->reactionTypeIndex == 0 && (fighterId == 14 || fighterId == 43)) {
        vfSelectHitReactionSequence(&((*actor)), 2);
    }
    actor->delayedReactionTimer = 0;
    actor->delayedReactionStateActive = 0;
    actor->u9.slots.primary = ((uint8_t)(actor->reactionRingTail));
    actor->u9.slots.secondary = actor->reactionRingTail;
    actor->reactionSlotCurrent = ((uint8_t)(actor->reactionRingTail));
    return VFREACT_RESPONSE_VALUE(YieldToCaller);
}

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

#endif
