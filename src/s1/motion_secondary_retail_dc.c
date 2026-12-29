#include "shenmue_dc.h"
#include "s1/motion_update_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_adjust_dc.h"
#include "s1/motion_clock_dc.h"
#include "s1/motion_fcv_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_secondary_pose_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_primary_dc.h"
#include "s1/motion_registry_dc.h"
#include <string.h>
#include <mathf.h>

Vector3 g_motnSecondaryTargets[10] = SHEN_ZERO;

#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#include "s1/motion_link_secondary_dc.inc"
#endif

#endif
