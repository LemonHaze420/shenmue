#include "shenmue_dc.h"
#include "s1/line_walk_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/collision_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

void LNWK_Callback(Character *character, void *payload) {
    Vector3 position;
    LineWalkControl *const work = ((LineWalkControl *)(payload));
    if (!work->state) {
        LNWK_PromoteCharacter(character);
        return;
    }
    if (!(work->flags & 4U))
#if SHENMUE_IS_S1
        CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_LNWK), 0);
#else
        CHAR_SetComponentActive(character, COMPONENT_LNWK, 0);
#endif

    CHAR_GetLocalPosition(character, &position);
    work->position.x = position.x;
    work->position.y = position.z;
    LNWK_UpdateState(character, work);
    LNWK_UpdateMotion(character, work);
    if (work->flags & 0x80U) {
        CHAR_GetLocalPosition(character, &position);
        position.y = MapProbe_UpdateIntersectionStateAtPoint(&position);
        CHAR_SetLocalPosition(character, &position);
    }
}

int32_t LNWK_Heading(const Vector2 *from, const Vector2 *to) {
    return ArcTan2Fixed(-(to->x - from->x), -(to->y - from->y));
}

float LNWK_Distance(const Vector2 *first, const Vector2 *second) {
    const float x = first->x - second->x;
    const float z = first->y - second->y;
    return SHEN_SQRT(SHEN_FMA(x, x, z * z));
}

bool LNWK_EnterCorner(Character *character, LineWalkControl *work) {
    float radius;
    float distance;
    const uint16_t type = ((uint16_t)(LNWK_GetPathNode(work, work->segmentIndex + 1)->type));
    if (type != 0 && type != 3 && type != 5) {
        LNWK_PromoteCharacter(character);
        LNWK_GetPathNode(work, work->segmentIndex + 1);
    }
    radius = LNWK_GetPathNode(work, work->segmentIndex)->radius;
    distance = work->motion.x > radius ? work->motion.x : LNWK_GetPathNode(work, work->segmentIndex)->radius;
    return distance > LNWK_Distance(&work->position, &work->constraint.end);
}

bool LNWK_AdvanceCorner(Character *character, LineWalkControl *work) {
    const LineWalkPathNode *next;
    Vector2 point;
    float remaining;
    if (!(work->constraint.radius > 0.0f))
        return true;
    next = LNWK_GetPathNode(work, work->segmentIndex + 1);
    point.x = next->x;
    point.y = next->z;
    remaining = LNWK_Distance(&work->position, &point);
    return LNWK_Distance(&point, &work->constraint.end) + work->motion.x > remaining;
}

void LNWK_SetupNextSegment(Character *character, LineWalkControl *work) {
    LineWalkPathNode *start;
    const uint16_t type = ((uint16_t)(LNWK_GetPathNode(work, work->segmentIndex)->type));
    if (type == 5) {
        work->state = 3;
    } else {
        if (type != 0) {
            LNWK_PromoteCharacter(character);
            LNWK_GetPathNode(work, work->segmentIndex + 1);
        }
        work->state = 1;
    }
    work->command = ((uint16_t)(LNWK_GetPathNode(work, work->segmentIndex)->command));
    start = LNWK_GetPathNode(work, work->segmentIndex);
    work->constraint.start.x = start->x;
    work->constraint.start.y = start->z;
    ++work->segmentIndex;
    start = LNWK_GetPathNode(work, work->segmentIndex);
    work->constraint.end.x = start->x;
    work->constraint.end.y = start->z;
    work->yawTarget = LNWK_Heading(&work->constraint.start, &work->constraint.end);
}

bool LNWK_Allocate(Character *character) {
    LineWalkControl *const work =
        ((LineWalkControl *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_LNWK), sizeof(LineWalkControl), LNWK_Callback)));
    if (!work) {
        LNWK_PromoteCharacter(character);
        return false;
    }
#if SHENMUE_IS_S1
    CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_LNWK), 0);
#else
    CHAR_SetComponentActive(character, COMPONENT_LNWK, 0);
#endif
    work->state = 0;
    return true;
}

void LNWK_InitializeCorner(Character *character, LineWalkControl *work) {
    Vector4 corner;
    float radius;
    const LineWalkPathNode *const current = LNWK_GetPathNode(work, work->segmentIndex);
    const LineWalkPathNode *const next = LNWK_GetPathNode(work, work->segmentIndex + 1);
    corner.x = current->x;
    corner.y = current->z;
    corner.z = next->x;
    corner.w = next->z;
    radius = LNWK_Distance(&work->position, ((const Vector2 *)(&corner)));
    LNWK_InitializeCircle(&work->constraint, &corner, radius);
}

void LNWK_UpdateState(Character *character, LineWalkControl *work) {
    bool corner;
    bool (*ready)(Character *, LineWalkControl *);
    work->command = 0;
    corner = false;
    switch (work->state) {
    case 1:
    case 3:
        ready = LNWK_EnterCorner;
        corner = true;
        break;
    case 2:
    case 4:
        ready = LNWK_AdvanceCorner;
        break;
    case 5:
        work->command = -1;
        return;
    default:
        LNWK_PromoteCharacter(character);
        work->state = 5;
        return;
    }
    if (!ready(character, work))
        return;
    if (!(work->flags & 8U) && work->segmentIndex + 1 >= work->segmentCount) {
        work->state = 5;
        work->command = -1;
    } else if (corner) {
        work->state = work->state == 1 ? 2 : 4;
        LNWK_InitializeCorner(character, work);
    } else {
        LNWK_SetupNextSegment(character, work);
    }
}

void LNWK_UpdateLinearHeading(Character *character, LineWalkControl *work) {
    work->yawTarget = LNWK_Heading(&work->position, &work->constraint.end);
    LNWK_ApplyMotion(character, work, work->yawTarget, work->motion.x);
}

void LNWK_UpdateMotion(Character *character, LineWalkControl *work) {
    switch (work->state) {
    case 1:
        LNWK_UpdateLinearHeading(character, work);
        break;
    case 2: {
        Vector2 point;
        const LineWalkPathNode *const next = LNWK_GetPathNode(work, work->segmentIndex + 1);
        point.x = next->x;
        point.y = next->z;
        LNWK_ApplyMotion(character, work, LNWK_CircleHeading(&work->constraint, &work->position, &point), work->motion.x);
        break;
    }
    case 3:
        LNWK_UpdateLinearObstacles(character, work);
        break;
    case 4:
        LNWK_UpdateCircularObstacles(character, work);
        break;
    case 5:
        break;
    default:
        LNWK_PromoteCharacter(character);
        work->state = 5;
        break;
    }
}

#endif
