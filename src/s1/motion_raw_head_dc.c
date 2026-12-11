#include "shenmue_dc.h"
#include "s1/motion_raw_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_head_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/task/char_dc.h"
#include <mathf.h>

void MOTN_ApplyRawHeadLook() {
    Matrix4x4 frame;
    bool extended;
    int16_t originalYaw;
    int16_t targetYaw;
    float horizontal;
    int16_t originalPitch;
    int16_t targetPitch;
    int16_t yaw;
    int16_t pitch;
    MotionInformationPrefix *motion = g_pMotion;
    Vector3 root;
    root = motion->rootOffsetPosition;
    {
Vector3 target;
    if (!(motion->motionStateFlags & 0x40U) && motion->worldTargets[2]) {
        target = *motion->worldTargets[2];
        motion->motionStateFlags &= ~0x1cU;
    } else {
        target = motion->rootOffsetPosition;
        motion->motionStateFlags &= ~0x1fU;
    }

    GetMatrix(&frame);
    WorldToMatrixLocalPoint(&g_motnHeadFrame, &target);
    WorldToMatrixLocalPoint(&g_motnHeadFrame, &root);
    extended = (motion->headLookAngleCommand & 0x8000U) && (motion->headLookAngleCommand & 0x7fffU) > 100U;
    originalYaw = ((int16_t)(ArcTan2Fixed(-target.z, -target.y)));
    targetYaw = originalYaw;
    if (extended) {
        const int32_t difference = ((int16_t)(motion->contactFlags)) - motion->headLookScratch[3];
        if (motion->motionFlags & 0x400000U)
            targetYaw = ((int16_t)(targetYaw - difference));
        motion->headLookTimer = ((uint16_t)(difference * 2));
    } else if (SHEN_FABS(((float)(originalYaw))) > 28672.0f) {
        motion->motionStateFlags |= 0x10U;
    }
    horizontal = SHEN_SQRT(SHEN_FMA(target.z, target.z, target.y * target.y));
    originalPitch = ((int16_t)(-((int16_t)(ArcTan2Fixed(target.x, horizontal)))));
    targetPitch = originalPitch;
    MOTN_ClampHeadAngles(&targetYaw, &targetPitch);

    if (motion->headLookAngleCommand == 0x8065U) {
        yaw = targetYaw;
        pitch = targetPitch;
        motion->motionStateFlags |= 0x2002U;
    } else if (extended) {
        MotionHeadAngleRefs refs;
        MOTN_BindHeadAngleRefs(&refs, 1);
        MOTN_UpdateHeadAngle(&refs, &targetYaw, &yaw, 1);
        MOTN_BindHeadAngleRefs(&refs, 2);
        MOTN_UpdateHeadAngle(&refs, &targetPitch, &pitch, 2);
    } else {
        MOTN_UpdateLegacyHeadAngles(&targetYaw, &targetPitch, &yaw, &pitch);
    }
    if (motion->motionStateFlags & 0x80U) {
        motion->lookAtMode = originalPitch;
        motion->headLookAngleBase = originalYaw;
        motion->previousRootLookYaw = originalYaw;
        return;
    }
    motion->previousRootLookYaw = ((int16_t)(ArcTan2Fixed(-root.z, -root.y)));
    motion->headLookAngleBase = yaw;
    motion->lookAtMode = pitch;
    LoadMatrix(&g_motnHeadFrame);
    njRotateX(nullptr, yaw + 32768);
    njRotateZ(nullptr, pitch);
    njTranslate(nullptr, 0.0f, 0.5f, 0.0f);
    njGetTranslation(nullptr, &target);
    LoadMatrix(&frame);
    WorldToMatrixLocalPoint(&frame, &target);
    Matrix4x4_RotateZY(&target);
    if (!extended && (motion->motionFlags & 0x400000U))
        motion->headLookScratch[3] = ((int16_t)((motion->headLookAngleBase - motion->previousRootLookYaw) >> 1));
    if ((motion->motionStateFlags & 0x2043U) == 0x2043U) {
        motion->motionFlags &= ~0xc00000U;
        motion->motionStateFlags &= ~0x20040U;
        motion->headLookAngleCommand = 0x800;
    }

}
}

#endif
