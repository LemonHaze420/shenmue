#include "shenmue_dc.h"
#define MATRIX_TRANSFORM(input, output) Matrix4x4_Transform(&(input), &(output))

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#endif
#include "s1/player_control_dc.h"
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/task/tmex_dc.h"
#include "s1/initialization_dc.h"
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/collision_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/input_dc.h"
#include "s1/navigation_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/came_dc.h"
#include <string.h>
#include <mathf.h>

ResolvedLocomotion g_facingMotionSelection;
LocomotionFootState g_locomotionFeet;
int32_t g_locomotionTrackedNode = 10;
int32_t g_blendFrameIterations = 100;
int32_t g_turnPhaseTracking = 0;

#if SHENMUE_IS_S1
static const int32_t kAdjustedWalkStartAnimations[8] = {9, 9, 10, 11, 4, 15, 16, 9};
static const int16_t kAdjustedWalkStartYaw[8] = {0, 0, -8192, -8192, 0, 8192, 8192, 0};
#else
static const int32_t kAdjustedWalkStartAnimations[8] = {9, 10, 11, 2, 4, 6, 15, 16};
static const int16_t kAdjustedWalkStartYaw[8] = {0, 0, 0, -8192, 0, 8192, 0, 0};
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/player_intensity_dc.inc"
#endif

int32_t CPCT_SelectAdjustedWalkStart(int32_t *difference) {
    register int32_t yaw = *difference;
    const uint32_t sector = (((uint32_t)yaw + 0x1000U) >> 13) & 7U;
    *difference = yaw + kAdjustedWalkStartYaw[sector];
    return kAdjustedWalkStartAnimations[sector];
}

int32_t CPCT_SelectWalkStart(int32_t *difference) {
    register int32_t yaw = *difference;
    const uint32_t sector = (((uint32_t)yaw + 0x1000U) >> 13) & 7U;
#if SHENMUE_IS_S1
    *difference = yaw + kWalkStartYaw[sector];
    return kWalkStartAnimations[sector];
#else
    switch (sector) {
    case 0:
        return 9;
    case 1:
        return 10;
    case 2:
        return 11;
    case 3:
        if (g_playerDiagonalWalkStartsEnabled)
            return 12;
        *difference -= 0x2000;
        return 2;
    case 4:
        return 13;
    case 5:
        if (g_playerDiagonalWalkStartsEnabled)
            return 14;
        *difference = yaw + 0x2000;
        return 6;
    case 6:
        return 15;
    default:
        return 16;
    }
#endif
}

#if SHENMUE_IS_S1
int32_t CPCT_SelectDirectionalWalkStart(int32_t difference) {
    switch ((((uint32_t)difference + 0x1000U) >> 13) & 7U) {
    case 0:
        return 9;
    case 1:
        return 10;
    case 2:
        return 11;
    case 3:
        return 12;
    case 4:
        return 13;
    case 5:
        return 14;
    case 6:
        return 15;
    case 7:
        default:
        return 16;
    }
}
#endif

int32_t CPCT_SelectRunTurnAnimation(int32_t difference) {
    const int32_t magnitude = difference < 0 ? -difference : difference;
    if (magnitude <= 0x38e)
        return 20;
    switch ((((uint32_t)difference + 0x1000U) >> 13) & 7U) {
    case 0:
        if (difference > 0)
            return 21;
        return 27;
    case 1:
        return 21;
    case 2:
        return 22;
    case 3:
        return 23;
    case 4:
        return 24;
    case 5:
        return 25;
    case 6:
        return 26;
    case 7:
        default:
        return 27;
    }
}

int32_t CPCT_SelectBackwardWalkTurn(int32_t difference) {
    switch ((((uint32_t)difference + 0x1000U) >> 13) & 7U) {
    case 0:
    case 1:
    case 2:
    case 3:
        return 8;
    case 4:
        return 17;
    case 5:
    case 6:
    case 7:
    default:
        return 8;
    }
}

int32_t CPCT_SelectBackwardRunTurn(int32_t difference) {
    switch ((((uint32_t)difference + 0x1000U) >> 13) & 7U) {
    case 0:
    case 1:
    case 2:
    case 3:
        return 8;
    case 4:
        return 28;
    case 5:
    case 6:
    case 7:
    default:
        return 8;
    }
}

ResolvedLocomotion *ryoResolveTurnAnimFromRequestedYaw(int32_t mode, int32_t requestedYaw) {
    int32_t worldYaw;
    int32_t difference;
    int32_t index;
#if SHENMUE_IS_S1
    int32_t facing;
#endif
#if SHENMUE_IS_DEMO
    g_pControlPadController->desiredFacingYaw = requestedYaw;
#endif
    worldYaw = charaGetWorldYaw(g_playerCharacter);
    difference = ((int16_t)(requestedYaw - worldYaw));

    switch (mode) {
    case 0:
        index = CPCT_SelectWalkStart(&difference);
        break;
    case 1:
        index = CPCT_SelectRunTurnAnimation(difference);
        break;
    case 2:
        index = CPCT_SelectBackwardWalkTurn(difference);
        break;
    case 3:
        index = CPCT_SelectBackwardRunTurn(difference);
        break;
    case 4:
        index = kPlayerIdleDirectionAnimations[(((uint32_t)difference + 0x1000U) >> 13) & 7U];
        break;
    case 5:
        index = kFacingTurnAnimations[((uint32_t)(difference)) >> 12 & 15U];
        break;
    case 6:
        index = CPCT_SelectAdjustedWalkStart(&difference);
        break;
#if SHENMUE_IS_S1
    case 7:
        index = CPCT_SelectDirectionalWalkStart(difference);
        break;
#endif
    default:
        index = 0;
        break;
    }
    if (index == -2) {
        g_facingMotionSelection.animationId = 1075;
        g_facingMotionSelection.animationYaw = -0x1000;
    } else if (index == -1) {
        g_facingMotionSelection.animationId = 1070;
        g_facingMotionSelection.animationYaw = 0x1000;
    } else if (index == 8) {
        g_facingMotionSelection.animationId = 735;
        g_facingMotionSelection.animationYaw = 0;
    } else {
        int32_t offsets[33];
        const int16_t offset = ((int16_t)(index * sizeof(PlayerMotionMetadata)));
        g_facingMotionSelection.animationId =
            ((int32_t)(((const PlayerMotionMetadata *)(((const SHEN_BYTE *)(g_pControlPadController->motionMetadata)) + offset))->animationId));

        memcpy(offsets, kPlayerMotionYawOffsets, sizeof(offsets));
        g_facingMotionSelection.animationYaw = offsets[index];
    }
#if SHENMUE_IS_S1
    facing = charaGetWorldYaw(g_playerCharacter);
    g_pControlPadController->desiredFacingYaw = ((int16_t)(difference + facing));
#endif
    g_facingMotionSelection.requestedYawDelta = difference;
    g_facingMotionSelection.residualYaw = ((int16_t)(difference - g_facingMotionSelection.animationYaw));
    return &g_facingMotionSelection;
}

int32_t g_targetPlayerYaw;
int16_t g_blockedDirectionFrames;
float g_locomotionSpeed = 0.0f;
int32_t g_previousPlayerYaw;
int32_t g_playerYawVelocity;
int32_t g_resolvedAnimationYaw;
int32_t g_navTemporaryYaw = 0;
int32_t g_navCachedDeltaYaw;

#if SHENMUE_IS_S1

bool cpctIsPreviousOperand(uint32_t identifier) {
    return g_cpctScheduledOperand == identifier;
}
#endif

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
int32_t CPCT_UseRestrictedSpeedBlend(PlayerControlWork *control) {
#if SHENMUE_IS_S1
    return ((!control->modeState || (control->modeState == 1 && ((int16_t)(control->currentMode)) == 3)) &&
               (g_playerMovementState == 3 || g_playerMovementState == 19 || g_playerMovementState == 15 || g_playerMovementState == 20 ||
                   g_playerMovementState == 4)) ?
        1 :
        0;
#else
    return ((!control->modeState || (control->modeState == 1 && ((uint16_t)(control->currentMode)) == 3)) &&
               (g_playerMovementState == 3 || g_playerMovementState == 20 || g_playerMovementState == 15 || g_playerMovementState == 21 ||
                   g_playerMovementState == 4)) ?
        1 :
        0;
#endif
}
#endif

void CPCT_ResetMovementInputState() {
    g_playerMovementState = 0;
    g_inputStateHoldFrames = 0;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void CPCT_SetFightOnly(void) {
    g_pControlPadController->fightOnly = 1;
}
#endif

void CPCT_CommitRetainedTurn() {
#if SHENMUE_IS_S1
    PlayerControlWork *const control = g_pControlPadController;
    control->yawOffset = ((int16_t)(control->yawOffset - control->committedTurnAccumYaw));
    control->committedTurnAccumYaw = 0;
#else
    g_pControlPadController->retained1f4 = ((int16_t)(g_pControlPadController->retained1f4 - g_pControlPadController->retained1f8));
    g_pControlPadController->retained1f8 = 0;
#endif
}

int32_t navGetRetainedTurnYaw() {
#if SHENMUE_IS_S1
    return g_pControlPadController->yawOffset;
#else
    return g_pControlPadController->retained1f4;
#endif
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
int32_t CPCT_GetBlockedResolveTurnYaw(void) {
    return g_pControlPadController->blockedResolveTurnAccumYaw;
}
#endif

void CPCT_ResetSpeedBlend() {
    g_pControlPadController->resetSpeedBlend = 1;
    MOTI_SetInterpolationAmount(g_playerMotion, 0.0f);
}

bool cpctIsCurrentOperand(uint32_t identifier) {
    return g_cpctLastOperand == identifier;
}

int32_t cpctGetNavYawRecomputeEnabled() {
    const PlayerControlWork *control;
    int32_t result;
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (ryo && (control = ((const PlayerControlWork *)(GetHeapMemoryForMODL(ryo, SHEN_NAME_VALUE(COMPONENT_CPCT))))) != nullptr)
        result = ((int8_t)(control->enableNavYawRecompute));
    else
        result = 0;
    return result;
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
bool ryoCanMove() {
    return CPCT_UseRestrictedSpeedBlend(g_pControlPadController) != 0;
}
#endif

int32_t g_navigationCandidateCount;
NavAnchorPoint *g_navigationCandidates[kNavigationCandidateCapacity];
int32_t g_minimumYawDeltaNegative;
int32_t g_bestYawDeltaPositive;
NavAnchorPoint g_navClearanceAnchor;
int32_t g_navigationRegionBypass;

int32_t navGetRegionBypass() {
    return g_navigationRegionBypass;
}

void CPCT_ClearInputTurnOffsets() {
    PlayerControlWork *const control = g_pControlPadController;
#if SHENMUE_IS_S1
    control->autoRotateYawDelta = 0;
    control->inputYawDelta = 0;
#else
    control->yawOffset = 0;
    control->committedTurnAccumYaw = 0;
#endif
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
bool navIsOffsetSegmentBlocked(const Vector3 *position, int32_t yaw, float distance) {
    Vector3 end;
    navGetOffsetPoint(position, yaw, &end, distance);
    return CEWP_SegmentBlocked(position, &end);
}
#endif

bool navAnyRegionContainsPoint(const Vector3 *position) {
    NavRegion *region = navBeginRegion();
    while (region) {
        if (navIsPointInsideRegion(region, position))
            return true;
        region = navNextRegion();
    }
    return false;
}

int32_t g_navigationPathTurnYaw;
int32_t g_navigationPathYaw;

#if SHENMUE_IS_DEMO
bool CPCT_ProbeOffsetFacing(const Vector3 *position, int32_t yaw, Vector3 *output, float distance) {
    Vector3 offset;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = distance;
    Matrix4x4_Push(nullptr);
    MATRIX_CALL(RotateAroundY_Wrapper)(((uint16_t)(yaw - 0x8000)));
    MATRIX_TRANSFORM(offset, *output);
    MATRIX_CALL(Pop)(1);
    output->x += position->x;
    output->y += position->y;
    output->z += position->z;
    return navIsPlayerProbeValid(output, g_playerNavigationClearanceRadius);
}

bool cpctValidateAndSetYawDeltaFromEntityPosition(PlayerControlWork *control) {
    bool result;
    Vector3 position;
    Vector3 probe;
    CHAR_GetLocalPosition(g_playerCharacter, &position);
    {
const int32_t yaw = g_pControlPadController->facingYaw;
    result = CPCT_ProbeOffsetFacing(&position, yaw, &probe, 0.099999994f);
    control->facingProbeClear = result;
    return result;

}
}
#endif

int32_t g_lastNonHoldMovementState = 0;
int32_t g_lastMovementFacingYaw;

int32_t g_navigationProbeYawDelta = 0;
int32_t g_navigationTurnProbeYaw = 0;
int32_t g_navigationSpeedWasLimited;
int32_t g_navigationPreviousHitSource;
int32_t g_navigationPositiveYawOffset;
int32_t g_navigationNegativeYawOffset;
int32_t g_navigationSavedBaseYaw;

Vector3 g_navigationNextPosition;
int32_t g_navigationPathState;
int32_t g_navigationTurnConstraintActive = 0;
int32_t g_navigationSpeedConstraintActive;

int32_t navGetSpeedConstraintActive() {
    return g_navigationSpeedConstraintActive;
}

int32_t ryoIsNavigationTransitionActive() {
    switch (g_navigationAnimationState) {
    case 1:
    case 2:
    case 3:
    case 4:
        return 1;
    }
    return 0;
}

struct PlayerTurnState g_playerTurnState = SHEN_ZERO;
int32_t g_navHasNoLegalFacing;
float g_navigationInputSpeed;
float g_navigationPathDistance = 0.0f;

bool CPCT_CanStrafeFromIdle() {
    return !CHAR_HasMotionFlags(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, 3) && GetPlayerAnimationState() == 0;
}

void ryoUpdateMovementInputState(PlayerControlWork *control, InputSlot *input) {
#if SHENMUE_IS_S1
    if (CPCT_CanStrafeFromIdle() && control->autoRotateYawDelta) {
        g_playerMovementState = control->autoRotateYawDelta < 0 ? 16 : 17;
#else
    if (CPCT_CanStrafeFromIdle() && ((input->held & 0x5000U) == 0x4000U || (input->held & 0x9000U) == 0x8000U)) {
        g_playerMovementState = input->held & 0x4000U ? 16 : 17;
#endif
        return;
    }
    ryoUpdateMovementStateInternal(control, input);
}

void navGetOffsetPoint(const Vector3 *position, int32_t yaw, Vector3 *output, float distance) {
    Vector3 offset = {0.0f, 0.0f, 0.0f};
    offset.z = -distance;
    PushUnitMatrix();
    MATRIX_CALL(RotateAroundY_Wrapper)(yaw);
#if SHENMUE_IS_S1
    MATRIX_TRANSFORM_POINT(offset, offset);
#else
    MATRIX_TRANSFORM_POINT(offset, *output);
#endif
    MATRIX_CALL(Pop)(1);
#if SHENMUE_IS_S1
    output->x = position->x + offset.x;
    output->y = position->y;
    output->z = position->z + offset.z;
#else
    output->x += position->x;
    output->y += position->y;
    output->z += position->z;
#endif
}

#if SHENMUE_IS_S1
bool motiCheckLocomotionState(const MotionInformationWork *motion) {
#else
bool motiCheckLocomotionState(const MotionInformationPrefix *motion) {
#endif
    switch (motion->interpolationMode) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        return motion->blendFramesRemaining != motion->blendFramesTotal && motion->blendFramesRemaining != 0;
    case 4:
        return motion->interpolationAmount != 0.0f;
    default:
        return false;
    }
}

#if SHENMUE_IS_S1
void CPCT_SaveMotionBlend(Character *unused0, PlayerControlWork *control, MotionInformationWork *motion) {
#else
void CPCT_SaveMotionBlend(Character *unused0, PlayerControlWork *control, const MotionInformationPrefix *motion) {
#endif
    control->savedBlendValid = 1;
    control->savedBlendMode = motion->blendMode;
    control->savedBlendFrameCount = ((uint8_t)(motion->blendFrameCount));
}

#if SHENMUE_IS_S1
void CPCT_ApplyMotionResetFlags(Character *unused0, MotionInformationWork *motion) {
#else
void CPCT_ApplyMotionResetFlags(Character *unused0, MotionInformationPrefix *motion) {
#endif
    motion->motionFlags |= 0x40U;
    motion->motionFlags &= ~8U;
}

#if SHENMUE_IS_S1
void CPCT_RestoreMotionBlend(Character *unused0, PlayerControlWork *control, MotionInformationWork *motion) {
#else
void CPCT_RestoreMotionBlend(Character *unused0, PlayerControlWork *control, MotionInformationPrefix *motion) {
#endif
    if (control->savedBlendValid) {
        motion->blendMode = control->savedBlendMode;
        motion->blendFrameCount = control->savedBlendFrameCount;
        control->savedBlendValid = 0;
    }
}

int32_t navGetCameraStickX() {
    return g_pControlPadController->cameraStickX;
}

int32_t navGetCameraStickY() {
    return g_pControlPadController->cameraStickY;
}

bool navIsSpecialControlActive() {
    return g_pControlPadController && g_pControlPadController->modeState != 0;
}

void ryoSetScriptControlState(int32_t state) {
    g_pControlPadController->scriptControlState = ((int8_t)(state));
}

int32_t navGetScriptControlState() {
#if SHENMUE_IS_S1
    return ((int8_t)(g_pControlPadController->scriptControlState));
#else
    return g_pControlPadController->scriptControlState;
#endif
}

void ryoSetCrouchInputEnabled(int32_t enabled) {
    if (enabled)
        g_pControlPadController->flags &= 0xf7ffU;
    else
        g_pControlPadController->flags |= 0x800U;
}

#if SHENMUE_IS_DEMO
void RYO_NoOp_1() {
}
#endif

int32_t cpctGetOperandEnabled() {
    return ((int8_t)(g_cpctOperandEnabled));
}

int32_t cpctGetScheduledOperandEnabled() {
    return ((int8_t)(g_cpctScheduledOperandEnabled));
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/player_motion_metadata_dc.inc"
#endif

void CPCT_ClearPitchAndRoll(Character *character) {
    Vector3i rotation;
    CHAR_GetLocalRotation(character, &rotation);
    rotation.z = 0;
    rotation.x = 0;
    CHAR_SetLocalRotation(character, &rotation);
}

float navGetLateralDistance() {
    return g_navigationLateralDistance;
}

#if SHENMUE_IS_DEMO
#pragma inline(CPCT_IsIdleTurnModeActive)
bool CPCT_IsIdleTurnModeActive(PlayerControlWork *control) {
    return (int8_t)control->idleTurnMode != 0;
}
#endif

int32_t navGetPreviousHitKind() {
    return g_navigationPreviousHitKind;
}

int32_t navGetMovementYawOffset() {
    return g_navigationMovementYawOffset;
}

int32_t CPCT_IsRequestedObjectClear(Character *character) {
    Character *player = character;
    return ForEachCewpEntityApplyCallback(((int32_t)(&player)), CPCT_TestRequestedObjectClearance, 0) ? 1 : 0;
}

uint32_t navGetControlSignal() {
    return ((uint32_t)(g_playerMovementState));
}

int32_t navGetMovementBaseYaw() {
    return g_navigationMovementBaseYaw;
}

int32_t ryoGetControlMode() {
    return ((int8_t)(g_pControlPadController->controlMode));
}

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
int32_t navGetDesiredYaw() {
    return g_pControlPadController->desiredYaw;
}
#endif

int32_t navGetActiveAnimationFrames() {
    return g_playerAnimationActiveFrames;
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/player_interaction_dc.inc"
#endif

#if SHENMUE_IS_S1
float CPCT_UpdateSpeedBlend(MotionInformationWork *motion) {
    float difference;
    float velocity;
    float result;
    const float current = MOTI_GetInterpolationAmount(motion);
    const float minimum = -(g_pControlPadController->speedAdjustWindow * 0.049999998f);
    float maximum = 1.0f;
    const int32_t animation = GetPlayerAnimationState();
    if (g_pControlPadController->resetSpeedBlend) {
        g_pControlPadController->resetSpeedBlend = 0;
        g_pControlPadController->speedTime = 0.0f;
        g_pControlPadController->startAnimationSpeed = 0.0f;
        g_pControlPadController->speedAdjustWindow = 1.0f;
        result = 0.0f;
    } else if (animation == 2 || animation == 6) {
        difference = g_pControlPadController->startAnimationSpeed - current;
        if (!(maximum > difference))
            difference = maximum;
        if (!(difference > minimum))
            difference = minimum;
        if (SHEN_FABS(difference) < 1.1920929e-07f)
            difference = 0.0f;
        velocity = SHEN_FMA(0.79999995f, g_pControlPadController->speedTime, difference * 0.20000005f);
        if (SHEN_FABS(velocity) < 1.1920929e-07f)
            velocity = 0.0f;
        result = current + velocity;
        if (result > 1.0f)
            result = 1.0f;
        result = 0.0f > result ? 0.0f : result;
        g_pControlPadController->speedTime = velocity;
    } else {
        g_pControlPadController->speedTime = 0.0f;
        g_pControlPadController->startAnimationSpeed = 0.0f;
        g_pControlPadController->speedAdjustWindow = 1.0f;
        result = 0.0f;
    }
    return result;
}
#else
float CPCT_UpdateSpeedBlend(MotionInformationPrefix *motion) {
    float difference;
    float velocity;
    float previous;
    float damping;
    float blended;
    float result;
    const float current = MOTI_GetInterpolationAmount(motion);
    const float limit = g_pControlPadController->speedAdjustWindow * 0.049999998f;
    const float minimum = -limit;
    const int32_t animation = GetPlayerAnimationState();
    if (g_pControlPadController->resetSpeedBlend) {
        g_pControlPadController->resetSpeedBlend = 0;
        g_pControlPadController->speedTime = 0.0f;
        g_pControlPadController->startAnimationSpeed = 0.0f;
        g_pControlPadController->speedAdjustWindow = 1.0f;
        return 0.0f;
    }
    if (animation != 2 && animation != 6) {
        g_pControlPadController->speedTime = 0.0f;
        g_pControlPadController->startAnimationSpeed = 0.0f;
        g_pControlPadController->speedAdjustWindow = 1.0f;
        return 0.0f;
    }
    difference = g_pControlPadController->startAnimationSpeed - current;
    if (!(0.12499999f > difference))
        difference = 0.12499999f;
    if (!(difference > minimum))
        difference = minimum;
    velocity = difference * 0.20000005f;
    previous = g_pControlPadController->speedTime;
    damping = 0.8f;
    velocity = SHEN_FMA(damping, previous, velocity);
    blended = current + velocity;
    result = blended > 1.0f ? 1.0f : blended;
    g_pControlPadController->speedTime = velocity;
    if (0.0f > result)
        result = 0.0f;
    return result;
}
#endif

bool navIsBehindProbeBlocked(int32_t mode, int32_t yawOffset, float radius) {
    Vector3 position;
    Vector3 probe;
    int32_t yaw;
    switch (mode) {
    case 0:
        yaw = charaGetWorldYaw(g_playerCharacter);
        break;
    case 1:
        yaw = -ReturnCurrentFixed16Angle();
        break;
    default:
        return false;
    }
    CHAR_GetLocalPosition(g_playerCharacter, &position);
    navGetOffsetPoint(&position, yawOffset + yaw, &probe, 0.39999998f);
    return !navIsPhysicalProbeClear(&probe, radius);
}

int32_t navChooseTurnWrapPolicy(int32_t mode) {
    int32_t result;
    const bool positive = navIsBehindProbeBlocked(mode, 0x4000, 0.39999998f);
    const bool negative = navIsBehindProbeBlocked(mode, -0x4000, 0.39999998f);
    if (!positive && !negative)
        result = 0;
    else if (positive && negative)
        result = 0;
    else if (!negative && positive)
        result = 2;
    else
        result = 1;
    return result;
}

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
void ryoTransformWorldToPlayerYawSpace(const Vector3 *point, Vector3 *output) {
    Vector3 position;
    CHAR_GetLocalPosition(g_playerCharacter, &position);
#if SHENMUE_IS_S1
    PushUnitMatrix();
#else
    Matrix4x4_Push(nullptr);
#endif
    MATRIX_CALL(RotateAroundY_Wrapper)(((uint16_t)(-(g_currentPlayerYaw + 0x8000))));
    MATRIX_CALL(preTranslate)(-position.x, -position.y, -position.z);
    MATRIX_TRANSFORM(*point, *output);
    MATRIX_CALL(Pop)(1);
}
#endif

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/player_intensity_dc.inc"
#endif

uint16_t g_turnDirectionMask;
Vector3 g_previousTurnNavigationPosition;
int32_t g_deltaYaw = 0;

void CPCT_SetStartAnimationSpeed(float speed, float window) {
    g_pControlPadController->startAnimationSpeed = speed;
    g_pControlPadController->speedAdjustWindow = window;
}

float CPCT_GetStartAnimationSpeed() {
    return g_pControlPadController->startAnimationSpeed;
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
bool cpctGetCurrFrmCnt() {
    const PlayerControlWork *work;
    const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (!map->ryo)
        return false;
    work = ((const PlayerControlWork *)(GetHeapMemoryForMODL(map->ryo, SHEN_NAME_VALUE(COMPONENT_CPCT))));
    return work && work->currentFrameCount != 0 && work->currentFrameCount != 1;
}
#endif

int32_t CPCT_GetLastMovementFacingYaw() {
    return g_lastMovementFacingYaw;
}

int32_t g_requestedPlayerAnimation = 0;
int32_t g_playerHoldingStop = 0;
int32_t g_navigationHeading;

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
int32_t CPCT_GetNewYaw() {
    const PlayerControlWork *control;
    const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (!map->ryo)
        return 0;
    control = ((const PlayerControlWork *)(GetHeapMemoryForMODL(map->ryo, SHEN_NAME_VALUE(COMPONENT_CPCT))));
    return control ? control->newYaw : 0;
}
#endif

int32_t CPCT_GetMovementInputActive() {
    return g_pControlPadController ? ((int8_t)(g_pControlPadController->movementInputActive)) : 0;
}

#if SHENMUE_IS_S1
void CPCT_SetResolvedMovementSpeed(float speed) {
    PlayerControlWork *const control = g_pControlPadController;
    if (control)
        control->resolvedMovementSpeed = speed;
}
#endif

bool ryoIsFinalBlockedAnimation() {
    return g_navigationAnimationState == 6;
}

bool ryoIsBlockedStartAnimation() {
    return g_navigationAnimationState == 1 || g_navigationAnimationState == 2 || g_navigationAnimationState == 3 || g_navigationAnimationState == 4;
}

bool ryoIsBlockedEndAnimation() {
    return g_navigationAnimationState == 4 || g_navigationAnimationState == 5 || g_navigationAnimationState == 6;
}

#if SHENMUE_IS_S1

void ryoUpdateLocomotionBlendSlot(MotionInformationWork *unused0, int32_t unused1, LocomotionAnimRequest *request) {
    g_currentAnimBlendIndex = request->animationId == 724 ? 2 : 0;
}
#else

void ryoUpdateLocomotionBlendSlot(MotionInformationPrefix *motion, int32_t state, LocomotionAnimRequest * unused) {
    switch (state) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 7:
        return;
    case 2:
    case 6:
        if (g_currentAnimBlendIndex == 2)
            g_currentAnimBlendIndex = 0;
        return;
    case 8:
        MOTI_SetInterpolationAmount(motion, 1.0f);
        CPCT_SetStartAnimationSpeed(1.0f, 10.0f);
        return;
    default:
        g_currentAnimBlendIndex = g_playerMovementState == 20 ? 2 : 0;
        return;
    }
}
#endif

float g_navigationPathRadius;
NavAnchorPoint g_navigationCurrentAnchor;
Vector3 g_navigationCachedPathOrigin = SHEN_ZERO;
Vector3 g_navigationPathPosition = SHEN_ZERO;
Vector3 g_navigationPathTarget;
int32_t g_navigationYawCorrection;
int32_t g_navigationHasPath;
int32_t g_navigationSmoothedPathYaw = 0;
NavAnchorPoint g_navProbeAnchor;

int32_t CPCT_GetIdleTurnActive() {
    const PlayerControlWork *control;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    Character *const ryo = ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo;
    if (!ryo)
        return 0;
    control = ((const PlayerControlWork *)(GetHeapMemoryForMODL(ryo, SHEN_NAME_VALUE(COMPONENT_CPCT))));
    if (!control)
        return 0;
    return *((const int8_t *)(&control->idleTurnActive));
#else
    const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (!map->ryo)
        return 0;
    control = ((const PlayerControlWork *)(GetHeapMemoryForMODL(map->ryo, SHEN_NAME_VALUE(COMPONENT_CPCT))));
    return control ? *((const int8_t *)(&control->idleTurnActive)) : 0;
#endif
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
int32_t CPCT_GetTurnVelocity() {
    const PlayerControlWork *control;
    int32_t velocity;
    Character *const ryo = ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo;
    if (!ryo)
        return 0;
    control = ((const PlayerControlWork *)(GetHeapMemoryForMODL(ryo, SHEN_NAME_VALUE(COMPONENT_CPCT))));
    if (!control)
        return 0;
    velocity = control->turnVelocity;
    if (g_framePresentationPermission > 0)
        velocity = (int32_t)((float)velocity * 1.1875f);
    else if (g_framePresentationPermission == 0)
        velocity = (int32_t)((float)velocity * 0.0625f);
    return velocity;
}

bool cpctGetCurrFrmCnt() {
    const PlayerControlWork *work;
    int32_t frame;
    Character *const ryo = ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo;
    if (!ryo)
        return false;
    work = ((const PlayerControlWork *)(GetHeapMemoryForMODL(ryo, SHEN_NAME_VALUE(COMPONENT_CPCT))));
    if (!work)
        return false;
    frame = (int8_t)work->currentFrameCount;
    return frame != 0 && frame != 1;
}

int32_t CPCT_GetNewYaw() {
    const PlayerControlWork *control;
    int32_t result;
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (ryo && (control = ((const PlayerControlWork *)(GetHeapMemoryForMODL(ryo, SHEN_NAME_VALUE(COMPONENT_CPCT))))) != nullptr)
        result = control->newYaw;
    else
        result = 0;
    return result;
}

int32_t CPCT_IsLookInputRequested() {
    if (((g_pControlPadController->heldInput & 0x200U) || g_pControlPadController->triggerHigh > 0) && !g_pControlPadController->fightOnly)
        return 1;
    return 0;
}
#else
int32_t CPCT_GetTurnVelocity() {
    const PlayerControlWork *control;
    const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (!map->ryo)
        return 0;
    control = ((const PlayerControlWork *)(GetHeapMemoryForMODL(map->ryo, SHEN_NAME_VALUE(COMPONENT_CPCT))));
    return control ? control->turnVelocity : 0;
}
#endif

float ryoComputeYawOffsProbeWithIntersection(const Vector3 *point, int32_t yaw, float distance) {
    Vector3 probe = {0.0f, 0.0f, 0.0f};
    probe.z = -distance;
#if SHENMUE_IS_S1
    PushUnitMatrix();
#else
    Matrix4x4_Push(nullptr);
#endif
    MATRIX_CALL(RotateAroundY_Wrapper)(yaw);
    MATRIX_TRANSFORM(probe, probe);
    MATRIX_CALL(Pop)(1);
    probe.x += point->x;
    probe.y += point->y;
    probe.z += point->z;
    return MapProbe_UpdateIntersectionStateAtPoint(&probe);
}

int32_t navIsPhysicalProbeClear(const Vector3 *position, float radius) {
    Vector3 local;
    const Vector3 *queryPosition;
    const uint8_t *mask;
#if SHENMUE_IS_S1
    if (g_playerRootNode->child) {
#else
    if (g_playerRootNode->transformLink) {
#endif
        local = *position;
#if SHENMUE_IS_S1
        WorldToEntityLocalPoint(g_playerRootNode->child, &local);
#else
        WorldToEntityLocalPoint(g_playerRootNode->transformLink, &local);
#endif
        queryPosition = &local;
    } else {
        queryPosition = position;
    }
    mask = MAPCTRL_GetCollisionMask();
    if (!((int8_t)(navTestCollisionAtPoint(queryPosition, mask, radius)))) {
        const float height = MapProbe_UpdateIntersectionStateAtPoint(position);
        if (position->y + 0.5f > height)
            return 1;
    }
    return 0;
}

bool navIsPlayerProbeValid(const Vector3 *position, float radius) {
    NavRegion *region = navBeginRegion();
    if (!navIsPhysicalProbeClear(position, radius))
        return false;
    if (!region || navGetRegionBypass() == 1)
        return true;
    while (region) {
        if (navIsPointInsideRegion(region, position))
            return true;
        region = navNextRegion();
    }
    return false;
}

void ryoBeginNavigationControl() {
    if (!g_navigationTurnEnabled) {
        ryoCalcCurrentYaw();
        navResetSteeringProbeState(&g_playerNavigationPosition, g_currentPlayerYaw);
        ClearForcedControlPoint();
    }
    g_navigationTurnEnabled = 1;
    ryoResetTurnMode();
}

#if SHENMUE_IS_S1
void ryoGetNavigationPosition(Vector3 *position) {
    *position = g_playerNavigationPosition;
}
#endif

#if SHENMUE_IS_S1
int32_t ryoGetWorldYaw() {
    return charaGetWorldYaw(g_playerCharacter);
}
#endif

int32_t ryoIsIdleRootVariant() {
    return g_navigationAnimationState == 6 ? 1 : 0;
}

#if SHENMUE_IS_DEMO
int32_t ryoGetNavigationMovementYawOffset() {
    return g_navigationMovementYawOffset;
}
#endif

#if SHENMUE_IS_DEMO
float ryoGetNavigationLateralDistance() {
    return g_navigationLateralDistance;
}
#endif

int32_t navGetCameraControlMode() {
    return ((int8_t)(g_playerCameraControlMode));
}

float navGetLastProbeDistance() {
    return g_navigationProbeDistance;
}

int32_t navGetPreviousHitSource() {
    return g_navigationPreviousHitSource;
}

const Vector3 *navGetSavedProbePosition() {
    return &g_navigationSavedProbePosition;
}

const Vector3 *navGetForwardProbePosition() {
    return &g_navigationForwardProbePosition;
}

int32_t StartOrContinueContextAction(Character *character, int32_t action, PlayerControlWork *control) {
    Task *task;
#if defined(SHENMUE_S1_SHC)
    Vector3 offset;
    Vector3i rotation;
#else
    Vector3i rotation;
    Vector3 offset;
#endif
    Vector3i *const rot = &rotation;
    Character *object;
    int32_t result = 1;
    task = g_mapControlTask;
    switch (action) {
    case 0:
        break;
    case 5:
#if defined(SHENMUE_S1_SHC)
        object = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME_VALUE(CONTEXT_OBJECT_FOLDED_RAINCOAT));
#else
        object = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(task)))->scenarioTask, SHEN_NAME_VALUE(CONTEXT_OBJECT_FOLDED_RAINCOAT));
#endif
        ccowDisableCharaFlags(object, 7);
        offset.x = 0.28699998f;
        offset.y = 0.17799999f;
        offset.z = 0.0f;
        rot->x = 0x18e3;
        rot->y = 0xc000;
        rot->z = 0xa38e;
        fixoSetCharaPos(object, character, 2, &offset, rot);
        CHAR_SetMotionFlags(object, 3, 1);
        break;
    case 1:
    case 4:
        object = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask,
                           SHEN_NAME_VALUE(action == 4 ? CONTEXT_OBJECT_RAINCOAT : CONTEXT_OBJECT_BAG));
        if (!control->contextActionState) {
            ccowDisableCharaFlags(object, 7);
            MOTN_TryPlaySecondaryMotion(g_playerMotion, 657, 14, 0.0f, 1);
            control->contextActionState = 1;
            result = 0;
        } else {
            if (action == 4) {
                offset.x = -0.031f;
                offset.y = 0.348f;
                offset.z = -0.088f;
                rot->x = 0x360b;
                rot->y = 0xb999;
                rot->z = 0x9c71;
            } else {
                offset.x = 0.08f;
                offset.y = 0.0f;
                offset.z = -0.024999999f;
                rot->x = 0x28e3;
                rot->y = 0x38e3;
                rot->z = 0;
            }
            fixoSetCharaPos(object, character, 18, &offset, rot);
            mhndApplyCharaHandPose(character, 0, 0, 16);
            mhndApplyCharaHandPose(character, 1, 8, 16);
            CHAR_SetMotionFlags(object, 3, 1);
            control->contextActionState = 0;
        }
        break;
    case 2:
        if (!control->contextActionState) {
            MOTN_TryPlaySecondaryMotion(g_playerMotion, 1143, 14, 0.0f, 0);
            control->contextActionState = 1;
            result = 0;
            break;
        }
        mhndApplyCharaHandPose(character, 0, 0, 16);
        control->contextActionState = 0;
        break;
    case 3:
        object = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(task)))->scenarioTask, SHEN_NAME_VALUE(CONTEXT_OBJECT_LIGHT));
        if (!control->contextActionState) {
            ccowDisableCharaFlags(object, 7);
            MOTN_TryPlaySecondaryMotion(g_playerMotion, 1139, 8, 0.0f, 1);
            control->contextActionState = 1;
            result = 0;
            break;
        }
        offset.x = 0.08f;
        offset.y = 0.0f;
        offset.z = 0.024999999f;
        rot->x = 0x28e3;
        rot->y = 0x38e3;
        rot->z = 0;
        fixoSetCharaPos(object, character, 12, &offset, rot);
        CHAR_SetMotionFlags(object, 3, 1);
        control->contextActionState = 0;
        break;
    }
    return result;
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void StopContextAction(Character *character, int32_t action) {
    Task *task;
#else
void StopContextAction(register Character *character, register int32_t action) {
#endif
    Vector3 position;
    Vector3i rotation;
    register Vector3i *const rot = &rotation;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    task = g_mapControlTask;
#endif
    switch (action) {
    case 0:
        break;
    case 5: {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        register Character *const object = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(task)))->scenarioTask, SHEN_NAME_VALUE(CONTEXT_OBJECT_FOLDED_RAINCOAT));
#else
        register const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        Character *const object = CHID_Find(map->scenarioTask, SHEN_NAME_VALUE(CONTEXT_OBJECT_FOLDED_RAINCOAT));
#endif
        if (!CHAR_HasMotionFlags(object, 3))
            break;
        fixoClearAttachment(object);
#if defined(SHENMUE_S1_SHC)
        CHAR_GetPosition(object, &position);
        position.y = -0.3f;
#else
        CHAR_GetLocalPosition(object, &position);
        position.y = -0.29999998f;
#endif
        rot->x = 0xb820;
        rot->y = 0;
        rot->z = 0x8000;
        CHAR_SetLocalPosition(object, &position);
        CHAR_SetDisplacementHandled(object, 1);
        CHAR_SetLocalRotation(object, rot);
        if (MOTM_HasComponent(object))
            MOTI_SetRootRotation(MOTN_getMOTM(object), rot);
        break;
    }
    case 1:
    case 4: {
        Character *const object = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask,
                                            SHEN_NAME_VALUE(action == 4 ? CONTEXT_OBJECT_RAINCOAT : CONTEXT_OBJECT_BAG));
        if (!CHAR_HasMotionFlags(object, 3))
            break;
        fixoClearAttachment(object);
        MOTN_RequestSecondaryMotionStop(g_playerMotion);
        mhndStartIdleHandProgram(character);
#if defined(SHENMUE_S1_SHC)
        CHAR_GetPosition(object, &position);
        position.y = -0.3f;
#else
        CHAR_GetLocalPosition(object, &position);
        position.y = -0.29999998f;
#endif
        rot->x = 0xb820;
        rot->y = 0;
        rot->z = 0x8000;
        CHAR_SetLocalPosition(object, &position);
        CHAR_SetDisplacementHandled(object, 1);
        CHAR_SetLocalRotation(object, rot);
        if (MOTM_HasComponent(object))
            MOTI_SetRootRotation(MOTN_getMOTM(object), rot);
        break;
    }
    case 2:
        MOTN_RequestSecondaryMotionStop(g_playerMotion);
        mhndStartIdleHandProgram(character);
        break;
    case 3: {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        Character *const object = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(task)))->scenarioTask, SHEN_NAME_VALUE(CONTEXT_OBJECT_LIGHT));
#else
        register const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        register Character *const object = CHID_Find(map->scenarioTask, SHEN_NAME_VALUE(CONTEXT_OBJECT_LIGHT));
#endif
        fixoClearAttachment(object);
        MOTN_RequestSecondaryMotionStop(g_playerMotion);
        mhndStartIdleHandProgram(character);
        CHAR_SetMotionFlags(object, 3, 0);
        break;
    }
    }
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
int32_t g_playerMovementState = 0;
float g_ryoContextMotionSpeed = -0.15f;
#if defined(SHENMUE_TARGET_S1_DC_EU)
static Vector3 sPreviousContextMotionPosition = SHEN_ZERO;
#endif
int32_t g_previousPlayerAnimationState = -1;

void UpdateContextActionRootMotionTarget(Character *character) {
    float dx;
    float dy;
    float dz;
    float scale;
    float speed;
    int32_t yaw;
    Vector3 position;
    const Matrix4x4 *head;
    const Matrix4x4 *base;
    MOTN_getMOTM(character)->rootAngleFlags |= 0x01000000U;
    scale = dx = dy = dz = 0.0f;
    if ((head = GetTransformForFACE_ForSpecificChara(character, 6)) != nullptr) {
        dx = head->rows[3].x;
        dy = head->rows[3].y;
        dz = head->rows[3].z;
        if ((base = GetTransformForFACE_ForSpecificChara(character, 4)) != nullptr) {
            dx -= base->rows[3].x;
            dy -= base->rows[3].y;
            dz -= base->rows[3].z;
            scale = 0.25f / SHEN_SQRT(dx * dx + dy * dy + dz * dz);
        }
    }
    if ((speed = navGetInputSpeed()) < 0.3f)
        speed = 0.3f - speed;
    else
        speed = 0.0f;
    speed -= g_ryoContextMotionSpeed;
    if (speed > 0.06f)
        speed = 0.06f;
    if (speed < -0.02f)
        speed = -0.02f;
    speed = (g_ryoContextMotionSpeed += speed) + -0.15f;
    yaw = -MOTM_GetWorldYaw(character);

    mtwkGetCharaBonePosition(character, 9, &position);
#if defined(SHENMUE_TARGET_S1_DC_EU)
    if (g_framePresentationPermission >= 0) {
        Vector3 delta;
        float divisor;
        float factor;
        delta.x = position.x - sPreviousContextMotionPosition.x;
        delta.y = position.y - sPreviousContextMotionPosition.y;
        delta.z = position.z - sPreviousContextMotionPosition.z;
        sPreviousContextMotionPosition = position;
        divisor = g_framePresentationPermission == 2 ? 0.0625f : 1.1875f;
        delta.x /= divisor;
        delta.y /= divisor;
        delta.z /= divisor;
        factor = g_framePresentationPermission == 1 ? -0.9375f : 0.1875f;
        delta.x *= factor;
        delta.y *= factor;
        delta.z *= factor;
        position.x += delta.x;
        position.y += delta.y;
        position.z += delta.z;
    }
#endif
    position.x += -(SinFixed(yaw) * 0.05f) - speed * CosFixed(yaw) + scale * dx;
    position.y += scale * dy - 0.25f;
    position.z += -(CosFixed(yaw) * 0.05f) + speed * SinFixed(yaw) + scale * dz;
    MOTM_SetWorldTarget(character, 11, &position);
}
#endif

void UpdatePlayerContextAction(Character *character, PlayerControlWork *control) {
    int16_t action;
#if SHENMUE_IS_S1
    Task *task;
#else
    shen_name required;
#endif
#if SHENMUE_IS_S1
    if (control->contextActionState) {
        StartOrContinueContextAction(character, control->action, control);
        return;
    }
#endif
    action = ((int16_t)(GetPlayerSimpleStat(7)));
    if (!(control->flags & 0x400U))
        return;
#if SHENMUE_IS_S1
    task = g_mapControlTask;
    switch (action) {
    case 0:
        break;
    case 1:
        if (!CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(task)))->scenarioTask, SHEN_NAME_VALUE(CONTEXT_OBJECT_BAG)))
            action = 0;
        break;
    case 2:
        break;
    case 4:
        if (!CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(task)))->scenarioTask, SHEN_NAME_VALUE(CONTEXT_OBJECT_RAINCOAT)))
            action = 0;
        break;
    case 5:
        if (!CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(task)))->scenarioTask, SHEN_NAME_VALUE(CONTEXT_OBJECT_FOLDED_RAINCOAT)))
            action = 0;
        break;
    case 3:
        if (!CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(task)))->scenarioTask, SHEN_NAME_VALUE(CONTEXT_OBJECT_LIGHT)))
            action = 0;
        break;
    }
#else
    memset(&(required), 0, sizeof(required));
    switch (action) {
    case 1:
        required = CONTEXT_OBJECT_BAG;
        break;
    case 3:
        required = CONTEXT_OBJECT_LIGHT;
        break;
    case 4:
        required = CONTEXT_OBJECT_RAINCOAT;
        break;
    case 5:
        required = CONTEXT_OBJECT_FOLDED_RAINCOAT;
        break;
    }
    if (SHEN_NAME_VALUE(required)) {
        const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        if (!CHID_Find(map->scenarioTask, SHEN_NAME_VALUE(required)))
            action = 0;
    }
#endif
    if (action != control->action) {
#if SHENMUE_IS_S1
        StopContextAction(character, control->action);
        control->action = action;
        StartOrContinueContextAction(character, action, control);
#else
        if (!control->contextActionState)
            StopContextAction(character, control->action);
        if (StartOrContinueContextAction(character, action, control))
            control->action = action;
#endif
    }
}

#endif
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/char_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/collision_dc.h"
#include "s1/navigation_dc.h"
#include "s1/input_dc.h"
#include "s1/ui_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/date_time_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "common/matrix_stack_dc.h"
#include <stdio.h>
#include <string.h>

PlayerControlWork *g_pControlPadController = nullptr;
PlayerSleepSchedule g_playerSleepSchedule = SHEN_ZERO;
uint32_t g_playerControlInitializationFlags = 0;
int32_t g_playerControlInitializeSleepSchedule = 1;
MotionInformationPrefix *g_playerMotion = nullptr;
Character *g_playerCharacter = nullptr;
uint8_t g_playerCameraControlMode = 0;
int32_t g_playerFacingOverrideState = 0;
float g_playerNavigationClearanceRadius = 0.0f;

int32_t g_navigationMovementYawOffset = 0;
int32_t g_navigationMovementBaseYaw = 0;

CharacterNodePrefix *g_playerRootNode = nullptr;

float g_navigationRecomputedSpeed = 0.0f;
float g_navigationLateralDistance = 0.0f;
float g_navigationProbeDistance = 0.0f;
float g_navigationRootMovementLength = 0.0f;

int32_t g_navigationPreviousHitKind = 0;

Vector3 g_navigationSavedProbePosition = SHEN_ZERO;
Vector3 g_navigationForwardProbePosition = SHEN_ZERO;
int32_t g_navigationProbeResetPending = 0;
int32_t g_navigationRootPositionPending = 0;

NavNamedPoint g_navigationSelectedNamedPoint = SHEN_ZERO;

Vector3 g_navigationSavedPathOrigin = SHEN_ZERO;

Vector3 g_navigationPathNextTarget = SHEN_ZERO;

float g_navigationPathStep = 0.0f;

int32_t g_navigationPathTraversalActive = 0;
NavNamedPoint *g_navigationPathTraversalPoint = nullptr;
Vector3 g_navigationPathTraversalOrigin = SHEN_ZERO;
int32_t g_navigationPathTraversalYaw = 0;
float g_navigationPathTraversalDistance = 0.0f;
NavAnchorPoint g_navigationControlAnchor = SHEN_ZERO;

InputSlot g_filteredPlayerInput = SHEN_ZERO;
uint8_t g_playerLookRunSwapMode = 0;
uint8_t g_cpctOperandEnabled = 1;
int32_t g_cpctInputUpdatePending = 0;
int32_t g_cpctRequestedOperandPreviousLock = 0;
uint8_t g_cpctScheduledOperandEnabled = 1;
int32_t g_cpctScheduledOperandActive = 0;
uint32_t g_cpctScheduledOperand = 0;
int32_t g_cpctScheduledOperandPreviousLock = 0;

void cpctSetDefaultIdle(PlayerControlWork *control) {
    control->controlMode = 2;
    control->previousInputYawHigh = 0;
    control->previousInputYawLow = 0;
    control->inputYawDelta8 = 0;
    control->previousAutoRotateYawDelta = 0;
    control->wasRunning = 0;
    control->isRunning = 0;
    control->numActiveFrames = 0;
    control->heldInput = 0;
    control->pressedPriority = 0;
    control->cameraAccumulatedYaw = 0;
    control->desiredFacingYaw = 0;
    control->flags = 0;
    *((uint16_t *)(control->retained016)) = 0;
    control->retainedInput = 0;
    control->controlGate = -1;
    control->blockedCanControl = 0;
    control->state = 0;
    control->turnBurstAccum = 0.0f;
    control->turnIntensitySmoothed = 0.0f;
    {
    struct Vector3 initialValue7 = {0};
    initialValue7.x = 0;
    control->retainedPosition = initialValue7;
}
    control->retained1c8 = 0;
    control->retained1c4 = 0;
    control->sleepSchedule = &g_playerSleepSchedule;
    control->retained227 = 0;
    control->idleLoopFrames = 0;
    control->idleLoopTarget = 1;
    control->savedBlendValid = 0;
    control->retained1d5 = 0;
    control->savedBlendMode = 1;
    control->savedBlendFrameCount = 5;
    control->cameraStickY = 0;
    control->cameraStickX = 0;
    control->stateFlags = 0;
    control->scriptState = 0;
    control->facingYaw = 0;
    control->navProbeYawLastStable = 0;
    control->desiredYaw = 0;
    control->committedTurnAccumYaw = 0;
    control->yawOffset = 0;
    control->action = 0;
    control->contextActionState = 0;
    control->scriptControlState = 0;
    control->modeState = 0;
    control->currentMode = 0;
    control->retained1f8 = 0;
    control->retained1f4 = 0;
    control->startAnimationSpeed = 0.0f;
    control->speedAdjustWindow = 1.0f;
    control->speedTime = 0.0f;
    control->resetSpeedBlend = 1;
    control->applyDeferredTranslation = 0;
    control->deferredTranslation.x = 0;
    control->deferredTranslation.y = 0.0f;
    control->deferredTranslation.z = 0.0f;
    control->retained218 = 0;
    control->turnAdjustSmoothed = 0;
    control->turnAngleAdjustment = 0;
    control->turnVelocity = 0;
    control->hasNavProbeYawTarget = 1;
    control->tatehizaState = 0;
    *((uint8_t *)(&control->idleTurnActive)) = 0;
    control->inputSource = nullptr;
    control->allowTurnInPlace = 0;
    control->currentFrameCount = 0;
    control->idleTurnCounter = 0;
    control->facingProbeClear = 0;
    control->enableNavYawRecompute = 0;
    control->lateralSnapYaw = 0;
    control->facingYawDelta = 0;
    control->newYaw = 0;
    control->idleTurnMode = 0;
    control->idleTurnTimer = 0;
    control->idleTurnIntensity = 0;
    control->ticks = 0;
    control->navProbeYaw = 0;
    control->yawBlendBackTimer = 0;
    control->yawDriftTimer = 9999;
    control->footPlantingEnabled = 1;
    control->walkVolumeGraceFrames = 30;
    control->movementInputActive = 0;
}

void SetShouldSleepFlag(int32_t mode) {
    mode = ((uint8_t)(mode));
    if (!mode) {
        g_pControlPadController->flags &= 0xfeffU;
        g_playerControlInitializationFlags &= ~0x100U;
    } else if (mode == 1) {
        g_pControlPadController->flags |= 0x100U;
        g_playerControlInitializationFlags |= 0x100U;
    } else if (mode == 2) {
        g_playerSleepSchedule.flags = 0;
        g_pControlPadController->flags &= 0xff7fU;
        SetShouldSleepFlag(1);
    }
}

void CPCT_InitializeSleepSchedule(PlayerControlWork *control) {
    PlayerSleepSchedule *const schedule = control->sleepSchedule;
    schedule->promptStartMinutes = 1350;
    schedule->promptEndMinutes = ((int16_t)(schedule->promptStartMinutes + 10));
    schedule->transitionStartMinutes = 1380;
    schedule->transitionEndMinutes = ((int16_t)(schedule->transitionStartMinutes + 240));
    schedule->area = PLAYER_SLEEP_AREA;
    schedule->scene = 2;
    schedule->entry = 80;
    SetShouldSleepFlag(2);
}

void CPCT_InitializeSleepFlags(PlayerControlWork *control) {
    if (g_playerControlInitializationFlags & 0x100U)
        control->flags |= 0x100U;
    SetShouldSleepFlag(1);
}

Character *CPCT_Toggle(Character *character) {
    const MapControlData *const previous = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const old = previous->ryo;
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    control->ryo = character;
    CHAR_SetComponentActive(character, COMPONENT_CPCT, character ? 1 : 0);
    return old;
}

int32_t CPCT_QuantizeDirectionInput(int32_t value) {
    const int32_t angle = ((int32_t)((((float)(value)) / 32.0f) * 16384.0f));
    return ((int32_t)(SinFixed(angle) * 127.0f));
}

InputSlot *cpctRefreshInputFromPad(PlayerControlWork *control, PadCaptureEntry *pad) {
    InputSlot *input;
    uint16_t directions;
    uint16_t currentHeld;
    uint8_t trigger;
    uint16_t pressed;
    int32_t vertical;
    int32_t horizontal;
    int32_t stickX;
    int32_t stickY;
    control->previousInputYawLow = control->previousAutoRotateYawDelta;
    control->previousInputYawHigh = control->inputYawDelta8;
    input = PADC_GetInput(pad);
    directions = input->held & 0xf000U;
    switch (g_directionChordState) {
    case 0:
        if (directions == 0x4000U || directions == 0x8000U) {
            g_directionChordState = 1;
            g_directionChordMask = directions;
            directions &= 0x3fffU;
        }
        break;
    case 1:
        if (g_directionChordMask & 0x4000U) {
            if ((directions & 0x5000U) != 0x5000U && (directions & 0x6000U) != 0x6000U)
                directions = 0x4000U;
        } else if ((g_directionChordMask & 0x8000U) && (directions & 0x9000U) != 0x9000U && (directions & 0xa000U) != 0xa000U) {
            directions = 0x8000U;
        }
        g_directionChordState = 2;
        g_directionChordMask = 0;
        break;
    case 2:
        if (!directions)
            g_directionChordState = 0;
        break;
    }
    input->held = (input->held & 0x0fffU) | directions;
    if (g_pControlPadController->modeState) {
        switch (((uint16_t)(g_pControlPadController->currentMode))) {
        case 1:
        case 2:
        case 4:
            g_filteredPlayerInput = *input;
            if (control->controlGate >= 0 && (CAME_IsCameraMoveActive() || UI_ProcessMessageBox(3) >= 0)) {
                const uint16_t mask = control->tatehizaState ? 0x204U : 4U;
                g_filteredPlayerInput.held &= mask;
                g_filteredPlayerInput.previousHeld &= mask;
                g_filteredPlayerInput.pressedPriority &= mask;
                g_filteredPlayerInput.repeatedPresses &= mask;
            } else {
                g_filteredPlayerInput.repeatedPresses = 0;
                g_filteredPlayerInput.pressedPriority = 0;
                g_filteredPlayerInput.previousHeld = 0;
                g_filteredPlayerInput.held = 0;
            }
            g_filteredPlayerInput.triggers[1] = 0;
            input = &g_filteredPlayerInput;
            break;
        case 3:
            g_filteredPlayerInput.previousHeld &= g_filteredPlayerInput.held;
            g_filteredPlayerInput.held &= 0x1040U;
            g_filteredPlayerInput.repeatedPresses = 0;
            g_filteredPlayerInput.pressedPriority = 0;
            g_filteredPlayerInput.triggers[0] = 0;
            input = &g_filteredPlayerInput;
            break;
        default:
            g_filteredPlayerInput = *input;
            return input;
        }
    } else {
        g_filteredPlayerInput = *input;
    }
    if (((int32_t)(control->ticks)) <= 0) {
        input->held &= 0xf9f9U;
        input->previousHeld &= 0xf9f9U;
        input->pressedPriority &= 0xf9f9U;
        input->repeatedPresses &= 0xf9f9U;
    }
    currentHeld = input->held;
    pressed = input->pressedPriority;
    trigger = input->triggers[1];
    if (currentHeld & 0x1000U)
        control->committedTurnAccumYaw = -32;
    else if (currentHeld & 0x2000U)
        control->committedTurnAccumYaw = 32;
    else
        control->committedTurnAccumYaw = 0;
    if (currentHeld & 0x4000U)
        control->yawOffset = -32;
    else if (currentHeld & 0x8000U)
        control->yawOffset = 32;
    else
        control->yawOffset = 0;
    vertical = CPCT_QuantizeDirectionInput(control->committedTurnAccumYaw);
    horizontal = CPCT_QuantizeDirectionInput(control->yawOffset);
    stickX = ((int8_t)(input->leftStickX)) - 128;
    stickY = ((int8_t)(input->leftStickY)) - 128;
    switch (g_playerLookRunSwapMode) {
    case 0:
        control->flags &= 0xfdffU;
        control->previousAutoRotateYawDelta = ((uint8_t)(horizontal));
        control->inputYawDelta8 = ((uint8_t)(vertical));
        control->cameraStickX = ((int8_t)(stickX));
        control->cameraStickY = ((int8_t)(stickY));
        break;
    case 1:
        control->flags |= 0x200U;
        control->previousAutoRotateYawDelta = ((uint8_t)(stickX));
        control->inputYawDelta8 = ((uint8_t)(stickY));
        control->cameraStickX = ((int8_t)(horizontal));
        control->cameraStickY = ((int8_t)(vertical));
        break;
    }
    control->wasRunning = control->isRunning;
    control->isRunning = control->numActiveFrames;
    control->numActiveFrames = trigger;
    if (control->flags & 4U) {
        if (control->controlMode == 2) {
            control->numActiveFrames = control->numActiveFrames || (g_playerMovementState != 0 && g_playerMovementState != 2) ? 0xffU : 0;
        } else {
            control->numActiveFrames = control->numActiveFrames || control->previousAutoRotateYawDelta || control->inputYawDelta8 ? 0xffU : 0;
        }
    } else if (control->flags & 2U) {
        control->numActiveFrames = control->numActiveFrames < 0xbf ? control->numActiveFrames : 0xbf;
    }
    control->pressedPriority = pressed;
    control->heldInput = currentHeld;
    control->inputSource = input;
    return input;
}

void CPCT_ClearInputState() {
    InputSlot *primary;
    InputSlot *const input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
    if (!input)
        return;
    input->repeatedPresses = 0;
    input->pressedPriority = 0;
    input->previousHeld = 0;
    input->held = 0;
    input->rightStickY = 0;
    input->rightStickX = 0;
    input->leftStickY = 0;
    input->leftStickX = 0;
    input->triggers[1] = 0;
    input->triggers[0] = 0;
    primary = &(g_inputState.slots[0]);
    primary->repeatedPresses = 0;
    primary->pressedPriority = 0;
    primary->previousHeld = 0;
    primary->held = 0;
    primary->rightStickY = 0;
    primary->rightStickX = 0;
    primary->leftStickY = 0;
    primary->leftStickX = 0;
    primary->triggers[1] = 0;
    primary->triggers[0] = 0;
}

void cpctSetLastOperand(uint32_t identifier) {
    g_cpctLastOperand = identifier;
}

void cpctEnableOperand() {
    g_cpctOperandEnabled = 1;
}

void cpctDisableOperand() {
    g_cpctOperandEnabled = 0;
}

void ryoSetStateFlags(int32_t flags) {
    g_pControlPadController->stateFlags = ((uint8_t)(flags));
}

void ryoSetScriptState(int32_t state) {
    g_pControlPadController->scriptState = ((uint8_t)(state));
}

void ryoSetContextActionsEnabled(int32_t enabled) {
    uint8_t mode;
    PlayerControlWork *const control = g_pControlPadController;
    mode = ((uint8_t)(enabled));
    if (!mode)
        control->flags &= 0xfbffU;
    else if (mode == 1)
        control->flags |= 0x400U;
}

void CPCT_SetFootPlantingEnabled(Character *character, int32_t enabled) {
    MotionInformationPrefix *motion;
    PlayerControlWork *const control = ((PlayerControlWork *)(GetHeapMemoryForMODL(character, COMPONENT_CPCT)));
    if (control) {
        control->footPlantingEnabled = enabled != 0;
        if (enabled && (motion = MOTN_getMOTM(character)) != nullptr)
            motion->footPlantingCallback = MOTN_FootPlantingCallback;
    }
}

int32_t CPCT_ControlRequestedRuntimeObject(int32_t mode) {
    if (mode == 1) {
        if (!g_cpctInputUpdatePending && g_cpctLastOperand && ((uint8_t)(cpctGetOperandEnabled()))) {
            RequestScenRuntimeObject(g_cpctLastOperand, -1);
            g_cpctRequestedOperandPreviousLock = SetScenRuntimeObjectExecutionLock(g_cpctLastOperand, 1);
            g_cpctInputUpdatePending = 1;
            return 1;
        }
    } else if (mode == 2) {
        if (g_cpctInputUpdatePending && SCEN_IsActiveRuntimeObjectReady()) {
            ResetScenScriptRuntimeState();
            SetScenRuntimeObjectExecutionLock(g_cpctLastOperand, g_cpctRequestedOperandPreviousLock);
            g_cpctInputUpdatePending = 0;
        }
    } else if (mode == 3) {
        if (!g_cpctInputUpdatePending && g_cpctLastOperand && ((uint8_t)(cpctGetOperandEnabled())))
            return 1;
    } else {
        g_cpctInputUpdatePending = 0;
        g_cpctLastOperand = 0;
        g_cpctOperandEnabled = 1;
    }
    return 0;
}

int32_t CPCT_ControlScheduledRuntimeObject(int32_t mode, int32_t index) {
    if (mode == 1) {
        g_cpctScheduledOperand = (kPlayerScheduledScenarioNames[index]);
        if (!g_cpctScheduledOperandActive && ((uint8_t)(cpctGetScheduledOperandEnabled()))) {
            RequestScenRuntimeObject(g_cpctScheduledOperand, -1);
            g_cpctScheduledOperandPreviousLock = SetScenRuntimeObjectExecutionLock(g_cpctScheduledOperand, 1);
            g_cpctScheduledOperandActive = 1;
            return 1;
        }
    } else if (mode == 2) {
        if (g_cpctScheduledOperandActive && g_cpctScheduledOperand && SCEN_IsActiveRuntimeObjectReady()) {
            ResetScenScriptRuntimeState();
            SetScenRuntimeObjectExecutionLock(g_cpctScheduledOperand, g_cpctScheduledOperandPreviousLock);
            g_cpctScheduledOperandActive = 0;
        }
    } else if (mode == 3) {
        if (!g_cpctScheduledOperandActive && ((uint8_t)(cpctGetScheduledOperandEnabled())))
            return 1;
    } else {
        g_cpctScheduledOperandActive = 0;
        g_cpctScheduledOperand = 0;
        g_cpctScheduledOperandEnabled = 1;
    }
    return 0;
}

#if SHENMUE_IS_DEMO
void CPCT_SetScheduledOperandEnabled() {
    g_cpctScheduledOperandEnabled = 1;
}
#endif

#if SHENMUE_IS_DEMO
void CPCT_ClearScheduledOperandEnabled() {
    g_cpctScheduledOperandEnabled = 0;
}
#endif

#if SHENMUE_IS_DEMO
int8_t CPCT_GetScheduledOperandEnabled() {
    return (int8_t)g_cpctScheduledOperandEnabled;
}
#endif

void CPCT_ClearCameraHeightFlag() {
    const uint32_t flags = GetPlayerSimpleStat(1);
    SetPlayerSimpleStat(1, flags & ~1U);
}

int32_t CPCT_CanApplyDeferredTranslation(MotionInformationPrefix *motion) {
    return motion->pendingAnimationId ? 0 : 1;
}

void navSynchronizeRootPosition(Character *character, MotionInformationPrefix *motion) {
    Vector3 position;
    float height;
    CHAR_SetWorldYaw(character, MOTI_GetExtractedYaw(motion));

    
    CHAR_GetLocalPosition(character, &position);
    height = position.y;
    MOTI_GetCurrentRootPosition(motion, &position);
    position.y = height;
    CHAR_SetWorldPosition(character, &position);
}

float g_ryoLeftFootGroundHeight = 0.0f;
float g_ryoRightFootGroundHeight = 0.0f;
float g_ryoLeftFootHeightAdjustment = 0.0f;
float g_ryoRightFootHeightAdjustment = 0.0f;

int32_t CPCT_IsFootPlantingEnabled(Character *character) {
    const PlayerControlWork *control;
    if (character && ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo == character &&
        (control = ((const PlayerControlWork *)(GetHeapMemoryForMODL(character, COMPONENT_CPCT)))) != nullptr)
        return ((int8_t)(control->footPlantingEnabled));
    return 0;
}

int32_t MOTN_IsFootPlantingExcludedAnimation(MotionInformationPrefix *motion) {
    const int32_t animation = MOTI_GetCurrentAnimationId(motion);
    return animation == 710 || animation == 711 || animation == 715 || animation == 761 || animation == 1334 || animation == 1335;
}

void MOTN_FootPlantingCallback(MotionInformationPrefix *motion) {
    MotionNodeRuntime *activeLeft;
    MotionNodeRuntime *activeRight;
    MotionNodeRuntime *left;
    MotionNodeRuntime *right;
    Vector3 leftTarget;
    Vector3 rightTarget;
    int8_t mode;
    bool blended;
    float reference;
    float step;
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!CPCT_IsFootPlantingEnabled(ryo) || CCOW_CheckStateFlags(ryo, 0x80) || ((int8_t)(VFMA_GetFightState())) == 1 ||
        MOTN_IsFootPlantingExcludedAnimation(motion) || CCOW_IsPositionChanged(ryo)) {
        Vector3 position;
        
        CHAR_GetLocalPosition(ryo, &position);
        g_ryoRightFootGroundHeight = position.y;
        g_ryoLeftFootGroundHeight = position.y;
        g_ryoRightFootHeightAdjustment = 0.0f;
        g_ryoLeftFootHeightAdjustment = 0.0f;
        return;
    }

    mode = motion->interpolationMode;
    blended = mode >= 1 && mode <= 9;
    if (blended) {
        float amount;
        float inverse;
        MotionNodeRuntime *const target = mode == 4 ? motion->transitionNodes : motion->blendTargetNodes;
        activeLeft = MOTN_FindNode(26, motion->cachedNodes);
        if (!activeLeft)
            return;
        left = MOTN_FindNode(26, target);
        if (!left)
            return;
        activeRight = MOTN_FindNode(33, motion->cachedNodes);
        if (!activeRight)
            return;
        right = MOTN_FindNode(33, target);
        if (!right)
            return;
        amount = left->interpolationAmount;
        inverse = 1.0f - amount;
        leftTarget.x = left->effectorPosition.x * inverse;
        leftTarget.x = __builtin_fmaf(amount, activeLeft->effectorPosition.x, leftTarget.x);
        leftTarget.y = left->effectorPosition.y * inverse;
        leftTarget.y = __builtin_fmaf(amount, activeLeft->effectorPosition.y, leftTarget.y);
        leftTarget.z = left->effectorPosition.z * inverse;
        leftTarget.z = __builtin_fmaf(amount, activeLeft->effectorPosition.z, leftTarget.z);
        amount = right->interpolationAmount;
        inverse = 1.0f - amount;
        rightTarget.x = right->effectorPosition.x * inverse;
        rightTarget.x = __builtin_fmaf(amount, activeRight->effectorPosition.x, rightTarget.x);
        rightTarget.y = right->effectorPosition.y * inverse;
        rightTarget.y = __builtin_fmaf(amount, activeRight->effectorPosition.y, rightTarget.y);
        rightTarget.z = right->effectorPosition.z * inverse;
        rightTarget.z = __builtin_fmaf(amount, activeRight->effectorPosition.z, rightTarget.z);
    } else {
        left = MOTN_FindNode(26, motion->cachedNodes);
        if (!left)
            return;
        right = MOTN_FindNode(33, motion->cachedNodes);
        if (!right)
            return;
        leftTarget = left->effectorPosition;
        rightTarget = right->effectorPosition;
    }
    FindHighestPointBelow100ForIKMotion(&leftTarget, 0.06f, 0.06f, &g_ryoLeftFootGroundHeight);
    reference = g_ryoLeftFootGroundHeight + 0.12f;
    step = 0.04f;
    if (reference > leftTarget.y && 0.29999998f > reference - leftTarget.y) {
        const float difference = reference - leftTarget.y;
        g_ryoLeftFootHeightAdjustment += step;
        if (g_ryoLeftFootHeightAdjustment > difference)
            g_ryoLeftFootHeightAdjustment = difference;
        leftTarget.y += g_ryoLeftFootHeightAdjustment;
    } else if (g_ryoLeftFootHeightAdjustment > 0.0f && leftTarget.y > reference && reference - leftTarget.y > -0.29999998f) {
        const float difference = reference - leftTarget.y;
        g_ryoLeftFootHeightAdjustment -= step;
        if (difference > g_ryoLeftFootHeightAdjustment)
            g_ryoLeftFootHeightAdjustment = difference;
        leftTarget.y += difference;
    } else {
        g_ryoLeftFootHeightAdjustment = 0.0f;
    }
    FindHighestPointBelow100ForIKMotion(&rightTarget, 0.06f, 0.06f, &g_ryoRightFootGroundHeight);
    reference = g_ryoRightFootGroundHeight + 0.12f;
    if (reference > rightTarget.y && 0.29999998f > reference - rightTarget.y) {
        const float difference = reference - rightTarget.y;
        g_ryoRightFootHeightAdjustment += step;
        if (g_ryoRightFootHeightAdjustment > difference)
            g_ryoRightFootHeightAdjustment = difference;
        rightTarget.y += g_ryoRightFootHeightAdjustment;
    } else if (g_ryoRightFootHeightAdjustment > 0.0f && rightTarget.y > reference && reference - rightTarget.y > -0.29999998f) {
        const float difference = reference - rightTarget.y;
        g_ryoRightFootHeightAdjustment -= step;
        if (difference > g_ryoRightFootHeightAdjustment)
            g_ryoRightFootHeightAdjustment = difference;
        rightTarget.y += g_ryoRightFootHeightAdjustment;
    } else {
        g_ryoRightFootHeightAdjustment = 0.0f;
    }
    if (blended) {
        activeLeft->effectorPosition.y = leftTarget.y;
        left->effectorPosition.y = leftTarget.y;
        activeRight->effectorPosition.y = rightTarget.y;
    } else {
        left->effectorPosition.y = leftTarget.y;
    }
    right->effectorPosition.y = rightTarget.y;
}

void CPCT_SetMotionMetadataAnimation(Character * unused, int32_t index, uint32_t animation) {
    ((PlayerMotionMetadata *)(((SHEN_BYTE *)(g_pControlPadController->motionMetadata)) + ((int16_t)(index * 12))))->animationId = animation;
}

uint32_t cpctGetMotionAnimation(int32_t index) {
    const int16_t offset = ((int16_t)(index * sizeof(PlayerMotionMetadata)));
    return ((const PlayerMotionMetadata *)(((const SHEN_BYTE *)(g_pControlPadController->motionMetadata)) + offset))->animationId;
}

void ryoSetInitialControl(Character *character, PlayerControlWork *control) {
    CPCT_InitializeSleepFlags(control);
    navSetMovementEnabled(1);
    CPCT_ControlRequestedRuntimeObject(0);
    CPCT_ControlScheduledRuntimeObject(0, -1);
    CPCT_InitializeNavigation(character);
    CPCT_ClearCameraHeightFlag();
    CPCT_ClearInputState();
}

void CPCT_Allocate(Character *character) {
    PlayerControlWork *const control =
        ((PlayerControlWork *)(AllocateHeapMemoryMODL(character, COMPONENT_CPCT, sizeof(PlayerControlWork), CPCT_Callback)));
    g_pControlPadController = ((PlayerControlWork *)(GetHeapMemoryForMODL(character, COMPONENT_CPCT)));
    navBindPlayerCharacter(character);
    CPCT_Toggle(character);
    cpctSetDefaultIdle(control);
    if (g_playerControlInitializeSleepSchedule) {
        CPCT_InitializeSleepSchedule(control);
        g_playerControlInitializeSleepSchedule = 0;
    }
    ryoSetInitialControl(character, control);
}

void CPCT_BeginSleepFade() {
    const ColourBlendPair fade = {{0, 0, 0, 0}, {255, 0, 0, 0}, 60};
    const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    RegisterFadeForTask(map->filmTask, &fade);
    sondExecuteAICACommand(0xaa0, 1, 60);
    sondExecuteAICACommand(0xaa0, 2, 60);
}

void CPCT_UpdateSleepSchedule(Character * unused, PlayerControlWork *control) {
    PlayerSleepSchedule *const schedule = control->sleepSchedule;
    if (!(control->flags & 0x100U) || (schedule->flags & 2U))
        return;
    if (!(schedule->flags & 1U) && control->controlGate >= 0) {
        int16_t minutes;
        int16_t hours = ((int8_t)(g_currentDateTime.hours));
        if (hours <= 4)
            hours += 24;
        minutes = ((int16_t)(hours * 60 + ((int8_t)(g_currentDateTime.minutes))));
        if (!(schedule->flags & 4U) && schedule->promptStartMinutes <= minutes && minutes <= schedule->promptEndMinutes) {
            schedule->flags |= 4U;
            CPCT_ControlScheduledRuntimeObject(1, 0);
        }
        if (!(schedule->flags & 8U)) {
            if (schedule->transitionStartMinutes <= minutes && minutes <= schedule->transitionEndMinutes) {
                schedule->flags |= 8U;
                CPCT_ControlScheduledRuntimeObject(1, 1);
            }
            return;
        }
        if (SCEN_IsActiveRuntimeObjectReady()) {
            ryoBlockControl();
            schedule->flags |= 1U;
            CPCT_BeginSleepFade();
        }
    } else if (schedule->flags & 1U) {
        const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        if (!FILM_IsColourFadeActive(map->filmTask)) {
            LoadGameModule(Map, schedule->scene, (schedule->area), schedule->entry);
            schedule->flags &= 0xfeU;
            schedule->flags |= 2U;
        }
    }
}

uint8_t g_playerMovementReleaseFrames = 0;
uint8_t g_playerTriggerReleaseFrames = 0;
int32_t g_playerDiagonalWalkStartsEnabled = 0;

int32_t CPCT_TestRequestedObjectClearance(Character *candidate, int32_t parameter) {
    Vector3 playerPosition;
    Vector3 candidatePosition;
    float x;
    float z;
    float square;
    if (!MOTM_HasComponent(candidate) || candidate == *((Character **)(parameter)))
        return 1;

    CHAR_GetPosition(*((Character **)(parameter)), &playerPosition);
    CHAR_GetPosition(candidate, &candidatePosition);
    x = playerPosition.x - candidatePosition.x;
    z = playerPosition.z - candidatePosition.z;
    square = __builtin_fmaf(x, x, z * z);
    if (1.0f > square)
        return 0;
    return 1;
}

void CPCT_ProcessRequestedFlag(Character *character, PlayerControlWork *control) {
    if (!(control->flags & 0x40U))
        return;
    control->flags &= ~0x40U;
    if (CPCT_IsRequestedObjectClear(character))
        CPCT_ControlRequestedRuntimeObject(1);
}

int32_t CPCT_GetInputFacingYaw(PlayerControlWork *control, int32_t baseYaw) {
    const float x = ((float)(((int8_t)(control->inputYawDelta8))));
    const float z = ((float)(-((int8_t)(control->previousAutoRotateYawDelta))));
    return ((int16_t)(ArcTan2Fixed(x, z) + ((uint32_t)(baseYaw)) + 0x4000U));
}

int32_t CPCT_UpdateInputFacing(Character *character, PlayerControlWork *control) {
    int32_t cameraYaw;
    int32_t viewDifference;
    int32_t cameraDifference;
    int32_t desired;
    int32_t difference;
    int32_t magnitude;
    int32_t yaw;
    MotionInformationPrefix *motion;
    yaw = charaGetWorldYaw(character);
    motion = g_playerMotion;
    if (control->previousInputYawLow != control->previousAutoRotateYawDelta || control->previousInputYawHigh != control->inputYawDelta8) {
        control->cameraAccumulatedYaw = ReturnCurrentFixed16Angle();
        control->previousInputYawLow = control->previousAutoRotateYawDelta;
        control->previousInputYawHigh = control->inputYawDelta8;
    }
    cameraYaw = ReturnCurrentFixed16Angle();
    viewDifference = ((int16_t)(((uint32_t)(yaw)) + ((uint32_t)(cameraYaw))));
    cameraDifference = ((int16_t)(((uint32_t)(cameraYaw)) - control->cameraAccumulatedYaw));
    if ((viewDifference < 0 ? -viewDifference : viewDifference) < 0x4000 && (cameraDifference < 0 ? -cameraDifference : cameraDifference) < 0x4000)
        control->cameraAccumulatedYaw = ((int16_t)(control->cameraAccumulatedYaw + (cameraDifference >> 3)));
    desired = CPCT_GetInputFacingYaw(control, -control->cameraAccumulatedYaw);
    if (desired != yaw) {
        difference = ((int16_t)(((uint32_t)(desired)) - ((uint32_t)(yaw))));
        magnitude = ((uint16_t)(difference < 0 ? -difference : difference));
        if (magnitude > 0x7000) {
            if (!(control->flags & 1U))
                ProcessRequestedAnimation(motion, control, difference > 0 ? 0x11 : 0x12);
            else
                ProcessRequestedAnimation(motion, control, 0x1c);
        } else {
            yaw = ((int16_t)(yaw + (difference >> 3)));
            CHAR_SetWorldYaw(character, yaw);
        }
        return 1;
    }
    return 0;
}

int32_t CPCT_IsLeftFootLeading(const Vector3 *position, const Vector3 *left, const Vector3 *right, int32_t yaw) {
    Vector3 transformedLeft;
    Vector3 transformedRight;
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(-yaw);
    Matrix4x4_preTranslate(-position->x, -position->y, -position->z);

    Matrix4x4_Transform(&(*left), &(transformedLeft));
    Matrix4x4_Transform(&(*right), &(transformedRight));
    Matrix4x4_Pop(1);
    return transformedLeft.z - transformedRight.z > 0.0f ? 1 : 0;
}

void CPCT_RequestMovementStop(Character *character, PlayerControlWork *control, int32_t mode) {
    Vector3 left;
    Vector3 right;
    Vector3 position;
    int32_t leading;
    MotionInformationPrefix *const motion = g_playerMotion;

    MOTM_GetWorldNodePosition(character, 27, &left);
    MOTM_GetWorldNodePosition(character, 34, &right);
    CHAR_GetPosition(character, &position);
    leading = CPCT_IsLeftFootLeading(&position, &left, &right, MOTI_GetExtractedYaw(motion));
    switch (mode) {
    case 1:
        ProcessRequestedAnimation(motion, control, 0);
        break;
    case 5:
    case 6:
        ProcessRequestedAnimation(motion, control, mode == 6 ? 8 : 19);
        MOTI_SetFlags(motion, leading ? control->motionMetadata[8].flags ^ 0x80U : control->motionMetadata[8].flags);
        break;
    }
}

void CPCT_ClearMovementAndStop(Character *character, PlayerControlWork *control) {
    control->flags &= ~9U;
    CPCT_RequestMovementStop(character, control, 1);
}

int32_t CPCT_SelectRunStart(int32_t difference) {
    return ((int32_t)((((uint32_t)difference + 0x1000U) >> 13) & 7U)) + 20;
}

void CPCT_RequestMovementStart(Character * unused, PlayerControlWork *control, int32_t mode) {
    int32_t difference;
    int32_t index;
    int16_t offset;
    int32_t animation;
    control->cameraAccumulatedYaw = ReturnCurrentFixed16Angle();
    control->desiredFacingYaw = CPCT_GetInputFacingYaw(control, -control->cameraAccumulatedYaw);
    {
MotionInformationPrefix *const motion = g_playerMotion;
    difference = ((int16_t)(control->desiredFacingYaw - MOTI_GetExtractedYaw(motion)));
    switch (mode) {
    case 1:
        index = kPlayerIdleDirectionAnimations[(((uint32_t)difference + 0x1000U) >> 13) & 7U];
        break;
    case 6:
        index = CPCT_SelectWalkStart(&difference);
        break;
    case 5:
        index = CPCT_SelectRunStart(difference);
        break;
    default:
        index = 0;
        break;
    }
    offset = ((int16_t)(index * sizeof(PlayerMotionMetadata)));
    {
const PlayerMotionMetadata *const metadata = ((const PlayerMotionMetadata *)(((const SHEN_BYTE *)(control)) + 0x24 + offset));
    animation = ((int32_t)(metadata->animationId));
    switch (animation) {
    case 593:
    case 603:
    case 604:
    case 605:
    case 606:
    case 607:
    case 608:
    case 609:
    case 610:
        motion->endFrame = ((float)(MOTN_GetFrameCountFromAnimId(((uint16_t)(animation))) - 6));
    }
    MOTI_SetPlaybackRate(motion, metadata->playbackRate);
    MOTI_SetPendingAnimation(motion, ((uint16_t)(animation)));

}

}
}

void CPCT_UpdateIdleInput(Character *character, PlayerControlWork *control) {
    MotionInformationPrefix *const motion = g_playerMotion;
    if (!control->previousAutoRotateYawDelta && !control->inputYawDelta8) {
        if (MOTI_IsAnimationComplete(motion))
            ProcessRequestedAnimation(motion, control, 0);
    } else {
        CPCT_RequestMovementStart(character, control, control->flags & 1U ? 5 : 1);
        control->previousInputYawLow = control->previousAutoRotateYawDelta;
        control->previousInputYawHigh = control->inputYawDelta8;
    }
}

void CPCT_UpdateTurnAnimation(Character *character, PlayerControlWork *control, int32_t mode, int32_t command) {
    int16_t yaw;
    int16_t turn;
    MotionInformationPrefix *const motion = g_playerMotion;
    yaw = ((int16_t)(charaGetWorldYaw(character)));
    if (mode == 1 && (control->previousAutoRotateYawDelta || control->inputYawDelta8) && !(MOTI_GetCameraPresetMetric(motion) < 2.0f)) {
        if (control->flags & 8U)
            CPCT_RequestMovementStart(character, control, 6);
        else if (control->flags & 1U)
            CPCT_RequestMovementStart(character, control, 5);
        return;
    }

    if (command >= 12 && command <= 18)
        turn = ((int16_t)((command - 11) * 0x2000));
    else
        turn = MOTI_IsAnimationComplete(motion) ? 0 : ((int16_t)(control->desiredFacingYaw - yaw));
    if (MOTI_IsAnimationComplete(motion)) {
        CHAR_SetWorldYaw(character, ((int16_t)(yaw + turn)));
        if (mode == 6 && (command != 15 || control->previousAutoRotateYawDelta || control->inputYawDelta8))
            CPCT_RequestMovementStop(character, control, 6);
        else
            ProcessRequestedAnimation(motion, control, 0);
    } else {
        const int16_t difference = ((int16_t)(control->desiredFacingYaw - yaw - turn));
        CHAR_SetWorldYaw(character, ((int16_t)(yaw + (difference >> 2))));
    }
}

void CPCT_UpdateStopAnimation(Character *character, PlayerControlWork *control) {
    MotionInformationPrefix *const motion = g_playerMotion;
    if (!MOTI_IsAnimationComplete(motion))
        return;
    CPCT_RequestMovementStop(character, control, 6);
    CHAR_SetWorldYaw(character, MOTI_GetExtractedYaw(motion));
}

void CPCT_UpdateMovementInput(Character *character, PlayerControlWork *control) {
    if (!control->previousAutoRotateYawDelta && !control->inputYawDelta8) {
        if (++g_playerMovementReleaseFrames > 4U) {
            g_playerMovementReleaseFrames = 0;
            CPCT_ClearMovementAndStop(character, control);
        }
    } else {
        g_playerMovementReleaseFrames = 0;
        CPCT_UpdateInputFacing(character, control);
    }
}

void CPCT_UpdateOtherAnimation(Character * unused, PlayerControlWork *control) {
    MotionInformationPrefix *const motion = g_playerMotion;
    if (MOTI_IsAnimationComplete(motion))
        ProcessRequestedAnimation(motion, control, 0);
}

void CPCT_UpdateMode0(Character *character, PlayerControlWork *control) {
    int32_t command;
    CPCT_ProcessRequestedFlag(character, control);
    if (g_playerMotion) {
        switch (MOTM_GetChannelState(character, 0, &command)) {
        case 1:
            CPCT_UpdateMovementIntensity(character, control);
            MOTI_SetInterpolationAmount(g_playerMotion, CPCT_UpdateSpeedBlend(g_playerMotion));
            if (command == 0) {
                CPCT_UpdateIdleInput(character, control);
                CPCT_RequestInteraction(character, control);
                break;
            }
            CPCT_UpdateTurnAnimation(character, control, 1, command);
            break;
        case 5:
        case 6:
            CPCT_UpdateMovementIntensity(character, control);
            MOTI_SetInterpolationAmount(g_playerMotion, CPCT_UpdateSpeedBlend(g_playerMotion));
            switch (command) {
            case 0:
                CPCT_UpdateMovementInput(character, control);
                CPCT_RequestInteraction(character, control);
                break;
            case 8:
            case 24:
            case 25:
                CPCT_UpdateStopAnimation(character, control);
                break;
            default:
                CPCT_UpdateTurnAnimation(character, control, 6, command);
                break;
            }
            break;
        case 7:
        default:
            CPCT_UpdateOtherAnimation(character, control);
            break;
        }
    } else
        CPCT_UpdateInputFacing(character, control);
}

void CPCT_PrepareFacingConstraintNullsub(const Vector3 * unused, int32_t unused1) {
}

int32_t CPCT_ResolveFacingConstraintNullsub(Character * unused, const Vector3 * unused1, int32_t unused2, int32_t unused3) {
    return 0;
}

void CPCT_UpdateTriggerIdle(Character * unused, PlayerControlWork *control) {
    MotionInformationPrefix *const motion = g_playerMotion;
    if (control->heldInput & 0x1000U) {
        ProcessRequestedAnimation(motion, control, 9);
        MOTI_SetInterpolationAmount(motion, 0.0f);
        control->flags |= 8U;
    }
}

void CPCT_UpdateTriggerMovement(Character *character, PlayerControlWork *control) {
    float current;
    if (!(control->heldInput & 0x1000U)) {
        if (++g_playerTriggerReleaseFrames > 4) {
            g_playerTriggerReleaseFrames = 0;
            CPCT_ClearMovementAndStop(character, control);
        }
        return;
    }
    {
MotionInformationPrefix *const motion = g_playerMotion;
    current = MOTI_GetInterpolationAmount(motion);
    if ((control->heldInput & 0x40U) && current < 1.0f) {
        MOTI_SetInterpolationAmount(motion, current + (1.0f - current) / 4.0f);
        control->flags &= ~8U;
        control->flags |= 1U;
    } else if ((control->heldInput & 0x1000U) && current > 0.0f) {
        MOTI_SetInterpolationAmount(motion, current + (0.0f - current) / 4.0f);
        control->flags &= ~1U;
        control->flags |= 8U;
    }
    g_playerTriggerReleaseFrames = 0;

}
}

void CPCT_UpdateManualCameraTarget(Character * unused, PlayerControlWork *control) {
    const Vector3 offset = {0.0f, 1.6f, -5.0f};
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(-control->retained1c8);
    Matrix4x4_RotateAroundX_Wrapper(-control->retained1c4);
    Matrix4x4_Transform(&(offset), &(control->retainedPosition));
    Matrix4x4_Pop(1);
    g_playerMotion->localTargets[2] = &control->retainedPosition;
}

void CPCT_UpdateManualFacing(Character *character, PlayerControlWork *control, InputSlot *input) {
    int32_t command;
    int32_t cameraYaw;
    Vector3 position;
    int16_t cameraBase;
    int32_t magnitude;
    MOTI_SetPlaybackRate(g_playerMotion, 1.0f);
    command = input->held & 0x4000U ? 3 : input->held & 0x8000U ? 7 : input->pressedPriority & 0x2000U ? 5 : 0;
    cameraYaw = 0;
    if (command == 3) {
        control->desiredFacingYaw = -0x444;
        cameraYaw = -0x2aaa;
    } else if (command == 7) {
        control->desiredFacingYaw = 0x444;
        cameraYaw = 0x2aaa;
    } else if (command == 5) {
        control->desiredFacingYaw = 0x8000;
        if (control->flags & 8U) {
            ProcessRequestedAnimation(g_playerMotion, control, 13);
            control->flags &= ~9U;
        } else if (control->flags & 1U) {
            ProcessRequestedAnimation(g_playerMotion, control, 24);
            control->flags &= ~9U;
        } else
            ProcessRequestedAnimation(g_playerMotion, control, 4);
    }
    control->retained1c4 += -control->retained1c4 / 8;
    control->retained1c8 += (cameraYaw - control->retained1c8) / 8;
    CPCT_UpdateManualCameraTarget(character, control);
    CAME_ManualPitchNullsub(-control->retained1c4);
    CAME_ManualYawNullsub(-control->retained1c8);
    if (control->desiredFacingYaw) {
        const int16_t difference = ((int16_t)(control->desiredFacingYaw));
        if (difference < 0x4000 && difference > -0x4000) {
            if (difference < 0) {
                control->desiredFacingYaw += 0x444;
                CHAR_SetWorldYaw(character, charaGetWorldYaw(character) + 0x444);
                if (control->desiredFacingYaw >= 0)
                    control->desiredFacingYaw = 0;
            } else {
                control->desiredFacingYaw -= 0x444;
                CHAR_SetWorldYaw(character, charaGetWorldYaw(character) - 0x444);
                if (control->desiredFacingYaw <= 0)
                    control->desiredFacingYaw = 0;
            }
        } else {
            MotionInformationPrefix *const motion = g_playerMotion;
            if (MOTI_IsAnimationComplete(motion)) {
                control->desiredFacingYaw = 0;
                CHAR_SetWorldYaw(character, charaGetWorldYaw(character) + 0x8000);
                ProcessRequestedAnimation(motion, control, 0);
            }
        }
    }
    if (!(control->flags & 9U) || !MAPCTRL_GetCameraResetAuxiliary())
        return;

    CHAR_GetPosition(character, &position);
    CPCT_PrepareFacingConstraintNullsub(&position, CCOW_GetFacingTargetNullsub(character));
    cameraBase = ((int16_t)(ReturnCurrentFixed16Angle() - 0x4000));
    {
const int16_t facing =
        ((int16_t)(CPCT_ResolveFacingConstraintNullsub(character, &position, control->retained1c8 - charaGetWorldYaw(character), cameraBase)));
    int16_t difference = ((int16_t)(charaGetWorldYaw(character) - facing - 0x4000));

    if (difference < 0)
        magnitude = -((int16_t)(charaGetWorldYaw(character) - facing - 0x4000));
    else
        magnitude = ((int16_t)(charaGetWorldYaw(character) - facing - 0x4000));
    if (magnitude > 0x38e2) {
        difference = ((int16_t)(ReturnCurrentFixed16Angle() - facing - 0x4000));
        if (difference < 0)
            magnitude = -((int16_t)(ReturnCurrentFixed16Angle() - facing - 0x4000));
        else
            magnitude = ((int16_t)(ReturnCurrentFixed16Angle() - facing - 0x4000));
        if (magnitude > 0x38e2)
            return;
    }
    CHAR_SetWorldYaw(character, -((int16_t)(facing + 0x4000)));

}
}

void CPCT_UpdateMode1(Character *character, PlayerControlWork *control, InputSlot *input) {
    int32_t command;
    int32_t mode;
    int16_t yaw;
    char diagnostic[104];
    char modeDiagnostic[100];
    diagnostic[0] = 0;
    sprintf(diagnostic, "<%x ", control->flags);
    if (!g_playerMotion)
        return;
    strcat(diagnostic, "glb ");

    mode = MOTM_GetChannelState(character, 0, &command);
    sprintf(modeDiagnostic, "%d ", mode);
    strcat(diagnostic, modeDiagnostic);
    yaw = ((int16_t)(control->desiredFacingYaw));
    if (yaw < 0x4000 && yaw > -0x4000) {
        strcat(diagnostic, "sw ");
        if (mode == 1) {
            strcat(diagnostic, "stand ");
            if (!command) {
                strcat(diagnostic, "CC_NON ");
                CPCT_UpdateTriggerIdle(character, control);
                CPCT_RequestInteraction(character, control);
            } else {
                MOTM_SetChannelState(character, 0, 0, 1);
                CPCT_UpdateTriggerIdle(character, control);
                CPCT_RequestInteraction(character, control);
                strcat(diagnostic, "TURN ");
            }
        } else if (mode == 5 || mode == 6) {
            if (mode == 6)
                strcat(diagnostic, "CA_WALK ");
            strcat(diagnostic, "CA_RUN ");
            if (!command) {
                strcat(diagnostic, "CC_NON ");
                CPCT_UpdateTriggerMovement(character, control);
                CPCT_RequestInteraction(character, control);
            } else {
                strcat(diagnostic, "default");
                if (MOTI_IsAnimationComplete(g_playerMotion))
                    CPCT_RequestMovementStop(character, control, 6);
            }
        }
    }
    CPCT_UpdateManualFacing(character, control, input);
}

bool ryoUpdateTatehizaStateAndControlLock(Character *character, PlayerControlWork *control, const InputSlot *input) {
    MotionInformationPrefix *const motion = g_playerMotion;
    switch (control->tatehizaState) {
    case 0:
        if ((g_pControlPadController->flags & 0x800U) || !(input->pressedPriority & 4U))
            return false;
        CHAR_SetWorldYaw(character, motion->extractedYaw);
        control->previousAutoRotateYawDelta = 0;
        control->inputYawDelta8 = 0;
        control->previousInputYawLow = 0;
        control->previousInputYawHigh = 0;
        control->wasRunning = 0;
        control->isRunning = 0;
        control->numActiveFrames = 0;
        control->yawOffset = 0;
        control->committedTurnAccumYaw = 0;
        g_playerMovementState = 0;
        g_inputStateHoldFrames = 0;
        MOTI_SetPlaybackRate(motion, 1.0f);
        MOTI_SetPendingAnimation(motion, 81);
        motion->blendMode = 1;
        motion->blendFrameCount = 10;
        motion->motionFlags |= 0x40U;
        control->tatehizaState = 2;
        return true;
    case 2:
        if (MOTI_IsAnimationComplete(motion)) {
            MOTI_SetPlaybackRate(motion, 1.0f);
            MOTI_SetPendingAnimation(motion, 80);
            motion->motionFlags &= ~0x40U;
            control->tatehizaState = 3;
        }
        return true;
    case 3:
        if ((input->held & 0xf204U) || control->numActiveFrames > 0) {
            MOTI_SetPlaybackRate(motion, 1.0f);
            MOTI_SetPendingAnimation(motion, 79);
            motion->motionFlags &= ~0x40U;
            control->tatehizaState = 4;
        }
        return true;
    case 4:
        if (!MOTI_IsAnimationComplete(motion))
            return true;
        ryoRequestYawRecalculation();
        motion->motionFlags |= 0x40U;
        control->tatehizaState = 0;
        return false;
    default:
        return false;
    }
}

void CPCT_SetWalkVolumeFlag(int32_t enabled) {
    if (!((uint8_t)(enabled)))
        g_pControlPadController->flags &= ~2U;
    else
        g_pControlPadController->flags |= 2U;
}

void CPCT_SetRunVolumeFlag(int32_t enabled) {
    if (enabled)
        g_pControlPadController->flags |= 4U;
    else
        g_pControlPadController->flags &= ~4U;
}

void CPCT_UpdateIdleTurnTimer(PlayerControlWork *control) {
    if (((int8_t)(control->idleTurnTimer)) < 99)
        ++control->idleTurnTimer;
    if ((control->idleTurnMode == 1 || control->idleTurnMode == 2) && ((int8_t)(control->idleTurnTimer)) > 9)
        control->idleTurnMode = 0;
}

int32_t g_cameraAccumulatedYawSample = 0;

void CPCT_PrepareMotionFlags(Character *character) {
    MotionInformationPrefix *const motion = g_playerMotion;
    if (!(motion->motionFlags & 0x40U))
        motion->motionFlags |= 0x40U;
    if ((motion->motionFlags & 8U) && !navHasActivePathTraversal())
        motion->motionFlags &= ~8U;
    if (motion->motionFlags & 0x20U)
        motion->motionFlags &= ~0x20U;
    if (!MOTM_IsActive(character))
        MOTM_SetActive(character, 1);
}

void CPCT_UpdateWalkVolume(Character *character) {
    Vector3 position;
    CHAR_GetPosition(character, &position);
    if (CheckIsPointIntersectWith(&position, nullptr, COLLISION_PROPERTY_WALK)) {
        CPCT_SetWalkVolumeFlag(1);
        CPCT_SetRunVolumeFlag(0);
    } else {
        CPCT_SetWalkVolumeFlag(0);
        CPCT_SetRunVolumeFlag(0);
    }
}

void ryoGetYaw_0(Character *character, PlayerControlWork *control) {
    int32_t yaw;
    const int32_t animation = GetPlayerAnimationState();
    int32_t mode;
    if (!ryoIsNavigationTransitionActive() && g_playerMovementState != 4 && ryoGetCurrentTurnMode() != 14 &&
        (g_playerMovementState != 0 || (animation != 2 && animation != 6 && animation != 3 && animation != 7))) {
        if (control->previousAutoRotateYawDelta || control->inputYawDelta8)
            mode = 0;
        else if (animation != 3 && animation != 7)
            mode = g_playerMotion->previousAnimationId == 0xffffU ? 3 : 2;
        else
            mode = 1;
    } else
        mode = 1;

    switch (mode) {
    case 0:
        yaw = CPCT_GetInputFacingYaw(control, -control->cameraAccumulatedYaw);
        break;
    case 1:
        yaw = g_cameraAccumulatedYawSample;
        break;
    case 2:
        yaw = ((int16_t)(g_playerMotion->extractedYaw));
        break;
    case 3:
        yaw = charaGetWorldYaw(character);
        break;
    case 4:
        yaw = ((int16_t)(charaGetWorldYaw(character) + ((int16_t)(control->retained1f4))));
        break;
    default:
        yaw = mode;
        break;
    }
    g_cameraAccumulatedYawSample = yaw;
    control->facingYaw = yaw;
}

void CPCT_UpdateNavigationCamera() {
    int32_t controlMode;
    int32_t targetMode;
    float distance = 0.79999995f;
    float rate;
    switch (GetPlayerAnimationState()) {
    case 2:
        controlMode = 0xe38;
        targetMode = controlMode;
        rate = 0.06f;
        break;
    case 6:
        controlMode = 0x888;
        targetMode = controlMode;
        distance = 1.1999999f;
        rate = 0.06999999f;
        break;
    case 0:
        switch (g_playerMovementState) {
        case 5:
        case 6:
        case 14:
        case 15:
        case 21:
        case 22:
            targetMode = 0;
            controlMode = 0;
            rate = 0.16f;
            break;
        default:
            targetMode = 0;
            controlMode = 0;
            rate = 0.06999999f;
            break;
        }
        break;
    case 10:
        controlMode = 0;
        targetMode = 0;
        if (MOTI_GetCurrentAnimationId(g_playerMotion) == 1071 || MOTI_GetCurrentAnimationId(g_playerMotion) == 1076)
            rate = 0.06999999f;
        else
            rate = 0.16f;
        break;
    default:
        targetMode = 0;
        controlMode = 0;
        rate = 0.06999999f;
        break;
    }
    if (g_playerDiagonalWalkStartsEnabled) {
        targetMode = 0;
        controlMode = 0;
    }
    CAME_SetFollowControlMode(controlMode);
    CAME_SetFollowTargetMode(targetMode);
    CAME_SetDistanceOffset(distance);
    CAME_SetFollowBlendRate(rate);
}

void UpdatePlayerPositionHistory(Character *character) {
    int32_t yaw;
    int16_t index;
    float distance;
    Vector3 position;
    CHAR_GetLocalPosition(character, &position);
    yaw = charaGetWorldYaw(character);
    index = ((int16_t)(g_playerHistoryCursor));
    distance = CalculateDistanceSquaredBetweenPoints(&position, &g_playerPositionHistory[index]);
    if (!(distance > 0.01f) && (((uint32_t)(yaw)) & 0xc000U) == (((uint32_t)(g_playerYawHistory[g_playerHistoryCursor])) & 0xc000U))
        return;
    g_playerHistoryCursor = ((int32_t)(((uint32_t)(g_playerHistoryCursor)) + 1U));
    if (g_playerHistoryCursor == 32)
        g_playerHistoryCursor = 0;
    g_playerPositionHistory[((int16_t)(g_playerHistoryCursor))] = position;
    g_playerYawHistory[g_playerHistoryCursor] = yaw;
}

int32_t CPCT_CanRecomputeNavigationYaw(PlayerControlWork *control) {
    const int32_t animation = GetPlayerAnimationState();
    if (animation == 1 || animation == 2 || animation == 3 || animation == 5 || animation == 6 || animation == 7)
        return (control->heldInput & 0xe000U) == 0;
    return 0;
}

void ryoUpdateControllerInputPhase2(Character * unused, PlayerControlWork *control) {
    if (!control->turnAngleAdjustment && control->enableNavYawRecompute) {
        if (((int16_t)(control->yawDriftTimer)) <= 30 && CPCT_CanRecomputeNavigationYaw(control)) {
            const float radius = CCOW_GetRadialExtent(g_playerCharacter);
            const float distance = navProbeDesiredYaw(control->desiredYaw, control->navProbeYaw, radius);
            if (!(1.3f > distance) && !(navGetLastProbeDistance() > distance)) {
                control->desiredYaw = control->navProbeYaw;
                control->facingYaw = control->navProbeYaw;
            }
            if (((int16_t)(control->yawDriftTimer)) >= 10) {
                const int16_t difference = ((int16_t)(control->desiredYaw - control->navProbeYaw));
                if (difference > 182)
                    control->navProbeYaw += 182;
                else if (difference < -182)
                    control->navProbeYaw -= 182;
                else
                    control->navProbeYaw = control->desiredYaw;
            }
        } else
            control->navProbeYaw = control->navProbeYawLastStable;
        control->yawBlendBackTimer = 0;
        if (((int16_t)(control->yawDriftTimer)) < 9999)
            ++control->yawDriftTimer;
    } else {
        if (((int16_t)(control->yawBlendBackTimer)) >= 10) {
            const int16_t difference = ((int16_t)(control->desiredYaw - control->navProbeYaw));
            if (difference > 182)
                control->navProbeYaw += 182;
            else if (difference < -182)
                control->navProbeYaw -= 182;
            else
                control->navProbeYaw = control->desiredYaw;
        }
        control->yawDriftTimer = 0;
        if (((int16_t)(control->yawBlendBackTimer)) < 9999)
            ++control->yawBlendBackTimer;
    }
}

int32_t CPCT_GetRootFacingDifference() {
    const int32_t yaw = charaGetWorldYaw(g_playerCharacter);
    return ((int16_t)(MOTI_GetExtractedYaw(g_playerMotion) - yaw - 0xf7));
}

int32_t CPCT_GetTurnAccumulationLimit(int32_t side) {
    const int32_t base = CPCT_GetRootFacingDifference();
    return base + (side == 0 ? 0x9f49 : -0x9f49);
}

int32_t CPCT_GetLookTurnLimit(int32_t side) {
    const int32_t base = CPCT_GetRootFacingDifference();
    return base + (side == 0 ? 0x2aaa : -0x2aaa);
}

void CPCT_PublishLookTurn(PlayerControlWork *control) {
    const int32_t yaw = control->retained1f4;
    const int32_t upper = CPCT_GetLookTurnLimit(0);
    const int32_t lower = CPCT_GetLookTurnLimit(1);
    g_playerMotion->headLookAngleCommand = 0x800;
    if (yaw >= upper)
        CAME_SetTurnYawOffset(-upper);
    else if (yaw <= lower)
        CAME_SetTurnYawOffset(-lower);
    else
        CAME_SetTurnYawOffset(-yaw);
}

int32_t cpctGetFlagSetActive() {
    return 0;
}

bool cpctUpdateFacingFromNavAndYawDelta(PlayerControlWork *control, int32_t unused) {
    Vector3 position;
    bool compareBoth;
    bool probeClear;
    int32_t resolved;
    int32_t second;
    int32_t facing;
    int32_t animation;
    int32_t candidate;
    int32_t alternate;
    int32_t delta;
    bool found;
    int32_t zero;
    int32_t threshold;
    zero = 0;
    compareBoth = zero;
    probeClear = cpctValidateAndSetYawDeltaFromEntityPosition(control);
    facing = charaGetWorldYaw(g_playerCharacter);
    CHAR_GetPosition(g_playerCharacter, &position);
    threshold = 0x71c;
    if (compareBoth) {
        if (g_playerMovementState == 5 || g_playerMovementState == 6 || g_playerMovementState == 14 || g_playerMovementState == 15 ||
            g_playerMovementState == 21 || g_playerMovementState == 22) {
            candidate = g_pControlPadController->desiredYaw;
        } else {
            threshold = 0x31c7;
            if (probeClear && (control->heldInput & 0xf000U) != 0x2000U)
                candidate = g_pControlPadController->desiredYaw;
            else
                candidate = g_pControlPadController->facingYaw;
        }
    } else {
        animation = GetPlayerAnimationState();
        if (animation == 6 || animation == 2 || animation == 3) {
            candidate = g_pControlPadController->desiredYaw;
            alternate = g_pControlPadController->facingYaw;
            compareBoth = 1;
        } else {
            candidate = g_pControlPadController->facingYaw;
        }
    }
    resolved = candidate;
    found = navFindNarrowLegalFacing(&position, ((int16_t)(candidate - 0x8000)), &resolved);
    if (compareBoth && found) {
        second = ((int16_t)(alternate - candidate));
        if (second > 0x4000)
            alternate = ((int16_t)(candidate + 0x4000));
        else if (second < -0x4000)
            alternate = ((int16_t)(candidate - 0x4000));
        found = navFindNarrowLegalFacing(&position, ((int16_t)(alternate - 0x8000)), &second);
    }
    if (found) {
        delta = ((int16_t)(resolved - facing - 0x8000));
        if (!probeClear && cpctGetFlagSetActive() && (delta < 0 ? -delta : delta) > threshold && (control->heldInput & 0xf000U) != 0x2000U)
            found = zero;
    } else {
        delta = zero;
    }
    if (!found && g_playerMovementState != 5 && g_playerMovementState != 6 && g_playerMovementState != 14 && g_playerMovementState != 22 &&
        GetPlayerAnimationState() != 10 && navGetPathState() != 1 && (!navGetTurnConstraintActive() || !navGetSpeedConstraintActive())) {
        if ((!g_playerDiagonalWalkStartsEnabled &&
             (((int8_t)(control->inputYawDelta8)) < 0 || (((int8_t)(control->inputYawDelta8)) <= 0 && control->numActiveFrames))) ||
            (g_playerDiagonalWalkStartsEnabled &&
             (((int8_t)(control->inputYawDelta8)) > 0 || (((int8_t)(control->inputYawDelta8)) >= 0 && control->numActiveFrames)))) {
            delta = navGetSpeedConstraintActive() ? ((int16_t)(navGetPathFacingYaw() - facing)) : zero;
            found = 1;
        }
    }
    control->facingYawDelta = delta;
    control->newYaw = ((int16_t)(facing + delta));
    control->enableNavYawRecompute = found;
    return found;
}

bool CPCT_IsRunRequested() {
    return !(g_pControlPadController->flags & 2U) && g_pControlPadController->numActiveFrames > 0xbfU;
}

void ryoUpdateMovementStateInternal(PlayerControlWork *control, InputSlot *input) {
    bool commit;
    int32_t previous;
    int32_t animation;
    int32_t facing;
    bool found;
    previous = g_playerMovementState;
    animation = GetPlayerAnimationState();
    commit = false;
    facing = g_pControlPadController->facingYaw;
    switch (animation) {
    case 2:
    case 3:
    case 6:
    case 7:
        if (!control->walkVolumeGraceFrames && (input->pressedPriority & 0x200U) && !g_playerDiagonalWalkStartsEnabled &&
            (!LKPT_HasActiveTarget(g_playerCharacter) || CAME_IsLookAtEnabled())) {
            g_playerMovementState = 4;
            return;
        }
        if (!(input->previousHeld & 0xc000U) && (input->held & 0xf000U) == (g_playerDiagonalWalkStartsEnabled ? 0x1000U : 0x2000U) &&
            (((int16_t)(((int16_t)(g_playerMotion->extractedYaw)) - facing)) < 0 ? -((int16_t)(((int16_t)(g_playerMotion->extractedYaw)) - facing))
                                                                                : ((int16_t)(((int16_t)(g_playerMotion->extractedYaw)) - facing))) > 0x6000) {
            g_playerMovementState = 4;
            return;
        }
        if (ryoIsIdleRootVariant() && !g_playerDiagonalWalkStartsEnabled && (input->held & 0x2000U)) {
            g_playerMovementState = 4;
            return;
        }
        break;
    case 1:
    case 5:
        if ((g_playerMovementState == 15 || g_playerMovementState == 21) && MOTI_IsAnimationComplete(g_playerMotion))
            return;
        break;
    case 10:
        if (navGetActiveAnimationFrames() <= 15)
            break;
    case 0:
        if (!control->walkVolumeGraceFrames && (input->pressedPriority & 0x200U) && !g_playerDiagonalWalkStartsEnabled &&
            (!LKPT_HasActiveTarget(g_playerCharacter) || CAME_IsLookAtEnabled())) {
            g_playerMovementState = 13;
            return;
        }
        if (!(input->previousHeld & 0xc000U) && (input->held & 0xf000U) == (g_playerDiagonalWalkStartsEnabled ? 0x1000U : 0x2000U) &&
            (((int16_t)(((int16_t)(g_playerMotion->extractedYaw)) - facing)) < 0 ? -((int16_t)(((int16_t)(g_playerMotion->extractedYaw)) - facing))
                                                                                : ((int16_t)(((int16_t)(g_playerMotion->extractedYaw)) - facing))) > 0x6000) {
            g_playerMovementState = 13;
            return;
        }
        break;
    }
    if (!(input->held & 0xf000U))
        control->retained227 = 0;
    found = cpctUpdateFacingFromNavAndYawDelta(control, animation);
    if ((input->held & 0xf000U) || navIsMovementBlendActive()) {
        if (!g_playerMovementState)
            g_inputStateHoldFrames = 0;
        control->allowTurnInPlace = 0;
        if ((!(input->previousHeld & 0xc000U) && (input->held & 0xf000U) == 0x2000U) || (found && ((input->held & 0x1000U) || control->numActiveFrames > 0))) {
            switch (g_playerMovementState) {
            case 22:
            case 5:
            case 6:
            case 14:
                if (CPCT_IsRunRequested())
                    g_playerMovementState = 21;
                else if ((input->held & 0x1000U) || control->numActiveFrames > 0)
                    g_playerMovementState = 15;
                else
                    g_playerMovementState = 22;
                break;
            case 15:
            case 21:
                if (found) {
                    if (CPCT_IsRunRequested() && !(g_navigationInputSpeed < 2.0f) && navGetPreviousHitKind() != 2) {
                        if (navGetMovementAnimationFrames() < 10)
                            g_playerMovementState = 21;
                        else
                            g_playerMovementState = 20;
                    } else if (navGetMovementAnimationFrames() < 10)
                        g_playerMovementState = 15;
                    else
                        g_playerMovementState = 3;
                } else
                    g_playerMovementState = 0;
                break;
            default:
                if (!found || ryoIsNavigationTransitionActive()) {
                    g_playerMovementState = 0;
                } else {
                    g_playerMovementState = CPCT_IsRunRequested() && !(g_navigationInputSpeed < 2.0f) && navGetPreviousHitKind() != 2 ? 20 : 3;
                }
                break;
            }
        } else {
        if (animation == 11 || animation == 0 || animation == 9 ||
            (animation == 10 && MOTI_GetCurrentAnimationId(g_playerMotion) != 1071 && MOTI_GetCurrentAnimationId(g_playerMotion) != 1076)) {
            if (input->held & 0x4000U) {
                if (((int8_t)(control->allowTurnInPlace)) == 1) {
                    if (g_playerMovementState == 14 && g_inputStateHoldFrames < 5 && g_lastNonHoldMovementState == 5) {
                        commit = true;
                    } else if (control->turnCommitCanMove || control->retained1f4 < 1 || animation != 10 || g_inputStateHoldFrames > 15) {
                        switch (g_playerMovementState) {
                        case 5:
                        case 6:
                        case 14:
                            g_playerMovementState = 5;
                            break;
                        case 28:
                            if (g_inputStateHoldFrames >= 5)
                                g_playerMovementState = 5;
                            break;
                        default:
                            if (!g_pControlPadController || !g_pControlPadController->movementInputActive || g_ryoIdleResetCounter > 4)
                                g_playerMovementState = 5;
                            else
                                g_playerMovementState = 0;
                            break;
                        }
                    }
                } else {
                    switch (g_playerMovementState) {
                    case 5:
                    case 6:
                    case 14:
                        g_playerMovementState = 15;
                        break;
                    default:
                        if (ryoIsNavigationTransitionActive())
                            g_playerMovementState = 0;
                        else
                            g_playerMovementState = 3;
                        break;
                    }
                }
            } else if (input->held & 0x8000U) {
                if (((int8_t)(control->allowTurnInPlace)) == 1) {
                    if (g_playerMovementState == 14 && g_inputStateHoldFrames < 5 && g_lastNonHoldMovementState == 6) {
                        commit = true;
                    } else if (control->turnCommitCanMove || control->retained1f4 >= 0 || animation != 10 || g_inputStateHoldFrames > 15) {
                        switch (g_playerMovementState) {
                        case 5:
                        case 6:
                        case 14:
                            g_playerMovementState = 6;
                            break;
                        case 29:
                            if (g_inputStateHoldFrames >= 5)
                                g_playerMovementState = 6;
                            break;
                        default:
                            if (!g_pControlPadController || !g_pControlPadController->movementInputActive || g_ryoIdleResetCounter > 4)
                                g_playerMovementState = 6;
                            else
                                g_playerMovementState = 0;
                            break;
                        }
                    }
                } else {
                    switch (g_playerMovementState) {
                    case 5:
                    case 6:
                    case 14:
                        g_playerMovementState = 15;
                        break;
                    default:
                        if (ryoIsNavigationTransitionActive())
                            g_playerMovementState = 0;
                        else
                            g_playerMovementState = 3;
                        break;
                    }
                }
            } else {
                switch (g_playerMovementState) {
                case 5:
                case 6:
                case 14:
                    commit = true;
                    break;
                default:
                    g_playerMovementState = 0;
                    break;
                }
            }
        } else {
            if (MOTI_GetCurrentAnimationId(g_playerMotion) == 1071 || MOTI_GetCurrentAnimationId(g_playerMotion) == 1076)
                g_playerMovementState = 0;
            else {
                switch (g_playerMovementState) {
                case 3:
                case 20:
                    if (!found)
                        g_playerMovementState = 0;
                    break;
                default:
                    if ((!g_playerDiagonalWalkStartsEnabled && !found) || ryoIsNavigationTransitionActive())
                        g_playerMovementState = 0;
                    else
                        g_playerMovementState = 3;
                    break;
                }
            }
        }
        g_lastMovementFacingYaw = facing;
        }
        } else {
        switch (g_playerMovementState) {
        case 2:
            g_playerMovementState = 1;
            break;
        case 5:
        case 6:
            g_inputStateHoldFrames = 0;
            g_playerMovementState = 14;
            break;
        case 13:
            break;
        case 14:
            if (g_inputStateHoldFrames > 4)
                commit = true;
            break;
        case 18:
            g_playerMovementState = 3;
            break;
        case 22:
            g_playerMovementState = 15;
            break;
        case 27:
            break;
        case 28:
            g_playerMovementState = 24;
            break;
        case 29:
            g_playerMovementState = 25;
            break;
        case 0:
        default:
            g_playerMovementState = 0;
            break;
        }
        }
    switch (g_playerMovementState) {
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 14:
    case 22:
        CPCT_PublishLookTurn(control);
        break;
    case 5: {
        const int32_t limit = CPCT_GetTurnAccumulationLimit(0);
        if (control->retained1f4 + 0x16c < limit) {
            control->retained1f4 = ((int16_t)(control->retained1f4 + 0x16c));
            g_inputStateHoldFrames = 0;
        } else
            control->retained1f4 = limit;
        CPCT_PublishLookTurn(control);
        break;
    }
    case 6: {
        const int32_t limit = CPCT_GetTurnAccumulationLimit(1);
        if (control->retained1f4 - 0x16c > limit) {
            control->retained1f4 = ((int16_t)(control->retained1f4 - 0x16c));
            g_inputStateHoldFrames = 0;
        } else
            control->retained1f4 = limit;
        CPCT_PublishLookTurn(control);
        break;
    }
    case 15:
    case 21:
        CPCT_PublishLookTurn(control);
        break;
    case 13:
        break;
    case 0:
        if (((int8_t)(control->allowTurnInPlace)) == 1 && animation == 10 && MOTI_GetCurrentAnimationId(g_playerMotion) != 1071 &&
            MOTI_GetCurrentAnimationId(g_playerMotion) != 1076)
            CPCT_PublishLookTurn(control);
        else
            control->retained1f4 = 0;
        if (g_playerDiagonalWalkStartsEnabled) {
            if ((input->held & 0xf000U) || control->numActiveFrames > 0)
                control->movementInputActive = 1;
            else
                control->movementInputActive = 0;
        } else if ((input->held & 0x1000U) || control->numActiveFrames > 0)
            control->movementInputActive = 1;
        else
            control->movementInputActive = 0;
        break;
    default:
        if (animation == 2 || animation == 6)
            control->retained1f4 = 0;
        break;
    }
    if (commit) {
        if (control->retained1f4 > 0)
            g_playerMovementState = 11;
        else
            g_playerMovementState = 12;
        control->retained1f8 = control->retained1f4;
        if (input->held & 0xc000U)
            control->turnCommitCanMove = 0;
        else
            control->turnCommitCanMove = 1;
    } else if ((g_playerMovementState == 0 || g_playerMovementState == 11 || g_playerMovementState == 12) && !(input->held & 0xc000U)) {
        control->turnCommitCanMove = 1;
    }
    if (g_playerMovementState == previous || g_playerMovementState == 26 || previous == 26)
        ++g_inputStateHoldFrames;
    else
        g_inputStateHoldFrames = 0;
    if (g_playerMovementState != 14 && g_playerMovementState != 22)
        g_lastNonHoldMovementState = g_playerMovementState;
}

int32_t g_navigationManualSpeedToggle = 0;

int32_t navAdvanceNamedPath(Vector3 *position, int32_t *yaw, float speed) {
    float remaining;
    float amount;
    const float distance = CalculatePlanarDistanceBetweenPoints(position, &g_navigationPathTraversalPoint->position);
    g_navigationPathDistance = distance;

    if (distance > speed && g_navigationPathTraversalDistance > 0.0f)
        remaining = (distance - speed) / g_navigationPathTraversalDistance;
    else {
        remaining = 0.0f;
        g_playerMotion->motionFlags |= 8U;
        if (GetPlayerAnimationState() == 0) {
            g_playerMotion->motionFlags &= ~8U;
            g_navigationPathTraversalActive = 0;
        }
    }
    amount = 1.0f - remaining;
    position->x = __builtin_fmaf(amount, g_navigationPathTraversalPoint->position.x - g_navigationPathTraversalOrigin.x, g_navigationPathTraversalOrigin.x);
    position->z = __builtin_fmaf(amount, g_navigationPathTraversalPoint->position.z - g_navigationPathTraversalOrigin.z, g_navigationPathTraversalOrigin.z);
    *yaw = ((int16_t)((int32_t)(__builtin_fmaf(amount, ((float)(((int16_t)(g_navigationPathTraversalPoint->yaw - g_navigationPathTraversalYaw)))),
                                                 ((float)(g_navigationPathTraversalYaw))))));
    g_navigationYawCorrection = ((int16_t)(g_navigationPathTraversalPoint->yaw - *yaw));
    return 0;
}

uint32_t CPCT_GetMotionMetadataFlags(int32_t index) {
    const int16_t offset = ((int16_t)(index * sizeof(PlayerMotionMetadata)));
    return ((const PlayerMotionMetadata *)(((const SHEN_BYTE *)(g_pControlPadController->motionMetadata)) + offset))->flags;
}

float CPCT_GetMotionMetadataRate(int32_t index) {
    const int16_t offset = ((int16_t)(index * sizeof(PlayerMotionMetadata)));
    return ((const PlayerMotionMetadata *)(((const SHEN_BYTE *)(g_pControlPadController->motionMetadata)) + offset))->playbackRate;
}

#if SHENMUE_IS_DEMO
void CPCT_NoOp_0() {
}
#endif

void ryoUpdatePlayerControllerFrame(Character *character, PlayerControlWork *control, InputSlot *input) {
    if (ryoUpdateTatehizaStateAndControlLock(character, control, input))
        return;
    if (control->motionMetadata[0].animationId == 89)
        CPCT_SelectAnimationSet(0);
    CPCT_ClearPitchAndRoll(character);
    CPCT_PrepareMotionFlags(character);
    CPCT_UpdateWalkVolume(character);
    CPCT_ProcessRequestedFlag(character, control);
    COLS_SelectCharacterMapQuery(g_playerRootNode);
    control->cameraAccumulatedYaw = ReturnCurrentFixed16Angle();
    ryoGetYaw_0(character, control);
    ryoUpdateControllerInputPhase1(character, control);
    ryoUpdateControllerInputPhase2(character, control);
    ryoUpdateLocomotionSpeedScalar(character);
    ryoUpdateMovementInputState(control, input);
    CPCT_UpdateNavigationCamera();
    if (g_navigationRegionsReady == 1) {
        CPCT_InitializeNavigation(character);
        g_navigationRegionsReady = 2;
    } else if (!g_navigationRegionsReady)
        return;
    CPCT_UpdateMovementIntensity(character, control);
    CPCT_RequestInteraction(character, control);
    ryoDriveMotionAndTranslation(character, input);
    CPCT_UpdateIdleTurnTimer(control);
    UpdatePlayerPositionHistory(character);
}

void ryoUpdateControllerInputPhase1(Character * unused, PlayerControlWork *control) {
    const MapControlData *map;
    Character *character;
    MotionInformationPrefix *motion;
    int32_t yaw;
    int32_t adjust;
    int32_t target;
    int32_t velocity;
    int32_t animation;
    int32_t pending;
    int32_t command;
    float step;
    float maximum;
    float bound;
    float targetValue;
    float result;
    control->navProbeYawLastStable = control->desiredYaw;
    map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    character = map->ryo;
    motion = g_playerMotion;
    control->turnAngleAdjustment = 0;
    yaw = charaGetWorldYaw(character);
    *((uint8_t *)(&control->idleTurnActive)) = 0;
    switch (g_playerMovementState) {
    case 5:
    case 6:
    case 14:
    case 15:
    case 21:
    case 22:
        control->desiredYaw = ((int16_t)(yaw + ((int16_t)(control->retained1f4))));
        control->hasNavProbeYawTarget = 1;
        control->turnVelocity = 0;
        return;
    }
    switch (GetPlayerAnimationState()) {
    case 9:
        switch (MOTI_GetCurrentAnimationId(motion)) {
        case 1200:
        case 1306:
        case 1311:
            control->desiredYaw = yaw;
            control->hasNavProbeYawTarget = 0;
            control->turnVelocity = 0;
            return;
        case 1312:
            control->desiredYaw = ((int16_t)(yaw - 0x8000));
            control->hasNavProbeYawTarget = 0;
            control->turnVelocity = 0;
            return;
        case 1314:
            control->desiredYaw = ((int16_t)(yaw + (motion->motionFlags & 0x20000U ? -0x4000 : 0x4000)));
            control->hasNavProbeYawTarget = 0;
            control->turnVelocity = 0;
            return;
        }
        break;
    case 4:
        control->desiredYaw = ((int16_t)(motion->extractedYaw));
        control->hasNavProbeYawTarget = 0;
        control->turnVelocity = 0;
        return;
    case 10:
        pending = 0;
        if (pending || MOTI_GetCurrentAnimationId(motion) == 1071 || MOTI_GetCurrentAnimationId(motion) == 1076) {
            control->desiredYaw = ((int16_t)(motion->extractedYaw));
            control->hasNavProbeYawTarget = 0;
        } else {
            control->desiredYaw = ((int16_t)(yaw + ((int16_t)(control->retained1f4))));
            control->hasNavProbeYawTarget = 1;
        }
        control->turnVelocity = 0;
        return;
    case 1:
    case 5:
        MOTM_GetChannelState(character, 0, &command);
        animation = MOTI_GetCurrentAnimationId(motion);
        if (command || animation == 1307 || animation == 1308 || animation == 1309 || animation == 1310) {
            control->desiredYaw = ((int16_t)(motion->extractedYaw));
            return;
        }
        if (!g_playerDiagonalWalkStartsEnabled && (control->heldInput & 0xc000U))
            return;
        control->desiredYaw = ((int16_t)(yaw + ((int16_t)(control->retained1f4))));
        control->hasNavProbeYawTarget = 1;
        control->turnVelocity = 0;
        return;
    case 2:
    case 3:
    case 6:
    case 7:
        if (ryoIsIdleRootVariant()) {
            control->hasNavProbeYawTarget = 1;
            control->turnVelocity = 0;
            return;
        }
        switch (ryoGetCurrentTurnMode()) {
        case 14:
        case 20:
            control->hasNavProbeYawTarget = 1;
            control->turnVelocity = 0;
            return;
        }
        break;
    }
    control->currentFrameCount = 0;
    control->idleTurnCounter = 0;
    if (ryoIsNavigationTransitionActive() ||
        (!control->previousAutoRotateYawDelta && (!control->inputYawDelta8 || (((int8_t)(control->inputYawDelta8)) < 0 && !g_playerDiagonalWalkStartsEnabled)) &&
            !CPCT_IsIdleTurnModeActive(control))) {
        if (control->numActiveFrames >= 0xc0)
            adjust = ryoComputeTurnAngleAdjust(control, yaw, 0);
        else
            adjust = ryoComputeTurnAngleAdjust(control, yaw, 1);
        control->desiredYaw = ((int16_t)(yaw + adjust));
        control->hasNavProbeYawTarget = 1;
        control->turnVelocity = 0;
        control->turnAngleAdjustment = adjust;
        return;
    }
    adjust = ryoComputeTurnAngleAdjust(control, yaw, 1);
    target = ((int16_t)(CPCT_GetInputFacingYaw(control, -control->cameraAccumulatedYaw) - yaw));
    if (!g_playerDiagonalWalkStartsEnabled) {
        if (((int8_t)(control->previousAutoRotateYawDelta)) < 0) {
            if (target < 0)
                target += 0x10000;
        } else if (((int8_t)(control->previousAutoRotateYawDelta)) > 0 && target > 0)
            target -= 0x10000;
    }
    velocity = ((int32_t)(control));
    if (CPCT_IsIdleTurnModeActive(control) || control->hasNavProbeYawTarget) {
        if (!g_playerDiagonalWalkStartsEnabled && navGetMovementAnimationFrames() < 10 &&
            ((control->heldInput & 0xc000U) || ((int8_t)(control->idleTurnMode)) == 1 || ((int8_t)(control->idleTurnMode)) == 2)) {
            *((uint8_t *)(&control->idleTurnActive)) = 1;
            step = 182.0f;
            maximum = 1274.0f;
            bound = 546.0f;
            if (!navGetMovementAnimationFrames()) {
                control->idleTurnTimer = 0;
                control->idleTurnIntensity = 0;
                if (control->heldInput & 0x4000U)
                    control->idleTurnMode = 1;
                else
                    control->idleTurnMode = 2;
            }
            if (CPCT_IsIdleTurnModeActive(control)) {
                if (control->heldInput & 0x1000U)
                    control->idleTurnIntensity = 1;
                else if (control->heldInput & 0x2000U)
                    control->idleTurnIntensity = 2;
                switch (((int8_t)(control->idleTurnIntensity))) {
                case 1:
                    target = 0x71c;
                    maximum = 546.0f;
                    break;
                case 2:
                    target = 0x2000;
                    maximum = 2548.0f;
                    break;
                default:
                    target = 0x1555;
                    maximum = 1274.0f;
                    break;
                }
                switch (((int8_t)(control->idleTurnMode))) {
                case 1:
                    target = 0x1555;
                    break;
                case 2:
                    target = -0x1555;
                    break;
                }
            }
        } else {
            int32_t magnitude;
            float ramp;
            float change;
            float minimum;
            float limit;
            float interpolation;
            *((uint8_t *)(&control->idleTurnActive)) = 1;
            interpolation = MOTI_GetInterpolationAmount(motion);
            limit = 728.0f;
            minimum = 145.0f;
            if (interpolation > 0.5f) {
                step = 43.0f;
                magnitude = target < 0 ? -target : target;
                maximum = magnitude >= 0x3555 ? limit : 291.0f;
                if (!g_playerDiagonalWalkStartsEnabled &&
                    (navGetMovementYawOffset() < 0 ? -navGetMovementYawOffset() : navGetMovementYawOffset()) >= 0x1555 && !(navGetLateralDistance() > 0.5f)) {
                    ramp = (-navGetLateralDistance() + 0.59999996f) / 0.5f;
                    if (ramp > 1.0f)
                        ramp = 1.0f;
                    change = 1456.0f - maximum;
                    maximum += ramp * change;
                }
            } else {
                step = minimum;
                magnitude = target < 0 ? -target : target;
                maximum = magnitude >= 0x2000 ? limit : 262.0f;
                if (!g_playerDiagonalWalkStartsEnabled &&
                    (navGetMovementYawOffset() < 0 ? -navGetMovementYawOffset() : navGetMovementYawOffset()) >= 0x1555 && !(navGetLateralDistance() > 0.5f)) {
                    ramp = (-navGetLateralDistance() + 0.59999996f) / 0.5f;
                    if (ramp > 1.0f)
                        ramp = 1.0f;
                    change = 1456.0f - maximum;
                    maximum += ramp * change;
                }
            }
            bound = minimum;
        }
        targetValue = ((float)(target));
        if (target >= 0) {
            if (control->turnVelocity <= 0 && !(bound > ((float)(target))))
                result = bound;
            else {
                result = ((float)(control->turnVelocity)) + step;
                if (result > maximum)
                    result = maximum;
                result = result > targetValue ? targetValue : result;
            }
        } else if (control->turnVelocity >= 0 && !(targetValue > -bound))
            result = -bound;
        else {
            result = ((float)(control->turnVelocity)) - step;
            if (-maximum > result)
                result = -maximum;
            result = targetValue > result ? targetValue : result;
        }
        velocity = ((int32_t)(result));
    }
    control->hasNavProbeYawTarget = 1;
    control->turnVelocity = velocity;
    control->desiredYaw = ((int16_t)(yaw + velocity + adjust));
    control->turnAngleAdjustment = adjust;
}

int32_t g_previousPlayerAnimationState = 0;
float g_playerAnimationRateScale = 0.0f;

int32_t ComputeLateralClearanceYaw(PlayerControlWork *control, float maxSpeed, int32_t yaw) {
    Vector3 position;
    Vector3 left;
    Vector3 right;
    Vector3 leftPositive;
    Vector3 rightPositive;
    Vector3 leftNegative;
    Vector3 rightNegative;
    Vector3 aheadLeft;
    Vector3 aheadRight;
    Vector3 ahead;
    float width;
    int32_t direction;
    float sine;
    float forward;
    float reach;
    bool positive;
    bool negative;
    int32_t result;
    int32_t zero;
    zero = 0;
    if (!(10.0f > maxSpeed) || navGetPreviousHitKind() != 1) {
        control->currentFrameCount = zero;
        return 0;
    }
    width = CCOW_GetRadialExtent(g_playerCharacter) + -0.01f;
    if (navGetMovementYawOffset() < 0)
        direction = -navGetMovementYawOffset();
    else
        direction = navGetMovementYawOffset();
    sine = SinFixed(direction);
    if (sine == 0.0f)
        forward = 0.0f;
    else
        forward = ((-CosFixed(direction) + 1.0f) * 0.39999998f) / sine;
    CHAR_GetPosition(g_playerCharacter, &position);
    navGetOffsetPoint(&position, yaw + 0x4000, &left, width);
    navGetOffsetPoint(&position, yaw - 0x4000, &right, width);
    navGetOffsetPoint(&g_navigationForwardProbePosition, yaw, &ahead, forward);
    navGetOffsetPoint(&ahead, yaw + 0x4000, &aheadLeft, width);
    navGetOffsetPoint(&ahead, yaw - 0x4000, &aheadRight, width);
    reach = 2.0f;
    navGetOffsetPoint(&aheadLeft, yaw + 0x31c7, &leftPositive, reach);
    navGetOffsetPoint(&aheadRight, yaw + 0x31c7, &rightPositive, reach);
    navGetOffsetPoint(&aheadLeft, yaw - 0x31c7, &leftNegative, reach);
    navGetOffsetPoint(&aheadRight, yaw - 0x31c7, &rightNegative, reach);
    positive = CEWP_SegmentBlocked(&left, &leftPositive) || CEWP_SegmentBlocked(&right, &rightPositive);
    negative = CEWP_SegmentBlocked(&left, &leftNegative) || CEWP_SegmentBlocked(&right, &rightNegative);
    if ((!positive && !negative) || (positive && negative)) {
        reach = positive ? 0.5f : 4.0f;
        navGetOffsetPoint(&aheadLeft, yaw + 0x31c7, &leftPositive, reach);
        navGetOffsetPoint(&aheadRight, yaw + 0x31c7, &rightPositive, reach);
        navGetOffsetPoint(&aheadLeft, yaw - 0x31c7, &leftNegative, reach);
        navGetOffsetPoint(&aheadRight, yaw - 0x31c7, &rightNegative, reach);
        positive = CEWP_SegmentBlocked(&left, &leftPositive) || CEWP_SegmentBlocked(&right, &rightPositive);
        negative = CEWP_SegmentBlocked(&left, &leftNegative) || CEWP_SegmentBlocked(&right, &rightNegative);
    }
    if (!positive && !negative) {
        control->currentFrameCount = zero;
        result = zero;
    } else if (positive && negative) {
        control->currentFrameCount = 1;
        result = zero;
    } else if (positive) {
        control->currentFrameCount = 3;
        result = -0x2aaa;
    } else {
        control->currentFrameCount = 2;
        result = 0x2aaa;
    }
    control->idleTurnCounter = result;
    return result;
}

int32_t ryoComputeTurnAngleAdjust(PlayerControlWork *control, int32_t yaw, bool firstGear) {
    int32_t target;
    int32_t magnitude;
    bool reject;
    float speed;
    float ratio;
    float scale;
    float scaled;
    int32_t result;
    float radius;
    float distance;
    const float threshold = firstGear ? 1.0f : 2.0f;
    const int32_t direction = navGetMovementYawOffset();
    const int32_t baseYaw = navGetMovementBaseYaw();
    const float probeDistance = navGetLastProbeDistance();
    int32_t adjust = ComputeLateralClearanceYaw(control, probeDistance, baseYaw);
    bool lateral;
    float reach;
    if ((direction > 0 && direction <= 0x31c6 && adjust > 0) || (direction < 0 && direction > -0x31c7 && adjust < 0) || !adjust) {
        lateral = false;
        adjust = direction;
        reach = navGetLateralDistance();
    } else {
        lateral = true;
        reach = navGetLastProbeDistance() * SinFixed(0x31c7);
    }
    control->lateralSnapYaw = adjust ? adjust : direction;
    if (!g_playerDiagonalWalkStartsEnabled &&
        ((adjust > 0 && ((int8_t)(control->previousAutoRotateYawDelta)) > 0) || (adjust < 0 && ((int8_t)(control->previousAutoRotateYawDelta)) < 0)))
        adjust = 0;
    target = adjust + navGetMovementBaseYaw();
    magnitude = adjust < 0 ? -adjust : adjust;
    reject = false;
    if (magnitude > 0x31c7) {
        int16_t difference = ((int16_t)(target - navGetFacingYaw()));
        int32_t facingMagnitude;
        if (difference < 0)
            facingMagnitude = -((int16_t)(target - navGetFacingYaw()));
        else
            facingMagnitude = ((int16_t)(target - navGetFacingYaw()));
        reject = facingMagnitude > 0x31c7;
    }
    if (reject || !(threshold > reach) || !(5.0f > navGetLastProbeDistance())) {
        control->turnAdjustSmoothed = 0;
        control->currentFrameCount = 1;
        return 0;
    }
    control->currentFrameCount = adjust < 0 ? 3 : 2;
    speed = navGetLastProbeDistance();
    ratio = speed / ryoUpdateCachedStates();
    scale = 1.0f;
    if (ratio > 0.0f) {
        const float inverse = 1.0f / ratio;
        scale = 1.0f > inverse ? inverse : 1.0f;
    }
    scaled = ((float)(((int16_t)(target - yaw)))) * scale;

    result = (int32_t)(scaled);
    if (lateral) {
        const int16_t previous = ((int16_t)(control->turnAdjustSmoothed));
        const float change = ((float)(((int16_t)(result - previous)))) * 0.19999999f;
        int32_t step;
        step = (int32_t)(change);
        result = ((int16_t)(previous + ((int16_t)(step))));
        control->turnAdjustSmoothed = result;
        return result;
    }
    radius = CCOW_GetRadialExtent(g_playerCharacter);
    distance = navProbeDesiredYaw(yaw, yaw + result, radius);
    return distance < navGetLastProbeDistance() ? 0 : result;
}

void CPCT_UpdateWalkVolumeGrace(PlayerControlWork *control) {
    if (CAME_GetAuthorGameState())
        control->walkVolumeGraceFrames = 30;
    if (CAME_GetOverrideActive() &&
        (control->previousAutoRotateYawDelta || control->inputYawDelta8 || control->numActiveFrames || control->cameraStickY || control->cameraStickX ||
            (control->pressedPriority & 0x200U))) {
        CAME_SetConversationInactive(0);
        SetNewAuthorGameState(0);
    }
}

void CPCT_Callback(Character *character, void *payload) {
    const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (map->ryo != character)
        return;
    {
PlayerControlWork *const control = ((PlayerControlWork *)(payload));
    navBindPlayerCharacter(character);
    UpdatePlayerAnimationState();
    CPCT_Process(control);
    {
InputSlot *const input = cpctRefreshInputFromPad(control, MAPCTRL_GetPadCaptureEntry());
    UpdatePlayerContextAction(character, control);
    CPCT_UpdateSleepSchedule(character, control);
    if (control->controlGate < 0 && !g_pControlPadController->modeState) {
        control->flags &= 0xffa6U;
        return;
    }
    if (((uint16_t)(g_pControlPadController->currentMode)) == 2)
        return;
    if (((int32_t)(control->ticks)) < 99999)
        ++control->ticks;
    if (control->walkVolumeGraceFrames)
        --control->walkVolumeGraceFrames;
    CPCT_UpdateWalkVolumeGrace(control);
    if (control->applyDeferredTranslation && CPCT_CanApplyDeferredTranslation(g_playerMotion)) {
        navSynchronizeRootPosition(character, g_playerMotion);
        control->applyDeferredTranslation = 0;
    }
    switch (control->controlMode) {
    case 0:
        CPCT_UpdateMode0(character, control);
        break;
    case 1:
        CPCT_UpdateMode1(character, control, input);
        break;
    case 2:
        ryoUpdatePlayerControllerFrame(character, control, input);
        break;
    case 3:
        ryoUpdateFollower(character, input);
        break;
    }
    CPCT_ControlRequestedRuntimeObject(2);
    CPCT_ControlScheduledRuntimeObject(2, -1);

}

}
}

int32_t navGetNavigationHeading() {
    return g_navigationHeading;
}

int32_t navPathSelectionNullsub() {
    return 0;
}

float navGetProbeDistance() {
    return g_navigationProbeDistance;
}

int32_t navIsCollisionCharacter(Character *character) {
    uint32_t identifier;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    identifier = SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
    return character != g_playerCharacter && identifier != CHARACTER_ABAG ? 1 : 0;
}

int32_t navTestCharacterCollision(SHEN_CONST CollisionQuery *query) {
    Character *character;
    const CollisionQuery *shape = COLS_BeginMovingCharacterCollisionShape(&character);
    while (shape) {
        if (navIsCollisionCharacter(character) && COLS_TestShapeIntersection(shape, query) == 1)
            return 1;
        shape = COLS_NextMovingCharacterCollisionShape(&character);
    }
    return 0;
}

int32_t navTestAuxiliaryCollision(SHEN_CONST CollisionQuery *query) {
    const CollisionQuery *shape = COLS_BeginAuxiliaryCollisionShape();
    while (shape) {
        if (COLS_TestShapeCircle(shape, &query->shape.circle) == 1)
            return 1;
        shape = COLS_NextAuxiliaryCollisionShape();
    }
    return 0;
}

int32_t navTestCollisionAtPoint(const Vector3 *position, const uint8_t *mask, float radius) {
    CollisionQuery query;
    query.mode = CQ_Circle;
    query.shape.circle.center.x = position->x;
    query.shape.circle.center.y = position->z;
    query.shape.circle.radius = radius;
    if (CCOW_CheckStateFlags(g_playerCharacter, 4) && (navTestCharacterCollision(&query) == 1 || navTestAuxiliaryCollision(&query) == 1))
        return 1;
    if (CCOW_CheckStateFlags(g_playerCharacter, 2))
        return ExecuteMathFnWrapper(((const CollisionLineQuery *)(&query)), mask);
    return 0;
}

int32_t navTestCollisionSegment(const Vector3 *start, const Vector3 *end, const uint8_t *mask) {
    CollisionQuery query;
    query.mode = CQ_Line;
    query.shape.line.end.x = start->x;
    query.shape.line.end.y = start->z;
    query.shape.line.start.x = end->x;
    query.shape.line.start.y = end->z;
    if (CCOW_CheckStateFlags(g_playerCharacter, 4) && (navTestCharacterCollision(&query) == 1 || navTestAuxiliaryCollision(&query) == 1))
        return 1;
    if (CCOW_CheckStateFlags(g_playerCharacter, 2))
        return ExecuteMathFnWrapper(((const CollisionLineQuery *)(&query)), mask);
    return 0;
}

bool CEWP_SegmentBlocked(const Vector3 *start, const Vector3 *end) {
    Vector3 localStart;
    localStart = *start;
    {
Vector3 localEnd;
    localEnd = *end;
    if (g_playerRootNode->transformLink) {
        WorldToEntityLocalPoint(g_playerRootNode->transformLink, &localStart);
        WorldToEntityLocalPoint(g_playerRootNode->transformLink, &localEnd);
    }
    {
const uint8_t *const mask = MAPCTRL_GetCollisionMask();
    if (!((int8_t)(navTestCollisionSegment(&localStart, &localEnd, mask)))) {
        const float height = MapProbe_UpdateIntersectionStateAtPoint(end);
        if (start->y + 0.5f > height)
            return false;
    }
    return true;

}

}
}

#include "s1/nav_named_point_dc.inc"

void navBindPlayerCharacter(Character *character) {
    g_playerCharacter = character;
    g_playerMotion = MOTN_getMOTM(character);
    g_playerRootNode = CHAR_GetTransformNode(character);
    g_playerNavigationClearanceRadius = CCOW_GetRadialExtent(character);
}

InputSlot *navGetInput() {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo) {
        const PlayerControlWork *const work = ((const PlayerControlWork *)(GetHeapMemoryForMODL(control->ryo, COMPONENT_CPCT)));
        if (work && work->inputSource)
            return work->inputSource;
    }
    return PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
}

int32_t navIsMovementBlendActive() {
    int32_t frames;
    if ((frames = g_pControlPadController->numActiveFrames) >= 0xc0 ||
        (frames > 0 && g_pControlPadController->isRunning > 0 && g_pControlPadController->wasRunning > 0) ||
        MOTI_GetInterpolationAmount(g_playerMotion) > 0.0f)
        return 1;
    return 0;
}

void navSetControlMode(int8_t mode) {
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    g_pControlPadController->controlMode = ((uint8_t)(mode));
    if ((uint8_t)mode == 2)
        CPCT_InitializeNavigation(ryo);
}

void navCollectCycleCollisionShapes(const Vector3 *position, int32_t yaw, float unused, float clearance, float unused1, float distance) {
    int32_t animation;
    MobjCycle *cycle;
    const InputSlot *const input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
    animation = GetPlayerAnimationState();
    cycle = GetFirstCollisionCycle();
    while (cycle && g_auxiliaryCollisionCount < kAuxiliaryCollisionCapacity) {
        uint32_t bearing;
        int32_t difference;
        float radius;
        AuxiliaryCollisionRecord *record;
        float separation;
        float side;
        float offset;
        Vector3 origin;
        CHAR_GetLocalPosition(cycle->object, &origin);
        bearing = ArcTan2Fixed(position->x - origin.x, position->z - origin.z);
        difference = ((int16_t)(bearing - yaw));
        radius = cycle->currentOpcode == 1 ? 0.39999998f : 0.5f;
        record = &(g_auxiliaryCollisionRecords[g_auxiliaryCollisionCount]);
        record->kind = 0;
        record->flags04 = 0;
        record->flags08 = 0;
        record->flags0c = 0;
        record->distance = 0.0f;
        ++g_auxiliaryCollisionCount;
        separation = CalculatePlanarMagnitude(position->x - origin.x, position->z - origin.z);

        if (0.0f > separation * SinFixed(difference))
            side = -(separation * SinFixed(difference));
        else
            side = separation * SinFixed(difference);

        if ((navGetMovementAnimationFrames() > 0 && navGetMovementAnimationFrames() < 10) || ((input->held & 0xc000U) && animation == 0)) {
            offset = 0.0f;
        } else if (radius + clearance > side && separation > distance) {
            offset = (distance - radius) - clearance;
        } else {
            offset = 0.0f;
        }
        record->shape.mode = CQ_Circle;
        if (offset > 0.0f) {
            Vector3 center;
            navGetOffsetPoint(&origin, ((int32_t)(bearing + 0x8000U)), &center, offset);
    record->shape.shape.circle.center.x = center.x;
    record->shape.shape.circle.center.y = center.z;
        } else {
    record->shape.shape.circle.center.x = origin.x;
    record->shape.shape.circle.center.y = origin.z;
        }
        if (animation == 0 || animation == 1) {
            float expanded;
            float minimum;
            separation -= clearance;
            expanded = separation + -0.099999994f;
            minimum = expanded < 0.01f ? 0.01f : expanded;
            record->shape.shape.circle.radius = radius < minimum ? radius : minimum;
        } else {
            record->shape.shape.circle.radius = radius;
        }
        if (radius > record->shape.shape.circle.radius)
            record->shape.shape.circle.radius = radius;
        cycle = GetNextCollisionCycle();
    }
}

void navCollectCharacterCollisionShapes(const Vector3 *position, int32_t yaw, float minimumRadius, float clearance, float unused, float distance) {
    Character *character;
    CollisionQuery *shape;
    const InputSlot *const input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());

    shape = COLS_BeginMovingCharacterCollisionShape(&character);
    while (shape && g_auxiliaryCollisionCount < kAuxiliaryCollisionCapacity) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        if (control->ryo != character && shape->mode == CQ_Circle && MOTN_getMOTM(character)) {
            Vector3 origin;
            float separation;
            float side;
            float offset;
            int32_t animation;
            float radius;
            const uint32_t bearing = ArcTan2Fixed(position->x - shape->shape.circle.center.x, position->z - shape->shape.circle.center.y);
            const int32_t difference = ((int16_t)(bearing - yaw));
            AuxiliaryCollisionRecord *record = &(g_auxiliaryCollisionRecords[g_auxiliaryCollisionCount]);
            record->kind = 1;
            record->flags04 = 0;
            record->flags08 = 0;
            record->flags0c = 0;
            record->distance = 0.0f;
            ++g_auxiliaryCollisionCount;
    origin.x = shape->shape.circle.center.x;
    origin.y = 0.0f;
    origin.z = shape->shape.circle.center.y;
            separation = CalculatePlanarDistanceBetweenPoints(position, &origin);
            side = separation * SinFixed(difference);

            if ((!((input->held & 0xc000U)) || GetPlayerAnimationState() != 0) && 0.39999998f > side) {
                const float absoluteSide = 0.0f > side ? -side : side;
                const float scale = absoluteSide * 2.5f;
                const float desired = (1.0f - scale) * distance;
                const float bounded = (separation > distance ? distance : separation) - minimumRadius;
                const float limit = bounded - clearance;
                offset = limit > desired ? desired : ((separation > distance ? distance : separation) - minimumRadius) - clearance;
            } else {
                offset = 0.0f;
            }
            record->shape.mode = CQ_Circle;
            if (offset > 0.0f) {
                Vector3 center;
                navGetOffsetPoint(&origin, ((int32_t)(bearing + 0x8000U)), &center, offset);
    record->shape.shape.circle.center.x = center.x;
    record->shape.shape.circle.center.y = center.z;
            } else {
                record->shape.shape.circle.center = shape->shape.circle.center;
            }
            animation = GetPlayerAnimationState();

            if (animation == 0 || animation == 1) {
                float expanded;
                float minimum;
                separation -= clearance;
                expanded = separation + -0.099999994f;
                minimum = expanded < 0.04f ? 0.04f : expanded;
                radius = minimum > minimumRadius ? minimumRadius : minimum;
            } else {
                radius = minimumRadius;
            }
            record->shape.shape.circle.radius = radius;
            if (!(0.39999998f > radius))
                record->shape.shape.circle.radius = radius;
            else
                record->shape.shape.circle.radius = 0.39999998f;
        }
        shape = COLS_NextMovingCharacterCollisionShape(&character);
    }
}

int32_t navGetFacingYaw() {
    return g_pControlPadController->facingYaw;
}

void navRefreshAuxiliaryCollisionShapes() {
    Vector3 position;
    const float clearance = g_playerNavigationClearanceRadius;
    const float radius = 0.71999997f;
    const float distance = 0.9f;
    const int32_t yaw = navGetDesiredYaw();
    const float minimumRadius = radius - clearance;
    g_auxiliaryCollisionCount = 0;

    CHAR_GetLocalPosition(g_playerCharacter, &position);
    navCollectCycleCollisionShapes(&position, yaw, minimumRadius, clearance, radius, distance);
    navCollectCharacterCollisionShapes(&position, yaw, minimumRadius, clearance, radius, distance);
}

int32_t navGetFacingOverrideState() {
    return g_playerFacingOverrideState;
}

int32_t navGetPlayerWorldYaw() {
    return charaGetWorldYaw(g_playerCharacter);
}

int32_t navResolveCharacterFacingYaw(Character *character, int32_t mode) {
    if (character == g_playerCharacter && ((uint8_t)(navGetCameraControlMode())) == 2 && g_pControlPadController->controlGate >= 0 &&
        !navGetFacingOverrideState())
        return navGetPlayerWorldYaw();
    if (!MOTN_GetSignedCurrentAnimationId(g_playerMotion))
        return charaGetWorldYaw(character);
    if (mode == 1)
        return charaGetWorldYaw(character);
    if (mode)
        return 0;
    return MOTI_GetNodeYaw(5, g_playerMotion);
}

bool navHasTatehizaState() {
    return cpctIsTatehizaStateActive() != 0;
}

bool navIsNavigationControlBlocked() {
    if (!((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo)
        return false;
    return g_pControlPadController->blockedCanControl == 1;
}

int32_t g_playerMovementState = 0;
int32_t g_ryoCurrentAnimationState = 0;
uint8_t g_debugAnimationFlag = 0;
uint32_t g_cpctLastOperand = 0;
AnimBlendEntry g_animBlendTable[7] = {0};
int32_t g_currentAnimBlendIndex = 0;
int32_t g_currentAnimationId = 0;
int32_t g_ryoIdleAnimationIterations = 100;
int16_t g_ryoIdleTurnInPlaceCounter = 0;
int16_t g_ryoIdleResetCounter = 0;
int16_t g_playerAnimationActiveFrames = 0;
int32_t g_navigationTurnEnabled = 0;

Vector3 g_playerNavigationPosition = SHEN_ZERO;
int32_t g_currentPlayerYaw = 0;
int32_t g_navLookAheadAnchorCached = 0;
int32_t g_navStateCurrent = 0;
int32_t g_navMetricCurrent = 0;
int32_t g_navSteeringClampIndex = 0;
float g_navigationSpeedScale = 0.0f;
float g_navigationTargetSpeedScale = 0.0f;
float g_navigationSpeedBlendStep = 0.0f;
int32_t g_navigationMovementGate = 0;
int32_t g_navigationMovementEnabled = 0;
float g_animPlayRate = 0.0f;
int32_t g_turningPhase = 0;
uint16_t g_blockedDirectionMask = 0;
int32_t g_navigationAnimationState = 0;
int32_t g_movementBlockedFrames = 0;
int32_t g_currentTurnMode = 0;
int32_t g_playerYawAngularSmoothed = 0;
int32_t g_playerYawAngularTarget = 0;
int32_t g_playerTurnStep = 0;
const NavNamedPoint *g_currentControlPoint = nullptr;
NavNamedPoint g_currentControlPointWorld = SHEN_ZERO;

int32_t g_forcedControlMode = 0;

int32_t g_inputStateHoldFrames = 0;
uint16_t g_directionChordMask = 0;
uint16_t g_directionChordState = 0;
Vector3 g_playerPositionHistory[32] = {0};
int32_t g_playerYawHistory[32] = {0};
int32_t g_playerHistoryCursor = 0;

int32_t UpdateRyoIdleAnimationWithRootMotion(Character *character, PlayerControlWork *control, int32_t *blendOut);
int32_t CAME_IsCameraMoveActive();
int32_t getNextAnimState_Internal(int32_t animation);

int32_t ryoCanAcceptMovementInput() {
    if (CAME_IsCameraMoveActive())
        return 0;
    if (SRCH_ExecuteCommand(3) >= 0)
        return 0;
    return g_playerMovementState != 5 && g_playerMovementState != 6 && g_playerMovementState != 14 && g_playerMovementState != 22;
}

int32_t UpdateRyoIdleAnimationWithRootMotion(Character * unused, PlayerControlWork *control, int32_t *blendOut) {
    uint16_t current;
    int32_t animation;
    const int32_t canAccept = ryoCanAcceptMovementInput();
    MotionInformationPrefix *const motion = g_playerMotion;
    current = MOTI_GetCurrentAnimationId(motion);
    *blendOut = 0;

    switch (current) {
    case 89:
        animation = 89;
        break;
    case 903:
    case 1306:
    case 1311:
    case 1342:
    case 1343:
    case 1344:
        if (motion->motionFlags & 0x20000U)
            *blendOut = 1;
        animation = canAccept && control->idleLoopFrames >= control->idleLoopTarget ? 904 : 903;
        break;
    case 904:
        if (!(motion->motionFlags & 0x20000U))
            *blendOut = 1;
        animation = 903;
        break;
    default: {
        int32_t state;
        UpdatePlayerAnimationState();
        state = GetPlayerAnimationState();
        animation = state == 11 || state == 12 ? 89 : 903;
        break;
    }
    }
    if (canAccept && current == animation) {
        ++control->idleLoopFrames;
    } else {
        float random;
        int32_t integer;
        control->idleLoopFrames = 1;
        random = RandomFloat() * 4.0f;

        integer = (int32_t)(random);
        control->idleLoopTarget = ((uint16_t)(integer + 2U));
    }
    return animation;
}

void ResetPlayerPositionHistory(Character *character) {
    Vector3 position;
    int32_t yaw;
    int32_t index;
    g_playerHistoryCursor = 0;

    CHAR_GetLocalPosition(character, &position);
    yaw = charaGetWorldYaw(character);
    for (index = 0; index < 32; index += 2) {
        g_playerPositionHistory[index] = position;
        g_playerYawHistory[index] = yaw;
        g_playerPositionHistory[index + 1] = position;
        g_playerYawHistory[index + 1] = yaw;
    }
}

void ProcessRequests(int32_t request) {
    PlayerControlWork *const player = g_pControlPadController;
    const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = map->ryo;
    if (!ryo)
        return;
    {
MotionInformationPrefix *const motion = g_playerMotion;
    if (player->controlGate < 0 && request >= 0) {
        Vector3i rotation;
        player->previousAutoRotateYawDelta = 0;
        player->inputYawDelta8 = 0;
        player->previousInputYawLow = 0;
        player->previousInputYawHigh = 0;
        player->wasRunning = 0;
        player->isRunning = 0;
        player->numActiveFrames = 0;
        player->yawOffset = 0;
        player->committedTurnAccumYaw = 0;
        player->idleTurnMode = 0;
        player->idleTurnTimer = 0;
        player->idleTurnIntensity = 0;
        player->ticks = 0;
        player->yawBlendBackTimer = 0;
        player->navProbeYaw = charaGetWorldYaw(ryo);
        player->yawDriftTimer = 9999;
        player->footPlantingEnabled = 1;
        player->walkVolumeGraceFrames = 30;
        player->movementInputActive = 0;
        g_playerMovementState = 0;
        g_inputStateHoldFrames = 0;
        g_pControlPadController->retainedInput = 0;

        CHAR_GetLocalRotation(ryo, &rotation);
        rotation.z = 0;
        rotation.x = 0;
        CHAR_SetLocalRotation(ryo, &rotation);
        MOTM_SetActive(ryo, 1);
        motion->pendingTurnYaw = 0;
        motion->trackedNodeIndex = 10;
        switch (player->controlMode) {
        case 0:
        case 1:
        case 3: {
            uint8_t properties[3];
            if (MOTI_GetAnimationProperties(motion, properties))
                ProcessRequestedAnimation(motion, player, 0);
            player->tatehizaState = 0;
            player->applyDeferredTranslation = 0;
            break;
        }
        case 2:
            ryoBeginNavigationControl();
            player->applyDeferredTranslation = 0;
            if (MOTI_GetCurrentAnimationId(motion) == 80) {
                player->tatehizaState = 3;
            } else {
                player->tatehizaState = 0;
                if (getNextAnimState_Internal(MOTI_GetCurrentAnimationId(motion)) == 11)
                    player->applyDeferredTranslation = 1;
            }
            break;
        }
        ResetPlayerPositionHistory(ryo);
        g_directionChordState = 0;
        g_directionChordMask = 0;
        CPCT_SaveMotionBlend(ryo, player, motion);
        CPCT_ApplyMotionResetFlags(ryo, motion);
    } else if (player->controlGate >= 0 && request < 0) {
        g_playerMovementState = 0;
        g_inputStateHoldFrames = 0;
        if (player->controlMode == 2)
            ryoUpdateTurnModeEx();
        motion->trackedNodeIndex = 10;
        g_pControlPadController->resetSpeedBlend = 1;
        MOTI_SetInterpolationAmount(g_playerMotion, 0.0f);
        motion->pendingTurnYaw = 0;
        CPCT_RestoreMotionBlend(ryo, player, motion);
        ResetPlayerNavigationCamera();
    }
    player->controlGate = request;

}
}

int32_t navSelectIdleAnimation(int32_t *blendOut) {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (!control->ryo || !g_pControlPadController)
        return 89;
    if (g_debugAnimationFlag == 0 || g_debugAnimationFlag == 1 || g_debugAnimationFlag == 3)
        return UpdateRyoIdleAnimationWithRootMotion(control->ryo, g_pControlPadController, blendOut);
    return 89;
}

#if SHENMUE_IS_DEMO
void navSetPlayerLookRunSwapMode(uint8_t value) {
    g_playerLookRunSwapMode = value;
}
#endif

uint32_t cpctGetRequestedAnimationId(MotionInformationPrefix *motion) {
    uint32_t animation;
    if (motion->pendingAnimationId <= 0)
        animation = MOTI_GetCurrentAnimationId(motion);
    else
        animation = motion->pendingAnimationId;
    return animation;
}

void ProcessRequestedAnimation(MotionInformationPrefix *motion, const PlayerControlWork *control, int32_t index) {
    uint32_t animation;
    int32_t blendOut = 0;
    int16_t offset;
    animation = ((const PlayerMotionMetadata *)(((const SHEN_BYTE *)(control)) + 0x24 + (offset = ((int16_t)(index * 12)))))->animationId;
    if (index == 32 && (animation == 0 || animation == 89 || animation == 903))
        return;
    if (animation == 89 || animation == 903)
        animation = ((uint32_t)(navSelectIdleAnimation(&blendOut)));
    if (animation == cpctGetRequestedAnimationId(motion) && (motion->previousAnimationId == 0xffffU || index == 32))
        return;
    MOTI_SetPlaybackRate(motion, ((const PlayerMotionMetadata *)(((const SHEN_BYTE *)(control)) + 0x24 + offset))->playbackRate);
    motion->blendMode = 1;
    motion->blendFrameCount = 5;
    MOTI_SetPendingAnimation(motion, ((uint16_t)(animation)));
    if (blendOut)
        MOTI_SetFlags(motion, 0x80U);
}

void CPCT_Process(PlayerControlWork *control) {
    const uint16_t request = ((uint16_t)(control->currentMode));
    switch (request) {
    case 0:
        control->modeState = 0;
        control->currentMode = 0;
        break;
    case 1:
    case 2:
    case 4: {
        const int32_t state = GetPlayerAnimationState();
        if (state == 0 && g_playerMovementState == 0) {
            if ((control->currentMode & 0xffff0000U) == 0x10000U) {
                control->modeState = 2;
            } else {
                control->modeState = 0;
                control->currentMode = 0;
            }
        } else if (request == 4 && state == 10) {
            control->modeState = 0;
            control->currentMode = 0;
            navUpdateRyoNavYaw(g_playerCharacter);
        } else {
            control->modeState = 1;
        }
        break;
    }
    case 3:
        control->modeState = 1;
        break;
    }
    if (control->modeState)
        return;
    if (control->state == 1)
        ProcessRequests(0);
    else if (control->state == 2)
        ProcessRequests(-1);
    control->state = 0;
}

void navRequestSpecialControl(uint32_t request) {
    PlayerControlWork *player;
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!ryo)
        return;
    player = ((PlayerControlWork *)(GetHeapMemoryForMODL(ryo, COMPONENT_CPCT)));
    if (!player)
        return;
    if (!player || !g_playerMotion)
        return;
    player->currentMode = request;
    if (!((uint16_t)(request))) {
        player->modeState = 0;
        player->currentMode = 0;
    } else if (((uint16_t)(request)) == 2) {
        ProcessRequestedAnimation(g_playerMotion, player, 0);
    }
    CPCT_Process(player);
}

uint32_t navGetSpecialControlRequest() {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo) {
        const PlayerControlWork *const player = ((const PlayerControlWork *)(GetHeapMemoryForMODL(control->ryo, COMPONENT_CPCT)));
        if (player)
            return player->currentMode;
    }
    return 0;
}

void ryoReleaseControlBlock() {
    PlayerControlWork *const player = g_pControlPadController;
    player->blockedCanControl = 1;
    if ((player->currentMode & 0xffff0000U) != 0x10000U && (int8_t)player->modeState == 1) {
        player->state = 1;
    } else {
        player->state = 0;
        ProcessRequests(0);
    }
}

void ryoBlockControl() {
    PlayerControlWork *const player = g_pControlPadController;
    player->blockedCanControl = 0;
    if ((player->currentMode & 0xffff0000U) != 0x10000U && (int8_t)player->modeState == 1) {
        player->state = 2;
    } else {
        player->state = 0;
        ProcessRequests(-1);
    }
}

int32_t filmGetTaskFlag() {
    if (g_pControlPadController->flags & 0x40U) {
        g_pControlPadController->flags &= 0xffbfU;
        return 1;
    }
    return 0;
}

bool ShouldRun() {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (!control->ryo)
        return false;
    return g_pControlPadController->blockedCanControl == 1;
}

int32_t cpctIsTatehizaStateActive() {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo) {
        const PlayerControlWork *const player = ((const PlayerControlWork *)(GetHeapMemoryForMODL(control->ryo, COMPONENT_CPCT)));
        if (player)
            return player->tatehizaState;
    }
    return 0;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const IdleAnimationRule kIdleAnimationRules[2] = {{10, 0xffff, 89}, {0xffff}};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kNavigationYawClamps[11] = {5460, 5460, 4914, 4368, 3822, 3276, 2730, 2184, 1638, 1092, 546};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kNavResolveProbeYawOffsets[14] = {182, -182, 728, -728, 1456, -1456, 2184, -2184, 2912, -2912, 3640, -3640, 4369, -4369};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Vector3 kContextBagOffset = {0.08f, 0.0f, -0.024999999f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Vector3 kContextLanternOffset = {0.08f, 0.0f, 0.024999999f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Vector3 kContextRaincoatOffset = {-0.031f, 0.348f, -0.088f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Vector3 kContextRaincoatFoldedOffset = {0.28699997f, 0.17799999f, 0.0f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Vector3i kContextDetachedRotation = {0xb820, 0, 0x8000};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Vector3 kNavigationControlOffset = {0.0f, 0.0f, 0.14999999f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kNavProbeYawOffsetsPositive[13] = {0, 1820, 3640, 5461, 7281, 9102, 10922, 12743, 14563, 16384, 18204, 20024, 21845};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kNavProbeYawOffsetsNegative[13] = {0, -1820, -3640, -5461, -7281, -9102, -10922, -12743, -14563, -16384, -18204, -20024, -21845};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kNavProbeYawOffsetsWide[36] = {0, 1820, -1820, 3640, -3640, 5461, -5461, 7281, -7281, 9102, -9102, 10922, -10922, 12743, -12743,
    14563, -14563, 16384, -16384, 18204, -18204, 20024, -20024, 21845, -21845, 23665, -23665, 25486, -25486, 27306, -27306, 29127, -29127, 30947, -30947,
    -32768};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kNavProbeYawOffsetsNarrow[5] = {0, 3640, -3640, 7281, -7281};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kPlayerIdleDirectionAnimations[8] = {9, 1, 2, 3, 4, 5, 6, 7};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kFacingTurnAnimations[16] = {-1, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, -2};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && (SHENMUE_IS_S1)
const int32_t kWalkStartAnimations[8] = {9, 9, 10, 11, 13, 15, 16, 9};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && (SHENMUE_IS_S1)
const int16_t kWalkStartYaw[8] = {0, 0, -8192, -8192, 0, 8192, 8192, 0};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kPlayerMotionYawOffsets[33] = {0, 8192, 16384, 24576, 32768, -24576, -16384, -8192, 0, 0, 8192, 16384, 24576, 32768, -24576,
    -16384, -8192, 32768, 32768, 0, 0, 8192, 16384, 24576, 32768, -24576, -16384, -8192, 32768, 0, 0, 0, 0};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kNavigationYawWeights[11] = {
    1.0f, 1.0f, 0.9f, 0.79999995f, 0.7f, 0.59999996f, 0.5f, 0.39999998f, 0.29999998f, 0.19999999f, 0.099999994f};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const shen_name kPlayerScheduledScenarioNames[2] = {SHEN_NAME4('_', 's', '0', '1'), SHEN_NAME4('_', 's', '0', '2')};
#endif
