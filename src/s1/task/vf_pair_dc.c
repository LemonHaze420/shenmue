#include "shenmue_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_S1 || SHENMUE_IS_DEMO
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vfma_dc.h"
#include "s1/task/vf_core_dc.h"
#include "s1/motion_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>
typedef FightingMotionWorkPrefix VFPairActor;
typedef VFMADataPrefix VFPairGame;
typedef MotionInformationPrefix VFPairMotion;
typedef uint32_t VFActionBitsType;
enum { kRunOrDashMode = 0x400U };

#else
#include "s1/task/vf_internal_dc.h"
typedef VFActor VFPairActor;
typedef VFMAData VFPairGame;
typedef MotionInformationWork VFPairMotion;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void vfUpdatePairActionState(VFPairActor *self, const VFPairActor *other);
void vfUpdatePairedFighterState(VFPairActor *self, VFPairActor *pairedFighter);
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
void vfResolvePairInteraction(VFPairActor *self) {
    union {
        uint32_t word;
        VFActionStorage action;
    } reaction;
    VFPairActor *pair;
    uint8_t mutual;
    uint32_t state;
    uint32_t pairState;
    const VFActionStorage *action;
    uint8_t ok;
    VFPairActor *actor;
    VFPairActor *target;
    uint32_t mirror;
    if ((((uint8_t)(self->FMWP_U20_U pairProcessedMask)) & (1 << ((int8_t)(self->FMWP_U30 pairedFighterId)))) == 0) {
        pair = self->FMWP_U32 pairedActor;
        pair->FMWP_U20_U pairProcessedMask |= 1 << ((int8_t)(self->slotIndex));
        if (pair->FMWP_U32 pairedActor == self)
            mutual = 1;
        else
            mutual = 0;
        self->FMWP_U20_U pairReferenceFrame = pair->currentAnimationEndFrame;
        if (mutual == 1)
            pair->FMWP_U20_U pairReferenceFrame = self->currentAnimationEndFrame;
        vfUpdatePairActionState(self, pair);
        if (mutual == 1)
            vfUpdatePairActionState(pair, self);
        action = &self->nextAction;
        state = action->state;
        action = &pair->nextAction;
        pairState = action->state;
        if (state == 25 || pairState == 25) {
            if (state == 25) {
                target = self;
                ok = 1;
                actor = pair;
            } else {
                actor = self;
                target = pair;
                ok = mutual;
            }
            if (ok == 1) {
                target->pendingAnimationId = *((int16_t *)(&target->nextAction));
                target->knockbackAcceleration = target->game->knockbackAmount;
                actor->knockbackAcceleration = actor->game->knockbackAmount;
#if SHENMUE_IS_DEMO
                vfApplyHitReactionAndStartMotion(target);
#else
                (void)ApplyPendingHitReactionMotion(target, false);
#endif
                target->FMWP_U15 hitReactionAnimId = actor->currentReactionAnimation;
                target->FMWP_U20_U pairFrameOffset = actor->attackWindowEndFrame - target->field330;
                actor->hitDamage = target->hitDamage;
                reaction.word = ((uint16_t)(target->hitParameter)) + 0x11000000U;
                mirror = 0;
                if (target->moveFlags & 0x40U)
                    mirror = 1;
                if (actor->moveFlags & kRunOrDashMode)
                    mirror ^= 1U;
                if (mirror == 1U)
                    reaction.word |= 0x8000U;
#if SHENMUE_IS_DEMO
                vfAssignSecondaryTarget(target->game, actor->slotIndex, target->slotIndex);
#else
                vfSetPairedFighter(target->game, actor->slotIndex, target->slotIndex);
#endif
                actor->FMWP_U hitSourceActor = target;
                if (((int8_t)(actor->currentAnimationEndFrame)) > ((int8_t)(target->FMWP_U20_U pairFrameOffset)) - 1) {
                    *((uint32_t *)(&actor->deferredPairAction)) = reaction.word;
                    actor->FMWP_U20_U deferredPairActionTriggerFrame = target->FMWP_U20_U pairFrameOffset + 0xffffU;
                } else {
                    *((uint32_t *)(&actor->nextAction)) = reaction.word;
                    *((uint32_t *)(&self->action)) = 0;
                    *((uint32_t *)(&pair->action)) = 0;
                    return;
                }
            }
        }
        if (state == 27 || pairState == 27) {
            if (state == 27) {
                actor = self;
                ok = 1;
                target = pair;
            } else {
                target = self;
                actor = pair;
                ok = mutual;
            }
            if (ok == 1) {
                *((uint32_t *)(&actor->nextAction)) = (*((uint32_t *)(&actor->nextAction)) & 0x00ffffffU) | 0x10000000U;
                ((VFPairMotion *)(target->motion))->motionFlags &= ~8U;
                vfUpdatePairedFighterState(actor, target);
                *((uint32_t *)(&actor->action)) = 0;
                *((uint32_t *)(&target->action)) = 0;
#if !SHENMUE_IS_DEMO
                target->reactionResumeProgramCounter = nullptr;
                target->reactionVmProgramCounter = ((VFActionDescriptor *)(((SHEN_BYTE *)(((const SHEN_BYTE *)(self->reactionScriptBase))))));
                target->delayedReactionTimer = 0;
                target->delayedReactionStateActive = 0;
                return;
#endif
            }
        }
        if (state == 16 || pairState == 16) {
            actor = self;
            target = pair;
            ok = 1;
            if (pairState == 16) {
                if (state == 16)
                    (void)RandomInt();
                else {
                    target = self;
                    actor = pair;
                    ok = mutual;
                }
            }
            if (ok == 1) {
                vfUpdatePairedFighterState(actor, target);
                *((uint32_t *)(&actor->action)) = 0;
                *((uint32_t *)(&target->action)) = 0;
            }
        }
    }
    *((uint32_t *)(&self->action)) = 0;
}
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
void vfUpdatePairActionState(VFPairActor *self, const VFPairActor *other) {
    uint8_t state;
    uint8_t otherState;
    if (*((const uint32_t *)(&self->action)) != 0) {
        *((uint32_t *)(&self->nextAction)) = *((const uint32_t *)(&self->action));
        *((uint32_t *)(&self->deferredPairAction)) = 0;
        return;
    }
    if (*((const uint32_t *)(&self->deferredPairAction)) != 0 && self->currentAnimationEndFrame == ((uint16_t)(self->FMWP_U20_U deferredPairActionTriggerFrame))) {
        *((uint32_t *)(&self->nextAction)) = *((const uint32_t *)(&self->deferredPairAction));
        *((uint32_t *)(&self->deferredPairAction)) = 0;
        return;
    }
    state = self->nextAction.state;
    otherState = other->nextAction.state;
    if (state == 27) {
        self->FMWP_U20_U deferredPairActionTriggerFrame = other->FMW_U3_U pairActionTriggerFrame;
        *((uint32_t *)(&self->deferredPairAction)) = *((const uint32_t *)(&self->nextAction));
        *((uint32_t *)(&self->nextAction)) = 0;
        return;
    }
    if (state == 28) {
        self->currentAnimationEndFrame = ((uint16_t)(self->currentAnimationEndFrame + 3U));
        *((uint32_t *)(&self->nextAction)) = 0;
        return;
    }
#if SHENMUE_IS_DEMO
    if ((state == 16 || state == 25) && (otherState == 16 || otherState == 17 || otherState == 22 || otherState == 23 || otherState == 27) &&
        ((self->motionFlags & 0x400U) == 0 || (self->hitStateFlags & 0x100U) != 0 || other->FMWP_U hitSourceActor != self)) {
#else
    if ((state == 16 || state == 25) && (otherState == 16 || otherState == 17 || otherState == 22 || otherState == 23 || otherState == 27) &&
        ((self->motionFlags & 0x400U) == 0 || (self->hitFlags & 0x100U) != 0 || other->FMWP_U hitSourceActor != self)) {
#endif
        *((uint32_t *)(&self->nextAction)) = 0;
        return;
    }
#if SHENMUE_IS_DEMO
    if ((self->moveFlags & 0x10U) != 0 && state != 13 && (((self->hitFlags & 0x400U) | 0x800U) == 0 || (self->hitStateFlags & 0x100U) != 0)) {
#else
    if ((self->moveFlags & 0x10U) != 0 && state != 13 && (((self->hitStateFlags & 0x400U) | 0x800U) == 0 || (self->hitFlags & 0x100U) != 0)) {
#endif
        *((uint32_t *)(&self->nextAction)) = 0;
        return;
    }
    if (*((const uint32_t *)(&self->nextAction)) != 0)
        *((uint32_t *)(&self->deferredPairAction)) = 0;
}
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
void vfUpdatePairedFighterState(VFPairActor *self, VFPairActor *pairedFighter) {
    uint16_t animation;
    uint16_t key;
    const uint8_t *styleResponse;
    int16_t response;
    VFPairActor *cleared;
    VFPairActor *source;
#if SHENMUE_IS_DEMO
    vfAssignSecondaryTarget(self->game, pairedFighter->slotIndex, self->slotIndex);
#else
    vfSetPairedFighter(self->game, pairedFighter->slotIndex, self->slotIndex);
#endif
    pairedFighter->FMWP_U hitSourceActor = self;
    animation = *((const uint16_t *)(&self->nextAction));
    key = animation & 0x0fffU;
#if SHENMUE_IS_DEMO
    styleResponse = ((const uint8_t *)(MOTN_FindAnimationExtraRecord(key, 26)));
#else
    styleResponse = shenLookupAnimationIndex(key, 26);
#endif
    if (styleResponse && pairedFighter->fightStyleIndex == ((int8_t)(styleResponse[1])))
        response = *((const int16_t *)(styleResponse + 4));
#if SHENMUE_IS_DEMO
    else {
        response = *((const int16_t *)(((const uint8_t *)(MOTN_FindAnimationExtraRecord(key, 5))) + 2));
        if (pairedFighter->fightStyleIndex == 28U && pairedFighter->slot->currentHpRegenerationPhase < 3) {
            if ((animation & 0x0fffU) == 0x354U)
                response = 0x559;
            if ((animation & 0x0fffU) == 0x4b4U)
                response = 0x533;
            if ((animation & 0x0fffU) == 0x4b6U)
                response = 0x534;
        }
    }
#else
    else
        response = *((const int16_t *)(shenLookupAnimationIndex(key, 5) + 2));
#endif
    *((uint32_t *)(&pairedFighter->nextAction)) = response | 0x11000000U;
    pairedFighter->FMWP_U7_U hitPhase = 0;
    pairedFighter->knockbackAcceleration = pairedFighter->game->knockbackAmount;
#if SHENMUE_IS_DEMO
    cleared = self;
    source = pairedFighter;
#else
    if ((animation & 0x0fffU) == 1512U) {
        cleared = pairedFighter;
        source = self;
    } else {
        source = pairedFighter;
        cleared = self;
    }
#endif
    cleared->moveFlags &= ~0x440U;
    cleared->FMWP_U10 hitStateFlags2 &= ~0x200000U;
    if (cleared->nextAction.resolve == 1) {
        source->moveFlags &= ~0x440U;
        source->FMWP_U10 hitStateFlags2 &= ~0x200000U;
    } else {
        cleared->moveFlags |= source->moveFlags & 0x440U;
        cleared->FMWP_U10 hitStateFlags2 |= source->FMWP_U10 hitStateFlags2 & 0x200000U;
    }
}
#endif

#endif
