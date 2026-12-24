#include "shenmue_dc.h"
#include "s1/motion_head_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_rig_pose_dc.h"
#include <mathf.h>
#include "s1/motion_evaluation_dc.h"

static float g_motionHeadYawLimitScale = 1.0f;

void MOTN_ClampUpperBodyYaw(int16_t *yaw) {
    if (*yaw < 0) {
        if (SHEN_FABS(((float)(*yaw))) > 8192.0f)
            *yaw = -8192;
    } else if (*yaw > 8192) {
        *yaw = 8192;
    }
}

void MOTN_ClampHeadAngles(int16_t *yaw, int16_t *pitch) {
    int32_t limitIndex;
    int32_t scaleIndex;
    if (((int16_t)g_pMotion->headLookAngleCommand & 0x8000) && ((int16_t)g_pMotion->headLookAngleCommand & 0x7fff) >= 101) {
        int32_t maximumPitch;
        if (g_pMotion->activeBasePoseAnimIndex >= 0 && g_pMotion->activeBasePoseAnimIndex <= 7)
            limitIndex = 3 - (g_pMotion->activeBasePoseAnimIndex >> 1);
        else
            limitIndex = 0;
        scaleIndex = g_pMotion->basePoseTemplateIndex * 2;
        if (scaleIndex > 42)
            scaleIndex = 42;
        if (*yaw < 0) {
            if (SHEN_FABS(((float)(*yaw))) > ((float)(kMotionHeadYawLimits[limitIndex])) * kMotionHeadRigScales[scaleIndex] * g_motionHeadYawLimitScale) {
                *yaw = ((int16_t)(((int32_t)(((float)(-kMotionHeadYawLimits[limitIndex])) * kMotionHeadRigScales[scaleIndex] * g_motionHeadYawLimitScale))));
                g_pMotion->rootAngleFlags |= 4U;
            }
        } else if (((float)(*yaw)) > ((float)(kMotionHeadYawLimits[limitIndex])) * kMotionHeadRigScales[scaleIndex] * g_motionHeadYawLimitScale) {
            *yaw = ((int16_t)(((int32_t)(((float)(kMotionHeadYawLimits[limitIndex])) * kMotionHeadRigScales[scaleIndex] * g_motionHeadYawLimitScale))));
            g_pMotion->rootAngleFlags |= 4U;
        }
        if (*pitch < 0) {
            if (SHEN_FABS(((float)(*pitch))) > kMotionHeadRigScales[scaleIndex + 1] * SHEN_FABS(CosFixed(((uint16_t)(*yaw)))) * 10922.0f) {
                *pitch = ((int16_t)(((int32_t)(-(kMotionHeadRigScales[scaleIndex + 1] * SHEN_FABS(CosFixed(((uint16_t)(*yaw)))) * 10922.0f)))));
                g_pMotion->rootAngleFlags |= 8U;
            }
        } else {
            if (g_pMotion->rootAngleFlags & 0x80U)
                maximumPitch = 2816;
            else
                maximumPitch = 5632;
            if (((float)(*pitch)) > ((float)((int16_t)(maximumPitch))) * SHEN_FABS(CosFixed(((uint16_t)(*yaw))))) {
                *pitch = ((int16_t)(((int32_t)(((float)((int16_t)(maximumPitch))) * SHEN_FABS(CosFixed(((uint16_t)(*yaw))))))));
                g_pMotion->rootAngleFlags |= 8U;
            }
        }
    } else {
        int32_t maximumYaw;
        int32_t minimumYaw;
        int32_t maximumPitch;
        if (!(g_pMotion->rootAngleFlags & 0x400000U)) {
            maximumYaw = -((int16_t)(g_pMotion->activeBasePoseAnimIndex)) * 1024 + 14336;
            minimumYaw = ((int16_t)(g_pMotion->activeBasePoseAnimIndex)) * 1024 - 14336;
            maximumPitch = -((int16_t)(g_pMotion->nextBasePoseAnimIndex)) * 512 + 4096;
        } else {
            maximumYaw = 16384;
            minimumYaw = -16384;
            maximumPitch = 4608;
        }
        if (*yaw > (int16_t)maximumYaw) {
            *yaw = (int16_t)maximumYaw;
            g_pMotion->rootAngleFlags |= 4U;
        }
        if (*yaw < (int16_t)minimumYaw) {
            *yaw = (int16_t)minimumYaw;
            g_pMotion->rootAngleFlags |= 4U;
        }
        if (*pitch > (int16_t)maximumPitch) {
            *pitch = (int16_t)maximumPitch;
            g_pMotion->rootAngleFlags |= 8U;
        }
        if (g_pMotion->rootAngleFlags & 0x10U) {
            if (g_pMotion->cachedClampedLookAngle != (int16_t)maximumYaw && g_pMotion->cachedClampedLookAngle != (int16_t)minimumYaw)
                g_pMotion->cachedClampedLookAngle = *yaw;
            *yaw = g_pMotion->cachedClampedLookAngle;
        } else {
            g_pMotion->cachedClampedLookAngle = *yaw;
        }
    }
}

void MOTN_BindHeadAngleRefs(MotionHeadAngleRefs *refs, int32_t type) {
    switch (type) {
    case 0:
        refs->acceleration = &g_pMotion->turnCurveState[1];
        refs->decelerationOrigin = &g_pMotion->turnCurveState[2];
        refs->velocity = &g_pMotion->turnCurveState[0];
        refs->previousTarget = &g_pMotion->currentTurnAngle;
        refs->current = ((int16_t *)(&g_pMotion->lookAtFlags));
        break;
    case 1:
        refs->acceleration = &g_pMotion->u.headLookBlendState[0];
        refs->decelerationOrigin = &g_pMotion->u.headLookBlendState[1];
        refs->velocity = &g_pMotion->headLookPreviousTimer;
        refs->previousTarget = &g_pMotion->headLookAngleBase;
        refs->current = &g_pMotion->headLookCurrentYaw;
        break;
    case 2:
        refs->acceleration = &g_pMotion->u1.headLookHoldState[0];
        refs->decelerationOrigin = &g_pMotion->u1.headLookHoldState[1];
        refs->velocity = &g_pMotion->lookAtModeBackup;
        refs->previousTarget = &g_pMotion->lookAtMode;
        refs->current = &g_pMotion->lookAtState;
        break;
    }
}

void MOTN_UpdateLegacyHeadAngles(const int16_t *targetYaw, const int16_t *targetPitch, int16_t *yaw, int16_t *pitch) {
    if (SHEN_FABS(((float)(*targetPitch - g_pMotion->lookAtState))) <= ((float)(((int16_t)(g_pMotion->headLookAngleCommand)) >> 1))) {
        *pitch = *targetPitch;
        g_pMotion->rootAngleFlags |= 2U;
    } else if (*targetPitch - g_pMotion->lookAtState < 0)
        *pitch = ((int16_t)(g_pMotion->lookAtState - (((int16_t)(g_pMotion->headLookAngleCommand)) >> 1)));
    else
        *pitch = ((int16_t)((((int16_t)(g_pMotion->headLookAngleCommand)) >> 1) + g_pMotion->lookAtState));
    if (SHEN_FABS(((float)(*targetYaw - g_pMotion->headLookCurrentYaw))) <= ((float)(((int16_t)(g_pMotion->headLookAngleCommand))))) {
        *yaw = *targetYaw;
        g_pMotion->headLookCurrentYaw = *targetYaw;
        g_pMotion->rootAngleFlags |= 1U;
    } else if (*targetYaw - g_pMotion->headLookCurrentYaw < 0)
        *yaw = ((int16_t)(g_pMotion->headLookCurrentYaw - ((int16_t)(g_pMotion->headLookAngleCommand))));
    else
        *yaw = ((int16_t)(g_pMotion->headLookCurrentYaw + ((int16_t)(g_pMotion->headLookAngleCommand))));
    g_pMotion->headLookTimer = 0;
}

void MOTN_UpdateUpperBodyLookYaw() {
    int16_t turn;
    int16_t updated;
    MotionHeadAngleRefs refs;
    Vector3 target;
    g_pMotion->rootAngleFlags &= ~0x4000U;
    if (g_pMotion->rootAngleFlags & 0x40U) {
        target.x = g_pMotion->rootOffsetPosition.x;
        target.y = g_pMotion->rootOffsetPosition.y;
        target.z = g_pMotion->rootOffsetPosition.z;
    } else if (g_pMotion->worldTargets[2]) {
        target.x = g_pMotion->worldTargets[2]->x;
        target.y = g_pMotion->worldTargets[2]->y;
        target.z = g_pMotion->worldTargets[2]->z;
    } else {
        g_pMotion->spineTurnCompensationAngle = 0;
        g_pMotion->targetTurnAngle = 0;
        g_pMotion->lookAtFlags = 0;
        g_pMotion->motionFlags &= ~0x400000U;
        g_pMotion->rootAngleFlags |= 0x2000U;
        return;
    }
    GetMatrix(&g_motnHeadFrame);
    WorldToMatrixLocalPoint(&g_motnHeadFrame, &target);
    turn = ((int16_t)(ArcTan2Fixed(-target.z, -target.y)));
    if (SHEN_FABS(((float)(turn))) < 8192.0f)
        turn = 0;
    else if (g_pMotion->rootAngleFlags & 0x40U)
        turn = 0;
    else if (turn < 0)
        turn += 8192;
    else
        turn -= 8192;
    MOTN_ClampUpperBodyYaw(&turn);
    if ((g_pMotion->headLookAngleCommand & 0x7fffU) != 101U) {
        g_pMotion->targetTurnAngle = turn;
        MOTN_BindHeadAngleRefs(&refs, 0);
        MOTN_UpdateHeadAngle(&refs, &turn, &updated, 0);
    } else {
        g_pMotion->targetTurnAngle = turn;
        updated = turn;
        g_pMotion->rootAngleFlags |= 0x2000U;
    }
    g_pMotion->lookAtFlags = ((uint16_t)(updated));
}

void MOTN_TransformHeadTarget(const Matrix4x4 *frame, const Vector3 *input, Vector3 *output) {
    Vector3 target;
    Vector3 root;
    MotionHeadAngleRefs refs;
    int16_t targetPitch;
    int16_t yaw;
    int16_t pitch;
    int16_t targetYaw;
    int16_t rootYaw;
    int32_t extended = 0;
    Vector3 *local;
    g_pMotion->rootAngleFlags &= ~0x4U;
    g_pMotion->rootAngleFlags &= ~0x8U;
    g_pMotion->rootAngleFlags &= ~0x10U;
    root.x = g_pMotion->rootOffsetPosition.x;
    root.y = g_pMotion->rootOffsetPosition.y;
    root.z = g_pMotion->rootOffsetPosition.z;
    local = &target;
    if (g_pMotion->rootAngleFlags & 0x40U) {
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
    targetYaw = ((int16_t)(ArcTan2Fixed(-local->z, -local->y)));
    if (extended == 1) {
        if (g_pMotion->motionFlags & 0x400000U)
            targetYaw -= g_pMotion->targetTurnAngle - ((int16_t)(g_pMotion->lookAtFlags));
        g_pMotion->headLookTimer = ((int16_t)(g_pMotion->targetTurnAngle * 2));
    } else if (SHEN_FABS(((float)(targetYaw))) > 28672.0f) {
        g_pMotion->rootAngleFlags |= 0x10U;
    }
    targetPitch = ((int16_t)(-ArcTan2Fixed(local->x, SHEN_SQRT(SHEN_FMA(local->z, local->z, local->y * local->y)))));
    if (g_pMotion->motionFlags & 0x4000U)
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
        g_pMotion->rootAngleFlags |= 0x2000U;
        g_pMotion->rootAngleFlags |= 0x2U;
    }
    rootYaw = ((int16_t)(ArcTan2Fixed(-root.z, -root.y)));
    g_pMotion->headLookCurrentYaw = yaw;
    g_pMotion->lookAtState = pitch;
    if (g_pMotion->motionFlags & 0x4000U) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(frame);
        Matrix4x4_RotateAroundX_Wrapper(yaw + 32768);
        Matrix4x4_RotateAroundZ_Wrapper(pitch);
        Matrix4x4_preTranslate(0.0f, 0.5f, 0.0f);
        GetTranslation(output);
        MATRIX_CALL(Pop)(1);
        if (extended != 1 && (g_pMotion->motionFlags & 0x400000U))
            g_pMotion->lookAtFlags = ((uint16_t)((g_pMotion->headLookCurrentYaw - rootYaw) >> 1));
    }
    if ((g_pMotion->rootAngleFlags & 0x40U) && (g_pMotion->rootAngleFlags & 0x2000U) && (g_pMotion->rootAngleFlags & 0x2U)
        && (g_pMotion->rootAngleFlags & 0x1U)) {
        g_pMotion->rootAngleFlags &= ~0x40U;
        g_pMotion->motionFlags &= ~0x800000U;
        g_pMotion->motionFlags &= ~0x400000U;
        g_pMotion->rootAngleFlags &= ~0x20000U;
        g_pMotion->rootAngleFlags &= ~0x200000U;
        g_pMotion->headLookAngleCommand = 0x800U;
    }
}


void MOTN_ApplyUpperBodyTurn() {
    int16_t savedCommand;
    int32_t addedRootTarget;
    if ((g_pMotion->rootAngleFlags & 0x40U) && !g_pMotion->lookAtFlags) {
        g_pMotion->rootAngleFlags |= 0x2000U;
        g_pMotion->motionFlags &= ~0x400000U;
    }
    if (!(g_pMotion->rootAngleFlags & 0x80U) && ((g_pMotion->motionFlags & 0x400000U) || g_pMotion->lookAtFlags)) {
        if (!(g_pMotion->motionFlags & 0x400000U) && g_pMotion->lookAtFlags) {
            savedCommand = ((int16_t)(g_pMotion->headLookAngleCommand));
            g_pMotion->headLookAngleCommand = 0x8068U;
            if (g_pMotion->rootAngleFlags & 0x40U)
                addedRootTarget = 0;
            else {
                g_pMotion->rootAngleFlags |= 0x40U;
                addedRootTarget = 1;
            }
            MOTN_UpdateUpperBodyLookYaw();
            g_pMotion->headLookAngleCommand = ((uint16_t)(savedCommand));
            if (addedRootTarget)
                g_pMotion->rootAngleFlags &= ~0x40U;
        } else if ((((int16_t)(g_pMotion->headLookAngleCommand)) & 0x8000) && (((int16_t)(g_pMotion->headLookAngleCommand)) & 0x7fff) >= 101)
            MOTN_UpdateUpperBodyLookYaw();
        if (g_pMotion->motionFlags & 0x4000U)
            Matrix4x4_RotateAroundX_Wrapper(((int16_t)(g_pMotion->lookAtFlags)));
        g_pMotion->spineTurnCompensationAngle = ((int16_t)(g_pMotion->lookAtFlags));
    } else {
        g_pMotion->spineTurnCompensationAngle = 0;
        g_pMotion->targetTurnAngle = 0;
        g_pMotion->lookAtFlags = 0;
        g_pMotion->rootAngleFlags |= 0x2000U;
    }
}

#endif
