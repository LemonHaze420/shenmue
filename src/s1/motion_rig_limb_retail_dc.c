#include "shenmue_dc.h"
#include "s1/motion_rig_pose_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_update_dc.h"
#if defined(SHENMUE_S1_SHC)
#include "s1/motion_pose_dc.h"
#include "s1/motion_evaluation_dc.h"
#endif
#include <mathf.h>

const Vector3 *g_motnAnkleKnee = nullptr;
const Vector3 *g_motnAnkleRelease = nullptr;
float g_motnAnkleReach = 0.0f;
int32_t g_motnAnkleKneeValid = 0;
int32_t g_motnAnkleReleaseValid = 0;

#endif
