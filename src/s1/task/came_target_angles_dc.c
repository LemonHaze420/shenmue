#include "shenmue_dc.h"

void UpdateCombatCamera();

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/task/came_dc.h"
#include "platform/dc/sdk_dc.h"

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/task/fork_dc.h"
#include "s1/collision_dc.h"
#include <mathf.h>

#if SHENMUE_IS_S1

#define CAME_IS_NORMAL_OR_ZERO(f)                                                                                                                  \
    ((!(0x00800000U > *(const uint32_t *)&(f)) && !(*(const uint32_t *)&(f) > 0x7f7fffffU)) ||                                                    \
     (!(0x80800000U > *(const uint32_t *)&(f)) && !(*(const uint32_t *)&(f) > 0xff7fffffU)) || *(const uint32_t *)&(f) == 0U ||                   \
     *(const uint32_t *)&(f) == 0x80000000U)
#endif

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/player_control_dc.h"

float HandleColi(int32_t angle);

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
extern int32_t g_cameraTargetYaw;
extern int32_t g_cameraTargetPitch;
#endif

#if SHENMUE_IS_S1
void RecalculateCameraTargetYawAndPitch() {
    Vector3 eye;
    Vector3 target;
    Vector3 direction;
    int32_t yaw;
    int32_t pitch;
    CAME_GetFollowDesiredEye(&eye);
    CAME_GetFollowDesiredTarget(&target);
    (&direction)->x = (&target)->x - (&eye)->x;
    (&direction)->y = (&target)->y - (&eye)->y;
    (&direction)->z = (&target)->z - (&eye)->z;

    CAME_GetDirectionAngles(&direction, &yaw, &pitch);
    g_cameraTargetPitch = pitch;
    g_cameraTargetYaw = yaw;
}
#endif

void CAME_GetFollowDesiredTarget(Vector3 *target);

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/vfma_base_dc.h"

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/input_dc.h"
#include "s1/legacy_renderer_dc.h"
#include "s1/initialization_dc.h"
#include "s1/debug_print_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/builtin_models_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"
#include <mathf.h>
#include <string.h>

#if !MATCHING
float Vector3_InnerProduct(const Vector3 *first, const Vector3 *second);
#endif

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void CAME_GetFollowDesiredEye(Vector3 *eye);

#endif
