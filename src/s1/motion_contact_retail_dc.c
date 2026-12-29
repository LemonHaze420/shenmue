#include "shenmue_dc.h"
#include "s1/motion_contact_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/motion_evaluation_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_update_dc.h"
#include <mathf.h>

float g_motnContactRadiusBias;
MotionNodeRuntime *g_motnRightAnkleNode;
MotionNodeRuntime *g_motnLeftAnkleNode;
MotionNodeRuntime *g_motnRightAnkleSourceNode;
MotionNodeRuntime *g_motnLeftAnkleSourceNode;
Vector3 g_motnRightAnkleSampled;
Vector3 g_motnLeftAnkleSampled;
Vector3 g_motnRightAnkleSourceSampled;
Vector3 g_motnLeftAnkleSourceSampled;
Vector3 g_motnRightAnkleCubic;
Vector3 g_motnLeftAnkleCubic;

#if !defined(SHENMUE_S1_SHC) || (!defined(SHENMUE_TARGET_S1_DC_EU) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT))
#include "s1/motion_contact_update_dc.inc"
#endif

#endif
