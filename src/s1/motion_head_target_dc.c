#include "shenmue_dc.h"
#include "s1/motion_head_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/task/char_dc.h"
#include <mathf.h>

void MOTN_ClampUpperBodyYaw(int16_t *yaw) {
    if (*yaw < 0) {
        if (SHEN_FABS(((float)(*yaw))) > 8192.0f)
            *yaw = -8192;
    } else if (*yaw > 8192) {
        *yaw = 8192;
    }
}

void MOTN_UpdateUpperBodyLookYaw() {
    Vector3 target;
    int16_t turn;
    int16_t updated;
    MotionHeadAngleRefs refs;
    Vector3 *local;
    g_pMotion->motionStateFlags &= ~0x4000U;
    local = &target;
    if (g_pMotion->motionStateFlags & 0x40U) {
        local->x = g_pMotion->rootOffsetPosition.x;
        local->y = g_pMotion->rootOffsetPosition.y;
        local->z = g_pMotion->rootOffsetPosition.z;
    } else if (g_pMotion->worldTargets[2]) {
        local->x = g_pMotion->worldTargets[2]->x;
        local->y = g_pMotion->worldTargets[2]->y;
        local->z = g_pMotion->worldTargets[2]->z;
    } else {
        g_pMotion->headLookFinalAngle = 0;
        g_pMotion->contactFlags = 0;
        g_pMotion->headLookScratch[3] = 0;
        g_pMotion->motionFlags &= ~0x400000U;
        g_pMotion->motionStateFlags |= 0x2000U;
        return;
    }
    GetMatrix(&g_motnHeadFrame);
    WorldToMatrixLocalPoint(&g_motnHeadFrame, local);
    turn = ((int16_t)(ArcTan2Fixed(-local->z, -local->y)));
    if (SHEN_FABS(((float)(turn))) < 8192.0f)
        turn = 0;
    else if (g_pMotion->motionStateFlags & 0x40U)
        turn = 0;
    else if (turn < 0)
        turn += 8192;
    else
        turn -= 8192;
    MOTN_ClampUpperBodyYaw(&turn);
    if ((g_pMotion->headLookAngleCommand & 0x7fffU) != 101U) {
        g_pMotion->contactFlags = ((uint16_t)(turn));
        MOTN_BindHeadAngleRefs(&refs, 0);
        MOTN_UpdateHeadAngle(&refs, &turn, &updated, 0);
    } else {
        g_pMotion->contactFlags = ((uint16_t)(turn));
        updated = turn;
        g_pMotion->motionStateFlags |= 0x2000U;
    }
    g_pMotion->headLookScratch[3] = updated;
}

void MOTN_TransformHeadTarget(const Matrix4x4 *frame, const Vector3 *input, Vector3 *output) {
    Vector3 target;
    Vector3 root;
    MotionHeadAngleRefs refs;
    int16_t originalPitch;
    int16_t targetPitch;
    int16_t yaw;
    int16_t pitch;
    int16_t targetYaw;
    int16_t originalYaw;
    int32_t extended = 0;
    Vector3 *local;
    g_pMotion->motionStateFlags &= ~0x4U;
    g_pMotion->motionStateFlags &= ~0x8U;
    g_pMotion->motionStateFlags &= ~0x10U;
    root.x = g_pMotion->rootOffsetPosition.x;
    root.y = g_pMotion->rootOffsetPosition.y;
    root.z = g_pMotion->rootOffsetPosition.z;
    local = &target;
    if (g_pMotion->motionStateFlags & 0x40U) {
        local->x = g_pMotion->rootOffsetPosition.x;
        local->y = g_pMotion->rootOffsetPosition.y;
        local->z = g_pMotion->rootOffsetPosition.z;
    } else {
        local->x = input->x;
        local->y = input->y;
        local->z = input->z;
    }
    WorldToMatrixLocalPoint(frame, local);
    WorldToMatrixLocalPoint(frame, &root);
    if ((((int16_t)(g_pMotion->headLookAngleCommand)) & 0x8000) && (((int16_t)(g_pMotion->headLookAngleCommand)) & 0x7fff) >= 101)
        extended = 1;
    originalYaw = ((int16_t)(ArcTan2Fixed(-local->z, -local->y)));
    targetYaw = originalYaw;
    if (extended == 1) {
        if (g_pMotion->motionFlags & 0x400000U)
            targetYaw -= ((int16_t)(g_pMotion->contactFlags)) - g_pMotion->headLookScratch[3];
        g_pMotion->headLookTimer = ((uint16_t)(g_pMotion->contactFlags * 2));
    } else if (SHEN_FABS(((float)(originalYaw))) > 28672.0f) {
        g_pMotion->motionStateFlags |= 0x10U;
    }
    originalPitch = ((int16_t)(-ArcTan2Fixed(local->x, SHEN_SQRT(SHEN_FMA(local->z, local->z, local->y * local->y)))));
    targetPitch = originalPitch;
    MOTN_ClampHeadAngles(&targetYaw, &targetPitch);
    if ((g_pMotion->headLookAngleCommand & 0x7fffU) != 101U) {
        if (extended == 1) {
            MOTN_BindHeadAngleRefs(&refs, 1);
            MOTN_UpdateHeadAngle(&refs, &targetYaw, &yaw, 1);
            MOTN_BindHeadAngleRefs(&refs, 2);
            MOTN_UpdateHeadAngle(&refs, &targetPitch, &pitch, 2);
        } else {
            MOTN_UpdateLegacyHeadAngles(&targetYaw, &targetPitch, &yaw, &pitch);
        }
    } else {
        yaw = targetYaw;
        pitch = targetPitch;
        g_pMotion->motionStateFlags |= 0x2000U;
        g_pMotion->motionStateFlags |= 0x2U;
    }
    if (g_pMotion->motionStateFlags & 0x80U) {
        g_pMotion->headLookAngleBase = originalYaw;
        g_pMotion->lookAtMode = originalPitch;
        g_pMotion->previousRootLookYaw = originalYaw;
        return;
    }
    g_pMotion->previousRootLookYaw = ((int16_t)(ArcTan2Fixed(-root.z, -root.y)));
    g_pMotion->headLookAngleBase = yaw;
    g_pMotion->lookAtMode = pitch;
    Matrix4x4_Push(nullptr);
    LoadMatrix(frame);
    njRotateX(nullptr, yaw + 32768);
    njRotateZ(nullptr, pitch);
    njTranslate(nullptr, 0.0f, 0.5f, 0.0f);
    njGetTranslation(nullptr, output);
    Matrix4x4_Pop(1);
    if (extended != 1 && (g_pMotion->motionFlags & 0x400000U))
        g_pMotion->headLookScratch[3] = ((int16_t)((g_pMotion->headLookAngleBase - g_pMotion->previousRootLookYaw) >> 1));
    if ((g_pMotion->motionStateFlags & 0x40U) && (g_pMotion->motionStateFlags & 0x2000U) && (g_pMotion->motionStateFlags & 0x2U)
        && (g_pMotion->motionStateFlags & 0x1U)) {
        g_pMotion->motionStateFlags &= ~0x40U;
        g_pMotion->motionFlags &= ~0x800000U;
        g_pMotion->motionFlags &= ~0x400000U;
        g_pMotion->motionStateFlags &= ~0x20000U;
        g_pMotion->headLookAngleCommand = 0x800;
    }
}


#endif
