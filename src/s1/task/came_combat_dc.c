#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/collision_dc.h"
#include "s1/player_control_dc.h"
#include "s1/motion_dc.h"
#include <mathf.h>

#pragma inline(CombatCameraDirectionYaw, CombatCameraYawDeadband)

Vector3 g_combatCameraEye = SHEN_ZERO;
Vector3 g_combatCameraTarget = SHEN_ZERO;
Vector3 g_combat_cam_collision_offset_smooth = SHEN_ZERO;
Vector3 g_combat_cam_offset_smooth = SHEN_ZERO;
Vector3 g_combatCameraEyeStep = SHEN_ZERO;
Vector3 g_combatCameraTargetStep = SHEN_ZERO;
int32_t g_combat_cam_focus_blend_frms = 0;
int32_t g_combat_cam_duel_low_angle_frms = 0;
int32_t g_combat_cam_range_bias_frms = 0;
int32_t g_combat_cam_collision_lift_frms = 0;
int32_t g_combat_cam_coli_hit_flag = 0;

void StepTowardTargetSmoothly(const Vector3 *target, Vector3 *current, Vector3 *step);

void shenTransitionToCam3() {
Character *ryo;
    CAME_GetEyePosition(&g_combatCameraEye);
    CAME_GetTargetPosition(&g_combatCameraTarget);
    CAME_SetConversationInactive(1);
    g_combat_cam_focus_blend_frms = 0;
    g_combat_cam_duel_low_angle_frms = 0;
    g_combat_cam_range_bias_frms = 0;
    g_combat_cam_collision_lift_frms = 0;
    g_combat_cam_coli_hit_flag = 0;
    g_combat_cam_offset_smooth.x = 0.0f;
    g_combat_cam_offset_smooth.y = 0.0f;
    g_combat_cam_offset_smooth.z = 0.0f;
    g_combat_cam_collision_offset_smooth.x = 0.0f;
    g_combat_cam_collision_offset_smooth.y = 0.0f;
    g_combat_cam_collision_offset_smooth.z = 0.0f;
    g_combatCameraEyeStep.x = 0.0f;
    g_combatCameraEyeStep.y = 0.0f;
    g_combatCameraEyeStep.z = 0.0f;
    g_combatCameraTargetStep.x = 0.0f;
    g_combatCameraTargetStep.y = 0.0f;
    g_combatCameraTargetStep.z = 0.0f;
    CAME_SetOverrideActive(0);
    CAME_SetFieldOfView(CAME_GetBaseFieldOfView());
    ryo = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (ryo) {
        float *opacity = &ryo->renderOpacity;
        *opacity = 1.0f;
    }
}

void CombatCameraClampToCentre(Vector3 *value, const Vector3 *centre) {
    value->x = value->x < centre->x - 0.05f ? centre->x - 0.05f : (value->x > centre->x + 0.05f ? centre->x + 0.05f : value->x);
    value->y = value->y < centre->y - 0.1f ? centre->y - 0.1f : (value->y > centre->y + 0.1f ? centre->y + 0.1f : value->y);
    value->z = value->z < centre->z - 0.05f ? centre->z - 0.05f : (value->z > centre->z + 0.05f ? centre->z + 0.05f : value->z);
}

int32_t CombatCameraDirectionYaw(float x, float z, float originX, float originZ) {
    return ((int32_t)(ArcTan2Fixed(x - originX, z - originZ)));
}

void CombatCameraSelectArenaAnchor(const Vector3 *eye, Vector3 *anchor) {
    if (eye->z > 94.0f) {
        anchor->x = 38.0f;
        anchor->y = 1.0f;
        anchor->z = 9.15f;
    } else if (eye->x + eye->z + -110.69999f > 0.0f) {
        anchor->x = 26.4f;
        anchor->y = 1.0f;
        anchor->z = 80.5f;
    } else {
        anchor->x = 65.7f;
        anchor->y = 1.0f;
        anchor->z = 28.9f;
    }
}

static int16_t CombatCameraYawDeadband(int16_t delta) {
    if (delta > 0x800)
        delta -= 0x800;
    else if (delta < -0x800)
        delta += 0x800;
    else
        return 0;
    return delta;
}

void UpdateCombatCamera() {
    float weight;
    int32_t focus;
    float closeOpponents;
    float sumDistance;
    int32_t specialBattle;
    int32_t seventyMan;
    Vector3 eye;
    Vector3 lookAt;
    Vector3 position;
    Vector3 centre;
    Vector3 delta;
    Vector3 sum;
    Vector3 facing;
    enum { kCameraFocusTarget = 0x20000000U };
    const VFMAData *game;
    Character *player;
    const FightingMotionWork *fighter;
    const FightingMotionWork *other;
    const FightingMotionWork *actor;
    int32_t slot;
    int32_t opponent;
    float squared;
    float height;
    float separation;
    float scale;
    float squaredScale;
    float blend;
    float groupBlend;
    float distance;
    float length;
    float lift;
    float stepX;
    float stepY;
    float stepZ;
    int32_t hit;
    int16_t preferred;
    int16_t current;
    int16_t toOther;
    int16_t toEye;
    int32_t yaw;
    int16_t yawStep;
    Vector3 *smooth;
    Vector3 *sums;
    Vector3 *offset;
    Vector3 *dir;
    if (!(game = ((const VFMAData *)(VFMA_GetActiveTaskData()))))
        return;
    if (game->playerSlot == -1)
        return;
    if (!(player = game->characters[game->playerSlot]))
        return;
    if (game->VFMAD_U1 slotTeamId[game->playerSlot] == 1 || game->VFMAD_U1 slotTeamId[game->playerSlot] == 3)
        return;

    fighter = FGTM_GetWork(player);
    other = fighter->u1.target;
    lookAt.x = g_combatCameraTarget.x;
    lookAt.y = g_combatCameraTarget.y;
    lookAt.z = g_combatCameraTarget.z;
    eye.x = g_combatCameraEye.x;
    eye.y = g_combatCameraEye.y;
    eye.z = g_combatCameraEye.z;
    position.x = fighter->FMWP_U2 contactCurrentPosition.x;
    position.y = fighter->position.y;
    position.z = fighter->FMWP_U2 contactCurrentPosition.z;
    focus = fighter->hitStateFlags2 & kCameraFocusTarget;
    specialBattle = game->battleType == 1 || game->battleType == 5;
    seventyMan = specialBattle && g_areaId == SHEN_NAME4('M', 'F', 'B', 'T');
    if (focus) {
        g_combat_cam_focus_blend_frms++;
        if (g_combat_cam_focus_blend_frms > 64.0f)
            g_combat_cam_focus_blend_frms = 64;
    } else {
        g_combat_cam_focus_blend_frms--;
        if (g_combat_cam_focus_blend_frms < 0)
            g_combat_cam_focus_blend_frms = 0;
    }

    centre.x = position.x;
    centre.y = position.y;
    centre.z = position.z;
    sums = &sum;
    sums->x = 0.0f;
    sums->y = 0.0f;
    sums->z = 0.0f;
    weight = 1.0f;
    sumDistance = 0.0f;
    closeOpponents = 0.0f;
    offset = &delta;
    for (slot = 0; slot < 6; slot++) {
        if (game->characters[slot] && slot != game->playerSlot) {
            actor = FGTM_GetWork(game->characters[slot]);
            offset->x = actor->FMWP_U2 contactCurrentPosition.x;
            offset->y = actor->position.y;
            offset->z = actor->FMWP_U2 contactCurrentPosition.z;
            offset->x -= centre.x;
            offset->y -= centre.y;
            offset->z -= centre.z;
            squared = offset->x * offset->x + offset->z * offset->z;
            height = offset->y;
            height = height < 0.0f ? -height : height;
            if (squared < 25.0f && height < 4.0f) {
                separation = SHEN_SQRT(squared);
                scale = 1.0f;
                if (separation > 2.5f)
                    scale *= (5.0f - separation) / 2.5f;
                if (height > 2.0f)
                    scale *= (4.0f - height) / 2.0f;
                opponent = game->VFMAD_U1 slotTeamId[slot] == 1 || game->VFMAD_U1 slotTeamId[slot] == 3;
                if (!opponent)
                    scale *= 0.5f;
                sums->x += offset->x * scale * scale;
                sums->y += offset->y * scale * scale;
                sums->z += offset->z * scale * scale;
                squaredScale = scale * scale;
                sumDistance += squaredScale * separation;
                weight += scale;
                if (separation < 3.4999998f && opponent)
                    closeOpponents++;
            }
        }
    }

    if (SHEN_FABS(weight) >= 1.1920929e-07f) {
        centre.x += sums->x / weight;
        centre.y += sums->y / weight;
        centre.z += sums->z / weight;
    }
    if (specialBattle) {
        offset->x = (centre.x - position.x) * 0.59999997f;
        offset->y = (centre.y - position.y) * 0.59999997f;
        offset->z = (centre.z - position.z) * 0.59999997f;
    } else {
        offset->x = centre.x - position.x;
        offset->y = centre.y - position.y;
        offset->z = centre.z - position.z;
    }
    if (closeOpponents == 0.0f || focus) {
        g_combat_cam_range_bias_frms++;
        if (g_combat_cam_range_bias_frms > 64.0f)
            g_combat_cam_range_bias_frms = 64;
    } else {
        if (--g_combat_cam_range_bias_frms < 0)
            g_combat_cam_range_bias_frms = 0;
    }

    blend = (float)g_combat_cam_focus_blend_frms / 64.0f;
    sums = &facing;
    sums->x = -SinFixed((int16_t)fighter->temporaryFacingAngle);
    sums->z = -CosFixed((int16_t)fighter->temporaryFacingAngle);
    groupBlend = 1.0f - blend;
    offset->x = offset->x * groupBlend + sums->x * blend;
    offset->y = offset->y * groupBlend;
    offset->z = offset->z * groupBlend + sums->z * blend;
    if (SHEN_FABS(weight) >= 1.1920929e-07f)
        distance = sumDistance / weight * groupBlend * 0.75f + (float)g_combat_cam_range_bias_frms / 64.0f;
    else
        distance = (float)g_combat_cam_range_bias_frms / 64.0f;
    distance += 2.1767995f;

    smooth = &g_combat_cam_offset_smooth;
    stepX = offset->x - smooth->x;
    stepY = offset->y - smooth->y;
    stepZ = offset->z - smooth->z;
    if (SHEN_FABS(stepX) >= 1.1920929e-07f)
        smooth->x += stepX * 0.3333333f;
    if (SHEN_FABS(stepY) >= 1.1920929e-07f)
        smooth->y += stepY * 0.3333333f;
    if (SHEN_FABS(stepZ) >= 1.1920929e-07f)
        smooth->z += stepZ * 0.3333333f;
    centre.x = smooth->x + position.x;
    centre.y = smooth->y + position.y;
    centre.z = smooth->z + position.z;
    centre.y += 0.84f;
    CombatCameraClampToCentre(&lookAt, &centre);
    hit = coliTestPlane(&position, &lookAt, 0.39999998f, &centre);
    if (hit == 1) {
        lookAt.x = centre.x;
        lookAt.z = centre.z;
    }
    if (closeOpponents == 1.0f && !focus) {
        if (++g_combat_cam_duel_low_angle_frms > 64.0f)
            g_combat_cam_duel_low_angle_frms = 64;
    } else {
        g_combat_cam_duel_low_angle_frms--;
        if (g_combat_cam_duel_low_angle_frms < 0)
            g_combat_cam_duel_low_angle_frms = 0;
    }

    dir = &centre;
    dir->x = g_combatCameraEye.x - g_combatCameraTarget.x;
    if (focus) {
        dir->z = g_combatCameraEye.z - g_combatCameraTarget.z;
        length = SHEN_SQRT(dir->x * dir->x + dir->z * dir->z);
        if (SHEN_FABS(length) >= 1.1920929e-07f) {
            dir->x /= length;
            dir->z /= length;
        } else {
            dir->x = 1.0f;
            dir->z = 0.0f;
        }
        dir->x = dir->x * 3.2651993f + g_combatCameraTarget.x;
        dir->z = dir->z * 3.2651993f + g_combatCameraTarget.z;
        dir->x -= lookAt.x;
        dir->z -= lookAt.z;
    } else
        dir->z = g_combatCameraEye.z - g_combatCameraTarget.z;
    length = SHEN_SQRT(dir->x * dir->x + dir->z * dir->z);
    if (SHEN_FABS(length) >= 1.1920929e-07f) {
        dir->x /= length;
        dir->z /= length;
    } else {
        dir->x = 1.0f;
        dir->z = 0.0f;
    }
    delta.x = dir->x * distance + lookAt.x;
    delta.z = dir->z * distance + lookAt.z;
    delta.y = lookAt.y - (float)g_combat_cam_duel_low_angle_frms / 64.0f * 0.79999998f + 0.43999997f;
    delta.y = delta.y > fighter->position.y + 0.149999998f ? delta.y : fighter->position.y + 0.149999998f;
    CombatCameraClampToCentre(&eye, &delta);

    if (seventyMan && !focus) {
        centre.x = eye.x;
        centre.y = eye.y;
        centre.z = eye.z;
        CombatCameraSelectArenaAnchor(&g_combatCameraEye, &sum);
        preferred = CombatCameraDirectionYaw(sum.x, sum.z, g_combatCameraEye.x, g_combatCameraEye.z);
        current = CombatCameraDirectionYaw(lookAt.x, lookAt.z, centre.x, centre.z);
        if (other && (preferred - current < 0 ? current - preferred : preferred - current) < 0x4000) {
            toOther = CombatCameraDirectionYaw(
                fighter->FMWP_U2 contactCurrentPosition.x, fighter->FMWP_U2 contactCurrentPosition.z, other->FMWP_U2 contactCurrentPosition.x, other->FMWP_U2 contactCurrentPosition.z);
            toEye = CombatCameraDirectionYaw(fighter->FMWP_U2 contactCurrentPosition.x, fighter->FMWP_U2 contactCurrentPosition.z, g_combatCameraEye.x, g_combatCameraEye.z);
            if ((toEye - toOther < 0 ? toOther - toEye : toEye - toOther) > 0x4000)
                toOther -= 0x8000;
            if (toOther - 0x2000 < toEye && toEye < toOther + 0x2000)
                preferred += toEye > toOther ? toOther - toEye + 0x2000 : toOther - toEye - 0x2000;
        }
        sum.x = lookAt.x - SinFixed(preferred) * distance;
        sum.y = centre.y;
        sum.z = lookAt.z - CosFixed(preferred) * distance;
        yawStep = CombatCameraYawDeadband(preferred - current) / 2;
        yaw = yawStep < -0x600 ? -0x600 : (yawStep > 0x600 ? 0x600 : yawStep);
        sum.x = centre.x - lookAt.x;
        sum.y = centre.y - lookAt.y;
        sum.z = centre.z - lookAt.z;
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        TranslateVector(&lookAt);
        Matrix4x4_RotateAroundY_Wrapper(yaw);
        Matrix4x4_TransformPoint(&sum, &centre);
        Matrix4x4_Pop(1);
        eye.x = centre.x;
        eye.y = centre.y;
        eye.z = centre.z;
    } else if (other && !focus) {
        centre.x = eye.x;
        centre.y = eye.y;
        centre.z = eye.z;
        sum.x = other->FMWP_U2 contactCurrentPosition.x - fighter->FMWP_U2 contactCurrentPosition.x;
        sum.y = other->FMWP_U2 contactCurrentPosition.y - fighter->FMWP_U2 contactCurrentPosition.y;
        sum.z = other->FMWP_U2 contactCurrentPosition.z - fighter->FMWP_U2 contactCurrentPosition.z;
        squared = sum.x * sum.x + sum.y * sum.y + sum.z * sum.z;
        if (squared < 6.25f) {
            preferred = CombatCameraDirectionYaw(
                            fighter->FMWP_U2 contactCurrentPosition.x, fighter->FMWP_U2 contactCurrentPosition.z, other->FMWP_U2 contactCurrentPosition.x, other->FMWP_U2 contactCurrentPosition.z) +
                0x4000;
            current = CombatCameraDirectionYaw(lookAt.x, lookAt.z, centre.x, centre.z);
            if ((preferred - current < 0 ? current - preferred : preferred - current) > 0x4000)
                preferred -= 0x8000;
            sum.x = lookAt.x - SinFixed(preferred) * distance;
            sum.y = centre.y;
            sum.z = lookAt.z - CosFixed(preferred) * distance;
            hit = coliTestPlane(&lookAt, &sum, 0.39999998f, &delta);
            if (hit == 1) {
                preferred -= 0x8000;
                sum.x = lookAt.x - SinFixed(preferred) * distance;
                sum.y = centre.y;
                sum.z = lookAt.z - CosFixed(preferred) * distance;
                hit = coliTestPlane(&lookAt, &sum, 0.39999998f, &delta);
                if (hit == 1)
                    preferred = current;
            }
            yawStep = CombatCameraYawDeadband(preferred - current) / 4;
            yaw = yawStep < -0x480 ? -0x480 : (yawStep > 0x480 ? 0x480 : yawStep);
            sum.x = centre.x - lookAt.x;
            sum.y = centre.y - lookAt.y;
            sum.z = centre.z - lookAt.z;
            Matrix4x4_Push(nullptr);
            UnitCurrentMatrix();
            TranslateVector(&lookAt);
            Matrix4x4_RotateAroundY_Wrapper(yaw);
            Matrix4x4_TransformPoint(&sum, &centre);
            Matrix4x4_Pop(1);
            hit = coliTestPlane(&position, &centre, 0.39999998f, &delta);
            if (hit == 0) {
                eye.x = centre.x;
                eye.y = centre.y;
                eye.z = centre.z;
            }
        }
    }

    g_combat_cam_coli_hit_flag = coliTestPlane(&position, &eye, g_combat_cam_coli_hit_flag == 1 ? 0.2f : 0.099999995f, &centre);
    if (g_combat_cam_coli_hit_flag == 1) {
        g_combat_cam_collision_lift_frms++;
        if (g_combat_cam_collision_lift_frms > 64)
            g_combat_cam_collision_lift_frms = 64;
    } else {
        centre.x = eye.x;
        centre.z = eye.z;
        g_combat_cam_collision_lift_frms--;
        if (g_combat_cam_collision_lift_frms < 0)
            g_combat_cam_collision_lift_frms = 0;
    }
    smooth = &g_combat_cam_collision_offset_smooth;
    stepX = centre.x - eye.x - smooth->x;
    stepZ = centre.z - eye.z - smooth->z;
    if (SHEN_FABS(stepX) >= 1.1920929e-07f)
        smooth->x += stepX * 0.3333333f;
    if (SHEN_FABS(stepZ) >= 1.1920929e-07f)
        smooth->z += stepZ * 0.3333333f;
    eye.x += smooth->x;
    eye.z += smooth->z;
    lift = (float)g_combat_cam_collision_lift_frms / 64.0f;
    if (seventyMan)
        eye.y += lift * 1.5f;
    else
        eye.y += lift * (g_areaId == SHEN_NAME4('J', 'H', 'D', '0') ? 1.0f : 1.5f);
    StepTowardTargetSmoothly(&eye, &g_combatCameraEye, &g_combatCameraEyeStep);
    StepTowardTargetSmoothly(&lookAt, &g_combatCameraTarget, &g_combatCameraTargetStep);
    CAME_SetEyePosition(&g_combatCameraEye);
    CAME_SetTargetPosition(&g_combatCameraTarget);
}

void StepTowardTargetSmoothly(const Vector3 *target, Vector3 *current, Vector3 *step) {
    Vector3 delta;
    float magnitude;
    float dot;
    delta.x = (target->x - current->x) / 5.0f;
    delta.y = (target->y - current->y) / 5.0f;
    delta.z = (target->z - current->z) / 5.0f;
    magnitude = SHEN_SQRT(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    if (SHEN_FABS(magnitude) >= 1.1920929e-07f) {
        dot = (step->x * delta.x + step->y * delta.y + step->z * delta.z) / magnitude;
        if ((dot > 0.0f && magnitude <= 0.0f) || (dot <= 0.0f && magnitude > 0.0f))
            dot = 0.0f;
        if ((magnitude < 0.0f ? -magnitude : magnitude) > (dot + 0.032f < 0.0f ? -(dot + 0.032f) : dot + 0.032f)) {
            float ratio;
            ratio = (dot + 0.032f) / magnitude;
            delta.x *= ratio;
            delta.y *= ratio;
            delta.z *= ratio;
            current->x += delta.x;
        } else
            current->x += delta.x;
        current->y += delta.y;
        current->z += delta.z;
        step->x = delta.x;
        step->y = delta.y;
        step->z = delta.z;
    } else {
        step->x = 0.0f;
        step->y = 0.0f;
        step->z = 0.0f;
    }
}

void CAME_SetCombatCameraView(const Vector3 *eye, const Vector3 *target) {
    g_combatCameraEye = *eye;
    g_combatCameraTarget = *target;
    CAME_SetEyePosition(eye);
    CAME_SetTargetPosition(target);
}

void CAME_SetCombatCameraAvailability(int32_t availability) {
    g_combatCameraAvailability = availability;
    if (!availability)
        CAME_SetCombatCameraActive(0);
}

void CAME_CombatCameraNullsub1() {
}

void CAME_CombatCameraNullsub2() {
}

void CAME_CombatCameraNullsub3() {
}

void CAME_FollowDistanceNullsub(float unused) {
}

void CAME_FollowTargetNullsub(int32_t unused) {
}

void CAME_SetCombatCameraActive(int32_t active) {
    if (active == 1 && !g_combatCameraAvailability)
        active = 0;
    g_VF_camera_active = active;
}

int32_t IsCombatCameraActive() {
    return g_VF_camera_active;
}

#endif
