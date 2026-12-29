#include "shenmue_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/vf_internal_dc.h"
#include "s1/task/vf_reaction_tables_dc.h"
#include <string.h>

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
bool VFCL_AttackActive(const VFActor *actor) {
    uint16_t animation;
    enum { kGroundedContactAnimationA = 343U };
    enum { kGroundedContactAnimationB = 500U };
    if ((actor->hitStateFlags2 & 0x00000100U) == 0 || actor->currentAnimationEndFrame < actor->attackWindowEndFrame) {
        return false;
    }
    animation = actor->currentReactionAnimation;
    return (actor->groundContactFlags & 1) == 0 || (animation != kGroundedContactAnimationA && animation != kGroundedContactAnimationB);
}

enum { kConnectionPairMatch = 0x2U };
enum { kConnectionAnyMatch = 0x8U };
bool VFCL_CheckConnectionGraph(VFActor *attacker, VFActor *defender) {
    const VFContactVolumeRecord *attackerVolumes;
    const VFContactVolumeRecord *defenderVolumes;
    uint32_t attackMask;
    uint32_t resultMask;
    size_t attackVolume;
    const uint8_t defenderBit = ((uint8_t)(1U << defender->slotIndex));
    enum { kAirborneOrDowned = 0x00080000U };
    enum { kPairedContactCategory = 0x00000800U };
    if ((defender->moveFlags & 0x00040000U) != 0 || (attacker->hitStateFlags2 & 0x00000100U) == 0 ||
        (((defender->hitStateFlags2 & kAirborneOrDowned) != 0) && (defender->motionFlags & kPairedContactCategory) == 0) ||
        attacker->moveId >= (sizeof(kVFMoveCategoryMasks) / sizeof((kVFMoveCategoryMasks)[0]))) {
        attacker->connectionMask = ((int8_t)(((uint8_t)(attacker->connectionMask)) & ~defenderBit));
        return false;
    }
    if (attacker->currentReactionAnimation != attacker->previousAnimationId) {
        attacker->connectionMask = ((int8_t)(((uint8_t)(attacker->connectionMask)) & ~defenderBit));
    }
    if (!VFCL_AttackActive(attacker))
        return false;
    if ((((uint8_t)(attacker->connectionMask)) & defenderBit) != 0) {
        return false;
    }

    attackerVolumes = ((const VFContactVolumeRecord *)(attacker->contactVolumeRecords));
    defenderVolumes = ((const VFContactVolumeRecord *)(defender->contactVolumeRecords));
    attackMask = kVFMoveCategoryMasks[attacker->moveId];
    resultMask = 0;
    for (attackVolume = 0; attackVolume < (sizeof(kVFContactVolumes) / sizeof((kVFContactVolumes)[0])); ++attackVolume) {
        const uint16_t category = attackerVolumes[attackVolume].mask;
        size_t defenseVolume;
        if ((category & attackMask) == 0)
            continue;
        for (defenseVolume = 0; defenseVolume < (sizeof(kVFContactVolumes) / sizeof((kVFContactVolumes)[0])); ++defenseVolume) {
            if ((category & defender->contactProfileMasks[defenseVolume]) != 0)
                resultMask |= defenderVolumes[defenseVolume].mask;
        }
    }
    defender->connectionResultMetadata = ((int32_t)(resultMask & ~defender->contactMetadataFilter));
    if (defender->connectionResultMetadata == 0)
        return false;
    attacker->connectionMask = ((int8_t)(((uint8_t)(attacker->connectionMask)) | defenderBit));
    if ((attacker->triggerMask & kConnectionAnyMatch) != 0)
        attacker->triggerState |= kConnectionAnyMatch;
    if ((attacker->triggerMask & kConnectionPairMatch) != 0 && ((int32_t)(((int8_t)(attacker->fighterRankId)))) == attacker->requiredFighterRank) {
        attacker->triggerState |= kConnectionPairMatch;
    }
    defender->fighterIdAlt3 = attacker->fighterRankId;
    return true;
}

#endif

uint32_t g_vfHitActionContext = 0;

void VFCL_SetAction(VFActionStorage *action, uint16_t animation, uint8_t state) {
    memset(&((*action)), 0, sizeof((*action)));
    action->opcode = ((uint8_t)(animation));
    action->index = ((uint8_t)(animation >> 8U));
    action->state = state;
}

bool VFCL_PublishSpecialCounter(VFActor *attacker, VFActor *defender) {
    uint16_t counterAnimation;
    const uint8_t *counter;
    memset(&(defender->action), 0, sizeof(defender->action));
    memcpy(&defender->action, &attacker->counterReactionAnimationId, sizeof(attacker->counterReactionAnimationId));
    counterAnimation = ((uint16_t)(attacker->counterReactionAnimationId & 0x0fffU));
    counter = shenLookupAnimationIndex(counterAnimation, 5);
    if (counter) {
        int16_t responseAnimation = 0;
        memcpy(&responseAnimation, counter + 2, sizeof(responseAnimation));
        { VFActionBitsType bits = ((VFActionBitsType)(((int32_t)(responseAnimation)) + 0x11000000)); attacker->action = *((VFActionStorage *)(&bits)); }
        attacker->hitDamage = counter[1];
    }
    return true;
}

#endif

const SHEN_ARRAY(uint8_t, 36, kVFStrongHitReactionVariantIndices) = {
    0, 0, 1, 2, 1, 1, 1, 0, 3, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 2, 1, 0, 0, 1, 1, 0, 1, 2, 0, 1, 5};

const SHEN_ARRAY(uint8_t, 36, kVFDownedReactionVariantIndices) = {
    0, 1, 2, 3, 2, 2, 4, 5, 6, 7, 8, 9, 9, 9, 9, 4, 1, 1, 10, 11, 9, 0, 9, 9, 3, 4, 1, 0, 12, 4, 13, 14, 15, 0, 16, 17};
