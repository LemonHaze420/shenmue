#include "s1/motion_adjust_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

Vector3 g_motnTrackedNodePosition;

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#include "s1/motion_tracked_nodes_dc.inc"
#endif

void MOTN_ApplyTurnCurve(float start, float frame, float end, const Vector3i *command, Vector3i *rotation) {
    const float halfDuration = (end - start) / 2.0f;
    const float elapsed = frame - start;
    int32_t angle;
    if (halfDuration > elapsed) {
        const int16_t halfYaw = ((int16_t)(((int16_t)(command->y)) / 2));
        angle = ((int32_t)(((float)(halfYaw)) * elapsed / halfDuration));
    } else {
        const float duration = halfDuration * 2.0f;
        const float yaw = ((float)(((int16_t)(command->y))));
        angle = ((int32_t)(yaw - yaw * (duration - elapsed) / duration));
    }
    rotation->y = ((int32_t)(((uint32_t)(rotation->y)) + ((int16_t)(angle))));
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kMotionTrackedNodeIds[11] = {0, 3, 6, 11, 17, 21, 26, 33, 38, 42, 48};
#endif
