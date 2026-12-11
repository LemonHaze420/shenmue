#include "shenmue_dc.h"

#define ENUM_VALUE(type, name) name
#include "s1/patrol_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/character_model_position_dc.h"
#if SHENMUE_IS_S1
#include "s1/motion_model_dc.h"
#endif
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/ctrl_dc.h"
#include "common/math_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

#if SHENMUE_IS_DEMO

void PATW_AdvancePathNode(PatrolControl *work) {
    switch (work->initFlags) {
    case 0: {
        const PatrolEdge *edge;
        const PatrolEdge *graph;
        int32_t remaining;
        edge = ((const PatrolEdge *)(work->pathNodes + work->pathNodeCount));
        graph = edge;
        edge += work->pathEdgeIndex;
        remaining = ((int32_t)(RandomFloat() * 256.0f)) & 3;
        while (remaining >= 0) {
            if (work->pathNodeIndex == edge->second)
                work->pathEdgeIndex = edge->firstNext;
            else
                work->pathEdgeIndex = edge->secondNext;
            --remaining;
            edge = graph + work->pathEdgeIndex;
        }
        if (work->pathNodeIndex == edge->second)
            work->pathNodeIndex = edge->first;
        else
            work->pathNodeIndex = edge->second;
        break;
    }
    case 1:
        ++work->pathNodeIndex;
        if (work->pathNodeIndex >= work->pathNodeCount)
            work->pathNodeIndex = 0;
        break;
    }
}
#endif

void PATW_CheckPathNode(Character *character, PatrolControl *work) {
    PatrolPoint owner;
    int32_t query;
    Vector3 position;
    const PatrolPoint *target;
    CHAR_GetLocalPosition(character, &position);
    owner.x = position.x;
    owner.z = position.z;
    target = &work->pathNodes[work->pathNodeIndex].point;
    query = PATW_Query(&owner, target, 0.19999999f);
#if SHENMUE_IS_S1
    if (query) {
#else
    if (((int8_t)(query))) {
#endif
        ++work->pathNodeIndex;
        if (work->pathNodeIndex >= work->pathNodeCount)
            work->pathNodeIndex = 0;
        work->pathEdgeIndex = work->pathNodes[work->pathNodeIndex].nextIndex;
        PATW_ProbeForward(character, work);
    } else {
        work->pendingState = ENUM_VALUE(PatrolState, MoveToPathNode);
        PATW_QueueMove(character, work, target);
    }
}

void PATW_Linger(Character *character, PatrolControl *work) {
    if (work->timer == 0) {
        work->timer = 255;
        PATW_RequestMotion(character, work, 1);
    } else if (work->timer != 255) {
        --work->timer;
        PATW_RequestMotion(character, work, 2);
        return;
    }
    if (work->flags & PF_TargetBlocked) {
        work->recordedPointCount = 1;
        work->recordedPointCursor = 0;
        work->state = ENUM_VALUE(PatrolState, FollowPoints);
        work->recordedPoints[1] = work->recordedPoints[0];
    } else if (1.5f > work->distanceToTarget) {
        work->result = 1;
    } else {
        Vector3 position;
        CHAR_SetLocalYaw(character, work->desiredFacing);
        work->velocity.x = -CalculateFixedSine(work->desiredFacing) * work->speed;
        work->velocity.z = -CalculateFixedCosine(work->desiredFacing) * work->speed;

        CHAR_GetLocalPosition(character, &position);
        position.x = position.x + work->velocity.x;
        position.z = position.z + work->velocity.z;
        CHAR_SetLocalPosition(character, &position);
    }
}

void PATW_MoveToPathNode(Character *character, PatrolControl *work) {
    float x;
    float z;
    float distance;
    Vector3 position;
    const PatrolPoint *target;
    CHAR_GetLocalPosition(character, &position);
    target = &work->pathNodes[work->pathNodeIndex].point;
    x = target->x - position.x;
    z = target->z - position.z;
    distance = SHEN_SQRT(SHEN_FMA(x, x, z * z));
    if (work->speed > distance) {
        work->velocity.x = x;
        work->velocity.z = z;
#if SHENMUE_IS_S1
        work->flags &= ~PF_RejoinLock;
        work->pathNodeIndex = work->pathNodes[work->pathNodeIndex].nextIndex;
#else
        PATW_AdvancePathNode(work);
#endif
        work->timer = 0;
        PATW_EnterArc(character, work);
        PATW_RequestMotion(character, work, 2);
    } else {
        const int32_t yaw = ArcTan2Fixed(-x, -z);
        CHAR_SetLocalYaw(character, yaw);
        work->velocity.x = -CalculateFixedSine(yaw) * work->speed;
        work->velocity.z = -CalculateFixedCosine(yaw) * work->speed;
    }
    position.x = position.x + work->velocity.x;
    position.z = position.z + work->velocity.z;
    CHAR_SetLocalPosition(character, &position);
}

void PATW_ResolveTransition(Character *character, PatrolControl *work) {
    if (!MOTI_IsAnimationComplete(MOTN_getMOTM(character)))
        return;
    if (work->pendingState == ENUM_VALUE(PatrolState, Linger)) {
        PATW_ForceLinger(character, work);
    } else {
        work->state = work->pendingState;
        CHAR_SetLocalYaw(character, work->desiredFacing);
        work->speed = work->motionParameters->moveSpeed;
        PATW_RequestMotion(character, work, 0);
    }
}

void PATW_Arc(Character *character, PatrolControl *work) {
    Vector3 position;
#if SHENMUE_IS_S1
    MotionInformationWork *const motion = MOTN_getMOTM(character);
#else
    MotionInformationPrefix *const motion = MOTN_getMOTM(character);
#endif

    CHAR_GetLocalPosition(character, &position);
#if SHENMUE_IS_S1
    MOTM_GetModelNodePosition(character, 5, &work->arcAnchor);
#else
    CHAR_GetModelNodeWorldPosition(character, 5, &work->arcAnchor);
#endif
    --work->timer;
    switch (work->phase) {
    case 0:
        work->arcFacing += 364;
        if (!work->timer) {
            ++work->phase;
            work->timer = 50;
        }
        break;
    case 1:
        work->arcFacing -= 364;
        if (!work->timer) {
            ++work->phase;
            work->timer = 25;
        }
        break;
    case 2:
        work->arcFacing += 364;
        if (!work->timer) {
            work->pendingState = ENUM_VALUE(PatrolState, MoveToPathNode);
            PATW_QueueMove(character, work, &work->pathNodes[work->pathNodeIndex].point);
        }
        break;
    }
    work->arcAnchor.x = -CalculateFixedSine(work->arcFacing) + position.x;
    work->arcAnchor.z = -CalculateFixedCosine(work->arcFacing) + position.z;
    motion->worldTargets[2] = &work->arcAnchor;
}

void PATW_FollowPoints(Character *character, PatrolControl *work) {
#if SHENMUE_IS_S1
    Vector3 position;
#endif
#if SHENMUE_IS_S1
    float x;
#endif
#if SHENMUE_IS_S1
    float z;
#endif
#if SHENMUE_IS_S1
    int32_t yaw;
#endif
#if SHENMUE_IS_S1
    PatrolPoint owner;
#endif
#if SHENMUE_IS_S1
    float dx;
#endif
#if SHENMUE_IS_S1
    float dz;
#endif
#if SHENMUE_IS_S1
    float distance;
#endif
#if SHENMUE_IS_S1
    const int32_t count = ((int8_t)(work->recordedPointCount));
    const PatrolPoint *target;
    if (count < 4) {
        PatrolPoint previous;
        if (count) {
            previous = work->recordedPoints[count - 1];
        } else {
            previous.x = work->arcAnchor.y;
            previous.z = work->arcAnchor.z;
        }
        if (PATW_Query(&work->recordedPoints[count], &previous, 0.29999998f))
            ++work->recordedPointCount;
    }

    CHAR_GetLocalPosition(character, &position);
    target = &work->recordedPoints[((int8_t)(work->recordedPointCursor))];
    x = target->x - position.x;
    z = target->z - position.z;
    yaw = ArcTan2Fixed(-x, -z);
    CHAR_SetLocalYaw(character, yaw);
    if (work->distanceToTarget < 5.0f && (work->flags & PF_TargetBlocked) && (work->flags & PF_RejoinOnObstruction)) {
        work->timer = 128;
        work->speed = work->motionParameters->moveSpeed;
        PATW_RequestMotion(character, work, 0);
        work->state = ENUM_VALUE(PatrolState, CheckPathNode);
        work->flags |= PF_RejoinLock;
        return;
    }
    owner.x = position.x;
    owner.z = position.z;
    dx = owner.x - target->x;
    dz = owner.z - target->z;
    distance = SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz));
    if (work->speed > distance) {
        if (((int8_t)(work->recordedPointCount)) - ((int8_t)(work->recordedPointCursor)) > 2) {
            work->timer = 128;
            work->speed = work->motionParameters->moveSpeed;
            PATW_RequestMotion(character, work, 0);
            work->state = ENUM_VALUE(PatrolState, CheckPathNode);
            return;
        }
        work->velocity.x = x;
        work->velocity.z = z;
        position.x += work->velocity.x;
        position.z += work->velocity.z;
        CHAR_SetLocalPosition(character, &position);
        if (!(work->flags & PF_TargetBlocked))
            PATW_ForceLinger(character, work);
        ++work->recordedPointCursor;
        if (work->recordedPointCursor == work->recordedPointCount) {
            if (work->motionParameters->fallbackDistance > work->distanceToTarget && !(work->flags & PF_TargetBlocked)) {
                PATW_ForceLinger(character, work);
            } else {
                work->timer = 128;
                work->speed = work->motionParameters->moveSpeed;
                PATW_RequestMotion(character, work, 0);
                work->state = ENUM_VALUE(PatrolState, CheckPathNode);
            }
        }
    } else {
        work->velocity.x = -CalculateFixedSine(yaw) * work->speed;
        work->velocity.z = -CalculateFixedCosine(yaw) * work->speed;
        position.x += work->velocity.x;
        position.z += work->velocity.z;
        CHAR_SetLocalPosition(character, &position);
    }
#else
    if (work->recordedPointCount < 2) {
        const int32_t count = work->recordedPointCount;
        PatrolPoint previous;
        if (count)
            previous = work->recordedPoints[count - 1];
        else {
            previous.x = work->arcAnchor.y;
            previous.z = work->arcAnchor.z;
        }
        if (((int8_t)(PATW_Query(&work->recordedPoints[count], &previous, 0.29999998f))))
            ++work->recordedPointCount;
    }
    {
Vector3 position;
    CHAR_GetLocalPosition(character, &position);
    {
const PatrolPoint *const target = &work->recordedPoints[work->recordedPointCursor];
    const float x = target->x - position.x;
    const float z = target->z - position.z;
    const int32_t yaw = ArcTan2Fixed(-x, -z);
    CHAR_SetLocalYaw(character, yaw);
    {
PatrolPoint owner = {0};
    owner.x = position.x;
    owner.z = position.z;
    {
const float dx = owner.x - target->x;
    const float dz = owner.z - target->z;
    const float distance = SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz));
    if (work->speed > distance) {
        PatrolPoint playerPoint;
        PatrolPoint currentPoint;
        {
    struct PatrolPoint initialValue0 = {0};
    initialValue0.x = x;
    initialValue0.z = z;
    work->velocity = initialValue0;
}
        position.x = position.x + work->velocity.x;
        position.z = position.z + work->velocity.z;
        CHAR_SetLocalPosition(character, &position);
        {
Vector3 current, player;
        CHAR_GetLocalPosition(character, &current);
        navGetPlayerPosition(&player);
        {
    struct PatrolPoint initialValue1 = {0};
    initialValue1.x = player.x;
    initialValue1.z = player.z;
    playerPoint = initialValue1;
}
        {
    struct PatrolPoint initialValue2 = {0};
    initialValue2.x = current.x;
    initialValue2.z = current.z;
    currentPoint = initialValue2;
}
        if (work->motionParameters->fallbackDistance > work->distanceToTarget && !((int8_t)(PATW_Query(&playerPoint, &currentPoint, 0.29999998f))))
            PATW_ForceLinger(character, work);
        ++work->recordedPointCursor;
        if (work->recordedPointCursor == work->recordedPointCount) {
            work->timer = 128;
            work->speed = work->motionParameters->moveSpeed;
            PATW_RequestMotion(character, work, 0);
            work->state = ENUM_VALUE(PatrolState, CheckPathNode);
        }
    
}
} else {
        {
    struct PatrolPoint initialValue3 = {0};
    initialValue3.x = -CalculateFixedSine(yaw) * work->speed;
    initialValue3.z = -CalculateFixedCosine(yaw) * work->speed;
    work->velocity = initialValue3;
}
        position.x = position.x + work->velocity.x;
        position.z = position.z + work->velocity.z;
        CHAR_SetLocalPosition(character, &position);
    }
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif
}

#endif
