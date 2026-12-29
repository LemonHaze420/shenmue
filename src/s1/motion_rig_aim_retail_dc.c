#include "shenmue_dc.h"
#define AIM_TRANSFORM_POINT(input, output) Matrix4x4_TransformPoint(&(input), (output))
#include "s1/motion_rig_pose_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_evaluation_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_manager_dc.h"

Matrix4x4 g_motnBlendStartFrame;
Matrix4x4 g_motnBlendEndFrame;

#if !defined(SHENMUE_S1_SHC)
#define MOTN_STORE_RIG_MATRIX GetMatrix

#endif

void MOTN_ApplyHalfUpperBodyTurn() {
    if (!(g_pMotion->rootAngleFlags & 0x80U) && (g_pMotion->rootAngleFlags & 0x20000U) && g_pMotion->lookAtFlags)
        Matrix4x4_RotateAroundX_Wrapper(-(((int32_t)(((int16_t)(g_pMotion->lookAtFlags)))) >> 1));
}

void MOTN_ConstrainAnkleTarget(const Matrix4x4 *frame, const Vector3 *input, Vector3 *output) {
#if defined(SHENMUE_S1_SHC)
    float local[3];
    const float *const inputY = &input->y;
    const float *const inputZ = &input->z;
#else
    Vector3 local;
#endif
    if ((g_pMotion->rootAngleFlags & 0x80U) || (!(g_pMotion->motionFlags & 0x800000U) && !g_pMotion->lookAtFlags)) {
#if defined(SHENMUE_S1_SHC)
        output->x = input->x;
        output->y = *inputY;
        output->z = *inputZ;
#else
        *output = *input;
#endif
        return;
    }
#if defined(SHENMUE_S1_SHC)
    local[0] = input->x;
    local[1] = *inputY;
    local[2] = *inputZ;
    WorldToMatrixLocalPoint(frame, (Vector3 *)local);
#else
    local = *input;
    WorldToMatrixLocalPoint(frame, &local);
#endif
    Matrix4x4_Push(nullptr);
    LoadMatrix(frame);
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_RotateAroundX_Wrapper((int16_t)g_pMotion->lookAtFlags);
    Matrix4x4_TransformPoint((Vector3 *)local, output);
#else
    njRotateX(nullptr, ((int16_t)(g_pMotion->lookAtFlags)));
    AIM_TRANSFORM_POINT(local, output);
#endif
    MATRIX_CALL(Pop)(1);
}

#endif
