#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#endif
#include "s1/player_control_dc.h"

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
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
SHEN_INLINE constexpr PlayerMotionMetadata kPlayerMotionMetadataSets[3][33] = {
    {{ 903,  0x0,  1.0f}, { 1068,  0x0,  1.0f},
        { 1043,  0x0,  1.0f}, { 1069,  0x0,  1.0f},
        { 1071,  0x0,  1.0f}, { 1074,  0x0,  1.0f},
        { 1072,  0x0,  1.0f}, { 1073,  0x0,  1.0f},
        { 1374,  0x0,  1.2857143f}, { 593,  0x0,  1.0f},
        { 603,  0x0,  1.0f}, { 604,  0x0,  1.0f},
        { 605,  0x0,  1.0f}, { 606,  0x0,  1.0f},
        { 609,  0x0,  1.0f}, { 608,  0x0,  1.0f},
        { 607,  0x0,  1.0f}, { 623,  0x0,  1.0f},
        { 623,  0x80,  1.0f}, { 724,  0x0,  1.19999993f},
        { 66,  0x80,  1.0f}, { 1307,  0x0,  1.0f},
        { 1309,  0x0,  1.0f}, { 55,  0x0,  1.0f},
        { 56,  0x0,  1.0f}, { 59,  0x0,  1.0f},
        { 1310,  0x0,  1.0f}, { 1308,  0x0,  1.0f},
        { 1407,  0x0,  1.0f}, { 107,  0x0,  1.0f},
        { 115,  0x80,  1.0f}, { 108,  0x80,  1.0f},
        { 39,  0x0,  1.0f}},
    {{ 1193,  0x0,  1.0f}, { 1068,  0x0,  1.0f},
        { 1043,  0x0,  1.0f}, { 1069,  0x0,  1.0f},
        { 1071,  0x0,  1.0f}, { 1074,  0x0,  1.0f},
        { 1072,  0x0,  1.0f}, { 1073,  0x0,  1.0f},
        { 1195,  0x80,  1.3f}, { 593,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 593,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 606,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 593,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 623,  0x0,  1.0f},
        { 623,  0x80,  1.0f}, { 724,  0x0,  1.19999993f},
        { 66,  0x80,  1.0f}, { 1307,  0x0,  1.0f},
        { 1309,  0x0,  1.0f}, { 55,  0x0,  1.0f},
        { 56,  0x0,  1.0f}, { 59,  0x0,  1.0f},
        { 1310,  0x0,  1.0f}, { 1308,  0x0,  1.0f},
        { 1407,  0x0,  1.0f}, { 107,  0x0,  1.0f},
        { 115,  0x80,  1.0f}, { 108,  0x80,  1.0f},
        { 1192,  0x0,  1.0f}},
    {{ 1193,  0x0,  1.0f}, { 1068,  0x0,  1.0f},
        { 1043,  0x0,  1.0f}, { 1069,  0x0,  1.0f},
        { 1071,  0x0,  1.0f}, { 1074,  0x0,  1.0f},
        { 1072,  0x0,  1.0f}, { 1073,  0x0,  1.0f},
        { 1194,  0x80,  1.3f}, { 593,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 593,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 606,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 593,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 623,  0x0,  1.0f},
        { 623,  0x80,  1.0f}, { 724,  0x0,  1.19999993f},
        { 66,  0x80,  1.0f}, { 1307,  0x0,  1.0f},
        { 1309,  0x0,  1.0f}, { 55,  0x0,  1.0f},
        { 56,  0x0,  1.0f}, { 59,  0x0,  1.0f},
        { 1310,  0x0,  1.0f}, { 1308,  0x0,  1.0f},
        { 1407,  0x0,  1.0f}, { 107,  0x0,  1.0f},
        { 115,  0x80,  1.0f}, { 108,  0x80,  1.0f},
        { 1192,  0x0,  1.0f}}};
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
SHEN_INLINE constexpr PlayerMotionMetadata kPlayerMotionMetadataSets[3][33] = {
    {{903, 0x0, 1.0f}, {1068, 0x0, 1.0f}, {1043, 0x0, 1.0f}, {1069, 0x0, 1.0f}, {1071, 0x0, 1.0f}, {1074, 0x0, 1.0f}, {1072, 0x0, 1.0f}, {1073, 0x0, 1.0f},
        {1374, 0x0, 1.2857143f}, {593, 0x0, 1.0f}, {603, 0x0, 1.0f}, {604, 0x0, 1.0f}, {605, 0x0, 1.0f}, {606, 0x0, 1.0f}, {609, 0x0, 1.0f}, {608, 0x0, 1.0f},
        {607, 0x0, 1.0f}, {623, 0x0, 1.0f}, {623, 0x80, 1.0f}, {724, 0x0, 1.19999993f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f},
        {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x80, 1.0f}, {870, 0x80, 1.0f},
        {870, 0x0, 1.0f}},
    {{1193, 0x0, 1.0f}, {1068, 0x0, 1.0f}, {1043, 0x0, 1.0f}, {1069, 0x0, 1.0f}, {1071, 0x0, 1.0f}, {1074, 0x0, 1.0f}, {1072, 0x0, 1.0f}, {1073, 0x0, 1.0f},
        {1195, 0x80, 1.2857143f}, {593, 0x0, 1.0f}, {603, 0x0, 1.0f}, {604, 0x0, 1.0f}, {605, 0x0, 1.0f}, {606, 0x0, 1.0f}, {609, 0x0, 1.0f}, {608, 0x0, 1.0f},
        {607, 0x0, 1.0f}, {623, 0x0, 1.0f}, {623, 0x80, 1.0f}, {1418, 0x0, 1.19999993f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f},
        {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x80, 1.0f}, {870, 0x80, 1.0f},
        {870, 0x0, 1.0f}},
    {{1193, 0x0, 1.0f}, {1068, 0x0, 1.0f}, {1043, 0x0, 1.0f}, {1069, 0x0, 1.0f}, {1071, 0x0, 1.0f}, {1074, 0x0, 1.0f}, {1072, 0x0, 1.0f}, {1073, 0x0, 1.0f},
        {1194, 0x80, 1.2857143f}, {593, 0x0, 1.0f}, {603, 0x0, 1.0f}, {604, 0x0, 1.0f}, {605, 0x0, 1.0f}, {606, 0x0, 1.0f}, {609, 0x0, 1.0f}, {608, 0x0, 1.0f},
        {607, 0x0, 1.0f}, {623, 0x0, 1.0f}, {623, 0x80, 1.0f}, {724, 0x0, 1.19999993f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f},
        {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x80, 1.0f}, {870, 0x80, 1.0f},
        {870, 0x0, 1.0f}}};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/matrix_stack_dc.h"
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
#include <mathf.h>

int32_t ryoGetResolvedAnimationYaw();
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void CPCT_SelectAnimationSet(mode)
int32_t mode;
{
    CPCT_SetMotionMetadata(g_playerCharacter, (const PlayerMotionMetadata *)((const SHEN_BYTE *)kPlayerMotionMetadataSets + (int16_t)((int16_t)mode * (int16_t)sizeof(kPlayerMotionMetadataSets[0]))));
    SetupRyoBlendAnimations(cpctGetMotionAnimation(8), cpctGetMotionAnimation(19));
    g_playerMotion->motionCallback = ((void *)(&MOTN_FootPlantingCallback));
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
void CPCT_SelectAnimationSet(int32_t mode) {
    uint32_t secondary;
    uint32_t primary;
    const int16_t offset = ((int16_t)(mode * sizeof(kPlayerMotionMetadataSets[0])));
    CPCT_SetMotionMetadata(g_playerCharacter, ((const PlayerMotionMetadata *)(((const SHEN_BYTE *)(kPlayerMotionMetadataSets)) + offset)));
    secondary = cpctGetMotionAnimation(19);
    primary = cpctGetMotionAnimation(8);
    SetupRyoBlendAnimations(primary, secondary);
    g_playerMotion->footPlantingCallback = MOTN_FootPlantingCallback;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
int32_t navGetMovementAnimationFrames() {
    return g_ryoIdleTurnInPlaceCounter;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void navUpdateRyoNavYaw(Character *character) {
    if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo == character) {
        switch (g_ryoCurrentAnimationState) {
        case 0:
        case 2:
        case 6:
            break;
        default:
            CHAR_SetWorldYaw(character, MOTM_GetWorldYaw(character));
            break;
        }
    } else {
        CHAR_SetWorldYaw(character, MOTM_GetWorldYaw(character));
    }
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
void navUpdateRyoNavYaw(Character *character) {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo != character ||
        (g_ryoCurrentAnimationState != 0 && g_ryoCurrentAnimationState != 2 && g_ryoCurrentAnimationState != 6 && g_ryoCurrentAnimationState != 9))
        CHAR_SetWorldYaw(character, MOTM_GetWorldYaw(character));
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
int32_t ryoUpdateTurnMode(Character *character) {
    int32_t yaw = 0;
    if (character) {
#if SHENMUE_IS_S1
        MotionInformationWork *const motion = MOTN_getMOTM(character);
        if (!motion) {
            yaw = ((int16_t)(charaGetWorldYaw(character)));
        } else {
            int32_t animation;
            if (motion->pendingAnimId > 0)
                animation = motion->pendingAnimId;
            else
                animation = MOTI_GetCurrentAnimationId(motion);
            switch (getNextAnimState_Internal(animation)) {
            case 0:
            case 2:
            case 6:
                yaw = ((int16_t)(charaGetWorldYaw(character)));
                break;
            default:
                yaw = ((int16_t)(MOTM_GetWorldYaw(character)));
            }
        }
#else
        yaw = ((int16_t)(charaGetWorldYaw(character)));
#endif
    }
    g_playerTurnState.strafeBlocked = 0;
    g_playerTurnState.resolveMode = 0;
    g_playerTurnState.yawFraction = 0;
    g_playerTurnState.yaw = yaw;
#if SHENMUE_IS_S1
    g_playerTurnState.smoothedAnimationYaw = yaw;
#else
    g_playerTurnState.smoothedAnimationYaw = g_playerDiagonalWalkStartsEnabled ? -ReturnCurrentFixed16Angle() : yaw;
#endif
    g_playerTurnState.frameCount = 9999;
    g_playerTurnState.holdFrameCount = 0;
    g_playerTurnState.wrapPolicy = 0;
    return yaw;
}

bool ryoRequestAnimWithTest(int32_t animation) {
    int32_t resolved;
    if ((resolved = ryoUpdateAnimById(animation)) == 591 || resolved == 623)
        g_navigationAnimationState = 6;
    return resolved >= 0;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void ryoCalcCurrentYaw() {
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    CHAR_GetPosition(ryo, &g_playerNavigationPosition);
    g_currentPlayerYaw = ((int16_t)(charaGetWorldYaw(ryo) - 0x8000));
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
void ryoCalcCurrentYaw() {
    int16_t yaw;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const character = control->ryo;
    CHAR_GetLocalPosition(character, &g_playerNavigationPosition);
    yaw = ((int16_t)(charaGetWorldYaw(character)));
    g_currentPlayerYaw = ((int16_t)(yaw - 0x8000));
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
#if SHENMUE_IS_S1
void ryoUpdateYawVelocity(int32_t yaw) {
    g_playerYawVelocity = (yaw - g_previousPlayerYaw) * 0x28;
    g_previousPlayerYaw = yaw;
    g_playerYawVelocity = g_playerYawVelocity < -0x8000 ? -0x8000 : g_playerYawVelocity;
    g_playerYawVelocity = g_playerYawVelocity > 0x7f49 ? 0x7f49 : g_playerYawVelocity;
    g_playerYawAngularTarget = (int)(((((float)g_playerYawVelocity * (float)g_playerTurnStep) / 32768.0) *
                                                g_locomotionSpeed * g_locomotionSpeed) / 0.039999992);
    {
        float step = (float)(g_playerYawAngularTarget - g_playerYawAngularSmoothed) * 0.049999998;
        g_playerYawAngularSmoothed = (int)(step + (float)g_playerYawAngularSmoothed);
    }
}
#else
void ryoUpdateYawVelocity(int32_t yaw) {
    g_playerYawVelocity = (yaw - g_previousPlayerYaw) * 0x28;
    g_previousPlayerYaw = yaw;
    if (g_playerYawVelocity < -0x8000) {
        g_playerYawVelocity = -0x8000;
    }
    if (0x7f49 < g_playerYawVelocity) {
        g_playerYawVelocity = 0x7f49;
    }
    g_playerYawAngularTarget = (int)(((((float)g_playerYawVelocity * (float)g_playerTurnStep) / 32768.0) *
                                                g_locomotionSpeed * g_locomotionSpeed) / 0.039999992);
    g_playerYawAngularSmoothed =
              (int)((float)g_playerYawAngularSmoothed +
                        (float)(g_playerYawAngularTarget - g_playerYawAngularSmoothed) * 0.049999998);
}
#endif

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void cewpUpdatePlayerYaw(Character *character) {
    navInitializeSteeringProbes();
    ClearForcedControlPoint();
    CHAR_GetPosition(g_playerCharacter, &g_playerNavigationPosition);
    g_currentPlayerYaw = ((int16_t)(charaGetWorldYaw(character) - 0x8000));
    navResetSteeringProbeState(&g_playerNavigationPosition, g_currentPlayerYaw);
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
void cewpUpdatePlayerYaw(Character *character) {
    navInitializeSteeringProbes();
    ClearForcedControlPoint();
    CHAR_GetLocalPosition(g_playerCharacter, &g_playerNavigationPosition);
    g_currentPlayerYaw = ((int16_t)(charaGetWorldYaw(character) - 0x8000));
    navResetSteeringProbeState(&g_playerNavigationPosition, g_currentPlayerYaw);
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
void ResetTurnSmoothing() {
    g_currentTurnMode = 0;
    g_playerYawAngularSmoothed = 0;
    g_playerYawAngularTarget = 0;
    g_playerTurnStep = 0x2000;
    g_navigationTurnEnabled = 1;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void ryoResetTurnMode() {
    g_turningPhase = 0;
    g_blockedDirectionMask = 0;
    g_movementBlockedFrames = 0;
    g_navigationAnimationState = 0;
    ryoUpdateTurnMode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo);
    ResetTurnSmoothing();
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
void ryoResetTurnMode() {
    g_navigationSpeedScale = 1.0f;
    g_navigationTargetSpeedScale = 1.0f;
    g_navigationSpeedBlendStep = 0.12f;
    g_navigationMovementGate = 0;
    g_turningPhase = 0;
    g_blockedDirectionMask = 0;
    g_navigationAnimationState = 0;
    g_movementBlockedFrames = 0;
    {
const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    ryoUpdateTurnMode(control->ryo);
    ResetTurnSmoothing();

}
}

#endif
#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
#if SHENMUE_IS_S1
void shenGetAndSetPositionFor(Character *character, MotionInformationWork *motion) {
#else
void shenGetAndSetPositionFor(Character *character, MotionInformationPrefix *motion) {
#endif
    Vector3 position;
    int32_t animation;
    int32_t current;
    if (!g_navigationTurnEnabled || g_navHasNoLegalFacing)
        return;
    CHAR_GetLocalPosition(character, &position);
    g_playerNavigationPosition.y = position.y;
    animation = GetPlayerAnimationState();
    current = MOTI_GetCurrentAnimationId(motion);
    if (navGetScriptControlState() == 1 && CCOW_GetAvoidanceResult(character) == 1)
        return;
    if ((animation == 1 || animation == 5) && motion->blendFramesRemaining < motion->blendFrameCount && motion->blendFrameCount > 0) {
        const float scale = ((float)(motion->blendFramesRemaining)) / ((float)(motion->blendFrameCount));
#if SHENMUE_IS_S1
        position.x = g_playerNavigationPosition.x + scale * (position.x - g_playerNavigationPosition.x);
        position.z = g_playerNavigationPosition.z + scale * (position.z - g_playerNavigationPosition.z);
#else
        const float x = position.x - g_playerNavigationPosition.x;
        const float z = position.z - g_playerNavigationPosition.z;
        position.x = g_playerNavigationPosition.x;
        position.z = g_playerNavigationPosition.z;
        position.x = SHEN_FMA(scale, x, position.x);
        position.z = SHEN_FMA(scale, z, position.z);
#endif
        CHAR_SetWorldPosition(character, &position);
    } else if ((animation != 0 && animation != 10 && motion->blendMode != 2) || current == 89 || navHasActivePathTraversal()) {
        CHAR_SetWorldPosition(character, &g_playerNavigationPosition);
    }
}

#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
int32_t COLS_IsSceneRaycastCharacter(Character *character) {
    const uint32_t id = SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
    if (character == ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo || id == SHEN_NAME_VALUE(CHARACTER_ABAG))
        return 0;
    return 1;
}

void COLS_TraceSweptMap(CollisionQuery *query, int32_t *hitKind, float *fraction) {
    COLS_QuerySweptMap(query, MAPCTRL_GetCollisionMask());
    *hitKind = query->shape.extended9.CRQ_U1 result.flags.result;
    if (*hitKind == 2) {
        g_sceneRaycastSource = 1;
        query->shape.extended9.CRQ_U1 result.fraction = 0.0f;
        *fraction = 0.0f;
    } else if (hitKind) {
        g_sceneRaycastSource = 1;
        *fraction = query->shape.extended9.CRQ_U1 result.fraction;
    }
}

int32_t COLS_TraceSweptCharacters(CollisionQuery *query, int32_t *hitKind, float *fraction) {
    int32_t source = 0;
    float nearest = query->shape.extended9.CRQ_U1 result.fraction;
    Character *character;
    const CollisionQuery *shape = COLS_BeginMovingCharacterCollisionShape(&character);
    while (shape) {
        if (COLS_IsSceneRaycastCharacter(character)) {
            COLS_DispatchSweptQuery(shape, &query->shape.extended9);
            switch (query->shape.extended9.CRQ_U1 result.flags.result) {
            case 2:
                query->shape.extended9.CRQ_U1 result.fraction = 0.0f;
                *hitKind = 2;
                source = shape->mode == CQ_Circle && MOTN_getMOTM(character) ? 2 : 1;
                g_sceneRaycastSource = source;
                query->shape.extended9.CRQ_U1 result.fraction = 0.0f;
                *fraction = 0.0f;
                return source;
            case 1:
                if (nearest > query->shape.extended9.CRQ_U1 result.fraction) {
                    query->shape.extended9.CRQ_U1 result.hitRecord = ((int32_t)(0U - ((uint32_t)(query->shape.extended9.CRQ_U1 result.hitRecord))));
                    *hitKind = 1;
                    source = shape->mode == CQ_Circle && MOTN_getMOTM(character) ? 2 : 1;
                    nearest = query->shape.extended9.CRQ_U1 result.fraction;
                    g_sceneRaycastSource = source;
                    *fraction = nearest;
                }
                break;
            }
        }
        shape = COLS_NextMovingCharacterCollisionShape(&character);
    }
    return source;
}

void COLS_TraceSweptAuxiliary(CollisionQuery *query, int32_t *hitKind, float *fraction) {
    float nearest = query->shape.extended9.CRQ_U1 result.fraction;
    const CollisionQuery *shape = COLS_BeginAuxiliaryCollisionShape();
    while (shape) {
        COLS_DispatchSweptQuery(shape, &query->shape.extended9);
        switch (query->shape.extended9.CRQ_U1 result.flags.result) {
        case 2:
            query->shape.extended9.CRQ_U1 result.fraction = 0.0f;
            *hitKind = 2;
            g_sceneRaycastSource = 2;
            query->shape.extended9.CRQ_U1 result.fraction = 0.0f;
            *fraction = 0.0f;
            return;
        case 1:
            if (nearest > query->shape.extended9.CRQ_U1 result.fraction) {
                query->shape.extended9.CRQ_U1 result.hitRecord = ((int32_t)(0U - ((uint32_t)(query->shape.extended9.CRQ_U1 result.hitRecord))));
                *hitKind = 1;
                g_sceneRaycastSource = 2;
                nearest = query->shape.extended9.CRQ_U1 result.fraction;
                *fraction = query->shape.extended9.CRQ_U1 result.fraction;
            }
            break;
        }
        shape = COLS_NextAuxiliaryCollisionShape();
    }
}
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
float navTraceMovement(const NavigationSweepRequest *request) {
    CollisionQuery query;

#if SHENMUE_IS_S1
    register const int32_t noHit = 0;
    float distance;
    int32_t *const hitYaw = request->hitYaw;
    register const float radius = request->radius;
    const uint32_t mask = request->mask;
    const Vector3 *const position = request->position;
    const Vector3 *const direction = request->direction;
    int32_t hitKind = 0;
    float fraction = 1.0f;
    g_sceneRaycastSource = noHit;
    if (radius > 0.0f) {
        query.mode = CQ_Unknown10;
        query.shape.extended9.CRQ_U type = query.mode;
        query.shape.extended9.CRQ_U1 result.fraction = 1e+37f;
        query.shape.extended9.CRQ_U1 result.flags.result = noHit;
        query.shape.extended9.CRQ_U1 result.flags.hitRecordRequested = hitYaw ? 1 : 0;
        query.shape.extended9.direction.x = direction->x * 10.0f;
        query.shape.extended9.direction.y = direction->z * 10.0f;
        query.shape.extended10.position.x = position->x;
        query.shape.extended10.position.y = position->z;
        query.shape.extended10.width = radius;
    } else {
        query.mode = CQ_Unknown9;
        query.shape.extended9.CRQ_U type = query.mode;
        query.shape.extended9.CRQ_U1 result.fraction = 1e+37f;
        query.shape.extended9.CRQ_U1 result.flags.result = noHit;
        query.shape.extended9.CRQ_U1 result.flags.hitRecordRequested = hitYaw ? 1 : 0;
        query.shape.extended9.direction.x = direction->x * 10.0f;
        query.shape.extended9.direction.y = direction->z * 10.0f;
        query.shape.extended9.position.x = position->x;
        query.shape.extended9.position.y = position->z;
    }
    query.shape.extended9.CRQ_U1 result.flags.alternate = noHit;
    if (mask & 1U)
        COLS_TraceSweptMap(&query, &hitKind, &fraction);
    if ((mask & 2U) && fraction > 0.0f)
        COLS_TraceSweptCharacters(&query, &hitKind, &fraction);
    if ((mask & 4U) && fraction > 0.0f)
        COLS_TraceSweptAuxiliary(&query, &hitKind, &fraction);
    if (hitYaw && hitKind == 1)
        *hitYaw = query.shape.extended9.CRQ_U1 result.hitRecord;
#else
    bool circle;
    CollisionRayQuery *sweep;
    float distance;
    int32_t hitKind = 0;
    float fraction = 1.0f;
    g_sceneRaycastSource = 0;

    circle = request->radius > 0.0f;
    query.mode = circle ? CQ_Unknown10 : CQ_Unknown9;
    sweep = &(query.shape.extended9);
    sweep->CRQ_U type = query.mode;
    sweep->CRQ_U1 result.fraction = 1e+37f;
    sweep->CRQ_U1 result.flags.result = 0;
    sweep->CRQ_U1 result.flags.hitRecordRequested = request->hitYaw != nullptr;
    sweep->direction.x = request->direction->x * 10.0f;
    sweep->direction.y = request->direction->z * 10.0f;
    if (circle) {
        query.shape.extended10.position.x = request->position->x;
        query.shape.extended10.position.y = request->position->z;
        query.shape.extended10.width = request->radius;
    } else {
        sweep->position.x = request->position->x;
        sweep->position.y = request->position->z;
    }
    sweep->CRQ_U1 result.flags.alternate = 0;
    if (request->mask & 1U)
        COLS_TraceSweptMap(&query, &hitKind, &fraction);
    if ((request->mask & 2U) && fraction > 0.0f) {
        COLS_TraceSweptCharacters(&query, &hitKind, &fraction);
        if (fraction > 0.0f)
            COLS_TraceSweptAuxiliary(&query, &hitKind, &fraction);
    }

    if (request->hitYaw && hitKind == 1)
        *request->hitYaw = sweep->CRQ_U1 result.hitRecord;
#endif

    if (hitKind == 1 && !(0.0f > fraction)) {
        const float scaled = fraction * 10.0f;
        distance = 10.0f > scaled ? scaled : 10.0f;
    } else {
        distance = hitKind == 2 ? 0.0f : 10.0f;
    }
    g_sceneRaycastHitKind = hitKind;
    return distance;
}

float ryoComputeNavAngleDeltaAtYaw(const Vector3 *probe, int32_t yaw, int32_t *difference, float radius) {
#if SHENMUE_IS_S1
    NavigationSweepRequest request;
    Vector3 direction;
#else
    Vector3 direction;
    NavigationSweepRequest request;
#endif
    const int32_t characters = CCOW_CheckStateFlags(g_playerCharacter, 4);
    const int32_t map = CCOW_CheckStateFlags(g_playerCharacter, 2);
    if (!map && !characters)
        return 10.0f;
#if SHENMUE_IS_S1
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(yaw);
#else
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw)));
#endif
    direction.x = 0.0f;
    direction.y = 0.0f;
    direction.z = 1.0f;
    Matrix4x4_TransformPoint(&direction, &direction);
    Matrix4x4_Pop(1);
    request.position = probe;
    request.direction = &direction;
    request.hitYaw = difference;
    request.radius = radius;
#if SHENMUE_IS_S1
    if (!map)
        request.mask = 6U;
    else if (!characters)
        request.mask = 1U;
    else
        request.mask = 7U;
#else
    request.mask = map ? (characters ? 3U : 1U) : 2U;
#endif
    return navTraceMovement(&request);
}

#if SHENMUE_IS_S1
float navGetTurnProbeSpeedLimit(const Vector3 *probe, int32_t yaw) {
    float result;
    float distance;
    distance = ryoComputeNavAngleDeltaAtYaw(probe, yaw, &g_navigationTurnProbeYaw, 0.0f);
    if ((g_navigationTurnProbeYaw < 0 ? -g_navigationTurnProbeYaw : g_navigationTurnProbeYaw) >= 0x2000) {
        result = 10.0f;
    } else {
        result = distance * SinFixed((0x4000 - g_navigationTurnProbeYaw) < 0 ? -(0x4000 - g_navigationTurnProbeYaw) : (0x4000 - g_navigationTurnProbeYaw));
    }
    return result;
}
#else
float navGetTurnProbeSpeedLimit(const Vector3 *probe, int32_t yaw) {
    int32_t angle;
    const float distance = ryoComputeNavAngleDeltaAtYaw(probe, yaw, &g_navigationTurnProbeYaw, 0.0f);
    const int32_t magnitude = g_navigationTurnProbeYaw < 0 ? -g_navigationTurnProbeYaw : g_navigationTurnProbeYaw;
    if (magnitude >= 0x2000)
        return 10.0f;
    angle = 0x4000 - g_navigationTurnProbeYaw;
    return distance * SinFixed(angle < 0 ? -angle : angle);
}
#endif

float ryoComputeSpeed01FromYawAndClearance(int32_t mode, register const Vector3 *probe, int32_t probeYaw, int32_t baseYaw) {
    int32_t facingDifference;
    int32_t bias;
    float limit;
    float radius;
    float distance;
    int32_t magnitude;
    int32_t facingYaw;
    int32_t facingMagnitude;
    g_navigationSpeedWasLimited = 0;

    switch (g_currentTurnMode) {
    case 1:
        bias = 0xe38;
        break;
    case 3:
        bias = 0xf1c8;
        break;
    default:
        bias = 0;
    }
    limit = 10.0f;
    if (bias)
        limit = navGetTurnProbeSpeedLimit(probe, probeYaw + bias);
#if SHENMUE_IS_S1
    g_navigationProbeYawDelta = ((int16_t)((*(int16_t *)&g_navigationProbeYawDelta) + g_navigationMovementBaseYaw - baseYaw));
#else
    g_navigationProbeYawDelta = ((int16_t)(((int16_t)(g_navigationProbeYawDelta)) + g_navigationMovementBaseYaw - baseYaw));
#endif
    radius = CCOW_GetRadialExtent(g_playerCharacter);
    distance = ryoComputeNavAngleDeltaAtYaw(probe, probeYaw, &g_navigationProbeYawDelta, radius);
    g_navigationPreviousHitSource = g_sceneRaycastSource;
    g_navigationPreviousHitKind = g_sceneRaycastHitKind;
    g_navigationMovementBaseYaw = baseYaw;
    if (!mode) {
        g_navigationSavedBaseYaw = baseYaw;
        g_navigationSavedProbePosition = *probe;
        navGetOffsetPoint(probe, g_navigationMovementBaseYaw, &g_navigationForwardProbePosition, distance);
    }
    switch (mode) {
    case 0:
        g_navigationNegativeYawOffset = 0;
        g_navigationPositiveYawOffset = 0;
        break;
    case 1:
        g_navigationPositiveYawOffset = 0;
        break;
    case 2:
        g_navigationNegativeYawOffset = 0;
        break;
    }
    g_navigationMovementYawOffset = 0;
    g_navigationLateralDistance = 9999.0f;
    magnitude = g_navigationProbeYawDelta < 0 ? -g_navigationProbeYawDelta : g_navigationProbeYawDelta;
    facingYaw = navGetFacingYaw();
#if SHENMUE_IS_S1
    facingDifference = ((int16_t)(((int16_t)(facingYaw - g_navigationMovementBaseYaw)) + (*(int16_t *)&g_navigationProbeYawDelta)));
#else
    facingDifference = ((int16_t)(((int16_t)(facingYaw - g_navigationMovementBaseYaw)) + ((int16_t)(g_navigationProbeYawDelta))));
#endif
    facingMagnitude = facingDifference < 0 ? -facingDifference : facingDifference;
    g_navigationProbeDistance = distance;
    if (magnitude <= 0x4000) {
        int32_t yaw;
        int32_t positive;
        int32_t negative;

#if SHENMUE_IS_S1
        g_navigationLateralDistance = distance * SinFixed((0x4000 - g_navigationProbeYawDelta) < 0 ? -(0x4000 - g_navigationProbeYawDelta) : (0x4000 - g_navigationProbeYawDelta));
        g_navigationMovementYawOffset = ((int16_t)(g_navigationProbeYawDelta + (g_navigationProbeYawDelta > 0 ? -0x4000 : 0x4000)));
        yaw = baseYaw + g_navigationMovementYawOffset;
        if (g_navigationMovementYawOffset >= 0) {
            positive = yaw;
            negative = yaw - 0x8000;
        } else {
            positive = yaw + 0x8000;
            negative = yaw;
        }
        switch (mode) {
        case 0:
            g_navigationPositiveYawOffset = positive - g_navigationMovementBaseYaw;
            g_navigationNegativeYawOffset = negative - g_navigationMovementBaseYaw;
            break;
        case 1:
            g_navigationPositiveYawOffset = positive - g_navigationMovementBaseYaw;
            break;
        case 2:
            g_navigationNegativeYawOffset = negative - g_navigationMovementBaseYaw;
            break;
        }
#else
        const int32_t angle = 0x4000 - g_navigationProbeYawDelta;
        g_navigationLateralDistance = distance * SinFixed(angle < 0 ? -angle : angle);
        g_navigationMovementYawOffset = ((int16_t)(g_navigationProbeYawDelta + (g_navigationProbeYawDelta > 0 ? -0x4000 : 0x4000)));
        yaw = baseYaw + g_navigationMovementYawOffset;
        positive = g_navigationMovementYawOffset < 0 ? yaw + 0x8000 : yaw;
        negative = g_navigationMovementYawOffset < 0 ? yaw : yaw - 0x8000;
        if (!mode || mode == 1)
            g_navigationPositiveYawOffset = positive - g_navigationMovementBaseYaw;
        if (!mode || mode == 2)
            g_navigationNegativeYawOffset = negative - g_navigationMovementBaseYaw;
#endif
    }
#if SHENMUE_IS_S1
    if (CCOW_GetAvoidanceResult(g_playerCharacter) == 2)
#else
    if (GetPlayerAnimationState() == 2 && g_navigationRootMovementLength == 0.0f)
#endif
        return 0.0f;
    if (magnitude <= 0x4000 && (magnitude >= 0x1555 || facingMagnitude >= 0x1555)) {
        float bounded;
        if (distance > limit) {
            g_navigationSpeedWasLimited = 1;
            return limit;
        }
        bounded = distance > g_navigationRecomputedSpeed ? distance : g_navigationRecomputedSpeed;
        return 10.0f > bounded ? (distance > g_navigationRecomputedSpeed ? distance : g_navigationRecomputedSpeed) : 10.0f;
    }
    return 10.0f > distance ? distance : 10.0f;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
float navProbeDesiredYaw(int32_t unused, int32_t previousYaw, float radius) {
    float result;
    result = ryoComputeNavAngleDeltaAtYaw(&g_navigationSavedProbePosition,
        CHAR_GetLocalYaw(g_playerCharacter) + previousYaw - charaGetWorldYaw(g_playerCharacter) + 0x8000, nullptr, radius);
    g_navigationRecomputedSpeed = result;
    return result;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
float navProbeDesiredYaw(int32_t yaw, int32_t unused, float radius) {
    const int32_t localYaw = CHAR_GetLocalYaw(g_playerCharacter);
    const int32_t worldYaw = charaGetWorldYaw(g_playerCharacter);
    const float result = ryoComputeNavAngleDeltaAtYaw(&g_navigationSavedProbePosition, localYaw + yaw - worldYaw + 0x8000, nullptr, radius);
    g_navigationRecomputedSpeed = result;
    return result;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
#if SHENMUE_IS_S1
void navUpdateMovementConstraintFlags() {
    float threshold;
    if (navGetScriptControlState() == 1) {
        g_navigationTurnConstraintActive = 0;
        g_navigationSpeedConstraintActive = 0;
        return;
    }
    switch (GetPlayerAnimationState()) {
    case 6:
    case 7:
        threshold = 0.72999996f;
        break;
    case 2:
    case 3:
        threshold = 0.25f;
        break;
    case 0:
    default:
        threshold = 0.099999995f;
        break;
    }
    if (!(g_navigationInputSpeed > threshold))
        g_navigationSpeedConstraintActive = 1;
    else
        g_navigationSpeedConstraintActive = 0;
    if (CPCT_IsDirectionInput(0x1000) || navIsMovementBlendActive() || CPCT_IsDirectionInput(0)) {
        const int32_t magnitude = g_navigationMovementYawOffset < 0 ? -g_navigationMovementYawOffset : g_navigationMovementYawOffset;
        if (magnitude > 0x31c7)
            g_navigationTurnConstraintActive = 1;
        else
            g_navigationTurnConstraintActive = 0;
    } else if (CPCT_IsDirectionInput(0x4000)) {
        if (g_navigationMovementYawOffset < -0x1555 && g_navigationMovementYawOffset > -0x31c7)
            g_navigationTurnConstraintActive = 1;
        else
            g_navigationTurnConstraintActive = 0;
    } else if (CPCT_IsDirectionInput(0x8000)) {
        if (g_navigationMovementYawOffset > 0x1555 && g_navigationMovementYawOffset < 0x31c7)
            g_navigationTurnConstraintActive = 1;
        else
            g_navigationTurnConstraintActive = 0;
    }
}
#else
void navUpdateMovementConstraintFlags() {
    int32_t difference;
    int32_t animation;
    float threshold;
    const InputSlot *const input = navGetInput();
    difference = ((int16_t)(g_navigationMovementYawOffset + g_navigationMovementBaseYaw - navGetFacingYaw()));
    if (navGetScriptControlState() == 1) {
        g_navigationTurnConstraintActive = 0;
        g_navigationSpeedConstraintActive = 0;
        return;
    }
    animation = GetPlayerAnimationState();

    if (animation == 2 || animation == 3)
        threshold = 0.25f;
    else if (animation == 6 || animation == 7)
        threshold = 0.72999996f;
    else
        threshold = 0.099999994f;
    g_navigationSpeedConstraintActive = g_navigationInputSpeed > threshold ? 0 : 1;
    if (g_playerDiagonalWalkStartsEnabled) {
        const int32_t magnitude = difference < 0 ? -difference : difference;
        g_navigationTurnConstraintActive = magnitude > 0x31c7 ? 1 : 0;
    } else if ((input->held & 0xf000U) == 0x1000U || navIsMovementBlendActive() || !(input->held & 0xf000U)) {
        const int32_t magnitude = g_navigationMovementYawOffset < 0 ? -g_navigationMovementYawOffset : g_navigationMovementYawOffset;
        g_navigationTurnConstraintActive = magnitude > 0x31c7 ? 1 : 0;
    } else if (input->held & 0x4000U) {
        g_navigationTurnConstraintActive = g_navigationMovementYawOffset < -0x1555 && g_navigationMovementYawOffset > -0x31c7 ? 1 : 0;
    } else if (input->held & 0x8000U) {
        g_navigationTurnConstraintActive = g_navigationMovementYawOffset > 0x1555 && g_navigationMovementYawOffset < 0x31c7 ? 1 : 0;
    }
}
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void CPCT_EnableDeltaYaw(void) {
    g_deltaYaw = 1;
}

void CPCT_ClearDeltaYaw(void) {
    g_deltaYaw = 0;
}

int32_t CPCT_GetDeltaYaw(void) {
    return g_deltaYaw;
}
#endif

#if SHENMUE_IS_S1
void cpctUpdateStartAnimSpeedAndMovementFlags(MotionInformationWork *motion) {
#else
void cpctUpdateStartAnimSpeedAndMovementFlags(MotionInformationPrefix *motion) {
#endif
#if SHENMUE_IS_S1
    float limit = 1.0f;
    float window;
    if (MOTI_GetCurrentAnimationId(motion) == 724 && motiCheckLocomotionState(motion)) {
        CPCT_SetStartAnimationSpeed(limit, limit);
        return;
    }
    if (g_currentTurnMode == 14 || g_currentTurnMode == 15 || !navGetControlSignal()) {
        if (CPCT_IsLookInputRequested() || CAME_UpdateAnalogPressure(2) != 0.0f)
            window = 8.0f;
        else
            window = 2.0f;
        CPCT_SetStartAnimationSpeed(0.0f, window);
        return;
    }
    if (g_navigationTurnConstraintActive) {
        float target;
        if (cpctGetCurrFrmCnt())
            target = (CPCT_GetSpeedScale() + -1.0f) * 0.5f;
        else
            target = (g_navigationInputSpeed + -1.0f) * 0.5f;
        if (!(target > 0.0f))
            target = 0.0f;
        if (limit > target)
            limit = target;
        if (g_deltaYaw) {
            if (!(MOTI_GetInterpolationAmount(motion) > 0.0f))
                g_deltaYaw = 0;
            else
                limit = 0.0f;
        }
        if (CPCT_GetStartAnimationSpeed() > limit) {
            if (motion->walkBlendAnimId == 65)
                window = 3.0f;
            else
                window = 2.0f;
            if (g_navigationSpeedWasLimited)
                window *= 2.0f;
            CPCT_SetStartAnimationSpeed(limit, window);
        }
    }
#else
    if (MOTN_GetSignedCurrentAnimationId(motion) == 724 && motiCheckLocomotionState(motion)) {
        CPCT_SetStartAnimationSpeed(1.0f, 1.0f);
        return;
    }
    if (g_currentTurnMode != 14 && g_currentTurnMode != 15 && g_playerMovementState != 0) {
        float target;
        if (cpctGetCurrFrmCnt() || !navGetTurnConstraintActive())
            return;
        target = (g_navigationInputSpeed - 1.0f) * 0.5f;
        if (!(target > 0.0f))
            target = 0.0f;
        if (!(1.0f > target))
            target = 1.0f;
        if (g_deltaYaw) {
            if (motion->interpolationAmount > 0.0f)
                target = 0.0f;
            else
                g_deltaYaw = 0;
        }
        if (CPCT_GetStartAnimationSpeed() > target) {
            float window = motion->walkBlendAnimationId == 65 ? 3.0f : 2.0f;
            if (g_navigationSpeedWasLimited)
                window *= 2.0f;
            CPCT_SetStartAnimationSpeed(target, window);
        }
        return;
    }
    CPCT_SetStartAnimationSpeed(0.0f, 2.0f);
#endif
}

void navSetMovementEnabled(int32_t enabled) {
    g_navigationMovementEnabled = enabled;
}

#if SHENMUE_IS_DEMO
int32_t navGetNavigationMovementEnabled() {
    return g_navigationMovementEnabled;
}
#endif

#if SHENMUE_IS_DEMO
float navGetNavigationInputSpeed() {
    return g_navigationInputSpeed;
}
#endif

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
int32_t navGetMovementEnabled() {
    return g_navigationMovementEnabled;
}

float navGetInputSpeed() {
    return g_navigationInputSpeed;
}

void CPCT_InitializeNavigation(Character *character) {
    SetPlayerAnimationRate(1.0f);
    ryoResetTurnMode();
    cewpUpdatePlayerYaw(character);
    g_navigationProbeResetPending = 0;
    g_navigationRootPositionPending = 0;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
void CPCT_InitializeNavigation(Character *character) {
    SetPlayerAnimationRate(1.0f);
    ryoResetTurnMode();
    CPCT_SelectAnimationSet(0);
    cewpUpdatePlayerYaw(character);
    g_navigationProbeResetPending = 0;
    g_navigationRootPositionPending = 0;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
#if SHENMUE_IS_S1
void ryoUpdateTurnDirectionMask() {
    switch (g_currentTurnMode) {
    case 6:
        g_turnDirectionMask = 0x4000;
        g_previousTurnNavigationPosition = g_playerNavigationPosition;
        break;
    case 7:
        g_turnDirectionMask = 0x8000;
        g_previousTurnNavigationPosition = g_playerNavigationPosition;
        break;
    }
}

#endif
void PlayerMovementInputStateController(InputSlot *input) {
    int32_t movement;
    if (g_turningPhase == 3)
        return;
#if SHENMUE_IS_S1
    movement = navGetControlSignal();
#else
    movement = g_playerMovementState;
#endif
#if SHENMUE_IS_S1
    if (g_currentTurnMode == 5 || g_currentTurnMode == 6 || g_currentTurnMode == 7 || g_currentTurnMode == 14 || g_currentTurnMode == 16 ||
        (g_currentTurnMode == 15 && !ryoCanMove()))
#else
    if (g_currentTurnMode == 5 || g_currentTurnMode == 6 || g_currentTurnMode == 7 || g_currentTurnMode == 14 || g_currentTurnMode == 20 ||
        (g_currentTurnMode == 15 && !ryoCanMove()) || g_currentTurnMode == 16 || g_currentTurnMode == 18 || g_currentTurnMode == 19 ||
        (g_currentTurnMode == 17 && movement == 0))
#endif
        return;
    g_turnDirectionMask &= input->held;
    if (g_turnDirectionMask && !(CalculatePlanarDistanceBetweenPoints(&g_previousTurnNavigationPosition, &g_playerNavigationPosition) < 1.0f))
        g_turnDirectionMask = 0;
    input->held &= ~g_turnDirectionMask;
    input->pressedPriority &= ~g_turnDirectionMask;
#if SHENMUE_IS_S1
    if ((GetPlayerAnimationState() == 0 || GetPlayerAnimationState() == 11) &&
#else
    if (GetPlayerAnimationState() == 0 &&
#endif
        (movement == 1 || movement == 13 || movement == 7 || movement == 8 || movement == 9 || movement == 10 || movement == 11 || movement == 12)) {
        g_currentTurnMode = 5;

#if SHENMUE_IS_DEMO
    } else if (movement == 19) {
        g_currentTurnMode = 16;
    } else if (movement == 26) {
        g_currentTurnMode = 17;
    } else if (movement == 24) {
        g_currentTurnMode = 18;
    } else if (movement == 25) {
        g_currentTurnMode = 19;

#endif
    } else if (movement == 4) {
        g_currentTurnMode = 14;
    } else if (movement == 16) {
        g_currentTurnMode = 10;
    } else if (movement == 17) {
        g_currentTurnMode = 11;
    } else if (g_playerMotion->interpolationAmount > 0.0f && movement == 0) {
        g_currentTurnMode = 15;
    } else if (g_turningPhase == 1) {
        if ((input->held & 0x5000U) == 0x5000U)
            g_currentTurnMode = 6;
        else if ((input->held & 0x9000U) == 0x9000U)
            g_currentTurnMode = 7;
        else if (input->held & 0x4000U)
            g_currentTurnMode = 6;
        else if (input->held & 0x8000U)
            g_currentTurnMode = 7;
    } else if (input->held & 0xc000U) {
        if (ryoCanMove()) {
            if (input->held & 0x8000U)
                g_currentTurnMode = 3;
            else if (input->held & 0x4000U)
                g_currentTurnMode = 1;
        } else {
            g_currentTurnMode = 0;
        }
    } else {
        g_currentTurnMode = 0;
    }
    switch (g_currentTurnMode) {
    case 5:
        switch (movement) {
        case 1:
            g_targetPlayerYaw = ((int16_t)(CPCT_GetLastMovementFacingYaw() - 0x8000));
            CPCT_ResetMovementInputState();
            g_turningPhase = 1;
            break;
#if SHENMUE_IS_S1
        case 7:
            g_targetPlayerYaw = ((int16_t)(g_currentPlayerYaw + 0x1000));
            CPCT_ResetMovementInputState();
            g_turningPhase = 1;
            break;
        case 8:
            g_targetPlayerYaw = ((int16_t)(g_currentPlayerYaw - 0x1000));
            CPCT_ResetMovementInputState();
            g_turningPhase = 1;
            break;
        case 9:
            g_targetPlayerYaw = ((int16_t)(g_currentPlayerYaw + 0x2000));
            CPCT_ResetMovementInputState();
            g_turningPhase = 1;
            break;
        case 10:
            g_targetPlayerYaw = ((int16_t)(g_currentPlayerYaw - 0x2000));
            CPCT_ResetMovementInputState();
            g_turningPhase = 1;
            break;
#else
        case 7:
        case 8:
        case 9:
        case 10:
            g_targetPlayerYaw = ((int16_t)(g_currentPlayerYaw + (movement == 7 ? 0x1000 : movement == 8 ? -0x1000 : movement == 9 ? 0x2000 : -0x2000)));
            CPCT_ResetMovementInputState();
            g_turningPhase = 1;
            break;
#endif
        case 13:
            g_targetPlayerYaw = ((int16_t)(g_currentPlayerYaw - 0x8000));
            CPCT_ResetMovementInputState();
            g_turningPhase = 1;
            break;
        case 11:
        case 12:
            g_targetPlayerYaw = ((int16_t)(g_currentPlayerYaw + navGetRetainedTurnYaw()));
            g_turningPhase = 1;
            break;
        default:
            if (navFindLegalFacing(&g_playerNavigationPosition, g_currentPlayerYaw - 0x8000, 2)) {
                int32_t difference;
                g_targetPlayerYaw = navGetPathTurnYaw();
                difference = ((int16_t)(g_targetPlayerYaw - g_currentPlayerYaw));
                if ((difference < 0 ? -difference : difference) < 0x4001)
                    g_targetPlayerYaw = ((int16_t)(g_currentPlayerYaw - 0x8000));
            }
            break;
        }
        break;
    case 6:
        if (navFindLegalFacing(&g_playerNavigationPosition, g_currentPlayerYaw, 0))
            g_targetPlayerYaw = navGetPathTurnYaw();
        break;
    case 7:
        if (navFindLegalFacing(&g_playerNavigationPosition, g_currentPlayerYaw, 3))
            g_targetPlayerYaw = navGetPathTurnYaw();
        break;
    case 8:
        if (navFindLegalFacing(&g_playerNavigationPosition, g_currentPlayerYaw + 0x4000, 2))
            g_targetPlayerYaw = navGetPathTurnYaw();
        break;
    case 9:
        if (navFindLegalFacing(&g_playerNavigationPosition, g_currentPlayerYaw - 0x4000, 2))
            g_targetPlayerYaw = navGetPathTurnYaw();
        break;
    case 14:
#if SHENMUE_IS_S1
    case 16:
#else
    case 20:
#endif
        g_targetPlayerYaw = ((int16_t)(g_currentPlayerYaw - 0x8000));
        break;
    }
#if SHENMUE_IS_S1
    if (g_currentTurnMode == 8) {
        const int16_t difference = ((int16_t)(g_targetPlayerYaw - g_currentPlayerYaw - 0x2aaa));
        if ((difference < 0 ? -difference : difference) < 0x2001)
            g_currentTurnMode = 6;
        else
            g_currentTurnMode = 0;
    } else if (g_currentTurnMode == 9) {
        const int16_t difference = ((int16_t)(g_targetPlayerYaw - g_currentPlayerYaw + 0x2aaa));
        if ((difference < 0 ? -difference : difference) < 0x2001)
            g_currentTurnMode = 7;
        else
            g_currentTurnMode = 0;
    }
    ryoUpdateTurnDirectionMask();
#else
    if (g_currentTurnMode == 8) {
        const int16_t difference = ((int16_t)(g_targetPlayerYaw - g_currentPlayerYaw - 0x2aaa));
        g_currentTurnMode = (difference < 0 ? -difference : difference) < 0x2001 ? 6 : 0;
    } else if (g_currentTurnMode == 9) {
        const int16_t difference = ((int16_t)(g_targetPlayerYaw - g_currentPlayerYaw + 0x2aaa));
        g_currentTurnMode = (difference < 0 ? -difference : difference) < 0x2001 ? 7 : 0;
    }
    if (g_currentTurnMode == 6) {
        g_turnDirectionMask = 0x4000;
        g_previousTurnNavigationPosition = g_playerNavigationPosition;
    } else if (g_currentTurnMode == 7) {
        g_turnDirectionMask = 0x8000;
        g_previousTurnNavigationPosition = g_playerNavigationPosition;
    }
#endif
}

void ryoUpdateEntityPositionForNavigation(Character *character) {
#if SHENMUE_IS_DEMO
    Vector3 displacement;
    CHAR_GetAccumulatedDisplacement(character, &displacement);
    g_navigationRootMovementLength = CalculatePlanarMagnitude(displacement.x, displacement.z);
#endif
    if (g_navHasNoLegalFacing) {
#if SHENMUE_IS_S1
        CHAR_GetPosition(character, &g_navigationNextPosition);
#else
        CHAR_GetLocalPosition(character, &g_navigationNextPosition);
#endif
#if SHENMUE_IS_DEMO
        g_navigationNextPosition.x += displacement.x;
        g_navigationNextPosition.y += displacement.y;
        g_navigationNextPosition.z += displacement.z;
#endif
        g_playerNavigationPosition = g_navigationNextPosition;
    } else {
        if (navGetPathState() != 1 && g_navigationProbeResetPending) {
            ryoCalcCurrentYaw();
            navResetSteeringProbeState(&g_playerNavigationPosition, g_currentPlayerYaw);
            ClearForcedControlPoint();
            g_navigationProbeResetPending = 0;
        } else if (g_navigationRootPositionPending) {
            MOTI_GetCurrentRootPosition(g_playerMotion, &g_playerNavigationPosition);
            g_playerNavigationPosition.y = MapProbe_UpdateIntersectionStateAtPoint(&g_playerNavigationPosition);
            g_navigationRootPositionPending = 0;
        }
        g_navigationNextPosition = g_playerNavigationPosition;
    }
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
int32_t navIsFacingYawConstrained(void) {
    const struct PlayerTurnState *const turn = &g_playerTurnState;
    if ((int8_t)turn->resolveMode == 4 || (int8_t)turn->resolveMode == 5)
        return 1;
    return 0;
}
#endif

int32_t shenGetYawTarget(Character *character, int32_t mode, int32_t previous) {
    register int32_t yaw;
    int32_t result;
    switch (mode) {
    case 1:
        result = SCEN_GetBoneFacingYaw(character, 3, 6);
        break;
    case 2:
        result = ((int16_t)(charaGetWorldYaw(character)));
        break;
    case 3:
        if (((int8_t)(g_playerTurnState.strafeBlocked)) == 1) {
            yaw = charaGetWorldYaw(character);
            yaw += charaGetWorldYaw(character);
            yaw -= MOTM_GetWorldYaw(character);
            result = ((int16_t)(yaw));
        } else {
            result = ((int16_t)(MOTM_GetWorldYaw(character)));
        }
        break;
    case 4:
        yaw = charaGetWorldYaw(character);
        yaw += navGetRetainedTurnYaw();
        result = ((int16_t)(yaw));
        break;
    case 5:
        result = previous;
        break;
    case 6:
        result = navGetDesiredYaw();
        break;
    case 0:
    default:
        result = 0;
        break;
    }
    return result;
}

void ryoUpdateTurnAnimWithYaw(Character *character) {
#if SHENMUE_IS_S1
    int32_t mode = 0;
#else
    uint8_t mode = 0;
#endif
    float weight;
    int32_t delta;
    float yaw;
    int32_t result;
    const int32_t previous = g_playerTurnState.smoothedAnimationYaw;
#if SHENMUE_IS_S1
    const int32_t previousMode = (int8_t)g_playerTurnState.resolveMode;
#else
    const uint8_t previousMode = g_playerTurnState.resolveMode;
#endif
#if SHENMUE_IS_S1
    const int32_t movement = navGetControlSignal();
#else
    const int32_t movement = g_playerMovementState;
#endif
    const int32_t animation = GetPlayerAnimationState();
#if SHENMUE_IS_DEMO
    if (g_playerDiagonalWalkStartsEnabled)
        g_playerTurnState.frameCount = 9999;
    else
#endif
    if (g_playerTurnState.frameCount < 9999)
        ++g_playerTurnState.frameCount;
    switch (movement) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 14:
#if SHENMUE_IS_S1
    case 21:
        mode = 4;
        break;
    case 15:
    case 20:
        mode = 5;
        break;
#else
    case 22:
        mode = 4;
        break;
    case 15:
    case 21:
        mode = 5;
        break;
#endif
    }
#if SHENMUE_IS_S1
    if (!mode) {
        switch (animation) {
        case 10:
            if (previousMode == 4 || previousMode == 5)
                mode = 5;
            else
                mode = 3;
            break;
        case 4:
            mode = 3;
            break;
        case 1:
        case 5:
            if (previousMode == 5)
                mode = 5;
            else
                mode = 3;
            break;
        case 12:
            mode = 5;
            break;
        case 0:
        case 2:
        case 3:
        case 6:
        default:
            mode = 2;
        }
    }
#else
    if (!mode) {
        if (animation == 1 || animation == 5)
            mode = previousMode == 5 ? 5 : 6;
        else if (animation == 4)
            mode = 3;
        else if (animation == 10)
            mode = previousMode == 4 || previousMode == 5 ? 5 : 3;
        else if (animation == 12)
            mode = 5;
        else
            mode = 2;
    }
#endif
    if (g_navigationAnimationState != 1) {
        const int32_t current = MOTI_GetCurrentAnimationId(g_playerMotion);
#if SHENMUE_IS_S1
        bool hold = false;
        const bool turning = current == 606 || current == 610 || current == 623 || current == 1071 || current == 1076;
        if (turning || movement == 13) {
            if (g_turnPhaseTracking == 1)
                g_turnPhaseTracking = 2;
        } else {
            if (g_turnPhaseTracking == 2)
                g_turnPhaseTracking = 0;
            if (movement != 1 && (animation == 2 || animation == 6) && g_currentTurnMode != 14 && CPCT_IsDirectionInput(0x2000))
                hold = true;
        }
#else
        const InputSlot *const input = navGetInput();
        bool hold = false;
        const bool turning = current == 606 || current == 610 || current == 623 || current == 1071 || current == 1076;
        if (g_playerDiagonalWalkStartsEnabled && (input->pressedPriority & 0x200U)) {
            bool keep = false;
            if (animation == 1 || animation == 5) {
                const int32_t camera = -ReturnCurrentFixed16Angle();
                const int32_t heading = navGetNavigationHeading();
                int32_t difference = ((int16_t)(camera - heading));
                if (difference < 0) {
                    const int32_t secondCamera = -ReturnCurrentFixed16Angle();
                    difference = -((int16_t)(secondCamera - navGetNavigationHeading()));
                } else {
                    const int32_t secondCamera = -ReturnCurrentFixed16Angle();
                    difference = ((int16_t)(secondCamera - navGetNavigationHeading()));
                }
                keep = difference < 0x4000;
            }
            if (!keep) {
                g_playerDiagonalWalkStartsEnabled = 0;
                g_turnPhaseTracking = turning ? 2 : 0;
                if (input->held & 0x2000U) {
                    g_navigationAnimationState = 1;
                    g_blockedDirectionMask = input->held & 0xf000U;
                    g_blockedDirectionFrames = GetPlayerAnimationState() == 6 ? 20 : 24;
                }
                g_playerTurnState.frameCount = 0;
                g_playerTurnState.wrapPolicy = ((int8_t)(navChooseTurnWrapPolicy(1)));
            }
        } else if (!g_playerDiagonalWalkStartsEnabled && (input->pressedPriority & 0x200U) && !turning) {
            g_turnPhaseTracking = 1;
        } else if (turning || movement == 13) {
            if (g_turnPhaseTracking == 1)
                g_turnPhaseTracking = 2;
            else if (g_turnPhaseTracking == 2 && movement == 13)
                GetPlayerAnimationState();
        } else {
            if (g_turnPhaseTracking == 2)
                g_turnPhaseTracking = 0;
            if (g_playerDiagonalWalkStartsEnabled) {
                const int32_t extracted = MOTI_GetExtractedYaw(g_playerMotion);
                const int32_t camera = ReturnCurrentFixed16Angle();
                int32_t difference = ((int16_t)(camera + extracted));
                if (difference < 0) {
                    const int32_t second = MOTI_GetExtractedYaw(g_playerMotion);
                    difference = -((int16_t)(ReturnCurrentFixed16Angle() + second));
                } else {
                    const int32_t second = MOTI_GetExtractedYaw(g_playerMotion);
                    difference = ((int16_t)(ReturnCurrentFixed16Angle() + second));
                }
                if (difference <= 0x4000 && !(input->held & 0x2000U)) {
                    g_playerDiagonalWalkStartsEnabled = 0;
                    CAME_ResetFollowBlendForTurn();
                }
            }
            if (!g_playerDiagonalWalkStartsEnabled && movement != 1 && (animation == 2 || animation == 6) && g_currentTurnMode != 14 &&
                (input->held & 0xf000U) == 0x2000U)
                hold = true;
            if (g_playerDiagonalWalkStartsEnabled && animation == 6)
                g_playerDiagonalWalkStartsEnabled = 0;
        }
        if (g_playerDiagonalWalkStartsEnabled)
            mode = 5;
#endif
        if (hold) {
            if (g_playerTurnState.holdFrameCount < 9999)
                ++g_playerTurnState.holdFrameCount;
        } else {
            g_playerTurnState.holdFrameCount = 0;
        }
    }

    yaw = ((float)(previous));
    if (g_playerTurnState.frameCount < 20) {
        mode = 3;
        delta = shenGetYawTarget(character, mode, previous) - previous;
        delta = (int16_t)delta;
        weight = SHEN_FMA(0.149999992f, (float)g_playerTurnState.frameCount / 20.0f, 0.049999998f);
        switch (g_playerTurnState.wrapPolicy) {
        case 0:
            if (delta <= -0x78e3)
                delta += 0x10000;
            break;
        case 1:
            if (delta >= 0)
                delta -= 0x10000;
            break;
        case 2:
            if (delta < 0)
                delta += 0x10000;
            break;
        }
        result = (int16_t)(int32_t)SHEN_FMA(weight, (float)delta, yaw);
    } else if (mode != 4 && mode != 5) {
        delta = shenGetYawTarget(character, mode, previous) - previous;
        delta = (int16_t)delta;
        result = (int16_t)(int32_t)SHEN_FMA(0.19999999f, (float)delta, yaw);
    } else {
        result = shenGetYawTarget(character, mode, previous);
    }
    g_playerTurnState.smoothedAnimationYaw = result;
    g_playerTurnState.resolveMode = mode;
}

#if SHENMUE_IS_S1
void ryoUpdateLocomotionSpeedScalar(Character *character) {
    Vector3 position;
    if (!navHasRegionData() || navGetRegionFilterBypass())
        g_navHasNoLegalFacing = 1;
    else
        g_navHasNoLegalFacing = 0;
    ryoUpdateEntityPositionForNavigation(character);
    if (navIsRegionBypassActive()) {
        g_navigationInputSpeed = 10.0f;
    } else {
        float pathDistance;
        if (g_playerRootNode->child) {
            position = g_playerNavigationPosition;
            WorldToEntityLocalPoint(g_playerRootNode->child, &position);
        } else {
            position = g_playerNavigationPosition;
        }
        switch (navGetControlSignal()) {
        case 5:
        case 6:
        case 14:
        case 15:
        case 20:
        case 21:
            g_navigationInputSpeed = ryoComputeSpeed01FromYawAndClearance(navGetRetainedTurnYaw() >= 0 ? 1 : 2, &position,
                navGetDesiredYaw() + CHAR_GetLocalYaw(g_playerCharacter) - charaGetWorldYaw(g_playerCharacter), ((int16_t)(navGetDesiredYaw())));
            break;
        default:
            g_navigationInputSpeed = ryoComputeSpeed01FromYawAndClearance(0, &position,
                CHAR_GetLocalYaw(g_playerCharacter) + g_currentPlayerYaw - charaGetWorldYaw(g_playerCharacter),
                ((int16_t)(((int16_t)(g_currentPlayerYaw)) + 0x8000)));
            break;
        }
        pathDistance = g_navigationPathDistance;
        if (!(0.0f > pathDistance))
            g_navigationInputSpeed = pathDistance > g_navigationInputSpeed ? g_navigationInputSpeed : pathDistance;
    }
    navUpdateMovementConstraintFlags();
}
#else
void ryoUpdateLocomotionSpeedScalar(Character *character) {
    g_navHasNoLegalFacing = !navHasRegionData() || g_skipNavRegionFiltering ? 1 : 0;
    ryoUpdateEntityPositionForNavigation(character);
    if (navGetRegionBypass()) {
        g_navigationInputSpeed = 10.0f;
    } else
    {
        Vector3 position;
        int32_t movement;
        int32_t mode;
        int16_t baseYaw;
        int32_t relativeYaw;
        float pathDistance;
        position = g_playerNavigationPosition;
        if (g_playerRootNode->transformLink)
            LocalToEntityWorldPoint(g_playerRootNode->transformLink, &position);
        movement = ((int32_t)(navGetControlSignal()));

        if (movement == 5 || movement == 6 || movement == 14 || movement == 15 || movement == 21 || movement == 22) {
            int32_t desired;
            int32_t localYaw;
            int32_t worldYaw;
            baseYaw = ((int16_t)(navGetDesiredYaw()));
            desired = navGetDesiredYaw();
            localYaw = CHAR_GetLocalYaw(g_playerCharacter);
            worldYaw = charaGetWorldYaw(g_playerCharacter);
            relativeYaw = desired + localYaw - worldYaw;
            mode = navGetRetainedTurnYaw() < 0 ? 2 : 1;
        } else {
            int32_t localYaw;
            int32_t sum;
            baseYaw = ((int16_t)(g_currentPlayerYaw - 0x8000));
            localYaw = CHAR_GetLocalYaw(g_playerCharacter);
            sum = localYaw + g_currentPlayerYaw;
            relativeYaw = sum - charaGetWorldYaw(g_playerCharacter);
            mode = 0;
        }
        g_navigationInputSpeed = ryoComputeSpeed01FromYawAndClearance(mode, &position, relativeYaw, baseYaw);
        pathDistance = g_navigationPathDistance;
        if (!(0.0f > pathDistance))
            g_navigationInputSpeed = pathDistance > g_navigationInputSpeed ? g_navigationInputSpeed : pathDistance;
    }
    navUpdateMovementConstraintFlags();
}
#endif

void ryoDriveMotionAndTranslation(Character *character, register InputSlot *input) {
    int32_t startAnimation;
    register int32_t movement;
    register const int32_t idle = 0;
#if SHENMUE_IS_S1
    register MotionInformationWork *const motion = g_playerMotion;
#else
    MotionInformationPrefix *const motion = g_playerMotion;
#endif
#if SHENMUE_IS_S1
    startAnimation = MOTI_GetCurrentAnimationId(g_playerMotion);
    movement = navGetControlSignal();
#else
    startAnimation = MOTI_GetCurrentAnimationId(motion);
    movement = g_playerMovementState;
#endif
    ryoUpdateTurnAnimWithYaw(character);
#if SHENMUE_IS_S1
    if (movement == 15 || movement == 20)
#else
    if (movement == 15 || movement == 21)
#endif
        g_navigationAnimationState = idle;
    switch (g_navigationAnimationState) {
    case 2:
        CPCT_ClearInputTurnOffsets();
        if (!(input->held & g_blockedDirectionMask))
            g_navigationAnimationState = idle;
        break;
    case 1:
        CPCT_ClearInputTurnOffsets();
        if ((input->held & 0xf000U) != g_blockedDirectionMask || g_blockedDirectionFrames < 0) {
            g_navigationAnimationState = idle;
            g_blockedDirectionFrames = 0;
        } else {
            --g_blockedDirectionFrames;
        }
        break;
    case 3:
        CPCT_ClearInputTurnOffsets();
        if (navGetScriptControlState() == 1 || navGetPathState() != 1 || g_movementBlockedFrames > 14 || !g_blockedDirectionMask ||
            (input->held & ~g_blockedDirectionMask & 0xf000U))
            g_navigationAnimationState = idle;
        else
            g_blockedDirectionMask = input->held & 0xf000U;
        break;
    case 4:
    case 5:
    case 6:
#if SHENMUE_IS_S1
        if (!CPCT_IsDirectionInput(0x2000))
            g_navigationAnimationState = idle;
        CPCT_ClearInputTurnOffsets();
#else
        CPCT_ClearInputTurnOffsets();
        if (g_playerDiagonalWalkStartsEnabled || !(input->held & 0x2000U))
            g_navigationAnimationState = idle;
#endif
        break;
    }
    if (g_navigationMovementEnabled)
        cpctUpdateStartAnimSpeedAndMovementFlags(motion);
    MOTI_SetInterpolationAmount(motion, CPCT_UpdateSpeedBlend(motion));
    navUpdateRegionsFromControlPoints();
    PlayerMovementInputStateController(input);
#if SHENMUE_IS_S1
    navGetDesiredYaw();
    navUpdateSteeringAndResolveFacing(&g_playerNavigationPosition, g_currentPlayerYaw);
#else
    {
const int32_t pathState = navGetPathState();
    if (pathState == 0 || pathState == 1) {
        const int32_t probeYaw = ((int16_t)(navGetDesiredYaw() - 0x8000));
        const int32_t yaw = g_turningPhase == 2 || g_turningPhase == 3 ? g_resolvedAnimationYaw : g_currentPlayerYaw;
        navUpdateSteeringAndResolveFacing(&g_playerNavigationPosition, yaw, probeYaw);
    }
#endif
#if SHENMUE_IS_S1
    g_locomotionSpeed = !g_navigationTurnEnabled ? 0.0f : ryoUpdateCachedStates();
#else
    g_locomotionSpeed = g_navigationTurnEnabled ? ryoUpdateCachedStates() : 0.0f;
#endif
#if SHENMUE_IS_DEMO
    g_navigationTargetSpeedScale = g_navigationManualSpeedToggle ? 0.0f : 1.0f;
    if ((input->held & 0xc0U) == 0xc0U && (input->pressedPriority & 0xc0U))
        g_navigationManualSpeedToggle ^= 1;
    if (g_navigationSpeedScale != g_navigationTargetSpeedScale) {
        if (g_navigationTargetSpeedScale > g_navigationSpeedScale) {
            const float next = g_navigationSpeedScale + g_navigationSpeedBlendStep;
            g_navigationSpeedScale = g_navigationTargetSpeedScale > next ? next : g_navigationTargetSpeedScale;
        } else if (g_navigationSpeedScale > g_navigationTargetSpeedScale) {
            const float next = g_navigationSpeedScale - g_navigationSpeedBlendStep;
            g_navigationSpeedScale = next > g_navigationTargetSpeedScale ? next : g_navigationTargetSpeedScale;
        }
    }
#endif
    if (g_turningPhase == 0 || (g_turningPhase == 2 && GetPlayerAnimationState() != 11 && GetPlayerAnimationState() != 12) || g_turningPhase == 3) {
        switch (navGetPathState()) {
        case 1:
            if (navGetRegionBypass() == 1) {
                int32_t yaw;
                Vector3 projected;
#if SHENMUE_IS_S1
                CHAR_GetPosition(character, &projected);
#else
                CHAR_GetLocalPosition(character, &projected);
#endif
                if (navGetScriptControlState() == 1) {
                    g_navTemporaryYaw = ((int16_t)(navGetDesiredYaw() - 0x8000));
                } else {
                    if (cpctGetNavYawRecomputeEnabled()) {
                        const int32_t animation = GetPlayerAnimationState();
                        if (animation == 1 || animation == 2 || animation == 5 || animation == 6) {
                            const int16_t difference = ((int16_t)(g_navigationMovementBaseYaw + g_navigationMovementYawOffset - g_currentPlayerYaw - 0x8000));
                            if (difference > 0x16c)
                                g_currentPlayerYaw += 0x16c;
                            else if (difference < -0x16c)
                                g_currentPlayerYaw -= 0x16c;
                            else
                                g_currentPlayerYaw = ((int16_t)(g_navigationMovementBaseYaw + g_navigationMovementYawOffset - 0x8000));
                        }
                    }
                    g_navTemporaryYaw = g_currentPlayerYaw;
                }
                yaw = g_navTemporaryYaw;
                FindNearestControlPointForPos(&g_playerNavigationPosition, g_currentPlayerYaw, &projected);
                g_playerNavigationPosition = projected;
                g_currentPlayerYaw = yaw;
                break;
            }
        case 0: {
                int32_t animation;
                Vector3 projected;
                projected = g_playerNavigationPosition;
                animation = GetPlayerAnimationState();
                if (animation == 11 || animation == 12) {
                    CPCT_ClearInputTurnOffsets();
                } else {
                    int32_t yaw;
                    if (navGetScriptControlState() == 1)
                        g_navTemporaryYaw = ((int16_t)(navGetDesiredYaw() - 0x8000));
                    else
                        g_navTemporaryYaw = g_currentPlayerYaw;
                    if (navAdvancePath(&projected, &g_navTemporaryYaw, &g_navCachedDeltaYaw, g_locomotionSpeed) < 0 || g_locomotionSpeed == 0.0f)
                        yaw = ((int16_t)(charaGetWorldYaw(character) - 0x8000));
                    else
                        yaw = g_navTemporaryYaw;
                    FindNearestControlPointForPos(&g_playerNavigationPosition, g_currentPlayerYaw, &projected);
                    g_currentPlayerYaw = yaw;
                    g_playerNavigationPosition = projected;
                }
            break;
        }
        default:
            navResetSteeringProbeState(&g_playerNavigationPosition, g_currentPlayerYaw);
        }
    }
    ryoUpdateYawVelocity(g_currentPlayerYaw);
    shenGetAndSetPositionFor(character, motion);
#if SHENMUE_IS_S1
    if (g_navigationTurnEnabled) {
        switch (g_turningPhase) {
        case 0:
            if (g_currentTurnMode == 14) {
                if (MOTI_GetInterpolationAmount(motion) > 0.0f)
                    ryoRequestAnimWithTest(0xffff);
                else if (ryoRequestAnimWithTest(623))
                    g_turningPhase = 3;
            } else if (g_currentTurnMode == 16) {
                if (ryoRequestAnimWithTest(1407)) {
                    CPCT_ResetSpeedBlend();
                    g_turningPhase = 3;
                }
            } else if (g_currentTurnMode == 10) {
                g_currentPlayerYaw = ((int16_t)(g_currentPlayerYaw + 0x222));
            } else if (g_currentTurnMode == 11) {
                g_currentPlayerYaw = ((int16_t)(g_currentPlayerYaw - 0x222));
            } else if (g_currentTurnMode == 5 || g_currentTurnMode == 6 || g_currentTurnMode == 7) {
                goto resolveTurn;
            } else if ((movement == 3 || movement == 19 || movement == 15 || movement == 20) && g_navigationAnimationState != 5 &&
                       g_navigationAnimationState != 4 && g_navigationAnimationState != 6 && ryoCanMove()) {
                ryoRequestAnimWithTest(0xffff);
            } else if (g_currentTurnMode == 15) {
                if (g_playerMotion->interpolationAmount > 0.0f)
                    ryoRequestAnimWithTest(0xffff);
                else {
                    ryoRequestAnimWithTest(0xfffe);
                    g_currentTurnMode = 0;
                }
            } else {
                ryoRequestAnimWithTest(g_navigationAnimationState == 5 || g_navigationAnimationState == 4 || ryoCanMove() ? 0xffff : 0xfffe);
            }
            if (MOTI_GetCurrentAnimationId(g_playerMotion) == 1070 || MOTI_GetCurrentAnimationId(g_playerMotion) == 1075 || GetPlayerAnimationState() == 10) {
                g_turningPhase = 2;
                g_currentTurnMode = 5;
            }
            break;
        case 1:
        resolveTurn:
            if (g_currentTurnMode == 5 || g_currentTurnMode == 6 || g_currentTurnMode == 7) {
                const ResolvedLocomotion *const selected = ryoResolveTurnAnimFromRequestedYaw(5, ((int16_t)(g_targetPlayerYaw - 0x8000)));
                ryoRequestAnimWithTest(selected->animationId);
                g_playerMotion->pendingTurnEulerDelta.y = selected->residualYaw;
                g_turningPhase = 2;
            } else {
                ryoRequestAnimWithTest(0xfffe);
                if (navGetPathState() != 1)
                    g_turningPhase = 0;
            }
            break;
        case 2:
            g_currentPlayerYaw = ((int16_t)(motion->extractedYaw - 0x8000));
            if (MOTI_IsAnimationComplete(g_playerMotion)) {
                CPCT_CommitRetainedTurn();
                g_navigationProbeResetPending = 1;
                ryoRequestAnimWithTest(ryoCanMove() ? 0xffff : 0xfffe);
                ResetTurnSmoothing();
                navResetSteeringProbeState(&g_playerNavigationPosition, g_currentPlayerYaw);
                g_turningPhase = 0;
            }
            break;
        case 3: {
            register const bool requested = ryoRequestAnimWithTest(ryoCanMove() ? 0xffff : 0xfffe);
            if (!(GetPlayerAnimationState() == 1 || GetPlayerAnimationState() == 5 || GetPlayerAnimationState() == 3 || GetPlayerAnimationState() == 7 ||
                    GetPlayerAnimationState() == 4 || GetPlayerAnimationState() == 8 || GetPlayerAnimationState() == 10) ||
                requested) {
                ResetTurnSmoothing();
                navResetSteeringProbeState(&g_playerNavigationPosition, g_currentPlayerYaw);
                if (movement == 4 || !ryoCanMove())
                    CPCT_ResetMovementInputState();
                g_turningPhase = 0;
                if (startAnimation != 593)
                    g_currentPlayerYaw = ((int16_t)(motion->extractedYaw - 0x8000));
            }
            break;
        }
        }
    }
#else
    if (g_navigationTurnEnabled) {
        bool checkTurnAnimation = false;
        if (g_turningPhase == 0) {
            checkTurnAnimation = true;
            switch (g_currentTurnMode) {
            case 16:
                if (ryoRequestAnimWithTest(1311))
                    g_currentTurnMode = 0;
                break;
            case 17:
                if (ryoRequestAnimWithTest(1342))
                    g_currentTurnMode = 0;
                break;
            case 18:
                if (ryoRequestAnimWithTest(1343))
                    g_currentTurnMode = 0;
                break;
            case 19:
                if (ryoRequestAnimWithTest(1344))
                    g_currentTurnMode = 0;
                break;
            case 14:
                if (MOTI_GetInterpolationAmount(motion) > 0.0f)
                    ryoRequestAnimWithTest(0xffff);
                else if (ryoRequestAnimWithTest(623))
                    g_turningPhase = 3;
                break;
            case 20:
                if (ryoRequestAnimWithTest(1407)) {
                    CPCT_ResetSpeedBlend();
                    g_turningPhase = 3;
                }
                break;
            case 10:
                g_currentPlayerYaw = ((int16_t)(g_currentPlayerYaw + 0x222));
                break;
            case 11:
                g_currentPlayerYaw = ((int16_t)(g_currentPlayerYaw - 0x222));
                break;
            case 5:
            case 6:
            case 7: {
                const ResolvedLocomotion *const selected = ryoResolveTurnAnimFromRequestedYaw(5, ((int16_t)(g_targetPlayerYaw - 0x8000)));
                ryoRequestAnimWithTest(selected->animationId);
                g_playerMotion->pendingTurnYaw = selected->residualYaw;
                g_turningPhase = 2;
                checkTurnAnimation = false;
                break;
            }
            default:
                if ((movement == 3 || movement == 20 || movement == 15 || movement == 21) && g_navigationAnimationState != 5 &&
                    g_navigationAnimationState != 4 && g_navigationAnimationState != 6 && ryoCanMove()) {
                    ryoRequestAnimWithTest(0xffff);
                } else if (g_currentTurnMode == 15) {
                    if (MOTI_GetInterpolationAmount(g_playerMotion) > 0.0f)
                        ryoRequestAnimWithTest(0xffff);
                    else {
                        ryoRequestAnimWithTest(0xfffe);
                        g_currentTurnMode = 0;
                    }
                } else {
                    ryoRequestAnimWithTest(g_navigationAnimationState == 5 || g_navigationAnimationState == 4 || ryoCanMove() ? 0xffff : 0xfffe);
                }
                break;
            }
        } else if (g_turningPhase == 1) {
            if (g_currentTurnMode == 5 || g_currentTurnMode == 6 || g_currentTurnMode == 7) {
                const ResolvedLocomotion *const selected = ryoResolveTurnAnimFromRequestedYaw(5, ((int16_t)(g_targetPlayerYaw - 0x8000)));
                ryoRequestAnimWithTest(selected->animationId);
                g_playerMotion->pendingTurnYaw = selected->residualYaw;
                g_turningPhase = 2;
            } else {
                ryoRequestAnimWithTest(0xfffe);
                if (navGetPathState() != 1)
                    g_turningPhase = 0;
            }
        } else if (g_turningPhase == 2) {
            g_currentPlayerYaw = ((int16_t)(MOTI_GetExtractedYaw(motion) - 0x8000));
            if (MOTI_IsAnimationComplete(g_playerMotion)) {
                CPCT_CommitRetainedTurn();
                g_navigationProbeResetPending = 1;
                ryoRequestAnimWithTest(ryoCanMove() ? 0xffff : 0xfffe);
                ResetTurnSmoothing();
                navResetSteeringProbeState(&g_playerNavigationPosition, g_currentPlayerYaw);
                g_turningPhase = 0;
            }
        } else if (g_turningPhase == 3) {
            const bool requested = ryoRequestAnimWithTest(ryoCanMove() ? 0xffff : 0xfffe);
            if ((GetPlayerAnimationState() == 1 || GetPlayerAnimationState() == 5 || GetPlayerAnimationState() == 3 || GetPlayerAnimationState() == 7 ||
                    GetPlayerAnimationState() == 4 || GetPlayerAnimationState() == 8 || GetPlayerAnimationState() == 10) &&
                !requested) {
                if (startAnimation != 593)
                    g_currentPlayerYaw = ((int16_t)(MOTI_GetExtractedYaw(motion) - 0x8000));
            } else {
                ResetTurnSmoothing();
                navResetSteeringProbeState(&g_playerNavigationPosition, g_currentPlayerYaw);
                if (movement == 4 || !ryoCanMove())
                    CPCT_ResetMovementInputState();
                g_turningPhase = 0;
            }
        }
        if (checkTurnAnimation) {
            if (MOTI_GetCurrentAnimationId(g_playerMotion) == 1070 || MOTI_GetCurrentAnimationId(g_playerMotion) == 1075 || GetPlayerAnimationState() == 10) {
                g_turningPhase = 2;
                g_currentTurnMode = 5;
            }
        }
    }
#endif
#if SHENMUE_IS_S1
    if (g_turningPhase == 0 || g_turningPhase == 1)
#else
    if ((g_turningPhase == 0 || g_turningPhase == 1) && GetPlayerAnimationState() != 9)
#endif
        CHAR_SetWorldYaw(character, g_currentPlayerYaw + 0x8000);
#if SHENMUE_IS_S1
    switch (g_turningPhase) {
    case 0:
        if (movement != 5 && movement != 6 && movement != 14 && movement != 15 && movement != 20 && movement != 21)
            GetPlayerAnimationState();
    case 1: {
        const int32_t animation = GetPlayerAnimationState();
        if (animation == 1 || animation == 4 || animation == 5 || animation == 8) {
            g_turningPhase = 3;
            navResetSteeringProbeState(&g_playerNavigationPosition, ryoGetResolvedAnimationYaw());
        } else if (animation == 10) {
            navResetSteeringProbeState(&g_playerNavigationPosition, ryoGetResolvedAnimationYaw());
        }
    }
    }
#else
    if (g_turningPhase == 0 || g_turningPhase == 1) {
        int32_t animation;
        if (g_turningPhase == 0 && movement != 5 && movement != 6 && movement != 14 && movement != 15 && movement != 21 && movement != 22)
            GetPlayerAnimationState();
        animation = GetPlayerAnimationState();
        if (animation == 1 || animation == 4 || animation == 5 || animation == 8) {
            g_turningPhase = 3;
            navResetSteeringProbeState(&g_playerNavigationPosition, g_resolvedAnimationYaw);
        } else if (animation == 10) {
            navResetSteeringProbeState(&g_playerNavigationPosition, g_resolvedAnimationYaw);
        }
    }
#endif
    ryoUpdateAnimPlayRateFromState();
    if (navGetPathState() == 1 && (GetPlayerAnimationState() == 3 || GetPlayerAnimationState() == 7 || GetPlayerAnimationState() == 0)) {
        if (!g_movementBlockedFrames) {
            g_blockedDirectionMask = input->held & 0xf000U;
            g_navigationAnimationState = 3;
        }
        if (g_movementBlockedFrames < 600)
            ++g_movementBlockedFrames;
    } else {
        g_movementBlockedFrames = 0;
    }
    g_navigationRootPositionPending = motion->trackedNodeIndex != 10;

#if SHENMUE_IS_S1
#else
}
#endif
}

bool navIsProbeHeightAllowed(float height) {
    if (g_playerNavigationPosition.y + -2.0f <= height && height <= g_playerNavigationPosition.y + 2.0f)
        return true;
    return false;
}

#if SHENMUE_IS_DEMO
void navSetStrafeBlocked(uint8_t value) {
    g_playerTurnState.strafeBlocked = value;
}
#endif

#if SHENMUE_IS_DEMO
int32_t navGetCurrentPlayerYaw() {
    return g_currentPlayerYaw;
}
#endif

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
int32_t navGetCameraFacingYaw() {
    if (!((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo) {
        g_playerYawAngularTarget = 0;
        return 0;
    }
    return g_playerYawAngularTarget;
}

void navSetStrafeBlocked(int32_t blocked) {
    g_playerTurnState.strafeBlocked = blocked;
}

int32_t navGetCurrentPlayerYaw() {
    return g_currentPlayerYaw;
}

int32_t ryoGetCurrentTurnMode() {
    return g_currentTurnMode;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
int32_t ryoGetCurrentTurnMode() {
    return g_currentTurnMode;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void ryoRequestYawRecalculation() {
    g_playerMotion->trackedNodeIndex = 10;
    ryoCalcCurrentYaw();
    g_navigationProbeResetPending = 1;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
void ryoRequestYawRecalculation() {
    ryoCalcCurrentYaw();
    g_navigationProbeResetPending = 1;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void ryoUpdateTurnModeEx() {
    Character *ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    MOTI_SetPlaybackRate(MOTN_getMOTM(ryo), 1.0f);
    ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    ryoUpdateTurnMode(ryo);
    g_navigationTurnEnabled = 0;
}

#if SHENMUE_S1_DC_WESTERN
int32_t ryoGetNavigationPreviousHitSource() {
    return g_navigationPreviousHitSource;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_JP)
int32_t ryoGetNavigationPreviousHitSource() {
    return g_navigationPreviousHitSource;
}
#endif

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
void ryoUpdateTurnModeEx() {
    Character *ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    MOTI_SetPlaybackRate(MOTN_getMOTM(ryo), 1.0f);
    ryoUpdateTurnMode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo);
    g_navigationTurnEnabled = 0;
}

#endif
