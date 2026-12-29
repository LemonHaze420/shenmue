#include "shenmue_dc.h"

#include "s1/motion_model_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/obje_dc.h"
#include "s1/task/char_dc.h"
#if SHENMUE_IS_S1
#include "s1/motion_rig_pose_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_update_dc.h"
#else
#include "s1/motion_twist_dc.h"
#endif
#include "platform/dc/sdk_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_registry_dc.h"

Matrix4x4 *g_motionReflectionMatrices = nullptr;

#if !defined(SHENMUE_S1_SHC) || (!defined(SHENMUE_TARGET_S1_DC_EU) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT))
#include "s1/motion_model_pose_dc.inc"
#endif

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const MotionModelNodeBinding kMotionModelNodeBindings[] = {{0, 0}, {2, 1}, {37, 2}, {5, -67}, {13, 4}, {15, 5}, {16, 6}, {18, -65}, {7, 9},
    {9, 10}, {10, 11}, {12, -66}, {20, 14}, {29, 15}, {31, 16}, {32, 17}, {34, 18}, {22, 20}, {24, 21}, {25, 22}, {27, 23}, {40, 55}, {41, 56}, {43, 57},
    {45, 58}, {44, 59}, {46, 119}, {-1, -1}};
#endif
