#include "shenmue_dc.h"
#include "s1/player_control_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/boot_dc.h"
#include "s1/collision_dc.h"
#include "s1/input_dc.h"
#include "s1/navigation_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/flags_dc.h"
#include "s1/initialization_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/modu_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/scen/sleep_retail_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/tmex_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "enhancements/misc_mods_dc.h"
#include <mathf.h>
#include <string.h>
#define CONSTRUCT_COLOUR_MODE_VALUE(name) name
#define SYSTEM_MODULE_VALUE(name) name

PlayerControlWork *g_pControlPadController = nullptr;
MotionInformationWork *g_playerMotion = nullptr;
Character *g_playerCharacter = nullptr;
CharacterNode *g_playerRootNode = nullptr;
float g_playerNavigationClearanceRadius = 0.0f;
int32_t g_previousPlayerNodeYaw = 0;
int32_t g_playerNodeYaw = 0;
int32_t g_playerMovementState = 0;
int32_t g_previousPlayerAnimationState = 0;
int32_t g_ryoCurrentAnimationState = 0;
int32_t g_inputStateHoldFrames = 0;
uint16_t g_directionChordMask = 0;
uint16_t g_directionChordState = 0;
int8_t g_turnInputLockoutFrames = 0;
int8_t g_snapFailCounter = 0;
uint8_t g_debugAnimationFlag = 0;
uint8_t g_playerLookRunSwapMode = 0;
int32_t g_cpctLoadHoldInputLatched = 0;
int32_t g_navigationCollisionCacheSkip = 0;
int32_t g_navigationHitCacheValid = 0;
int32_t g_navigationMapCollisionEnabled = 0;
int32_t g_navigationCharacterCollisionEnabled = 0;
int32_t g_scenPlayerLoadHoldFrames = 0;
int32_t g_ryoFootPlantHeightsValid = 0;
float g_ryoLeftFootGroundHeight = 0.0f;
float g_ryoRightFootGroundHeight = 0.0f;
float g_ryoFootVerticalOffset = 0.0f;
uint32_t g_currentAnimationId = 0;
int32_t g_ryoIdleAnimationIterations = 100;
int16_t g_ryoIdleTurnInPlaceCounter = 0;
int16_t g_ryoIdleResetCounter = 0;
int16_t g_playerAnimationActiveFrames = 0;
uint8_t g_areaIdleCountBlocked = 0;
int32_t g_navStateCurrent = 0;
int32_t g_navigationMovementEnabled = 0;
int8_t g_playerCameraControlMode = 0;
uint8_t g_tmexValHigh = 0;
uint8_t g_cpctOperandEnabled = 1;
int32_t g_cpctInputUpdatePending = 0;
uint32_t g_cpctLastOperand = 0;
uint32_t g_cpctScheduledOperand = 0;
uint8_t g_cpctScheduledOperandEnabled = 1;
int32_t g_cpctScheduledOperandActive = 0;
InputSlot g_filteredPlayerInput = SHEN_ZERO;
AnimBlendEntry g_animBlendTable[7] = SHEN_ZERO;
int32_t g_currentAnimBlendIndex = 0;
float g_animPlayRate = 0.0f;
Vector3 g_playerNavigationPosition = SHEN_ZERO;
int32_t g_currentPlayerYaw = 0;
int32_t g_navSteeringClampIndex = 0;
const NavNamedPoint *g_currentControlPoint = nullptr;
int32_t g_forcedControlMode = 0;
NavNamedPoint g_currentControlPointWorld = SHEN_ZERO;
int32_t g_currentTurnMode = 0;
int32_t g_playerYawAngularSmoothed = 0;
int32_t g_playerYawAngularTarget = 0;
int32_t g_playerTurnStep = 0;
int32_t g_navigationTurnEnabled = 0;
int32_t g_turningPhase = 0;
uint16_t g_blockedDirectionMask = 0;
int32_t g_navigationAnimationState = 0;
int32_t g_movementBlockedFrames = 0;
int32_t g_navigationProbeResetPending = 0;
int32_t g_navigationRootPositionPending = 0;
int32_t g_cameraAccumulatedYawSample = 0;
Vector3 g_navigationSavedProbePosition = SHEN_ZERO;
float g_navigationRecomputedSpeed = 0.0f;
float g_navigationProbeDistance = 0.0f;
int32_t g_navigationMovementYawOffset = 0;
float g_navigationLateralDistance = 0.0f;
int32_t g_navigationMovementBaseYaw = 0;
float g_playerAnimationRateScale = 0.0f;
int32_t g_navigationPreviousHitKind = 0;
Vector3 g_navigationForwardProbePosition = SHEN_ZERO;
float g_ryoContextMotionSpeed = -0.14999999f;
uint8_t g_previousSleepMenuStatus = 0;

void UpdateContextActionRootMotionTarget(Character *character) {
    Vector3 direction;
    float scale;
    float speed;
    int32_t yaw;
    Vector3 position;
    float sine;
    float cosine;
    float x;
    float z;
    const Matrix4x4 *head;
    const Matrix4x4 *base;
    MotionInformationWork *motion = &(*MOTN_getMOTM(character));
    motion->rootAngleFlags |= 0x01000000U;
    direction.x = 0.0f;
    direction.y = 0.0f;
    direction.z = 0.0f;
    scale = 0.0f;
    head = MOTN_GetNodeTransform(6, ((MotionNodeRuntime *)(motion->previousNodes)));
    if (head) {
        direction.x = head->rows[3].x;
        direction.y = head->rows[3].y;
        direction.z = head->rows[3].z;
        base = MOTN_GetNodeTransform(4, ((MotionNodeRuntime *)(motion->previousNodes)));
        if (base) {
            float squared;
            direction.x -= base->rows[3].x;
            direction.y -= base->rows[3].y;
            direction.z -= base->rows[3].z;
            squared = direction.y * direction.y;
            squared = SHEN_FMA(direction.x, direction.x, squared);
            squared = SHEN_FMA(direction.z, direction.z, squared);
            scale = 0.25f / SHEN_SQRT(squared);
        }
    }
    speed = 0.29999998f > g_navigationInputSpeed ? 0.29999998f - g_navigationInputSpeed : 0.0f;
    speed -= g_ryoContextMotionSpeed;
    if (speed > 0.06f)
        speed = 0.06f;
    if (speed < -0.02f)
        speed = -0.02f;
    g_ryoContextMotionSpeed += speed;
    speed = g_ryoContextMotionSpeed + -0.14999999f;
    yaw = -MOTM_GetWorldYaw(character);

    MOTM_GetWorldNodePosition(character, 9, &position);
    sine = SinFixed(yaw);
    cosine = CosFixed(yaw);
    x = -(sine * 0.049999997f);
    x -= speed * cosine;
    x = SHEN_FMA(scale, direction.x, x);
    position.x += x;
    position.y += SHEN_FMA(scale, direction.y, -0.25f);
    z = -(cosine * 0.049999997f);
    z = SHEN_FMA(sine, speed, z);
    z = SHEN_FMA(scale, direction.z, z);
    position.z += z;
    motion->targetPositions[3] = position;
    motion->localTargets[3] = nullptr;
    motion->worldTargets[3] = &motion->targetPositions[3];
}

int32_t navGetCameraVerticalDirection() {
    return 1;
}

void navInitializeSteeringProbes() {
}

int32_t CPCT_IsFootPlantingEnabled(Character *character) {
    if (character) {
        const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        if (map->ryo == character) {
            const PlayerControlWork *const control = ((const PlayerControlWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CPCT))));
            if (control)
                return ((int8_t)(control->footPlantingEnabled));
        }
    }
    return 0;
}

void CPCT_ClearCameraHeightFlag() {
    SetPlayerSimpleStat(1, GetPlayerSimpleStat(1) & ~1U);
}

int32_t navGetCurrentState() {
    return g_navStateCurrent;
}

int32_t CPCT_GetTatehizaState() {
    const PlayerControlWork *control;
    const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (!map->ryo)
        return 0;
    control = ((const PlayerControlWork *)(GetHeapMemoryForMODL(map->ryo, SHEN_NAME_VALUE(COMPONENT_CPCT))));
    return control ? control->tatehizaState : 0;
}

int32_t cpctGetFlagSetActive() {
    const PlayerControlWork *const control = g_pControlPadController;
    return ((control->heldInput & 0x200U) || control->triggerHigh) && !control->fightOnly ? 1 : 0;
}

int32_t navTestCollisionAtPoint(const Vector3 *position, const uint8_t *mask, float radius) {
    SHEN_CONST CollisionQuery *hit;
    CollisionQuery query;
    query.mode = CQ_Circle;
    query.shape.circle.center.x = position->x;
    query.shape.circle.center.y = position->z;
    query.shape.circle.radius = radius;
    if (g_navigationMapCollisionEnabled && navTestCollisionCache(&query, 1, nullptr) >= 0)
        return 1;

    if (g_navigationCharacterCollisionEnabled &&
        (navTestCollisionCache(&query, 2, &hit) >= 0 || navTestCharacterCollision(&query, &hit) == 1 || navTestAuxiliaryCollision(&query, &hit) == 1)) {
        const int32_t limit = hit->mode == CQ_Circle ? 0x4000 : 0x6000;
        const int32_t difference = navGetCollisionFacingDifference(hit);
        const int32_t magnitude = difference < 0 ? -navGetCollisionFacingDifference(hit) : navGetCollisionFacingDifference(hit);
        if (magnitude < limit)
            return 1;
    }
    if (g_navigationMapCollisionEnabled && navTestMapCollisionQuery(&query, mask) >= 0)
        return 1;
    return 0;
}

int32_t CPCT_SelectDirectionalWalkStart(int32_t difference) {
    const uint32_t sector = (((uint32_t)(difference)) + 0x1000U) >> 13 & 7U;
    return ((int32_t)(sector + 9U));
}

#pragma inline(CPCT_PublishLookTurn)
static void CPCT_PublishLookTurn(PlayerControlWork *control) {
    ryoPublishTurnYawOffset(control->yawOffset);
}

void CPCT_Process(PlayerControlWork *control) {
    uint16_t request = ((uint16_t)(control->currentMode));
    if (request && control->controlGate < 0)
        request = 0;
    switch (request) {
    case 0:
        control->modeState = 0;
        control->currentMode = 0;
        g_previousPlayerAnimationState = -1;
        break;
    case 1:
    case 2:
    case 4:
    case 5: {
        const int32_t state = GetPlayerAnimationState();
        if (g_previousPlayerAnimationState == 0 && state == 0 && g_playerMovementState == 0 && !motiCheckLocomotionState(g_playerMotion)) {
            if ((control->currentMode & 0xffff0000U) == 0x10000U) {
                control->modeState = 2;
            } else {
                control->modeState = 0;
                control->currentMode = 0;
            }
        } else if ((request == 4 || request == 5) && (state == 10 || state == 4)) {
            control->modeState = 0;
            control->currentMode = 0;
            navUpdateRyoNavYaw(g_playerCharacter);
            if (request == 5) {
                MOTI_SetPlaybackRate(g_playerMotion, 1.0f);
                MOTI_SetPendingAnimation(g_playerMotion, 903);
            }
        } else {
            control->modeState = 1;
        }
        g_previousPlayerAnimationState = state;
        break;
    }
    case 3:
        control->modeState = 1;
        g_previousPlayerAnimationState = -1;
        break;
    }
    if (control->modeState && (control->modeState != 1 || (control->currentMode & 0xffff0000U) != 0x10000U || control->state != 1))
        return;
    if (control->state == 1)
        ProcessRequests(0);
    else if (control->state == 2)
        ProcessRequests(-1);
    control->state = 0;
}

uint32_t cpctGetRequestedAnimationId(MotionInformationWork *motion) {
    uint32_t animation;
    if (motion->pendingAnimId <= 0)
        animation = MOTI_GetCurrentAnimationId(motion);
    else
        animation = motion->pendingAnimId;
    return animation;
}

void ProcessRequestedAnimation(MotionInformationWork *motion, PlayerControlWork *control, int32_t index) {
    uint32_t animation;
    int32_t blendOut = 0;
    const int16_t offset = ((int16_t)(((uint32_t)(index)) * sizeof(PlayerMotionMetadata)));
    animation = ((const PlayerMotionMetadata *)(((const SHEN_BYTE *)(control->motionMetadata)) + offset))->animationId;
    if (index == 32 && (animation == 0 || animation == 89 || animation == 903))
        return;
    if (animation == 89 || animation == 903)
        animation = ((uint32_t)(navSelectIdleAnimation(&blendOut)));
    if (animation == cpctGetRequestedAnimationId(motion) && (motion->previousAnimId == 0xffffU || index == 32))
        return;
    MOTI_SetPlaybackRate(motion, ((const PlayerMotionMetadata *)(((const SHEN_BYTE *)(control->motionMetadata)) + offset))->playbackRate);
    motion->blendMode = 1;
    motion->blendFrameCount = 5;
    MOTI_SetPendingAnimation(motion, ((uint16_t)(animation)));
    if (blendOut)
        MOTI_SetFlags(motion, 0x80U);
}

void navBindPlayerCharacter(Character *character) {
    MotionInformationWork *const previous = g_playerMotion;
    g_playerCharacter = character;
    g_playerMotion = MOTN_getMOTM(character);
    g_playerRootNode = CHAR_GetTransformNode(character);
    g_playerNavigationClearanceRadius = CCOW_GetRadialExtent(character);
    if (!previous && g_playerMotion) {
        CPCT_SelectAnimationSet(0);
        ProcessRequestedAnimation(g_playerMotion, g_pControlPadController, 0);
    }
    g_previousPlayerNodeYaw = g_playerNodeYaw;
    g_playerNodeYaw = charaGetWorldYaw(character);
    COLS_SelectCharacterMapQuery(g_playerRootNode);
}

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
    control->retained016 = 0;
    control->retainedInput = 0;
    control->controlGate = -1;
    control->blockedCanControl = 0;
    control->state = 0;
    control->turnBurstAccum = 0.0f;
    control->turnIntensitySmoothed = 0.0f;
    control->runOverride = 0;
    control->idleLoopFrames = 0;
    control->idleLoopTarget = 1;
    control->savedBlendValid = 0;
    control->savedBlendMode = 1;
    control->savedBlendFrameCount = 5;
    control->cameraStickY = 0;
    control->cameraStickX = 0;
    control->stateFlags = 0;
    control->scriptState = 0;
    control->secondaryYawOffset = 0;
    control->navProbeYawLastStable = 0;
    control->desiredYaw = 0;
    control->inputYawDelta = 0;
    control->autoRotateYawDelta = 0;
    control->action = 0;
    control->contextActionState = 0;
    control->scriptControlState = 0;
    control->modeState = 0;
    control->currentMode = 0;
    control->committedTurnAccumYaw = 0;
    control->yawOffset = 0;
    control->startAnimationSpeed = 0.0f;
    control->speedAdjustWindow = 1.0f;
    control->speedTime = 0.0f;
    control->resetSpeedBlend = 1;
    control->applyDeferredTranslation = 0;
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
    control->ticksHeld = 0;
    control->busy = 0;
    control->navProbeYaw = 0;
    control->yawBlendBackTimer = 0;
    control->yawDriftTimer = 9999;
    control->footPlantingEnabled = 1;
    control->movementInputActive = 0;
    control->fightOnly = 0;
    control->resolvedMovementSpeed = 0.0f;
    control->inputMode = 0;
    control->walkVolumeGraceFrames = 9999;
    control->speedScale = 0.0f;
    control->areaId = 0;
    control->loadHoldActive = 0;
    control->sleepPromptPending = 0;
}

void CPCT_FilterInputState(InputSlot *input, int32_t mode) {
    if (!mode) {
        input->repeatedPresses = 0;
        input->pressedPriority = 0;
        input->previousHeld = 0;
        input->held = 0;
        input->rightStickY = 0;
        input->rightStickX = 0;
        input->triggers[1] = 0;
        input->triggers[0] = 0;
        input->leftStickY = 0x80;
        input->leftStickX = 0x80;
    } else if (mode == 1) {
        input->held &= 0xf1f9U;
        input->previousHeld &= 0xf1f9U;
        input->pressedPriority &= 0xf1f9U;
        input->repeatedPresses &= 0xf1f9U;
    } else if (mode == 2) {
        input->held = 0x200;
        input->previousHeld = 0x200;
        input->pressedPriority = 0x200;
        input->repeatedPresses = 0x200;
        input->rightStickY = 0;
        input->rightStickX = 0;
        input->triggers[1] = 0;
        input->triggers[0] = 0;
        input->leftStickY = 0x80;
        input->leftStickX = 0x80;
    }
}

void CPCT_FilterPlayerInput(int32_t mode) {
    InputSlot *input = &g_filteredPlayerInput;
    CPCT_FilterInputState(input, mode);
    input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
    if (input)
        CPCT_FilterInputState(input, mode);
}

void CPCT_UpdateLoadHoldInputLatch(PlayerControlWork *control) {
    int32_t hold;
    if (control->loadHoldActive) {
        hold = ((int32_t (*)())(SCEN_PollPlayerLoadHold))();
        if (hold) {
            ((void (*)())(navSkipNextCollisionCacheUpdate))();
            if (PADC_IsEntryCaptured(MAPCTRL_GetPadCaptureEntry())) {
                if (!g_cpctLoadHoldInputLatched)
                    CPCT_FilterPlayerInput(0);
                ((void (*)(int32_t))(SetModuleInputSuppressFrames))(1);
            } else
                hold = 0;
        } else
            control->loadHoldActive = 0;
        g_cpctLoadHoldInputLatched = hold;
    }
}

void ryoSetStateFlags(int32_t flags) {
    g_pControlPadController->stateFlags = ((int8_t)(flags));
}

void navSetLoadHold(int32_t enabled) {
    PlayerControlWork *control;
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (ryo && (control = ((PlayerControlWork *)(GetHeapMemoryForMODL(ryo, SHEN_NAME_VALUE(COMPONENT_CPCT)))))) {
        if (enabled)
            SCEN_ResetPlayerLoadHold();
        control->loadHoldActive = ((uint8_t)(enabled));
    }
}

void ryoSetInitialControl(Character *character, PlayerControlWork *playerControlWork) {
    SetShouldSleepFlag(1);
    navSetMovementEnabled(1);
    CPCT_ControlRequestedRuntimeObject(0);
    CPCT_ControlScheduledRuntimeObject(0, -1);
    CPCT_InitializeNavigation(character);
    CPCT_ClearCameraHeightFlag();
    CPCT_FilterPlayerInput(0);
    if (g_needsDestroyForSleepPrompt) {
        g_needsDestroyForSleepPrompt = 0;
        TMEXUtilities(3);
    }
}

void CPCT_Allocate(Character *character) {
    PlayerControlWork *const control =
        ((PlayerControlWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_CPCT), sizeof(PlayerControlWork), CPCT_Callback)));
    g_pControlPadController = ((PlayerControlWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CPCT))));
    g_playerMotion = nullptr;
    navBindPlayerCharacter(character);
    CPCT_Toggle(character);
    cpctSetDefaultIdle(control);
    ryoSetInitialControl(character, control);
}

int32_t CPCT_IsSearchOrInteractionInputActive() {
    if (SRCH_ExecuteCommand(3) < 0 && SRCH_ExecuteCommand(6) == 0 && camCtrlGetState() <= 0)
        return 0;
    return 1;
}

InputSlot *cpctRefreshInputFromPad(PlayerControlWork *control, PadCaptureEntry *pad) {
    InputSlot *input;
    uint32_t held;
    uint16_t directions;
    int32_t filterMode = 0;
    uint16_t currentHeld;
    uint16_t pressed;
    uint8_t trigger;
    int8_t stickX;
    int8_t stickY;
    control->previousInputYawLow = control->previousAutoRotateYawDelta;
    control->previousInputYawHigh = control->inputYawDelta8;
    input = PADC_GetInput(pad);
    directions = input->held & 0xf000U;
    held = directions;
    switch (g_directionChordState) {
    case 0:
        if (!(input->previousHeld & 0xf000U) && (directions == 0x4000U || directions == 0x8000U || directions == 0x2000U)) {
            g_directionChordState = 1;
            g_directionChordMask = directions;
            directions &= 0x1fffU;
        }
        break;
    case 1:
        if (g_directionChordMask & 0x4000U) {
            if ((held & 0x5000U) != 0x5000U && (held & 0x6000U) != 0x6000U)
                directions = 0x4000U;
        } else if (g_directionChordMask & 0x8000U) {
            if ((held & 0x9000U) != 0x9000U && (held & 0xa000U) != 0xa000U)
                directions = 0x8000U;
        } else if ((g_directionChordMask & 0x2000U) && (held & 0x6000U) != 0x6000U && (held & 0xa000U) != 0xa000U) {
            directions = 0x2000U;
        }
        g_directionChordState = 2;
        g_directionChordMask = 0;
        break;
    case 2:
        if (!held)
            g_directionChordState = 0;
        break;
    }
    input->held = (input->held & 0x0fffU) | directions;
    control->triggerHigh = input->triggers[GetDefaultTriggerLayout() ? 1 : 0];
    control->pressedPriorityDown = (input->pressedPriority & 0xf000U) == 0x2000U;
    filterMode = 0;
    if (g_pControlPadController->modeState) {
        switch (((uint16_t)(g_pControlPadController->currentMode))) {
        case 1:
        case 2:
        case 4:
        case 5:
            filterMode = 1;
            break;
        case 3:
            filterMode = 2;
            break;
        }
    }
    if (ShouldRun()) {
        const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        if (!FILM_IsUncovered(map->filmTask)) {
            filterMode = 1;
        } else if (control->busy) {
            if (ShouldRun())
                control->busy = 0;
            if (!filterMode)
                filterMode = 1;
        }
    } else if (control->busy) {
        if (ShouldRun())
            control->busy = 0;
        if (!filterMode)
            filterMode = 1;
    }
    switch (filterMode) {
    case 0:
        g_filteredPlayerInput = *input;
        break;
    case 1:
        g_filteredPlayerInput = *input;
        if (control->controlGate < 0 || (!CAME_IsCameraMoveActive() && !CPCT_IsSearchOrInteractionInputActive())) {
            g_filteredPlayerInput.repeatedPresses = 0;
            g_filteredPlayerInput.pressedPriority = 0;
            g_filteredPlayerInput.previousHeld = 0;
            g_filteredPlayerInput.held = 0;
        } else {
            uint16_t mask;
            if (control->tatehizaState) {
                mask = 0x204U;
            } else if ((input->held & 0x200U) || control->triggerHigh) {
                if (!CPCT_IsSearchOrInteractionInputActive()) {
                    mask = 0xf200U;
                } else {
                    control->yawOffset = 0;
                    control->committedTurnAccumYaw = 0;
                    mask = 0x200U;
                }
            } else if (control->triggerHigh) {
                mask = 0xf000U;
                control->pressedPriorityDown = 0;
            } else {
                mask = 0;
            }
            g_filteredPlayerInput.held &= mask;
            g_filteredPlayerInput.previousHeld &= mask;
            g_filteredPlayerInput.pressedPriority &= mask;
            g_filteredPlayerInput.repeatedPresses &= mask;
        }
        g_filteredPlayerInput.triggers[GetDefaultTriggerLayout() ? 0 : 1] = 0;
        input = &g_filteredPlayerInput;
        break;
    case 2:
        g_filteredPlayerInput.previousHeld &= g_filteredPlayerInput.held;
        if (!GetDefaultTriggerLayout()) {
            g_filteredPlayerInput.held &= 0x1040U;
            g_filteredPlayerInput.triggers[0] = 0;
        } else {
            g_filteredPlayerInput.held &= 0x1080U;
            g_filteredPlayerInput.triggers[1] = 0;
        }
        g_filteredPlayerInput.repeatedPresses = 0;
        g_filteredPlayerInput.pressedPriority = 0;
        input = &g_filteredPlayerInput;
        break;
    }
    if (control->ticksHeld > 0) {
        --control->ticksHeld;
        input->held &= 0x606U;
        input->previousHeld &= 0x606U;
        input->pressedPriority &= 0x606U;
        input->repeatedPresses &= 0x606U;
        input->triggers[1] = 0;
        input->triggers[0] = 0;
    } else if (((int32_t)(control->ticks)) <= 0) {
        input->held &= 0xf9f9U;
        input->previousHeld &= 0xf9f9U;
        input->pressedPriority &= 0xf9f9U;
        input->repeatedPresses &= 0xf9f9U;
    }
    currentHeld = input->held;
    pressed = input->pressedPriority;
    trigger = input->triggers[GetDefaultTriggerLayout() ? 0 : 1];
    control->inputYawDelta = currentHeld & 0x1000U ? -127 : currentHeld & 0x2000U ? 127 : 0;
    control->autoRotateYawDelta = currentHeld & 0x4000U ? -127 : currentHeld & 0x8000U ? 127 : 0;
    stickX = ((int8_t)(input->leftStickX - 128U));
    stickY = ((int8_t)(input->leftStickY - 128U));
    if (!g_playerLookRunSwapMode) {
        control->flags &= 0xfdffU;
        control->previousAutoRotateYawDelta = ((uint8_t)(control->autoRotateYawDelta));
        control->inputYawDelta8 = ((uint8_t)(control->inputYawDelta));
        control->cameraStickX = stickX;
        control->cameraStickY = stickY;
        control->lookYawUsesMovementInput = 0;
        control->lookPitchUsesMovementInput = 0;
        if (CPCT_IsLookInputRequested() && ((int8_t)(control->inputYawDelta)) && control->lookRunMode == 1) {
            control->cameraStickY = ((int8_t)(control->inputYawDelta));
            control->lookPitchUsesMovementInput = 1;
        }
    } else if (g_playerLookRunSwapMode == 1) {
        control->flags |= 0x200U;
        control->previousAutoRotateYawDelta = ((uint8_t)(stickX));
        control->inputYawDelta8 = ((uint8_t)(stickY));
        control->cameraStickX = ((int8_t)(control->autoRotateYawDelta));
        control->cameraStickY = ((int8_t)(control->inputYawDelta));
        control->lookYawUsesMovementInput = 1;
        control->lookPitchUsesMovementInput = 1;
    }
    control->wasRunning = control->isRunning;
    control->isRunning = control->numActiveFrames;
    control->numActiveFrames = trigger;
    if (control->flags & 4U) {
        if (control->controlMode == 2)
            control->numActiveFrames = !control->numActiveFrames && (g_playerMovementState == 0 || g_playerMovementState == 2) ? 0 : 0xffU;
        else
            control->numActiveFrames = !control->numActiveFrames && !control->previousAutoRotateYawDelta && !control->inputYawDelta8 ? 0 : 0xffU;
    } else if (control->flags & 2U) {
        if (control->numActiveFrames >= 0xbfU)
            control->numActiveFrames = 0xbfU;
    }
    control->pressedPriority = pressed;
    control->heldInput = currentHeld;
    control->inputSource = input;
    return input;
}

void CPCT_ProcessRequestedFlag(Character *character, PlayerControlWork *playerControlWork) {
    if (CPCT_ConsumeRequestedObject() && CPCT_IsRequestedObjectClear(character) && CPCT_ControlRequestedRuntimeObject(1))
        ;
}

void CPCT_UpdateAuthorSearchControl(PlayerControlWork *control) {
    if (CAME_GetOverrideActive() &&
        (control->previousAutoRotateYawDelta || control->inputYawDelta8 || control->numActiveFrames || control->cameraStickX || control->cameraStickY ||
            (control->pressedPriority & 0x200U))) {
        CAME_SetConversationInactive(0);
        SetNewAuthorGameState(0);
    }
}

bool CPCT_CanTriggerSleepEvent(PlayerControlWork *control, int32_t mode) {
    bool result = 0;
    switch (mode) {
    case 0:
        if (!(g_shouldSleep & 0x40U) && control->controlGate >= 0 && ((int32_t)(control->ticks)) >= 150 && ShouldRun() &&
            PADC_IsEntryCaptured(MAPCTRL_GetPadCaptureEntry()) && !CPCT_IsSearchOrInteractionInputActive() &&
            FILM_IsUncovered(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask) && !MAPCTRL_GetCameraResetGate()) {
            if (!GetScenarioFlagOrStat(0xb, 0x1ae) || GetScenarioFlagOrStat(0xb, 0x1b8))
                result = 1;
        }
        break;
    case 1:
        if (!(g_shouldSleep & 0x40U) && !TMEX_IsTimedModeActive() && !MAPCTRL_HasPendingModuleTransition())
            result = 1;
        break;
    }
    return result;
}

int32_t CPCT_CanApplyDeferredTranslation(MotionInformationWork *motion) {
    if (!motion->pendingAnimId && ((int32_t)(motion->currentAnimId)) >= 0)
        return 1;
    return 0;
}

void CPCT_PrepareMotionFlags(Character *character) {
    MotionInformationWork *const motion = g_playerMotion;
    if (!(motion->motionFlags & 0x40U))
        motion->motionFlags |= 0x40U;
    if ((motion->motionFlags & 8U) && !navHasActivePathTraversal())
        motion->motionFlags &= ~8U;
    if (motion->motionFlags & 0x20U)
        motion->motionFlags &= ~0x20U;
    if (!MOTM_IsActive(character))
        MOTM_SetActive(character, 1);
}

void CPCT_UpdateInputMode(PlayerControlWork *control) {
    uint32_t mode = 0;
    if (!PADC_IsEntryCaptured(MAPCTRL_GetPadCaptureEntry()))
        mode = 2U;
    if (((uint8_t)(UI_GetInputMode())) == 0)
        mode |= 0x20U;
    if (((uint8_t)(GetNotebookHelpOverrideActive())) != 0)
        mode |= 0x40U;
    if (control->controlMode == 2 && (control->inputMode & 0x60U) && !(mode & 0x60U) && !(mode & 2U))
        control->ticksHeld = 2;
    control->inputMode = mode;
}

void CPCT_Callback(Character *character, void *payload) {
    PlayerControlWork *const control = ((PlayerControlWork *)(payload));
    InputSlot *input;
    if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo != character)
        return;
    navBindPlayerCharacter(character);
    CPCT_PreparePlayerCollisionCache();
    CPCT_UpdateInputMode(control);
    UpdatePlayerAnimationState();
    ProcessTMEXState(control);
    CPCT_UpdateSleepSchedule(character, control);
    SCEN_UpdateTimedTransitionScheduler();
    CPCT_Process(control);
    CPCT_UpdateLoadHoldInputLatch(control);
    input = cpctRefreshInputFromPad(control, MAPCTRL_GetPadCaptureEntry());
    UpdatePlayerContextAction(character, control);
    if (ShouldRun() && GetPlayerSimpleStat(7) == 3)
        UpdateContextActionRootMotionTarget(character);
    if (control->controlGate < 0 && !g_pControlPadController->modeState) {
        control->flags &= 0xffa6U;
        return;
    }
    if (((uint16_t)(g_pControlPadController->currentMode)) == 2 || g_playerCameraControlMode == 6)
        return;
    if (((int32_t)(control->ticks)) < 99999)
        ++control->ticks;
    CPCT_UpdateAuthorSearchControl(control);
    if (control->applyDeferredTranslation && CPCT_CanApplyDeferredTranslation(g_playerMotion)) {
        navSynchronizeRootPosition(character, g_playerMotion);
        control->applyDeferredTranslation = 0;
    }
    if (control->controlMode == 0 || control->controlMode == 2)
        ryoUpdatePlayerControllerFrame(character, control, input);
    else if (control->controlMode == 3)
        ryoUpdateFollower(character, input);
    CPCT_ControlRequestedRuntimeObject(2);
    CPCT_ControlScheduledRuntimeObject(2, -1);
}

int32_t CPCT_GetInputFacingYaw(PlayerControlWork *control, int32_t baseYaw) {
    const float lateral = ((float)(-((int8_t)(control->previousAutoRotateYawDelta))));
    const float forward = ((float)(((int8_t)(control->inputYawDelta8))));
    const float epsilon = 0.001f;
    int32_t yaw;
    if (!(SHEN_FABS(forward) < epsilon) || !(SHEN_FABS(lateral) < epsilon))
        yaw = ((int32_t)(ArcTan2Fixed(forward, lateral) + ((uint32_t)(baseYaw)) + 0x4000U));
    else
        yaw = baseYaw;
    return ((int16_t)(yaw));
}

void CPCT_SetMotionMetadataAnimation(Character *character, int32_t index, uint32_t animation) {
    const int16_t offset = ((int16_t)(((uint32_t)(index)) * sizeof(PlayerMotionMetadata)));
    ((PlayerMotionMetadata *)(((SHEN_BYTE *)(g_pControlPadController->motionMetadata)) + offset))->animationId = animation;
}

int32_t CPCT_ConsumeRequestedObject() {
    PlayerControlWork *const control = g_pControlPadController;
    if (control == nullptr || !(control->flags & 0x40U))
        return 0;
    control->flags &= 0xffbfU;
    if (!ShouldRun() || SRCH_ExecuteCommand(3) >= 0 || camCtrlGetState() > 0)
        return 0;
    if (((uint8_t)(UI_GetInputMode())) == 0 || ((uint8_t)(GetNotebookHelpOverrideActive())) != 0)
        return 0;
    if (((uint8_t)(UI_IsActionMenuInactive())) == 0 || SAVE_GetScreenFlag() != 0)
        return 0;
    if (FILM_IsUncovered(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask))
        return 1;
    return 0;
}

void ProcessRequests(int32_t request) {
    MotionInformationWork *motion;
    PlayerControlWork *const control = g_pControlPadController;
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!ryo)
        return;
    motion = g_playerMotion;
    if (control->controlGate < 0 && request >= 0) {
        Vector3i rotation;
        Vector3i *angles;
        control->previousAutoRotateYawDelta = 0;
        control->inputYawDelta8 = 0;
        control->previousInputYawLow = 0;
        control->previousInputYawHigh = 0;
        control->autoRotateYawDelta = 0;
        control->inputYawDelta = 0;
        control->idleTurnMode = 0;
        control->idleTurnTimer = 0;
        control->idleTurnIntensity = 0;
        control->ticks = 0;
        control->yawBlendBackTimer = 0;
        control->navProbeYaw = charaGetWorldYaw(ryo);
        control->yawDriftTimer = 9999;
        control->footPlantingEnabled = 1;
        control->movementInputActive = 0;
        control->walkVolumeGraceFrames = 9999;
        g_playerMovementState = 0;
        g_inputStateHoldFrames = 0;
        g_pControlPadController->retainedInput = 0;

        angles = &rotation;
        CHAR_GetLocalRotation(ryo, angles);
        angles->z = 0;
        angles->x = 0;
        CHAR_SetLocalRotation(ryo, angles);
        MOTM_SetActive(ryo, 1);
        motion->pendingTurnEulerDelta.y = 0;
        motion->trackedNodeIndex = 10;
        switch (control->controlMode) {
        case 0:
        case 1:
        case 3: {
            uint8_t properties[3];
            if (MOTI_GetAnimationProperties(motion, properties))
                ProcessRequestedAnimation(motion, control, 0);
            control->tatehizaState = 0;
            control->applyDeferredTranslation = 0;
            break;
        }
        case 2:
            ryoBeginNavigationControl();
            control->applyDeferredTranslation = 0;
            if (MOTI_GetCurrentAnimationId(motion) == 80) {
                control->tatehizaState = 3;
            } else {
                control->tatehizaState = 0;
                switch (getNextAnimState_Internal(MOTI_GetCurrentAnimationId(motion))) {
                case 0:
                case 2:
                case 6:
                    break;
                default:
                    control->applyDeferredTranslation = 1;
                    break;
                }
            }
            break;
        }
        control->lookRunMode = 1;
        g_directionChordMask = 0;
        g_directionChordState = 0;
        g_turnInputLockoutFrames = 0;
        g_playerNodeYaw = 0;
        g_previousPlayerNodeYaw = 0;
        g_snapFailCounter = 0;
        CPCT_SaveMotionBlend(ryo, control, motion);
        CPCT_ApplyMotionResetFlags(ryo, motion);
    } else if (control->controlGate >= 0 && request < 0) {
        g_playerMovementState = 0;
        g_inputStateHoldFrames = 0;
        if (control->controlMode == 2)
            ryoUpdateTurnModeEx();
        motion->trackedNodeIndex = 10;
        g_pControlPadController->resetSpeedBlend = 1;
        MOTI_SetInterpolationAmount(g_playerMotion, 0.0f);
        motion->pendingTurnEulerDelta.y = 0;
        CPCT_RestoreMotionBlend(ryo, control, motion);
        control->yawOffset = 0;
        control->committedTurnAccumYaw = 0;
        CAME_SetDistanceOffset(0.0f);
        CAME_ResetFollowCameraNullsub();
    }
    control->controlGate = request;
}

void ryoReleaseControlBlock() {
    PlayerControlWork *const control = g_pControlPadController;
    control->blockedCanControl = 1;
    control->state = 1;
    CPCT_FilterPlayerInput(1);
}

void ryoBlockControl() {
    PlayerControlWork *const control = g_pControlPadController;
    control->blockedCanControl = 0;
    control->state = 2;
    g_tmexValHigh = 0;
}

bool ShouldRun() {
    Character *const ryo = ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo;
    if (ryo && g_pControlPadController) {
        const int32_t mode = g_playerCameraControlMode;
        if (mode == 0 || mode == 1)
            return g_pControlPadController->blockedCanControl == 1;
    }
    return false;
}

void CPCT_SetWalkVolumeFlag(int32_t enabled) {
    if (!((uint8_t)(enabled)))
        g_pControlPadController->flags &= 0xfffdU;
    else
        g_pControlPadController->flags |= 2U;
}

void CPCT_SetRunVolumeFlag(int32_t enabled) {
    if (enabled)
        g_pControlPadController->flags |= 4U;
    else
        g_pControlPadController->flags &= 0xfffbU;
}

void ryoSetContextActionsEnabled(int32_t enabled) {
    switch ((uint8_t)(enabled)) {
    case 0:
        g_pControlPadController->flags &= 0xfbffU;
        break;
    case 1:
        g_pControlPadController->flags |= 0x400U;
        break;
    }
}

#if SHENMUE_IS_S1
void RYO_NoOp_0() {
}
#endif

void navSetControlMode(int8_t mode) {
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (((uint8_t)(mode)) == 0)
        mode = 2;
    g_pControlPadController->controlMode = ((uint8_t)(mode));
    if (((uint8_t)(mode)) == 2)
        CPCT_InitializeNavigation(ryo);
}

void CPCT_BeginSleepFade() {
    ColourBlendPair fade;
    fade.interpolationFrames = 30;
    fade.colourA.red = 0;
    fade.colourA.green = 0;
    fade.colourA.blue = 0;
    fade.colourA.alpha = 0;
    fade.colourB.red = 255;
    fade.colourB.green = 0;
    fade.colourB.blue = 0;
    fade.colourB.alpha = 0;
    ConstructColours(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask, &fade, CONSTRUCT_COLOUR_MODE_VALUE(ApplyImmediately));
    shenExecuteAICACommand(0xaa0, 1, 30);
    shenExecuteAICACommand(0xaa0, 2, 30);
    shenExecuteAICACommand(0xaa0, 3, 30);
}

void CPCT_UpdateSleepSchedule(Character *character, PlayerControlWork *control) {
    int32_t hours;
    int16_t minutes;
    const SleepSaveTrainingState *menu = &(g_sleepSaveTrainingState);
    const uint32_t status = ((uint32_t)(menu->requested)) | ((menu->mode & 1) ? 0U : 2U) | ((menu->mode & 2) ? 0U : 4U);
    if (g_previousSleepMenuStatus != 7 && (status & 7U) == 7)
        SetShouldSleepFlag(3);
    g_previousSleepMenuStatus = ((uint8_t)(status & 7U));
    hours = ((int8_t)(g_currentDateTime.hours));
    if (hours < 8)
        hours += 24;
    minutes = ((int16_t)(hours * 60 + ((int8_t)(g_currentDateTime.minutes))));
    if (!(g_shouldSleep & 2U)) {
        if (!(g_shouldSleep & 1U)) {
            if (MOD_BEDTIME_ENABLED() && !(g_shouldSleep & 4U) && g_sleepPromptWindowStartMinutes <= minutes && minutes <= g_sleepPromptWindowEndMinutes &&
                CPCT_CanTriggerSleepEvent(control, 0)) {
                g_shouldSleep |= 4U;
                ryoRequestNewMode(1);
                ryoBlockControl();
                CPCT_ControlScheduledRuntimeObject(1, 0);
                control->sleepPromptPending = 1;
            }
            if ((g_shouldSleep & 8U) && SCEN_IsActiveRuntimeObjectReady()) {
                g_shouldSleep |= 1U;
                TMEX_SetDateWindowVisible(0);
                CPCT_BeginSleepFade();
            } else if (MOD_BEDTIME_ENABLED() && !(g_shouldSleep & 8U) && !(g_shouldSleep & 0x10U) && g_forcedSleepWindowStartMinutes <= minutes &&
                minutes <= g_forcedSleepWindowEndMinutes && CPCT_CanTriggerSleepEvent(control, 1)) {
                if (!(g_shouldSleep & 0x10U) && TMEXUtilities(2))
                    g_shouldSleep |= 0x10U;
            } else if (!(g_shouldSleep & 0x10U) || (g_shouldSleep & 8U)) {
                if (minutes > 539 && minutes < 1320)
                    g_shouldSleep &= 0x40U;
            } else if (g_tmex_val == 0) {
                SetScenarioFlagOrStat(12, 800, 0);
                SetScenarioFlagOrStat(12, 0xc2, 0);
                g_shouldSleep |= 8U;
                CPCT_ControlScheduledRuntimeObject(1, 1);
            } else if ((g_tmex_val == 2 || g_tmex_val == 3 || g_tmex_val == 4) && (minutes < g_forcedSleepWindowStartMinutes || (g_shouldSleep & 0x40U))) {
                TMEXUtilities(3);
                g_shouldSleep &= 0xefU;
            }
        } else {
            if (!FILM_IsColourFadeActive(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask)) {
                TMEXUtilities(3);
                if (g_areaId == control->areaId)
                    DetermineActNum();
                else
                    navMoveToHome();
                g_shouldSleep = (g_shouldSleep & 0xfeU) | 2U;
                FinalizeSleepFlags(&g_shouldSleep);
            }
        }
    }
    if (control->sleepPromptPending) {
        if (!SCNF_GetConversationBusyFlags()) {
            control->sleepPromptPending = 0;
            ryoReleaseControlBlock();
        } else if (g_pControlPadController) {
            g_pControlPadController->busy = 1;
        }
    }
}

#pragma inline(ryoPublishTurnYawOffset)
void ryoPublishTurnYawOffset(int32_t yaw) {
    g_playerMotion->headLookAngleCommand = 0x800;
    CAME_SetTurnYawOffset(((int32_t)(0U - ((uint32_t)(yaw)))));
}

void CPCT_UpdateNavigationCamera() {
    float distance = 0.79999995f;
    if (GetPlayerAnimationState() == 6)
        distance = 1.1999999f;
    CAME_SetDistanceOffset(distance);
}

bool CPCT_ProbeOffsetFacing(const Vector3 *position, int32_t yaw, Vector3 *output, float distance) {
    Vector3 offset;
    yaw = ((int16_t)(yaw - 0x8000));
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = distance;
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(yaw);
    Matrix4x4_Transform(&offset, output);
    Matrix4x4_Pop(1);
    output->x += position->x;
    output->y += position->y;
    output->z += position->z;
    return navIsPlayerProbeValid(output, g_playerNavigationClearanceRadius);
}

bool cpctValidateAndSetYawDeltaFromEntityPosition(PlayerControlWork *control) {
    int32_t yaw;
    bool result;
    Vector3 position;
    Vector3 probe;
#if MATCHING
    volatile int32_t yawHome;
#endif
    CHAR_GetPosition(g_playerCharacter, &position);
#if MATCHING
    yawHome = yaw = g_pControlPadController->secondaryYawOffset;
#else
    yaw = g_pControlPadController->secondaryYawOffset;
#endif
    result = CPCT_ProbeOffsetFacing(&position, yaw, &probe, 0.099999994f);
    control->facingProbeClear = result;
    return result;
}

bool cpctUpdateFacingFromNavAndYawDelta(PlayerControlWork *control, int32_t unused) {
    Vector3 position;
#if MATCHING
    volatile bool compareBoth = false;
    volatile bool probeClear;
    volatile int32_t maximumSnap = 0;
#else
    bool compareBoth = false;
    bool probeClear;
    int32_t maximumSnap = 0;
#endif
    int32_t delta;
    int32_t second;
    int32_t candidate;
    int32_t original;
    bool found;
    int32_t alternate;
    int32_t facing;
    probeClear = cpctValidateAndSetYawDeltaFromEntityPosition(&((*control)));
    facing = charaGetWorldYaw(g_playerCharacter);
    if ((control->heldInput & 0x200U) || control->triggerHigh > 0) {
        control->facingYawDelta = maximumSnap;
        control->newYaw = (int16_t)facing;
        control->enableNavYawRecompute = 0;
        return false;
    }
    CHAR_GetPosition(g_playerCharacter, &position);
    maximumSnap = 0x71c;
    if (CPCT_IsLookInputRequested() || g_turnInputLockoutFrames > 0) {
        switch (g_playerMovementState) {
        case 5:
        case 6:
        case 14:
        case 15:
        case 20:
        case 21:
            original = g_pControlPadController->desiredYaw;
            break;
        default:
            maximumSnap = 0x31c7;
            original = !probeClear || (control->inputYawDelta > 0 && !control->autoRotateYawDelta) ? g_pControlPadController->secondaryYawOffset :
                                                                                                      g_pControlPadController->desiredYaw;
        }
    } else {
        const int32_t animation = GetPlayerAnimationState();
        if (animation == 6 || animation == 2 || animation == 3) {
            original = g_pControlPadController->desiredYaw;
            alternate = g_pControlPadController->secondaryYawOffset;
            compareBoth = true;
        } else {
            original = g_pControlPadController->secondaryYawOffset;
        }
    }
    candidate = original;
    found = navFindNarrowLegalFacing(&position, ((int16_t)(original - 0x8000)), &candidate);
    if (compareBoth && found) {
        second = ((int16_t)(alternate - original));
        if (second > 0x4000)
            alternate = ((int16_t)(original + 0x4000));
        else if (second < -0x4000)
            alternate = ((int16_t)(original - 0x4000));

        found = navFindNarrowLegalFacing(&position, ((int16_t)(alternate - 0x8000)), &second);
    }
    if (found) {
        delta = ((int16_t)(candidate - facing - 0x8000));
        if (!probeClear && CPCT_IsLookInputRequested()) {
            const int32_t magnitude = delta < 0 ? -delta : delta;
            if (magnitude > maximumSnap && control->inputYawDelta < 1)
                found = false;
        }
    } else
        delta = 0;
    if (!found && g_playerMovementState != 5 && g_playerMovementState != 6 && g_playerMovementState != 14 && g_playerMovementState != 21 &&
        GetPlayerAnimationState() != 10 && navGetPathState() != 1 && (!navGetTurnConstraintActive() || !navGetSpeedConstraintActive())) {
        if (((int8_t)(control->inputYawDelta8)) < 0 || (((int8_t)(control->inputYawDelta8)) <= 0 && control->numActiveFrames)) {
            delta = navGetSpeedConstraintActive() ? ((int16_t)(navGetPathFacingYaw() - facing)) : 0;
            found = true;
        }
    }
    control->facingYawDelta = delta;
    control->newYaw = ((int16_t)(facing + delta));
    control->enableNavYawRecompute = found;
    return found;
}

void ryoUpdateMovementStateInternal(PlayerControlWork *control, InputSlot *inputSlot) {
    int32_t facing;
    bool found;
    const int32_t previous = g_playerMovementState;
    const int32_t animation = GetPlayerAnimationState();
    bool commit = false;
    if (g_turnInputLockoutFrames > 0)
        --g_turnInputLockoutFrames;
    facing = g_pControlPadController->secondaryYawOffset;
    if (animation != 10)
        control->fightOnly = 0;
    switch (animation) {
    case 2:
    case 3:
    case 6:
    case 7:
        if (control->inputYawDelta > 0) {
            if (!control->autoRotateYawDelta) {
                if ((((int16_t)(g_playerMotion->extractedYaw - facing)) < 0 ? -((int16_t)(g_playerMotion->extractedYaw - facing))
                                                                              : ((int16_t)(g_playerMotion->extractedYaw - facing))) > 0x6000 ||
                    ryoIsIdleRootVariant()) {
                    if (g_snapFailCounter < 3)
                        ++g_snapFailCounter;
                    else
                        g_playerMovementState = 4;
                    return;
                }
            }
        }
        break;
    case 1:
    case 5:
        if (g_playerMovementState == 15 || g_playerMovementState == 20) {
            if (MOTI_IsAnimationComplete(g_playerMotion)) {
                g_snapFailCounter = 0;
                return;
            }
        }
        break;
    case 10:
        if (navGetActiveAnimationFrames() <= 15)
            break;
    case 0:
        if (control->inputYawDelta > 0) {
            if (!control->autoRotateYawDelta) {
                if ((((int16_t)(g_playerMotion->extractedYaw - facing)) < 0 ? -((int16_t)(g_playerMotion->extractedYaw - facing))
                                                                              : ((int16_t)(g_playerMotion->extractedYaw - facing))) > 0x6000 &&
                    !CPCT_IsLookInputRequested() && g_playerMovementState != 14 && g_playerMovementState != 6 && g_playerMovementState != 5) {
                    g_playerMovementState = 13;
                    g_snapFailCounter = 0;
                    return;
                }
            }
        }
        break;
    }
    g_snapFailCounter = 0;
    found = cpctUpdateFacingFromNavAndYawDelta(control, animation);
    if (control->inputYawDelta || control->autoRotateYawDelta || navIsMovementBlendActive()) {
        if (!g_playerMovementState)
            g_inputStateHoldFrames = 0;
        if (CPCT_IsLookInputRequested()) {
            control->allowTurnInPlace = (found && !control->inputYawDelta8 && !control->numActiveFrames &&
                                            (g_playerMovementState == 5 || g_playerMovementState == 6 || g_playerMovementState == 14)) ||
                    !found
                ? 1
                : 0;
        } else {
            control->allowTurnInPlace = 0;
        }
        if (((int8_t)(control->allowTurnInPlace)) == 1 && control->autoRotateYawDelta)
            g_turnInputLockoutFrames = 2;
        if (found && (control->inputYawDelta < 0 || control->numActiveFrames > 0)) {
            switch (g_playerMovementState) {
            case 5:
            case 6:
            case 14:
            case 21:
                if (CPCT_IsRunRequested())
                    g_playerMovementState = 20;
                else if (control->inputYawDelta < 0 || control->numActiveFrames > 0)
                    g_playerMovementState = 15;
                else
                    g_playerMovementState = 15;
                break;
            case 15:
            case 20:
                if (found) {
                    if (CPCT_IsRunRequested() && !(2.0f > navGetInputSpeed()) && navGetPreviousHitSource() != 2)
                        g_playerMovementState = 19;
                    else
                        g_playerMovementState = 3;
                } else if (navGetPreviousHitSource() == 2) {
                    g_playerMovementState = 15;
                } else {
                    g_playerMovementState = 0;
                }
                break;
            default:
                if (found && !ryoIsNavigationTransitionActive()) {
                    if ((animation == 2 || animation == 6) && CCOW_HasComponent(g_playerCharacter) &&
                        0.0009999999f > g_pControlPadController->resolvedMovementSpeed)
                        g_playerMovementState = 0;
                    else if (CPCT_IsRunRequested() && !(2.0f > navGetInputSpeed()) && navGetPreviousHitSource() != 2)
                        g_playerMovementState = 19;
                    else
                        g_playerMovementState = 3;
                } else {
                    g_playerMovementState = 0;
                }
                break;
            }
        } else {
            if (animation == 11 || animation == 0 || (animation == 10 && (control->yawOffset || control->committedTurnAccumYaw))) {
                if (control->autoRotateYawDelta < 0) {
                    if (((int8_t)(control->allowTurnInPlace)) == 1) {
                        if (g_playerMovementState == 14 && g_inputStateHoldFrames < 5 && g_lastNonHoldMovementState == 5)
                            commit = true;
                        else if (g_playerMovementState == 5 || g_playerMovementState == 6 || g_playerMovementState == 14)
                            g_playerMovementState = 5;
                        else
                            g_playerMovementState = 5;
                    } else if (g_playerMovementState == 5 || g_playerMovementState == 6 || g_playerMovementState == 14) {
                        g_playerMovementState = 15;
                    } else if (ryoIsNavigationTransitionActive()) {
                        g_playerMovementState = 0;
                    } else {
                        g_playerMovementState = 3;
                    }
                } else if (control->autoRotateYawDelta > 0) {
                    if (((int8_t)(control->allowTurnInPlace)) == 1) {
                        if (g_playerMovementState == 14 && g_inputStateHoldFrames < 5 && g_lastNonHoldMovementState == 6)
                            commit = true;
                        else if (g_playerMovementState == 5 || g_playerMovementState == 6 || g_playerMovementState == 14)
                            g_playerMovementState = 6;
                        else
                            g_playerMovementState = 6;
                    } else if (g_playerMovementState == 5 || g_playerMovementState == 6 || g_playerMovementState == 14) {
                        g_playerMovementState = 15;
                    } else if (ryoIsNavigationTransitionActive()) {
                        g_playerMovementState = 0;
                    } else {
                        g_playerMovementState = 3;
                    }
                } else if (g_playerMovementState == 5 || g_playerMovementState == 6) {
                    g_playerMovementState = 15;
                } else if (g_playerMovementState == 14) {
                    g_playerMovementState = 14;
                    if (g_inputStateHoldFrames > 4 && animation != 10)
                        commit = true;
                } else {
                    g_playerMovementState = 0;
                }
            } else if (MOTI_GetCurrentAnimationId(g_playerMotion) == 1071 || MOTI_GetCurrentAnimationId(g_playerMotion) == 1076) {
                g_playerMovementState = 0;
            } else if (g_playerMovementState == 3 || g_playerMovementState == 19) {
                if (!found)
                    g_playerMovementState = 0;
            } else if (!found || ryoIsNavigationTransitionActive()) {
                g_playerMovementState = 0;
            } else {
                g_playerMovementState = 3;
            }
            g_lastMovementFacingYaw = facing;
        }
    } else {
        switch (g_playerMovementState) {
        case 2:
            g_playerMovementState = 1;
            break;
        case 18:
            g_playerMovementState = 3;
            break;
        case 5:
        case 6:
            g_inputStateHoldFrames = 0;
            g_playerMovementState = 14;
            break;
        case 21:
            g_playerMovementState = 15;
            break;
        case 14:
            if (g_inputStateHoldFrames > 4 && animation != 10)
                commit = true;
            break;
        case 13:
            break;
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
    case 21:
        CPCT_PublishLookTurn(control);
        break;
    case 5:
        if (g_framePresentationPermission > 0)
            control->yawOffset = ((int16_t)(control->yawOffset + 600));
        else if (g_framePresentationPermission < 0)
            control->yawOffset = ((int16_t)(control->yawOffset + 500));
        g_inputStateHoldFrames = 0;
        CPCT_PublishLookTurn(control);
        break;
    case 6:
        if (g_framePresentationPermission > 0)
            control->yawOffset = ((int16_t)(control->yawOffset - 600));
        else if (g_framePresentationPermission < 0)
            control->yawOffset = ((int16_t)(control->yawOffset - 500));
        g_inputStateHoldFrames = 0;
        CPCT_PublishLookTurn(control);
        break;
    case 15:
    case 20:
        CPCT_PublishLookTurn(control);
        if (!CPCT_IsLookInputRequested() && animation != 10) {
            control->blockedResolveTurnAccumYaw = control->yawOffset;
            control->yawOffset = 0;
            control->committedTurnAccumYaw = 0;
        } else {
            g_playerMovementState = 14;
        }
        break;
    case 13:
        break;
    case 0:
        if (((int8_t)(control->allowTurnInPlace)) == 1 && animation == 10 && MOTI_GetCurrentAnimationId(g_playerMotion) != 1071 &&
            MOTI_GetCurrentAnimationId(g_playerMotion) != 1076)
            CPCT_PublishLookTurn(control);
        control->movementInputActive = control->inputYawDelta < 0 || control->numActiveFrames > 0 ? 1 : 0;
        break;
    default:
        if (animation == 2 || animation == 6)
            control->yawOffset = 0;
        break;
    }
    if (animation == 1) {
        ryoPublishTurnYawOffset(control->desiredFacingYaw - charaGetWorldYaw(g_playerCharacter));
    }
    if (commit) {
        if (control->yawOffset > 0)
            g_playerMovementState = 11;
        else
            g_playerMovementState = 12;
        if (!control->committedTurnAccumYaw)
            control->committedTurnAccumYaw = control->yawOffset;
        control->turnCommitCanMove = control->autoRotateYawDelta ? 0 : 1;
    } else if ((g_playerMovementState == 0 || g_playerMovementState == 11 || g_playerMovementState == 12) && !control->autoRotateYawDelta) {
        control->turnCommitCanMove = 1;
    }
    if (g_playerMovementState == previous)
        ++g_inputStateHoldFrames;
    else
        g_inputStateHoldFrames = 0;
    if (g_playerMovementState != 14 && g_playerMovementState != 21)
        g_lastNonHoldMovementState = g_playerMovementState;
}

void navSynchronizeRootPosition(Character *character, MotionInformationWork *motion) {
    Vector3 position;
    float height;
    CHAR_SetWorldYaw(character, MOTI_GetExtractedYaw(motion));

    CHAR_GetPosition(character, &position);
    height = position.y;
    MOTI_GetCurrentRootPosition(motion, &position);
    position.y = height;
    CHAR_SetWorldPosition(character, &position);
}

#if defined(SHENMUE_TARGET_S1_DC_JP)
int32_t navGetPlayerMovementState() {
    return g_playerMovementState;
}
#endif

int32_t ComputeLateralClearanceYaw(PlayerControlWork *control, float maxSpeed, int32_t yaw) {
    float width;
    int32_t direction;
    float sine;
    float forward;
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
    bool positive;
    bool negative;
    float reach;
    int32_t result;
    if (!(maxSpeed < 10.0f) || navGetPreviousHitKind() != 1) {
        control->currentFrameCount = 0;
        return 0;
    }
    width = CCOW_GetRadialExtent(g_playerCharacter) + -0.01f;

    if (navGetMovementYawOffset() < 0)
        direction = -navGetMovementYawOffset();
    else
        direction = navGetMovementYawOffset();
    sine = SinFixed(direction);
    if (SHEN_FABS(sine) < 1.1920929e-07f)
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
        if (positive)
            reach = 0.5f;
        else
            reach = 4.0f;
        navGetOffsetPoint(&aheadLeft, yaw + 0x31c7, &leftPositive, reach);
        navGetOffsetPoint(&aheadRight, yaw + 0x31c7, &rightPositive, reach);
        navGetOffsetPoint(&aheadLeft, yaw - 0x31c7, &leftNegative, reach);
        navGetOffsetPoint(&aheadRight, yaw - 0x31c7, &rightNegative, reach);
        positive = CEWP_SegmentBlocked(&left, &leftPositive) || CEWP_SegmentBlocked(&right, &rightPositive);
        negative = CEWP_SegmentBlocked(&left, &leftNegative) || CEWP_SegmentBlocked(&right, &rightNegative);
    }
    if (!positive && !negative) {
        control->currentFrameCount = 0;
        result = 0;
    } else if (positive && negative) {
        control->currentFrameCount = 1;
        result = 0;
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
    const int32_t limit = 0x31c7;
    const float one = 1.0f;
    int32_t target;
    int32_t magnitude;
    float speed;
    float ratio;
    float scale;
    int32_t result;
    float radius;
    float distance;
    float threshold;
    int32_t direction;
    int32_t adjust;
    int32_t smooth;
    int32_t lateral;
    float reach;
    switch (firstGear) {
    case 0:
        threshold = 2.0f;
        break;
    case 1:
    default:
        threshold = one;
        break;
    }
    direction = navGetMovementYawOffset();
    adjust = ComputeLateralClearanceYaw(&((*control)), navGetLastProbeDistance(), navGetMovementBaseYaw());
    if ((direction > 0 && direction < limit && adjust > 0) || (direction < 0 && direction > -limit && adjust < 0) || !adjust) {
        smooth = 0;
        adjust = direction;
        lateral = 0;
        reach = navGetLateralDistance();
    } else {
        smooth = 1;
        lateral = 1;
        reach = navGetLastProbeDistance() * SinFixed(limit);
    }
    control->lateralSnapYaw = adjust ? adjust : direction;
    if ((adjust > 0 && ((int8_t)(control->previousAutoRotateYawDelta)) > 0) || (adjust < 0 && ((int8_t)(control->previousAutoRotateYawDelta)) < 0))
        adjust = 0;
    target = adjust + navGetMovementBaseYaw();
    magnitude = adjust < 0 ? -adjust : adjust;
    if (magnitude > limit) {
        int32_t facingMagnitude;
        if (((int16_t)(target - ((int32_t (*)())(navGetFacingYaw))())) < 0)
            facingMagnitude = -((int16_t)(target - ((int32_t (*)())(navGetFacingYaw))()));
        else
            facingMagnitude = ((int16_t)(target - ((int32_t (*)())(navGetFacingYaw))()));
        if (facingMagnitude > limit)
            goto reject;
    }
    if (!(threshold > reach) || !(5.0f > navGetLastProbeDistance())) {
    reject:
        control->turnAdjustSmoothed = 0;
        control->currentFrameCount = 1;
        result = 0;
    } else {
        control->currentFrameCount = adjust < 0 ? 3 : 2;
        speed = ryoUpdateCachedStates();
        if (SHEN_FABS(speed) < 1.1920929e-07f) {
            control->turnAdjustSmoothed = 0;
            return 0;
        }
        ratio = navGetLastProbeDistance() / speed;
        if (ratio > 0.0f) {
            const float inverse = one / ratio;
            scale = one > inverse ? inverse : one;
        } else
            scale = one;
        result = (int32_t)(((float)(((int16_t)(target - yaw)))) * scale);
        if (smooth) {
            const int32_t previous = control->turnAdjustSmoothed;
            result = ((int16_t)(previous + (int32_t)(((float)(((int16_t)(result - previous)))) * 0.19999999f)));
            control->turnAdjustSmoothed = result;
        }
        control->speedScale = 0.0f;
        if (!lateral) {
            radius = CCOW_GetRadialExtent(g_playerCharacter);
            distance = navProbeDesiredYaw(yaw, yaw + result, radius);
            control->speedScale = distance;
            if (navGetLastProbeDistance() > distance)
                result = 0;
        }
    }
    return result;
}

int32_t CPCT_CanRecomputeNavigationYaw(PlayerControlWork *control) {
    const int32_t animation = GetPlayerAnimationState();
    if (animation == 1 || animation == 2 || animation == 3 || animation == 5 || animation == 6 || animation == 7)
        return control->autoRotateYawDelta == 0 && control->inputYawDelta <= 0 ? 1 : 0;
    return 0;
}

void ryoGetYaw_0(Character *character, PlayerControlWork *control) {
    int32_t yaw;
    const int32_t animation = GetPlayerAnimationState();
    int32_t mode;
    if (!ryoIsNavigationTransitionActive() && g_playerMovementState != 4 && ryoGetCurrentTurnMode() != 14 &&
        (g_playerMovementState != 0 || (animation != 2 && animation != 6 && animation != 3 && animation != 7))) {
        if (g_playerMovementState == 14)
            mode = 4;
        else if (control->previousAutoRotateYawDelta || control->inputYawDelta8)
            mode = 0;
        else if (animation == 3 || animation == 7)
            mode = 1;
        else
            mode = g_playerMotion->previousAnimId == 0xffffU ? 3 : 2;
    } else {
        mode = 1;
    }

    switch (mode) {
    case 0:
        yaw = CPCT_GetInputFacingYaw(control, -control->cameraAccumulatedYaw);
        break;
    case 1:
        yaw = g_cameraAccumulatedYawSample;
        break;
    case 2:
        yaw = g_playerMotion->extractedYaw;
        break;
    case 3:
        yaw = charaGetWorldYaw(character);
        break;
    case 4:
        yaw = ((int16_t)(charaGetWorldYaw(character) + ((int16_t)(control->yawOffset))));
        break;
    default:
        yaw = mode;
        break;
    }
    g_cameraAccumulatedYawSample = yaw;
    control->secondaryYawOffset = yaw;
}

int32_t navGetFacingYaw() {
    return g_pControlPadController->secondaryYawOffset;
}

bool CPCT_IsIdleTurnModeActive(PlayerControlWork *control) {
    return (int8_t)control->idleTurnMode != 0;
}

void ryoUpdateControllerInputPhase1(Character *character2, PlayerControlWork *control) {
    const MapControlData *map;
    Character *character;
    MotionInformationWork *motion;
    int32_t adjust;
    int32_t yaw;
    int32_t target;
    int32_t velocity;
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
    case 20:
    case 21:
        control->desiredYaw = ((int16_t)(yaw + ((int16_t)(control->yawOffset))));
        control->hasNavProbeYawTarget = 1;
        control->turnVelocity = 0;
        return;
    }
    switch (GetPlayerAnimationState()) {
    case 4:
        control->desiredYaw = motion->extractedYaw;
        control->hasNavProbeYawTarget = 0;
        control->turnVelocity = 0;
        return;
    case 10:
        if (!CPCT_IsLookInputRequested() || MOTI_GetCurrentAnimationId(motion) == 1071 || MOTI_GetCurrentAnimationId(motion) == 1076) {
            control->desiredYaw = motion->extractedYaw;
            control->hasNavProbeYawTarget = 0;
        } else {
            control->desiredYaw = ((int16_t)(yaw + ((int16_t)(control->yawOffset))));
            control->hasNavProbeYawTarget = 1;
        }
        control->turnVelocity = 0;
        return;
    case 1:
    case 5: {
        int32_t animation;
        int32_t command;
        MOTM_GetChannelState(character, 0, &command);
        animation = MOTI_GetCurrentAnimationId(motion);
        if (command || animation == 1307 || animation == 1308 || animation == 1309 || animation == 1310) {
            control->desiredYaw = motion->extractedYaw;
            return;
        }
        if (control->autoRotateYawDelta)
            return;
        control->desiredYaw = ((int16_t)(yaw + ((int16_t)(control->yawOffset))));
        control->hasNavProbeYawTarget = 1;
        control->turnVelocity = 0;
        return;
    }
    case 2:
    case 3:
    case 6:
    case 7: {
        int32_t turnMode;
        if (ryoIsIdleRootVariant() && control->inputYawDelta > 0 && !control->autoRotateYawDelta) {
            control->hasNavProbeYawTarget = 1;
            control->turnVelocity = 0;
            return;
        }
        turnMode = ryoGetCurrentTurnMode();
        if (turnMode == 14 || turnMode == 16) {
            control->hasNavProbeYawTarget = 1;
            control->turnVelocity = 0;
            return;
        }
        break;
    }
    }
    control->currentFrameCount = 0;
    control->idleTurnCounter = 0;
    if (ryoIsNavigationTransitionActive() ||
        (!control->previousAutoRotateYawDelta && ((int8_t)(control->inputYawDelta8)) <= 0 && !CPCT_IsIdleTurnModeActive(control))) {
        if (control->numActiveFrames >= 0xc0U)
            adjust = ryoComputeTurnAngleAdjust(&((*control)), yaw, false);
        else
            adjust = ryoComputeTurnAngleAdjust(&((*control)), yaw, true);
        control->desiredYaw = ((int16_t)(yaw + adjust));
        control->hasNavProbeYawTarget = 1;
        control->turnVelocity = 0;
        control->turnAngleAdjustment = adjust;
        return;
    }
    adjust = ryoComputeTurnAngleAdjust(&((*control)), yaw, true);
    target = ((int16_t)(CPCT_GetInputFacingYaw(control, -control->cameraAccumulatedYaw) - yaw));
    if (((int8_t)(control->previousAutoRotateYawDelta)) < 0) {
        if (target < 0)
            target += 0x10000;
    } else if (((int8_t)(control->previousAutoRotateYawDelta)) > 0 && target > 0) {
        target -= 0x10000;
    }
    velocity = 0;
    if ((control->idleTurnMode || control->hasNavProbeYawTarget) && !CPCT_IsLookInputRequested()) {
        float targetValue;
        float result;
        float step;
        float maximum;
        float bound;
        if (navGetMovementAnimationFrames() < 10 && (control->autoRotateYawDelta || control->idleTurnMode == 1 || control->idleTurnMode == 2)) {
            *((uint8_t *)(&control->idleTurnActive)) = 1;
            step = 182.0f;
            maximum = 1274.0f;
            bound = 546.0f;
            if (!navGetMovementAnimationFrames()) {
                control->idleTurnTimer = 0;
                control->idleTurnIntensity = 0;
                control->idleTurnMode = control->autoRotateYawDelta < 0 ? 1 : 2;
            }
            if (control->idleTurnMode) {
                if (control->inputYawDelta < 0)
                    control->idleTurnIntensity = 1;
                else if (control->inputYawDelta > 0)
                    control->idleTurnIntensity = 2;
                if (control->idleTurnIntensity == 1) {
                    target = 0x71c;
                    maximum = 546.0f;
                } else if (control->idleTurnIntensity == 2) {
                    target = 0x2000;
                    maximum = 2548.0f;
                } else {
                    target = 0x1555;
                    maximum = 1274.0f;
                }
                if (control->idleTurnMode == 1)
                    target = 0x1555;
                else if (control->idleTurnMode == 2)
                    target = -0x1555;
            }
        } else {
            int32_t magnitude;
            int32_t direction;
            *((uint8_t *)(&control->idleTurnActive)) = 1;
            magnitude = target < 0 ? -target : target;
            if (MOTI_GetInterpolationAmount(motion) > 0.5f) {
                step = 43.0f;
                maximum = magnitude < 0x3555 ? 291.0f : 728.0f;
            } else {
                step = 145.0f;
                maximum = magnitude < 0x2000 ? 262.0f : 728.0f;
            }

            if (navGetMovementYawOffset() < 0)
                direction = -navGetMovementYawOffset();
            else
                direction = navGetMovementYawOffset();
            if (direction >= 0x1555 && !(navGetLateralDistance() > 0.5f)) {
                float change;
                float ramp = (-navGetLateralDistance() + 0.59999996f) / 0.5f;
                if (ramp > 1.0f)
                    ramp = 1.0f;
                change = 1456.0f - maximum;
                maximum = SHEN_DC_FMAF(ramp, change, maximum);
            }
            bound = 145.0f;
        }
        targetValue = ((float)(target));

        if (target >= 0) {
            if (control->turnVelocity <= 0 && !(bound > targetValue)) {
                result = bound;
            } else {
                const float accelerated = ((float)(control->turnVelocity)) + step;
                const float ceiling = accelerated > maximum ? maximum : accelerated;
                result = ceiling > targetValue ? targetValue : ceiling;
            }
        } else if (control->turnVelocity >= 0 && !(targetValue > -bound)) {
            result = -bound;
        } else {
            const float accelerated = ((float)(control->turnVelocity)) - step;
            const float floor = -maximum > accelerated ? -maximum : accelerated;
            result = targetValue > floor ? targetValue : floor;
        }
        velocity = TruncateToInt32(result);
    } else {
        adjust = 0;
    }
    control->hasNavProbeYawTarget = 1;
    control->turnVelocity = velocity;
    if (g_framePresentationPermission > 0)
        velocity = ((int32_t)(((float)(velocity)) * 1.1875f));
    else if (g_framePresentationPermission == 0)
        velocity = ((int32_t)(((float)(velocity)) * 0.0625f));
    control->desiredYaw = ((int16_t)(yaw + velocity + adjust));
    control->turnAngleAdjustment = adjust;
}

void ryoUpdateControllerInputPhase2(Character *character, PlayerControlWork *control) {
    if (g_playerMovementState == 14 || g_playerMovementState == 21 || g_playerMovementState == 5 || g_playerMovementState == 6 || g_playerMovementState == 15 ||
        g_playerMovementState == 20) {
        control->navProbeYaw = ((int16_t)(charaGetWorldYaw(character) + ((int16_t)(control->yawOffset))));
        control->yawDriftTimer = 9999;
        return;
    }
    if (!control->turnAngleAdjustment && control->enableNavYawRecompute) {
        if (control->yawDriftTimer <= 30 && CPCT_CanRecomputeNavigationYaw(control)) {
            const float radius = CCOW_GetRadialExtent(g_playerCharacter);
            const float distance = navProbeDesiredYaw(control->desiredYaw, control->navProbeYaw, radius);
            if (!(1.3f > distance) && !(navGetLastProbeDistance() > distance)) {
                control->desiredYaw = control->navProbeYaw;
                control->secondaryYawOffset = control->navProbeYaw;
                control->speedScale = distance;
            }
            if (control->yawDriftTimer >= 10) {
                const int16_t difference = ((int16_t)(control->desiredYaw - control->navProbeYaw));
                if (difference > 182)
                    control->navProbeYaw += 182;
                else if (difference < -182)
                    control->navProbeYaw -= 182;
                else
                    control->navProbeYaw = control->desiredYaw;
            }
        } else {
            control->navProbeYaw = control->navProbeYawLastStable;
        }
        control->yawBlendBackTimer = 0;
        if (control->yawDriftTimer < 9999)
            ++control->yawDriftTimer;
        return;
    }
    if (control->yawBlendBackTimer >= 10) {
        const int16_t difference = ((int16_t)(control->desiredYaw - control->navProbeYaw));
        if (difference > 182)
            control->navProbeYaw += 182;
        else if (difference < -182)
            control->navProbeYaw -= 182;
        else
            control->navProbeYaw = control->desiredYaw;
    }
    control->yawDriftTimer = 0;
    if (control->yawBlendBackTimer < 9999)
        ++control->yawBlendBackTimer;
}

void CPCT_UpdateIdleTurnTimer(PlayerControlWork *control) {
    if (((int8_t)(control->idleTurnTimer)) < 99)
        ++control->idleTurnTimer;
    switch (control->idleTurnMode) {
    case 1:
    case 2:
        if (((int8_t)(control->idleTurnTimer)) >= 10)
            control->idleTurnMode = 0;
        break;
    }
}

bool navIsMovementBlendActive() {
    PlayerControlWork **controller = &g_pControlPadController;
    int32_t frames;
#if MATCHING
    volatile int32_t framesHome;
#endif
    frames = (*controller)->numActiveFrames;
#if MATCHING
    framesHome = frames;
#endif
    if (frames >= 0xc0)
        return true;
    if (frames > 0 && (*controller)->isRunning > 0 && (*controller)->wasRunning > 0)
        return true;
    if (MOTI_GetInterpolationAmount(g_playerMotion) > 0.0f)
        return true;
    return false;
}

void CPCT_UpdateWalkVolume(Character *character, PlayerControlWork *control) {
    int32_t inside;
    Vector3 position;
    CHAR_GetPosition(character, &position);
    inside = CheckIsPointIntersectWith(&position, nullptr, SHEN_NAME_VALUE(COLLISION_PROPERTY_WALK));
    if (inside)
        control->walkVolumeGraceFrames = 0;
    else if (control->walkVolumeGraceFrames < 9999)
        ++control->walkVolumeGraceFrames;
    if (inside || control->walkVolumeGraceFrames < 30) {
        ((void (*)(int32_t))(CPCT_SetWalkVolumeFlag))(1);
        ((void (*)(int32_t))(CPCT_SetRunVolumeFlag))(0);
    } else {
        ((void (*)(int32_t))(CPCT_SetWalkVolumeFlag))(0);
        ((void (*)(int32_t))(CPCT_SetRunVolumeFlag))(0);
    }
}

int32_t cpctIsTatehizaStateActive() {
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    const PlayerControlWork *control;
    if (!ryo)
        return 0;
    control = ((const PlayerControlWork *)(GetHeapMemoryForMODL(ryo, SHEN_NAME_VALUE(COMPONENT_CPCT))));
    if (!control)
        return 0;
    return control->tatehizaState;
}

bool ryoUpdateTatehizaStateAndControlLock(Character *character, PlayerControlWork *control, const InputSlot *input) {
    MotionInformationWork *const motion = g_playerMotion;
    float rate;
    if (!ShouldRun())
        return cpctIsTatehizaStateActive() != 0;
    rate = 1.0f;
    switch (control->tatehizaState) {
    case 0:
        if (!(g_pControlPadController->flags & 0x800U))
            input;
        return false;
    case 2:
        if (MOTI_IsAnimationComplete(motion)) {
            MOTI_SetPlaybackRate(motion, rate);
            MOTI_SetPendingAnimation(motion, 80);
            motion->motionFlags &= ~0x40U;
            control->tatehizaState = 3;
        }
        return true;
    case 3:
        if ((input->held & 0xf204U) || control->numActiveFrames > 0) {
            MOTI_SetPlaybackRate(motion, rate);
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

void ryoUpdatePlayerControllerFrame(Character *character, PlayerControlWork *control, InputSlot *input) {
    if (ryoUpdateTatehizaStateAndControlLock(character, control, input))
        return;
    CPCT_ClearPitchAndRoll(character);
    CPCT_PrepareMotionFlags(character);
    CPCT_UpdateWalkVolume(character, control);
    CPCT_ProcessRequestedFlag(character, control);
    control->cameraAccumulatedYaw = ReturnCurrentFixed16Angle();
    ryoGetYaw_0(character, &((*control)));
    ryoUpdateControllerInputPhase1(character, &((*control)));
    ryoUpdateControllerInputPhase2(character, &((*control)));
    ryoUpdateLocomotionSpeedScalar(character);
    ryoUpdateMovementInputState(&((*control)), input);
    CPCT_UpdateNavigationCamera();
    if (g_navigationRegionsReady == 1) {
        CPCT_InitializeNavigation(character);
        g_navigationRegionsReady = 2;
    } else if (!g_navigationRegionsReady) {
        return;
    }
    CPCT_UpdateMovementIntensity(character, control);
    CPCT_RequestInteraction(character, control);
    ryoDriveMotionAndTranslation(character, input);
    CPCT_UpdateIdleTurnTimer(control);
}

int32_t ryoCanAcceptMovementInput() {
    int32_t result = 1;
    if (CAME_IsCameraMoveActive() || CPCT_IsSearchOrInteractionInputActive() || !PADC_IsEntryCaptured(MAPCTRL_GetPadCaptureEntry()) ||
        (g_ryoFootPlantHeightsValid &&
            (0.0f > g_ryoLeftFootGroundHeight - g_ryoRightFootGroundHeight ? g_ryoRightFootGroundHeight - g_ryoLeftFootGroundHeight
                                                                           : g_ryoLeftFootGroundHeight - g_ryoRightFootGroundHeight) > 0.02f)) {
        result = 0;
    } else {
        switch (g_playerMovementState) {
        case 5:
        case 6:
        case 14:
        case 21:
            result = 0;
            break;
        }
    }
    return result;
}

int32_t UpdateRyoIdleAnimationWithRootMotion(Character *character, PlayerControlWork *control, int32_t *blendOut) {
    int32_t current;
    int32_t animation;
    const int32_t canAccept = ryoCanAcceptMovementInput();
    MotionInformationWork *const motion = g_playerMotion;
    current = MOTI_GetCurrentAnimationId(motion);
    *blendOut = 0;

    switch (current) {
    case 89:
        animation = 89;
        break;
    case 903:
        if (motion->motionFlags & 0x20000U)
            *blendOut = 1;
        if (canAccept && control->idleLoopFrames >= control->idleLoopTarget)
            animation = 904;
        else
            animation = 903;
        break;
    case 904:
        if (!(motion->motionFlags & 0x20000U))
            *blendOut = 1;
        animation = 903;
        break;
    default:
        UpdatePlayerAnimationState();
        if (MOTI_GetCurrentAnimationId(motion) <= 0)
            animation = 903;
        else {
            const int32_t state = GetPlayerAnimationState();
            if (state == 11 || state == 12)
                animation = 89;
            else
                animation = 903;
        }
        break;
    }
    if (canAccept && current == animation) {
        ++control->idleLoopFrames;
    } else {
        control->idleLoopFrames = 1;
        control->idleLoopTarget = ((uint16_t)(((int32_t)(RandomFloat() * 4.0f)) + 2));
    }
    return animation;
}

bool CPCT_IsRunRequested() {
    if ((!(g_pControlPadController->flags & 2U) && ((int32_t)(g_pControlPadController->numActiveFrames)) >= 0xc0) ||
        ((int8_t)(g_pControlPadController->runOverride)) == 4)
        return 1;
    return 0;
}

int32_t navSelectIdleAnimation(int32_t *blendOut) {
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    PlayerControlWork *control;
    int32_t animation;
    if (!ryo)
        return 89;
    control = g_pControlPadController;
    if (!ryo || !control)
        return 89;
    switch (g_debugAnimationFlag) {
    case 0:
    case 1:
        animation = UpdateRyoIdleAnimationWithRootMotion(ryo, control, blendOut);
        break;
    case 2:
        animation = 89;
        break;
    case 3:
        animation = UpdateRyoIdleAnimationWithRootMotion(ryo, control, blendOut);
        break;
    default:
        animation = 89;
        break;
    }
    return animation;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void navSetPlayerLookRunSwapMode(uint8_t value) {
    g_playerLookRunSwapMode = value;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
uint8_t navGetPlayerLookRunSwapMode() {
    return g_playerLookRunSwapMode;
}
#endif

int32_t ryoGetStateFlags() {
    return (int8_t)g_pControlPadController->stateFlags;
}

#if SHENMUE_IS_S1
void ryoGetPosition(Character *character, Vector3 *position) {
    CHAR_GetPosition(character, position);
}
#endif

void ryoSetScriptState(int32_t state) {
    g_pControlPadController->scriptState = ((int8_t)(state));
}

void ryoRequestNewMode(int32_t mode) {
    PlayerControlWork *control;
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!ryo)
        return;
    control = ((PlayerControlWork *)(GetHeapMemoryForMODL(ryo, SHEN_NAME_VALUE(COMPONENT_CPCT))));
    if (!control || !g_playerMotion || (mode && control->controlGate < 0))
        return;
    control->currentMode = ((uint32_t)(mode));
    switch ((uint16_t)(mode)) {
    case 2:
        ProcessRequestedAnimation(g_playerMotion, control, 0);
        break;
    case 0:
        control->modeState = 0;
        control->currentMode = 0;
        break;
    }
    CPCT_Process(control);
}

uint32_t cpctGetMotionAnimation(int32_t index) {
    const int16_t offset = ((int16_t)(((uint32_t)(index)) * sizeof(PlayerMotionMetadata)));
    return ((const PlayerMotionMetadata *)(((const SHEN_BYTE *)(g_pControlPadController->motionMetadata)) + offset))->animationId;
}

uint32_t CPCT_GetMotionMetadataFlags(int32_t index) {
    const int16_t offset = ((int16_t)(((uint32_t)(index)) * sizeof(PlayerMotionMetadata)));
    return ((const PlayerMotionMetadata *)(((const SHEN_BYTE *)(g_pControlPadController->motionMetadata)) + offset))->flags;
}

float CPCT_GetMotionMetadataRate(int32_t index) {
    const int16_t offset = ((int16_t)(((uint32_t)(index)) * sizeof(PlayerMotionMetadata)));
    return ((const PlayerMotionMetadata *)(((const SHEN_BYTE *)(g_pControlPadController->motionMetadata)) + offset))->playbackRate;
}

InputSlot *navGetInput() {
    InputSlot *input;
    const PlayerControlWork *control;
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (ryo && (control = ((const PlayerControlWork *)(GetHeapMemoryForMODL(ryo, SHEN_NAME_VALUE(COMPONENT_CPCT))))) && control->inputSource)
        input = control->inputSource;
    else
        input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
    return input;
}

int32_t CPCT_IsLookInputRequested() {
    if (((g_pControlPadController->heldInput & 0x200U) || g_pControlPadController->triggerHigh > 0) && !g_pControlPadController->fightOnly)
        return 1;
    return 0;
}

void CPCT_SetFootPlantingEnabled(Character *character, int32_t enabled) {
    PlayerControlWork *control;
    MotionInformationWork *motion;
    if ((control = ((PlayerControlWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CPCT)))))) {
        control->footPlantingEnabled = enabled != 0;
        if (enabled && (motion = MOTN_getMOTM(character)))
            motion->motionCallback = ((void *)(&MOTN_FootPlantingCallback));
    }
}

int32_t CPCT_TestRequestedObjectClearance(Character *candidate, int32_t parameter) {
    Character *player;
    Vector3 playerPosition;
    Vector3 candidatePosition;
    float x;
    float z;
    if (!MOTM_HasComponent(candidate))
        return 1;
    player = *((Character **)(parameter));
    if (candidate == player)
        return 1;

    CHAR_GetLocalPosition(player, &playerPosition);
    CHAR_GetLocalPosition(candidate, &candidatePosition);
    x = playerPosition.x - candidatePosition.x;
    z = playerPosition.z - candidatePosition.z;
    return 1.0f > SHEN_DC_FMAF(x, x, z * z) ? 0 : 1;
}

int32_t CPCT_ControlRequestedRuntimeObject(int32_t mode) {
    int32_t result = 0;
    switch (mode) {
    case 1:
        if (!g_cpctInputUpdatePending && g_cpctLastOperand && ((uint8_t)(cpctGetOperandEnabled()))) {
            RequestScenRuntimeObject(g_cpctLastOperand, -1);
            g_cpctInputUpdatePending = 1;
            result = 1;
        }
        break;
    case 2:
        if (g_cpctInputUpdatePending && SCEN_IsActiveRuntimeObjectReady()) {
#if MATCHING
            ((void (*)(uint32_t))(ResetScenScriptRuntimeState_s1))(g_cpctLastOperand);
#else
            ResetScenScriptRuntimeState_s1();
#endif
            g_cpctInputUpdatePending = 0;
        }
        break;
    case 3:
        if (!g_cpctInputUpdatePending && g_cpctLastOperand && ((uint8_t)(cpctGetOperandEnabled())))
            result = 1;
        break;
    default:
        g_cpctInputUpdatePending = 0;
        g_cpctLastOperand = 0;
        g_cpctOperandEnabled = 1;
        break;
    }
    return result;
}

void cpctEnableOperand() {
    g_cpctOperandEnabled = 1;
}

void cpctDisableOperand() {
    g_cpctOperandEnabled = 0;
}

#if defined(SHENMUE_TARGET_S1_DC_JP)
int8_t cpctGetOperandEnabled4() {
    return (int8_t)g_cpctOperandEnabled;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_EU)
int8_t cpctGetOperandEnabled4() {
    return (int8_t)g_cpctOperandEnabled;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int8_t cpctGetOperandEnabled3() {
    return (int8_t)g_cpctOperandEnabled;
}
#endif

void CPCT_SetLastOperand(uint32_t operand) {
    g_cpctLastOperand = operand;
}

int32_t CPCT_ControlScheduledRuntimeObject(int32_t mode, int32_t index) {
    int32_t selector;
    int32_t offset;
    int32_t result = 0;
    switch (mode) {
    case 1:
        if (!DetermineActNum()) {
            offset = 0;
            if (GetScenarioFlagOrStat(0xb, 0x248) && !GetScenarioFlagOrStat(0xb, 0xb8))
                g_shouldSleep |= 0x20U;
            if (g_shouldSleep & 0x20U)
                selector = 1;
            else
                selector = 0;
        } else {
            selector = 0;
            offset = 2;
        }
        g_cpctScheduledOperand = SHEN_NAME_VALUE(kPlayerSleepPromptScenarioNames[offset + index]);
        if (!g_cpctScheduledOperandActive && ((uint8_t)(cpctGetScheduledOperandEnabled()))) {
            RequestScenRuntimeObject(g_cpctScheduledOperand, selector);
            g_cpctScheduledOperandActive = 1;
            result = 1;
        }
        break;
    case 2:
        if (g_cpctScheduledOperandActive && g_cpctScheduledOperand && SCEN_IsActiveRuntimeObjectReady()) {
#if MATCHING
            ((void (*)(uint32_t))(ResetScenScriptRuntimeState_s1))(g_cpctScheduledOperand);
#else
            ResetScenScriptRuntimeState_s1();
#endif
            g_cpctScheduledOperandActive = 0;
        }
        break;
    case 3:
        if (!g_cpctScheduledOperandActive && ((uint8_t)(cpctGetScheduledOperandEnabled())))
            result = 1;
        break;
    default:
        g_cpctScheduledOperandActive = 0;
        g_cpctScheduledOperand = 0;
        g_cpctScheduledOperandEnabled = 1;
        break;
    }
    return result;
}

#if SHENMUE_IS_S1
void CPCT_SetScheduledOperandEnabled() {
    g_cpctScheduledOperandEnabled = 1;
}
#endif

#if SHENMUE_IS_S1
void CPCT_ClearScheduledOperandEnabled() {
    g_cpctScheduledOperandEnabled = 0;
}
#endif

#if SHENMUE_IS_S1
int8_t CPCT_GetScheduledOperandEnabled() {
    return (int8_t)g_cpctScheduledOperandEnabled;
}
#endif

uint32_t CPCT_IsDirectionInput(int32_t direction) {
    uint32_t result = 0;
    PlayerControlWork *const control = g_pControlPadController;
    if (!control)
        return 0;
    switch (direction) {
    case 0:
        result = !control->inputYawDelta && !control->autoRotateYawDelta ? 1 : 0;
        break;
    case 0x1000:
        result = control->inputYawDelta < 0;
        break;
    case 0x2000:
        result = control->inputYawDelta > 0;
        break;
    case 0x4000:
        result = control->autoRotateYawDelta < 0;
        break;
    case 0x8000:
        result = control->autoRotateYawDelta > 0;
        break;
    case 0xc000:
        result = control->autoRotateYawDelta != 0;
        break;
    case 0x5000:
        result = control->inputYawDelta < 0 && control->autoRotateYawDelta < 0 ? 1 : 0;
        break;
    case 0x9000:
        result = control->inputYawDelta < 0 && control->autoRotateYawDelta > 0 ? 1 : 0;
        break;
    }
    return result;
}

bool cpctLookYawUsesMovementInput() {
    bool result = false;
    if (g_pControlPadController && ((int8_t)(g_pControlPadController->lookYawUsesMovementInput)) == 1)
        result = true;
    return result;
}

bool cpctLookPitchUsesMovementInput() {
    bool result = false;
    if (g_pControlPadController && ((int8_t)(g_pControlPadController->lookPitchUsesMovementInput)) == 1)
        result = true;
    return result;
}

bool navSetSleepArea(uint32_t area) {
    PlayerControlWork *control;
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (ryo && (control = ((PlayerControlWork *)(GetHeapMemoryForMODL(ryo, SHEN_NAME_VALUE(COMPONENT_CPCT)))))) {
        control->areaId = area;
        if (g_areaId == area && (g_shouldSleep & 2U))
            return true;
    }
    return false;
}

void ryoHoldSearchInput() {
    if (g_pControlPadController)
        g_pControlPadController->busy = 1;
}

void navMoveToHome() {
    DetermineActNum();
    if (GetScenarioFlagOrStat(0xb, SHENMUE_FLAG_DKTY_TUBA_CUTSCENE_COMPLETE) && !GetScenarioFlagOrStat(0xb, SHENMUE_FLAG_JHD0_SA1037_SEQUENCE_COMPLETE)) {
        LoadGameModule(SYSTEM_MODULE_VALUE(Map), g_actNumber, SHEN_NAME_VALUE(SLEEP_AREA_JHD0), 1);
        return;
    }
    if (!GetScenarioFlagOrStat(0xb, SHENMUE_FLAG_NOTE_NOZOMI_CRIED) && !GetScenarioFlagOrStat(0xb, SHENMUE_FLAG_NOTE_FIND_TERRY) &&
        (g_currentDateTime.month != 12 || ((int8_t)(g_currentDateTime.day)) > 25) && (&g_currentDateTime)->hours == 23 && g_areaId != SHEN_NAME_VALUE(AREA_HOME) &&
        g_areaId != SHEN_NAME_VALUE(SLEEP_AREA_JHD0) && g_areaId != SHEN_NAME_VALUE(SLEEP_AREA_YDB1) && g_areaId != SHEN_NAME_VALUE(SLEEP_AREA_JU00) &&
        ((GetScenarioFlagOrStat(0xb, SHENMUE_FLAG_JD00_E1049_ROUTE_ACTIVE) && !GetScenarioFlagOrStat(0xb, SHENMUE_FLAG_JOMO_PIGGY_BANK_TAKEN)) ||
            (GetScenarioFlagOrStat(0xb, SHENMUE_FLAG_ARAR_ETUKO_REWARD_ROUTE_COMPLETE) && !GetScenarioFlagOrStat(0xb, SHENMUE_FLAG_NOTE_FIND_TERRY)))) {
        LoadGameModule(SYSTEM_MODULE_VALUE(Map), g_actNumber, SHEN_NAME_VALUE(SLEEP_AREA_JD00), 30);
    } else {
        LoadGameModule(SYSTEM_MODULE_VALUE(Map), g_actNumber, SHEN_NAME_VALUE(g_homeAreaId), g_requestedEntryPoint);
    }
}

void SetModuleInputSuppressFrames(int32_t frames) {
    if (frames < 31)
        g_moduleInputSuppressFrames = frames;
}

Character *CPCT_Toggle(Character *character) {
    MapControlData *const map = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const previous = map->ryo;
    map->ryo = character;
    CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_CPCT), character ? 1 : 0);
    return previous;
}

int32_t navGetCollisionFacingDifference(SHEN_CONST CollisionQuery *shape) {
    int32_t facing;
    Vector3 position;
    float x;
    float z;
    Vector2 point;
    if (!COLS_GetShapeRepresentativePoint(&point, shape))
        return 0x8000;
    facing = charaGetWorldYaw(g_playerCharacter);

    CHAR_GetPosition(g_playerCharacter, &position);
    x = position.x - point.x;
    z = position.z - point.y;
    if (SHEN_FABS(x) < 0.001f && SHEN_FABS(z) < 0.001f)
        return 0x8000;
    return ((int16_t)(ArcTan2Fixed(x, z) - ((int16_t)(facing))));
}

int32_t navTestCollisionSegment(const Vector3 *start, const Vector3 *end, const uint8_t *mask) {
    SHEN_CONST CollisionQuery *hit;
    CollisionQuery query;
    query.mode = 1;
    query.shape.line.end.x = start->x;
    query.shape.line.end.y = start->z;
    query.shape.line.start.x = end->x;
    query.shape.line.start.y = end->z;

    if (g_navigationMapCollisionEnabled && navTestCollisionCache(&query, 1, nullptr) >= 0)
        return 1;
    if (g_navigationCharacterCollisionEnabled &&
        (navTestCollisionCache(&query, 2, &hit) >= 0 || navTestCharacterCollision(&query, &hit) == 1 || navTestAuxiliaryCollision(&query, &hit) == 1))
        return 1;
    if (g_navigationMapCollisionEnabled && navTestMapCollisionQuery(&query, mask) >= 0)
        return 1;
    return 0;
}

void navSkipNextCollisionCacheUpdate() {
    g_navigationCollisionCacheSkip = 1;
}

float CPCT_GetSpeedScale() {
    PlayerControlWork *const control = g_pControlPadController;
    if (!control)
        return 0.0f;
    return control->speedScale;
}

bool CEWP_SegmentBlocked(const Vector3 *start, const Vector3 *end) {
    const uint8_t *mask;
    Vector3 localStart;
    Vector3 localEnd;
    localStart = *start;
    localEnd = *end;
    if (g_playerRootNode->child) {
        WorldToEntityLocalPoint(g_playerRootNode->child, &localStart);
        WorldToEntityLocalPoint(g_playerRootNode->child, &localEnd);
    }
    mask = MAPCTRL_GetCollisionMask();
    if (!navTestCollisionSegment(&localStart, &localEnd, mask)) {
        if (MapProbe_UpdateIntersectionStateAtPoint(end) < start->y + 0.5f)
            return false;
    }
    return true;
}

void CPCT_PreparePlayerCollisionCache() {
    g_navigationHitCacheValid = 0;
    g_navigationMapCollisionEnabled = CCOW_CheckStateFlags(g_playerCharacter, 2);
    g_navigationCharacterCollisionEnabled = CCOW_CheckStateFlags(g_playerCharacter, 4);
}

void SCEN_ResetPlayerLoadHold() {
    g_scenPlayerLoadHoldFrames = 0;
}

int32_t SCEN_PollPlayerLoadHold() {
    ++g_scenPlayerLoadHoldFrames;
    return g_scenPlayerLoadHoldFrames > 4 && (g_perFrameNpcWorkCnt == 0 || g_scenPlayerLoadHoldFrames > 89) ? 0 : 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1

int32_t ryoGetRequestedMode() {
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    const PlayerControlWork *control;
    if (!ryo)
        return 0;
    control = ((const PlayerControlWork *)(GetHeapMemoryForMODL(ryo, SHEN_NAME_VALUE(COMPONENT_CPCT))));
    if (!control)
        return 0;
    return ((int32_t)(control->currentMode));
}

bool filmGetTaskFlag() {
    const MapControlData *map;
    PlayerControlWork *const work = g_pControlPadController;
    if (!work || !(work->flags & 0x40U))
        return false;
    work->flags &= 0xffbfU;
    if (!ShouldRun() || SRCH_ExecuteCommand(3) >= 0 || camCtrlGetState() > 0 || ((uint8_t)(UI_GetInputMode())) == 0 ||
        ((uint8_t)(GetNotebookHelpOverrideActive())) != 0 || ((uint8_t)(UI_ICSpIsIdle())) == 0 || SAVE_GetScreenFlag() != 0)
        return false;
    map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    return FILM_IsUncovered(map->filmTask) != 0;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1)
const shen_name kPlayerSleepPromptScenarioNames[4] = {
    SHEN_NAME4('S', 'Y', '0', '7'), SHEN_NAME4('S', 'Y', '0', '8'), SHEN_NAME4('S', 'Y', '0', '9'), SHEN_NAME4('S', 'Y', '1', '0')};
#endif
