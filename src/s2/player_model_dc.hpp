#pragma once

#include "s2/player_state_dc.hpp"
#include "s2/character_dc.hpp"
#include "s2/player_placement_types.hpp"
#include "platform/dc/input.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

namespace shenmue {
namespace s2 {

struct MotionWork;
struct PlayerMovementState;
struct PlayerModelState {
    std::uint32_t flags, padFlags;
    union {
        std::uint32_t previousPadFlags;
        std::byte retainedInputState[4];
    };
    std::uint8_t useExternalMovementState;
    union {
        std::uint8_t inputActive, retainedInputMode;
    };
    std::uint8_t motionInputState, turnaroundState;
    std::int8_t stickX, stickY;
    std::int16_t accumulatedStickX, accumulatedStickY;
    std::uint16_t direction, retained18, risingDirection, fallingDirection, retained1e;
    float stickMagnitude, accumulatedMagnitude;
    std::uint16_t horizontalHold, verticalHold;
    std::int8_t stickHistoryX, previousStickX, previousPreviousStickX;
    std::int8_t stickHistoryY, previousStickY, previousPreviousStickY, smoothedStickX, smoothedStickY;
    std::uint32_t buttonHoldFrames[4];
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    std::int16_t isLookAround, inputBaseYaw, turnInput, inputTargetYaw, currentYaw;
    std::uint16_t retained4e;
    std::int16_t desiredYaw, committedYaw, yawDelta;
    std::uint16_t retained56;
#else
    std::int16_t isLookAround, lookAroundHoldFrames;
    std::int16_t inputBaseYaw, turnInput, inputTargetYaw, currentYaw;
    std::uint16_t retained50;
    std::int16_t desiredYaw, committedYaw, yawDelta;
#endif
    Vector3 searchLocation;
    std::uint16_t directionLatchState, directionLatchValue, packedDirection, retained6a;
    std::uint8_t analogHistory0, analogHistory1, analogHistory2, retained6f;
    float retained70, movementSpeedRatio;
    std::byte retained78[0xc];
    float turnSpeedScale;
    std::int32_t retained88;
    float interpolationValue, movementInterpolation;
    float motionInputEcho, movementBlendOutput, movementBlendLimit;
    std::uint32_t retaineda0;
    std::uint8_t lookZoomScale;
    std::uint8_t lookAroundState, lookInputGraceFrames;
    std::uint8_t lookInputFlags;
    std::byte retaineda8[2];
    std::int16_t lookPitchDelta, lookYawDelta, lookBasePitch, lookBaseYaw;
    std::uint16_t retainedb2;
    Vector3 lookAtPosition;
    std::uint8_t lookTargetMode, lookTargetFlags;
    std::uint8_t automaticLookFlags, retainedc3;
    std::int16_t automaticLookPitch, automaticLookYaw, automaticLookElapsedFrames, automaticLookDurationFrames, automaticLookAuthorChangeFrames;
    std::uint16_t retainedce;
    shen_name automaticLookPreviousAuthor;
    std::uint32_t automaticLookIdleTimer;
    std::uint16_t forcedYaw, retainedda;
    std::int16_t yaw;
    std::uint16_t retainedYaw;
    std::uint32_t currentMovementMode, retainedMovementMode, latchedMovementMode, activeMovementMode, requestedMovementMode;
    std::uint32_t frameCount;
    union {
        std::uint32_t pendingMovementMode;
        std::uint32_t activeFrameCount;
    };
    std::uint32_t retainedfc;
    std::uint8_t collisionProbeState;
    std::byte retained101[3];
    float forwardProbeDistance;
    std::int32_t field108;
    float desiredYawProbeDistance;
    std::byte retained110[8];
    std::int16_t forwardSurfaceYaw;
    std::uint16_t retained11a;
    float nearestCharaProbeDistance;
    std::byte retained120[6];
    std::int16_t requestedTurnYaw;
    std::int32_t retained128;
    std::uint32_t movementSelectionFlags;
    std::uint32_t previousMovementSelectionFlags;
    std::byte retained134[0xc];
    float leftSideProbeDistance, rightSideProbeDistance;
    std::int16_t hitNormalYaw, collisionBoundaryYaw, desiredProbeYaw, secondaryCollisionBoundaryYaw, collisionLimitYawA, collisionLimitYawB;
    std::byte retained154[0xc];
    std::int16_t resolvedTurnYaw, pendingTurnDelta;
    std::int16_t inactiveDirection164;
    std::uint16_t collisionReferenceYaw;
    std::int16_t collisionLatchYaw;
    std::byte retained16a[6];
    std::int16_t collisionTurnDelta, previousCollisionTurnDelta;
    std::int32_t retained174;
    float limitingCollisionDistance;
    std::uint16_t retained17c;
    std::int16_t inactiveDirection17e;
    std::byte retained180[4];
    std::int16_t inactiveDirection184;
    std::int16_t turnYawDelta, retained188, collisionSideCounter, collisionAvoidanceYaw;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    std::byte retained18e[6];
#else
    std::byte retained18e[6];
    std::int8_t movementSubtype;
    std::byte retained195;
#endif
    std::int16_t groundBoundaryTurnYawDelta;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    std::byte retained196[2];
#endif
    std::uint32_t collisionData;
    std::uint8_t helperFlags, activeHelperMode;
    std::int8_t pendingHelperMode;
    std::byte retainedHelperState;
    Character * SHENMUE_DC_PTR32 helperCharacter;
    Character * SHENMUE_DC_PTR32 character;
    MotionWork * SHENMUE_DC_PTR32 motion;
    union {
        std::uint32_t retainedMotionState;
        const dc::InputSlot * SHENMUE_DC_PTR32 inputSnapshot;
    };
    std::int32_t motionState;
    union {
        std::uint32_t retainedControllerState, previousRootYawState;
    };
    PlayerMovementState * SHENMUE_DC_PTR32 movementState;
    std::uint32_t retainedSecondaryController;
    Character * SHENMUE_DC_PTR32 secondaryCharacter;
    std::byte retainedGroundState[0xcc];
    float groundBlend[2], verticalAxis[2];
    std::byte retainedControllerDeltas[0x18];
    Vector3 firstControllerDelta, secondControllerDelta;
    std::byte retainedSpecialMode[0x74];
    shen_name interactionTarget;
    float primaryInteractionDistanceLimit;
    union {
        std::uint32_t retainedInteractionState;
        float interactionRangeRatio;
    };
    float secondaryInteractionDistanceLimit;
    std::int16_t idleNearTargetFrames;
    std::uint16_t interactionTargetCounter;
    shen_name specialModeTargetCharacter;
    Vector3 specialModeTargetPosition;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    std::uint16_t specialModeFlags;
#else
    std::uint32_t specialModeFlags;
#endif
    std::uint8_t specialModeState;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    std::byte retained36d;
#endif
    std::uint8_t specialModeAuxState;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    std::uint16_t specialModeCounter;
#else
    std::uint8_t specialModeCounter;
    std::byte retained370[5];
#endif
    std::uint8_t specialModeTurnSide, retained36f;
    std::uint32_t specialModeTargetId;
    std::int32_t specialModeOrbitPhase;
    float specialModeOrbitMinimum, specialModeOrbitMaximum;
    std::uint32_t specialModeFrame;
    std::uint16_t retainedHeldFlags;
    std::int16_t heldStateFlags;
    std::int8_t heldStateMode;
    std::uint8_t heldStateStep, pendingHeldStateMode;
    std::byte retainedHeldTransition;
    std::int16_t heldStateTimer;
    union {
        std::uint16_t savedHeldStateFlags;
        std::int16_t heldStateTriggerMinute;
    };
    void (* SHENMUE_DC_PTR32 heldStateCallback)();
    std::int16_t holdWindowStartMinute, holdWindowEndMinute, sceneActId;
    std::uint16_t retainedSceneState;
    shen_name sceneAreaId;
    std::int16_t sceneEntryId, scheduledTransitionMinute, requestedActId;
    std::uint16_t retainedRequestedSceneState;
    shen_name requestedAreaId;
    std::int16_t requestedEntryId;
    std::byte retainedTimeState[0x16];
    std::int16_t retryActId;
    std::uint16_t retainedRetryState;
    shen_name retryAreaId;
    std::int16_t retryEntryId;
    std::int8_t timeAdvanceTargetHour, timeAdvanceTargetMinute, timeAdvanceMinutesPerTick;
    std::int8_t requestedClockHour, requestedClockMinute;
    std::int8_t rotationOnlyWaitFrames;
    std::int16_t turnaroundFrames;
    std::uint16_t turnaroundPhase;
    std::byte retainedTimeAdvance[0x12];
    std::uint8_t retainedPlacementSelector;
    std::byte retainedSpeedState[0x19];
    PlayerPlacementNode placementRoot, placementScratch;
    PlayerPlacementNode * SHENMUE_DC_PTR32 activePlacementNode, * SHENMUE_DC_PTR32 selectedPlacementNode;
    float movementResult, previousMovementResult, approachStepDistance;
    float remainingMotionTime;
    float speedZ;
    std::uint32_t retainedState4e8, searchRegionKey;
    std::uint8_t regionInteractionState;
    std::byte retained4f1[3];
    std::uint32_t regionInteractionMotionId;
    shen_name lockOnCharacterName;
    Vector3 worldPosition;
    std::uint16_t movementQueryState, retained50a;
    Vector3 fieldCollisionPoint;
    Character * SHENMUE_DC_PTR32 collisionCharacter;
    float collisionDistance;
    std::uint8_t collisionFlags, collisionType;
    std::uint16_t retained522;
    Matrix4x4 worldTransform, inverseWorldTransform;
    Character * SHENMUE_DC_PTR32 limitingCollisionCharacter, * SHENMUE_DC_PTR32 nearestCollisionCharacter;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Character * SHENMUE_DC_PTR32 forwardCollisionCharacter;
#endif
    std::int8_t placementHistoryWriteIndex, placementHistoryCount;
    std::byte retained5ae[2];
    Vector3 placementHistory[32], previousPlacementSample;
    float placementHistoryDistanceAccumulator;
    float savedDisplayAlpha;
    std::int32_t placementQueryHandle;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint32_t retained748;
#else
    std::int8_t authorTargetState;
    std::byte retained755[3];
#endif
};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char Layout_player_model_dc_0[(sizeof(PlayerModelState) == 0x74c) ? 1 : -1];
#else
typedef char Layout_player_model_dc_0[(sizeof(PlayerModelState) == 0x758) ? 1 : -1];
typedef char PlayerRetailAuthorTargetStateOffset[(offsetof(PlayerModelState, authorTargetState) == 0x754) ? 1 : -1];
typedef char PlayerRetailModeStateOffset[(offsetof(PlayerModelState, specialModeState) == 0x36c) ? 1 : -1];
typedef char PlayerRetailModeAuxOffset[(offsetof(PlayerModelState, specialModeAuxState) == 0x36e) ? 1 : -1];
typedef char PlayerRetailModeCounterOffset[(offsetof(PlayerModelState, specialModeCounter) == 0x36f) ? 1 : -1];
typedef char PlayerRetailTurnSideOffset[(offsetof(PlayerModelState, specialModeTurnSide) == 0x375) ? 1 : -1];
typedef char PlayerRetailForwardCollisionOffset[(offsetof(PlayerModelState, forwardCollisionCharacter) == 0x5b4) ? 1 : -1];
typedef char PlayerRetailPlacementHistoryOffset[(offsetof(PlayerModelState, placementHistory) == 0x5bc) ? 1 : -1];
#endif
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char PlayerLookAroundFramesOffset[(offsetof(PlayerModelState, lookAroundHoldFrames) == 0x46) ? 1 : -1];
typedef char PlayerInputBaseYawOffset[(offsetof(PlayerModelState, inputBaseYaw) == 0x48) ? 1 : -1];
typedef char PlayerCurrentYawOffset[(offsetof(PlayerModelState, currentYaw) == 0x4e) ? 1 : -1];
typedef char PlayerYawDeltaOffset[(offsetof(PlayerModelState, yawDelta) == 0x56) ? 1 : -1];
typedef char PlayerGroundTurnYawOffset[(offsetof(PlayerModelState, groundBoundaryTurnYawDelta) == 0x196) ? 1 : -1];
#endif
typedef char Layout_player_model_dc_1[(offsetof(PlayerModelState, searchLocation) == 0x58) ? 1 : -1];
typedef char Layout_player_model_dc_2[(offsetof(PlayerModelState, interpolationValue) == 0x8c) ? 1 : -1];
typedef char Layout_player_model_dc_3[(offsetof(PlayerModelState, lookZoomScale) == 0xa4) ? 1 : -1];
typedef char Layout_player_model_dc_4[(offsetof(PlayerModelState, currentMovementMode) == 0xe0) ? 1 : -1];
typedef char Layout_player_model_dc_5[(offsetof(PlayerModelState, character) == 0x1a4) ? 1 : -1];
typedef char Layout_player_model_dc_6[(offsetof(PlayerModelState, motion) == 0x1a8) ? 1 : -1];
typedef char Layout_player_model_dc_7[(offsetof(PlayerModelState, motionState) == 0x1b0) ? 1 : -1];
typedef char Layout_player_model_dc_8[(offsetof(PlayerModelState, helperFlags) == 0x19c) ? 1 : -1];
typedef char Layout_player_model_dc_9[(offsetof(PlayerModelState, frameCount) == 0xf4) ? 1 : -1];
typedef char Layout_player_model_dc_10[(offsetof(PlayerModelState, movementState) == 0x1b8) ? 1 : -1];
typedef char Layout_player_model_dc_11[(offsetof(PlayerModelState, secondaryCharacter) == 0x1c0) ? 1 : -1];
typedef char Layout_player_model_dc_12[(offsetof(PlayerModelState, groundBlend) == 0x290) ? 1 : -1];
typedef char Layout_player_model_dc_13[(offsetof(PlayerModelState, verticalAxis) == 0x298) ? 1 : -1];
typedef char Layout_player_model_dc_14[(offsetof(PlayerModelState, firstControllerDelta) == 0x2b8) ? 1 : -1];
typedef char Layout_player_model_dc_15[(offsetof(PlayerModelState, specialModeFlags) == 0x368) ? 1 : -1];
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char Layout_player_model_dc_16[(offsetof(PlayerModelState, specialModeFrame) == 0x380) ? 1 : -1];
#else
typedef char Layout_player_model_dc_16[(offsetof(PlayerModelState, specialModeFrame) == 0x388) ? 1 : -1];
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char Layout_player_model_dc_17[(offsetof(PlayerModelState, heldStateFlags) == 0x386) ? 1 : -1];
#else
typedef char Layout_player_model_dc_17[(offsetof(PlayerModelState, heldStateFlags) == 0x38e) ? 1 : -1];
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char Layout_player_model_dc_18[(offsetof(PlayerModelState, heldStateMode) == 0x388) ? 1 : -1];
#else
typedef char Layout_player_model_dc_18[(offsetof(PlayerModelState, heldStateMode) == 0x390) ? 1 : -1];
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char Layout_player_model_dc_19[(offsetof(PlayerModelState, heldStateStep) == 0x389) ? 1 : -1];
#else
typedef char Layout_player_model_dc_19[(offsetof(PlayerModelState, heldStateStep) == 0x391) ? 1 : -1];
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char Layout_player_model_dc_20[(offsetof(PlayerModelState, savedHeldStateFlags) == 0x38e) ? 1 : -1];
#else
typedef char Layout_player_model_dc_20[(offsetof(PlayerModelState, savedHeldStateFlags) == 0x396) ? 1 : -1];
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char Layout_player_model_dc_21[(offsetof(PlayerModelState, speedZ) == 0x4e4) ? 1 : -1];
#else
typedef char Layout_player_model_dc_21[(offsetof(PlayerModelState, speedZ) == 0x4ec) ? 1 : -1];
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char Layout_player_model_dc_22[(offsetof(PlayerModelState, heldStateCallback) == 0x390) ? 1 : -1];
#else
typedef char Layout_player_model_dc_22[(offsetof(PlayerModelState, heldStateCallback) == 0x398) ? 1 : -1];
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char Layout_player_model_dc_23[(offsetof(PlayerModelState, holdWindowStartMinute) == 0x394) ? 1 : -1];
#else
typedef char Layout_player_model_dc_23[(offsetof(PlayerModelState, holdWindowStartMinute) == 0x39c) ? 1 : -1];
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char Layout_player_model_dc_24[(offsetof(PlayerModelState, timeAdvanceTargetHour) == 0x3ce) ? 1 : -1];
#else
typedef char Layout_player_model_dc_24[(offsetof(PlayerModelState, timeAdvanceTargetHour) == 0x3d6) ? 1 : -1];
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char Layout_player_model_dc_25[(offsetof(PlayerModelState, retainedPlacementSelector) == 0x3ea) ? 1 : -1];
#else
typedef char Layout_player_model_dc_25[(offsetof(PlayerModelState, retainedPlacementSelector) == 0x3f2) ? 1 : -1];
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char Layout_player_model_dc_26[(offsetof(PlayerModelState, placementQueryHandle) == 0x744) ? 1 : -1];
#else
typedef char Layout_player_model_dc_26[(offsetof(PlayerModelState, placementQueryHandle) == 0x750) ? 1 : -1];
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char Layout_player_model_dc_27[(offsetof(PlayerModelState, savedDisplayAlpha) == 0x740) ? 1 : -1];
#else
typedef char Layout_player_model_dc_27[(offsetof(PlayerModelState, savedDisplayAlpha) == 0x74c) ? 1 : -1];
#endif
typedef char Layout_player_model_dc_28[(offsetof(PlayerModelState, primaryInteractionDistanceLimit) == 0x348) ? 1 : -1];
typedef char Layout_player_model_dc_29[(offsetof(PlayerModelState, secondaryInteractionDistanceLimit) == 0x350) ? 1 : -1];
typedef char Layout_player_model_dc_30[(offsetof(PlayerModelState, automaticLookFlags) == 0xc2) ? 1 : -1];
typedef char Layout_player_model_dc_31[(offsetof(PlayerModelState, automaticLookElapsedFrames) == 0xc8) ? 1 : -1];
typedef char Layout_player_model_dc_32[(offsetof(PlayerModelState, automaticLookPreviousAuthor) == 0xd0) ? 1 : -1];
typedef char Layout_player_model_dc_33[(offsetof(PlayerModelState, automaticLookIdleTimer) == 0xd4) ? 1 : -1];
std::uint32_t SetPlayerControlEnabled(std::int32_t mode);
std::uint32_t SetPlayerGameFlags(std::uint32_t mode, void *parameter);
std::uint32_t SetPlayerSpecialMode(std::int32_t mode);
std::uint32_t GetPlayerAreaControlState(std::int32_t unused = 1);
bool plymIsSearchable();
void UpdatePlayerPartyCompanions(PlayerModelState *model);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void ResetPlayerMovementController(PlayerMovementState *state);
#else
void ResetPlayerMovementController(PlayerMovementState *state, std::int32_t retain);
#endif
float ctrlGetLookOverlayWeight();
float ctrlSetLookOverlayWeight(float alpha);
std::int32_t plymIntersectionTest();
void GetPlayerTargetWorldPosition(Vector3 *position);
void camCtrlQueryPitchYaw(Vector3s &angles);
std::int32_t plymIsLookAllowed(std::uint32_t modes);
bool plymSampleLookInput(Vector2s &facing, Vector2s &look);
std::int32_t plymGetLookInputState();
std::int32_t plymIsSpecialModeCameraRequested();
std::int16_t plymGetAuthorPlacementYaw(shen_name name);

} // namespace s2
} // namespace shenmue

#endif
