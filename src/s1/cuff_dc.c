#include "shenmue_dc.h"
#include "s1/cuff_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <mathf.h>
#include <string.h>

#if SHENMUE_IS_S1
const int32_t kCuffMotionNodes[11] = {0, 3, 6, 11, 17, 21, 26, 33, 38, 42, 48};
#else
const int32_t kCuffMotionNodes[12] = {0, 3, 6, 11, 17, 21, 26, 33, 38, 42, 48, 0};
#endif

Task *g_tejoTask;
TejoCurve g_tejoCurve;
Vector3 g_tejoTrackedPosition;
Vector3 g_tejoMidpoint;
float g_tejoAccumulatedOffset;
int32_t g_tejoRelativeYaw;

void TEJO_ConstrainMotion(CuffMotionWork *motion, void *data) {
    Vector3 source;
    Vector3 target;
    Vector3 constrained;
    Vector3 delta;
    CuffMotionWork *other;
    TejoMotionCommand *partner;
    float distance;
    TejoMotionCommand *const command = ((TejoMotionCommand *)(data));
#if SHENMUE_IS_S1
    MOTN_GetNodeCachedPosition(kCuffMotionNodes[command->nodeSelector], ((MotionNodeRuntime *)(motion->activeNodes)), &source);
#else
    MOTN_GetNodeCachedPosition(kCuffMotionNodes[command->nodeSelector], motion->cachedNodes, &source);
#endif
    partner = command->other;
    other = MOTN_getMOTM(partner->character);
    MOTN_GetNodePosition(kCuffMotionNodes[partner->nodeSelector], ((MotionNodeRuntime *)(other->previousNodes)), &target);
    delta.x = source.x - target.x;
    delta.y = source.y - target.y;
    delta.z = source.z - target.z;
    distance = Vector3_CalcMagnitude(&delta);
    if (distance > command->maximumDistance) {
        constrained.x = SHEN_FMA(command->maximumDistance, delta.x / distance, target.x);
        constrained.y = SHEN_FMA(command->maximumDistance, delta.y / distance, target.y);
        constrained.z = SHEN_FMA(command->maximumDistance, delta.z / distance, target.z);
#if SHENMUE_IS_S1
        MOTN_SetNodeCachedPosition(kCuffMotionNodes[command->nodeSelector], ((MotionNodeRuntime *)(motion->activeNodes)), &constrained);
#else
        MOTN_SetNodeCachedPosition(kCuffMotionNodes[command->nodeSelector], motion->cachedNodes, &constrained);
#endif
        command->constrainedTarget.x = constrained.x;
        command->constrainedTarget.y = constrained.y;
        command->constrainedTarget.z = constrained.z;
        motion->worldTargets[command->nodeSelector] = &command->constrainedTarget;
    } else {
        motion->worldTargets[command->nodeSelector] = nullptr;
    }
}

void TEJO_Detach(uint32_t mode) {
    TejoTaskData *work;
    (void)mode;
    if (!g_tejoTask)
        return;
    work = ((TejoTaskData *)(HLib_GetTaskDataForTask(g_tejoTask)));
    if (work->active == 1) {
        CuffMotionWork *source;
        CuffMotionWork *target;
        work->active = 0;
        source = MOTN_getMOTM(work->source.character);
        target = MOTN_getMOTM(work->target.character);
#if SHENMUE_IS_S1
        source->mobjCallbackUser = nullptr;
        target->mobjCallbackUser = nullptr;
        source->mobjCallback = nullptr;
        target->mobjCallback = nullptr;
#else
        source->motionCallbackUser = nullptr;
        target->motionCallbackUser = nullptr;
        source->motionCallback = nullptr;
        target->motionCallback = nullptr;
#endif
    }
}

#endif
