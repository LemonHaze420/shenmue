#include "shenmue_dc.h"
#include "s1/task/came_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/vfma_base_dc.h"
#include <mathf.h>

int32_t g_twoCharacterReplayAttackFrames = 0;

static void CAME_UpdateTwoCharacterReplay();

void CAME_InitializeTwoCharacterCamera() {
    ApplyPendingGameState(0);
    if (g_areaId == SHEN_NAME_VALUE(CAMERA_FIGHT_REPLAY_AREA)) {
        CAME_GetEyePosition(&g_twoCharacterReplayEye);
        CAME_GetTargetPosition(&g_twoCharacterReplayTarget);
        CAME_SetConversationInactive(1);
        CAME_SetOverrideActive(0);
        CAME_SetFieldOfView(CAME_GetBaseFieldOfView());
    } else {
        shenTransitionToCam3();
    }
}

void CAME_UpdateTwoCharacterCamera() {
    if (g_areaId == SHEN_NAME_VALUE(CAMERA_FIGHT_REPLAY_AREA))
        CAME_UpdateTwoCharacterReplay();
    else
        UpdateCombatCamera();
}

static void CAME_UpdateTwoCharacterReplay() {
    VFMAData *game;
    Character *character;
    FightingMotionWork *first;
    FightingMotionWork *second;
    uint32_t attack;
    uint8_t state;
    float distance;
    float blend;
    float magnitude;
    float dot;
    float divisor;
    Vector3 anchor;
    Vector3 remaining;
    Vector3 planar;
    Vector3 direction;
    Vector3 midpoint;
    Vector3 eye;
    game = ((VFMAData *)(VFMA_GetActiveTaskData()));
    if (!game)
        return;
    character = game->characters[game->playerSlot];
    if (!character)
        return;
    state = game->u1.slotState[game->playerSlot];
    if (state == 1 || state == 3)
        return;
    first = FGTM_GetWork(character);
    attack = first->hitStateFlags2 & 0x20000000U;
    second = first->u1.target;
    if (attack) {
        if ((float)++g_twoCharacterReplayAttackFrames > 64.0f)
            g_twoCharacterReplayAttackFrames = 64;
    } else {
        if (--g_twoCharacterReplayAttackFrames < 0)
            g_twoCharacterReplayAttackFrames = 0;
    }
    midpoint.x = (first->u2.collisionCandidatePosition.x + second->u2.collisionCandidatePosition.x) / 2.0f;
    midpoint.y = (first->u2.collisionCandidatePosition.y + second->u2.collisionCandidatePosition.y) / 2.0f;
    midpoint.z = (first->u2.collisionCandidatePosition.z + second->u2.collisionCandidatePosition.z) / 2.0f;
    eye.x = 0.02f;
    eye.y = 1.1099999f;
    eye.z = -3.12f;
    direction.x = second->u2.collisionCandidatePosition.x - first->u2.collisionCandidatePosition.x;
    direction.y = second->u2.collisionCandidatePosition.y - first->u2.collisionCandidatePosition.y;
    direction.z = second->u2.collisionCandidatePosition.z - first->u2.collisionCandidatePosition.z;
    distance = direction.y * direction.y;
    distance = __builtin_fmaf(direction.x, direction.x, distance);
    distance = __builtin_fmaf(direction.z, direction.z, distance);
    distance = __builtin_sqrtf(distance);
    if (distance > 2.0f) {
        distance = direction.y * direction.y;
        distance = __builtin_fmaf(direction.x, direction.x, distance);
        distance = __builtin_fmaf(direction.z, direction.z, distance);
        distance = __builtin_sqrtf(distance);
    } else {
        distance = 2.0f;
    }
    anchor.x = 2.04f;
    anchor.y = 0.79999995f;
    anchor.z = -3.0f;
    planar.x = midpoint.x - anchor.x;
    planar.z = midpoint.z - anchor.z;
    blend = planar.z * planar.z;
    blend = __builtin_fmaf(planar.x, planar.x, blend);
    blend = __builtin_sqrtf(blend);
    blend = (blend + -1.5f) / 1.0f;
    distance *= kTwoCharacterReplayRangeScale;
    if (0.0f > blend)
        blend = 0.0f;
    else if (blend > 1.0f)
        blend = 1.0f;
    eye.x = __builtin_fmaf(blend, anchor.x - eye.x, eye.x);
    eye.z = __builtin_fmaf(blend, anchor.z - eye.z, eye.z);
    direction.x = eye.x - midpoint.x;
    direction.y = eye.y - midpoint.y;
    direction.z = eye.z - midpoint.z;
    magnitude = direction.y * direction.y;
    magnitude = __builtin_fmaf(direction.x, direction.x, magnitude);
    magnitude = __builtin_fmaf(direction.z, direction.z, magnitude);
    magnitude = __builtin_sqrtf(magnitude);
    if (!(kCameraPlanarDirectionEpsilon > SHEN_FABS(magnitude))) {
        direction.x /= magnitude;
        direction.y /= magnitude;
        direction.z /= magnitude;
    } else {
        direction.x = 1.0f;
        direction.y = 0.0f;
        direction.z = 0.0f;
    }
    direction.x *= distance;
    direction.y *= distance;
    direction.z *= distance;
    remaining.x = (eye.x - direction.x) - midpoint.x;
    remaining.y = (eye.y - direction.y) - midpoint.y;
    remaining.z = (eye.z - direction.z) - midpoint.z;
    dot = direction.y * remaining.y;
    dot = __builtin_fmaf(remaining.x, direction.x, dot);
    dot = __builtin_fmaf(remaining.z, direction.z, dot);
    if (dot > 0.0f) {
        eye.x = direction.x + midpoint.x;
        eye.y = direction.y + midpoint.y;
        eye.z = direction.z + midpoint.z;
    }
    divisor = first->hitStateFlags2 & attack ? 5.0f : 8.0f;
    (&g_twoCharacterReplayEye)->x += (eye.x - (&g_twoCharacterReplayEye)->x) / divisor;
    (&g_twoCharacterReplayEye)->y += (eye.y - (&g_twoCharacterReplayEye)->y) / divisor;
    (&g_twoCharacterReplayEye)->z += (eye.z - (&g_twoCharacterReplayEye)->z) / divisor;
    (&g_twoCharacterReplayTarget)->x += (midpoint.x - (&g_twoCharacterReplayTarget)->x) / divisor;
    (&g_twoCharacterReplayTarget)->y += (midpoint.y - (&g_twoCharacterReplayTarget)->y) / divisor;
    (&g_twoCharacterReplayTarget)->z += (midpoint.z - (&g_twoCharacterReplayTarget)->z) / divisor;
    CAME_SetEyePosition(&g_twoCharacterReplayEye);
    CAME_SetTargetPosition(&g_twoCharacterReplayTarget);
}

#if SHENMUE_IS_S1
void CAME_NoOp_0(Character *first, Character *second) {
}
#endif

void CAME_ReservedParameter(float unused) {
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1)
const Vector3 kTwoCharacterReplayEye = {0.02f, 1.1099999f, -3.12f};
#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1)
const Vector3 kTwoCharacterReplayAnchor = {2.04f, 0.79999995f, -3.0f};
#endif
