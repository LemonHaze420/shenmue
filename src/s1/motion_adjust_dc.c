#include "s1/motion_adjust_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

Vector3 g_motnTrackedNodePosition;

#if SHENMUE_IS_DEMO
void MOTN_CaptureTrackedNodePosition(MotionInformationPrefix *motion) {
#else
void MOTN_CaptureTrackedNodePosition(MotionInformationWork *motion) {
#endif
    if (!motion->updateMode) {
        const uint32_t index = ((uint32_t)(motion->trackedNodeIndex)) & 0x7fffffffU;
#if SHENMUE_IS_DEMO
        MotionNodeRuntime *const node = MOTN_FindNode(kMotionTrackedNodeIds[index], motion->previousNodes);
#else
        MotionNodeRuntime *const node = MOTN_FindNode(kMotionTrackedNodeIds[index], ((MotionNodeRuntime *)(motion->previousNodes)));
#endif
        if (node && node->MNR_U_U bindFlags & 2U) {
            g_motnTrackedNodePosition = node->effectorPosition;
            return;
        }
    }
    motion->trackedNodeIndex = 10;
}

#if SHENMUE_IS_DEMO
void MOTN_AlignNodesToTrackedNode(MotionInformationPrefix *motion, MotionNodeRuntime *nodes) {
#else
void MOTN_AlignNodesToTrackedNode(MotionInformationWork *motion, MotionNodeRuntime *nodes) {
#endif
    const uint32_t index = ((uint32_t)(motion->trackedNodeIndex)) & 0x7fffffffU;
    MotionNodeRuntime *tracked;
    float x;
    float z;
    float y;
    int32_t target;
    if (index >= 10U)
        return;
    tracked = MOTN_FindNode(kMotionTrackedNodeIds[index], nodes);
    if (!tracked)
        return;
    x = tracked->effectorPosition.x - g_motnTrackedNodePosition.x;
    z = tracked->effectorPosition.z - g_motnTrackedNodePosition.z;
    y = motion->trackedNodeIndex < 0 ? tracked->effectorPosition.y - g_motnTrackedNodePosition.y : 0.0f;
    for (target = 0; target < 10; ++target) {
        MotionNodeRuntime *const node = MOTN_FindNode(kMotionTrackedNodeIds[target], nodes);
        if (!node)
            continue;
        node->effectorPosition.x -= x;
        node->effectorPosition.y -= y;
        node->effectorPosition.z -= z;
    }
}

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
