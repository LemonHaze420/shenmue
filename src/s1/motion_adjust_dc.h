#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_ADJUST_DC_HPP)
#define SHENMUE_S1_MOTION_ADJUST_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_dc.h"

struct MotionNodeOffsetPair {
    uint32_t sourceId;
    int32_t nodeId;
    Vector3s offset;
    uint16_t flags;
};

extern const int32_t kMotionTrackedNodeIds[11];
extern Vector3 g_motnTrackedNodePosition;
#if SHENMUE_IS_DEMO
void MOTN_CaptureTrackedNodePosition(MotionInformationPrefix *motion);
void MOTN_AlignNodesToTrackedNode(MotionInformationPrefix *motion, MotionNodeRuntime *nodes);
void MOTN_ApplyNodeOffsetPairs(MotionInformationPrefix *motion);
#else
void MOTN_CaptureTrackedNodePosition(MotionInformationWork *motion);
void MOTN_AlignNodesToTrackedNode(MotionInformationWork *motion, MotionNodeRuntime *nodes);
void MOTN_ApplyNodeOffsetPairs(MotionInformationWork *motion);
#endif
void MOTN_ApplyTurnCurve(float start, float frame, float end, const Vector3i *command, Vector3i *rotation);

#endif

#endif
