#include "shenmue_dc.h"
#include "s1/task/vf_core_dc.h"

#include <mathf.h>

#define VF_CORE_BYTE(value) ((uint8_t)(value))
#define VF_CORE_MIN(left, right) ((right) < (left) ? (right) : (left))
#define VF_CORE_MAX(left, right) ((left) < (right) ? (right) : (left))
#define VF_CORE_GATE(name) name

enum { kVFHitTimeout = 0x00000002U };
enum { kVFMotionOverride = 0x00200000U };

static constexpr SHEN_ARRAY(uint8_t, 48, kVFMirroredMoveIds) = {0x00, 0x02, 0x01, 0x04, 0x03, 0x06, 0x05, 0x08, 0x07, 0x0a, 0x09, 0x0c, 0x0b, 0x0d, 0x0f, 0x0e,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x17, 0x16, 0x19, 0x18, 0x1b, 0x1a, 0x1c, 0x1d, 0x1f, 0x1e, 0x21, 0x20, 0x22, 0x23, 0x25, 0x24, 0x26, 0x27, 0x28, 0x29,
    0x2a, 0x00, 0x02, 0x01, 0x01, 0x01};

static uint16_t VFReadU16(const SHEN_BYTE *data) {
    return ((uint16_t)(VF_CORE_BYTE(data[0]) | (((uint16_t)(VF_CORE_BYTE(data[1]))) << 8U)));
}

static uint32_t VFReadU32(const SHEN_BYTE *data) {
    return ((uint32_t)(VFReadU16(data))) | (((uint32_t)(VFReadU16(data + 2))) << 16U);
}

static float VFReadFixed16(const SHEN_BYTE *data) {
    const uint32_t value = (((uint32_t)(VF_CORE_BYTE(data[0]))) << 24U) | (((uint32_t)(VF_CORE_BYTE(data[1]))) << 16U) |
        (((uint32_t)(VF_CORE_BYTE(data[2]))) << 8U) | VF_CORE_BYTE(data[3]);
    return ((float)(((int32_t)(value)))) / 65536.0f;
}

static uint8_t VFScaledHitDamage(uint8_t guardStat, uint8_t strength) {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    const float scale = SHEN_FMA(0.049999997f, ((float)(guardStat)), 1.0f);
    return ((uint8_t)(((int32_t)(scale * ((float)(strength))))));
#else
    const double scale = ((double)(guardStat)) * 0.05 + 1.0;
    return ((uint8_t)(((int32_t)(scale * ((double)(strength))))));
#endif
}

static bool vfSetReactProgram(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    state->frameEventProgram = (*cursor);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    if (state->mirrorReaction) {
        state->hitReactionScaleX = -state->hitReactionScaleX;
        state->facingAngleStep = ((uint16_t)(-((int16_t)(state->facingAngleStep))));
        state->hitDirectionAngle = ((uint16_t)(-((int16_t)(state->hitDirectionAngle))));
    }
#endif
    return true;
}

static bool VFActor_UpdateReactFrameHeader(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    state->postReactionAnimationId = VFReadU16((*cursor) + 2);
    (*cursor) += 4;
    return false;
}

static bool VFActor_UpdateReactAnimationFrameRange(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    uint16_t attackLimit = state->reactionAnimationEndFrame;
    state->reactionEndFrame = VF_CORE_MIN(VFReadU16((*cursor) + 6), attackLimit);
    state->reactionMidFrame = VFReadU16((*cursor) + 4);
    if (state->reactionMidFrame > attackLimit) {
        state->reactionMidFrame = attackLimit;
        --attackLimit;
    }
    state->attackWindowEndFrame = VF_CORE_MIN(VFReadU16((*cursor) + 2), attackLimit);
    state->hitStateFlags2 |= kVFHitTimeout;
    state->reactionWindowPhase = 1;
    (*cursor) += 8;
    return false;
}

static bool VFActor_InitKnockbackParams(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    state->skipAlignment = ((int16_t)((((uint16_t)(state->skipAlignment)) & 0xff00U) | VF_CORE_BYTE((*cursor)[1])));
    state->fallLandingWindowStartFrame = VFReadU16((*cursor) + 2);
    state->knockbackAnimationStartParameter = VFReadU16((*cursor) + 4);
    state->knockbackAnimationEndFrame = VFReadU16((*cursor) + 6);
    state->knockbackReactionTime = VFReadFixed16((*cursor) + 8);
    state->fallLandingWindowEndFrame = VFReadU16((*cursor) + 12);
    (*cursor) += 16;
    return false;
}

static bool vfUpdateFromReactProg(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    uint8_t hitDamage;
    state->moveId = VF_CORE_BYTE((*cursor)[1]);
    state->guardState = VF_CORE_BYTE((*cursor)[2]);
    hitDamage = VF_CORE_BYTE((*cursor)[3]);
    state->attackReach = VFReadFixed16((*cursor) + 4);
    state->hitDirectionAngle = VFReadU16((*cursor) + 8);
    state->hitParameter = VFReadU16((*cursor) + 10);
    state->hitAttributeFlags = ((int8_t)(VF_CORE_BYTE((*cursor)[12])));
    state->hitGuardType = VF_CORE_BYTE((*cursor)[13]);
    state->hitStunOverride = ((int8_t)(VF_CORE_BYTE((*cursor)[14])));
    state->hitHeightClass = ((int8_t)(VF_CORE_BYTE((*cursor)[15])));
    state->hitHeightClass2 = ((int8_t)(VF_CORE_BYTE((*cursor)[16])));
    state->field322Low = 0;
    if (((input->pendingAnimationId - 502U) & 0xfffbU) == 0U) {
        state->field322Low = 1;
        hitDamage = 29;
        state->hitParameter &= ~0x4000U;
    } else if (input->pendingAnimationId == 588U) {
        hitDamage = 29;
        state->hitParameter &= ~0x4000U;
    }
    state->hitDamage = VFScaledHitDamage(input->guardStat, hitDamage);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    if (state->mirrorReaction) {
#else
    if (state->mirrorReaction && state->moveId < (sizeof(kVFMirroredMoveIds) / sizeof((kVFMirroredMoveIds)[0]))) {
#endif
        state->moveId = kVFMirroredMoveIds[state->moveId];
    }
    (*cursor) += 20;
    return false;
}

bool VFActor_UpdateHitState(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    uint8_t scaled;
    uint8_t rawStrength = 0;
    if ((state->hitStateFlags & 0x0c00U) == 0) {
        state->hitParameter = VFReadU16((*cursor) + 2);
        rawStrength = VF_CORE_BYTE((*cursor)[1]);
    }
    scaled = VFScaledHitDamage(input->guardStat, rawStrength);
    if ((state->hitStateFlags & 0x0400U) != 0) {
        state->skipAlignment = ((int16_t)((((uint16_t)(state->skipAlignment)) & 0x00ffU) | (((uint16_t)(scaled)) << 8U)));
    } else {
        state->hitDamage = scaled;
    }
    state->attackReach = VFReadFixed16((*cursor) + 4);
    state->facingAngleStep = VFReadU16((*cursor) + 8);
    ++state->activeContactCount;
    (*cursor) += 12;
    return false;
}

bool VFActor_ResetKnockbackAndFacing(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    state->knockbackAnimationEndFrame = VFReadU16((*cursor) + 2);
    state->facingAngleStep = VFReadU16((*cursor) + 4);
    state->field332 = 0;
    (*cursor) += 8;
    return false;
}

bool VF_SetActorFacingAngleStep(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    state->facingAngleStep = VFReadU16((*cursor) + 2);
    (*cursor) += 4;
    return false;
}

bool VFActor_InitializeReactProgram(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    state->frameEventProgram = (*cursor) + 4;
    if (state->mirrorReaction) {
        state->hitReactionScaleX = -state->hitReactionScaleX;
        state->facingAngleStep = ((uint16_t)(-((int16_t)(state->facingAngleStep))));
        state->hitDirectionAngle = ((uint16_t)(-((int16_t)(state->hitDirectionAngle))));
    }
    return true;
}

bool VFActor_UpdateKnockbackReactData(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    uint32_t frames;
#endif
    state->hitReactionScaleX = VFReadFixed16((*cursor) + 4);
    state->hitReactionScaleZ = VFReadFixed16((*cursor) + 8);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    frames = ((uint32_t)(((int32_t)(((int8_t)(VF_CORE_BYTE((*cursor)[1])))))));
    state->knockbackTotalFrames = ((uint16_t)(((int32_t)(((float)(frames)) * input->animationScale))));
#else
    state->knockbackTotalFrames = ((uint16_t)(((int32_t)(((float)(((int8_t)(VF_CORE_BYTE((*cursor)[1]))))) * input->animationScale))));
#endif
    state->trackingSlideStartFrame = ((int8_t)(VF_CORE_BYTE((*cursor)[2])));
    state->knockbackAccelerationBias =
        SHEN_FABS(((float)(((int32_t)(VFReadFixed16((*cursor) + 12) * (input->knockbackStrength * input->knockbackStrength * input->knockbackGravityScale))))));
    (*cursor) += 16;
    return false;
}

bool VFActor_IncrementReactEvtCnt2AndSetEntryTblIfZero(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    if (state->reactionEventCount == 0)
        state->reactionEventTable = ((const VFReactionEventEntry *)((*cursor)));
    ++state->reactionEventCount;
    (*cursor) += 8;
    return false;
}

bool vfUpdateStateFlagsFromReactProg(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    state->field324 = VFReadU16((*cursor) + 2);
    state->stateFlags2 = VFReadU32((*cursor) + 4);
    if (state->mirrorReaction)
        state->stateFlags2 ^= 1U;
    state->reactionStateId = ((uint16_t)(state->stateFlags2 & 0x7fffU));
    state->counterReactionAnimationId = VFReadU32((*cursor) + 8);
    (*cursor) += 12;
    return false;
}

bool VFActor_ApplyReactProgMoveId(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    state->reactionState02EndFrame = ((int8_t)(VF_CORE_BYTE((*cursor)[1])));
    state->field314 = ((int8_t)(VF_CORE_BYTE((*cursor)[2])));
    (*cursor) += 4;
    return false;
}

bool VFActor_UpdateReactProgMoveID(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    state->midairRecoveryEndFrame = ((int8_t)(VF_CORE_BYTE((*cursor)[1])));
    state->field330 = ((int8_t)(VF_CORE_BYTE((*cursor)[2])));
    (*cursor) += 4;
    return false;
}

bool VFActor_UpdateGuardStrength(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    int32_t strength;
    float span;
    float clampedOffset;
    const uint8_t highDistanceStrength = state->hitDamage;
    const uint8_t lowDistanceStrength = VF_CORE_BYTE((*cursor)[1]);
    const uint8_t middleStrength = VF_CORE_BYTE((*cursor)[2]);
    const float highDistance = VFReadFixed16((*cursor) + 4);
    const float lowDistance = VFReadFixed16((*cursor) + 8);
    const float middleDistance = VFReadFixed16((*cursor) + 12);
    uint8_t startStrength = lowDistanceStrength;
    uint8_t endStrength = highDistanceStrength;
    float segmentStart = lowDistance;
    float segmentEnd = highDistance;
    if (middleStrength != 0 && middleDistance < input->contactDistance) {
        endStrength = middleStrength;
        segmentEnd = middleDistance;
    } else if (middleStrength != 0) {
        startStrength = middleStrength;
        segmentStart = middleDistance;
    }
    span = segmentEnd - segmentStart;
    clampedOffset = VF_CORE_MIN(VF_CORE_MAX(input->contactDistance - segmentStart, VF_CORE_MIN(0.0f, span)), VF_CORE_MAX(0.0f, span));

    strength = startStrength + ((uint8_t)(((int32_t)((((float)(endStrength)) - ((float)(startStrength))) * (clampedOffset / span)))));
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    state->hitDamage = ((uint8_t)(((int32_t)(((float)(strength)) * SHEN_FMA(0.049999997f, ((float)(input->guardStat)), 1.0f)))));
#else
    state->hitDamage = ((uint8_t)(((int32_t)(((double)(strength)) * (((double)(input->guardStat)) * 0.05 + 1.0)))));
#endif
    (*cursor) += 16;
    return false;
}

bool vfApplyNextReactProg(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    state->pairActionTriggerFrame = ((int8_t)(VF_CORE_BYTE((*cursor)[1])));
    state->pairFollowupActionWord = ((int16_t)(VFReadU16((*cursor) + 2)));
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    state->pairContactPriority = ((int32_t)(VFReadU32((*cursor) + 4)));
#else
    state->pairContactPriority = ((int16_t)(VFReadU16((*cursor) + 4)));
    state->pairPriorityAnimationFrame = ((int8_t)(VF_CORE_BYTE((*cursor)[6])));
#endif
    (*cursor) += 8;
    return false;
}

bool vfIncrementReactProgPC(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    (*cursor) += 8;
    return false;
}

bool VFActor_ResetReactProgram(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    state->reactionRequestedMoveId = VF_CORE_BYTE((*cursor)[1]);
    (*cursor) += 4;
    return false;
}

bool vfSetMotionOverrideActive(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    state->mirrorReaction = !state->mirrorReaction;
    (*cursor) += 4;
    return false;
}

bool vfIncrementReactProgPC4(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    (*cursor) += 4;
    return false;
}

bool VFActor_UpdateGuardOnReactProgMatch(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    if (input->pairedFightStyleIndex == ((int8_t)(VF_CORE_BYTE((*cursor)[1])))) {
        state->hitParameter = VFReadU16((*cursor) + 4);
        state->hitDamage = VFScaledHitDamage(input->guardStat, VF_CORE_BYTE((*cursor)[2]));
    }
    (*cursor) += 8;
    return false;
}

bool VFActor_SetKnockbackAccelFromProg(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    state->knockbackAcceleration = VFReadFixed16((*cursor) + 4);
    (*cursor) += 8;
    return false;
}

bool VFActor_UpdateReactProgAnimationFrames(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    state->knockbackAnimationId = VFReadU16((*cursor) + 2);
    (*cursor) += 4;
    return false;
}

bool VFActor_ReactProgramNull(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state, const SHEN_BYTE **cursor) {
    (void)(*input);
    (void)state;
    (void)cursor;
    return false;
}

VFCoreMotionGate VFDecodeMotionProgram(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state) {
    const SHEN_BYTE *cursor = input->reactionData + 12;
    for (;;) {
        bool finished;
        switch (VF_CORE_BYTE(*cursor)) {
        case 0:
            finished = vfSetReactProgram(input, state, &cursor);
            break;
        case 1:
            finished = VFActor_UpdateReactFrameHeader(input, state, &cursor);
            break;
        case 2:
            finished = VFActor_UpdateReactAnimationFrameRange(input, state, &cursor);
            break;
        case 3:
            finished = VFActor_InitKnockbackParams(input, state, &cursor);
            break;
        case 4:
            finished = vfUpdateFromReactProg(input, state, &cursor);
            break;
        case 5:
            finished = VFActor_UpdateHitState(input, state, &cursor);
            break;
        case 6:
            finished = VFActor_ResetKnockbackAndFacing(input, state, &cursor);
            break;
        case 7:
            finished = VF_SetActorFacingAngleStep(input, state, &cursor);
            break;
        case 8:
            finished = VFActor_InitializeReactProgram(input, state, &cursor);
            break;
        case 9:
            finished = VFActor_UpdateKnockbackReactData(input, state, &cursor);
            break;
        case 10:
            finished = VFActor_IncrementReactEvtCnt2AndSetEntryTblIfZero(input, state, &cursor);
            break;
        case 11:
            finished = vfUpdateStateFlagsFromReactProg(input, state, &cursor);
            break;
        case 12:
            finished = VFActor_ApplyReactProgMoveId(input, state, &cursor);
            break;
        case 13:
            finished = VFActor_UpdateReactProgMoveID(input, state, &cursor);
            break;
        case 14:
            finished = VFActor_UpdateGuardStrength(input, state, &cursor);
            break;
        case 15:
            finished = vfApplyNextReactProg(input, state, &cursor);
            break;
        case 16:
            finished = VFActor_ReactProgramNull(input, state, &cursor);
            break;
        case 17:
            finished = vfIncrementReactProgPC(input, state, &cursor);
            break;
        case 18:
            finished = VFActor_ResetReactProgram(input, state, &cursor);
            break;
        case 19:
            finished = vfSetMotionOverrideActive(input, state, &cursor);
            break;
        case 20:
            finished = vfIncrementReactProgPC4(input, state, &cursor);
            break;
        case 21:
            finished = vfIncrementReactProgPC4(input, state, &cursor);
            break;
        case 22:
            finished = vfIncrementReactProgPC4(input, state, &cursor);
            break;
        case 23:
            finished = vfIncrementReactProgPC4(input, state, &cursor);
            break;
        case 24:
            finished = vfIncrementReactProgPC4(input, state, &cursor);
            break;
        case 25:
            finished = vfIncrementReactProgPC4(input, state, &cursor);
            break;
        case 26:
            finished = VFActor_UpdateGuardOnReactProgMatch(input, state, &cursor);
            break;
        case 27:
            finished = VFActor_SetKnockbackAccelFromProg(input, state, &cursor);
            break;
#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
        case 28:
            finished = VFActor_UpdateReactProgAnimationFrames(input, state, &cursor);
            break;
#endif
        default:
            return VF_CORE_GATE(UnsupportedMotionProgram);
        }
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
        state->decodeProgramCounter = cursor;
#endif
        if (finished)
            return VF_CORE_GATE(Ready);
    }
}

VFCoreMotionGate VFCore_DecodeNativeMotion(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state) {
    const SHEN_BYTE *bytes;
    enum { kFacingStepOnTransition = 0x00000040U };
    enum { kAttackActive = 0x00000100U };
    enum { kSpecialThrowState = 0x00008000U };
    enum { kGuardState = 0x00010000U };
#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
    if (!input->reactionData || input->animationId == 0 || input->frameCount == 0) {
        return VF_CORE_GATE(MissingMotionData);
    }
#endif

    bytes = input->reactionData;
    state->reactionWindowPhase = 0;
    state->postReactionAnimationId = 0;
    state->facingAngleStep = 0;
    state->reactionEventCount = 0;
    state->stateFlags2 = 0;
    state->reactionState02EndFrame = 0;
    state->hitAttributeFlags = 0;
    state->fallLandingWindowEndFrame = 0;
    state->knockbackAnimationStartParameter = 0;
    state->knockbackAnimationEndFrame = 0;
    state->reactionRequestedMoveId = 0;
#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
    state->knockbackAnimationId = 0;
#endif
    state->attackWindowEndFrame = 1;
    state->reactionAnimationEndFrame = input->frameCount;
    state->reactionMidFrame = input->frameCount;
    state->reactionEndFrame = input->frameCount;
    state->hitFlags = VFReadU32(bytes);
    state->hitStateFlags2 = state->hitFlags & ~kVFMotionOverride;
    state->hitStateFlags = VFReadU32(bytes + 8);
    state->motionFlags = state->hitStateFlags;
    state->reactionMotionRestartMode = ((int8_t)(VF_CORE_BYTE(bytes[4])));
    state->field2e1 = ((int8_t)(VF_CORE_BYTE(bytes[5])));
    state->previousHitStateFlags = VFReadU16(bytes + 6);
    state->mirrorReaction = input->mirrorReaction;

    if ((state->hitStateFlags2 & kFacingStepOnTransition) != 0)
        state->facingAngleStep = 0x8000U;

    if ((state->hitStateFlags2 & (kAttackActive | kSpecialThrowState)) == (kAttackActive | kSpecialThrowState)) {
        state->hitStateFlags2 = (state->hitStateFlags2 & ~(kSpecialThrowState | kGuardState)) | kGuardState;
    }

    return VFDecodeMotionProgram(input, state);
}

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
VFCoreMotionGate VFCore_DecodeMotionCommands(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state) {
    return VFDecodeMotionProgram(input, state);
}
#endif

uint16_t VFCore_ActionAnimation(uint8_t low, uint8_t high) {

    return ((uint16_t)(low | (((uint16_t)(high)) << 8U)));
}

