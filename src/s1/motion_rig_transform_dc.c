#include "s1/motion_rig_pose_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_pose_dc.h"
#if SHENMUE_IS_S1
#include "s1/motion_manager_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_evaluation_dc.h"
#endif

#if SHENMUE_IS_DEMO
Matrix4x4 g_motnBoneFrame;
int32_t g_motnBoneTwistAngle;
#endif
Matrix4x4 g_motnHeadFrame;

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO
#include "s1/motion_rig_transforms_dc.inc"
#endif

#endif
