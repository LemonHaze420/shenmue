#include "shenmue_dc.h"
#include "s1/motion_evaluation_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/initialization_dc.h"
#include "s1/motion_adjust_dc.h"
#include "s1/motion_clock_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_rigs_dc.h"
#include "s1/motion_update_dc.h"
#include <mathf.h>

const Vector3i *g_motnEntityEuler = nullptr;
const Vector3i *g_motnNextEntityEuler = nullptr;
float g_motnTimerRef = 0.0f;
float g_motnFrameEnd = 0.0f;
float g_motnFrameStart = 0.0f;
float g_motnResidualTime = 0.0f;
uint32_t g_motnMirror = 0;
uint32_t g_motnReverse = 0;
uint32_t g_motnArmBlendMode = 0;

#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#include "s1/motion_evaluate_blends_dc.inc"
#endif

#endif
