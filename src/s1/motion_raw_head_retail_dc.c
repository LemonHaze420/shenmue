#include "shenmue_dc.h"

#include "s1/motion_raw_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_head_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_rig_pose_dc.h"
#include <mathf.h>

float g_motnHeadLookReach = 0.5f;

#if defined(SHENMUE_S1_SHC)
void MOTN_ApplyRawHeadLook(Vector3 *rootOffset, MotionNodeRuntime *node) {
#else
void MOTN_ApplyRawHeadLook() {
#endif
    Matrix4x4 frame;
    Vector3 targetPoint;
    Vector3 rootPoint;
    MotionHeadAngleRefs refs;
    int16_t rootYaw;
    int16_t targetPitch;
    int16_t yaw;
    int16_t pitch;
    int16_t targetYaw;
    float horizontal;
    int32_t extended = 0;
    Vector3 *const root = &rootPoint;
    Vector3 *const target = &targetPoint;
    g_pMotion->rootAngleFlags &= ~4U;
    g_pMotion->rootAngleFlags &= ~8U;
    g_pMotion->rootAngleFlags &= ~0x10U;
    root->x = g_pMotion->rootOffsetPosition.x;
    root->y = g_pMotion->rootOffsetPosition.y;
    root->z = g_pMotion->rootOffsetPosition.z;
    if ((g_pMotion->rootAngleFlags & 0x40U) || !g_pMotion->worldTargets[2]) {
        targetPoint.x = g_pMotion->rootOffsetPosition.x;
        targetPoint.y = g_pMotion->rootOffsetPosition.y;
        targetPoint.z = g_pMotion->rootOffsetPosition.z;
        g_pMotion->rootAngleFlags &= ~1U;
        g_pMotion->rootAngleFlags &= ~2U;
    } else {
        targetPoint.x = g_pMotion->worldTargets[2]->x;
        targetPoint.y = g_pMotion->worldTargets[2]->y;
        targetPoint.z = g_pMotion->worldTargets[2]->z;
    }
    GetMatrix(&frame);
    WorldToMatrixLocalPoint(&g_motnHeadFrame, target);
    WorldToMatrixLocalPoint(&g_motnHeadFrame, root);
    if ((((int16_t)(g_pMotion->headLookAngleCommand)) & 0x8000) && (((int16_t)(g_pMotion->headLookAngleCommand)) & 0x7fff) >= 101)
        extended = 1;
    targetYaw = ((int16_t)(Shenmue_Atan2Fixed(-targetPoint.z, -targetPoint.y)));
    if (extended == 1) {
        if (g_pMotion->motionFlags & 0x400000U)
            targetYaw -= g_pMotion->targetTurnAngle - ((int16_t)(g_pMotion->lookAtFlags));
        g_pMotion->headLookTimer = ((int16_t)(((int16_t)(g_pMotion->lookAtFlags)) * 2));
    } else if (SHEN_FABS(((float)(targetYaw))) > 28672.0f) {
        g_pMotion->rootAngleFlags |= 0x10U;
    }
    horizontal = SHEN_SQRT(SHEN_FMA(targetPoint.z, targetPoint.z, targetPoint.y * targetPoint.y));
    targetPitch = ((int16_t)(-((int16_t)(Shenmue_Atan2Fixed(targetPoint.x, horizontal)))));
    if (g_pMotion->motionFlags & 0x4000U)
        MOTN_ClampHeadAngles(&targetYaw, &targetPitch);
    if (((int16_t)(g_pMotion->headLookAngleCommand)) != 0x8065) {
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
        g_pMotion->rootAngleFlags |= 0x2000U;
        g_pMotion->rootAngleFlags |= 2U;
    }
    rootYaw = ((int16_t)(Shenmue_Atan2Fixed(-root->z, -root->y)));
    g_pMotion->headLookCurrentYaw = yaw;
    g_pMotion->lookAtState = pitch;
    if (g_pMotion->motionFlags & 0x4000U) {
        LoadMatrix(&g_motnHeadFrame);
        MATRIX_CALL(RotateAroundX_Wrapper)(yaw + 32768);
        MATRIX_CALL(RotateAroundZ_Wrapper)(pitch);
        MATRIX_CALL(preTranslate)(0.0f, g_motnHeadLookReach, 0.0f);
        GetTranslation(target);
        LoadMatrix(&frame);
        WorldToMatrixLocalPoint(&frame, target);
        MATRIX_CALL(RotateZY)(target);
        if (extended != 1 && (g_pMotion->motionFlags & 0x400000U))
            g_pMotion->lookAtFlags = ((uint16_t)(((int16_t)((g_pMotion->headLookCurrentYaw - rootYaw) >> 1))));
    }
    if ((g_pMotion->rootAngleFlags & 0x40U) && (g_pMotion->rootAngleFlags & 0x2000U) && (g_pMotion->rootAngleFlags & 2U) && (g_pMotion->rootAngleFlags & 1U)) {
        g_pMotion->rootAngleFlags &= ~0x40U;
        g_pMotion->motionFlags &= ~0x800000U;
        g_pMotion->motionFlags &= ~0x400000U;
        g_pMotion->rootAngleFlags &= ~0x20000U;
        g_pMotion->rootAngleFlags &= ~0x200000U;
        g_pMotion->headLookAngleCommand = 0x800;
    }
}

#endif
