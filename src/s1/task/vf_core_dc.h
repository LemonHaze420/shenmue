#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_VF_CORE_HPP)
#define SHENMUE_S1_TASK_VF_CORE_HPP

#include "shenmue_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct VFReactionEventEntry {
    uint8_t opcode;
    uint8_t event;
    uint16_t frame;
    uint16_t animation;
    SHEN_BYTE reserved06[2];
};



enum SHEN_ENUM_CLASS VFCoreMotionGate SHEN_ENUM_BASE(uint8_t) { Ready, MissingMotionData, UnsupportedMotionProgram };

struct VFCoreMotionDecodeInput {
    const SHEN_BYTE *reactionData SHEN_DEFAULT(nullptr);
    uint16_t animationId SHEN_DEFAULT(0);
    uint16_t frameCount SHEN_DEFAULT(0);
    uint16_t pendingAnimationId SHEN_DEFAULT(0);
    float animationScale SHEN_DEFAULT(1.0f);
    float contactDistance SHEN_DEFAULT(0.0f);
    uint8_t guardStat SHEN_DEFAULT(0);
    int16_t pairedFightStyleIndex SHEN_DEFAULT(-1);
    bool mirrorReaction SHEN_DEFAULT(false);
    float knockbackStrength SHEN_DEFAULT(1.0f);
    float knockbackGravityScale SHEN_DEFAULT(0.0f);
};

struct VFCoreMotionState {
    uint32_t hitFlags SHEN_DEFAULT(0);
    uint32_t hitStateFlags SHEN_DEFAULT(0);
    uint32_t hitStateFlags2 SHEN_DEFAULT(0);
    uint32_t motionFlags SHEN_DEFAULT(0);
    uint32_t stateFlags2 SHEN_DEFAULT(0);
    uint32_t counterReactionAnimationId SHEN_DEFAULT(0);
    const SHEN_BYTE *frameEventProgram SHEN_DEFAULT(nullptr);
    const VFReactionEventEntry *reactionEventTable SHEN_DEFAULT(nullptr);
    uint16_t reactionAnimationEndFrame SHEN_DEFAULT(0);
    uint16_t reactionStateId SHEN_DEFAULT(0);
    uint16_t postReactionAnimationId SHEN_DEFAULT(0);
    uint16_t reactionMidFrame SHEN_DEFAULT(0);
    uint16_t reactionEndFrame SHEN_DEFAULT(0);
    uint16_t attackWindowEndFrame SHEN_DEFAULT(1);
    uint16_t fallLandingWindowStartFrame SHEN_DEFAULT(0);
    uint16_t fallLandingWindowEndFrame SHEN_DEFAULT(0);
    uint16_t knockbackAnimationStartParameter SHEN_DEFAULT(0);
    uint16_t knockbackAnimationEndFrame SHEN_DEFAULT(0);
    uint16_t trackingSlideStartFrame SHEN_DEFAULT(0);
    uint16_t knockbackTotalFrames SHEN_DEFAULT(0);
    uint16_t facingAngleStep SHEN_DEFAULT(0);
    uint16_t previousHitStateFlags SHEN_DEFAULT(0);
    uint16_t hitParameter SHEN_DEFAULT(0);
    uint16_t hitDirectionAngle SHEN_DEFAULT(0);
    uint16_t reactionState02EndFrame SHEN_DEFAULT(0);
    uint16_t midairRecoveryEndFrame SHEN_DEFAULT(0);
    uint16_t field324 SHEN_DEFAULT(0);
    uint16_t pairPriorityAnimationFrame SHEN_DEFAULT(0);
    int16_t field332 SHEN_DEFAULT(0);
    uint16_t knockbackAnimationId SHEN_DEFAULT(0);
    int16_t pairFollowupActionWord SHEN_DEFAULT(0);
    int16_t pairActionTriggerFrame SHEN_DEFAULT(0);
    int32_t pairContactPriority SHEN_DEFAULT(0);
    uint16_t activeContactCount SHEN_DEFAULT(0);
    float attackReach SHEN_DEFAULT(0.0f);
    float hitReactionScaleX SHEN_DEFAULT(0.0f);
    float hitReactionScaleZ SHEN_DEFAULT(0.0f);
    float knockbackReactionTime SHEN_DEFAULT(0.0f);
    float knockbackAcceleration SHEN_DEFAULT(0.0f);
    float knockbackAccelerationBias SHEN_DEFAULT(0.0f);
    uint8_t moveId SHEN_DEFAULT(0);
    uint8_t guardState SHEN_DEFAULT(0);
    uint8_t hitDamage SHEN_DEFAULT(0);
    uint8_t hitGuardType SHEN_DEFAULT(0);
    uint8_t reactionEventCount SHEN_DEFAULT(0);
    uint8_t reactionRequestedMoveId SHEN_DEFAULT(0);
    int8_t hitAttributeFlags SHEN_DEFAULT(0);
    int8_t hitStunOverride SHEN_DEFAULT(0);
    int8_t hitHeightClass SHEN_DEFAULT(0);
    int8_t hitHeightClass2 SHEN_DEFAULT(0);
    int8_t reactionMotionRestartMode SHEN_DEFAULT(0);
    int8_t field2e1 SHEN_DEFAULT(0);
    int16_t skipAlignment SHEN_DEFAULT(0);
    int16_t field314 SHEN_DEFAULT(0);
    int16_t field330 SHEN_DEFAULT(0);
    uint8_t field322Low SHEN_DEFAULT(0);
    uint8_t reactionWindowPhase SHEN_DEFAULT(0);
    bool mirrorReaction SHEN_DEFAULT(false);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    const SHEN_BYTE *decodeProgramCounter SHEN_DEFAULT(nullptr);
#endif
};

VFCoreMotionGate VFCore_DecodeNativeMotion(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
VFCoreMotionGate VFCore_DecodeMotionCommands(const VFCoreMotionDecodeInput *input, VFCoreMotionState *state);
#endif

uint16_t VFCore_ActionAnimation(uint8_t low, uint8_t high);

#endif
