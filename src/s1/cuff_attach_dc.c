#include "shenmue_dc.h"
#include "s1/cuff_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <mathf.h>
#include <string.h>

int32_t TEJO_Attach(Character *source, int32_t sourceNode, Character *target, int32_t targetNode, float maximumDistance) {
    if (g_tejoTask) {
        Vector3 *sourcePosition;
        Vector3 *targetPosition;
        TejoTaskData *work;
        TejoMotionCommand *sourceCommand;
        TejoMotionCommand *targetCommand;
        CuffMotionWork *sourceMotion;
        CuffMotionWork *targetMotion;
        Vector3 first;
        Vector3 second;
        Vector3 firstCopy;
        Vector3 secondCopy;
        work = ((TejoTaskData *)(HLib_GetTaskDataForTask(g_tejoTask)));
        work->active = 1;
        sourceCommand = &work->source;
        targetCommand = &work->target;
        sourceCommand->other = targetCommand;
        sourceCommand->character = source;
        sourceCommand->nodeSelector = sourceNode;
        targetCommand->other = sourceCommand;
        targetCommand->character = target;
        targetCommand->nodeSelector = targetNode;
        work->segmentCount = 10;
        sourceCommand->maximumDistance = maximumDistance;
        targetCommand->maximumDistance = maximumDistance;
        sourceCommand->mode = 4;
        targetCommand->mode = 8;
        sourceCommand->model = work->model;
        targetCommand->model = work->model;
        sourceMotion = MOTN_getMOTM(source);
        targetMotion = MOTN_getMOTM(target);
#if SHENMUE_IS_S1
        sourceMotion->mobjCallbackUser = sourceCommand;
        targetMotion->mobjCallbackUser = targetCommand;
        sourceMotion->mobjCallback = ((void *)(TEJO_ConstrainMotion));
        targetMotion->mobjCallback = ((void *)(TEJO_ConstrainMotion));
#else
        sourceMotion->motionCallbackUser = sourceCommand;
        targetMotion->motionCallbackUser = targetCommand;
        sourceMotion->motionCallback = TEJO_ConstrainMotion;
        targetMotion->motionCallback = TEJO_ConstrainMotion;
#endif
        sourcePosition = &first;
        MOTN_GetNodePosition(kCuffMotionNodes[sourceNode], ((MotionNodeRuntime *)(sourceMotion->previousNodes)), sourcePosition);
        targetPosition = &second;
        MOTN_GetNodePosition(kCuffMotionNodes[targetNode], ((MotionNodeRuntime *)(targetMotion->previousNodes)), targetPosition);
        firstCopy.x = sourcePosition->x;
        firstCopy.y = sourcePosition->y;
        firstCopy.z = sourcePosition->z;
        secondCopy.x = targetPosition->x;
        secondCopy.y = targetPosition->y;
        secondCopy.z = targetPosition->z;
        Vector3_LinearCombine(&secondCopy, &firstCopy, &g_tejoMidpoint, 0.5f, 0.5f);
        g_tejoTrackedPosition.x = g_tejoMidpoint.x;
        g_tejoTrackedPosition.y = g_tejoMidpoint.y - 2.0f;
        g_tejoTrackedPosition.z = g_tejoMidpoint.z;
        g_tejoAccumulatedOffset = 0.0f;
        return 0;
    }
    return -1;
}


#endif
