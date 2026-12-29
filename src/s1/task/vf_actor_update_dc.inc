#include "s1/task/vf_internal_dc.h"

void vfLatchNextAction(VFActor *actor);
void vfLatchQueuedAction(VFActor *actor);
int32_t vfGetMoveCategory(const VFActor *actor);
void vfSelectCombatShadowLights(VFActor *actor);
static void vfUpdateVisibleDistance(VFActor *actor);
void vfMoveToNearestPointFor70MB(VFActor *actor);
void vfUpdateRyoFacing(VFActor *actor);
void vfUpdateHPRegeneration(VFActor *actor);

void vfUpdatePoseWithSfx(VFActor *actor) {
    VFMAData *game;
    (void)COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(actor->character));
    vfActorUpdateState(actor, actor->u1.targetActor);
    if ((actor->triggerMask & kHpPeriodicDamage) != 0) {
        const uint8_t period = ((uint8_t)(actor->hpTickPeriodFrames));
        if (period >= 2 && actor->game->frameCount % period)
            return;
        vfHandleImpactSfxAndDefeat(&((*actor)), 1, 2);
        return;
    }

    vfUpdateHPRegeneration(&((*actor)));
    game = actor->game;
    if (((int8_t)(actor->slotIndex)) != ((int8_t)(game->playerSlot)) || game->battleType == 4U || (actor->triggerMask & 0x00030000U) || game->hpDerivedTimer)
        return;
    actor->triggerMask |= kHpPeriodicDamage;
    actor->triggerMask &= ~0x04000000U;
    actor->hpTickPeriodFrames = 5;
}

void vfActorUpdateState(VFActor *actorPointer, VFActor *opponent) {
#define actor (*actorPointer)
    int8_t quadrant;
    uint32_t moveFlags;
    float ground;
    if ((actor.hitStateFlags2 & 0x10000002U) != 0 && (opponent->hitStateFlags2 & 0x100U) != 0) {
        actor.hitTimeout = 5;
    }
    if ((opponent->hitStateFlags2 & 0x2U) != 0 || (opponent->hitStateFlags2 & 0x100U) == 0) {
        if (actor.hitTimeout > 0)
            --actor.hitTimeout;
    }
    actor.previousHitStateFlags2 = actor.hitStateFlags2;
    actor.previousMotionFlags = actor.motionFlags;
    actor.previousAnimationId = actor.currentReactionAnimation;
    quadrant =
        vfStageResolveQuadrantForPointXZ(actor.FMWP_U2 contactCurrentPosition.x, actor.FMWP_U2 contactCurrentPosition.z, actor.cachedQuadrant);
    if (quadrant != actor.cachedQuadrant) {
        actor.previousQuadrant = ((int8_t)(actor.cachedQuadrant));
        actor.cachedQuadrant = quadrant;
    }

    moveFlags = actor.moveFlags & ~0x801U;
    if (actor.currentReactionAnimation == 0) {
        moveFlags |= 1U;
    } else if ((actor.moveFlags & 0x80U) != 0) {
        actor.temporaryAnimationParameter = actor.currentAnimationEndFrame;
        ++actor.currentAnimationEndFrame;
        ++actor.actionPhaseFrameCounter;
        if (actor.currentAnimationEndFrame > ((uint16_t)(actor.reactionAnimationEndFrame)))
            moveFlags |= 1U;
    }
    actor.moveFlags = moveFlags;
    vfUpdateAirborneAnimationTiming(&(actor));
    vfLatchNextAction(&(actor));
    *((uint32_t *)(&(actor.nextAction))) = 0;
    vfLatchQueuedAction(&(actor));
    vfDispatchQueuedReactionEvent(&(actor));
    vfUpdateAnimFlagsAndEvents(&(actor));
    actor.moveCategory = vfGetMoveCategory(&(actor));
    vfclUpdatePairingFacing(&(actor));
    UpdateVFKnockbackPhysics(&(actor));
    ground = shenCheckIntersectionWithOffset(actor.character, &(actor.u2.contactCurrentPosition));
    actor.targetGroundY = ground;
    actor.groundY = ground;
    vfUpdateGroundHeightAndEnemyContacts(&(actor));
    UpdateVFAutoAdvanceLanding(&(actor));
    vfUpdateMotionTargetPointAndParams(&(actor));
    vfSelectCombatShadowLights(&(actor));
    vfUpdateVisibleDistance(&(actor));
    actor.forwardX = -CalculateFixedSine(actor.facingYaw);
    actor.forwardZ = -CalculateFixedCosine(actor.facingYaw);
    vfUpdateRyoFacing(&(actor));
    vfMoveToNearestPointFor70MB(&(actor));
}
#undef actor

static void vfUpdateVisibleDistance(VFActor *actor) {
    const uint8_t playerSlot = actor->game->playerSlot;
    int32_t visible = 0;
    if (actor->slotIndex == playerSlot || actor->slotIndex == actor->game->actors[playerSlot]->targetSlotIndex || actor->FMW_U6 contactPoints[playerSlot] < 5.0f)
        visible = 1;
    CHAR_SetWithinVisibleDistance(actor->character, visible);
}
