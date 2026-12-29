#include "shenmue_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#define SHENMUE_VF_HIT_OWNER
#include "s1/task/vf_internal_dc.h"
#undef SHENMUE_VF_HIT_OWNER
#define SHENMUE_VF_REACTION_PAIRS_OWNER
#include "s1/task/vf_reaction_tables_dc.h"
#undef SHENMUE_VF_REACTION_PAIRS_OWNER

int32_t vfGetGuardLevelDifference(VFActor *actor, VFActor *opponent);
void vfStageObjectResetHit(VFActor *actor);
void vfPlayActorSound(uint32_t command, VFActor *actor);
void vfAssignKnockbackReaction(float impact, float hitImpulse, VFActor *attacker, VFActor *defender);
void VFCL_SelectContextReactionAnimation(VFActor *attacker, const VFActor *defender);

#define VF_HIT_RESOLUTION_Ignored Ignored
#define VF_HIT_RESOLUTION_Normal Normal
#define VF_HIT_RESOLUTION_HeavyGuard HeavyGuard
#define VF_HIT_RESOLUTION_LightGuard LightGuard
#define VF_HIT_RESOLUTION_ForcedReaction ForcedReaction
#define VF_HIT_RESOLUTION_SpecialCounter SpecialCounter

float VFCL_CalculateGuardKnockbackFactor(uint8_t fighterId) {
    uint8_t group;
    float lowValue;
    float threshold;
    float value;
    static constexpr SHEN_ARRAY(uint8_t, 32, kBank1Groups) = {
        SHEN_ARRAY_BEGIN 0, 1, 1, 1, 1, 1, 1, 2, 1, 1, 2, 1, 1, 2, 2, 2, 2, 2, 2, 0, 1, 1, 2, 2, 0, 0, 1, 2, 2, 2, 1, 0 SHEN_ARRAY_END};
    static constexpr SHEN_ARRAY(uint8_t, 32, kBank2Groups) = {
        SHEN_ARRAY_BEGIN 1, 1, 2, 2, 0, 0, 1, 2, 2, 2, 1, 0, 2, 2, 2, 2, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 32, 0, 64, 128 SHEN_ARRAY_END};
    static constexpr SHEN_ARRAY(uint8_t, 16, kBank3Groups) = SHEN_ZERO;
    static constexpr float kCurves[3][2] = {{0.0f, 0.0f}, {80.0f, 30.0f}, {50.0f, 20.0f}};

    group = 0;
    if (fighterId < 0x20U) {
        group = kBank1Groups[fighterId];
    } else if (fighterId < 0x40U) {
        group = kBank2Groups[fighterId - 0x20U];
    } else if (fighterId < 0x50U) {
        group = kBank3Groups[fighterId - 0x40U];
    } else {
        return 0.0f;
    }
    if (group >= (sizeof(kCurves) / sizeof((kCurves)[0])))
        return 0.0f;

    threshold = kCurves[group][0];
    lowValue = kCurves[group][1];
    if (threshold == 0.0f)
        return 0.0f;
    value = ((float)(VF_GetAnimSetValue(fighterId)));
    if (value < threshold)
        return (lowValue / threshold) * value;
    if (value < 100.0f)
        return ((60.0f - lowValue) / (100.0f - threshold)) * (value - threshold) + lowValue;
    return 60.0f;
}

void VFCL_ApplyImpact(VFActor *attacker, VFActor *defender) {
    enum SHEN_ENUM_CLASS HitResolution SHEN_ENUM_BASE(uint8_t) { Ignored, Normal, HeavyGuard, LightGuard, ForcedReaction, SpecialCounter };
    uint32_t defenderFlags2;
    uint32_t defenderMotion;
    uint32_t attackerFlags2;
    VFMAData *game;

    int16_t contactAngleDifference;
    float horizontal;
    float vertical;
    float magnitude;
    float impact;
    float hitImpulse;
    register float hitDamage;
    int16_t facingAngle;
    uint8_t guard;
    HitResolution resolution;
    uint16_t fightStyle;
    uint8_t specialReaction;

    game = defender->game;
    attackerFlags2 = attacker->hitStateFlags2;
    defenderFlags2 = defender->hitStateFlags2;
    defenderMotion = defender->motionFlags;
    ++attacker->activeContactCount;
    if ((int8_t)attacker->queuedAction.state == 22)
        return;
    guard = attacker->guardState;
    if ((int8_t)attacker->queuedAction.state == 33) {
        --attacker->activeContactCount;
        return;
    }
    if (guard == 0U && (defenderMotion & 0x02000000U) != 0)
        goto blocked;
    if ((defenderFlags2 & 0x00018000U) != 0 && (defenderMotion & 2U) == 0) {
        if ((defenderMotion & 0x10000000U) != 0) {
            if (defender->hitPhase > 4)
                goto accepted;
            if (guard == 4U)
                goto accepted;
            goto blocked;
        }
        if ((defender->hitFlags & 0x00000100U) != 0 && (defenderFlags2 & 2U) == 0)
            goto accepted;
        if (guard == 4U)
            goto accepted;
    blocked:
        --attacker->activeContactCount;
        return;
    }
accepted:
    facingAngle = ((int16_t)(attacker->facingAngle + attacker->hitDirectionAngle));
    hitImpulse = VFCL_CalculateGuardKnockbackFactor(attacker->fighterRankId);
    hitDamage = ((float)(attacker->hitDamage));
    hitImpulse = SHEN_SQRT((hitDamage + hitImpulse) * 0.033333328f) * 0.074999996f;
    attacker->hitPowerScale = kVFKnockbackInfo[attacker->hitGuardType].baseScale;
    hitImpulse *= attacker->hitPowerScale;
    if ((attackerFlags2 & 0x10U) != 0 && (attackerFlags2 & 0x1000U) != 0 && ((int16_t)((int16_t)attacker->moveFacingLimit - facingAngle + 0x4000)) >= 0
) {
        attacker->moveVelocity.x /= 2.0f;
        attacker->moveVelocity.z /= 2.0f;
    }

    specialReaction = 0;
    contactAngleDifference = ((int16_t)(((int32_t)(SHEN_FABS(((float)(((int16_t)(defender->contactAngles[(int8_t)attacker->slotIndex] - defender->temporaryFacingAngle)))))))));
    fightStyle = attacker->fightStyleIndex;
    resolution = VF_HIT_RESOLUTION_Normal;
    if ((defenderMotion & 0x00004000U) != 0 && contactAngleDifference < 0x2000) {
        if ((attackerFlags2 & 0x00081010U) != 0 && (attacker->stateFlags2 & 0x00400000U) == 0) {
            switch (attacker->pendingAnimationId & 0x0fffU) {
            case 868:
            case 894:
            case 1142:
            case 1213:
            case 1329:
            case 1431:
            case 2261:
            case 2306:
            case 2442:
            case 2444:
            case 2445:
            case 2447:
            case 2474:
            case 2480:
                resolution = VF_HIT_RESOLUTION_Ignored;
                break;
            case 2094:
                if (fightStyle == 6U || fightStyle == 27U)
                    resolution = VF_HIT_RESOLUTION_Ignored;
                break;
            }
        } else {
            resolution = VF_HIT_RESOLUTION_Ignored;
        }
    } else if ((defenderFlags2 & 0x00002000U) != 0 && contactAngleDifference < 0x2000) {
        const uint16_t hitParameter = attacker->hitParameter;
        if ((defenderFlags2 & 8U) == 0) {
            if (guard != 2U && guard != 5U && guard != 6U && (hitParameter & 0x0200U) == 0 && (attacker->motionFlags & 0x80000000U) == 0) {
                resolution = VF_HIT_RESOLUTION_Ignored;
            } else if ((hitParameter & 0x1000U) != 0) {
                resolution = VF_HIT_RESOLUTION_HeavyGuard;
            }
        } else if ((attacker->stateFlags2 & 2U) != 0) {
            resolution = VF_HIT_RESOLUTION_SpecialCounter;
        } else if (guard == 5U || guard == 6U || guard == 2U) {
            if ((hitParameter & 0x0200U) == 0)
                resolution = VF_HIT_RESOLUTION_Ignored;
            else if ((hitParameter & 0x1000U) != 0)
                resolution = VF_HIT_RESOLUTION_HeavyGuard;
        } else if ((hitParameter & 0x2000U) != 0) {
            resolution = VF_HIT_RESOLUTION_ForcedReaction;
        } else if ((hitParameter & 0x1000U) != 0) {
            resolution = VF_HIT_RESOLUTION_HeavyGuard;
        } else if (guard == 1U) {
            resolution = VF_HIT_RESOLUTION_LightGuard;
        }
    }
    if ((attacker->motionFlags & 0x00020000U) != 0)
        resolution = VF_HIT_RESOLUTION_Normal;

    switch (resolution) {
    case VF_HIT_RESOLUTION_SpecialCounter: {
        const uint8_t *counter;
        *(VFActionBitsType *)&defender->action = attacker->counterReactionAnimationId;
        counter = shenLookupAnimationIndex(((uint16_t)(*(VFActionBitsType *)&defender->action)) & 0x0fffU, 5);
        *(VFActionBitsType *)&attacker->action = *(const int16_t *)(counter + 2) + 0x11000000U;
        attacker->hitDamage = counter[1];
        return;
    }
    case VF_HIT_RESOLUTION_HeavyGuard:
        hitImpulse *= 0.5f;
        hitDamage *= 0.5f;
        attacker->hitOutcome = 3;
        break;
    case VF_HIT_RESOLUTION_LightGuard:
        hitImpulse *= 0.75f;
        hitDamage *= 0.75f;
    case VF_HIT_RESOLUTION_Normal:
        attacker->hitOutcome = 5;
        break;
    case VF_HIT_RESOLUTION_ForcedReaction:
        g_vfHitActionContext = 3;
        specialReaction = 1;
        break;
    case VF_HIT_RESOLUTION_Ignored:
        --attacker->activeContactCount;
        ++attacker->ignoredHitCount;
        g_vfHitActionContext = 0;
        specialReaction = 1;
        break;
    }

    attacker->suppressKnockback = 0;
    attacker->hitImpulseMagnitude = hitImpulse;
    defender->pairedFighter = attacker;
    impact = 0.0f;
    if (!specialReaction) {
        if ((attacker->hitFlags & 0x00080000U) != 0)
            defender->motionFlags |= 0x01000000U;
        *(VFActionBitsType *)&attacker->nextAction = 0x14000001U;
        if ((attacker->rootReactionModeFlags & 1) != 0) {
            attacker->rootReactionVmProgramCounter = attacker->alternateRootReactionProgram;
            attacker->rootReactionDelayFrames = attacker->alternateRootReactionDelayFrames;
        }
        if (attacker->fightStyleIndex == 0U) {
            vfmaUpdateCollisionCounter(game, HitConfirmed, attacker->fighterRankId == 87U ? attacker->fighterIdAlt : attacker->fighterRankId);
            attacker->fighterRankId = 80U;
        }
        impact = VFCL_ResolveImpact(attacker, defender, hitDamage * VF_GetLocalActorAnimScale(attacker));
        VFCL_PlayImmediateHitCue(impact, attacker);
        vfAssignKnockbackReaction(impact, hitImpulse, attacker, defender);
        if (defender->fightStyleIndex == 0U && (*(VFActionBitsType *)&defender->action & 0x0fffU) == 0x038aU) {
            *(VFActionBitsType *)&defender->action &= ~0x0fffU;
            *(VFActionBitsType *)&defender->action |= 0x04f6U;
        }
    } else {
        uint8_t hitStun;
        int8_t guardDifference;
        if ((defender->stateFlags & 0x0000000cU) == 0) {
            attacker->hitOutcome = 0;
            *(VFActionBitsType *)&attacker->nextAction = 0x14000002U;
            VFCL_SelectContextReactionAnimation(attacker, defender);
            *(VFActionBitsType *)&defender->action = g_vfHitActionContext + 0x0e000000U;
        } else {
            attacker->hitOutcome = 2;
            g_vfHitActionContext = 2;
            VFCL_SelectContextReactionAnimation(attacker, defender);
            *(VFActionBitsType *)&defender->action = g_vfHitActionContext + 0x2a000000U;
            attacker->u9.slots.primary = attacker->selectedReactionSlot;
            attacker->u9.slots.secondary = attacker->selectedReactionSlot;
            attacker->reactionResumeProgramCounter = nullptr;
            attacker->delayedReactionTimer = 0;
        }
        defender->lastProcessedHitMoveId = attacker->lastHitMoveId;
        if ((attacker->rootReactionModeFlags & 2) != 0) {
            attacker->rootReactionVmProgramCounter = attacker->alternateRootReactionProgram;
            attacker->rootReactionDelayFrames = attacker->alternateRootReactionDelayFrames;
        }
        if ((defender->triggerMask & 0x00000020U) != 0)
            defender->triggerState |= 0x00000020U;
        hitStun = ((uint8_t)(attacker->hitStunOverride));
        if (hitStun == 0) {
            hitStun = ((uint8_t)(((float)((((double)(hitDamage)) * 0.6 + 6.0) * 0.5)) + 0.5f));
            if (hitStun > 22)
                hitStun = 22;
        }
        if (game->reactionTypeIndex == 0)
            vfSelectHitReactionSequence(defender, 1);
        guardDifference = ((int8_t)(vfGetGuardLevelDifference(defender, attacker)));
        if (guardDifference > 0)
            hitStun = ((int8_t)(hitStun)) > guardDifference ? ((uint8_t)(hitStun - guardDifference)) : 1U;
        defender->hitStunFrames = hitStun;
        game->hitStopFrames = ((uint8_t)(((float)((((uint8_t)(hitStun + 8U)) >> 1U))) * defender->knockbackStrength));
        attacker->knockbackAngle = 0;
    }

    defender->pendingKnockback.x = 0.0f;
    defender->pendingKnockback.y = 0.0f;
    defender->pendingKnockback.z = 0.0f;
    if (attacker->suppressKnockback)
        return;
    magnitude = (defender->knockbackBaseParameter + -60.0f) * 0.59999996f + 60.0f;
    magnitude = SHEN_SQRT((attacker->hitImpulseMagnitude * 5.0f) / magnitude);
    vertical = CalculateFixedSine((int16_t)attacker->knockbackAngle) * magnitude;
    horizontal = CalculateFixedCosine((int16_t)attacker->knockbackAngle) * magnitude;
    defender->pendingKnockback.y = defender->game->knockbackAmount * vertical;
    defender->pendingKnockback.x = defender->game->knockbackAmount * CalculateFixedSine(-facingAngle) * horizontal;
    defender->pendingKnockback.z = -(defender->game->knockbackAmount * CalculateFixedCosine(-facingAngle) * horizontal);
    if (!specialReaction) {
        const uint8_t selectFlags = ((uint8_t)(game->battleMeta.waves[(int8_t)defender->slotIndex]->selectFlags));
        if (((selectFlags & 0x80U) != 0 && (attacker->hitStateFlags & 0x04000008U) != 0) || ((selectFlags & 0x20U) != 0 && (attacker->hitStateFlags & 0x04000000U) != 0))
            impact = ((float)(defender->currentHp));
    }
    vfHandleImpactSfxAndDefeat(defender, ((int16_t)(impact + 0.5f)), 1);
}

static const uint16_t kVFReactionBlock00[82] = {0x0138U, 0x0137U, 0x0000U, 0x0000U, 0x0137U, 0x0137U, 0x0138U, 0x0138U,
    0x03b3U, 0x03b9U, 0x0000U, 0x0000U, 0x03b9U, 0x03b9U, 0x03b3U, 0x03b3U,
    0x0466U, 0x0467U, 0x0000U, 0x0000U, 0x0466U, 0x0467U, 0x0466U, 0x0467U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05b6U, 0x05b6U, 0x05acU, 0x05acU, 0x05b5U, 0x05b5U, 0x05b2U, 0x05b2U,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x0207U, 0x0207U, 0x0208U, 0x0208U, 0x0207U, 0x0207U, 0x0207U, 0x0207U,
    0x0325U, 0x0325U, 0x042bU, 0x042bU, 0x0444U, 0x0444U, 0x0447U, 0x0447U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock01[82] = {0x0135U, 0x0136U, 0x0000U, 0x0000U, 0x0136U, 0x0136U, 0x0135U, 0x0135U,
    0x03b3U, 0x03b9U, 0x0000U, 0x0000U, 0x03b9U, 0x03b9U, 0x03b3U, 0x03b3U,
    0x0458U, 0x0459U, 0x0000U, 0x0000U, 0x0458U, 0x0459U, 0x0458U, 0x0459U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05b6U, 0x05b6U, 0x05acU, 0x05acU, 0x05b5U, 0x05b5U, 0x05b2U, 0x05b2U,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x035aU, 0x035aU, 0x0208U, 0x0208U, 0x035aU, 0x035aU, 0x035aU, 0x035aU,
    0x0325U, 0x0325U, 0x042bU, 0x042bU, 0x0444U, 0x0444U, 0x0447U, 0x0447U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock02[82] = {0x012cU, 0x012cU, 0x0000U, 0x0000U, 0x012cU, 0x012cU, 0x012cU, 0x012cU,
    0x03b1U, 0x03b7U, 0x0000U, 0x0000U, 0x03b7U, 0x03b7U, 0x03b1U, 0x03b1U,
    0x0464U, 0x0465U, 0x0000U, 0x0000U, 0x0464U, 0x0465U, 0x0464U, 0x0465U,
    0x0323U, 0x0323U, 0x046eU, 0x046eU, 0x043dU, 0x043dU, 0x0440U, 0x0440U,
    0x0323U, 0x0323U, 0x046eU, 0x046eU, 0x043dU, 0x043dU, 0x0440U, 0x0440U,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x0206U, 0x0206U, 0x0225U, 0x0225U, 0x0207U, 0x0207U, 0x0207U, 0x0207U,
    0x0324U, 0x0324U, 0x042aU, 0x042aU, 0x0443U, 0x0443U, 0x0446U, 0x0446U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock03[82] = {0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x03afU, 0x03b5U, 0x0000U, 0x0000U, 0x03b5U, 0x03b5U, 0x03afU, 0x03afU,
    0x0454U, 0x0455U, 0x0000U, 0x0000U, 0x0454U, 0x0455U, 0x0454U, 0x0455U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05adU, 0x05adU, 0x05aaU, 0x05aaU, 0x05b3U, 0x05b3U, 0x05b0U, 0x05b0U,
    0x05b8U, 0x05b8U, 0x05b7U, 0x05b7U, 0x043fU, 0x043fU, 0x043cU, 0x043cU,
    0x05b8U, 0x05b8U, 0x05b7U, 0x05b7U, 0x043fU, 0x043fU, 0x043cU, 0x043cU,
    0x0151U, 0x0151U, 0x0226U, 0x0226U, 0x0151U, 0x0151U, 0x0151U, 0x0151U,
    0x035cU, 0x0338U, 0x0429U, 0x0429U, 0x0442U, 0x0442U, 0x0445U, 0x0445U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock04[82] = {0x012cU, 0x012cU, 0x0000U, 0x0000U, 0x012cU, 0x012cU, 0x012cU, 0x012cU,
    0x03b1U, 0x03b7U, 0x0000U, 0x0000U, 0x03b7U, 0x03b7U, 0x03b1U, 0x03b1U,
    0x0456U, 0x0457U, 0x0000U, 0x0000U, 0x0456U, 0x0457U, 0x0456U, 0x0457U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05afU, 0x05afU, 0x05abU, 0x05abU, 0x05b4U, 0x05b4U, 0x05b1U, 0x05b1U,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x0206U, 0x0206U, 0x0225U, 0x0225U, 0x0207U, 0x0207U, 0x0207U, 0x0207U,
    0x0324U, 0x0324U, 0x042aU, 0x042aU, 0x0443U, 0x0443U, 0x0446U, 0x0446U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock05[82] = {0x012cU, 0x012cU, 0x0000U, 0x0000U, 0x012cU, 0x012cU, 0x012cU, 0x012cU,
    0x03b1U, 0x03b7U, 0x0000U, 0x0000U, 0x03b7U, 0x03b7U, 0x03b1U, 0x03b1U,
    0x02e5U, 0x02e6U, 0x0000U, 0x0000U, 0x02e5U, 0x02e6U, 0x02e5U, 0x02e6U,
    0x0323U, 0x0323U, 0x046eU, 0x046eU, 0x043dU, 0x043dU, 0x0440U, 0x0440U,
    0x0323U, 0x0323U, 0x046eU, 0x046eU, 0x043dU, 0x043dU, 0x0440U, 0x0440U,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x0206U, 0x0206U, 0x0225U, 0x0225U, 0x0207U, 0x0207U, 0x0207U, 0x0207U,
    0x0324U, 0x0324U, 0x042aU, 0x042aU, 0x0443U, 0x0443U, 0x0446U, 0x0446U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock06[82] = {0x012aU, 0x012aU, 0x0000U, 0x0000U, 0x012aU, 0x012aU, 0x012aU, 0x012aU,
    0x03b1U, 0x03b7U, 0x0000U, 0x0000U, 0x03b7U, 0x03b7U, 0x03b1U, 0x03b1U,
    0x0465U, 0x0464U, 0x0000U, 0x0000U, 0x0465U, 0x0464U, 0x0465U, 0x0464U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05afU, 0x05afU, 0x05abU, 0x05abU, 0x05b4U, 0x05b4U, 0x05b1U, 0x05b1U,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x0206U, 0x0206U, 0x0225U, 0x0225U, 0x0206U, 0x0206U, 0x0206U, 0x0206U,
    0x0324U, 0x0324U, 0x042aU, 0x042aU, 0x0443U, 0x0443U, 0x0446U, 0x0446U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock07[82] = {0x012bU, 0x012bU, 0x0000U, 0x0000U, 0x012bU, 0x012bU, 0x012bU, 0x012bU,
    0x03b3U, 0x03b9U, 0x0000U, 0x0000U, 0x03b9U, 0x03b9U, 0x03b3U, 0x03b3U,
    0x0466U, 0x0467U, 0x0000U, 0x0000U, 0x0466U, 0x0467U, 0x0466U, 0x0467U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x011bU, 0x011bU, 0x011aU, 0x011aU, 0x011bU, 0x011bU, 0x011bU, 0x011bU,
    0x0325U, 0x0325U, 0x042bU, 0x042bU, 0x0444U, 0x0444U, 0x0447U, 0x0447U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock08[82] = {0x012bU, 0x012bU, 0x0000U, 0x0000U, 0x012bU, 0x012bU, 0x012bU, 0x012bU,
    0x03b3U, 0x03b9U, 0x0000U, 0x0000U, 0x03b9U, 0x03b9U, 0x03b3U, 0x03b3U,
    0x0466U, 0x0467U, 0x0000U, 0x0000U, 0x0466U, 0x0467U, 0x0466U, 0x0467U,
    0x0146U, 0x0146U, 0x0146U, 0x0146U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05b6U, 0x05b6U, 0x05acU, 0x05acU, 0x05b5U, 0x05b5U, 0x05b2U, 0x05b2U,
    0x0187U, 0x0187U, 0x00e3U, 0x00e3U, 0x0187U, 0x0187U, 0x0187U, 0x0187U,
    0x0187U, 0x0187U, 0x00e3U, 0x00e3U, 0x0187U, 0x0187U, 0x0187U, 0x0187U,
    0x05f1U, 0x05f1U, 0x0588U, 0x0588U, 0x0480U, 0x0541U, 0x0480U, 0x0541U,
    0x05f1U, 0x05f1U, 0x0588U, 0x0588U, 0x0480U, 0x0541U, 0x0480U, 0x0541U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock09[82] = {0x0135U, 0x0136U, 0x0000U, 0x0000U, 0x0136U, 0x0136U, 0x0135U, 0x0135U,
    0x03b3U, 0x03b9U, 0x0000U, 0x0000U, 0x03b9U, 0x03b9U, 0x03b3U, 0x03b3U,
    0x0458U, 0x0459U, 0x0000U, 0x0000U, 0x0458U, 0x0459U, 0x0458U, 0x0459U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x043eU, 0x043eU, 0x0441U, 0x0441U,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x043eU, 0x043eU, 0x0441U, 0x043eU,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x043eU, 0x043eU, 0x0441U, 0x043eU,
    0x035aU, 0x035aU, 0x011aU, 0x011aU, 0x035aU, 0x035aU, 0x035aU, 0x035aU,
    0x0325U, 0x0325U, 0x042bU, 0x042bU, 0x0444U, 0x0444U, 0x0447U, 0x0447U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock10[82] = {0x0135U, 0x0136U, 0x0000U, 0x0000U, 0x0136U, 0x0136U, 0x0135U, 0x0135U,
    0x03b3U, 0x03b9U, 0x0000U, 0x0000U, 0x03b9U, 0x03b9U, 0x03b3U, 0x03b3U,
    0x0458U, 0x0459U, 0x0000U, 0x0000U, 0x0458U, 0x0459U, 0x0458U, 0x0459U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x0270U, 0x0270U, 0x026aU, 0x026aU, 0x0272U, 0x0272U, 0x0271U, 0x0271U,
    0x0270U, 0x0270U, 0x026aU, 0x026aU, 0x0272U, 0x0272U, 0x0271U, 0x0271U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock11[80] = {0x0137U, 0x0137U, 0x0000U, 0x0000U, 0x0137U, 0x0137U, 0x0137U, 0x0137U,
    0x03b3U, 0x03b9U, 0x0000U, 0x0000U, 0x03b9U, 0x03b9U, 0x03b3U, 0x03b3U,
    0x0466U, 0x0467U, 0x0000U, 0x0000U, 0x0466U, 0x0467U, 0x0466U, 0x0467U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05b6U, 0x05b6U, 0x05acU, 0x05acU, 0x05b5U, 0x05b5U, 0x05b2U, 0x05b2U,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x04a7U, 0x04a7U, 0x011aU, 0x011aU, 0x04a7U, 0x04a7U, 0x04a7U, 0x04a7U,
    0x0325U, 0x0325U, 0x042bU, 0x042bU, 0x0444U, 0x0444U, 0x0447U, 0x0447U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock12[80] = {0x0137U, 0x0137U, 0x0000U, 0x0000U, 0x0137U, 0x0137U, 0x0137U, 0x0137U,
    0x03b3U, 0x03b9U, 0x0000U, 0x0000U, 0x03b9U, 0x03b9U, 0x03b3U, 0x03b3U,
    0x0466U, 0x0467U, 0x0000U, 0x0000U, 0x0466U, 0x0467U, 0x0466U, 0x0467U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05b6U, 0x05b6U, 0x05acU, 0x05acU, 0x05b5U, 0x05b5U, 0x05b2U, 0x05b2U,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x04a7U, 0x04a7U, 0x011aU, 0x011aU, 0x04a7U, 0x04a7U, 0x04a7U, 0x04a7U,
    0x04a7U, 0x04a7U, 0x042bU, 0x042bU, 0x04a7U, 0x04a7U, 0x04a7U, 0x04a7U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock13[80] = {0x0135U, 0x013aU, 0x0000U, 0x0000U, 0x013aU, 0x013aU, 0x0135U, 0x0135U,
    0x03b3U, 0x03b9U, 0x0000U, 0x0000U, 0x03b9U, 0x03b9U, 0x03b3U, 0x03b3U,
    0x0458U, 0x0459U, 0x0000U, 0x0000U, 0x0458U, 0x0459U, 0x0458U, 0x0459U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05b6U, 0x05b6U, 0x05acU, 0x05acU, 0x05b5U, 0x05b5U, 0x05b2U, 0x05b2U,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x0124U, 0x0124U, 0x0124U, 0x0124U, 0x0124U, 0x0124U, 0x0124U, 0x0124U,
    0x0447U, 0x0444U, 0x042bU, 0x042bU, 0x0444U, 0x0444U, 0x0447U, 0x0447U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock14[80] = {0x012aU, 0x012aU, 0x0000U, 0x0000U, 0x012aU, 0x012aU, 0x012aU, 0x012aU,
    0x03b1U, 0x03b7U, 0x0000U, 0x0000U, 0x03b1U, 0x03b1U, 0x03b7U, 0x03b7U,
    0x0464U, 0x0465U, 0x0000U, 0x0000U, 0x0464U, 0x0465U, 0x0464U, 0x0465U,
    0x0145U, 0x0145U, 0x0000U, 0x0000U, 0x0145U, 0x0145U, 0x0145U, 0x0145U,
    0x05afU, 0x05afU, 0x05abU, 0x05abU, 0x05b4U, 0x05b4U, 0x05b1U, 0x05b1U,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x0206U, 0x0206U, 0x0208U, 0x0208U, 0x0206U, 0x0206U, 0x0206U, 0x0206U,
    0x0324U, 0x0324U, 0x042aU, 0x042aU, 0x0443U, 0x0443U, 0x0446U, 0x0446U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock15[80] = {0x0138U, 0x0137U, 0x0000U, 0x0000U, 0x0138U, 0x0137U, 0x0138U, 0x0137U,
    0x0138U, 0x0137U, 0x0000U, 0x0000U, 0x0138U, 0x0137U, 0x0138U, 0x0137U,
    0x0466U, 0x0467U, 0x0000U, 0x0000U, 0x0466U, 0x0467U, 0x0466U, 0x0467U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05b6U, 0x05b6U, 0x05acU, 0x05acU, 0x05b5U, 0x05b5U, 0x05b2U, 0x05b2U,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x0207U, 0x0207U, 0x0208U, 0x0208U, 0x0207U, 0x0207U, 0x0207U, 0x0207U,
    0x0325U, 0x0325U, 0x042bU, 0x042bU, 0x0444U, 0x0444U, 0x0447U, 0x0447U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock16[80] = {0x008eU, 0x008cU, 0x0000U, 0x0000U, 0x008eU, 0x008cU, 0x008eU, 0x008cU,
    0x03b1U, 0x03b7U, 0x0000U, 0x0000U, 0x03b7U, 0x03b7U, 0x03b1U, 0x03b1U,
    0x0464U, 0x0465U, 0x0000U, 0x0000U, 0x0464U, 0x0465U, 0x0464U, 0x0465U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05afU, 0x05afU, 0x05abU, 0x05abU, 0x05b4U, 0x05b4U, 0x05b1U, 0x05b1U,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x0207U, 0x0207U, 0x0225U, 0x0225U, 0x0207U, 0x0207U, 0x0207U, 0x0207U,
    0x0324U, 0x0324U, 0x042aU, 0x042aU, 0x0443U, 0x0443U, 0x0446U, 0x0446U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock17[80] = {0x0135U, 0x0136U, 0x0000U, 0x0000U, 0x0136U, 0x0136U, 0x0135U, 0x0135U,
    0x03b3U, 0x03b9U, 0x0000U, 0x0000U, 0x03b9U, 0x03b9U, 0x03b3U, 0x03b3U,
    0x0457U, 0x0456U, 0x0000U, 0x0000U, 0x0457U, 0x0456U, 0x0457U, 0x0456U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05b6U, 0x05b6U, 0x05acU, 0x05acU, 0x05b5U, 0x05b5U, 0x05b2U, 0x05b2U,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x038cU, 0x038cU, 0x038cU, 0x038cU, 0x038cU, 0x038cU, 0x038cU, 0x038cU,
    0x0325U, 0x0325U, 0x042bU, 0x042bU, 0x0444U, 0x0444U, 0x0447U, 0x0447U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock18[80] = {0x012aU, 0x012aU, 0x0000U, 0x0000U, 0x012aU, 0x012aU, 0x012aU, 0x012aU,
    0x03b1U, 0x03b7U, 0x0000U, 0x0000U, 0x03b7U, 0x03b7U, 0x03b1U, 0x03b1U,
    0x0457U, 0x0456U, 0x0000U, 0x0000U, 0x0457U, 0x0456U, 0x0457U, 0x0456U,
    0x0145U, 0x0145U, 0x0000U, 0x0000U, 0x0145U, 0x0145U, 0x0145U, 0x0145U,
    0x05afU, 0x05afU, 0x05abU, 0x05abU, 0x05b4U, 0x05b4U, 0x05b1U, 0x05b1U,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x038bU, 0x038bU, 0x0225U, 0x0225U, 0x038bU, 0x038bU, 0x038bU, 0x038bU,
    0x0324U, 0x0324U, 0x042aU, 0x042aU, 0x0443U, 0x0446U, 0x0443U, 0x0446U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock19[80] = {0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x03afU, 0x03b5U, 0x0000U, 0x0000U, 0x03b5U, 0x03b5U, 0x03afU, 0x03afU,
    0x0454U, 0x0455U, 0x0000U, 0x0000U, 0x0454U, 0x0455U, 0x0454U, 0x0455U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05adU, 0x05adU, 0x05aaU, 0x05aaU, 0x05b3U, 0x05b3U, 0x05b0U, 0x05b0U,
    0x05b8U, 0x05b8U, 0x05b7U, 0x05b7U, 0x043fU, 0x043fU, 0x043cU, 0x043cU,
    0x05b8U, 0x05b8U, 0x05b7U, 0x05b7U, 0x043fU, 0x043fU, 0x043cU, 0x043cU,
    0x038aU, 0x038aU, 0x038aU, 0x038aU, 0x038aU, 0x038aU, 0x038aU, 0x038aU,
    0x035cU, 0x0338U, 0x0429U, 0x0429U, 0x0442U, 0x0442U, 0x0445U, 0x0445U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock20[82] = {0x048cU, 0x048cU, 0x0000U, 0x0000U, 0x048cU, 0x048cU, 0x048cU, 0x048cU,
    0x048cU, 0x048cU, 0x0000U, 0x0000U, 0x048cU, 0x048cU, 0x048cU, 0x048cU,
    0x0466U, 0x0467U, 0x0000U, 0x0000U, 0x0466U, 0x0467U, 0x0466U, 0x0467U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05b6U, 0x05b6U, 0x05acU, 0x05acU, 0x05b5U, 0x05b5U, 0x05b2U, 0x05b2U,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x05baU, 0x05baU, 0x0428U, 0x0428U, 0x0441U, 0x0441U, 0x043eU, 0x043eU,
    0x0207U, 0x0207U, 0x0208U, 0x0208U, 0x0207U, 0x0207U, 0x0207U, 0x0207U,
    0x0325U, 0x0325U, 0x042bU, 0x042bU, 0x0444U, 0x0444U, 0x0447U, 0x0447U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U,
    0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock21[80] = {0x048bU, 0x048bU, 0x0000U, 0x0000U, 0x048bU, 0x048bU, 0x048bU, 0x048bU,
    0x048bU, 0x048bU, 0x0000U, 0x0000U, 0x048bU, 0x048bU, 0x048bU, 0x048bU,
    0x0464U, 0x0465U, 0x0000U, 0x0000U, 0x0464U, 0x0465U, 0x0464U, 0x0465U,
    0x0145U, 0x0145U, 0x0000U, 0x0000U, 0x0145U, 0x0145U, 0x0145U, 0x0145U,
    0x05afU, 0x05afU, 0x05abU, 0x05abU, 0x05b4U, 0x05b4U, 0x05b1U, 0x05b1U,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x0323U, 0x0323U, 0x0427U, 0x0427U, 0x0440U, 0x0440U, 0x043dU, 0x043dU,
    0x2203U, 0x2203U, 0x0208U, 0x0208U, 0x2203U, 0x2203U, 0x2203U, 0x2203U,
    0x0324U, 0x0324U, 0x042aU, 0x042aU, 0x0443U, 0x0446U, 0x0443U, 0x0446U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U};
static const uint16_t kVFReactionBlock22[80] = {0x0135U, 0x0136U, 0x0000U, 0x0000U, 0x0135U, 0x0136U, 0x0135U, 0x0136U,
    0x03b3U, 0x03b9U, 0x0000U, 0x0000U, 0x03b3U, 0x03b9U, 0x03b3U, 0x03b9U,
    0x8404U, 0x8401U, 0x0000U, 0x0000U, 0x8404U, 0x8401U, 0x8404U, 0x8401U,
    0x0146U, 0x0146U, 0x0000U, 0x0000U, 0x0146U, 0x0146U, 0x0146U, 0x0146U,
    0x05aeU, 0x05aeU, 0x05aeU, 0x05aeU, 0x05aeU, 0x05aeU, 0x05aeU, 0x05aeU,
    0x04a4U, 0x04a4U, 0x04a4U, 0x04a4U, 0x04a4U, 0x04a4U, 0x04a4U, 0x04a4U,
    0x04a4U, 0x04a4U, 0x04a4U, 0x04a4U, 0x04a4U, 0x04a4U, 0x04a4U, 0x04a4U,
    0x04a6U, 0x04a6U, 0x04a6U, 0x04a6U, 0x04a6U, 0x04a6U, 0x04a6U, 0x04a6U,
    0x04a6U, 0x04a6U, 0x04a6U, 0x04a6U, 0x04a6U, 0x04a6U, 0x04a6U, 0x04a6U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U};
static const uint16_t *const kVFReactionBlocks[36] = {kVFReactionBlock00, kVFReactionBlock01, kVFReactionBlock02, kVFReactionBlock03, kVFReactionBlock04, kVFReactionBlock05, kVFReactionBlock06, kVFReactionBlock07, kVFReactionBlock08, kVFReactionBlock09, kVFReactionBlock10, kVFReactionBlock11, kVFReactionBlock12, kVFReactionBlock12, kVFReactionBlock12, kVFReactionBlock06, kVFReactionBlock01, kVFReactionBlock01, kVFReactionBlock13, kVFReactionBlock14, kVFReactionBlock12, kVFReactionBlock00, kVFReactionBlock12, kVFReactionBlock12, kVFReactionBlock03, kVFReactionBlock06, kVFReactionBlock01, kVFReactionBlock15, kVFReactionBlock16, kVFReactionBlock06, kVFReactionBlock17, kVFReactionBlock18, kVFReactionBlock19, kVFReactionBlock20, kVFReactionBlock21, kVFReactionBlock22};
static const uint16_t kVFLethalReactionBlock[80] = {0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U,
    0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U,
    0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U,
    0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U,
    0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U,
    0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U,
    0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U, 0x0538U,
    0x050fU, 0x050fU, 0x050dU, 0x050dU, 0x0511U, 0x0511U, 0x8511U, 0x8511U,
    0x050fU, 0x050fU, 0x050dU, 0x050dU, 0x0511U, 0x0511U, 0x8511U, 0x8511U,
    0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U};

void VFCL_SelectContextReactionAnimation(register VFActor *attacker, const VFActor *defender) {
    register VFMAData *game = attacker->game;
    uint32_t flags2 = defender->hitStateFlags2;
    int16_t hitParameter;
    const uint16_t *table;
    uint32_t lateral;
    uint32_t side;
    uint32_t front;
    int16_t extra;
    uint32_t index;
    int32_t angle;
    uint16_t style;
    const uint16_t *entry;
    uint32_t lo;
    uint32_t hi;
    if (game->battleType == 2U && g_vfHitActionContext == 0U) {
        switch (attacker->guardState) {
        case 1:
            g_vfHitActionContext = 1324U;
            break;
        case 2:
        case 5:
        case 6:
            g_vfHitActionContext = 1326U;
            break;
        default:
            g_vfHitActionContext = 1325U;
            break;
        }
        return;
    }
    hitParameter = attacker->hitParameter;
    table = kVFReactionBlocks[(uint8_t)hitParameter];
    lateral = flags2 & 0x800U;
    if (g_vfHitActionContext == 9U) {
        index = lateral ? 74U : 72U;
    } else {
        if (flags2 & 0x1000U) {
            table = kVFLethalReactionBlock;
            if (game->reactionTypeIndex == 1U && defender->fightStyleIndex == 0U) {
                vfmaAssignVoiceReactForFrame(game, 13U);
                vfmaAssignVoiceReactForFrame(game, 9U);
            }
        }
        side = 0;
        front = 0;
        if ((uint16_t)hitParameter & 0x8000U)
            side = 1;
        if (attacker->moveFlags & 0x40U)
            side ^= 1;
        if (defender->moveFlags & 0x400U)
            side ^= 1;
        front += side;
        angle = (int16_t)attacker->facingAngle + (int16_t)attacker->hitDirectionAngle - (int16_t)defender->temporaryFacingAngle + 0x4000;
        if (defender->motionFlags & 0x01000000U)
            angle += (int16_t)attacker->moveFacingAngle;

        if ((flags2 & 0x4000U) && lateral)
            angle ^= 0x8000;
        angle = (int16_t)angle;
        if (angle >= 0) {
            if (game->reactionTypeIndex == 1U && defender->fightStyleIndex == 0U)
                vfmaAssignVoiceReactForFrame(game, 21U);
            front += 2;
        }
        extra = 0;
        if (angle < 0x2000 && angle > -0x2000)
            extra = (defender->moveFlags & 0x40U) ? 6 : 4;
        else if (angle > 0x6000 && angle < 0xa000)
            extra = (defender->moveFlags & 0x40U) ? 4 : 6;
        index = g_vfHitActionContext * 8U;
        if (extra == 0)
            index += front;
        else
            index += extra + side;
    }
    flags2 = attacker->pendingAnimationId;
    style = attacker->fightStyleIndex;
    lo = 738U;
    hi = lo + 1U;
    if (attacker->knockbackAnimationId != 0 && (index & 7U) < 2U) {
        g_vfHitActionContext = attacker->knockbackAnimationId;
    } else {
        entry = &table[index];
        if (g_vfHitActionContext == 2U) {
            switch (flags2) {
            case 868:
            case 1142:
            case 1329:
            case 2261:
            case 2306:
            case 2480:
                if (attacker->groundContactFlags & 0x10U)
                    g_vfHitActionContext = hi;
                else
                    g_vfHitActionContext = lo;
                break;
            case 894:
            case 1213:
            case 1431:
            case 2442:
            case 2444:
            case 2445:
            case 2447:
            case 2474:
                if (attacker->groundContactFlags & 0x10U)
                    g_vfHitActionContext = lo;
                else
                    g_vfHitActionContext = hi;
                break;
            case 2094:
                if (style == 6U || style == 27U) {
                    if (attacker->groundContactFlags & 0x10U)
                        g_vfHitActionContext = lo;
                    else
                        g_vfHitActionContext = hi;
                } else

                    g_vfHitActionContext = *entry;
                break;
            default:
                g_vfHitActionContext = *entry;
                break;
            }
        } else {
            g_vfHitActionContext = *entry;
        }
    }
    if (g_vfHitActionContext != 0) {
        const uint16_t *pairs = NULL;
        if (attacker->stateFlags & 8U)
            pairs = kVFActiveReactionPairs;
        else if (attacker->stateFlags & 4U)
            pairs = kVFArmedReactionPairs;
        if (pairs) {
            uint8_t pair;
            uint32_t k;
            for (pair = 0, k = 0; pair < 16U; pair++, k += 2U) {
                if (kVFArmedReactionPairs[k] != g_vfHitActionContext)
                    continue;
                g_vfHitActionContext = pairs[k];
                attacker->queuedReactionEvent = 30U;
                attacker->queuedKnockbackReactionAnimId = pairs[k + 1U];
                attacker->moveFlags &= ~0x440U;
                attacker->hitStateFlags2 &= ~0x200000U;
                attacker->moveFlags |= defender->moveFlags & 0x440U;
                attacker->hitStateFlags2 |= defender->hitStateFlags2 & 0x200000U;
                break;
            }
        }
    }
    vfAssignJumpIfNeeded(attacker, defender);
}

float VFCL_ResolveImpact(VFActor *attacker, VFActor *defender, float baseImpact) {
    const uint32_t flags = defender->hitStateFlags2;
    const uint32_t guarded = flags & 0x00014000U;
    if ((defender->moveFlags & 0x20000000U) != 0) {
        const float multiplier = 1.19999995f;
        if (!guarded)
            defender->moveFlags &= ~0x20000000U;
        baseImpact *= multiplier;
        return baseImpact;
    }
    if ((flags & 0x00000100U) != 0) {
        baseImpact *= 1.05f;
        attacker->hitOutcome = 6;
        *(VFActionBitsType *)&attacker->nextAction = 0x14000004U;
        return baseImpact;
    }
    if ((flags & 0x00000010U) != 0 && (flags & 0x00004000U) == 0) {
        baseImpact *= 1.1f;
        return baseImpact;
    }
    if ((defender->hitFlags & 0x00000100U) != 0 && (flags & 0x00000001U) != 0) {
        baseImpact = baseImpact * 1.03f + 2.0f;
        attacker->hitOutcome = 37;
        return baseImpact;
    }
    if ((defender->motionFlags & 0x00000004U) != 0) {
        baseImpact *= 1.3f;
        return baseImpact;
    }
    if ((defender->hitStateFlags2 & 0x00080000U) != 0) {
        baseImpact *= 1.25f;
        return baseImpact;
    }
    if (!guarded) {
        const int16_t relativeAngle = (int16_t)((int16_t)attacker->facingAngle + (int16_t)attacker->hitDirectionAngle - (int16_t)defender->temporaryFacingAngle + 0x4000);
        if (relativeAngle >= 0) {
            baseImpact *= 1.1f;
            attacker->hitOutcome = 37;
        }
    }
    return baseImpact;
}

void VFCL_PlayImmediateHitCue(float impact, const VFActor *attacker) {
    uint32_t attribute;
    uint32_t level;
    uint8_t move;
    static constexpr SHEN_ARRAY(uint32_t, 2, kHitSoundCommands) = {0x00000U, 0x176abU};
    if (impact == 0.0f || ((attacker->hitStateFlags2 & 0x00040000U) != 0 && (attacker->hitStateFlags2 & 0x00000100U) == 0))
        return;
    attribute = ((uint8_t)(attacker->hitAttributeFlags));
    if (attribute != 0 && attribute < 2U && kHitSoundCommands[attribute] != 0) {
        vfPlayActorSound(kHitSoundCommands[attribute], (VFActor *)attacker);
    } else {
        level = 0;
        if (impact >= 20.0f)
            ++level;
        if (impact >= 40.0f)
            ++level;
        move = attacker->moveId;
        if (move != 5U && move != 6U) {
            vfPlayActorSound(0x276abU, (VFActor *)attacker);
        } else {
            if (level == 0)
                vfPlayActorSound(0xc76abU, (VFActor *)attacker);
            else
                vfPlayActorSound(0xd76abU, (VFActor *)attacker);
        }
    }
}

void vfAssignKnockbackReaction(float impact, float hitImpulse, register VFActor *attacker, VFActor *defender) {
    VFMAData *game = attacker->game;
    uint32_t attackerFlags2 = attacker->hitStateFlags2;
    uint32_t defenderFlags2 = defender->hitStateFlags2;
    uint16_t hitParameter = attacker->hitParameter;
    uint8_t guard = attacker->guardState;
    uint32_t markerFlags = 0;
    const SHEN_BYTE *marker;
    uint32_t airborne;
    register uint32_t reaction;
    int16_t damage;
    uint32_t stun;
    if (attacker->knockbackAnimationId != 0) {
        marker = MOTN_GetMarkerData(attacker->knockbackAnimationId);
        if (marker)
            markerFlags = *(const uint32_t *)marker;
    }
    airborne = attackerFlags2 & 0x00400000U;
    if ((defender->motionFlags & 0x00000800U) != 0)
        reaction = 5;
    else if ((defenderFlags2 & 0x00010000U) != 0 && (defender->moveFlags & 0x20000000U) == 0)
        reaction = 0;
    else if ((markerFlags & 0x4000U) != 0)
        reaction = 2;
    else if ((defenderFlags2 & 0x4000U) != 0)
        reaction = airborne ? 1 : 2;
    else if ((defenderFlags2 & 0x1010U) != 0 || (hitParameter & 0x4000U) != 0)
        reaction = 2;
    else if ((hitParameter & 0x400U) != 0)
        reaction = 3;
    else if ((hitParameter & 0x100U) != 0 && (defenderFlags2 & 8U) != 0)
        reaction = 2;
    else if (guard == 1U && (defenderFlags2 & 0x01000000U) != 0)
        reaction = 2;
    else
        reaction = 3;
    if ((defender->motionFlags & 0x01000000U) != 0)
        reaction = 2;
    if (reaction == 2U) {
        if ((defender->stateFlags & 2U) != 0 && (defender->moveFlags & 0x20000000U) == 0 && (defender->hitStateFlags2 & 0x0001c000U) == 0 &&
            (hitParameter & 0x200U) == 0)
            reaction = 3;
        if (reaction == 2U && (attacker->fightStyleIndex == 0x14U || defender->fightStyleIndex == 0x14U))
            reaction = 3;
    }
    damage = (int16_t)(impact + 0.5f);
    if (reaction != 0 && reaction != 1) {
        int16_t lethalDamage = damage;
        uint8_t selectFlags;
        if ((int8_t)defender->slotIndex == attacker->game->playerSlot) {
            lethalDamage = (int16_t)((1.0f - game->playerAssistScale) * lethalDamage + 0.5f);
            if (lethalDamage < 1)
                lethalDamage = 1;
        }
        selectFlags = (uint8_t)game->battleMeta.waves[(int8_t)defender->slotIndex]->selectFlags;
        if (((selectFlags & 0x80U) != 0 && (attacker->hitStateFlags & 0x04000008U) != 0) || ((selectFlags & 0x20U) != 0 && (attacker->hitStateFlags & 0x04000000U) != 0))
            lethalDamage = defender->currentHp;
        if (defender->currentHp <= lethalDamage)
            reaction = 4;
    }
    if ((defender->motionFlags & 0x00800000U) != 0) {
        switch (reaction) {
        case 3:
            switch (guard) {
            case 0:
            case 1:
            case 3:
                vfStageObjectApplyVelocity(defender);
                break;
            case 2:
            case 5:
            case 6:
                vfStageObjectResetHit(defender);
                break;
            }
            break;
        case 2:
        case 4:
        default:
            vfStageObjectResetHit(defender);
            break;
        }
    }
    stun = (uint8_t)(int32_t)(impact - 13.5f);
    switch (reaction) {
    case 1:
        defender->knockbackPhase = 1;
    case 2:
        if (airborne && (defenderFlags2 & 0x10U) == 0 && (defenderFlags2 & 0x800U) != 0)
            goto airborneReaction;
        {
            const uint8_t *metadata;
            const VFKnockbackInfo *info;
            uint32_t phase;
            g_vfHitActionContext = 7;
            VFCL_SelectContextReactionAnimation(attacker, defender);
            vfAssignJumpIfNeeded(attacker, defender);
            *(VFActionBitsType *)&defender->action = g_vfHitActionContext + 0x0c000000U;
            defender->hitStunFrames = impact > 14.0f ? stun : 1;
            defender->field8f4 |= 2U;
            metadata = shenLookupAnimationIndex(g_vfHitActionContext & 0x0fffU, 17);
            if (metadata) {
                attacker->knockbackAngle = *(const uint16_t *)(metadata + 2);
                attacker->hitImpulseMagnitude = (float)(int32_t)((((int16_t)((metadata[4] << 8) | metadata[5])) << 16) | (uint16_t)((metadata[6] << 8) | metadata[7])) / 65536.0f * hitImpulse;
                return;
            }
            info = &kVFKnockbackInfo[attacker->hitGuardType];
            if ((defenderFlags2 & 0x10U) == 0) {
                if (attacker->hitOutcome != 6) {
                    attacker->temporaryKnockback = (float)(int16_t)info->groundAngle;
                    attacker->hitPowerScale = info->groundScale;
                } else {
                    attacker->temporaryKnockback = (float)(int16_t)info->counterGroundAngle;
                    attacker->hitPowerScale = info->counterGroundScale;
                }
            } else {
                if (attacker->hitOutcome != 6) {
                    attacker->temporaryKnockback = (float)(int16_t)info->fallAngle;
                    attacker->hitPowerScale = info->fallScale;
                } else {
                    attacker->temporaryKnockback = (float)(int16_t)info->counterFallAngle;
                    attacker->hitPowerScale = info->counterFallScale;
                }
            }
            attacker->knockbackAngle = (uint16_t)(int32_t)attacker->temporaryKnockback;
            attacker->hitImpulseMagnitude = attacker->hitPowerScale * hitImpulse;
            phase = (uint8_t)defender->knockbackPhase;
            if (phase > 1U) {
                uint16_t minimum;
                minimum = (int16_t)attacker->knockbackAngle > 0x1000U ? 0x1000U : 0U;
                *(int16_t *)&attacker->knockbackAngle -= (phase - 1) * 0x580;
                if ((int16_t)attacker->knockbackAngle < (int16_t)minimum)
                    attacker->knockbackAngle = minimum;
                if ((int16_t)attacker->knockbackAngle > 0x3600)
                    attacker->knockbackAngle = 0x3600;
            }
        }
        break;
    case 3: {
        uint32_t height;
        float scaled;
        uint32_t hitStopBase;
        g_vfHitActionContext = attacker->hitOutcome & 31;
        if ((int8_t)vfGetGuardLevelDifference(defender, attacker) > 10)
            g_vfHitActionContext = 4;
        VFCL_SelectContextReactionAnimation(attacker, defender);
        *(VFActionBitsType *)&defender->action = g_vfHitActionContext + 0x0f000000U;
        height = (uint8_t)attacker->hitHeightClass;
        if (height == 6)
            height = (uint8_t)attacker->hitHeightClass2;
        if (game->reactionTypeIndex == 0)
            vfSelectHitReactionSequence(defender, 0);
        scaled = (float)height;
        if (height == 0)
            scaled = impact * 0.8f + 6.0f;
        stun = (uint8_t)(int32_t)(scaled * 0.5f + 0.5f);
        defender->hitStunFrames = stun;
        hitStopBase = stun + 8U;
        if (attacker->hitOutcome == 37 || attacker->hitOutcome == 6)
            hitStopBase = stun - 2U;
        game->hitStopFrames = (uint8_t)(uint16_t)(int32_t)(attacker->knockbackStrength * (float)((hitStopBase >> 1) + 1U));
        attacker->knockbackAngle = 0;
        attacker->hitImpulseMagnitude = hitImpulse;
        break;
    }
    case 0:
    airborneReaction:
        g_vfHitActionContext = 9;
        VFCL_SelectContextReactionAnimation(attacker, defender);
        *(VFActionBitsType *)&defender->action = g_vfHitActionContext + 0x0c010000U;
        attacker->hitStunFrames = impact > 14.0f ? stun : 1;
        defender->pairedFighter = attacker;
        vfHandleImpactSfxAndDefeat(defender, damage, 1);
        attacker->suppressKnockback = 1;
        break;
    case 4:
        g_vfHitActionContext = 8;
        VFCL_SelectContextReactionAnimation(attacker, defender);
        *(VFActionBitsType *)&defender->action = g_vfHitActionContext + 0x0c000000U;
        attacker->knockbackAngle = 0;
        attacker->hitImpulseMagnitude = hitImpulse;
        if ((defender->motionFlags & 0x00000800U) != 0)
            *(VFActionBitsType *)&defender->FMWP_U hitSourceActor->action = 0x01000000U;
        break;
    case 5: {
        int32_t guardType;
        static constexpr SHEN_ARRAY(uint16_t, 3, kAdvancedGuardAnimations) = {1080U, 1079U, 1078U};
        switch (attacker->guardState) {
        case 0:
            guardType = 0;
            break;
        case 1:
        case 3:
            guardType = 1;
            break;
        case 2:
        case 5:
        case 6:
            guardType = 2;
            break;
        default:
            guardType = 3;
            break;
        }
        if (guardType >= 3)
            return;
        *(VFActionBitsType *)&defender->action = kAdvancedGuardAnimations[guardType] + 0x10000000U;
        attacker->knockbackAngle = 0;
        attacker->hitImpulseMagnitude = 0.0f;
        vfHandleImpactSfxAndDefeat(defender, damage, 0);
        break;
    }
    }
}

void vfAssignJumpIfNeeded(const VFActor *attacker, const VFActor *defender) {
    if (g_vfHitActionContext == 519U && defender->FMWP_U2 contactCurrentPosition.y <= attacker->groundY + 0.9f)
        g_vfHitActionContext = defender->FMWP_U2 contactCurrentPosition.y <= attacker->groundY + 0.59999997f ? 521U : 270U;
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void vfclApplyImpactBySlot(VFCLTaskData *context, uint8_t attacker, uint8_t defender) {
    VFMAData *game = context->owner;
    VFCL_ApplyImpact(game->actors[attacker], game->actors[defender]);
}
#else
void vfclResolveHitVsHitOutcome_VFActor_VFActor(VFActor *actorA, VFActor *actorB) {
    uint32_t actorAHitState;
    uint32_t actorBHitState;
bool actorBConnected;
bool actorAConnected;
uint8_t outcome;
    enum { kContactCategoryB = 0x00000800U };
    enum { kMidAirRecoveryActive = 0x00040000U };
    enum { kAirborneOrDowned = 0x00080000U };
    enum { kHitPriorityMedium = 0x00008000U };
    enum { kRelativeAlignOnGuard = 0x00080000U };

    actorAHitState = actorA->hitStateFlags2;
    actorBHitState = actorB->hitStateFlags2;
    if ((((actorAHitState | actorBHitState) & kMidAirRecoveryActive) != 0 && ((actorA->motionFlags | actorB->motionFlags) & kContactCategoryB) == 0) ||
        ((actorAHitState & kAirborneOrDowned) != 0 && actorA->FMWP_U hitSourceActor &&
            (actorA->FMWP_U hitSourceActor->hitStateFlags2 & kMidAirRecoveryActive) != 0) ||
        ((actorBHitState & kAirborneOrDowned) != 0 && actorB->FMWP_U hitSourceActor &&
            (actorB->FMWP_U hitSourceActor->hitStateFlags2 & kMidAirRecoveryActive) != 0)) {
        return;
    }

    actorAConnected = VFCL_CheckConnectionGraph(&((*actorA)), &((*actorB)));
    actorBConnected = VFCL_CheckConnectionGraph(&((*actorB)), &((*actorA)));

    outcome = 0;
    if (actorAConnected) {
        if (!actorBConnected) {
            outcome = 2;
        } else if ((actorA->hitFlags & kRelativeAlignOnGuard) != 0) {
            outcome = 2;
        } else if ((actorB->hitFlags & kRelativeAlignOnGuard) != 0) {
            outcome = 1;
        } else if ((actorA->hitFlags & kHitPriorityMedium) != 0) {
            outcome = 2;
        } else if ((actorB->hitFlags & kHitPriorityMedium) != 0) {
            outcome = 1;
        } else if (actorA->hitDamage > actorB->hitDamage) {
            outcome = 2;
        } else if (actorA->hitDamage < actorB->hitDamage) {
            outcome = 1;
        } else if (actorA->attackWindowEndFrame < actorB->attackWindowEndFrame) {
            outcome = 2;
        } else if (actorA->attackWindowEndFrame > actorB->attackWindowEndFrame) {
            outcome = 1;
        } else {
            outcome = 3;
        }
    } else {
        outcome = actorBConnected ? 1 : 0;
    }

    switch (outcome) {
    case 1:
        VFCL_ApplyImpact(actorB, actorA);
        break;
    case 2:
        VFCL_ApplyImpact(actorA, actorB);
        break;
    case 3:
        VFCL_ApplyImpact(actorA, actorB);
        VFCL_ApplyImpact(actorB, actorA);
        break;
    default:
        break;
    }
}
#endif

uint16_t VFCL_SelectReactionAnimation(VFActor *attacker, const VFActor *defender, uint32_t selector) {
    g_vfHitActionContext = selector;
    VFCL_SelectContextReactionAnimation(attacker, defender);
    return ((uint16_t)(g_vfHitActionContext));
}

#endif
