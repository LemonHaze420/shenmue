#include "shenmue_dc.h"
#define ENUM_VALUE(type, name) name

#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/mobj_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/fork_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/task/came_dc.h"
#include "platform/dc/runtime_arithmetic_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>
#include "s1/task/ctrl_dc.h"

uint32_t BeginMnrBRectangle(MobjCycle *cycle, int32_t angle);
uint32_t InitializeMnrBRectangle(MobjCycle *cycle, const uint32_t *target, float snapDistance)
    ;
uint32_t TickMnrBRectangle(MobjCycle *cycle, int32_t active, float radius)
    ;
uint32_t GetMnrBQueuePosition(Vector3 *first, Vector3 *second, MnrBReservation *reservation, float radius)
    ;
uint32_t TickMnrBQueue(MobjCycle *cycle, int32_t active, int32_t time);

uint32_t BeginMnrBRectangle(MobjCycle *cycle, int32_t angle) {
    int32_t animation;
    int32_t residual;
    int32_t sign = 1;
    const bool mirrored = angle >= 0x8000;
    const int32_t *motionTokens;
    if (mirrored) {
        angle = ((uint16_t)(0U - ((uint32_t)(angle))));
        sign = -1;
    }
    if (angle < 0x8e3) {
        if (cycle->motion)
            cycle->motion->pendingTurnYaw = ((uint16_t)(((uint32_t)(angle)) * ((uint32_t)(sign))));
        return 0;
    }
    motionTokens = ((const int32_t *)(cycle->moveConfig + 1));

    if (angle < 0x3000) {
        animation = motionTokens[4];
        residual = angle - 0x2000;
    } else if (angle < 0x5000) {
        animation = motionTokens[5];
        residual = angle - 0x4000;
    } else if (angle < 0x7000) {
        animation = motionTokens[6];
        residual = angle - 0x6000;
    } else {
        animation = motionTokens[7];
        residual = angle - 0x8000;
    }
    if (cycle->motion) {
        if (mirrored) {
            cycle->motion->motionFlags |= 0x80U;
            cycle->motion->trackedNodeIndex = 7;
        } else {
            cycle->motion->trackedNodeIndex = 6;
        }
        cycle->motion->blendMode = 1;
        cycle->motion->blendFrameCount = 8;
        cycle->motion->pendingTurnYaw = ((uint16_t)(((uint32_t)(residual)) * ((uint32_t)(sign))));
        MOTI_SetPlaybackRate(cycle->motion, cycle->motionRate);
        MOTI_SetPendingAnimation(cycle->motion, ((uint16_t)(animation)));
    }
    cycle->activeAnimationId = animation;
    return 1;
}

uint32_t TickMnrBRectangle(MobjCycle *cycle, int32_t active, float radius) {
    if (cycle->motion) {
        const int32_t *const motionTokens = ((const int32_t *)(cycle->moveConfig + 1));
        cycle->animMoveSpeedScale = CalculateCycleMotionSpeed(cycle->motion, ((uint16_t)(motionTokens[1])));
        if (cycle->animMoveSpeedScale == 0.0f)
            cycle->animMoveSpeedScale = kCycleBaseMoveScale;
    } else {
        cycle->animMoveSpeedScale = kCycleBaseMoveScale;
    }
    switch (cycle->u11.mnrBApproach.phase) {
    case 0:
        if (cycle->motion && (!MOTI_IsAnimationComplete(cycle->motion) || (cycle->motion->motionFlags & 0x10000U)))
            return 1;
        if (cycle->object)
            CHAR_GetPosition(cycle->object, &cycle->position);
        cycle->desiredPathYaw = cycle->u11.mnrBApproach.heading;
        cycle->u11.mnrBApproach.phase = 1;
        BeginPositionApproach(cycle, nullptr, cycle->u11.mnrBApproach.snapDistance);
        if (cycle->motion) {
            cycle->motion->blendMode = 1;
            cycle->motion->blendFrameCount = 8;
            cycle->motion->pendingTurnYaw = 0;
            MOTI_SetPlaybackRate(cycle->motion, cycle->motionRate);
            cycle->motion->trackedNodeIndex = 10;
            MOTI_SetPendingAnimation(cycle->motion, ((uint16_t)(cycle->activeAnimationId)));
        }
        return 1;
    case 1:
        if (IsMnrBMovementClear(cycle, radius)) {
            uint32_t moving;
            const int32_t targetYaw = cycle->u2.targetYaw;
            cycle->u2.targetYaw = cycle->desiredPathYaw;
            moving = TickPositionApproach(cycle);
            cycle->u2.targetYaw = targetYaw;
            if (!moving) {
                const uint16_t angle = ((uint16_t)(((uint32_t)(targetYaw)) - ((uint32_t)(((int16_t)(cycle->desiredPathYaw))))));
                if (BeginMnrBRectangle(cycle, angle)) {
                    cycle->u11.mnrBApproach.phase = 2;
                    return 1;
                }
                cycle->u11.mnrBApproach.phase = 0;
                cycle->desiredPathYaw = cycle->u2.targetYaw;
                return 0;
            }
            if (cycle->motion && MOTI_IsAnimationComplete(cycle->motion) && !(cycle->motion->motionFlags & 0x10000U)) {
                const int32_t *motionTokens;
                cycle->motion->blendMode = 1;
                cycle->motion->blendFrameCount = 5;
                cycle->motion->pendingTurnYaw = 0;
                MOTI_SetPlaybackRate(cycle->motion, cycle->motionRate);
                cycle->motion->trackedNodeIndex = 10;
                motionTokens = ((const int32_t *)(cycle->moveConfig + 1));
                MOTI_SetPendingAnimation(cycle->motion, ((uint16_t)(motionTokens[1])));
            }
            {
const int32_t *const motionTokens = ((const int32_t *)(cycle->moveConfig + 1));
            cycle->activeAnimationId = motionTokens[1];
        
}
} else {
            cycle->u11.mnrBApproach.phase = 3;
            if (cycle->motion) {
                cycle->motion->blendMode = 1;
                cycle->motion->blendFrameCount = 5;
                cycle->motion->pendingTurnYaw = 0;
                MOTI_SetPlaybackRate(cycle->motion, cycle->motionRate);
                cycle->motion->trackedNodeIndex = 10;
                MOTI_SetPendingAnimation(cycle->motion, ((uint16_t)(cycle->moveConfig->initialAnimationId)));
            }
            cycle->activeAnimationId = cycle->moveConfig->initialAnimationId;
        }
        return 1;
    case 2:
        if (cycle->motion && (!MOTI_IsAnimationComplete(cycle->motion) || (cycle->motion->motionFlags & 0x10000U)))
            return 1;
        cycle->desiredPathYaw = cycle->u2.targetYaw;
        if (cycle->object) {
            CHAR_GetPosition(cycle->object, &cycle->position);
            CHAR_SetWorldYaw(cycle->object, cycle->desiredPathYaw);
        }
        return 0;
    case 3:
        if (IsMnrBMovementClear(cycle, radius)) {
            const int32_t yaw = cycle->desiredPathYaw;
            Vector3 position;
    position = cycle->position;
            {
const uint32_t result = InitializeMnrBRectangle(cycle, nullptr, cycle->u11.mnrBApproach.snapDistance);
            cycle->desiredPathYaw = yaw;
            cycle->position.x = position.x;
            cycle->position.y = position.y;
            cycle->position.z = position.z;
            cycle->u11.mnrBApproach.phase = 1;
            return result;
        
}
}
        return 1;
    default:
        return 0;
    }
}

#if SHENMUE_IS_DEMO
float CYCLE_ReturnZero_0() {
    return 0.0f;
}
#endif

uint32_t TickMnrBQueue(MobjCycle *cycle, int32_t active, int32_t time) {
    const MnrBLineDefinition *const line = cycle->u6.mnrBEntry->line;
    MnrBReservation *node;
    if (((uint32_t)(time)) < line->beginTime || ((uint32_t)(time)) > line->endTime)
        cycle->u7.mnrBCommandStatus = 0x10104;
    switch (((uint16_t)(cycle->u7.mnrBCommandStatus))) {
    case 0x101: {
        bool expired = cycle->u11.mnrBApproach.phase == 3;
        if (!expired) {
            MnrBReservation *node;
            for (node = cycle->u6.mnrBEntry->reservations; node; node = node->next) {
                if (node->cycle == cycle) {
                    expired = ((int32_t)(node->u1.deadline)) <= time;
                    break;
                }
            }
        }
        if (expired) {
            cycle->u7.mnrBCommandStatus = 0x10104;
        } else if (!TickMnrBRectangle(cycle, active, cycle->u6.mnrBEntry->line->u.parameters.radius)) {
            int32_t animation;
            if (cycle->object)
                MOTM_SetBudgeted(cycle->object, 1);
            animation = cycle->u8.mnrBCommand[7] ? ((int32_t)(cycle->u8.mnrBCommand[7])) : cycle->moveConfig->initialAnimationId;
            if (cycle->motion)
                MOTI_SetPendingAnimation(cycle->motion, ((uint16_t)(animation)));
            cycle->activeAnimationId = animation;
            cycle->u7.mnrBCommandStatus = 0x10102;
        }
        break;
    }
    case 0x102:
        if (cycle->mnrBIndex) {
            int32_t animation;
            if (cycle->object)
                MOTM_SetBudgeted(cycle->object, 1);
            animation = cycle->u8.mnrBCommand[8] ? ((int32_t)(cycle->u8.mnrBCommand[8])) : cycle->moveConfig->initialAnimationId;
            if (cycle->motion)
                MOTI_SetPendingAnimation(cycle->motion, ((uint16_t)(animation)));
            cycle->activeAnimationId = animation;
            cycle->mnrBIndex = 0;
            cycle->u7.mnrBCommandStatus = 0x10103;
        } else {
            MnrBReservation *node;
            bool expired = false;
            int32_t animation;
            for (node = cycle->u6.mnrBEntry->reservations; node; node = node->next) {
                if (node->cycle == cycle) {
                    expired = ((int32_t)(node->u1.deadline)) <= time;
                    break;
                }
            }
            if (expired) {
                cycle->u7.mnrBCommandStatus = 0x10104;
                break;
            }
            if (cycle->motion && (!MOTI_IsAnimationComplete(cycle->motion) || (cycle->motion->motionFlags & 0x10000U)))
                break;
            animation = cycle->u8.mnrBCommand[7] ? ((int32_t)(cycle->u8.mnrBCommand[7])) : cycle->moveConfig->initialAnimationId;
            if (cycle->motion) {
                if (cycle->object)
                    MOTM_SetBudgeted(cycle->object, 1);
                cycle->motion->blendMode = 1;
                cycle->motion->blendFrameCount = 8;
                cycle->motion->pendingTurnYaw = 0;
                MOTI_SetPlaybackRate(cycle->motion, cycle->motionRate);
                cycle->motion->trackedNodeIndex = 10;
                MOTI_SetPendingAnimation(cycle->motion, ((uint16_t)(animation)));
            }
            cycle->activeAnimationId = animation;
        }
        break;
    case 0x103:
        if (!cycle->motion || (MOTI_IsAnimationComplete(cycle->motion) && !(cycle->motion->motionFlags & 0x10000U)))
            cycle->u7.mnrBCommandStatus = 0x10104;
        break;
    default:
        break;
    }
    if (((uint16_t)(cycle->u7.mnrBCommandStatus)) != 0x104)
        return 0;
    for (node = cycle->u6.mnrBEntry->reservations; node; node = node->next) {
        if (node->cycle == cycle) {
            RemoveMnrBReservation(cycle->u6.mnrBEntry, node);
            break;
        }
    }
    return 1;
}

uint32_t GetMnrBQueuePosition(Vector3 *first, Vector3 *second, MnrBReservation *reservation, float radius) {
    int32_t sineYaw;
    float sine;
    int32_t cosineYaw;
    float cosine;
    volatile float two;
    float factor;
    float twiceCosine;
    float twiceSine;
    float diameter;
    Vector3 left;
    uint32_t leftValid;
    Vector3 right;
    uint32_t rightValid;
    if (radius > CalculatePlanarMagnitude(second->x - first->x, second->z - first->z))
        return 0;
    if (!reservation)
        return 1;
    if ((first->x - reservation->u.seatPosition.x) * (second->x - reservation->u.seatPosition.x) > 0.0f ||
        (first->z - reservation->u.seatPosition.z) * (second->z - reservation->u.seatPosition.z) > 0.0f)
        return GetMnrBQueuePosition(first, second, reservation->next, radius);
    sineYaw = Shenmue_Atan2Fixed(first->x - second->x, first->z - second->z);
    sine = radius * CalculateFixedSine(sineYaw);
    cosineYaw = Shenmue_Atan2Fixed(first->x - second->x, first->z - second->z);
    cosine = radius * CalculateFixedCosine(cosineYaw);
    two = 2.0f;
    factor = two;
    twiceCosine = cosine * factor;
    twiceSine = sine * factor;
    diameter = radius * factor;

    leftValid = 0;
    if (!(diameter > CalculatePlanarMagnitude(first->x - reservation->u.seatPosition.x, first->z - reservation->u.seatPosition.z))) {
        left.x = reservation->u.seatPosition.x - twiceSine;
        left.z = reservation->u.seatPosition.z - twiceCosine;
        leftValid = GetMnrBQueuePosition(first, &left, reservation->next, radius);
    }

    rightValid = 0;
    if (!(diameter > CalculatePlanarMagnitude(reservation->u.seatPosition.x - second->x, reservation->u.seatPosition.z - second->z))) {
        right.x = reservation->u.seatPosition.x + twiceSine;
        right.z = reservation->u.seatPosition.z + twiceCosine;
        rightValid = GetMnrBQueuePosition(&right, second, reservation->next, radius);
    }
    if (leftValid && !rightValid) {
        memcpy(second, &left, sizeof(left));
    } else if (!leftValid && rightValid) {
        memcpy(first, &right, sizeof(right));
    } else if (leftValid && rightValid) {
        const float leftLength = CalculatePlanarMagnitude(first->x - left.x, first->z - left.z);
        const float rightLength = CalculatePlanarMagnitude(right.x - second->x, right.z - second->z);
        if (leftLength > rightLength)
            memcpy(second, &left, sizeof(left));
        else
            memcpy(first, &right, sizeof(right));
    } else {
        return 0;
    }
    return 1;
}

int32_t IsMnrBMovementClear(MobjCycle *cycle, float radius) {
    Vector3 first;
    Vector3 second;
    volatile float verticalDifference;
    int32_t yaw;
    MobjEntry *sim;
    volatile float unit;
    float scale;
    float x;
    float z;
    float threshold;
    bool clear;
    Vector3 probe;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    MobjEntry *promote;
    CHAR_GetPosition(control->ryo, &probe);
    first = cycle->position;

    second.x = cycle->pathDirection.x - first.x;
    verticalDifference = cycle->pathDirection.y - first.y;
    second.y = cycle->pathDirection.y;
    second.z = cycle->pathDirection.z - first.z;
    yaw = cycle->desiredPathYaw;
    sim = g_SimSetHead;
    promote = g_PromoteList;
    unit = 1.0f;
    scale = unit;
    x = (scale * (second.x - CalculateFixedSine(yaw))) * 0.5f;
    second.x = first.x + x;
    z = (scale * (second.z - CalculateFixedCosine(yaw))) * 0.5f;
    second.z = first.z + z;
    threshold = 0.0001f;
    if (!(x * x > threshold) || !(z * z > threshold))
        return 1;
    clear = true;
    for (;;) {
        const int32_t result = ClassifySegmentRadius(&first, &second, &probe, radius);
        if (result == 1 || result == 3)
            clear = false;
        while (sim && sim->cycle == cycle)
            sim = sim->nextDormantProgram;
        if (sim) {
            probe = sim->cycle->position;
            sim = sim->nextDormantProgram;
            if (clear)
                continue;
        }
        break;
    }
    if (clear && promote) {
        sim = promote;
        do {
            int32_t result;
            while (sim && sim->cycle == cycle)
                sim = sim->nextDormantProgram;
            if (sim) {
                probe = sim->cycle->position;
                sim = sim->nextDormantProgram;
            }
            result = ClassifySegmentRadius(&first, &second, &probe, radius);
            if (result == 1 || result == 3)
                clear = false;
        } while (clear && sim);
    }
    return clear;
}

McirChairGroup *FindNearbyChairGroup(const Vector3 *position, const McirChairTable *table, int32_t requireFree, int32_t nearest);
McirChairPosition *FindFreeChairPosition(const Vector3 *position, McirChairGroup *group, int32_t nearest);
uint32_t ChairGroupHasFreePosition(const McirChairGroup *group);
McirChairRow *FindOccupiedChairRow(uint32_t identifier, const McirChairTable *table) ;
McirChairPosition *FindOccupiedChairPosition(uint32_t identifier, const McirChairTable *table)
    ;
uint32_t GetChairTransitionAnimation(MobjCycle *cycle);
uint32_t BeginChairVisit(MobjCycle *cycle, const uint32_t *command);
uint32_t TickChairVisit(MobjCycle *cycle, const Vector3 *player, int32_t time, int32_t active, int32_t flags);

uint32_t ChairGroupHasFreePosition(const McirChairGroup *group) {
    int32_t row;
    int32_t index;
    for (row = 0; row < group->count; ++row)
        for (index = 0; index < group->rows[row].count; ++index)
            if (!(group->rows[row].positions[index].occupant))
                return 1;
    return 0;
}

McirChairGroup *FindNearbyChairGroup(const Vector3 *position, const McirChairTable *table, int32_t requireFree, int32_t nearest) {
    int32_t index;
    McirChairGroup *selected = nullptr;
    float selectedDistance = 0.0f;
    for (index = 0; index < table->count; ++index) {
        float distance;
        McirChairGroup *const group = table->groups + index;
        distance = CalculateCyclePointDistance(position, &group->position);
        if (distance > 20.0f || (selected && !(selectedDistance > distance)))
            continue;
        if (requireFree && !ChairGroupHasFreePosition(group))
            continue;
        selected = group;
        selectedDistance = distance;
        if (!nearest)
            break;
    }
    return selected;
}

McirChairPosition *FindFreeChairPosition(const Vector3 *position, McirChairGroup *group, int32_t nearest) {
    int32_t row;
    McirChairPosition *selected = nullptr;
    float selectedDistance = 0.0f;
    for (row = 0; row < group->count; ++row) {
        int32_t index;
        for (index = 0; index < group->rows[row].count; ++index) {
            float distance;
            McirChairPosition *const candidate = group->rows[row].positions + index;
            distance = CalculateCyclePointDistance(position, &candidate->position);
            if (selected && !(selectedDistance > distance))
                continue;
            if ((candidate->occupant))
                continue;
            selected = candidate;
            selectedDistance = distance;
            if (!nearest)
                return selected;
        }
    }
    return selected;
}

McirChairRow *FindOccupiedChairRow(uint32_t identifier, const McirChairTable *table) {
    int32_t group;
    int32_t row;
    int32_t index;
    for (group = 0; group < table->count; ++group)
        for (row = 0; row < table->groups[group].count; ++row)
            for (index = 0; index < table->groups[group].rows[row].count; ++index)
                if ((table->groups[group].rows[row].positions[index].occupant) == identifier)
                    return table->groups[group].rows + row;
    return nullptr;
}

McirChairPosition *FindOccupiedChairPosition(uint32_t identifier, const McirChairTable *table) {
    int32_t group;
    int32_t row;
    int32_t index;
    for (group = 0; group < table->count; ++group)
        for (row = 0; row < table->groups[group].count; ++row)
            for (index = 0; index < table->groups[group].rows[row].count; ++index)
                if ((table->groups[group].rows[row].positions[index].occupant) == identifier)
                    return table->groups[group].rows[row].positions + index;
    return nullptr;
}

uint32_t GetChairTransitionAnimation(MobjCycle *cycle) {
    float x;
    volatile float y;
    float z;
    uint16_t yaw;
    int32_t cycleClass;
    uint32_t rowIdentifier;
    int32_t targetYaw;
    McirChairRow *const row = FindOccupiedChairRow((cycle->moveConfig->identifier), g_mcirChairTable);
    const McirChairPosition *const seat = FindOccupiedChairPosition((cycle->moveConfig->identifier), g_mcirChairTable);
    x = seat->approach[seat->approachCount - 1].x - seat->approach[seat->approachCount - 2].x;
    y = seat->approach[seat->approachCount - 1].y - seat->approach[seat->approachCount - 2].y;
    z = seat->approach[seat->approachCount - 1].z - seat->approach[seat->approachCount - 2].z;
    yaw = Shenmue_Atan2DirectFixed(x, z);
    cycleClass = cycle->moveConfig->cycleClass;
    rowIdentifier = row->identifier;
    targetYaw = cycle->u12.chairYaw;
    (void)yaw;
    (void)cycleClass;
    (void)rowIdentifier;
    (void)targetYaw;
    return 0x2d6;
}

uint32_t BeginChairVisit(MobjCycle *cycle, const uint32_t *command) {
    cycle->u13.chairVisit.command = command;
    cycle->retainedb4 = 0;
    cycle->u13.chairVisit.phase = ENUM_VALUE(ChairVisitPhase, Start);
    cycle->u13.chairVisit.deadline = command[2];
    return FindNearbyChairGroup(&cycle->position, g_mcirChairTable, 0, 1) != nullptr;
}

uint32_t TickChairVisit(MobjCycle *cycle, const Vector3 *player, int32_t time, int32_t active, int32_t flags) {
    const uint32_t *const command = cycle->u13.chairVisit.command;
    ChairVisitPhase phase;
    switch (cycle->retainedb4) {
    case 1:
        if (active ? TickLivePath(cycle, player, flags) : TickTimedPath(cycle, time))
            return 1;
        break;
    case 2:
        if (active && !MOTI_IsAnimationComplete(cycle->motion))
            return 1;
        break;
    case 7:
        if (!(time > ((int32_t)(cycle->retained7c))))
            return 1;
        break;
    case 25:
        if (cycle->activeCommand[5] && active && cycle->secondaryMotionId && !MOTI_GetSecondaryAnimationEndFlag(cycle->motion))
            return 1;
        break;
    default:
        break;
    }
    switch (cycle->u13.chairVisit.phase) {
    case ENUM_VALUE(ChairVisitPhase, Start):
        phase = ENUM_VALUE(ChairVisitPhase, Approach);
        break;
    case ENUM_VALUE(ChairVisitPhase, Approach):
        phase = ENUM_VALUE(ChairVisitPhase, Sit);
        break;
    case ENUM_VALUE(ChairVisitPhase, Sit): {
        McirIdleSequenceSet *set;
        const uint32_t now = ((uint32_t)(GetCurrentTimeAndRefresh()));
        const McirChairPosition *seat;
        cycle->u13.chairVisit.deadline += now;
        set = &(kMcirIdleSets[command[1]]);
        cycle->u13.chairVisit.sequenceIndex = SignedModulo(((int32_t)(RandomInt())), set->count);
        cycle->u13.chairVisit.commandIndex = 0;
        seat = FindOccupiedChairPosition((cycle->moveConfig->identifier), g_mcirChairTable);
        memcpy(&cycle->position, &seat->position, sizeof(cycle->position));
        phase = ENUM_VALUE(ChairVisitPhase, Idle);
        break;
    }
    case ENUM_VALUE(ChairVisitPhase, Idle):
        if (time > ((int32_t)(cycle->u13.chairVisit.deadline))) {
            phase = ENUM_VALUE(ChairVisitPhase, Leave);
        } else {
            const McirIdleSequenceSet *set = &(kMcirIdleSets[command[1]]);
            const McirIdleSequence *sequence = &(set->sequences[cycle->u13.chairVisit.sequenceIndex]);
            if (cycle->u13.chairVisit.commandIndex < sequence->count - 1) {
                ++cycle->u13.chairVisit.commandIndex;
            } else {
                cycle->u13.chairVisit.sequenceIndex = SignedModulo(((int32_t)(RandomInt())), set->count);
                cycle->u13.chairVisit.commandIndex = 0;
            }
            phase = ENUM_VALUE(ChairVisitPhase, Idle);
        }
        break;
    case ENUM_VALUE(ChairVisitPhase, Leave):
        phase = ENUM_VALUE(ChairVisitPhase, Return);
        break;
    case ENUM_VALUE(ChairVisitPhase, Return):
        return 0;
    case ENUM_VALUE(ChairVisitPhase, FindExit):
        phase = ENUM_VALUE(ChairVisitPhase, Exit);
        break;
    case ENUM_VALUE(ChairVisitPhase, Exit):
        return 0;
    default:
        for (;;) {
        }
    }
    cycle->u13.chairVisit.phase = phase;
    switch (phase) {
    case ENUM_VALUE(ChairVisitPhase, Approach): {
        int32_t rig;
        Vector3 root;
        uint32_t animation;
        uint32_t yaw;
        McirChairGroup *group;
        McirChairPosition *seat;
        McirChairPosition *occupied;
        const int32_t *motionTokens;
        while ((occupied = FindOccupiedChairPosition(cycle->moveConfig->identifier, g_mcirChairTable)) != nullptr)
            occupied->occupant = 0;
        group = FindNearbyChairGroup(&cycle->position, g_mcirChairTable, 1, 1);
        if (!group) {
            cycle->retainedb4 = 0;
            cycle->u13.chairVisit.phase = ENUM_VALUE(ChairVisitPhase, FindExit);
            return 1;
        }
        seat = FindFreeChairPosition(&cycle->position, group, 0);
        if (!seat) {
            cycle->retainedb4 = 0;
            cycle->u13.chairVisit.phase = ENUM_VALUE(ChairVisitPhase, FindExit);
            return 1;
        }
        seat->occupant = cycle->moveConfig->identifier;
        cycle->u12.chairYaw = seat->yaw;
        cycle->retainedb4 = 1;
        motionTokens = ((const int32_t *)(cycle->moveConfig + 1));
        {
uint32_t path[5] = {0};
    path[0] = 1;
    path[1] = ((uint32_t)(motionTokens[1]));
    path[2] = ((uint32_t)(seat->approachCount));
    path[3] = ((uint32_t)(seat->approach));
    path[4] = 0x3f800000U;
        rig = cycle->motion->basePoseTemplateIndex;

        animation = GetChairTransitionAnimation(cycle);
        MOTN_ReadRootPositionAtEnd(((uint16_t)(animation)), rig, &root);
        yaw = ((uint32_t)(cycle->u12.chairYaw)) + 0x8000U;
        RotateAroundYAndTransformWorldCoords(&root, seat->approach + seat->approachCount - 1, &seat->position, yaw);
        BeginTimedPath(cycle, path, active);
        return 1;
    
}
}
    case ENUM_VALUE(ChairVisitPhase, Sit): {
        uint32_t animation;
        cycle->u2.targetYaw = cycle->u12.chairYaw;
        cycle->desiredPathYaw = cycle->u12.chairYaw;
        cycle->retainedb4 = 2;
        animation = GetChairTransitionAnimation(cycle);
        BeginActiveAnimation(cycle, ((int32_t)(animation)));
        return 1;
    }
    case ENUM_VALUE(ChairVisitPhase, Idle): {
        const McirIdleSequenceSet *set = &(kMcirIdleSets[command[1]]);
        const McirIdleCommand *idle = &(set->sequences[cycle->u13.chairVisit.sequenceIndex].commands[cycle->u13.chairVisit.commandIndex]);
        cycle->retainedb4 = idle->words[0];
        switch (idle->words[0]) {
        case 2:
            BeginActiveAnimation(cycle, ((int32_t)(idle->words[1])));
            break;
        case 7:
            cycle->retained7c = ((uint32_t)(time)) + idle->words[1];
            break;
        case 25:
            ApplySecondaryMotionCommand(cycle, idle->words);
            break;
        default:
            break;
        }
        return 1;
    }
    case ENUM_VALUE(ChairVisitPhase, Leave): {
        cycle->retainedb4 = 25;
        ApplySecondaryMotionCommand(cycle, kMcirLeaveCommand.words);
        return 1;
    }
    case ENUM_VALUE(ChairVisitPhase, Return): {
        McirChairPosition *const seat = FindOccupiedChairPosition((cycle->moveConfig->identifier), g_mcirChairTable);
        const int32_t *motionTokens;
        if (!seat)
            return 0;
        (seat->occupant) = 0;
        cycle->retainedb4 = 1;
        motionTokens = ((const int32_t *)(cycle->moveConfig + 1));
        {
uint32_t path[5] = {0};
    path[0] = 1;
    path[1] = ((uint32_t)(motionTokens[1]));
    path[2] = ((uint32_t)(seat->returnCount));
    path[3] = ((uint32_t)(seat->returnPath));
    path[4] = 0x3f800000U;
        BeginTimedPath(cycle, path, active);
        return 1;
    
}
}
    case ENUM_VALUE(ChairVisitPhase, Exit): {
        const McirChairGroup *const group = FindNearbyChairGroup(&cycle->position, g_mcirChairTable, 0, 1);
        const int32_t *motionTokens;
        if (!group)
            return 0;
        cycle->retainedb4 = 1;
        motionTokens = ((const int32_t *)(cycle->moveConfig + 1));
        {
uint32_t path[5] = {0};
    path[0] = 1;
    path[1] = ((uint32_t)(motionTokens[1]));
    path[2] = ((uint32_t)(group->u.fallback.count));
    path[3] = ((uint32_t)(group->u.fallback.points));
    path[4] = 0x3f800000U;
        BeginTimedPath(cycle, path, active);
        return 1;
    
}
}
    default:
        return 1;
    }
}

McirChairTable *g_mcirChairTable = nullptr;

MnrBFileHeader *g_mnrBFile = nullptr;
MnrBRuntimeEntry *g_mnrBEntries = nullptr;
MnrBReservation *g_mnrBReservations = nullptr;
CyclePlayerProgram g_playerCycleProgram = {
    {0, SHEN_NAME4('A', 'K', 'I', 'R'), SHEN_NAME4('P', 'R', 'G', '0'), 0, {0x12, 0, 0, 0, 0, 0, 0x80, 0x3f}, 89, 95},
    {593, 102, 641, 665, 97, 98, 99, 100},
    {"F1999AF001", "F1999AA006", "F1999AF002", "F1999AA007", "F1999AF003", "F1999AA008", "F1999AF001", "F1999AF001"}};
MobjCycle g_playerMnrBCycle = {
    1, 102, 0, SHEN_NAME4('A', 'K', 'I', 'R'), 1, 0, 1.0f, 5,
    {{0}}, {0}, {0}, {{0}}, 0.0f, 0, {{0}},
    0.041666664f, 1.0f, nullptr, 0, 0, nullptr, nullptr, nullptr, 0, {0}, 0,
    &g_playerCycleProgram.header};

MnrBReservation *AllocateMnrBReservation() {
    MnrBReservation *reservation;
    uint32_t index;
    if (!g_mnrBReservations)
        return nullptr;
    reservation = g_mnrBReservations;
    index = 0;
    if (g_cycleArrayCount >= 0) {
        while (reservation->cycle) {
            ++index;
            ++reservation;
            if (g_cycleArrayCount < ((int32_t)(index)))
                break;
        }
    }
    return index == ((uint32_t)(g_cycleArrayCount)) + 1U ? nullptr : reservation;
}

void RemoveMnrBReservation(MnrBRuntimeEntry *owner, MnrBReservation *reservation) {
    if (reservation->previous)
        reservation->previous->next = reservation->next;
    else if (owner)
        owner->reservations = reservation->next;
    if (reservation->next)
        reservation->next->previous = reservation->previous;
    if (owner)
        owner->reservationCount = ((int32_t)(((uint32_t)(owner->reservationCount)) - 1U));
    reservation->previous = nullptr;
    reservation->next = nullptr;
    reservation->cycle = nullptr;
    reservation->u1.retained18 = 0;
}

float GetMnrBRectangleLength(const MnrBLineDefinition *line) {
    const Vector3 *const points = line->primaryPoints;
    return CalculatePlanarMagnitude(points[2].x - points[1].x, points[2].z - points[1].z);
}

float GetMnrBPrimaryLength(const MnrBLineDefinition *line) {
    int32_t index;
    float length = 0.0f;
    for (index = 0; index < line->primaryPointCount / 2; ++index) {
        const Vector3 *const pair = line->primaryPoints + index * 2;
        length += CalculatePlanarMagnitude(pair[1].x - pair[0].x, pair[1].z - pair[0].z);
    }
    return length;
}

float GetMnrBSecondaryLength(const MnrBLineDefinition *line) {
    int32_t index;
    float length = 0.0f;
    for (index = 0; index < line->secondaryPointCount / 2; ++index) {
        const Vector3 *const pair = line->secondaryPoints + index * 2;
        length += CalculatePlanarMagnitude(pair[1].x - pair[0].x, pair[1].z - pair[0].z);
    }
    return length;
}

float GetMnrBPrimaryMetric(const MnrBLineDefinition *line) {
    if (!line)
        return 0.0f;
    if (!line->kind)
        return GetMnrBRectangleLength(line);
    if (line->kind == 1)
        return GetMnrBPrimaryLength(line);
    return 0.0f;
}

float GetMnrBSecondaryMetric(const MnrBLineDefinition *line) {
    if (line && line->kind == 1)
        return GetMnrBSecondaryLength(line);
    return 0.0f;
}

int32_t LoadMnrBScene(const char *directory) {
    if (g_mnrBLoadRequested != 1) {
        g_mnrBFile = nullptr;
        g_mnrBEntries = nullptr;
        g_mnrBReservations = nullptr;
        return 1;
    }
    g_mnrBLoadRequested = 0;
    g_mnrBFile = ((MnrBFileHeader *)(ReadFile(directory, "NARABI.BIN", TASK_MOBJ)));
    if (g_mnrBFile->tag == MNRB_FILE && g_mnrBFile->version == kMnrBFileVersion) {
        const uintptr_t base = ((uintptr_t)(g_mnrBFile));
        uint32_t index;
        if (((uintptr_t)(g_mnrBFile->entries)) < base) {
            uint32_t index;
            g_mnrBFile->entries = ((MnrBDirectoryEntry *)(((uintptr_t)(g_mnrBFile->entries)) + base));
            for (index = 0; index < g_mnrBFile->count; ++index) {
                MnrBDirectoryEntry *entry = &(g_mnrBFile->entries[index]);
                MnrBLineDefinition *line;
                if (entry->line)
                    entry->line = ((MnrBLineDefinition *)(((uintptr_t)(entry->line)) + base));
                line = entry->line;
                if (line->entries)
                    line->entries = ((void *)(((uintptr_t)(line->entries)) + base));
                if (line->primaryPoints)
                    line->primaryPoints = ((Vector3 *)(((uintptr_t)(line->primaryPoints)) + base));
                if (line->secondaryPoints)
                    line->secondaryPoints = ((Vector3 *)(((uintptr_t)(line->secondaryPoints)) + base));
            }
        }
        g_mnrBEntries = ((MnrBRuntimeEntry *)(HLib_AllocHeapMemBlock(g_mnrBFile->count * sizeof(MnrBRuntimeEntry), TASK_MORS)));
        g_mnrBReservations = ((MnrBReservation *)(HLib_AllocHeapMemBlock((((uint32_t)(g_cycleArrayCount)) + 1U) * sizeof(MnrBReservation), TASK_MORS)));
        for (index = 0; index < g_mnrBFile->count; ++index) {
            const MnrBDirectoryEntry *entry = &(g_mnrBFile->entries[index]);
            if (entry->line) {
                MnrBRuntimeEntry *runtime = &(g_mnrBEntries[index]);
                runtime->identifier = entry->identifier;
                runtime->line = entry->line;
                runtime->reservationCount = 0;
                runtime->reservations = nullptr;
                runtime->primaryLength = GetMnrBPrimaryMetric(entry->line);
                runtime->secondaryLength = GetMnrBSecondaryMetric(entry->line);
            }
        }
        { int32_t index = 0;
for (; index <= g_cycleArrayCount; ++index) {
            MnrBReservation *reservation = &(g_mnrBReservations[index]);
            reservation->previous = nullptr;
            reservation->next = nullptr;
            reservation->cycle = nullptr;
            reservation->u1.retained18 = 0;
        }
}
        return 1;
    }
    HLib_FreeTaskDataDefault(((TaskData *)(g_mnrBFile)));
    g_mnrBFile = nullptr;
    return 0;
}

int32_t InitializeMnrBForScene(const char *directory, int32_t unused0, MobjCycle *unused1) {
    return LoadMnrBScene(directory);
}

MnrBRuntimeEntry *FindMnrBEntry(uint32_t identifier) {
    uint32_t index;
    MnrBRuntimeEntry *entry = g_mnrBEntries;
    for (index = 0; index < g_mnrBFile->count; ++index) {
        entry = g_mnrBEntries + index;
        if ((entry->identifier) == identifier)
            return entry;
        if (index == g_mnrBFile->count - 1U)
            entry = nullptr;
    }
    return entry;
}

void InitializeMnrBWait(MobjCycle *cycle, const uint32_t *command, int32_t unused0, int32_t time) {
    const MnrBRuntimeEntry *entry;
    const Vector3 *points;
    uint32_t yaw;
    if (((int32_t)(cycle->u9.mnrBWaitTime)) < 0)
        cycle->u9.mnrBWaitTime = ((uint32_t)(time)) - cycle->u9.mnrBWaitTime;
    entry = FindMnrBEntry(command[1]);
    points = entry->line->secondaryPoints;
    cycle->position.x = (points[0].x + points[1].x) * 0.5f;
    cycle->position.y = (points[0].y + points[1].y) * 0.5f;
    cycle->position.z = (points[0].z + points[1].z) * 0.5f;
    yaw = Shenmue_Atan2DirectFixed(-(points[1].x - points[0].x), -(points[1].z - points[0].z));
    cycle->desiredPathYaw = ((int32_t)((yaw + 0x4000U) & 0xffffU));
    cycle->mnrBIndex = 0;
    if (cycle->object) {
        CHAR_SetWorldPosition(cycle->object, &cycle->position);
        CHAR_SetWorldYaw(cycle->object, cycle->desiredPathYaw);
    }
    ResetGroundTransformState(cycle);
    cycle->u7.mnrBCommandStatus = 0x10101;
}

uint32_t SetupMnrBSchedule(MobjCycle *cycle, const uint32_t *command, int32_t mode, int32_t time) {
    MnrBRuntimeEntry *const entry = FindMnrBEntry(command[1]);
    if (!entry) {
        cycle->u6.mnrBEntry = nullptr;
        cycle->u7.mnrBCommandStatus = 0xffffffffU;
        cycle->u8.mnrBCommand = command;
        cycle->mnrBIndex = 0;
        cycle->u9.mnrBWaitTime = 0;
    } else {
        cycle->u6.mnrBEntry = entry;
        cycle->u7.mnrBCommandStatus = ((uint32_t)(entry->line->kind)) << 16U;
        cycle->u8.mnrBCommand = command;
        cycle->mnrBIndex = 0;
        cycle->u9.mnrBWaitTime = command[2];
        cycle->u10.mnrBAuxiliary = 0;
        if (entry->line->kind != 0 && entry->line->kind == 1)
            InitializeMnrBWait(cycle, command, mode, time);
    }
    return 0x28;
}

void ReplayMnrBWait(MobjCycle *cycle, const uint32_t *command, int32_t time, uint32_t *keepParsing) {
    int32_t trigger;
    uint32_t clock;
    const MnrBLineDefinition *line;
    *keepParsing = 1;
    trigger = ((int32_t)(command[2]));
    if (trigger < 1)
        trigger = ((int32_t)(((uint32_t)(time)) - ((uint32_t)(trigger))));
    line = cycle->u6.mnrBEntry->line;
    clock = ((uint32_t)(time));
    if ((clock < line->beginTime || line->endTime <= clock) && trigger <= time)
        return;
    *keepParsing = 0;
    SetupMnrBSchedule(cycle, command, 1, time);
}

uint32_t ReplayUseMnrBEntry(MobjCycle *unused0, const uint32_t *unused1, int32_t unused2, uint32_t *keepParsing) {
    *keepParsing = 1;
    return 0x38;
}

uint32_t ReplayScheduleMnrBEntry(MobjCycle *cycle, const uint32_t *command, int32_t time, uint32_t *keepParsing) {
    MnrBRuntimeEntry *const first = FindMnrBEntry(command[1]);
    cycle->u6.mnrBEntry = FindMnrBEntry(command[1]);
    if (first && first->line->kind != 0 && first->line->kind == 1)
        ReplayMnrBWait(cycle, command, time, keepParsing);
    return 0x28;
}

uint32_t ReplayMnrBCommand(MobjCycle *cycle, int32_t time, uint32_t **cursor, uint32_t *keepParsing) {
    uint32_t *const command = *cursor;
    if (*command == 23) {
        *cursor = ((uint32_t *)(((SHEN_BYTE *)(command)) + ReplayUseMnrBEntry(cycle, command, time, keepParsing)));
        return 1;
    }
    if (*command == 24) {
        *cursor = ((uint32_t *)(((SHEN_BYTE *)(command)) + ReplayScheduleMnrBEntry(cycle, command, time, keepParsing)));
        return 1;
    }
    return 0;
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/cycle_chair_retail_dc.h"
#include "s1/task/cycle_shutter_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/boot_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/collision_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

#if !MATCHING
int32_t GetShutterStateByName(shen_name name);
#endif

typedef struct MnrbCycleFlagBits {
    uint32_t reserved31 : 1;
    uint32_t steerMapFacing : 1;
    uint32_t reserved29 : 1;
    uint32_t reserved28 : 1;
    uint32_t reserved27 : 1;
    uint32_t reserved26 : 1;
    uint32_t reserved0 : 26;
} MnrbCycleFlagBits;
uint32_t TickMnrbBusStopUse(MobjCycle *cycle, int32_t active, int32_t time);
uint32_t TickMnrbCounterUse(MobjCycle *cycle, int32_t active, int32_t time);
uint32_t TickMnrbQueueUse(MobjCycle *cycle, int32_t active, int32_t time);
uint32_t TickMnrbBusStopOwner(MobjCycle *cycle, int32_t active, int32_t time);
uint32_t TickMnrbCounterOwner(MobjCycle *cycle, int32_t active, int32_t time);
uint32_t TickMnrbQueueOwner(MobjCycle *cycle, int32_t active, int32_t time);
uint32_t BeginMnrbQueueUse(MobjCycle *cycle, const MnrbUseCommand *command, int32_t active, int32_t time);
typedef struct MnrbAnimPoolEntry {
    uint32_t animation;
    float rate;
    uint32_t flags;
    int32_t randomSkip;
} MnrbAnimPoolEntry;
struct McirRigOffset {
    int32_t rig;
    Vector2 offset;
};
static constexpr McirRigOffset kMcirRigOffsets0[] = {{10, {0.0f, 0.083f}}, {13, {0.0f, 0.033f}}, {12, {0.0f, 0.03f}}, {21, {0.0f, 0.0f}}};
static constexpr McirRigOffset kMcirRigOffsets1[] = {{10, {0.0f, 0.0659f}}, {13, {0.0f, 0.0774f}}, {12, {0.0f, 0.0053999997f}}, {21, {0.0f, 0.0f}}};
static constexpr McirRigOffset kMcirRigOffsets2[] = {{13, {0.0f, 0.099999994f}}, {21, {0.0f, 0.0f}}};
static constexpr McirRigOffset kMcirRigOffsets3[] = {{10, {0.0059999996f, 0.0993f}}, {7, {0.0039999997f, 0.0629f}}, {21, {0.0f, 0.0f}}};
static constexpr McirRigOffset kMcirRigOffsets4[] = {{10, {0.0f, -0.0069999998f}}, {12, {0.0f, 0.03f}}, {21, {0.0f, 0.0f}}};
static constexpr McirRigOffset kMcirRigOffsets5[] = {{10, {0.0f, 0.06999999f}}, {13, {0.0f, 0.14899999f}}, {21, {0.0f, 0.0f}}};
static constexpr McirRigOffset kMcirRigOffsets6[] = {{10, {0.0f, -0.04f}}, {7, {0.0f, -0.04f}}, {21, {0.0f, 0.0f}}};
static constexpr McirRigOffset kMcirRigOffsets7[] = {{10, {0.0f, 0.0528f}}, {7, {0.0f, 0.046899997f}}, {21, {0.0f, 0.0f}}};
static constexpr McirRigOffset kMcirRigOffsets8[] = {{12, {-0.0001f, 0.037899997f}}, {13, {-0.0001f, 0.037899997f}}, {21, {0.0f, 0.0f}}};
static constexpr McirRigOffset kMcirRigOffsets9[] = {{13, {0.0f, -0.099999994f}}, {7, {0.0f, -0.099999994f}}, {21, {0.0f, 0.0f}}};
static constexpr McirRigOffset kMcirRigOffsets10[] = {{13, {0.0042f, 0.0042f}}, {21, {0.0f, 0.0f}}};
static constexpr McirRigOffset kMcirRigOffsets11[] = {
    {10, {0.0f, 0.14999999f}}, {13, {0.0f, 0.14999999f}}, {12, {0.0f, 0.13f}}, {19, {0.0f, 0.099999994f}}, {21, {0.0f, 0.0f}}};
struct McirPreset {
    shen_name name;
    shen_name area;
    const McirRigOffset *offsets;
};
static constexpr McirPreset kMcirPresets[] = {{SHEN_NAME4('D', 'S', 'B', 'A'), SHEN_NAME4('D', 'S', 'B', 'A'), kMcirRigOffsets0},
    {SHEN_NAME4('D', 'T', 'K', 'Y'), SHEN_NAME4('D', 'T', 'K', 'Y'), nullptr}, {SHEN_NAME4('D', 'R', 'H', 'T'), SHEN_NAME4('D', 'R', 'H', 'T'), nullptr},
    {SHEN_NAME4('D', 'G', 'C', 'T'), SHEN_NAME4('D', 'G', 'C', 'T'), nullptr}, {SHEN_NAME4('D', 'S', 'K', '1'), SHEN_NAME4('D', 'S', 'K', '1'), nullptr},
    {SHEN_NAME4('H', 'D', 'G', '1'), SHEN_NAME4('H', 'D', 'G', '1'), nullptr},
    {SHEN_NAME4('D', 'S', 'U', 'S'), SHEN_NAME4('D', 'S', 'U', 'S'), kMcirRigOffsets1},
    {SHEN_NAME4('F', 'B', 'E', 'A'), SHEN_NAME4('F', 'B', 'E', 'A'), kMcirRigOffsets2},
    {SHEN_NAME4('D', 'C', 'H', 'A'), SHEN_NAME4('D', 'C', 'H', 'A'), nullptr},
    {SHEN_NAME4('D', 'S', 'L', 'I'), SHEN_NAME4('D', 'S', 'L', 'I'), kMcirRigOffsets3},
    {SHEN_NAME4('D', 'P', 'I', 'Z'), SHEN_NAME4('D', 'P', 'I', 'Z'), kMcirRigOffsets4},
    {SHEN_NAME4('D', 'R', 'M', 'E'), SHEN_NAME4('D', 'R', 'M', 'E'), nullptr},
    {SHEN_NAME4('K', 'P', 'A', '1'), SHEN_NAME4('D', 'K', 'P', 'A'), kMcirRigOffsets5},
    {SHEN_NAME4('B', 'Y', 'O', '2'), SHEN_NAME4('D', 'B', 'Y', 'O'), kMcirRigOffsets6},
    {SHEN_NAME4('B', 'Y', 'O', '3'), SHEN_NAME4('D', 'B', 'Y', 'O'), kMcirRigOffsets7},
    {SHEN_NAME4('G', 'R', 'K', 'N'), SHEN_NAME4('D', 'B', 'Y', 'O'), nullptr}, {SHEN_NAME4('E', 'C', 'H', 'O'), SHEN_NAME4('D', 'B', 'Y', 'O'), nullptr},
    {SHEN_NAME4('J', 'A', 'Z', '2'), SHEN_NAME4('D', 'J', 'A', 'Z'), kMcirRigOffsets8},
    {SHEN_NAME4('M', 'A', 'J', '1'), SHEN_NAME4('D', 'M', 'A', 'J'), nullptr}, {SHEN_NAME4('M', 'A', 'J', '2'), SHEN_NAME4('D', 'M', 'A', 'J'), nullptr},
    {SHEN_NAME4('S', 'Z', 'M', '1'), SHEN_NAME4('D', 'S', 'Z', 'M'), kMcirRigOffsets9},
    {SHEN_NAME4('S', 'Z', 'M', '2'), SHEN_NAME4('D', 'S', 'Z', 'M'), kMcirRigOffsets9},
    {SHEN_NAME4('S', 'Z', 'M', '3'), SHEN_NAME4('D', 'S', 'Z', 'M'), kMcirRigOffsets9},
    {SHEN_NAME4('S', 'Z', 'M', '4'), SHEN_NAME4('D', 'S', 'Z', 'M'), kMcirRigOffsets9},
    {SHEN_NAME4('M', 'K', 'Y', 'U'), SHEN_NAME4('M', 'K', 'Y', 'U'), nullptr},
    {SHEN_NAME4('M', 'O', '0', '1'), SHEN_NAME4('M', 'A', 'L', 'P'), kMcirRigOffsets10},
    {SHEN_NAME4('J', 'I', 'M', '1'), SHEN_NAME4('M', 'A', 'L', 'P'), nullptr}, {SHEN_NAME4('J', 'I', 'M', '2'), SHEN_NAME4('M', 'A', 'L', 'P'), nullptr},
    {SHEN_NAME4('S', 'Y', 'O', '1'), SHEN_NAME4('M', 'S', 'Y', 'O'), kMcirRigOffsets11},
    {SHEN_NAME4('S', 'Y', 'O', '2'), SHEN_NAME4('M', 'S', 'Y', 'O'), kMcirRigOffsets11},
    {SHEN_NAME4('M', 'A', 'R', 'K'), SHEN_NAME4('M', 'T', 'E', 'K'), nullptr}, {SHEN_NAME4('H', 'T', 'S', 'I'), SHEN_NAME4('M', 'T', 'E', 'K'), nullptr},
    {SHEN_NAME4('T', 'A', 'K', 'E'), SHEN_NAME4('M', 'T', 'E', 'K'), nullptr}, {SHEN_NAME4('T', 'Y', 'M', 'K'), SHEN_NAME4('M', 'T', 'E', 'K'), nullptr},
    {SHEN_NAME4('Y', 'O', 'H', 'I'), SHEN_NAME4('M', 'T', 'E', 'K'), nullptr}, {0, 0, nullptr}};
static const uint32_t kMcirRestrictedAreas[2] = {SHEN_NAME4('D', 'R', 'M', 'E'), SHEN_NAME4('D', 'S', 'L', 'I')};
uint32_t ReplayUseMnrBEntry(MobjCycle *unused0, const uint32_t *unused1, int32_t unused2, uint32_t *keepParsing);
uint32_t ReplayScheduleMnrBEntry(MobjCycle *cycle, const uint32_t *command, int32_t time, uint32_t *keepParsing);
static MnrbReservation *AllocateMnrbReservation();
uint32_t BeginUseMnrbEntry(MobjCycle *cycle, const MnrbUseCommand *command, int32_t active, int32_t time);
uint32_t TickUseMnrbEntry(MobjCycle *cycle, int32_t active, int32_t time);
uint32_t TickScheduleMnrbEntry(MobjCycle *cycle, int32_t active, int32_t time);
uint32_t TickEntryStateAnimPool(MobjCycle *cycle, int32_t active, int32_t time);
uint32_t IsMcirRestrictedArea(uint32_t area);
const McirPreset *FindMcirPreset(McirPresetName name);
uint32_t CanOccupyMcirPosition(uint32_t variant, uint32_t chairWord);
McirPosition *FindFreeMcirPosition(MobjCycle *cycle, McirChairGroup *group);

void SetMorsSoundGates(MobjCycle *cycle, uint32_t primary, uint32_t secondary) {
    uint32_t bit;
    uint32_t gates = primary ? 1U : 0U;
    if (secondary)
        gates |= 2U;
    for (bit = 1; bit <= 2; bit <<= 1) {
        if (cycle->modelState && ((((uint32_t)(cycle->motnCycleYawDelta)) ^ gates) & bit)) {
            uint32_t command = 0xffffffffU;
            if (SHEN_NAME_VALUE(g_areaIdCopy) == SHEN_NAME4('D', '0', '0', '0'))
                command = (gates & bit) ? 0x2305a9U : 0x2405a9U;
            else if (SHEN_NAME_VALUE(g_areaIdCopy) == SHEN_NAME4('M', 'F', 'S', 'Y'))
                command = (gates & bit) ? 0x5905a9U : 0x5a05a9U;
            if (command != 0xffffffffU)
                Execute3DSoundCommand(command, 4, &cycle->pos, 4.0f, 15.0f, 0);
        }
    }
    cycle->motnCycleYawDelta = ((int32_t)(gates));
}

uint32_t UpdateEntryStateAnimPoolTrigger(MobjCycle *cycle, const uint32_t *command, int32_t time) {
    uint32_t result;
    if (cycle->reversePath == 0) {
        if ((uint16_t)(cycle->pathPointIndex + 1U) < cycle->pathPointCount) {
            cycle->pathPointIndex = cycle->pathPointIndex + 1;
            result = 0;
        } else {
            cycle->pathPointIndex = cycle->pathPointCount - 1;
            result = 1;
        }
    } else if (0 < cycle->pathPointIndex) {
        cycle->pathPointIndex = cycle->pathPointIndex + -1;
        result = 0;
    } else {
        cycle->pathPointIndex = 0;
        result = 1;
    }
    return result;
}

uint32_t ReplayMnrBCommand(MobjCycle *cycle, int32_t time, uint32_t **cursor, uint32_t *keepParsing) {
    size_t bytes;
    uint32_t *const command = *cursor;

    switch (command[0]) {
    case 0x17:
        bytes = ReplayUseMnrBEntry(cycle, command, time, keepParsing);
        break;
    case 0x18:
        bytes = ReplayScheduleMnrBEntry(cycle, command, time, keepParsing);
        break;
    case 0x22:
        bytes = UpdateEntryStateAnimPoolTrigger(cycle, command, time);
        *keepParsing = cycle->morsCommandStatus == 0;
        break;
    default:
        return 0;
    }
    *cursor = ((uint32_t *)(((SHEN_BYTE *)(command)) + bytes));
    return 1;
}

static int16_t MnrbDegrees(float degrees) {
    return ((int16_t)(((int32_t)((degrees * 8192.0f) / 45.0f))));
}

static void ReleaseMnrbReservation(MobjCycle *cycle) {
    RemoveMnrbReservation(cycle->morsEntry, cycle->u5.morsReservation);
    cycle->u5.morsReservation = nullptr;
}

static bool MnrbMotionEnded(const MobjCycle *cycle) {
    return !cycle->mot || (cycle->mot->motionFlags & 2U);
}

static void SetMnrbAnimation(MobjCycle *cycle, uint16_t animation, int32_t active) {
    if (active && cycle->obj && cycle->mot) {
        if (cycle->activeAnimId == animation) {
            MOTI_SetPlaybackRate(cycle->mot, cycle->moveConfig->motionRadiusTimingScalar);
            MOTI_SetPendingAnimation(cycle->mot, animation);
        } else
            freeTalkConv_SetMoveAndFacingConstraint(
                cycle->obj, &cycle->pos, cycle->desiredPathYaw, animation, 0, cycle->moveConfig->motionRadiusTimingScalar, 0, 0);
    }
    cycle->activeAnimId = animation;
}

uint32_t ParseMnrBCommand(MobjCycle *cycle, char **cursor, int32_t active, int32_t time) {
    const uint32_t *const command = ((const uint32_t *)(*cursor)) - 1;
    uint32_t bytes;
    switch (command[0]) {
    case 0x17:
        cycle->activeCommandRecord = command;
        bytes = BeginUseMnrbEntry(cycle, ((const MnrbUseCommand *)(command)), active, time);
        break;
    case 0x18:
        cycle->activeCommandRecord = command;
        bytes = SetupMnrBSchedule(cycle, command, active, time);
        break;
    case 0x22:
        cycle->activeCommandRecord = command;
        bytes = UpdateEntryStateAnimPoolTrigger(cycle, command, time);
        break;
    default:
        return 0;
    }
    *cursor = ((char *)(((uintptr_t)(command)) + bytes));
    return 1;
}

uint32_t TickMnrBCommand(MobjEntry *entry, int32_t time, int32_t active, int32_t *opcode) {
    MobjCycle *const cycle = entry->ctx;
    uint32_t done;
    switch (cycle->currentOpcode) {
    case 0x17:
        done = TickUseMnrbEntry(cycle, active, time);
        break;
    case 0x18:
        done = TickScheduleMnrbEntry(cycle, active, time);
        break;
    case 0x22:
        done = TickEntryStateAnimPool(cycle, active, time);
        break;
    default:
        return 0;
    }
    if (done)
        *opcode = 0;
    return 1;
}

uint32_t GetMcirPresetArea(uint32_t identifier) {
    McirPresetName name;
    const McirPreset *preset;
    name.value = identifier;
    preset = FindMcirPreset(name);
    return preset ? preset->area : SHEN_NAME4('_', '_', '_', '_');
}

bool ComputeMnrbReservationPoint(const MnrbReservation *reservation, float *outX, float *outZ, int32_t *outYaw, const MnrbLine *line) {
    const Vector3 *points;
    float firstX;
    float firstZ;
    float secondX;
    float secondZ;
    float width;
    float epsilon;
    float x;
    float z;
    float dx;
    float dz;
    int32_t yaw;
    bool result;
    if (reservation) {
        points = line->areaPoints;
        firstX = points[0].x;
        firstZ = points[0].z;
        secondX = points[1].x;
        secondZ = points[1].z;
        width = ((const MobjCycle *)(reservation->owner))->steeringHalfWidth > line->radius
                    ? ((const MobjCycle *)(reservation->owner))->steeringHalfWidth
                    : line->radius;
        epsilon = 1.1920929e-07f;
        if (reservation->previous && reservation->previous->owner) {
            if (((uint16_t)(((const MobjCycle *)(reservation->previous->owner))->morsCommandStatus)) < 4) {
                float inverse;
                float distance;
                dx = secondX - firstX;
                dz = secondZ - firstZ;
                if (SHEN_FABS(dx) < epsilon)
                    SHEN_DEBUG_NOP();
                if (SHEN_FABS(dz) < epsilon)
                    SHEN_DEBUG_NOP();
                inverse = 1.0f / CalculatePlanarMagnitude(dx, dz);
                distance = (((const MobjCycle *)(reservation->previous->owner))->steeringHalfWidth + width) + 0.19999999f;
                x = SHEN_FMA(distance, dx * inverse, ((const MobjCycle *)(reservation->previous->owner))->moveTargetPos.x);
                z = SHEN_FMA(distance, dz * inverse, ((const MobjCycle *)(reservation->previous->owner))->moveTargetPos.z);
            }
        } else {
            x = firstX;
            z = firstZ;
        }
        dx = x - line->ownerPoints[0].x;
        dz = z - line->ownerPoints[0].z;
        if (SHEN_FABS(dx) < epsilon)
            dx = 0;
        if (SHEN_FABS(dz) < epsilon)
            dz = 0;
        yaw = ((int32_t)(ArcTan2Fixed(dx, dz)));
        dx = x - ((const MobjCycle *)(reservation->owner))->moveTargetPos.x;
        dz = z - ((const MobjCycle *)(reservation->owner))->moveTargetPos.z;
        if (SHEN_FABS(dx) < epsilon)
            dx = 0;
        if (SHEN_FABS(dz) < epsilon)
            dz = 0;
        result = CalculatePlanarMagnitude(dx, dz) > width;
        if (result) {
            *outX = x;
            *outZ = z;
            *outYaw = yaw;
        }
    } else
        result = false;
    return result;
}

uint32_t BeginMnrbQueueUse(MobjCycle *cycle, const MnrbUseCommand *command, int32_t active, int32_t time) {
    MnrbReservation *last;
    MnrbRuntimeEntry *entry;
    int32_t until;
    MnrbReservation *reservation;
    const MnrbLine *line;
    CyclePositionAndYaw target;
    Vector3 point;
    bool placed;
    bool open;
    uint32_t result;
    cycle->morsCommandArg = command;
    entry = FindMnrbRuntimeEntry(command->owner);
    until = command->deadline;
    line = entry->line;
    if (until <= 0)
        until = time - until;
    open = line->ownerTokenCount < 2 || GetShutterStateByName(line->ownerTokens[1]) == 2;
    if (time < until && entry->reservationCount < command->waitPolicy && open) {
        reservation = AllocateMnrbReservation();
        cycle->u5.morsReservation = reservation;
        ++entry->reservationCount;
        reservation->owner = cycle;
        reservation->next = nullptr;
        reservation->seatOrderKey = until;
        reservation->seatPosition.x = command->position.x;
        reservation->seatPosition.z = command->position.z;
        last = entry->reservations;
        if (last) {
            while (last->next)
                last = last->next;
            last->next = reservation;
        } else
            entry->reservations = reservation;
        reservation->previous = last;
        placed = ComputeMnrbReservationPoint(reservation, &point.x, &point.z, &target.yaw, line);
        point.y = cycle->pos.y;
        target.position.x = point.x;
        if (active)
            target.position.y = MapProbe_UpdateIntersectionStateAtPoint(&point);
        else
            target.position.y = point.y;
        target.position.z = point.z;
        if (placed && BeginPositionAndHeadingMove(cycle, &target, active, cycle->moveConfig->motionParamIds[0], 65536.0f))
            cycle->morsCommandStatus = 0x30001U;
        else
            cycle->morsCommandStatus = 0x30002U;
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

uint32_t TickMnrbQueueUse(MobjCycle *cycle, int32_t active, int32_t time) {
    MotionInformationWork *const motion = cycle->mot;
    Character *const character = cycle->obj;
    uint16_t first;
    uint16_t second;
    uint16_t served;
    uint16_t animation;
    MnrbRuntimeEntry *entry;
    const MnrbLine *line;
    MnrbReservation *reservation;
    MobjCycle *owner;
    bool admitted;
    uint32_t done;
    Vector3 point;
    CyclePositionAndYaw target;
    float dx;
    float dz;
    float seatX;
    float seatZ;
    first = ((uint16_t)(cycle->morsCommandArg->waitAnimations[0]));
    second = ((uint16_t)(cycle->morsCommandArg->waitAnimations[1]));
    served = ((uint16_t)(cycle->morsCommandArg->servedAnimation));
    if (!first)
        first = cycle->moveConfig->motionParamIds[0];
    if (!second)
        second = cycle->moveConfig->motionParamIds[0];
    if (!served)
        served = cycle->moveConfig->motionParamIds[0];
    entry = FindMnrbRuntimeEntry(cycle->morsCommandArg->owner);
    line = entry->line;
    reservation = cycle->u5.morsReservation;
    owner = FindConfiguredCycle(SHEN_NAME_VALUE(line->ownerTokens[0]));
    admitted = owner && owner->currentOpcode == CycleOpcode_ScheduleMnrBEntry &&
        SHEN_NAME_VALUE(owner->morsCommandArg->owner) == SHEN_NAME_VALUE(cycle->morsCommandArg->owner) && ((uint16_t)(owner->morsCommandStatus)) >= 2 &&
        reservation && !reservation->previous;
    done = 0;
    if (reservation) {
        switch (((uint16_t)(cycle->morsCommandStatus))) {
        case 1:
            if (!TickPositionAndHeadingMove(cycle, active)) {
                dx = cycle->pos.x - line->areaPoints[0].x;
                dz = cycle->pos.z - line->areaPoints[0].z;
                if (SHEN_FABS(dx) < 1.1920929e-07f)
                    dx = 0;
                if (SHEN_FABS(dz) < 1.1920929e-07f)
                    dz = 0;
                if (CalculatePlanarMagnitude(dx, dz) < 0.099999994f && admitted) {
                    animation = served;
                    cycle->morsCommandStatus = 0x30003;
                } else {
                    animation = ((int32_t)(RandomInt())) % 2 ? first : second;
                    cycle->morsCommandStatus = 0x30002;
                }
                if (active && motion && character) {
                    if (cycle->activeAnimId == animation) {
                        MOTI_SetPlaybackRate(motion, cycle->moveConfig->motionRadiusTimingScalar);
                        MOTI_SetPendingAnimation(motion, animation);
                    } else
                        freeTalkConv_SetMoveAndFacingConstraint(
                            character, &cycle->pos, cycle->desiredPathYaw, animation, 0, cycle->moveConfig->motionRadiusTimingScalar, 0, 0);
                }
                cycle->activeAnimId = animation;
            } else if (cycle->workFloat4C < 0) {
                seatX = reservation->seatPosition.x;
                seatZ = reservation->seatPosition.z;
                point.x = target.position.x = seatX;
                point.y = cycle->pos.y;
                point.z = target.position.z = seatZ;
                if (active)
                    target.position.y = MapProbe_UpdateIntersectionStateAtPoint(&point);
                else
                    target.position.y = point.y;
                target.yaw = ((int32_t)(ArcTan2Fixed(line->areaPoints[0].x - seatX, line->areaPoints[0].z - seatZ)));
                RemoveMnrbReservation(entry, reservation);
                cycle->u5.morsReservation = nullptr;
                reservation = nullptr;
                if (BeginPositionAndHeadingMove(cycle, &target, active, cycle->moveConfig->motionParamIds[0], 65536))
                    cycle->morsCommandStatus = 0x30004;
                else
                    cycle->morsCommandStatus = 0x3000f;
            }
            break;
        case 2:
            ((MnrbCycleFlagBits *)(&cycle->flags))->reserved27 = 0;
            if (reservation->seatOrderKey < time) {
                cycle->morsCommandStatus = 0x3000f;
                break;
            }
            if (ComputeMnrbReservationPoint(reservation, &target.position.x, &target.position.z, &target.yaw, line) &&
                BeginPositionAndHeadingMove(cycle, &target, active, cycle->moveConfig->motionParamIds[0], 65536)) {
                cycle->morsCommandStatus = 0x30001;
                break;
            }
            dx = cycle->pos.x - line->areaPoints[0].x;
            dz = cycle->pos.z - line->areaPoints[0].z;
            if (SHEN_FABS(dx) < 1.1920929e-07f)
                dx = 0;
            if (SHEN_FABS(dz) < 1.1920929e-07f)
                dz = 0;
            if (CalculatePlanarMagnitude(dx, dz) < cycle->steeringHalfWidth && admitted) {
                animation = served;
                cycle->morsCommandStatus = 0x30003;
            } else if (!cycle->mot || MOTI_IsAnimationComplete(cycle->mot)) {
                animation = ((int32_t)(RandomInt())) % 2 ? first : second;
                cycle->morsCommandStatus = 0x30002;
            } else
                animation = 0;
            if (animation) {
                if (active && motion && character) {
                    MOTM_SetActive(character, 1);
                    if (cycle->activeAnimId == animation) {
                        MOTI_SetPlaybackRate(motion, cycle->moveConfig->motionRadiusTimingScalar);
                        MOTI_SetPendingAnimation(motion, animation);
                    } else
                        freeTalkConv_SetMoveAndFacingConstraint(
                            character, &cycle->pos, cycle->desiredPathYaw, animation, 0, cycle->moveConfig->motionRadiusTimingScalar, 0, 0);
                }
                cycle->activeAnimId = animation;
            }
            break;
        case 3:
            ((MnrbCycleFlagBits *)(&cycle->flags))->reserved27 = 0;
            if (cycle->mot && !MOTI_IsAnimationComplete(cycle->mot))
                break;
            seatX = reservation->seatPosition.x;
            seatZ = reservation->seatPosition.z;
            point.x = target.position.x = seatX;
            point.y = cycle->pos.y;
            point.z = target.position.z = seatZ;
            if (active)
                target.position.y = mapUpdateIntersectionStateAtLocalPoint(&point);
            else
                target.position.y = point.y;
            target.yaw = ((int32_t)(ArcTan2Fixed(line->areaPoints[0].x - seatX, line->areaPoints[0].z - seatZ)));
            RemoveMnrbReservation(entry, reservation);
            cycle->u5.morsReservation = nullptr;
            reservation = nullptr;
            if (BeginPositionAndHeadingMove(cycle, &target, active, cycle->moveConfig->motionParamIds[0], 65536))
                cycle->morsCommandStatus = 0x30004;
            else
                cycle->morsCommandStatus = 0x3000f;
            break;
        }
    } else if (((uint16_t)(cycle->morsCommandStatus)) == 4) {
        if (!TickPositionAndHeadingMove(cycle, active))
            cycle->morsCommandStatus = 0x3000f;
    } else
        done = 1;
    if (((uint16_t)(cycle->morsCommandStatus)) == 15) {
        if (reservation) {
            RemoveMnrbReservation(entry, reservation);
            cycle->u5.morsReservation = nullptr;
        }
        done = !character || !charaHasBlockingTPMRequest(character);
    }
    return done;
}

uint32_t InitializeMnrBReturnPath(MobjCycle *cycle, const uint32_t *command, int32_t active, int32_t time) {
    MnrbRuntimeEntry *entry;
    const MnrbLine *line;
    const Vector3 *points;
    int32_t deadline;
    uint32_t result;
    int32_t index;
    const uint32_t *source;
    uint16_t animations[2];
    uint16_t angle;
    entry = FindMnrbRuntimeEntry((shen_name)(command[1]));
    cycle->morsCommandArg = ((const MnrbUseCommand *)(command));
    cycle->morsEntry = entry;
    cycle->u4.morsAuxOffsetOrState = 1;
    source = command + 3;
    for (index = 0; index < 2; ++index) {
        animations[index] = ((uint16_t)(*source++));
        if (!animations[index])
            animations[index] = cycle->moveConfig->motionParamIds[0];
    }
    deadline = ((int32_t)(command[2]));
    if (deadline <= 0)
        deadline = time - deadline;
    line = entry->line;
    points = line->ownerPoints;
    if (((uint32_t)(time)) >= ((uint32_t)(line->activeTimeStart)) && ((uint32_t)(time)) <= ((uint32_t)(line->activeTimeEnd)) && time <= deadline) {
        result = 0;
        cycle->morsDeadlineTime = ((uint32_t)(deadline));
        if (line->ownerPointCount && points) {
            CyclePositionAndYaw target;
            Vector3 probe;
            target.position.x = points[0].x;
            target.position.y = points[0].y;
            target.position.z = points[0].z;
            if (active) {
                probe.x = target.position.x;
                probe.z = target.position.z;
                probe.y = cycle->pos.y;
                target.position.y = MapProbe_UpdateIntersectionStateAtPoint(&probe);
            }
            if (line->ownerPointCount > 2) {
                float dx = target.position.x - points[1].x;
                float dz = target.position.z - points[1].z;
                if (SHEN_FABS(dx) < 1.1920929e-07f)
                    dx = 0.0f;
                if (SHEN_FABS(dz) < 1.1920929e-07f)
                    dz = 0.0f;
                if (SHEN_FABS(dx) < 1.1920929e-07f && SHEN_FABS(dz) < 1.1920929e-07f)
                    angle = 0;
                else
                    angle = ArcTan2Fixed(dx, dz);
            } else {
                angle = ((uint16_t)(((int32_t)((points[1].y * 8192.0f) / 45.0f))));
            }
            target.yaw = ((int16_t)(angle));
            if (BeginPositionAndHeadingMove(cycle, &target, active, cycle->moveConfig->motionParamIds[0], 65536.0f))
                cycle->morsCommandStatus = 0x30001;
            else
                cycle->morsCommandStatus = 0x30002;
        } else {
            cycle->morsCommandStatus = 0x30002;
        }
        if (((uint16_t)(cycle->morsCommandStatus)) == 2) {
            const uint16_t animation = animations[((int32_t)(RandomInt())) % 2];
            if (cycle->mot && cycle->obj) {
                if (cycle->activeAnimId != animation) {
                    freeTalkConv_SetMoveAndFacingConstraint(
                        cycle->obj, &cycle->pos, cycle->desiredPathYaw, animation, 0.0f, cycle->moveConfig->motionRadiusTimingScalar, 0.0f, 0);
                } else {
                    MOTI_SetPlaybackRate(cycle->mot, cycle->moveConfig->motionRadiusTimingScalar);
                    MOTI_SetPendingAnimation(cycle->mot, animation);
                }
            }
            cycle->activeAnimId = animation;
        }
    } else {
        result = 1;
        cycle->morsCommandStatus = 0x3000f;
    }
    return result;
}

uint32_t TickMnrbQueueOwner(MobjCycle *cycle, int32_t active, int32_t time) {
    Character *character;
    MotionInformationWork *motion;
    MnrbRuntimeEntry *entry;
    const MnrbLine *line;
    const Vector3 *points;
    const uint32_t *source;
    int32_t deadline;
    int32_t n;
    uint16_t animations[3];
    uint16_t animation;
    CyclePositionAndYaw target;
    Vector3 probe;
    if (active) {
        character = cycle->obj;
        motion = cycle->mot;
    } else {
        character = nullptr;
        motion = nullptr;
    }
    cycle->u7.selectedMotionToken = cycle->moveConfig->motionParamIds[3];
    deadline = ((int32_t)(cycle->morsDeadlineTime));
    entry = cycle->morsEntry;
    line = entry->line;
    points = line->ownerPoints;
    source = ((const MnrbScheduleCommand *)(cycle->morsCommandArg))->animations;
    for (n = 0; n < 3; ++n) {
        animations[n] = ((uint16_t)(*source++));
        if (!animations[n])
            animations[n] = cycle->moveConfig->motionParamIds[0];
    }
    switch (((uint16_t)(cycle->morsCommandStatus))) {
    case 1:
        if (TickPositionAndHeadingMove(cycle, active))
            break;
        if (cycle->u4.morsAuxOffsetOrState < line->ownerPointCount - 1) {
            target.position.x = points[cycle->u4.morsAuxOffsetOrState].x;
            target.position.z = points[cycle->u4.morsAuxOffsetOrState].z;
            cycle->u4.morsAuxOffsetOrState++;
            if (cycle->u4.morsAuxOffsetOrState < line->ownerPointCount) {
                float dx = target.position.x - points[cycle->u4.morsAuxOffsetOrState].x;
                float dz = target.position.z - points[cycle->u4.morsAuxOffsetOrState].z;
                if (SHEN_FABS(dx) < 1.1920929e-07f)
                    dx = 0.0f;
                if (SHEN_FABS(dz) < 1.1920929e-07f)
                    dz = 0.0f;
                if (SHEN_FABS(dx) < 1.1920929e-07f && SHEN_FABS(dz) < 1.1920929e-07f)
                    target.yaw = 0;
                else
                    target.yaw = ArcTan2Fixed(dx, dz);
            } else
                target.yaw = ((uint16_t)(((int32_t)((points[cycle->u4.morsAuxOffsetOrState].y * 8192.0f) / 45.0f))));
            if (!BeginPositionAndHeadingMove(cycle, &target, active, cycle->moveConfig->motionParamIds[0], 65536.0f))
                cycle->morsCommandStatus = 0x30002U;
        } else
            cycle->morsCommandStatus = 0x30002U;
        if (((uint16_t)(cycle->morsCommandStatus)) != 2)
            break;
        animation = animations[RandomInt() % 2];
        if (character && motion) {
            MOTM_SetActive(character, 1);
            if (cycle->activeAnimId != animation) {
                probe.x = line->ownerPoints[line->ownerPointCount - 2].x;
                probe.y = cycle->pos.y;
                probe.z = line->ownerPoints[line->ownerPointCount - 2].z;
                if (active)
                    probe.y = MapProbe_UpdateIntersectionStateAtPoint(&probe);
                freeTalkConv_SetMoveAndFacingConstraint(character, &probe, cycle->desiredPathYaw, animation, 0.0f, cycle->moveConfig->motionRadiusTimingScalar, 0.0f, 0);
            } else {
                MOTI_SetPlaybackRate(motion, cycle->moveConfig->motionRadiusTimingScalar);
                MOTI_SetPendingAnimation(motion, animation);
            }
        }
        cycle->activeAnimId = animation;
        break;
    case 2:
        ((MnrbCycleFlagBits *)(&cycle->flags))->reserved27 = 0;
        if (entry->reservations && ((uint16_t)(((const MobjCycle *)(entry->reservations->owner))->morsCommandStatus)) >= 2) {
            animation = animations[2];
            if (character && motion) {
                if (cycle->activeAnimId != animation) {
                    probe.x = line->ownerPoints[line->ownerPointCount - 2].x;
                    probe.y = cycle->pos.y;
                    probe.z = line->ownerPoints[line->ownerPointCount - 2].z;
                    if (active)
                        probe.y = MapProbe_UpdateIntersectionStateAtPoint(&probe);
                    freeTalkConv_SetMoveAndFacingConstraint(character, &probe, cycle->desiredPathYaw, animation, 0.0f, cycle->moveConfig->motionRadiusTimingScalar, 0.0f, 0);
                } else {
                    MOTI_SetPlaybackRate(motion, cycle->moveConfig->motionRadiusTimingScalar);
                    MOTI_SetPendingAnimation(motion, animation);
                }
            }
            cycle->activeAnimId = animation;
            cycle->morsCommandStatus = 0x30003U;
            break;
        }
        if (cycle->mot && !MOTI_IsAnimationComplete(cycle->mot))
            break;
        if (deadline < time && !entry->reservations) {
            cycle->morsCommandStatus = 0x3000FU;
            break;
        }
        animation = animations[RandomInt() % 2];
        if (character && motion) {
            if (cycle->activeAnimId != animation) {
                probe.x = line->ownerPoints[line->ownerPointCount - 2].x;
                probe.y = cycle->pos.y;
                probe.z = line->ownerPoints[line->ownerPointCount - 2].z;
                if (active)
                    probe.y = MapProbe_UpdateIntersectionStateAtPoint(&probe);
                freeTalkConv_SetMoveAndFacingConstraint(character, &probe, cycle->desiredPathYaw, animation, 0.0f, cycle->moveConfig->motionRadiusTimingScalar, 0.0f, 0);
            } else {
                MOTI_SetPlaybackRate(motion, cycle->moveConfig->motionRadiusTimingScalar);
                MOTI_SetPendingAnimation(motion, animation);
            }
        }
        cycle->activeAnimId = animation;
        break;
    case 3:
        ((MnrbCycleFlagBits *)(&cycle->flags))->reserved27 = 0;
        if (!cycle->mot || MOTI_IsAnimationComplete(cycle->mot))
            cycle->morsCommandStatus = 0x30002U;
        break;
    }
    if (((uint16_t)(cycle->morsCommandStatus)) == 15)
        return !character || !charaHasBlockingTPMRequest(character);
    return 0;
}

void ReplayMnrBReturnPath(MobjCycle *cycle, const uint32_t *command, int32_t time, uint32_t *keepParsing) {
    *keepParsing = InitializeMnrBReturnPath(cycle, command, 0, time);
}

static bool ComputeMnrbBusQueuePoint(float *outX, float *outZ, int32_t *outYaw, const MnrbReservation *reservation, const MnrbLine *line) {
    bool result;
    MobjCycle *cycle;
    MobjCycle *owner;
    MobjCycle *previous;
    MobjEntry *running;
    float firstX;
    float firstY;
    float firstZ;
    float secondX;
    float secondZ;
    float ownerX;
    float ownerY;
    float ownerZ;
    float cycleX;
    float cycleZ;
    float previousLength;
    float x;
    float z;
    int32_t yaw;
    if (outX && outZ && outYaw && reservation && line) {
        firstX = line->areaPoints[1].x;
        firstY = line->areaPoints[1].y;
        firstZ = line->areaPoints[1].z;
        secondX = line->areaPoints[2].x;
        secondZ = line->areaPoints[2].z;
        ownerX = line->areaPoints[3].x;
        ownerY = line->areaPoints[3].y;
        ownerZ = line->areaPoints[3].z;
        owner = FindConfiguredCycle(line->ownerTokens[0]);
        if (!owner || owner->currentOpcode != CycleOpcode_ScheduleMnrBEntry || ((int16_t)(owner->morsCommandStatus >> 16U)) ||
            ((uint16_t)(owner->morsCommandStatus)) != 3 || !(GetMnrBProgress(owner, 1) > 0.9f))
            owner = nullptr;
        for (running = g_RunningPrograms; owner && running; running = running->nextDormantProgram)
            if (running->ctx == owner)
                owner = nullptr;
        cycle = ((MobjCycle *)(reservation->owner));
        cycleX = cycle->pos.x;
        cycleZ = cycle->pos.z;
        if (reservation->previous) {
            previous = ((MobjCycle *)(reservation->previous->owner));
            previousLength = ((float)(MOTN_GetFrameCountFromAnimId(previous->activeAnimId)));
        } else
            previous = nullptr;
        if (previous && (((uint16_t)(previous->morsCommandStatus)) != 6 || !previous->mot || previousLength * 0.5f > previous->mot->frameTimer)) {
            float clearance;
            float axisX;
            float axisZ;
            float inverse;
            float transverse;
            float longitudinal;
            float radius;
            float px;
            float pz;
            clearance = (cycle->steeringHalfWidth > line->radius ? cycle->steeringHalfWidth : line->radius);
            clearance += (previous->steeringHalfWidth > line->radius ? previous->steeringHalfWidth : line->radius);
            axisX = secondX - firstX;
            axisZ = secondZ - firstZ;
            inverse = 1.0f / CalculatePlanarMagnitude(axisX, axisZ);
            axisX *= inverse;
            axisZ *= inverse;
            px = previous->moveTargetPos.x - firstX;
            pz = previous->moveTargetPos.z - firstZ;
            transverse = axisZ * px - axisX * pz;
            longitudinal = SHEN_FMA(px, axisX, axisZ * pz);
            if (longitudinal > -0.01f && longitudinal < 0.01f)
                longitudinal = 0.0f;
            if (transverse > -0.01f && transverse < 0.01f)
                transverse = 0.0f;
            radius = CalculatePlanarMagnitude(transverse, longitudinal);
            if ((longitudinal < 0.0f || !(SHEN_FABS(transverse) < 1.1920929e-07f)) && radius > clearance) {
                const float scale = 1.0f / radius;
                const float along = (longitudinal * scale) * (radius - clearance);
                const float across = (transverse * scale) * (radius - clearance);
                x = SHEN_FMA(across, axisZ, axisX * along) + firstX;
                z = (axisZ * along - axisX * across) + firstZ;
            } else {
                const float along = SHEN_SQRT(clearance * clearance - transverse * transverse) + longitudinal;
                x = SHEN_FMA(along, axisX, firstX);
                z = SHEN_FMA(along, axisZ, firstZ);
            }
            yaw = ArcTan2Fixed(x - previous->moveTargetPos.x, z - previous->moveTargetPos.z);
            px = cycleX - x;
            pz = cycleZ - z;
            if (SHEN_FABS(px) < 1.1920929e-07f)
                px = 0.0f;
            if (SHEN_FABS(pz) < 1.1920929e-07f)
                pz = 0.0f;
            result = CalculatePlanarMagnitude(px, pz) > cycle->steeringHalfWidth;
        } else if (owner) {
            const float sine = SinFixed(owner->desiredPathYaw);
            const float cosine = CosFixed(owner->desiredPathYaw);
            x = SHEN_FMA(cosine, ownerX, sine * ownerZ) + owner->pos.x;
            z = SHEN_FMA(cosine, ownerZ, -(sine * ownerX)) + owner->pos.z;
            yaw = owner->desiredPathYaw + ((uint16_t)(((int32_t)((ownerY * 8192.0f) / 45.0f))));
            if (SHEN_FABS(x - cycleX) < 1.1920929e-07f && SHEN_FABS(z - cycleZ) < 1.1920929e-07f)
                result = false;
            else
                result = true;
        } else {
            float dx;
            float dz;
            yaw = ((uint16_t)(((int32_t)((firstY * 8192.0f) / 45.0f))));
            x = firstX;
            z = firstZ;
            dx = firstX - cycleX;
            dz = firstZ - cycleZ;
            if (SHEN_FABS(dx) < 1.1920929e-07f)
                dx = 0.0f;
            if (SHEN_FABS(dz) < 1.1920929e-07f)
                dz = 0.0f;
            result = CalculatePlanarMagnitude(dx, dz) > cycle->steeringHalfWidth;
        }
    } else {
        yaw = 0;
        z = x;
        result = false;
    }
    *outX = x;
    *outZ = z;
    *outYaw = yaw;
    return result;
}

uint32_t TickMnrbBusStopUse(MobjCycle *cycle, int32_t active, int32_t time) {
    uint32_t done = 0;
    Character *const character = active ? cycle->obj : nullptr;
    MotionInformationWork *const motion = active ? cycle->mot : nullptr;
    const uint32_t unblocked = !character || !charaHasBlockingTPMRequest(character);
    int16_t current;
    int16_t state;
    int16_t entered;
    const MnrbUseCommand *command;
    uint16_t waitAnimation;
    uint16_t finalAnimation;
    MnrbRuntimeEntry *entry;
    const MnrbLine *line;
    MobjCycle *owner;
    uint32_t ownerRunning;
    MobjEntry *running;
    const Vector3 *points;
    float exitX;
    float exitY;
    float exitZ;
    float terminalX;
    float terminalY;
    float terminalZ;
    float ownerX;
    float ownerZ;
    float routeX;
    float routeY;
    float routeZ;
    int32_t terminalYaw;
    int32_t exitYaw;
    MnrbReservation *reservation;
    CyclePositionAndYaw target;
    ((MnrbCycleFlagBits *)(&cycle->flags))->reserved31 = 0;
    ((MnrbCycleFlagBits *)(&cycle->flags))->steerMapFacing = 0;
    ((MnrbCycleFlagBits *)(&cycle->flags))->reserved26 = 0;
    current = cycle->morsCommandStatus;
    command = cycle->morsCommandArg;
    waitAnimation = command->waitAnimations[((int32_t)(RandomInt())) % 2];
    finalAnimation = command->servedAnimation;
    entry = cycle->morsEntry;
    line = entry ? entry->line : nullptr;
    owner = cycle->u4.morsLinkedOwner;
    if (!owner || owner->currentOpcode != CycleOpcode_ScheduleMnrBEntry || ((int16_t)(owner->morsCommandStatus >> 16U)) ||
        ((uint16_t)(owner->morsCommandStatus)) != 3)
        owner = nullptr;
    ownerRunning = 0;
    for (running = g_RunningPrograms; owner && running; running = running->nextDormantProgram)
        if (running->ctx == owner) {
            owner = nullptr;
            ownerRunning = 1;
        }
    if (owner && ((command->waitPolicy > 0 && !(GetMnrBProgress(owner, 1) > 0.5f)) || (command->waitPolicy <= 0 && !(GetMnrBProgress(owner, 2) > 0.9f))))
        owner = nullptr;
    points = line->areaPoints;
    exitX = points[0].x;
    exitY = points[0].y;
    exitZ = points[0].z;
    terminalX = points[6].x;
    terminalY = points[6].y;
    terminalZ = points[6].z;
    if (owner) {
        const Vector3 *local;
        float x;
        float z;
        float sine;
        float cosine;
        x = line->areaPoints[3].x;
        z = line->areaPoints[3].z;
        sine = SinFixed(owner->desiredPathYaw);
        cosine = CosFixed(owner->desiredPathYaw);
        ownerX = SHEN_FMA(cosine, x, z * sine) + owner->pos.x;
        ownerZ = (cosine * z - sine * x) + owner->pos.z;
        if (command->waitPolicy != -2 && command->waitPolicy < 0 && command->waitPolicy >= 5 - line->areaPointCount)
            local = &line->areaPoints[4 - command->waitPolicy];
        else
            local = &line->areaPoints[5];
        x = local->x;
        routeY = local->y;
        z = local->z;
        sine = SinFixed(owner->desiredPathYaw);
        cosine = CosFixed(owner->desiredPathYaw);
        routeX = SHEN_FMA(cosine, x, z * sine) + owner->pos.x;
        routeZ = (cosine * z - sine * x) + owner->pos.z;
    } else {
        ownerX = 65536.0f;
        ownerZ = 65536.0f;
        routeX = 65536.0f;
        routeY = 0.0f;
        routeZ = 65536.0f;
    }
    reservation = cycle->u5.morsReservation;
    if (ownerRunning && unblocked) {
        RestoreCycleGroundTransform(cycle, 0);
        cycle->pos.x = command->position.x;
        cycle->pos.y = command->position.y;
        cycle->pos.z = command->position.z;
        cycle->desiredPathYaw = 0;
        current = 15;
    }
    state = current;
    terminalYaw = ((uint16_t)(((int32_t)((terminalY * 8192.0f) / 45.0f))));
    switch (current) {
    case 0: {
        int32_t deadline;
        MnrbReservation *previous;
        MnrbReservation *next;
        if (!unblocked)
            break;
        if (owner && owner->currentOpcode == CycleOpcode_ScheduleMnrBEntry && owner->morsRequest) {
            state = command->waitPolicy > 0 ? 13 : 15;
            break;
        }
        deadline = command->deadline;
        if (deadline < 0)
            deadline = time - deadline;
        if (command->waitPolicy > 0) {
            previous = entry->reservations;
            if (!previous)
                next = nullptr;
            else if (((MobjCycle *)(previous->owner))->morsCommandArg->waitPolicy < 1) {
                next = previous;
                previous = nullptr;
            } else {
                while (previous->next && ((MobjCycle *)(previous->next->owner))->morsCommandArg->waitPolicy > 0)
                    previous = previous->next;
                next = previous->next;
            }
            reservation = AllocateMnrbReservation();
            ++entry->reservationCount;
            reservation->previous = previous;
            reservation->next = next;
            reservation->owner = cycle;
            reservation->seatOrderKey = deadline;
            reservation->seatPosition.x = cycle->pos.x;
            reservation->seatPosition.y = cycle->pos.y;
            reservation->seatPosition.z = cycle->pos.z;
            if (previous)
                previous->next = reservation;
            else
                entry->reservations = reservation;
            if (next)
                next->previous = reservation;
            cycle->u5.morsReservation = reservation;
            state = 1;
        } else {
            cycle->scheduledTriggerTime = 500;
            previous = entry->reservations;
            if (previous)
                while (previous->next)
                    previous = previous->next;
            reservation = AllocateMnrbReservation();
            ++entry->reservationCount;
            reservation->previous = previous;
            reservation->next = nullptr;
            reservation->owner = cycle;
            reservation->seatOrderKey = deadline;
            reservation->seatPosition.x = 0.0f;
            reservation->seatPosition.y = 0.0f;
            reservation->seatPosition.z = 0.0f;
            if (previous)
                previous->next = reservation;
            else
                entry->reservations = reservation;
            cycle->u5.morsReservation = reservation;
            state = 8;
        }
        break;
    }
    case 1:
        if (!TickPositionAndHeadingMove(cycle, active)) {
            float x = cycle->pos.x - ownerX;
            float z = cycle->pos.z - ownerZ;
            if (SHEN_FABS(x) < 1.1920929e-07f)
                x = 0.0f;
            if (SHEN_FABS(z) < 1.1920929e-07f)
                z = 0.0f;
            state = CalculatePlanarMagnitude(x, z) < 0.099999994f ? 6 : 2;
        } else if (unblocked && cycle->workFloat4C < 0.0f) {
            if (owner)
                cycle->workFloat4C = 1.0f;
            else {
                float x;
                float z;
                RestoreCycleGroundTransform(cycle, 0);
                x = cycle->pos.x - cycle->moveTargetPos.x;
                z = cycle->pos.z - cycle->moveTargetPos.z;
                if (SHEN_FABS(x) < 1.1920929e-07f)
                    x = 0.0f;
                if (SHEN_FABS(z) < 1.1920929e-07f)
                    z = 0.0f;
                exitX -= x;
                exitZ -= z;
                state = 13;
            }
        }
        break;
    case 2:
        ((MnrbCycleFlagBits *)(&cycle->flags))->reserved27 = 0;
        if (!unblocked)
            break;
        if (character)
            MOTM_SetActive(character, 1);
        state = reservation && reservation->seatOrderKey > time ? 1 : 13;
        break;
    case 6: {
        const float length = ((float)(MOTN_GetFrameCountFromAnimId(cycle->activeAnimId)));
        float progress = length;
        if (character && motion && length > 127.0f) {
            const float opacity = character->renderOpacity;
            float fraction;
            progress = MOTI_GetCameraPresetMetric(motion);
            if (SHEN_FABS(length - 127.0f) < 1.1920929e-07f)
                fraction = 0.099999994f;
            else {
                fraction = (progress - 127.0f) / (length - 127.0f);
                if (SHEN_FABS(fraction) < 1.1920929e-07f)
                    fraction = 0.0f;
            }
            fraction = 1.0f - fraction;
            if (fraction > opacity)
                fraction = opacity;
            if (fraction < 0.0f)
                fraction = 0.0f;
            character->renderOpacity = fraction;
        }
        if (progress > length * 0.59999996f && reservation) {
            RemoveMnrbReservation(entry, reservation);
            reservation = nullptr;
            cycle->u5.morsReservation = nullptr;
        }
        if (!motion || MOTI_IsAnimationComplete(motion)) {
            cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
            cycle->pos.x = 1000.0f;
            cycle->pos.y = 0.0f;
            cycle->pos.z = 1000.0f;
            state = 15;
        }
        break;
    }
    case 8:
        if (owner && reservation && reservation->seatOrderKey > time &&
            (!reservation->previous || !reservation->previous->owner ||
                ((MobjCycle *)(reservation->previous->owner))->morsCommandArg->waitPolicy > 0 ||
                ((uint16_t)(((MobjCycle *)(reservation->previous->owner))->morsCommandStatus)) >= 11)) {
            cycle->pos.x = routeX;
            cycle->pos.z = routeZ;
            cycle->desiredPathYaw = ((uint16_t)(((int32_t)((routeY * 8192.0f) / 45.0f)))) + owner->desiredPathYaw;
            if (active)
                cycle->pos.y = MapProbe_UpdateIntersectionStateAtPoint(&cycle->pos);
            cycle->activeAnimId = command->waitAnimations[0];
            cycle->u3.u.morsMotionCursor = 0.0f;
            state = 9;
        } else if (!reservation || reservation->seatOrderKey <= time) {
            cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
            cycle->pos.x = terminalX;
            cycle->pos.y = 0.0f;
            cycle->pos.z = terminalZ;
            cycle->desiredPathYaw = terminalYaw;
            state = 15;
        }
        break;
    case 9: {
        float length;
        Vector3 root;
        float sine;
        float cosine;
        if (SHEN_FABS(cycle->moveConfig->motionRadiusTimingScalar) < 1.1920929e-07f)
            cycle->u3.u.morsMotionCursor = SHEN_FMA(((float)(((int32_t)(g_frameVblankInterval)))), 0.5f, cycle->u3.u.morsMotionCursor);
        else
            cycle->u3.u.morsMotionCursor =
                SHEN_FMA(((float)(((int32_t)(g_frameVblankInterval)))), cycle->moveConfig->motionRadiusTimingScalar / 2.0f, cycle->u3.u.morsMotionCursor);
        length = ((float)(MOTN_GetFrameCountFromAnimId(cycle->activeAnimId)));
        MOTN_ReadRootPositionAtFrame_Vector3Ptr(command->waitAnimations[0], cycle->moveConfig->anchorGroupCode,
            (cycle->u3.u.morsMotionCursor > length ? length : cycle->u3.u.morsMotionCursor), &root);
        sine = SinFixed(cycle->desiredPathYaw);
        cosine = CosFixed(cycle->desiredPathYaw);
        cycle->pos.x = SHEN_FMA(sine, root.z, cosine * root.x) + routeX;
        cycle->pos.z = (cosine * root.z - sine * root.x) + routeZ;
        if (active) {
            root.y = cycle->pos.y;
            cycle->pos.y = MapProbe_UpdateIntersectionStateAtPoint(&root);
        } else
            cycle->pos.y = 0.0f;
        if (motion && character) {
            MOTM_SetActive(character, 1);
            CHAR_SetWorldYaw(character, cycle->desiredPathYaw);
            CHAR_SetWorldPosition(character, &cycle->pos);
            motion->scriptStartFrame = cycle->u3.u.morsMotionCursor;
            MOTI_SetPendingAnimation(motion, command->waitAnimations[0]);
        }
        if (cycle->u3.u.morsMotionCursor > length) {
            Vector3 probe;
            probe.x = terminalX;
            target.position.x = terminalX;
            probe.y = cycle->pos.y;
            probe.z = terminalZ;
            target.position.z = terminalZ;
            if (active)
                target.position.y = MapProbe_UpdateIntersectionStateAtPoint(&probe);
            else
                target.position.y = probe.y;
            target.yaw = terminalYaw;
            state = BeginPositionAndHeadingMove(cycle, &target, active, cycle->moveConfig->motionParamIds[0], 30.0f) ? 11 : 15;
        }
        break;
    }
    case 11:
        if (!TickPositionAndHeadingMove(cycle, active))
            state = 15;
        else
            cycle->workFloat4C = 1.0f;
        break;
    case 13:
        if (!TickPositionAndHeadingMove(cycle, active))
            ++state;
        break;
    case 14:
        ((MnrbCycleFlagBits *)(&cycle->flags))->reserved31 = 1;
        ((MnrbCycleFlagBits *)(&cycle->flags))->steerMapFacing = 1;
        if (!TickPositionAndHeadingMove(cycle, active))
            ++state;
        break;
    case 15:
        if (reservation) {
            RemoveMnrbReservation(entry, reservation);
            reservation = nullptr;
            cycle->u5.morsReservation = nullptr;
        }
        cycle->modeValue = cycle->morsRequest;
        if (unblocked)
            done = 1;
        break;
    default:
        break;
    }
    exitYaw = ((uint16_t)(((int32_t)((exitY * 8192.0f) / 45.0f))));
    if (current != state) {
        do {
            entered = state;
            if (state == 1) {
                if (ComputeMnrbBusQueuePoint(&target.position.x, &target.position.z, &target.yaw, reservation, line)) {
                    uint16_t animation;
                    Vector3 probe;
                    if (SHEN_FABS(target.position.x - ownerX) < 1.1920929e-07f && SHEN_FABS(target.position.z - ownerZ) < 1.1920929e-07f)
                        animation = finalAnimation;
                    else
                        animation = cycle->moveConfig->motionParamIds[0];
                    reservation->seatPosition.x = target.position.x;
                    probe.x = target.position.x;
                    probe.y = cycle->pos.y;
                    reservation->seatPosition.z = target.position.z;
                    probe.z = target.position.z;
                    if (active)
                        target.position.y = MapProbe_UpdateIntersectionStateAtPoint(&probe);
                    else
                        target.position.y = probe.y;
                    if (!BeginPositionAndHeadingMove(cycle, &target, active, animation, 16.0f)) {
                        state = 2;
                        entered = state;
                    }
                } else {
                    entered = 0;
                    state = 2;
                }
            } else if (state == 2) {
                uint16_t animation;
                if (!unblocked)
                    continue;
                if (SHEN_FABS(cycle->pos.x - ownerX) < 1.1920929e-07f && SHEN_FABS(cycle->pos.z - ownerZ) < 1.1920929e-07f) {
                    animation = finalAnimation;
                    state = 6;
                    entered = state;
                } else {
                    MotionInformationWork *const playing = cycle->mot;
                    if (playing && !MOTI_IsAnimationComplete(playing))
                        continue;
                    animation = waitAnimation;
                }
                if (character && motion) {
                    if (animation != cycle->activeAnimId)
                        freeTalkConv_SetMoveAndFacingConstraint(
                            character, &cycle->pos, cycle->desiredPathYaw, animation, 0.0f, cycle->moveConfig->motionRadiusTimingScalar, 0.0f, 0);
                    else {
                        MOTI_SetPlaybackRate(motion, cycle->moveConfig->motionRadiusTimingScalar);
                        MOTI_SetPendingAnimation(motion, animation);
                    }
                }
                cycle->activeAnimId = animation;
            } else if (state == 13) {
                target.position.x = cycle->pos.x + exitX;
                target.position.z = cycle->pos.z + exitZ;
                target.position.y = cycle->pos.y;
                target.yaw = exitYaw;
                if (!BeginPositionAndHeadingMove(cycle, &target, active, cycle->moveConfig->motionParamIds[0], 65536.0f))
                    state = 14;
                if (reservation) {
                    RemoveMnrbReservation(entry, reservation);
                    cycle->u5.morsReservation = nullptr;
                    reservation = nullptr;
                }
            } else if (state == 14) {
                target.position.x = command->position.x;
                target.position.y = command->position.y;
                target.position.z = command->position.z;
                target.yaw = 0;
                if (!BeginPositionAndHeadingMove(cycle, &target, active, cycle->moveConfig->motionParamIds[0], 65536.0f))
                    state = 15;
            }
        } while (entered != state);
    }
    cycle->morsCommandStatus = ((uint16_t)(state));
    return done;
}

static uint32_t BeginMnrbBusStopUse(MobjCycle *cycle, const MnrbUseCommand *command, int32_t active, int32_t time) {
    MnrbRuntimeEntry *entry;
    uint32_t result;
    if (cycle->areaID == g_areaIdCopy) {
        cycle->morsCommandStatus = 0;
        entry = FindMnrbRuntimeEntry(command->owner);
        cycle->morsCommandArg = command;
        cycle->morsEntry = entry;
        cycle->u5.morsReservation = nullptr;
        if (entry && entry->line && entry->line->ownerTokenCount)
            cycle->u4.morsLinkedOwner = FindCycleByIdentifier(SHEN_NAME_VALUE(entry->line->ownerTokens[0]));
        else
            cycle->u4.morsLinkedOwner = nullptr;
        if (command->waitPolicy > 0) {
            cycle->modeValue = 0;
            StartDoorFacingHandoff_MobjCycle(cycle);
            result = 0;
        } else {
            cycle->morsRequest = cycle->modeValue;
            cycle->modeValue = 0;
            result = TickMnrbBusStopUse(cycle, active, time);
        }
    } else
        result = 1;
    return result;
}

uint32_t InitializeMnrBOwner(MobjCycle *cycle, const uint32_t *command, int32_t unused0, int32_t unused1) {
    Vector3 player;
    float dx;
    float dz;
    int32_t mask;
    MnrbReservation *reservation;
    MnrbRuntimeEntry *entry;
    const MnrbUseCommand *const use = ((const MnrbUseCommand *)(command));
    ((MnrbCycleFlagBits *)(&cycle->flags))->reserved27 = 0;
    entry = FindMnrbRuntimeEntry(use->owner);
    cycle->morsEntry = entry;
    cycle->morsCommandArg = use;
    cycle->morsDeadlineTime = 0;
    cycle->scheduledTriggerTime = -use->waitPolicy;
    cycle->morsRequest = 0;
    mask = 0;
    CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &player);
    dx = player.x - entry->line->areaPoints[1].x;
    dz = player.z - entry->line->areaPoints[1].z;
    if (SHEN_FABS(dx) < 1.1920929e-07f)
        dx = 0.0f;
    if (SHEN_FABS(dz) < 1.1920929e-07f)
        dz = 0.0f;
    if (CalculatePlanarMagnitude(dx, dz) < entry->line->ownerPoints[0].x && cycle->scheduledTriggerTime)
        mask = 1;
    if (entry && entry->reservations)
        for (reservation = entry->reservations; mask < 3 && reservation; reservation = reservation->next)
            if (reservation->owner && ((const MobjCycle *)(reservation->owner))->currentOpcode == CycleOpcode_UseMnrBEntry &&
                SHEN_NAME_VALUE(((const MobjCycle *)(reservation->owner))->morsCommandArg->owner) == SHEN_NAME_VALUE(use->owner) &&
                ((uint16_t)(((const MobjCycle *)(reservation->owner))->morsCommandStatus)) < 13) {
                if (((const MobjCycle *)(reservation->owner))->morsCommandArg->waitPolicy > 0)
                    mask |= 1;
                else
                    mask |= 2;
            }
    if (mask) {
        cycle->morsCommandStatus = 3;
        SetMorsSoundGates(cycle, (mask & 1) != 0, (mask & 2) != 0);
    } else {
        cycle->morsCommandStatus = 15;
    }
    return 0;
}

uint32_t TickMnrbBusStopOwner(MobjCycle *cycle, int32_t unused0, int32_t time) {
    MnrbRuntimeEntry *entry;
    MnrbReservation *reservation;
    const Vector3 *endpoint;
    Vector3 player;
    float distance;
    uint32_t gates;
    ((MnrbCycleFlagBits *)(&cycle->flags))->reserved27 = 0;
    entry = cycle->morsEntry;
    if (!entry)
        return 1;
    if (((uint16_t)(cycle->morsCommandStatus)) != 3)
        return 1;
    gates = 0;
    for (reservation = entry->reservations; gates < 3 && reservation; reservation = reservation->next) {
        const MobjCycle *const client = ((const MobjCycle *)(reservation->owner));
        if (client->currentOpcode == CycleOpcode_UseMnrBEntry && ((uint16_t)(client->morsCommandStatus)) < 13) {
            if (client->morsCommandArg->waitPolicy > 0)
                gates |= 1;
            else
                gates |= 2;
        }
    }
    CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &player);
    endpoint = &entry->line->areaPoints[1];
    if (SHEN_FABS(player.x - endpoint->x) < 1.1920929e-07f) {
        if (SHEN_FABS(player.z - endpoint->z) < 1.1920929e-07f)
            distance = 0.0f;
        else
            distance = player.z - endpoint->z;
    } else if (SHEN_FABS(player.z - endpoint->z) < 1.1920929e-07f)
        distance = player.x - endpoint->x;
    else
        distance = CalculatePlanarMagnitude(player.x - endpoint->x, player.z - endpoint->z);
    if (gates & 1) {
        if (cycle->scheduledTriggerTime > 0)
            cycle->scheduledTriggerTime = time - cycle->scheduledTriggerTime;
    } else if (distance < entry->line->ownerPoints[0].x) {
        if (cycle->scheduledTriggerTime < 0 || time < cycle->scheduledTriggerTime)
            gates |= 1;
        if (cycle->scheduledTriggerTime < 0)
            cycle->scheduledTriggerTime = time - cycle->scheduledTriggerTime;
    }
    if (distance < entry->line->ownerPoints[0].x && GetMnrBProgress(cycle, 1) > 0.19999999f)
        cycle->morsDeadlineTime = cycle->scheduledTriggerTime;
    else
        cycle->morsDeadlineTime = 0;
    SetMorsSoundGates(cycle, (gates & 1) || cycle->morsRequest, (gates & 2) != 0);
    if (!(gates & 3) && SHEN_FABS(GetMnrBProgress(cycle, 1)) < 1.1920929e-07f && SHEN_FABS(GetMnrBProgress(cycle, 2)) < 1.1920929e-07f)
        return 1;
    return 0;
}

void ClampPointToMnrbSegment(float *x, float *z, float x0, float z0, float x1, float z1) {
    const float dx = x1 - x0;
    const float dz = z1 - z0;
    const float length = CalculatePlanarMagnitude(dx, dz);
    float rx;
    float rz;
    if (SHEN_FABS(length) < 1.1920929e-07f) {
        rx = x0;
        rz = z0;
    } else {
        const float inverse = 1.0f / length;
        const float az = dz * inverse;
        const float ax = dx * inverse;
        float px = *x - x0;
        float pz = *z - z0;
        float projection;
        if (SHEN_FABS(px) < 1.1920929e-07f)
            px = 0;
        if (SHEN_FABS(pz) < 1.1920929e-07f)
            pz = 0;
        projection = SHEN_FMA(px, ax, pz * az);
        if (projection < 0) {
            rx = x0;
            rz = z0;
        } else if (projection > length) {
            rx = x1;
            rz = z1;
        } else {
            rx = SHEN_FMA(projection, ax, x0);
            rz = SHEN_FMA(projection, az, z0);
        }
    }
    *x = rx;
    *z = rz;
}

bool FindMnrbSeatInterval(float *start, float *end, int32_t *startFree, int32_t *endFree, float selfWidth, float clearance, float axisZ, float axisX, float originX,
    float originZ, const MnrbReservation *reservation) {
    bool validRight;
    bool validLeft;
    float projection;
    float z;
    float x;
    float width;
    int32_t rightEndFree;
    int32_t leftStartFree;
    int32_t rightStartFree;
    int32_t leftEndFree;
    float leftStart;
    float leftEnd;
    float rightStart;
    float rightEnd;
    if (reservation) {
        x = reservation->seatPosition.x - originX;
        z = reservation->seatPosition.z - originZ;
        width = ((const MobjCycle *)(reservation->owner))->steeringHalfWidth + 0.19999999f;
        if (!(width > selfWidth))
            width = selfWidth;
        if (SHEN_FABS(x) < 1.1920929e-07f)
            x = 0;
        if (SHEN_FABS(z) < 1.1920929e-07f)
            z = 0;
        projection = SHEN_FMA(x, axisX, z * axisZ);
        if (*start > projection || projection > *end)
            return false;
        leftStart = *start;
        leftEnd = projection - width;
        rightStart = projection + width;
        rightEnd = *end;
        leftStartFree = *startFree;
        leftEndFree = 0;
        rightStartFree = 0;
        leftEndFree = *endFree;
        validLeft = !(leftStart > leftEnd) &&
            FindMnrbSeatInterval(&leftStart, &leftEnd, &leftStartFree, &leftEndFree, selfWidth, clearance, axisZ, axisX, originX, originZ, reservation->next);
        validRight = !(rightStart > rightEnd) &&
            FindMnrbSeatInterval(&rightStart, &rightEnd, &rightStartFree, &rightEndFree, selfWidth, clearance, axisZ, axisX, originX, originZ, reservation->next);
        if (validLeft && validRight) {
            if (leftEnd - leftStart > rightEnd - rightStart) {
                *start = leftStart;
                *end = leftEnd;
                *startFree = leftStartFree;
                *endFree = leftEndFree;
            } else {
                *start = rightStart;
                *end = rightEnd;
                *startFree = rightStartFree;
                *endFree = rightEndFree;
            }
        } else if (validLeft) {
            *start = leftStart;
            *end = leftEnd;
            *startFree = leftStartFree;
            *endFree = leftEndFree;
        } else if (validRight) {
            *start = rightStart;
            *end = rightEnd;
            *startFree = rightStartFree;
            *endFree = rightEndFree;
        }
        return validLeft || validRight;
    } else {
        const float length = *end - *start;
        if (*startFree && *endFree)
            return true;
        if ((*startFree || *endFree) && length > clearance)
            return true;
        return length > clearance * 2.0f;
    }
}

bool FindMnrbCounterSeat(float *outX, float *outZ, int32_t *outYaw, const MnrbReservation *reservations, float halfWidth, const MnrbLine *line) {
    const Vector3 *points;
    float firstX;
    float firstZ;
    float x;
    float z;
    float resultX;
    float resultZ;
    int32_t yaw;
    bool result;
    points = line->areaPoints;
    firstX = points[0].x;
    x = firstX - points[1].x;
    firstZ = points[0].z;
    z = firstZ - points[1].z;
    if (SHEN_FABS(x) < 1.1920929e-07f)
        x = 0;
    if (SHEN_FABS(z) < 1.1920929e-07f)
        z = 0;
    if (SHEN_FABS(x) < 1.1920929e-07f && SHEN_FABS(z) < 1.1920929e-07f) {
        resultX = firstX;
        resultZ = firstZ;
        result = !reservations;
        yaw = 0;
    } else {
        int32_t startFree;
        float start;
        int32_t endFree;
        float end;
        float axisZ;
        float clearance;
        float length;
        float inverse;
        yaw = ((int32_t)(ArcTan2Fixed(x, z))) + 0x4000;
        clearance = halfWidth > line->radius + 0.19999999f ? halfWidth : line->radius + 0.19999999f;
        length = CalculatePlanarMagnitude(x, z);
        inverse = 1.0f / length;
        axisZ = -(z * inverse);
        start = 0;
        z = -(x * inverse);
        end = length;
        startFree = 1;
        endFree = 1;
        result = FindMnrbSeatInterval(&start, &end, &startFree, &endFree, line->radius, clearance, axisZ, z, firstX, firstZ, reservations);
        if (!result)
            return result;
        if ((startFree && endFree) || (!startFree && !endFree))
            x = SHEN_FMA(0.5f, end - start, start);
        else if (startFree)
            x = start;
        else if (endFree)
            x = end;
        resultX = SHEN_FMA(x, z, firstX);
        resultZ = SHEN_FMA(x, axisZ, firstZ);
    }
    if (result) {
        *outX = resultX;
        *outZ = resultZ;
        *outYaw = yaw;
    }
    return result;
}

static uint32_t BeginMnrbCounterUse(MobjCycle *cycle, const MnrbUseCommand *command, int32_t active, int32_t time) {
    cycle->morsCommandArg = command;
    cycle->u6.morsClientState = 0;
    cycle->u5.morsReservation = nullptr;
    cycle->morsEntry = FindMnrbRuntimeEntry(command->owner);
    cycle->u4.morsAuxOffsetOrState = ((int32_t)(cycle->modeValue));
    cycle->morsCommandStatus = 0x10000;
    if (cycle->modeValue) {
        StartDoorFacingHandoff_MobjCycle(cycle);
        cycle->modeValue = 0;
    }
    return 0;
}

uint32_t TickMnrbCounterUse(MobjCycle *cycle, int32_t active, int32_t time) {
    Character *character;
    MotionInformationWork *motion;
    MnrbRuntimeEntry *entry;
    const MnrbUseCommand *command;
    const MnrbLine *line;
    bool unblocked;
    uint16_t waiting;
    uint16_t served;
    uint16_t animation;
    uint16_t state;
    MnrbReservation *reservation;
    uint32_t done;
    if (active) {
        character = cycle->obj;
        motion = cycle->mot;
    } else {
        motion = nullptr;
        character = nullptr;
    }
    entry = cycle->morsEntry;
    command = cycle->morsCommandArg;
    if (!entry)
        return 1;
    done = 0;
    unblocked = !character || !charaHasBlockingTPMRequest(character);
    line = entry->line;
    waiting = ((uint16_t)(command->waitAnimations[((int32_t)(RandomInt())) % 2]));
    served = ((uint16_t)(command->servedAnimation));
    if (!waiting)
        waiting = cycle->moveConfig->motionParamIds[0];
    if (!served)
        served = cycle->moveConfig->motionParamIds[0];
    state = ((uint16_t)(cycle->morsCommandStatus));
    reservation = cycle->u5.morsReservation;
    switch (state) {
    case 0: {
        bool open;
        int32_t until;
        Vector3 point;
        CyclePositionAndYaw target;
        MnrbReservation *added;
        MnrbReservation *last;
        if (!unblocked)
            break;
        open = line->ownerTokenCount < 2 || GetShutterStateByName(line->ownerTokens[1]) == 2;
        until = command->deadline;
        if (until < 0)
            until = time - until;
        if (until > time && open && entry->reservationCount < command->waitPolicy &&
            FindMnrbCounterSeat(&target.position.x, &target.position.z, &target.yaw, entry->reservations, cycle->steeringHalfWidth, line)) {
            point.x = target.position.x;
            point.y = cycle->pos.y;
            point.z = target.position.z;
            target.position.y = mapUpdateIntersectionStateAtLocalPoint(&point);
            added = AllocateMnrbReservation();
            ++entry->reservationCount;
            last = entry->reservations;
            if (last) {
                while (last->next)
                    last = last->next;
                last->next = added;
            } else
                entry->reservations = added;
            added->previous = last;
            added->next = nullptr;
            added->owner = cycle;
            added->seatOrderKey = until;
            added->seatPosition = target.position;
            cycle->u5.morsReservation = added;
            state = BeginPositionAndHeadingMove(cycle, &target, active, waiting, 65536) ? 1 : 2;
        } else
            state = 4;
        break;
    }
    case 1:
        if (!TickPositionAndHeadingMove(cycle, active))
            state = 2;
        else if (reservation && reservation->seatOrderKey < time) {
            RestoreCycleGroundTransform(cycle, 1);
            state = 4;
        } else if (cycle->workFloat4C < 0)
            state = 4;
        break;
    case 2:
        if (!reservation || (!cycle->u6.morsClientState && reservation->seatOrderKey < time)) {
            state = 4;
            break;
        }
        if (unblocked && cycle->u6.morsClientState == 2) {
            animation = served;
            state = 3;
        } else if (!cycle->mot || MOTI_IsAnimationComplete(cycle->mot))
            animation = waiting;
        else
            animation = 0;
        if (character)
            MOTM_SetActive(character, 1);
        if (animation) {
            if (character && motion) {
                if (cycle->activeAnimId == animation) {
                    MOTI_SetPlaybackRate(motion, cycle->moveConfig->motionRadiusTimingScalar);
                    MOTI_SetPendingAnimation(motion, animation);
                } else
                    freeTalkConv_SetMoveAndFacingConstraint(
                        character, &cycle->pos, cycle->desiredPathYaw, animation, 0, cycle->moveConfig->motionRadiusTimingScalar, 0, 0);
            }
            cycle->activeAnimId = animation;
        }
        break;
    case 3:
        if (!cycle->mot || MOTI_IsAnimationComplete(cycle->mot)) {
            cycle->u6.morsClientState = 0;
            state = 4;
        }
        break;
    case 4:
        if (reservation) {
            RemoveMnrbReservation(entry, reservation);
            cycle->u5.morsReservation = nullptr;
        }
        cycle->modeValue = ((uint32_t)(cycle->u4.morsAuxOffsetOrState));
        done = unblocked;
        break;
    }
    cycle->morsCommandStatus = 0x10000U | state;
    return done;
}

uint32_t InitializeMnrBWait(MobjCycle *cycle, const uint32_t *command, int32_t unused0, int32_t unused1) {
    cycle->morsCommandArg = ((const MnrbUseCommand *)(command));
    cycle->morsCommandStatus = 0x10000;
    return 0;
}

uint32_t TickMnrbCounterOwner(MobjCycle *cycle, int32_t active, int32_t time) {
    Character *character;
    MotionInformationWork *motion;
    const MnrbScheduleCommand *command;
    MnrbRuntimeEntry *entry;
    const MnrbLine *line;
    const Vector3 *points;
    int32_t deadline;
    uint32_t done;
    bool unblocked;
    uint16_t waiting;
    uint16_t serve;
    uint16_t animation;
    float firstX;
    float firstZ;
    float secondX;
    float secondZ;
    float dx;
    float dz;
    float length;
    int32_t yaw;
    MnrbReservation *client;
    uint32_t state;
    CyclePositionAndYaw target;
    Vector3 point;
    if (active) {
        character = cycle->obj;
        motion = cycle->mot;
    } else {
        motion = nullptr;
        character = nullptr;
    }
    cycle->u7.selectedMotionToken = cycle->moveConfig->motionParamIds[3];
    command = ((const MnrbScheduleCommand *)(cycle->morsCommandArg));
    entry = FindMnrbRuntimeEntry(command->owner);
    deadline = ((int32_t)(cycle->morsDeadlineTime));
    if (cycle->mot && !MOTI_IsAnimationComplete(cycle->mot))
        return 0;
    if (!entry)
        return 1;
    unblocked = !character || !charaHasBlockingTPMRequest(character);
    line = entry->line;
    waiting = ((uint16_t)(command->animations[((int32_t)(RandomInt())) % 2]));
    serve = ((uint16_t)(command->animations[2]));
    if (!waiting)
        waiting = cycle->moveConfig->motionParamIds[0];
    if (!serve)
        serve = cycle->moveConfig->motionParamIds[0];
    points = line->ownerPoints;
    state = cycle->morsCommandStatus;
    firstX = points[0].x;
    firstZ = points[0].z;
    secondX = points[1].x;
    secondZ = points[1].z;
    dx = secondX - firstX;
    dz = secondZ - firstZ;
    if (SHEN_FABS(dx) < 1.1920929e-07f)
        dx = 0;
    if (SHEN_FABS(dz) < 1.1920929e-07f)
        dz = 0;
    length = CalculatePlanarMagnitude(dx, dz);
    if (SHEN_FABS(length) < 1.1920929e-07f) {
        float x = firstX - line->areaPoints[0].x;
        float z = firstZ - line->areaPoints[0].z;
        if (SHEN_FABS(x) < 1.1920929e-07f)
            x = 0;
        if (SHEN_FABS(z) < 1.1920929e-07f)
            z = 0;
        yaw = ((int32_t)(ArcTan2Fixed(x, z)));
        dz = 0;
        dx = 0;
        length = 0;
    } else {
        float inverse;
        yaw = ((int32_t)(ArcTan2Fixed(-dx, -dz))) + 0x4000;
        inverse = 1.0f / length;
        dz *= inverse;
        dx *= inverse;
    }
    client = entry->reservations;
    while (client && ((uint16_t)(((MobjCycle *)(client->owner))->morsCommandStatus)) != 2)
        client = client->next;
    done = 0;
    switch (((uint16_t)(state))) {
    case 0: {
        int32_t until;
        if (!unblocked)
            break;
        until = command->deadline;
        if (until < 0)
            until = time - until;
        cycle->u5.morsServedClient = nullptr;
        cycle->morsDeadlineTime = until;
        if ((until <= time || ((uint32_t)(line->activeTimeStart)) > ((uint32_t)(time)) || ((uint32_t)(line->activeTimeEnd)) < ((uint32_t)(time))) &&
            !entry->reservations) {
            state = 15;
            break;
        }
        target.yaw = yaw;
        length *= 0.5f;
        target.position.x = point.x = SHEN_FMA(length, dx, firstX);
        target.position.z = point.z = SHEN_FMA(length, dz, firstZ);
        point.y = cycle->pos.y;
        target.position.y = mapUpdateIntersectionStateAtLocalPoint(&point);
        state = BeginPositionAndHeadingMove(cycle, &target, active, waiting, 65536) ? 1 : 2;
        break;
    }
    case 1:
    case 3:
        if (!TickPositionAndHeadingMove(cycle, active))
            state = 2;
        break;
    case 2:
        if (character) {
            CHAR_GetPosition(character, &cycle->pos);
            cycle->desiredPathYaw = ((int16_t)(charaGetWorldYaw(character)));
            MOTM_SetActive(character, 1);
        }
        if (unblocked && !client && deadline < time)
            state = 15;
        else if (unblocked && client) {
            float x;
            float z;
            point.x = client->seatPosition.x;
            point.z = client->seatPosition.z;
            ((MobjCycle *)(client->owner))->u6.morsClientState = 1;
            cycle->u5.morsServedClient = ((MobjCycle *)(client->owner));
            ClampPointToMnrbSegment(&point.x, &point.z, firstX, firstZ, secondX, secondZ);
            target.position.x = point.x;
            target.position.z = point.z;
            target.position.y = cycle->pos.y;
            x = target.position.x - client->seatPosition.x;
            z = target.position.z - client->seatPosition.z;
            if (SHEN_FABS(x) < 1.1920929e-07f)
                x = 0;
            if (SHEN_FABS(z) < 1.1920929e-07f)
                z = 0;
            if (SHEN_FABS(x) < 1.1920929e-07f && SHEN_FABS(z) < 1.1920929e-07f)
                target.yaw = cycle->desiredPathYaw;
            else
                target.yaw = ((int32_t)(ArcTan2Fixed(x, z)));
            if (BeginPositionAndHeadingMove(cycle, &target, active, serve, 65536))
                state = 4;
            else {
                ((MobjCycle *)(client->owner))->u6.morsClientState = 2;
                state = 5;
            }
        } else if (unblocked) {
            float distance;
            float x;
            float z;
            distance = length * RandomFloat();
            point.x = target.position.x = SHEN_FMA(distance, dx, firstX);
            point.y = cycle->pos.y;
            point.z = target.position.z = SHEN_FMA(distance, dz, firstZ);
            x = cycle->pos.x - firstX;
            z = cycle->pos.z - firstZ;
            if (SHEN_FABS(x) < 1.1920929e-07f)
                x = 0;
            if (SHEN_FABS(z) < 1.1920929e-07f)
                z = 0;
            distance -= CalculatePlanarMagnitude(x, z);
            animation = waiting;
            if (((int32_t)(RandomInt())) % 2 && active == 1 && (distance > 0.9f || distance < -0.9f)) {
                target.position.y = mapUpdateIntersectionStateAtLocalPoint(&point);
                target.yaw = yaw;
                if (BeginPositionAndHeadingMove(cycle, &target, active, waiting, 65536)) {
                    animation = 0;
                    state = 3;
                }
            }
            if (animation) {
                if (character && motion) {
                    if (cycle->activeAnimId == animation) {
                        MOTI_SetPlaybackRate(motion, cycle->moveConfig->motionRadiusTimingScalar);
                        MOTI_SetPendingAnimation(motion, animation);
                    } else
                        freeTalkConv_SetMoveAndFacingConstraint(character, &cycle->pos, yaw, animation, 0, cycle->moveConfig->motionRadiusTimingScalar, 0, 0);
                }
                cycle->activeAnimId = animation;
            }
        }
        break;
    case 4:
        if (TickPositionAndHeadingMove(cycle, active))
            break;
        if (cycle->u5.morsServedClient) {
            cycle->u5.morsServedClient->u6.morsClientState = 2;
            state = 5;
        } else {
            if (character && motion) {
                if (waiting == MOTI_GetCurrentAnimationId(motion)) {
                    MOTI_SetPlaybackRate(motion, cycle->moveConfig->motionRadiusTimingScalar);
                    MOTI_SetPendingAnimation(motion, waiting);
                } else
                    freeTalkConv_SetMoveAndFacingConstraint(character, &cycle->pos, yaw, waiting, 0, cycle->moveConfig->motionRadiusTimingScalar, 0, 0);
            }
            cycle->activeAnimId = waiting;
            state = 2;
        }
        cycle->u5.morsServedClient = nullptr;
        break;
    case 5:
        if (character && motion) {
            if (waiting == MOTI_GetCurrentAnimationId(motion)) {
                MOTI_SetPlaybackRate(motion, cycle->moveConfig->motionRadiusTimingScalar);
                MOTI_SetPendingAnimation(motion, waiting);
            } else
                freeTalkConv_SetMoveAndFacingConstraint(character, &cycle->pos, yaw, waiting, 0, cycle->moveConfig->motionRadiusTimingScalar, 0, 0);
        }
        cycle->activeAnimId = waiting;
        state = 2;
        break;
    case 15:
        if (!unblocked)
            break;
        if (client)
            state = 2;
        else
            done = 1;
        break;
    }
    cycle->morsCommandStatus = 0x10000U | ((uint16_t)(state));
    return done;
}

void ReplayMnrBWait(MobjCycle *cycle, const uint32_t *command, int32_t time, uint32_t *keepParsing) {
    int32_t trigger;
    int32_t value;
    const MnrbRuntimeEntry *entry;
    const MnrbLine *line;
    *keepParsing = 1;
    entry = FindMnrbRuntimeEntry((shen_name)(command[1]));
    value = ((int32_t)(command[2]));
    if (value > 0)
        trigger = value;
    else
        trigger = time - value;
    line = entry->line;
    if ((uint32_t)time < ((uint32_t)(line->activeTimeStart)) || (uint32_t)time >= ((uint32_t)(line->activeTimeEnd)))
        if (time >= trigger)
            return;
    *keepParsing = 0;
    SetupMnrBSchedule(cycle, command, 0, time);
}

uint32_t TickEntryStateAnimPool(MobjCycle *cycle, int32_t active, int32_t time) {
    uint32_t result;
    int32_t next;
    int32_t index;
    const int32_t count = ((int32_t)(cycle->morsCommandStatus));
    Character *character;
    MotionInformationWork *motion;
    if (active) {
        character = cycle->obj;
        motion = cycle->mot;
    } else {
        motion = nullptr;
        character = nullptr;
    }
    if (character)
        MOTM_SetActive(character, 1);
    index = cycle->u4.morsAuxOffsetOrState;
    if (!motion || !motion || MOTI_IsAnimationComplete(motion) || index == -1) {
        result = time >= cycle->scheduledTriggerTime;
        if (!result && count > 0) {
            const MnrbAnimPoolEntry *entries;
            const MnrbAnimPoolEntry *entry;
            float rate;
            uint32_t animation;
            uint32_t flags;
            entries = ((const MnrbAnimPoolEntry *)(cycle->u2.entryStateCommand[2]));
            if (index == -1)
                next = 0;
            else
                next = (index + ((int32_t)(RandomInt())) % (entries[index].randomSkip + 1) + 1) % count;
            entry = &entries[next];
            rate = entry->rate;
            animation = entry->animation;
            flags = entry->flags;
            if (SHEN_FABS(rate) < 1.1920929e-07f)
                rate = cycle->moveConfig->motionRadiusTimingScalar;
            if (character && motion) {
                const uint32_t pending = ((uint16_t)(animation));
                const uint32_t looped = flags & 0x10000U;
                if (((uint16_t)(cycle->activeAnimId)) != pending)
                    freeTalkConv_SetMoveAndFacingConstraint(character, &cycle->pos, cycle->desiredPathYaw, (looped ? 0x80000000U : 0) | ((uint16_t)(animation)), 0, rate, 0, 0);
                else {
                    if (looped)
                        motion->motionFlags |= 0x80U;
                    MOTI_SetPlaybackRate(motion, rate);
                    MOTI_SetPendingAnimation(motion, pending);
                }
            }
            cycle->activeAnimId = ((uint16_t)(animation));
            cycle->u4.morsAuxOffsetOrState = next;
        }
    } else
        result = 0;
    return result;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void CYCLE_NoOp_5() {
}
#endif

static MnrbReservation *AllocateMnrbReservation() {
    MnrbReservation *reservation = g_mnrbReservations;
    int32_t index;
    if (reservation) {
        index = 0;
        while (reservation->owner) {
            ++index;
            ++reservation;
            if (index >= 144)
                break;
        }
        if (index == 144)
            reservation = nullptr;
    } else {
        reservation = nullptr;
    }
    return reservation;
}

void PruneMnrbReservations(MnrbRuntimeEntry *entry) {
    MnrbReservation *reservation;
    if (!entry)
        return;
    reservation = entry->reservations;
    while (reservation) {
        MnrbReservation *const next = reservation->next;
        const MobjCycle *const owner = ((const MobjCycle *)(reservation->owner));
        if (!owner || owner->currentOpcode != CycleOpcode_UseMnrBEntry)
            RemoveMnrbReservation(entry, reservation);
        reservation = next;
    }
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t CYCLE_ReturnConst_0() {
    return 56;
}
#endif

uint32_t BeginUseMnrbEntry(MobjCycle *cycle, const MnrbUseCommand *command, int32_t active, int32_t time) {
    uint32_t skipped = 1;
    if (!cycle || !command) {
        cycle->morsCommandStatus = 0;
    } else {
        MnrbRuntimeEntry *const entry = FindMnrbRuntimeEntry(command->owner);
        cycle->morsEntry = entry;
        cycle->morsCommandArg = nullptr;
        cycle->u5.morsReservation = nullptr;
        PruneMnrbReservations(entry);
        if (!entry)
            cycle->morsCommandStatus = 0;
        else {
            cycle->morsCommandStatus = entry->line->kind << 16U;
            switch (entry->line->kind) {
            case 0:
                skipped = BeginMnrbBusStopUse(cycle, command, active, time);
                break;
            case 1:
                skipped = BeginMnrbCounterUse(cycle, command, active, time);
                break;
            case 3:
                skipped = BeginMnrbQueueUse(cycle, command, active, time);
                break;
            }
        }
    }
    if (skipped && cycle)
        cycle->currentOpcode = CycleOpcode_AdvanceScript;
    return 0x38;
}

uint32_t TickUseMnrbEntry(MobjCycle *cycle, int32_t active, int32_t time) {
    uint32_t done;
    if (cycle) {
        PruneMnrbReservations(cycle->morsEntry);
        switch (((int16_t)(cycle->morsCommandStatus >> 16U))) {
        case 0:
            done = TickMnrbBusStopUse(cycle, active, time);
            break;
        case 1:
            done = TickMnrbCounterUse(cycle, active, time);
            break;
        case 3:
            done = TickMnrbQueueUse(cycle, active, time);
            break;
        default:
            done = 1;
            break;
        }
        if (done && cycle->morsEntry && cycle->u5.morsReservation) {
            RemoveMnrbReservation(cycle->morsEntry, cycle->u5.morsReservation);
            cycle->morsEntry = nullptr;
            cycle->u5.morsReservation = nullptr;
        }
    } else
        done = 1;
    return done;
}

uint32_t ReplayUseMnrBEntry(MobjCycle *unused0, const uint32_t *unused1, int32_t unused2, uint32_t *keepParsing) {
    *keepParsing = 1;
    return 0x38;
}

uint32_t SetupMnrBSchedule(MobjCycle *cycle, const uint32_t *command, int32_t active, int32_t time) {
    uint32_t advance = 0;
    if (cycle && command) {
        MnrbRuntimeEntry *const entry = FindMnrbRuntimeEntry((shen_name)(command[1]));
        if (entry) {
            cycle->morsEntry = entry;
            PruneMnrbReservations(entry);
            if (entry && entry->line) {
                cycle->morsCommandStatus = entry->line->kind << 16U;
                cycle->morsDeadlineTime = command[2];
                cycle->u5.morsReservation = nullptr;
                switch (entry->line->kind) {
                case 0:
                    advance = InitializeMnrBOwner(cycle, command, active, time);
                    break;
                case 1:
                    advance = ((uint32_t (*)(MobjCycle *, const uint32_t *, int32_t, int32_t))(InitializeMnrBWait))(cycle, command, active, time);
                    break;
                case 3:
                    InitializeMnrBReturnPath(cycle, command, active, time);
                    break;
                }
            } else
                advance = 1;
        } else {
            cycle->morsCommandStatus = 0;
            cycle->morsDeadlineTime = 0;
            advance = 1;
        }
    } else {
        advance = 1;
        cycle->morsCommandStatus = 0;
    }
    if (advance)
        cycle->currentOpcode = CycleOpcode_AdvanceScript;
    return 0x28;
}

uint32_t TickScheduleMnrbEntry(MobjCycle *cycle, int32_t active, int32_t time) {
    uint32_t done;
    if (cycle) {
        switch (((int16_t)(cycle->morsCommandStatus >> 16U))) {
        case 0:
            done = TickMnrbBusStopOwner(cycle, active, time);
            break;
        case 1:
            done = TickMnrbCounterOwner(cycle, active, time);
            break;
        case 3:
            done = TickMnrbQueueOwner(cycle, active, time);
            break;
        default:
            done = 1;
            break;
        }
    } else
        done = 1;
    return done;
}

uint32_t ReplayScheduleMnrBEntry(MobjCycle *cycle, const uint32_t *command, int32_t time, uint32_t *keepParsing) {
    if (cycle && command) {
        MnrbRuntimeEntry *const entry = FindMnrbRuntimeEntry((shen_name)(command[1]));
        if (entry) {
            switch (entry->line->kind) {
            case 0:
                break;
            case 1:
                ((void (*)(MobjCycle *, const uint32_t *, int32_t, uint32_t *))(ReplayMnrBWait))(cycle, command, time, keepParsing);
                break;
            case 3:
                ((void (*)(MobjCycle *, const uint32_t *, int32_t, uint32_t *))(ReplayMnrBReturnPath))(cycle, command, time, keepParsing);
                break;
            }
        }
    } else
        *keepParsing = 1;
    return 0x28;
}

int32_t GetShutterStateByName(shen_name name) {
    int32_t n;
    if (!g_shutterCount)
        return -1;
    for (n = 0; n < g_shutterCount; ++n)
        if (name == g_shutterStates[n].name)
            return ((int8_t)(g_shutterStates[n].state));
    return -1;
}

uint32_t FindMoveObjIdleMotion(MobjCycle *cycle) {
    uint32_t index;
    const uint32_t *command = cycle->moveObjCommand + 5;
    for (index = 0; ((int32_t)(index)) < ((int32_t)(cycle->moveObjSubcommandCount)); ++index) {
        switch (*command) {
        case 2:
        case 0x1a:
            return command[1];
        case 0x10:
        case 0x2d:
            command += 12;
            break;
        case 7:
        case 0x11:
        case 0x2e:
            command += 2;
            break;
        case 0x27:
        default:
            return 0;
        }
    }
    return 0;
}

typedef struct {
    uint32_t op;
    McirPresetName name;
} McirCommandHead;

uint32_t InitializeMoveObjContext_MobjCycle_int32_t(MobjCycle *cycle, const uint32_t *command, int32_t active) {
    McirPosition *seat;
    McirChairGroup *group;
    Vector3 delta;
    Vector2 offset;
    Vector3 *const deltaOut = &delta;
    cycle->moveObjCommand = command;
    cycle->linkedCycleState = 0;
    cycle->moveObjPhase = CycleMoveObjPhase_Uninitialized;
    cycle->moveObjSubcommandCount = command[3];
    cycle->linkedCycleScenarioEnabled = 0;
    cycle->linkedCyclePaused = 0;
    group = FindMcirChairGroup(g_mcirCharacterGroups, ((const McirCommandHead *)command)->name);
    if (!group)
        return 0;
    seat = FindMcirOccupiedPosition(SHEN_NAME_VALUE(cycle->moveConfig->obj_id), group);
    if (seat)
        cycle->linkedCyclePaused = 1;
    else {
        cycle->linkedCycleEndTime = ((int32_t)(command[2]));
        if (cycle->linkedCycleEndTime < 0)
            cycle->linkedCycleEndTime = GetCurrentTime() - cycle->linkedCycleEndTime;
        if (active)
            cycle->linkedCyclePaused = 1;
        seat = FindFreeMcirPosition(cycle, group);
        if (seat) {
            seat->occupant = cycle->moveConfig->obj_id;
            deltaOut->x = seat->position.x - seat->approach[seat->approachCount - 2].x;
            deltaOut->y = seat->position.y - seat->approach[seat->approachCount - 2].y;
            deltaOut->z = seat->position.z - seat->approach[seat->approachCount - 2].z;
            if (SHEN_FABS(deltaOut->x) < 0.0009999999f && SHEN_FABS(deltaOut->y) < 0.0009999999f && SHEN_FABS(deltaOut->z) < 0.0009999999f)
                cycle->linkedCyclePaused = 1;
        } else if (active)
            return 0;
    }
    if (!cycle->linkedCyclePaused && IsMcirRestrictedArea(SHEN_NAME_VALUE(cycle->areaID))) {
        RecordDebugIdentifier(SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
        RecordDebugIdentifier(group->identifier);
        return 0;
    }
    if (cycle->linkedCyclePaused) {
        const uint32_t animation = FindMoveObjIdleMotion(cycle);
        if (((uint16_t)(animation)))
            cycle->activeAnimId = ((uint16_t)(animation));
        if (seat) {
            cycle->moveObjBaseYaw = seat->yaw;
            cycle->moveTargetYaw = ((int16_t)(seat->yaw));
            cycle->desiredPathYaw = ((int16_t)(seat->yaw));
            if (!GetMcirRigOffset(((int32_t)(cycle->moveConfig->anchorGroupCode)), &offset, ((const McirCommandHead *)command)->name)) {
                RecordDebugIdentifier(SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
                RecordDebugIdentifier(command[1]);
            }
            cycle->pos.x = SHEN_FMA(CalculateFixedCosine(seat->yaw), offset.x, SHEN_FMA(CalculateFixedSine(seat->yaw), offset.y, seat->position.x));
            cycle->pos.y = seat->position.y;
            cycle->pos.z = SHEN_FMA(CalculateFixedCosine(seat->yaw), offset.y, seat->position.z) - offset.x * CalculateFixedSine(seat->yaw);
        }
    }
    return 1;
}

uint32_t EndMoveObjForHistory_MobjCycle_uint32_t(MobjCycle *cycle, const uint32_t *command) {
    McirChairGroup *group;
    McirPosition *occupied;
    const McirPosition *seat;
    cycle->activeAnimId = cycle->moveConfig->motionParamIds[8];
    cycle->pathMoveSpeed = 1.0f;
    cycle->baseMoveSpeed = 1.0f;
    group = FindMcirChairGroup(g_mcirCharacterGroups, *((const McirPresetName *)(command + 1)));
    if (!group)
        return 0;
    while ((occupied = FindMcirOccupiedPosition(SHEN_NAME_VALUE(cycle->moveConfig->obj_id), group)) != nullptr)
        SHEN_NAME_VALUE(occupied->occupant) = 0;
    seat = FindFreeMcirPosition(cycle, group);
    cycle->pos = seat ? seat->returnPath[seat->returnCount - 1] : group->returnPath[group->returnCount - 1];
    return 1;
}

uint32_t IsMcirRestrictedArea(uint32_t area) {
    int32_t index;
    const uint32_t *name;
    if (g_areaIdCopy == area) {
        name = kMcirRestrictedAreas;
        for (index = 0; index < 2; ++index)
            if (area == *name++)
                return 1;
    }
    return 0;
}

const McirPreset *FindMcirPreset(McirPresetName name) {
    const McirPreset *preset;
    for (preset = kMcirPresets; preset->name; ++preset)
        if (preset->name == name.value)
            return preset;
    return nullptr;
}

uint32_t GetMcirRigOffset(int32_t rig, Vector2 *offset, McirPresetName name) {
    const McirPreset *preset;
    const McirRigOffset *entry;
    preset = FindMcirPreset(name);
    if (preset) {
        entry = preset->offsets;
        if (entry) {
            for (; entry->rig < 21; ++entry)
                if (entry->rig == rig) {
                    *offset = entry->offset;
                    return 1;
                }
        } else {
            offset->y = 0.0f;
            offset->x = 0.0f;
            return 1;
        }
    }
    offset->y = 0.0f;
    offset->x = 0.0f;
    return 0;
}

McirChairGroup *FindMcirChairGroup(McirCharacterGroup *table, McirPresetName name) {
    McirChairGroup *group;
    McirChairGroup *result = nullptr;
    int32_t index;
    if (table)
        for (index = 0; index < table->count; ++index) {
            group = table->groups + index;
            if (group->identifier == name.value) {
                result = group;
                break;
            }
        }
    return result;
}

McirPosition *FindFreeMcirPosition(MobjCycle *cycle, McirChairGroup *group) {
    int32_t chair;
    int32_t position;
    McirPosition *result = nullptr;
    for (chair = 0; chair < group->chairCount; ++chair) {
        McirChair *const entry = &group->chairs[chair];
        for (position = 0; position < entry->positionCount; ++position)
            if (!entry->positions[position].occupant && CanOccupyMcirPosition(cycle->moveConfig->motionVariantCode, entry->retained10)) {
                result = &entry->positions[position];
                goto done;
            }
    }
done:
    return result;
}

McirPosition *FindMcirOccupiedPosition(uint32_t character, McirChairGroup *group) {
    int32_t chair;
    int32_t position;
    McirPosition *result = nullptr;
    if (group)
        for (chair = 0; chair < group->chairCount; ++chair) {
            McirChair *const entry = &group->chairs[chair];
            for (position = 0; position < entry->positionCount; ++position)
                if (entry->positions[position].occupant == character) {
                    result = &entry->positions[position];
                    goto done;
                }
        }
done:
    return result;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t CYCLE_ReturnOne_6() {
    return 1;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t CYCLE_ReturnOne_7() {
    return 1;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t CYCLE_ReturnOne_8() {
    return 1;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t CYCLE_ReturnOne_9() {
    return 1;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t CYCLE_ReturnOne_10() {
    return 1;
}
#endif

uint32_t CanOccupyMcirPosition(uint32_t variant, uint32_t chairWord) {
    return 1;
}

#if SHENMUE_IS_S1
int32_t CYCLE_ReturnOne_1() {
    return 1;
}
#endif

#if SHENMUE_IS_S1
int32_t CYCLE_ReturnOne_2() {
    return 1;
}
#endif

#if SHENMUE_IS_S1
int32_t CYCLE_ReturnOne_3() {
    return 1;
}
#endif

#if SHENMUE_IS_S1
int32_t CYCLE_ReturnOne_4() {
    return 1;
}
#endif
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const McirIdleCommand kMcirLeaveCommand = {{25, 0, 48, 0, 0, 1}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const McirIdleSequenceSet kMcirIdleSets[3] = {{2, kMcirSitIdleSequences},
    {1, &kMcirPrimaryIdleSequence}, {1, &kMcirSecondaryIdleSequence}};
#endif
