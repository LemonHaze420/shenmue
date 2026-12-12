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
#if SHENMUE_IS_S1
#include "s1/task/scen/scen_dc.h"
#include "s1/model_loader_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/initialization_dc.h"
#include "s1/boot_dc.h"
#include "s1/input_dc.h"
#endif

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

#if SHENMUE_IS_S1
void PATW_RequestMotion(Character *character, PatrolControl *work, int32_t slot) {
#if SHENMUE_IS_S1
    MotionInformationWork *const motion = MOTN_getMOTM(character);
#else
    MotionInformationPrefix *const motion = MOTN_getMOTM(character);
#endif
    if (!motion)
        return;
    if (((uint32_t)(slot)) < 3U) {
        const uint16_t animation = work->motionParameters->motionIds[slot];
        if (animation) {
            MOTI_SetPendingAnimation(motion, animation);
            motion->playbackRate = 1.0f;
        }
    } else if (((uint32_t)(slot)) < 10U && work->turnMotions) {
        const uint16_t animation = work->turnMotions[slot - 3];
        if (animation) {
            MOTI_SetPendingAnimation(motion, animation);
            motion->playbackRate = work->pendingState == ENUM_VALUE(PatrolState, Linger) ? 2.0f : 1.0f;
        }
    }
}
#endif

#if SHENMUE_IS_S1
float PATW_GetDistance(const PatrolPoint *first, const PatrolPoint *second) {
    PatrolPoint delta;
    delta.x = first->x - second->x;
    delta.z = first->z - second->z;
    return SHEN_SQRT(SHEN_FMA(delta.x, delta.x, delta.z * delta.z));
}
#endif

#if SHENMUE_IS_S1
int32_t PATW_Query(const PatrolPoint *start, const PatrolPoint *end, float radius) {
    PatrolCollisionQuery query;
    query.query.mode = CQ_Strip;
    query.query.end.x = start->x;
    query.query.end.y = start->z;
    query.query.start.x = end->x;
    query.query.start.y = end->z;
    query.radius = radius;
    return ExecuteMathFnWrapper(&query.query, MAPCTRL_GetCollisionMask());
}
#endif

#if SHENMUE_IS_S1
void PATW_ProbeForward(Character *character, PatrolControl *work) {
    PatrolPoint owner;
    int32_t yaw;
    PatrolPoint end;
    int32_t result;
    Vector3 position;
#if !SHENMUE_IS_S1
    const uint8_t *mask;
    CollisionLineQuery query;
#endif
    CHAR_GetLocalPosition(character, &position);
    owner.x = position.x;
    owner.z = position.z;
    yaw = CHAR_GetLocalYaw(character);
    end.x = SHEN_FMA(1.5f, -CalculateFixedSine(yaw), owner.x);
    end.z = SHEN_FMA(1.5f, -CalculateFixedCosine(yaw), owner.z);
#if SHENMUE_IS_S1
    result = COLS_TestMapSegment((const Vector2 *)&owner, (const Vector2 *)&end, MAPCTRL_GetCollisionMask());
    if (!result) {
#else
    mask = MAPCTRL_GetCollisionMask();
    query.mode = CQ_Line;
    query.end.x = owner.x;
    query.end.y = owner.z;
    query.start.x = end.x;
    query.start.y = end.z;
    result = ExecuteMathFnWrapper(&query, mask);
    if (!((int8_t)(result))) {
#endif
        work->velocity.x = -CalculateFixedSine(yaw) * work->speed;
        work->velocity.z = -CalculateFixedCosine(yaw) * work->speed;
        position.x = position.x + work->velocity.x;
        position.z = position.z + work->velocity.z;
        CHAR_SetLocalPosition(character, &position);
    } else {
        CHAR_SetLocalYaw(character, yaw + 4187);
    }
}
#endif

#if SHENMUE_IS_S1
void PATW_QueueMove(Character *character, PatrolControl *work, const PatrolPoint *target) {
    Vector3 position;
    CHAR_GetLocalPosition(character, &position);
    work->desiredFacing = ArcTan2Fixed(-(target->x - position.x), -(target->z - position.z));
    if (!work->turnMotions || (work->flags & PF_SkipTurn)) {
        work->state = work->pendingState;
        CHAR_SetLocalYaw(character, work->desiredFacing);
    } else {
        uint32_t turn;
        work->state = ENUM_VALUE(PatrolState, ResolveTransition);
        turn = ((uint16_t)(work->desiredFacing - CHAR_GetLocalYaw(character) + 0x1000U)) >> 13U;
        if (turn) {
            PATW_RequestMotion(character, work, ((int32_t)(turn + 2)));
        } else {
            work->state = work->pendingState;
            CHAR_SetLocalYaw(character, work->desiredFacing);
            PATW_RequestMotion(character, work, 0);
        }
    }
}
#endif

#if SHENMUE_IS_S1
void PATW_EnterArc(Character *character, PatrolControl *work) {
    work->state = ENUM_VALUE(PatrolState, Arc);
    work->arcFacing = CHAR_GetLocalYaw(character);
    work->timer = 25;
    work->phase = 0;
}
#endif

#if SHENMUE_IS_S1
void PATW_ForceLinger(Character *character, PatrolControl *work) {
#if SHENMUE_IS_S1
    if (work->flags & PF_RejoinLock)
        return;
#endif
    if (work->state != ENUM_VALUE(PatrolState, Linger)) {
        work->state = ENUM_VALUE(PatrolState, Linger);
        work->speed = work->motionParameters->alternateSpeed;
        PATW_RequestMotion(character, work, 1);
    }
    work->recordedPointCount = 0;
    work->timer = 0;
}
#endif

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

#if SHENMUE_IS_S1
void PATW_Callback(Character *character, void *payload) {
    Vector3 position;
    Vector3 player;
    PatrolPoint owner;
    PatrolPoint target;
    float x;
    float z;
    int32_t delta;
    int32_t gate;
    int32_t difference;
    int32_t playerGate;
    int32_t direction;
    PatrolControl *const work = ((PatrolControl *)(payload));
    CHAR_GetLocalPosition(character, &position);
    navGetPlayerPosition(&player);
    target.x = player.x;
    target.z = player.z;
    owner.x = position.x;
    owner.z = position.z;
    work->distanceToTarget = PATW_GetDistance(&target, &owner);
    if (((int8_t)(work->recordedPointCount)) < 4)
        work->recordedPoints[((int8_t)(work->recordedPointCount))] = target;
    if (PATW_Query(&target, &owner, 0.29999998f) == 0) {
        work->flags &= ~PF_TargetBlocked;
        x = player.x - position.x;
        z = player.z - position.z;
        work->desiredFacing = Shenmue_Atan2NegatedFixed(x, z);
        delta = work->desiredFacing - CHAR_GetLocalYaw(character);
        if (delta < 0)
            delta = -delta;
        gate = ((uint16_t)(10012 + delta));
        if (work->motionParameters->fallbackDistance > work->distanceToTarget && work->state != ENUM_VALUE(PatrolState, Linger)) {
            if (work->distanceToTarget < 2.0f) {
                if (work->state != ENUM_VALUE(PatrolState, ResolveTransition) && !(work->flags & PF_RejoinLock)) {
                    work->pendingState = ENUM_VALUE(PatrolState, Linger);
                    PATW_QueueMove(character, work, &target);
                }
            } else if (gate < 20024) {
                PATW_ForceLinger(character, work);
                work->timer = 20;
            } else if ((work->flags & PF_AllowNearReposition) && work->distanceToTarget < 5.0f) {
#if MATCHING
                direction = ((int32_t (*)(float, float))Shenmue_Atan2NegatedFixed)(-x, -z);
#else
                direction = Shenmue_Atan2NegatedFixed(-x, -z);
#endif
                difference = direction - CHAR_GetLocalYaw(((Character *)(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo)));
                if (difference < 0)
                    difference = -difference;
                playerGate = ((uint16_t)(difference + 5006));
                if (playerGate < 10012 && (work->state != ENUM_VALUE(PatrolState, ResolveTransition) ||
                    (work->state == ENUM_VALUE(PatrolState, ResolveTransition) && work->pendingState != ENUM_VALUE(PatrolState, Linger)))) {
                    work->pendingState = ENUM_VALUE(PatrolState, Linger);
                    PATW_QueueMove(character, work, &target);
                    work->timer = 20;
                }
            }
        }
    } else {
        work->flags |= PF_TargetBlocked;
    }
    {
    typedef void (*Handler)(Character *, PatrolControl *);
    static const Handler handlers[] = {PATW_CheckPathNode, PATW_Linger, PATW_MoveToPathNode, PATW_ResolveTransition, PATW_Arc, PATW_FollowPoints};
    if (((uint8_t)(work->state)) < 6)
        handlers[((uint8_t)(work->state))](character, work);
}
}
#endif

#if SHENMUE_IS_S1
void PATW_Initialize(Character *character, PatrolControl *work, const int32_t *arguments) {
    int32_t yaw;
    const uint32_t *path;
    work->motionParameters = ((const PatrolMotionParameters *)(arguments[3]));
    work->turnMotions = ((const uint16_t *)(arguments[4]));
    work->recordedPointCount = 0;
    work->recordedPointCursor = 0;
    work->state = ENUM_VALUE(PatrolState, CheckPathNode);
    path = ((const uint32_t *)(arguments[2]));
    work->pathNodeCount = ((uint8_t)(*path));
    work->pathNodes = ((const PatrolPathNode *)(path + 1));
#if SHENMUE_IS_S1
    work->pathNodeIndex = ((uint8_t)(arguments[6]));
    if (work->pathNodeIndex >= work->pathNodeCount)
        work->pathNodeIndex = 0;
#else
    work->pathNodeIndex = 0;
#endif
    work->pathEdgeIndex = work->pathNodes[work->pathNodeIndex].nextIndex;
    work->flags = 0;
    work->initFlags = ((uint8_t)(arguments[5]));
    work->speed = work->motionParameters->moveSpeed;
    yaw = CHAR_GetLocalYaw(character);
    work->velocity.x = -CalculateFixedSine(yaw) * work->speed;
    work->velocity.z = -CalculateFixedCosine(yaw) * work->speed;
    if (!(arguments[5] & 1))
        PATW_RequestMotion(character, work, 0);
}
#endif

#if SHENMUE_IS_S1
int32_t PATW_HandleCommand(Character *character, const int32_t *arguments) {
    PatrolControl *work;
    const int32_t *value;
    const int32_t *command;
#if MATCHING
    volatile int32_t target;
#endif
    work = ((PatrolControl *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_PATW))));
    if (!work) {
#if MATCHING
        target = arguments[0];
#endif
        return 255;
    }
    command = &arguments[1];
    work->result = 0;
    value = &arguments[2];
    switch (*command) {
    case 0:
        PATW_Initialize(character, work, arguments);
        break;
    case 1:
#if MATCHING
        if (work->state == ENUM_VALUE(PatrolState, Count)) {
        }
#endif
        PATW_Callback(character, work);
        break;
    case 2:
        work->result = ((uint8_t)(work->state));
        if (work->state == ENUM_VALUE(PatrolState, ResolveTransition) && work->pendingState == ENUM_VALUE(PatrolState, Linger))
            work->result = 1;
        break;
    case 3:
        if (*value)
            work->flags |= PF_AllowNearReposition;
        else
            work->flags &= ~PF_AllowNearReposition;
        return 0;
    case 4:
        if (*value) {
            work->flags |= PF_RejoinOnObstruction;
        } else {
            work->flags &= ~PF_RejoinOnObstruction;
            work->flags &= ~PF_RejoinLock;
        }
        return 0;
    case 5:
        return ((int8_t)(work->recordedPointCount)) - ((int8_t)(work->recordedPointCursor));
    }
    return ((int8_t)(work->result));
}
#endif

#if SHENMUE_IS_S1
void Script_patrolUtils(ScenarioContext *context, void *parameters) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(parameters)));
    if (character)
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(PATW_HandleCommand(character, ((const int32_t *)(parameters))))));
}
#endif

#if SHENMUE_IS_S1
bool PATW_Allocate(Character *character) {
    PatrolControl *const work = ((PatrolControl *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_PATW), sizeof(PatrolControl), PATW_Callback)));
    if (!work) {
        MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return false;
    }
    CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_PATW), 0);
    work->state = ENUM_VALUE(PatrolState, Count);
    return true;
}
#endif

#endif
