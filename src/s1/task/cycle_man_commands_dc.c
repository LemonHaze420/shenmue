#include "common/types_dc.h"
#include "shenmue_dc.h"

#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"

#include "s1/task/cycle_program_dc.h"
#include "s1/motion_manager_dc.h"
#include "platform/dc/runtime_arithmetic_dc.h"

uint32_t TickWaitOutsideRadius(MobjCycle *cycle) {
    const int32_t result = ClassifySegmentRadius(&cycle->position, &cycle->pathDirection, &g_cyclePlayerPosition, 1.0f);
    if (result == 1 || result == 3)
        return 1;
    cycle->currentOpcode = cycle->u9.savedRadiusWaitOpcode;
    if (cycle->activeAnimationId != cycle->u10.savedRadiusWaitAnimation) {
        cycle->activeAnimationId = cycle->u10.savedRadiusWaitAnimation;
        {
MotionInformationPrefix *const motion = cycle->motion;
        if (motion) {
            MOTI_SetPendingAnimation(motion, ((uint16_t)(cycle->activeAnimationId)));
            motion->blendMode = 1;
            motion->blendFrameCount = 8;
        }
    
}
}
    return 0;
}

uint32_t TickPositionHeadingMove(MobjCycle *cycle, int32_t active) {
    uint32_t running;
    Vector3 direction = {0};
    direction.x = cycle->pathDirection.x - cycle->position.x;
    direction.y = cycle->pathDirection.y - cycle->position.y;
    direction.z = cycle->pathDirection.z - cycle->position.z;
    {
const float speed = cycle->animMoveSpeedScale;
    const float distance = Vector3_NormalizeInPlace(&direction);
    Character *const character = cycle->object;
    if (active) {
        if (!(distance > speed)) {
            cycle->currentOpcode = 0;
            cycle->activeAnimationId = cycle->moveConfig->initialAnimationId;
            if (cycle->moveConfig->cycleClass < 2 && BeginTurnMotion(cycle, cycle->u2.targetYaw))
                return 1;
        } else {
            const int32_t result = ClassifySegmentRadius(&cycle->position, &cycle->pathDirection, &g_cyclePlayerPosition, 1.0f);
            if (result == 1 || result == 3) {
                BeginWaitOutsideRadius(cycle);
                return 1;
            }
        }
    }

    if (!(distance > speed)) {
        cycle->position = cycle->pathDirection;
        cycle->desiredPathYaw = cycle->u2.targetYaw;
        cycle->activeAnimationId = cycle->moveConfig->initialAnimationId;
        {
MotionInformationPrefix *const motion = cycle->motion;
        if (active && character && motion && MOTI_GetCurrentAnimationId(motion) != cycle->activeAnimationId) {
            MOTM_SetBudgeted(character, 0);
            motion->blendMode = 1;
            motion->blendFrameCount = 5;
            MOTI_SetPlaybackRate(motion, 1.0f);
            MOTI_SetPendingAnimation(motion, ((uint16_t)(cycle->activeAnimationId)));
        }
        running = 0;
    
}
} else {
        const int32_t yaw = cycle->desiredPathYaw;
        const float x = ((direction.x - CalculateFixedSine(((uint32_t)(yaw)))) * 0.5f) * speed;
        const float z = ((direction.z - CalculateFixedCosine(((uint32_t)(yaw)))) * 0.5f) * speed;
        cycle->desiredPathYaw = Shenmue_Atan2DirectFixed(-x, -z);
        cycle->position.x += x;
        cycle->position.y = __builtin_fmaf(speed, direction.y, cycle->position.y);
        cycle->position.z += z;
        {
MotionInformationPrefix *const motion = cycle->motion;
        if (active && character && motion) {
            InitializePathSegment(cycle, &g_cyclePlayerPosition);
            if (MOTI_GetCurrentAnimationId(motion) != cycle->activeAnimationId) {
                MOTM_SetBudgeted(character, 0);
                motion->blendMode = 1;
                motion->blendFrameCount = 5;
                MOTI_SetPlaybackRate(motion, 1.0f);
                MOTI_SetPendingAnimation(motion, ((uint16_t)(cycle->activeAnimationId)));
                motion->startFrame = 8.0f;
            }
        }
        running = 1;
    
}
}
    if (character) {
        CHAR_SetWorldPosition(character, &cycle->position);
        CHAR_SetWorldYaw(character, cycle->desiredPathYaw);
    }
    return running;

}
}

uint32_t BeginPositionHeadingMove(MobjCycle *cycle, const uint32_t *command, int32_t active, float snapDistance) {
    Vector3 direction;
    float distance;
    if (command) {
        Vector3 target;
        target.x = u32AsFloat(command[1]);
        target.y = u32AsFloat(command[2]);
        target.z = u32AsFloat(command[3]);
        cycle->pathDirection = target;
        cycle->u2.targetYaw = ((int32_t)(command[4]));
    }
    {
const MobjMoveConfigPrefix *const config = cycle->moveConfig;
    {
    struct Vector3 initialValue0 = {0};
    initialValue0.x = cycle->pathDirection.x - cycle->position.x;
    initialValue0.y = cycle->pathDirection.y - cycle->position.y;
    initialValue0.z = cycle->pathDirection.z - cycle->position.z;
    direction = initialValue0;
}
    distance = Vector3_NormalizeInPlace(&direction);
    if (distance > snapDistance) {
        cycle->position = cycle->pathDirection;
        cycle->desiredPathYaw = cycle->u2.targetYaw;
        cycle->activeAnimationId = config->initialAnimationId;
        {
Character *const character = cycle->object;
        if (character) {
            CHAR_SetWorldPosition(character, &cycle->position);
            CHAR_SetWorldYaw(character, cycle->desiredPathYaw);
        }
        return 0;
    
}
}
    {
const TrialCycleProgram *const program = ((const TrialCycleProgram *)(config));
    BeginActiveAnimation(cycle, ((int32_t)(program->motionIds[3])));
    cycle->animMoveSpeedScale = CalculateCycleMotionSpeed(cycle->motion, ((uint16_t)(cycle->activeAnimationId)));
    cycle->motionRate = 1.0f;
    cycle->baseMoveSpeed = 1.0f;
    if (active && distance > cycle->animMoveSpeedScale && cycle->moveConfig->cycleClass < 2) {
        const int32_t yaw = Shenmue_Atan2DirectFixed(-direction.x, -direction.z);
        if (BeginTurnMotion(cycle, yaw))
            return 1;
    }
    return TickPositionHeadingMove(cycle, active);

}

}
}

uint32_t TickTimedWaypointPath(MobjCycle *cycle, int32_t time, int32_t active) {
    int32_t nextState = time;
    switch (cycle->retainedb4) {
    case 3:
        if (TickPositionApproach(cycle))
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
    }
    switch (cycle->retainedb4) {
    case 0:
    case 7:
        nextState = 3;
        break;
    case 2:
        nextState = 7;
        break;
    case 3:
        nextState = 2;
        break;
    }
    {
const uint32_t *const command = cycle->activeCommand;
    switch (nextState) {
    case 3: {
        uint16_t index;
        CyclePathPoint *point;
        cycle->pathPointIndex = ((int16_t)(((uint16_t)(((uint16_t)(cycle->pathPointIndex)) + 1U))));
        index = ((uint16_t)(cycle->pathPointIndex));
        if (index >= ((uint16_t)(command[2]))) {
            BeginActiveAnimation(cycle, cycle->moveConfig->initialAnimationId);
            return 0;
        }
        cycle->retainedb4 = 3;
        {
const CyclePathPoint *const points = ((const CyclePathPoint *)(command[3]));
        point = &(points[index]);
        {
uint32_t position[5] = {0};
    position[0] = 3;
    position[1] = ((uint32_t)floatAsU32(point->position.x));
    position[2] = ((uint32_t)floatAsU32(point->position.y));
    position[3] = ((uint32_t)floatAsU32(point->position.z));
    position[4] = ((uint32_t)(point->yaw));
        BeginPositionApproach(cycle, position, 20.0f);
        break;
    
}

}
}
    case 2:
        cycle->retainedb4 = 2;
        BeginActiveAnimation(cycle, ((int32_t)(command[1])));
        break;
    case 7:
        cycle->retainedb4 = 7;
        cycle->retained7c = ((uint32_t)(time)) + ((uint32_t)(SignedDivide(((int32_t)(command[4])), ((uint16_t)(cycle->pathPointCount)))));
        break;
    }
    return 1;

}
}

uint32_t BeginTargetApproach(MobjCycle *cycle, uint32_t identifier, float x, float y, float z) {
    MobjCycle *const target = FindConfiguredCycle(identifier);
    if (!target)
        return 0;
    cycle->u3.linkedCycle = target;
    {
    struct Vector3 initialValue1 = {0};
    initialValue1.x = x;
    initialValue1.y = y;
    initialValue1.z = z;
    cycle->u1.target.position = initialValue1;
}
    cycle->u1.target.squaredRadius = 9.0f;
    return TickTargetApproach(cycle, 0, 0);
}

uint32_t BeginTargetDistanceWait(MobjCycle *cycle, uint32_t identifier, float radius) {
    MobjCycle *const target = FindConfiguredCycle(identifier);
    if (!target)
        return 0;
    cycle->u3.linkedCycle = target;
    cycle->u1.target.squaredRadius = radius;
    return 1;
}

uint32_t TickTargetDistanceWait(MobjCycle *cycle) {
    const MobjCycle *const target = cycle->u3.linkedCycle;
    if (!target) {
        cycle->u3.linkedCycle = nullptr;
        return 0;
    }
    if (IsCycleTargetWithinRadius(cycle, target->position.x, target->position.y, target->position.z)) {
        cycle->u3.linkedCycle = nullptr;
        return 0;
    }
    return 1;
}

uint32_t IsCycleTargetWithinRadius(MobjCycle *cycle, float x, float y, float z) {
    const float dx = cycle->position.x - x, dy = cycle->position.y - y, dz = cycle->position.z - z;
    const float distance = __builtin_fmaf(dz, dz, __builtin_fmaf(dx, dx, dy * dy));
    return cycle->u1.target.squaredRadius > distance ? 1U : 0U;
}
#include "s1/task/scen/scen_dc.h"

uint32_t TickTargetApproach(MobjCycle *cycle, int32_t active, int32_t flags) {
    int32_t idle;
    int32_t walk;
    int32_t run;
    Vector3 direction;
    float distance;
    float threshold;
    float speed;
    MobjCycle *const target = cycle->u3.linkedCycle;
    if (!target || !target->currentOpcode ||
        IsCycleTargetWithinRadius(cycle, cycle->u1.target.position.x, cycle->u1.target.position.y, cycle->u1.target.position.z)) {
        cycle->u3.linkedCycle = nullptr;
        return 0;
    }
    {
const MobjMoveConfigPrefix *const config = cycle->moveConfig;
    cycle->pathDirection = target->position;
    if (cycle->xmResumeState && !target->xmResumeState) {
        target->xmResumeState = cycle->xmResumeState;
        g_bGlobalFlag = 1;
    }
    if (active) {
        const float offsetDistance = 1.4142135f;
        switch (cycle->u4.targetAvoidance.side) {
        case 2:
        case 3: {
            const int32_t offset = cycle->u4.targetAvoidance.side == 2 ? 0x2000 : -0x2000;
            const int32_t yaw = ((int16_t)(((uint16_t)(((uint32_t)(target->desiredPathYaw)) + offset))));
            cycle->pathDirection.x -= CalculateFixedSine(((uint32_t)(yaw))) * offsetDistance;
            cycle->pathDirection.z -= CalculateFixedCosine(((uint32_t)(yaw))) * offsetDistance;
            if (QueryMoveClearance(cycle->position.x, cycle->position.z, cycle->pathDirection.x, cycle->pathDirection.z) || ProbeTargetApproach(cycle, flags)) {
                cycle->u4.targetAvoidance.side = 1;
                cycle->u4.targetAvoidance.u.frames = 0;
            }
            break;
        }
        default:
            ++cycle->u4.targetAvoidance.u.frames;
            if (((int32_t)(cycle->u4.targetAvoidance.u.frames)) > 60 && !cycle->u4.targetAvoidance.mode) {
                int32_t yaw = ((int16_t)(((uint16_t)(((uint32_t)(target->desiredPathYaw)) + 0x2000U))));
                float z = cycle->pathDirection.z - CalculateFixedCosine(((uint32_t)(yaw))) * offsetDistance;
                float x = cycle->pathDirection.x - CalculateFixedSine(((uint32_t)(yaw))) * offsetDistance;
                if (!QueryMoveClearance(cycle->position.x, cycle->position.z, x, z)) {
                    cycle->u4.targetAvoidance.side = 2;
                } else {
                    yaw = ((int16_t)(((uint16_t)(((uint32_t)(target->desiredPathYaw)) - 0x2000U))));
                    z = cycle->pathDirection.z - CalculateFixedCosine(((uint32_t)(yaw))) * offsetDistance;
                    x = cycle->pathDirection.x - CalculateFixedSine(((uint32_t)(yaw))) * offsetDistance;
                    if (!QueryMoveClearance(cycle->position.x, cycle->position.z, x, z))
                        cycle->u4.targetAvoidance.side = 3;
                }
            }
            if (flags && QueryMoveClearance(cycle->position.x, cycle->position.z, cycle->pathDirection.x, cycle->pathDirection.z))
                return 0;
            break;
        }
    }
    idle = 89;
    walk = 102;
    run = 65;
    if (config) {
        const TrialCycleProgram *const program = ((const TrialCycleProgram *)(config));
        idle = ((int32_t)(program->motionIds[0]));
        walk = ((int32_t)(program->motionIds[3]));
        run = ((int32_t)(program->motionIds[5]));
    }
    {
    struct Vector3 initialValue2 = {0};
    initialValue2.x = cycle->pathDirection.x - cycle->position.x;
    initialValue2.y = cycle->pathDirection.y - cycle->position.y;
    initialValue2.z = cycle->pathDirection.z - cycle->position.z;
    direction = initialValue2;
}
    distance = Vector3_NormalizeInPlace(&direction);
    threshold = 0.062499996f;
    if (cycle->activeAnimationId == walk) {
        if (0.79999995f > distance) {
            cycle->activeAnimationId = idle;
            return 1;
        }
        if (target->animMoveSpeedScale * target->baseMoveSpeed > threshold)
            cycle->activeAnimationId = run;
    } else if (cycle->activeAnimationId == run) {
        if (1.1999999f > distance) {
            cycle->activeAnimationId = idle;
            return 1;
        }
        if (0.049999993f > target->animMoveSpeedScale * target->baseMoveSpeed)
            cycle->activeAnimationId = walk;
    } else if (cycle->activeAnimationId == idle) {
        if (!(distance > 2.0f))
            return 1;
        cycle->activeAnimationId = threshold > target->animMoveSpeedScale * target->baseMoveSpeed ? walk : run;
    } else {
        cycle->activeAnimationId = walk;
    }
    speed = 0.041666664f;
    if (active) {
        speed = CalculateCycleMotionSpeed(cycle->motion, ((uint16_t)(cycle->activeAnimationId)));
        if (speed == 0.0f)
            speed = 0.041666664f;
    }
    cycle->animMoveSpeedScale = speed;
    if (target->currentOpcode == 1)
        speed = target->animMoveSpeedScale * target->baseMoveSpeed;
    if (1.0f > distance)
        speed *= distance;
    else if (distance > 1.5f) {
        float factor = distance - 0.5f;
        if (factor > 1.5f)
            factor = 1.5f;
        speed *= factor;
    }
    cycle->baseMoveSpeed = speed / cycle->animMoveSpeedScale;
    {
const int32_t yaw = cycle->desiredPathYaw;
    const float x = ((direction.x - CalculateFixedSine(((uint32_t)(yaw)))) / 2.0f) * speed;
    const float z = ((direction.z - CalculateFixedCosine(((uint32_t)(yaw)))) / 2.0f) * speed;
    cycle->desiredPathYaw = Shenmue_Atan2DirectFixed(-x, -z);
    cycle->position.x += x;
    cycle->position.y = __builtin_fmaf(speed, direction.y, cycle->position.y);
    cycle->position.z += z;
    if (active && !flags)
        InitializePathSegment(cycle, &g_cyclePlayerPosition);
    return 1;

}

}
}

void ApplySecondaryMotionCommand(MobjCycle *cycle, const uint32_t *command) {
    if (cycle->object)
        CHAR_SetWorldYaw(cycle->object, cycle->desiredPathYaw);
    if (cycle->motion && cycle->secondaryMotionId) {
        MOTI_ClearSecondaryNodes(cycle->motion);
        cycle->secondaryMotionId = 0;
    }
    cycle->secondaryMotionId = ((int32_t)(command[1]));
    cycle->motionRate = 1.0f;
    cycle->baseMoveSpeed = 1.0f;
    cycle->activeCommand = command;
    cycle->secondaryCommand = command;
    cycle->selectedMotionToken = cycle->moveConfig->selectedMotionToken;
    cycle->motionMode = 0;
    if (cycle->motion && command[1]) {
        MOTN_TryPlaySecondaryMotion(cycle->motion, ((uint16_t)(cycle->secondaryMotionId)), ((int16_t)(command[2])), 0.0f, ((int32_t)(command[3])));
        if (command[4])
            cycle->motion->secondaryLookupAnimationId = 0xffff;
    }
}

void ApplyAnimationStateCommand(MobjCycle *cycle, const uint32_t *command) {
    if (cycle->object)
        CHAR_SetWorldYaw(cycle->object, cycle->desiredPathYaw);
    if (command[1] != kCycleKeepAnimation)
        cycle->activeAnimationId = ((int32_t)(command[1]));
    if (command[2] != kCycleKeepAnimation)
        cycle->selectedMotionToken = ((int32_t)(command[2]));
    cycle->motionRate = 1.0f;
    cycle->baseMoveSpeed = 1.0f;
    cycle->activeCommand = command;
    cycle->motionMode = ((int32_t)(command[3]));
}

void ApplySteeringProfileCommand(MobjCycle *cycle, const uint32_t *command) {
    cycle->motionBlendFrames = ((int32_t)(command[2]));
    cycle->retainedfc = ((int32_t)(command[1]));
    cycle->retained100 = command[5];
    cycle->retained104 = ((int32_t)(command[6]));
    cycle->motionRate = u32AsFloat((uint32_t)(command[4]));
    cycle->retained108 = u32AsFloat((uint32_t)(command[3]));
    cycle->retained10c = command[7];
    cycle->retained110 = command[8];
}

uint32_t ReplayCycleCommand(MobjCycle *cycle, int32_t time, int32_t *commandState) {
    uint32_t keepParsing;
    uint32_t *cursor = cycle->commands;
    const int32_t opcode = ((int32_t)(*cursor));
    if (!opcode || opcode > 31) {
        cycle->currentOpcode = 0;
        return 0;
    }
    cycle->currentOpcode = ((uint32_t)(opcode));
    keepParsing = 1;
    if (!ReplayMnrBCommand(cycle, time, &cursor, &keepParsing)) {
        switch (opcode) {
        case 0:
        case 13:
        case 30:
        case 31:
            ++cursor;
            break;
        case 1:
            keepParsing = RestoreTimedPath(cycle, cursor, time, commandState);
            cursor += 5;
            break;
        case 2:
            cycle->activeAnimationId = ((int32_t)(cursor[1]));
            cycle->motionRate = 1.0f;
            cycle->baseMoveSpeed = 1.0f;
            cursor += 2;
            break;
        case 3:
            cycle->position.x = u32AsFloat((uint32_t)(cursor[1]));
            cycle->position.y = u32AsFloat((uint32_t)(cursor[2]));
            cycle->position.z = u32AsFloat((uint32_t)(cursor[3]));
            cycle->desiredPathYaw = ((int32_t)(cursor[4]));
            SHEN_ATTR(fallthrough);
        case 27:
            cursor += 5;
            break;
        case 4:
            keepParsing = 0;
            cursor += 2;
            cycle->groundTransformState[0] = 0;
            cycle->groundTransformState[1] = 0;
            break;
        case 5:
            cycle->currentOpcode = 0;
            cursor += 6;
            break;
        case 7:
            *commandState = ((int32_t)(((uint32_t)(*commandState)) + cursor[1]));
            if (time < *commandState)
                keepParsing = 0;
            cursor += 2;
            cycle->groundTransformState[0] = 0;
            cycle->groundTransformState[1] = 0;
            break;
        case 8:
            (cycle->areaId) = cursor[1];
            cursor += 2;
            break;
        case 9:
            cycle->motionState = ((int32_t)(cursor[1]));
            cursor += 2;
            break;
        case 11:
            cursor += 6;
            break;
        case 12:
            cursor += 3;
            break;
        case 15:
            cycle->scriptContextValue = ((int32_t)(cursor[1]));
            cursor += 2;
            break;
        case 16:
            QueueObjectInteraction(cycle, cursor);
            cursor += 11;
            break;
        case 17:
            RemoveObjectInteraction(cycle, cursor[1]);
            cursor += 2;
            break;
        case 18:
            keepParsing = 0;
            cycle->groundTransformState[0] = 0;
            cycle->groundTransformState[1] = 0;
            ++cursor;
            break;
        case 19: {
            cycle->currentOpcode = 0;
            {
const CyclePathPoint *const point = ((const CyclePathPoint *)(cursor[3] + (cursor[2] - 1U) * sizeof(CyclePathPoint)));
            cycle->position.x = point->position.x;
            cycle->position.y = point->position.y;
            cycle->position.z = point->position.z;
            cycle->desiredPathYaw = point->yaw;
            cycle->activeAnimationId = cycle->moveConfig->initialAnimationId;
            cycle->motionRate = 1.0f;
            cycle->baseMoveSpeed = 1.0f;
            cursor += 5;
            break;
        
}
}
        case 21:
            cursor += 5;
            break;
        case 22:
            cursor += 3;
            break;
        case 25:
            ApplySecondaryMotionCommand(cycle, cursor);
            cursor += 6;
            break;
        case 26:
            ApplyAnimationStateCommand(cycle, cursor);
            cursor += 4;
            break;
        case 28:
            cycle->currentOpcode = 0;
            cursor += 7;
            break;
        case 29:
            ApplySteeringProfileCommand(cycle, cursor);
            cursor += 9;
            break;
        }
    }
    cycle->commands = cursor;
    return keepParsing;
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/dswk_dc.h"
#include "s1/player_control_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/task/cycle_file_retail_dc.h"
#include "s1/task/cycle_shutter_retail_dc.h"
#include "s1/collision_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/motion_manager_dc.h"
#include "platform/dc/sdk_dc.h"
#define CYCLE_AS_FLOAT(value) (*((const float *)(&(value))))
#define CYCLE_AS_BITS(value) (*((const uint32_t *)(&(value))))
#include <mathf.h>

float CalculateCyclePointDistance(const Vector3 *first, const Vector3 *second) {
    const float x = first->x - second->x;
    const float y = first->y - second->y;
    const float z = first->z - second->z;
    return SHEN_SQRT(x * x + y * y + z * z);
}

void ApplyCycleMotion(MobjCycle *cycle, int32_t rootMotion, int8_t facingConstraint) {
    Character *const character = cycle->obj;
    MotionInformationWork *const motion = cycle->mot;
    if (motion) {
        if (character)
            MOTM_SetActive(character, rootMotion);
        MOTI_SetPlaybackRate(motion, cycle->baseMoveSpeed);
        if (MOTI_GetCurrentAnimationId(motion) != cycle->activeAnimId) {
            motion->activeBasePoseAnimIndex = 7;
            freeTalkConv_SetMoveAndFacingConstraint(
                character, &cycle->pos, cycle->desiredPathYaw, cycle->activeAnimId, 0.0f, cycle->moveConfig->motionRadiusTimingScalar, 0.0f, facingConstraint);
        }
    }
}

void ApplyActiveAnimation(MobjCycle *cycle) {
    Character *const character = cycle->obj;
    MotionInformationWork *const motion = cycle->mot;
    if (motion) {
        if (character)
            MOTM_SetActive(character, 1);
        if (MOTI_GetCurrentAnimationId(motion) != cycle->activeAnimId) {
            motion->blendMode = 1;
            motion->blendFrameCount = 10;
            MOTI_SetPendingAnimation(motion, cycle->activeAnimId);
        }
    }
}

static uint32_t IsDoorApproachBlocked(const Vector3 *position, const Vector3 *target, uint32_t objId, const Vector3 *player, float range);
void ApplyOutsideRadiusFallbackNullsub();

uint32_t ParseCycleCommands(MobjEntry *entry, int32_t time, int32_t active, int32_t flags) {
    uint32_t classCode;
    Vector3 previousPosition;
    int16_t previousYaw;
    shen_name previousArea;
    CycleOpcode previousOpcode;
    int32_t previousLinkedState;
    uint32_t result;
    uint16_t animation;
    MobjCycle *const cycle = entry->ctx;
    Character *const obj = cycle->obj;
    classCode = cycle->moveConfig->cycleClassCode;
    if (obj && active && !cycle->moveObjRuntime && classCode != 4 && classCode != 6 && classCode != 7 &&
        (((int16_t)(cycle->currentOpcode)) != CycleOpcode_StartLinkedCycle ||
            (cycle->moveObjPhase != CycleMoveObjPhase_ProcessSubcommandsActive && cycle->moveObjPhase != CycleMoveObjPhase_ProcessSubcommands &&
                cycle->moveObjPhase != CycleMoveObjPhase_ProcessSubcommandsEnd)))
        CHAR_GetPosition(obj, &cycle->pos);
    if (cycle->resumePositionCapturePending) {
        cycle->xmptResumePos.x = cycle->pos.x;
        cycle->xmptResumePos.y = cycle->pos.y;
        cycle->xmptResumePos.z = cycle->pos.z;
    }
    cycle->resumePositionCapturePending = 0;
    previousPosition.x = cycle->pos.x;
    previousPosition.y = cycle->pos.y;
    previousPosition.z = cycle->pos.z;
    previousYaw = cycle->desiredPathYaw;
    previousArea = cycle->areaID;
    previousOpcode = cycle->currentOpcode;
    previousLinkedState = cycle->linkedCycleState;
    SaveCycleFlags(cycle);
    result = ParseCycleCommandsInternal(entry, time, active, flags);
    if (cycle->areaID != previousArea)
        cycle->snapToPathStart = 1;
    else if (previousOpcode != CycleOpcode_SetAreaTag && previousOpcode != CycleOpcode_SetActionMode && previousOpcode != CycleOpcode_SetTalkStatus &&
             previousOpcode != CycleOpcode_BeginObjectInteraction && previousOpcode != CycleOpcode_BeginLinkedObjectInteraction &&
             previousOpcode != CycleOpcode_EndObjectInteraction && previousOpcode != CycleOpcode_EndLinkedObjectInteraction &&
             previousOpcode != CycleOpcode_SetCollisionSection)
        cycle->snapToPathStart = 0;
    cycle->steeringTarget.x = previousPosition.x;
    cycle->steeringTarget.y = previousPosition.y;
    cycle->steeringTarget.z = previousPosition.z;
    cycle->steeringTargetYaw = previousYaw;
    animation = cycle->mot ? MOTI_GetCurrentAnimationId(cycle->mot) : cycle->activeAnimId;
    if (!flags && (cycle->lastMoveObjAnimId != animation || cycle->currentOpcode != previousOpcode || cycle->linkedCycleState != previousLinkedState)) {
        if (!cycle->mot || cycle->lastMoveObjAnimId == animation || cycle->mot->frameTimer == cycle->mot->frameStart) {
            cycle->xmptResumePos.x = cycle->pos.x;
            cycle->xmptResumePos.y = cycle->pos.y;
            cycle->xmptResumePos.z = cycle->pos.z;
            if (cycle->lastMoveObjAnimId == animation)
                cycle->resumePositionCapturePending = 1;
        }
    }
    cycle->lastMoveObjAnimId = animation;
    return result;
}

typedef struct CycleDoorFlagBits {
    uint32_t reserved31 : 1;
    uint32_t reserved25 : 6;
    uint32_t reserved24 : 1;
    uint32_t reserved0 : 24;
} CycleDoorFlagBits;

uint32_t ParseCycleCommandsInternal(MobjEntry *CM, int32_t time, int32_t motnSteeringActive, int32_t skipBlend) {
    MobjCycle *ctx;
    int32_t *command;
    CycleTimetableRow *row;
    int32_t currentOpcode;
    int32_t marker;
    int32_t entryOpcode;
    uint32_t argument;
    Character *obj;
    MotionInformationWork *mot;
    Vector3 position;
    float range;
    int32_t initial;
    ctx = CM->ctx;
    command = ((int32_t *)(ctx->cycleCommandPtr));
    if (!command) {
        ctx->currentOpcode = CycleOpcode_RemoveCharacter;
        return 0;
    }
    entryOpcode = currentOpcode = ((int16_t)(ctx->currentOpcode));
    obj = ctx->obj;
    mot = ctx->mot;
    {
        int8_t group;
        group = ctx->proximityGroup;
        if (obj) {
            CharacterNode *node;
            node = CHAR_GetTransformNode(obj);
            ((CharacterIdTransform *)(node))->layer = group;
            COLS_SelectCharacterMapQuery(node);
            g_lastProximityGroup = -1;
        } else if (g_lastProximityGroup != group) {
            COLS_SelectMapQuerySection(group);
            g_lastProximityGroup = group;
        }
    }
    ctx->xformDirty = 0;
    if (skipBlend) {
        if (obj && charaHasBlockingTPMRequest(obj))
            return 1;
        if (ctx->groundTransformMode) {
            if (obj && charaIsActiveMode(obj, 4)) {
                RestoreCycleGroundTransform(ctx, 1);
                ctx->xmptResumePos.x = ctx->pos.x;
                ctx->xmptResumePos.y = ctx->pos.y;
                ctx->xmptResumePos.z = ctx->pos.z;
            }
            ctx->groundTransformMode = 0;
            return 1;
        }
        switch (currentOpcode) {
        default:
            if (motnSteeringActive && obj && mot && (ctx->animStateMode == 1 || ((int16_t)(ctx->currentOpcode)) == CycleOpcode_SetPositionAndHeading))
                MOTI_SetPlaybackRate(mot, 0.0f);
            g_cycleConversationHoldActive = 1;
            ctx->xformDirty = 1;
            return 1;
        case CycleOpcode_InitTimedPath:
        case CycleOpcode_WalkPath3D:
            if (g_bGlobalFlag || SHEN_NAME_VALUE(g_areaIdCopy) != SHEN_NAME4('M', 'F', 'S', 'Y') ||
                !CheckIsPointIntersectWith(&ctx->pos, nullptr, SHEN_NAME4('T', 'A', 'L', 'K')) || ((uint8_t)(ryoGetControlMode())) == 3) {
                g_bGlobalFlag = 1;
                ctx->steeringCommand = CycleSteerCmd_Resume;
                UpdatePathSteeringState(ctx);
                if (!ctx->xmResumeState)
                    return 1;
                if (((int32_t)(ctx->xmResumeState)) >= 3)
                    return 1;
                if (!obj)
                    return 1;
                if (!mot)
                    return 1;
                switch (ctx->xmResumeState) {
                case 1:
                    position.x = ctx->pos.x - CalculateFixedSine(ctx->desiredPathYaw) * 0.2f;
                    position.y = ctx->pos.y;
                    position.z = ctx->pos.z - CalculateFixedCosine(ctx->desiredPathYaw) * 0.2f;
                    MOTM_SetActive(obj, 1);
                    charaSubmitMoveRequest(
                        obj, &ctx->pos, ctx->desiredPathYaw, ctx->moveConfig->motionParamIds[0], nullptr, ctx->moveConfig->motionRadiusTimingScalar, 6);
                    ctx->xmResumeState = 2;
                    return 1;
                case 2:
                    if (charaIsActiveMode(obj, 6))
                        return 1;
                    ctx->xmResumeState = 3;
                    g_cycleConversationHoldActive = 1;
                    ctx->xformDirty = 1;
                    return 1;
                default:
                    CHAR_GetPosition(obj, &ctx->pos);
                    ctx->desiredPathYaw = charaGetWorldYaw(obj);
                    ctx->xformDirty = 1;
                    return 1;
                }
            }
            ctx->xformDirty = 1;
            return 1;
        case CycleOpcode_BeginTalkMoveToTaggedPosition:
            if (UpdateTalkMoveObjectState(ctx, motnSteeringActive, 0) && motnSteeringActive) {
                CHAR_GetPosition(obj, &position);
                position.y = MapProbe_UpdateIntersectionStateAtPoint(&position);
                CHAR_SetWorldPosition(obj, &position);
            }
            ctx->xformDirty = 1;
            return 1;
        case CycleOpcode_SetActiveAnimAndMotionVariant:
        case CycleOpcode_ScheduleBoundary:
        case CycleOpcode_WaitSeconds:
        case CycleOpcode_WaitForTaggedCycleInRadius:
        case CycleOpcode_WaitHold:
        case CycleOpcode_PayloadYield:
        case CycleOpcode_UseMnrBEntry:
        case CycleOpcode_ScheduleMnrBEntry:
        case CycleOpcode_PlayEntryStateAnimPoolUntilTime:
        case CycleOpcode_WaitForTaggedTalkMoveInRadius:
            if (motnSteeringActive && obj && mot && MOTI_GetCurrentAnimationId(mot) != ctx->moveConfig->motionParamIds[8] && ctx->animStateMode == 1)
                MOTI_SetPlaybackRate(mot, 0.0f);
            g_cycleConversationHoldActive = 1;
            ctx->xformDirty = 1;
            return 1;
        }
    }

    if (currentOpcode == CycleOpcode_InitTimedPath) {
        if (motnSteeringActive) {
            if (!TickShownTimedPath(ctx, &g_cyclePlayerPosition, skipBlend))
                currentOpcode = CycleOpcode_RemoveCharacter;
        } else {
            if (!TickUnshownTimedPath(ctx, time))
                currentOpcode = CycleOpcode_RemoveCharacter;
        }
    } else if (!TickMnrBCommand(CM, time, motnSteeringActive, &currentOpcode)) {
        switch (currentOpcode) {
        case CycleOpcode_SetActiveAnimAndMotionVariant:
            if (!motnSteeringActive || MOTI_IsAnimationComplete(ctx->mot)) {
                if (motnSteeringActive && obj && mot)
                    CHAR_GetPosition(obj, &ctx->pos);
                goto remove;
            }
            if (!motnSteeringActive)
                goto skip;
            ApplyCycleMotion(ctx, 1, 0);
            break;
        case CycleOpcode_SetPositionAndHeading:
            if (!TickPositionAndHeadingMove(ctx, motnSteeringActive)) {
                if (!motnSteeringActive || !ctx->mot || ctx->requestedAnimation == ctx->moveConfig->motionParamIds[0])
                    currentOpcode = CycleOpcode_RemoveCharacter;
                else
                    ctx->currentOpcode = CycleOpcode_SetActiveAnimAndMotionVariant;
            }
            break;
        case CycleOpcode_ApplyTransitionDelta:
            TickTransitionDelta_MobjCycle_int32_t(ctx, motnSteeringActive);
            break;
        case CycleOpcode_WaitMotionFullRestore:
            TickWaitMotionFullRestore_MobjCycle(ctx);
            break;
        case CycleOpcode_ScheduleBoundary:
        case CycleOpcode_WaitHold:
            row = CM->currentScheduleEntry;
            if (row) {
                marker = row->timeOrEndMarker;
                if (marker < time && marker != -1) {
                    CM->currentScheduleEntry = row + 1;
                    command = ((int32_t *)(row->commandStreamOffset));
                    currentOpcode = CycleOpcode_RemoveCharacter;
                    ctx->branchResumeCommandPtr = nullptr;
                } else if (ctx->branchResumeCommandPtr) {
                    command = ((int32_t *)(ctx->branchResumeCommandPtr));
                    currentOpcode = CycleOpcode_RemoveCharacter;
                }
            }
            if (motnSteeringActive) {
                if (ctx->baseMoveSpeed < 0.1f)
                    ctx->baseMoveSpeed = 1.0f;
                ApplyCycleMotion(ctx, 1, 0);
            }
            break;
        case CycleOpcode_WaitSeconds:
            if (time > ((int32_t)(ctx->steeringWaitFrames)) && (!motnSteeringActive || !mot || MOTI_IsAnimationComplete(mot)))
                currentOpcode = CycleOpcode_RemoveCharacter;
            if (motnSteeringActive) {
                if (ctx->baseMoveSpeed < 0.1f)
                    ctx->baseMoveSpeed = 1.0f;
                ApplyCycleMotion(ctx, 1, 0);
            }
            break;
        case CycleOpcode_RideVehiclePath2D:
            if (!TickBikeMoveObjectRuntime(CM, &g_cyclePlayerPosition, motnSteeringActive)) {
                currentOpcode = CycleOpcode_RemoveCharacter;
                break;
            }
            if (!obj)
                break;
            if (!motnSteeringActive)
                break;
            ApplyActiveAnimation(ctx);
            CHAR_SetWorldPosition(obj, &ctx->pos);
            CHAR_SetWorldRotation(obj, &ctx->moveObjRuntime->renderEuler);
            break;
        case CycleOpcode_BikeMoveInteraction:
            TickBikeMoveObjectRelease(ctx, motnSteeringActive);
            break;
        case CycleOpcode_BikeDismountInteraction:
            TickBikeMoveObjectTransition(ctx, motnSteeringActive);
            break;
        case CycleOpcode_DriveForkliftPath2D:
            if (!TickForkliftMoveObject(CM, &g_cyclePlayerPosition, motnSteeringActive)) {
                currentOpcode = CycleOpcode_RemoveCharacter;
                break;
            }
            if (!obj)
                break;
            if (!motnSteeringActive)
                break;
            ApplyCycleMotion(ctx, 0, 0);
            CHAR_SetWorldPosition(obj, &ctx->pos);
            CHAR_SetWorldRotation(obj, &ctx->moveObjRuntime->renderEuler);
            break;
        case CycleOpcode_BeginTalkMoveToTaggedPosition:
            if (!UpdateTalkMoveObjectState(ctx, motnSteeringActive, 0))
                currentOpcode = CycleOpcode_RemoveCharacter;
            if (motnSteeringActive) {
                UpdateTalkMoveAnimation(ctx, 1);
                MOTI_SetPlaybackRate(mot, ctx->baseMoveSpeed);
            }
            break;
        case CycleOpcode_WaitForTaggedCycleInRadius:
            if (((int32_t)(ctx->steeringWaitFrames)) < time || !TickTaggedCycleWait(ctx)) {
                if (!ctx->u.retained7c)
                    currentOpcode = CycleOpcode_RemoveCharacter;
                else if (!motnSteeringActive || *command != CycleOpcode_BeginTalkMoveToTaggedPosition)
                    currentOpcode = ctx->u.retained7c = 0;
            }
            if (motnSteeringActive) {
                if (ctx->baseMoveSpeed < 0.1f)
                    ctx->baseMoveSpeed = 1.0f;
                ApplyCycleMotion(ctx, 1, 0);
            }
            break;
        case CycleOpcode_WaitForTaggedTalkMoveInRadius:
            if (((int32_t)(ctx->steeringWaitFrames)) < time || !TickTaggedTalkMoveWait(ctx)) {
                if (!ctx->u.retained7c)
                    currentOpcode = CycleOpcode_RemoveCharacter;
                else
                    currentOpcode = ctx->u.retained7c = 0;
            }
            if (motnSteeringActive) {
                if (ctx->baseMoveSpeed < 0.1f)
                    ctx->baseMoveSpeed = 1.0f;
                ApplyCycleMotion(ctx, 1, 0);
            }
            break;
        case CycleOpcode_RequestNearestDoorTransition:
            if (ctx->u1.u1.doorRequestSlot == -1 && TickPositionAndHeadingMove(ctx, motnSteeringActive))
                break;
            {
                Vector3 target;
                int32_t yaw;
                range = 4.0f;
                target.x = ctx->pos.x;
                target.y = ctx->pos.y;
                target.z = ctx->pos.z;
                yaw = ctx->desiredPathYaw;
                if (!DSWK_ResolveNearestApproach(&target, &yaw)) {
                    ctx->currentOpcode = CycleOpcode_AdvanceScript;
                    ctx->pos.x = 1000.0f;
                    ctx->pos.y = 0.0f;
                    ctx->pos.z = 1000.0f;
                    break;
                }
                if (IsDoorApproachBlocked(&ctx->pos, &target, SHEN_NAME_VALUE(ctx->moveConfig->obj_id), &g_cyclePlayerPosition, range))
                    break;
                if (motnSteeringActive && ctx->mot) {
                    if (ctx->u1.u1.doorRequestSlot == -1) {
                        if (!ArePointsWithinSquareRange(&ctx->pos, &target, g_cycle_distance_check)) {
                            ctx->currentOpcode = CycleOpcode_AdvanceScript;
                            ctx->pos.x = 1000.0f;
                            ctx->pos.y = 0.0f;
                            ctx->pos.z = 1000.0f;
                        } else {
                            ctx->u1.u1.doorRequestSlot =
                                DSWK_BeginNearestDoorRequest(SHEN_NAME_VALUE(ctx->moveConfig->obj_id), &ctx->pos, ctx->mot->basePoseTemplateIndex);
                        }
                    } else {
                        switch (DSWK_GetRequestState(ctx->u1.u1.doorRequestSlot)) {
                        case -2:
                            ctx->u1.u1.doorRequestSlot =
                                DSWK_BeginNearestDoorRequest(SHEN_NAME_VALUE(ctx->moveConfig->obj_id), &ctx->pos, ctx->mot->basePoseTemplateIndex);
                            break;
                        case -1:
                            ctx->currentOpcode = CycleOpcode_AdvanceScript;
                            break;
                        case 2:
                            break;
                        default:
                            ctx->currentOpcode = CycleOpcode_DoorUse;
                            ctx->currentWaypointPos.x = target.x;
                            ctx->currentWaypointPos.y = target.y;
                            ctx->currentWaypointPos.z = target.z;
                            if (ArePointsWithinSquareRange(&ctx->pos, &target, 9.0f)) {
                                ctx->currentWaypointPos.x = target.x;
                                ctx->currentWaypointPos.y = target.y;
                                ctx->currentWaypointPos.z = target.z;
                            }
                            if (ctx->mot)
                                MOTI_SetPlaybackRate(ctx->mot, 1.0f);
                            ctx->pathMoveSpeed = 1.0f;
                            ctx->baseMoveSpeed = ctx->pathMoveSpeed;
                            break;
                        }
                    }
                } else {
                    ctx->pos.x = 10000.0f;
                    ctx->pos.y = 10000.0f;
                    ctx->pos.z = 10000.0f;
                    currentOpcode = CycleOpcode_RemoveCharacter;
                }
            }
            break;
        case CycleOpcode_DoorUse:
            ((CycleDoorFlagBits *)(&ctx->flags))->reserved31 = 0;
            ((CycleDoorFlagBits *)(&ctx->flags))->reserved24 = 0;
            if (motnSteeringActive) {
                if (DSWK_GetRequestState(ctx->u1.u1.doorRequestSlot) != 1) {
                    currentOpcode = CycleOpcode_RemoveCharacter;
                    obj = ctx->obj;
                    if (obj) {
                        CHAR_GetPosition(obj, &ctx->pos);
                        ctx->desiredPathYaw = charaGetWorldYaw(obj);
                    }
                } else {
                    AddDynamicTurnVolume(&ctx->currentWaypointPos, 0, 1.5f, 0.0f, 0.0f);
                    return 1;
                }
            } else {
                ctx->pos.x = 10000.0f;
                ctx->pos.y = 10000.0f;
                ctx->pos.z = 10000.0f;
                currentOpcode = CycleOpcode_RemoveCharacter;
            }
            break;
        case CycleOpcode_PayloadYield:
            currentOpcode = CycleOpcode_RemoveCharacter;
            break;
        case CycleOpcode_StartLinkedCycle:
            if (!ExecuteMoveObjState(ctx, &g_cyclePlayerPosition, time, motnSteeringActive, skipBlend))
                currentOpcode = CycleOpcode_RemoveCharacter;
            if (!motnSteeringActive)
                break;
            switch (ctx->moveObjPhase) {
            case CycleMoveObjPhase_ProcessSubcommandsActive:
                ApplyCycleMotion(ctx, 0, 0);
                break;
            case CycleMoveObjPhase_CalcReturnAnchor:
                if (ctx->mot && ctx->mot->previousAnimId == 0xFFFFu)
                    MOTI_SetPlaybackRate(ctx->mot, 0.0f);
                break;
            case CycleMoveObjPhase_BeginPath:
            case CycleMoveObjPhase_BeginReturnPath:
            case CycleMoveObjPhase_ResumePath:
                break;
            case CycleMoveObjPhase_SetIdleAnim:
                if (!ctx->linkedCyclePaused)
                    ApplyCycleMotion(ctx, 1, 0);
                break;
            case CycleMoveObjPhase_SnapToAnchor:
                if (!ctx->linkedCyclePaused)
                    ApplyCycleMotion(ctx, 1, ctx->facingConstraintFlag);
                break;
            case CycleMoveObjPhase_SetReturnArea:
                ApplyCycleMotion(ctx, 1, ctx->facingConstraintFlag);
                break;
            case CycleMoveObjPhase_ProcessSubcommands:
            case CycleMoveObjPhase_ProcessSubcommandsEnd:
                break;
            default:
                ApplyCycleMotion(ctx, 1, 0);
                break;
            }
            break;
        case CycleOpcode_PlayRootedAnim:
            if (!ctx->activeCommandRecord[5] || !motnSteeringActive || !ctx->currentAnimToken || (ctx->mot->motionFlags & 0x200u))
                currentOpcode = CycleOpcode_RemoveCharacter;
            if (motnSteeringActive)
                ApplyCycleMotion(ctx, 1, 0);
            break;
        case CycleOpcode_SetAuxiliaryAnim:
            break;
        case CycleOpcode_SetAnimationState:
            if (!motnSteeringActive || MOTI_IsAnimationComplete(ctx->mot))
                currentOpcode = CycleOpcode_RemoveCharacter;
            if (motnSteeringActive)
                ApplyCycleMotion(ctx, 1, 0);
            break;
        case CycleOpcode_FollowStairPath2D:
            if (!TickStairPath(ctx, motnSteeringActive))
                currentOpcode = CycleOpcode_RemoveCharacter;
            if (motnSteeringActive)
                ApplyStairPathMotion(ctx, 0, 16);
            if (!obj)
                break;
            if (!motnSteeringActive)
                break;
            CHAR_SetWorldPosition(obj, &ctx->pos);
            CHAR_SetWorldYaw(obj, ctx->desiredPathYaw);
            break;
        case CycleOpcode_AuxiliaryAnimationTransition:
            UpdateAuxiliaryMotionTransition(ctx, motnSteeringActive);
            break;
        case CycleOpcode_DriveVehiclePath2D:
            if (!TickCycleVehiclePath(ctx, &g_cyclePlayerPosition, motnSteeringActive))
                currentOpcode = CycleOpcode_RemoveCharacter;
            if (!obj)
                break;
            if (!motnSteeringActive)
                break;
            CHAR_SetWorldPosition(obj, &ctx->pos);
            CHAR_SetWorldYaw(obj, ctx->desiredPathYaw);
            break;
        case CycleOpcode_WaitTurnAnimation:
            TickWaitTurnAnimation_MobjCycle_int32_t(ctx, motnSteeringActive);
            break;
        case CycleOpcode_WaitOutsideRadius:
            TickWaitOutsideRadius_MobjCycle_Vector3(ctx, &g_cyclePlayerPosition);
            break;
        case CycleOpcode_WalkPath3D:
            if (!TickPathFollowMotion(ctx, motnSteeringActive))
                currentOpcode = CycleOpcode_RemoveCharacter;
            break;
        case CycleOpcode_SetVehicleActiveState:
            if (!TickVehicleActiveState(ctx, &g_cyclePlayerPosition, motnSteeringActive))
                currentOpcode = CycleOpcode_RemoveCharacter;
            if (!ctx->obj)
                break;
            CHAR_SetWorldPosition(ctx->obj, &ctx->pos);
            CHAR_SetWorldYaw(ctx->obj, ctx->desiredPathYaw);
            break;
        case CycleOpcode_SetShopShutterState:
            if (!TickCycleShutterCommand(ctx))
                currentOpcode = CycleOpcode_RemoveCharacter;
            break;
        case CycleOpcode_ScriptTransformOverride:
            if (!motnSteeringActive)
                goto skip;
            ApplyCycleMotion(ctx, 1, 0);
            if (!ctx->obj)
                break;
            CHAR_SetWorldPosition(ctx->obj, &ctx->pos);
            CHAR_SetWorldYaw(ctx->obj, ctx->desiredPathYaw);
            break;
        case CycleOpcode_FalseReturnMarker:
            if (motnSteeringActive)
                break;
        default:
        remove:
            currentOpcode = CycleOpcode_RemoveCharacter;
            break;
        }
    }
    if (motnSteeringActive) {
        CHAR_GetPosition(obj, &position);
        position.y += 100.0f;
        position.y = MapProbe_UpdateIntersectionStateAtPoint(&position);
        CHAR_SetWorldPosition(obj, &position);
    }
skip:
    if (currentOpcode && ctx->currentOpcode)
        return 1;
    if (entryOpcode != 8 && entryOpcode != 9 && entryOpcode != 15 && entryOpcode != 16 && entryOpcode != 45 && entryOpcode != 17 && entryOpcode != 46 &&
        entryOpcode != 40)
        ctx->snapToPathStart = 0;

    for (;;) {
        currentOpcode = *command++;
        ctx->currentOpcode = ((CycleOpcode)(currentOpcode));
        if (!currentOpcode || currentOpcode >= 62)
            return 0;
        if (ParseMnrBCommand(ctx, ((char **)(&command)), motnSteeringActive, time))
            break;
        switch (currentOpcode) {
        case CycleOpcode_InitTimedPathIfAreaMatches:
            if (SHEN_NAME_VALUE(ctx->areaID) != SHEN_NAME_VALUE(g_areaIdCopy)) {
                command += 3;
                continue;
            }
            ctx->currentOpcode = CycleOpcode_InitTimedPath;
        case CycleOpcode_InitTimedPath:
            command--;
            if (ctx->moveObjRuntime) {
                BeginBikeMoveObjectRelease(ctx);
                break;
            }
            InitTimedPathMotion_MobjCycle_int32_t(ctx, ((const uint32_t *)(command)), motnSteeringActive);
            command += 4;
            break;
        case CycleOpcode_SetActiveAnimAndMotionVariant:
            command--;
            ApplyActiveAnimAndMotionVariant(ctx, command[1], 0);
            command += 2;
            if (motnSteeringActive)
                ApplyCycleMotion(ctx, 1, 0);
            break;
        case CycleOpcode_SetPositionAndHeading:
            command--;
            if (ctx->moveObjRuntime) {
                BeginBikeMoveObjectRelease(ctx);
                break;
            }
            {
                int32_t *record;
                uint16_t animId;
                record = command;
                command += 5;
                switch (*command) {
                case CycleOpcode_SetActiveAnimAndMotionVariant:
                    ApplyActiveAnimAndMotionVariant(ctx, command[1], 0);
                    command += 2;
                    animId = ctx->activeAnimId;
                    break;
                case CycleOpcode_SetAnimationState:
                    ApplyAnimationStateCommand(ctx, ((const uint32_t *)(command)));
                    command += 4;
                    animId = ctx->activeAnimId;
                    break;
                default:
                    animId = ctx->moveConfig->motionParamIds[0];
                    break;
                }
                if (!BeginPositionAndHeadingMove(ctx, ((const CyclePositionAndYaw *)(record)), motnSteeringActive, animId, 16.0f))
                    ctx->currentOpcode = CycleOpcode_AdvanceScript;
            }
            break;
        case CycleOpcode_ScheduleBoundary:
            ctx->steeringWaitFrames = *command++;
            ctx->currentOpcode = CycleOpcode_WaitHold;
        case CycleOpcode_WaitHold:
            row = CM->currentScheduleEntry;
            if (!row)
                break;
            marker = row->timeOrEndMarker;
            if (marker < time && marker != -1) {
                CM->currentScheduleEntry = row + 1;
                command = ((int32_t *)(row->commandStreamOffset));
                ctx->branchResumeCommandPtr = nullptr;
                ctx->currentOpcode = CycleOpcode_AdvanceScript;
                continue;
            }
            if (!ctx->branchResumeCommandPtr)
                break;
            command = ((int32_t *)(ctx->branchResumeCommandPtr));
            continue;
        case CycleOpcode_WaitSecondsIfAreaMatches:
            if (SHEN_NAME_VALUE(ctx->areaID) != SHEN_NAME_VALUE(g_areaIdCopy)) {
                command += 1;
                continue;
            }
            ctx->currentOpcode = CycleOpcode_WaitSeconds;
        case CycleOpcode_WaitSeconds:
            command--;
            ctx->steeringWaitFrames = time + command[1];
            command += 2;
            break;
        case CycleOpcode_RideVehiclePath2D:
            command--;
            if (!InitVehiclePath2D_MobjCycle_int32_t(ctx, ((const uint32_t *)(command)), 0))
                ctx->currentOpcode = CycleOpcode_AdvanceScript;
            command += 6;
            break;
        case CycleOpcode_DriveForkliftPath2D:
            command--;
            if (!InitVehiclePath2D_MobjCycle_int32_t(ctx, ((const uint32_t *)(command)), 5))
                ctx->currentOpcode = CycleOpcode_AdvanceScript;
            else
                TickForkliftMoveObject(CM, &g_cyclePlayerPosition, motnSteeringActive);
            command += 7;
            break;
        case CycleOpcode_SetAreaTag:
            if (SHEN_NAME_VALUE(ctx->areaID) != *command) {
                SHEN_NAME_VALUE(ctx->areaID) = *command;
                ctx->pos.x = 10000.0f;
                ctx->pos.y = 10000.0f;
                ctx->pos.z = 10000.0f;
                if (!AreaAllowsCycle(SHEN_NAME_VALUE(ctx->areaID)))
                    SHEN_NAME_VALUE(ctx->areaID) = 0;
            }
            command += 1;
            break;
        case CycleOpcode_SetActionMode:
            ctx->modeValue = *command++;
            if (ctx->modeValue != 1)
                StartDoorFacingHandoff_MobjCycle(ctx);
            break;
        case CycleOpcode_SetCollisionSection:
            ctx->proximityGroup = *command++;
            if (ctx->proximityGroup != 0 && ctx->proximityGroup != 1)
                ctx->proximityGroup = 0;
            break;
        case CycleOpcode_BeginTalkMoveToTaggedPosition:
            argument = *command++;
            ctx->currentWaypointPos.x = *((float *)(command++));
            ctx->currentWaypointPos.y = *((float *)(command++));
            ctx->currentWaypointPos.z = *((float *)(command++));
            ctx->u1.u.talkMoveFlags = *command++;
            ctx->u1.u.talkMoveAvoidanceState = 1;
            if (BeginTalkMoveObjectState(ctx, argument, ctx->currentWaypointPos.x, ctx->currentWaypointPos.y, ctx->currentWaypointPos.z) == 0)
                ctx->currentOpcode = CycleOpcode_AdvanceScript;
            break;
        case CycleOpcode_WaitForTaggedCycleInRadius:
        case CycleOpcode_WaitForTaggedTalkMoveInRadius:
            argument = *command++;
            ctx->workFloat4C = *((float *)(command++));
            ctx->steeringWaitFrames = time + 1200;
            if (BeginTaggedWait(ctx, argument, ctx->workFloat4C) == 0)
                ctx->currentOpcode = CycleOpcode_AdvanceScript;
            break;
        case CycleOpcode_RequestNearestDoorTransition:
            if (motnSteeringActive && ctx->moveConfig && ctx->obj && ctx->mot) {
                int32_t yaw;
                ctx->moveTargetPos = ctx->pos;
                yaw = ctx->desiredPathYaw;
                if (!DSWK_ResolveNearestApproach(&ctx->moveTargetPos, &yaw))
                    break;
                ctx->moveTargetYaw = yaw;
                ctx->currentWaypointPos.x = ctx->moveTargetPos.x;
                ctx->currentWaypointPos.y = ctx->moveTargetPos.y;
                ctx->currentWaypointPos.z = ctx->moveTargetPos.z;
                if (!ArePointsWithinSquareRange(&ctx->pos, &ctx->moveTargetPos, g_cycle_distance_check)) {
                    ctx->currentOpcode = CycleOpcode_AdvanceScript;
                    ctx->pos.x = 1000.0f;
                    ctx->pos.y = 0.0f;
                    ctx->pos.z = 1000.0f;
                    break;
                }
                MOTI_SetPlaybackRate(ctx->mot, 1.0f);
                ctx->u1.u1.doorRequestSlot = -1;
                ctx->moveTargetPos = ctx->pos;
                ctx->desiredPathYaw = yaw;
                BeginPositionAndHeadingMove(ctx, nullptr, motnSteeringActive, ctx->moveConfig->motionParamIds[0], 16.0f);
                ctx->currentOpcode = CycleOpcode_RequestNearestDoorTransition;
            } else {
                ctx->currentOpcode = CycleOpcode_AdvanceScript;
                ctx->pos.x = 1000.0f;
                ctx->pos.y = 0.0f;
                ctx->pos.z = 1000.0f;
            }
            break;
        case CycleOpcode_SetTalkStatus:
            ctx->scriptContextValue = *command++;
            break;
        case CycleOpcode_BeginObjectInteraction:
            command--;
            QueueObjectInteraction_MobjCycle(ctx, ((const uint32_t *)(command)));
            command += 12;
            break;
        case CycleOpcode_EndObjectInteraction:
            RemoveObjectInteraction(ctx, *command++);
            break;
        case CycleOpcode_Transform:
            command--;
            TransformObjectInteraction(ctx, ((const uint32_t *)(command)));
            command += 3;
            break;
        case CycleOpcode_PayloadYield:
            command--;
            command += 5;
            break;
        case CycleOpcode_StartLinkedCycle:
            command--;
            if (time < 300)
                initial = 1;
            else
                initial = 0;
            if (!InitializeMoveObjContext_MobjCycle_int32_t(ctx, ((const uint32_t *)(command)), initial))
                ctx->currentOpcode = CycleOpcode_AdvanceScript;
            command = command + command[4];
            break;
        case CycleOpcode_PlayRootedAnim:
            command--;
            if (ctx->motnSteeringActive == 1)
                FreeIfDoorOpeningAnim_MobjCycle(ctx);
            ApplySecondaryMotionCommand(ctx, ((const uint32_t *)(command)));
            command += 6;
            if (motnSteeringActive)
                ApplyCycleMotion(ctx, 1, 0);
            break;
        case CycleOpcode_SetAuxiliaryAnim:
            command--;
            ApplyAuxiliaryMotionCommand(ctx, ((const uint32_t *)(command)));
            ctx->currentOpcode = CycleOpcode_AdvanceScript;
            command += 4;
            break;
        case CycleOpcode_SetAnimationState:
            command--;
            ApplyAnimationStateCommand(ctx, ((const uint32_t *)(command)));
            command += 4;
            if (motnSteeringActive)
                ApplyCycleMotion(ctx, 1, 0);
            break;
        case CycleOpcode_FollowStairPath2D:
            command--;
            InitStairPath2D_MobjCycle(ctx, ((const uint32_t *)(command)));
            command += 5;
            break;
        case CycleOpcode_DriveVehiclePath2D:
            command--;
            InitBikePathRuntime(ctx, ((const uint32_t *)(command)));
            command += 5;
            break;
        case CycleOpcode_ArmOutsideRadiusFallback:
            command--;
            ApplyOutsideRadiusFallbackNullsub(ctx, command);
            command += 9;
            break;
        case CycleOpcode_SavePointerMarker:
            ctx->branchResumeCommandPtr = ((char *)(command));
            break;
        case CycleOpcode_WalkPath3DIfAreaMatches:
            if (SHEN_NAME_VALUE(ctx->areaID) != SHEN_NAME_VALUE(g_areaIdCopy)) {
                command += 2;
                continue;
            }
            ctx->currentOpcode = CycleOpcode_WalkPath3D;
        case CycleOpcode_WalkPath3D:
            command--;
            if (ctx->moveObjRuntime) {
                BeginBikeMoveObjectRelease(ctx);
                break;
            }
            InitPathFollowMotion(ctx, ((const uint32_t *)(command)), motnSteeringActive);
            command += 3;
            break;
        case CycleOpcode_SetVehicleActiveState:
            command--;
            if (!BeginVehicleActiveState(ctx, ((const uint32_t *)(command)), 0))
                ctx->currentOpcode = CycleOpcode_AdvanceScript;
            command += 7;
            break;
        case CycleOpcode_SetShopShutterState:
            command--;
            if (!BeginShopShutterCommand(ctx, ((const uint32_t *)(command))))
                ctx->currentOpcode = CycleOpcode_AdvanceScript;
            command += 9;
            break;
        case CycleOpcode_GetOtherChara:
            ctx->humansIdx = GetHumanIndex(*command++);
            break;
        case CycleOpcode_CreateCharacter:
            command--;
            InitializeCycleCharacter(ctx, ((const uint32_t *)(command)));
            command += 5;
            break;
        case CycleOpcode_SetPositionAndHeadingImmediate:
            command--;
            ctx->pos.x = ((float *)(command))[1];
            ctx->pos.y = ((float *)(command))[2];
            ctx->pos.z = ((float *)(command))[3];
            ctx->desiredPathYaw = command[4];
            command += 5;
            ctx->currentOpcode = CycleOpcode_AdvanceScript;
            break;
        case CycleOpcode_SetForcedMotionToken:
            ctx->forcedMotionToken = *command++;
            break;
        case CycleOpcode_SetSteeringProfile:
            if (*command++)
                ctx->steeringProfile = 1;
            else
                ctx->steeringProfile = 0;
            RecomputeSteeringExtents(ctx);
            break;
        case CycleOpcode_FalseReturnMarker:
            if (!motnSteeringActive)
                continue;
            break;
        default:
            break;
        }
        break;
    }
    ctx->cycleCommandPtr = ((char *)(command));
    return 1;
}

uint32_t ReplayCycleCommand(MobjCycle *cycle, int32_t time, int32_t *commandState) {
    uint32_t keepParsing;
    uint32_t *command = ((uint32_t *)(cycle->cycleCommandPtr));
    const int32_t opcode = ((int32_t)(*command));
    if (!opcode || opcode >= 62) {
        cycle->currentOpcode = CycleOpcode_RemoveCharacter;
        return 0;
    } else {
        cycle->currentOpcode = ((CycleOpcode)(opcode));
        keepParsing = 1;
        if (!ReplayMnrBCommand(cycle, time, &command, &keepParsing)) {
            switch (opcode) {
            case CycleOpcode_InitTimedPath:
                keepParsing = RestoreTimedPath(cycle, command, time, commandState);
                SHEN_ATTR(fallthrough);
            case CycleOpcode_InitTimedPathIfAreaMatches:
                command += 4;
                break;
            case CycleOpcode_WalkPath3D:
            case CycleOpcode_WalkPath3DIfAreaMatches:
                command += 3;
                break;
            case CycleOpcode_SetActiveAnimAndMotionVariant:
                ApplyActiveAnimAndMotionVariant(cycle, ((uint16_t)(command[1])), 0);
                SHEN_ATTR(fallthrough);
            case CycleOpcode_WaitSecondsIfAreaMatches:
                command += 2;
                break;
            case CycleOpcode_SetPositionAndHeading: {
                const uint32_t *record = command;
                Vector3 *pos = &cycle->pos;
                pos->x = ((const float *)record)[1];
                pos->y = ((const float *)record)[2];
                pos->z = ((const float *)record)[3];
                cycle->desiredPathYaw = ((int16_t)(record[4]));
                command += 5;
            }
                break;
            case CycleOpcode_ScheduleBoundary:
                command += 2;
                keepParsing = 0;
                break;
            case CycleOpcode_WaitSeconds:
                *commandState = ((int32_t)(((uint32_t)(*commandState)) + command[1]));
                command += 2;
                if (*commandState > time)
                    keepParsing = 0;
                break;
            case CycleOpcode_RideVehiclePath2D:
                cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                command += 6;
                break;
            case CycleOpcode_DriveForkliftPath2D:
                cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                command += 7;
                break;
            case CycleOpcode_SetAreaTag:
                if (SHEN_NAME_VALUE(cycle->areaID) != command[1]) {
                    SHEN_NAME_VALUE(cycle->areaID) = command[1];
                    cycle->pos.x = 10000.0f;
                    cycle->pos.y = 10000.0f;
                    cycle->pos.z = 10000.0f;
                }
                command += 2;
                break;
            case CycleOpcode_SetActionMode:
                cycle->modeValue = command[1];
                command += 2;
                break;
            case CycleOpcode_SetCollisionSection:
                cycle->proximityGroup = ((uint8_t)(command[1]));
                command += 2;
                break;
            case CycleOpcode_BeginTalkMoveToTaggedPosition:
                command += 6;
                break;
            case CycleOpcode_WaitForTaggedCycleInRadius:
            case CycleOpcode_WaitForTaggedTalkMoveInRadius:
                command += 3;
                break;
            case CycleOpcode_SetTalkStatus:
                cycle->scriptContextValue = ((int32_t)(command[1]));
                command += 2;
                break;
            case CycleOpcode_BeginObjectInteraction:
                QueueObjectInteraction_MobjCycle(cycle, command);
                command += 12;
                break;
            case CycleOpcode_EndObjectInteraction:
                RemoveObjectInteraction(cycle, command[1]);
                command += 2;
                break;
            case CycleOpcode_Transform:
                TransformObjectInteraction(cycle, command);
                command += 3;
                break;
            case CycleOpcode_WaitHold:
                keepParsing = 0;
                ++command;
                break;
            case CycleOpcode_RemoveCharacter:
            case CycleOpcode_RequestNearestDoorTransition:
            case CycleOpcode_WaitTurnAnimation:
            case CycleOpcode_WaitOutsideRadius:
            case CycleOpcode_FalseReturnMarker:
                ++command;
                break;
            case CycleOpcode_PayloadYield:
                cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                command += 5;
                break;
            case CycleOpcode_StartLinkedCycle:
                if (IsCurrentTimetableRow(command, time, *commandState)) {
                    if (InitializeMoveObjContext_MobjCycle_int32_t(cycle, command, 1))
                        keepParsing = 0;
                } else if (InitializeMoveObjContext_MobjCycle_int32_t(cycle, command, 1)) {
                    EndMoveObjForHistory_MobjCycle_uint32_t(cycle, command);
                }
                command += command[4];
                break;
            case CycleOpcode_PlayRootedAnim:
                if (cycle->motnSteeringActive == 1)
                    FreeIfDoorOpeningAnim_MobjCycle(cycle);
                ApplySecondaryMotionCommand(cycle, command);
                command += 6;
                break;
            case CycleOpcode_SetAuxiliaryAnim:
                ApplyAuxiliaryMotionCommand(cycle, command);
                command += 4;
                break;
            case CycleOpcode_SetAnimationState:
                ApplyAnimationStateCommand(cycle, command);
                command += 4;
                break;
            case CycleOpcode_FollowStairPath2D:
                command += 5;
                break;
            case CycleOpcode_DriveVehiclePath2D:
                command += 5;
                break;
            case CycleOpcode_ArmOutsideRadiusFallback:
                ApplyOutsideRadiusFallbackNullsub();
                command += 9;
                break;
            case CycleOpcode_SavePointerMarker:
                ++command;
                cycle->branchResumeCommandPtr = ((char *)(command));
                break;
            case CycleOpcode_SetVehicleActiveState:
                BeginVehicleActiveState(cycle, command, 1);
                command += 7;
                break;
            case CycleOpcode_SetShopShutterState:
                DispatchCycleShutterCommand(cycle, command, *commandState);
                command += 9;
                break;
            case CycleOpcode_GetOtherChara:
                cycle->humansIdx = GetHumanIndex(command[1]);
                command += 2;
                break;
            case CycleOpcode_CreateCharacter:
                InitializeCycleCharacter(cycle, command);
                command += 5;
                break;
            case CycleOpcode_SetPositionAndHeadingImmediate:
                cycle->pos.x = ((const float *)command)[1];
                cycle->pos.y = ((const float *)command)[2];
                cycle->pos.z = ((const float *)command)[3];
                cycle->desiredPathYaw = ((int16_t)(command[4]));
                command += 5;
                cycle->currentOpcode = CycleOpcode_AdvanceScript;
                break;
            case CycleOpcode_SetForcedMotionToken:
                cycle->forcedMotionToken = command[1];
                command += 2;
                break;
            case CycleOpcode_SetSteeringProfile:
                if (command[1])
                    cycle->steeringProfile = 1;
                else
                    cycle->steeringProfile = 0;
                RecomputeSteeringExtents(cycle);
                command += 2;
                break;
            case CycleOpcode_Reserved3A:
            case CycleOpcode_Reserved3B:
                ++command;
                break;
            default:
                RecordDebugIdentifier(SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
                break;
            }
        }
        cycle->cycleCommandPtr = ((char *)(command));
    }
    return keepParsing;
}

uint32_t TickVehicleTargetApproach(MobjCycle *cycle, int32_t live);

void UpdateEntityOverPositionWithFlags_MobjCycle_int32_t(MobjCycle *cycle, int32_t restoreIdle) {
    if (!cycle)
        return;
    if (cycle->moveConfig && cycle->moveConfig->cycleClassCode < 4 && !cycle->moveObjRuntime)
        cycle->steeringHalfDepth = cycle->savedSteeringHalfDepth;
    if (cycle->groundTransformMode) {
        if ((cycle->groundTransformMode == 3 || cycle->groundTransformMode == 5) && cycle->obj) {
            cycle->desiredPathYaw = ((int16_t)(charaGetWorldYaw(cycle->obj)));
            CHAR_GetPosition(cycle->obj, &cycle->pos);
            charaCancelMoveRequest(cycle->obj, restoreIdle);
        }
        cycle->groundTransformMode = 0;
        cycle->workFloat4C = 0.0f;
    }
    if (restoreIdle)
        cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
}

void SubmitXMPTMoveWithCycleParams(MobjCycle *cycle, Character *character, const Vector3 *target, int16_t yaw, uint16_t animation) {
    Vector3 probe;
    float rate;
    const uint16_t *ids;
    uint32_t locomotion[24];
    if (!cycle->moveConfig || !character)
        return;
    probe.x = cycle->pos.x;
    probe.y = cycle->pos.y + 100.0f;
    probe.z = cycle->pos.z;
    cycle->pos.y = MapProbe_UpdateIntersectionStateAtPoint(&probe);
    CHAR_SetWorldPosition(character, &cycle->pos);
    ids = cycle->moveConfig->motionParamIds;
    locomotion[0] = ids[8];
    locomotion[1] = ids[17];
    locomotion[2] = ids[18];
    locomotion[3] = ids[19];
    locomotion[4] = ids[20];
    locomotion[5] = 0;
    locomotion[6] = ids[13];
    locomotion[7] = ids[14];
    locomotion[8] = ids[15];
    locomotion[9] = ids[16];
    locomotion[10] = 8;
    locomotion[11] = 17;
    locomotion[12] = 26;
    locomotion[13] = 35;
    locomotion[14] = 14;
    locomotion[15] = 19;
    locomotion[16] = 16;
    locomotion[17] = ids[0];
    locomotion[18] = ids[0];
    locomotion[19] = ids[0];
    locomotion[20] = ids[0];
    locomotion[21] = ids[0];
    locomotion[22] = ids[0];
    locomotion[23] = 0;
    rate = cycle->moveConfig->motionRadiusTimingScalar;
    if (SHEN_FABS(rate) < 1.1920929e-07f)
        rate = 0.041666664f;
    charaSubmitMoveRequest(character, target, yaw, animation, locomotion, rate, 4);
}

float DistanceXZWithEpsilon(SHEN_CREF(Vector3) first, SHEN_CREF(Vector3) second) {
    float x = first.x - second.x;
    float z = first.z - second.z;
    if (SHEN_FABS(x) < 1.1920929e-07f)
        x = 0.0f;
    if (SHEN_FABS(z) < 1.1920929e-07f)
        z = 0.0f;
    return SHEN_SQRT(SHEN_FMA(x, x, z * z));
}

uint32_t TickFixedStepMoveToTarget(MobjCycle *cycle) {
    float distance;
    float inverse;
    float x = cycle->moveTargetPos.x - cycle->pos.x;
    float z = cycle->moveTargetPos.z - cycle->pos.z;
    if (SHEN_FABS(x) < 1.1920929e-07f)
        x = 0.0f;
    if (SHEN_FABS(z) < 1.1920929e-07f)
        z = 0.0f;
    distance = CalculatePlanarMagnitude(x, z);
    if (distance < 0.041666664f) {
        cycle->pos = cycle->moveTargetPos;
        cycle->desiredPathYaw = cycle->moveTargetYaw;
        cycle->activeAnimId = cycle->requestedAnimation;
        cycle->groundTransformMode = 0;
        return 0;
    }
    inverse = 1.0f / distance;
    x *= inverse;
    z *= inverse;
    if (SHEN_FABS(x) < 1.1920929e-07f)
        x = 0.0f;
    if (SHEN_FABS(z) < 1.1920929e-07f)
        z = 0.0f;
    cycle->pos.x = SHEN_FMA(0.041666664f, x, cycle->pos.x);
    cycle->pos.z = SHEN_FMA(0.041666664f, z, cycle->pos.z);
    cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
    cycle->desiredPathYaw = ((int16_t)(Shenmue_Atan2Fixed(-x, -z)));
    return 1;
}

uint32_t RandomPositionMoveRetryFrames() {
    return (RandomInt() % 3U + 1U) * 30U;
}

uint32_t TickPositionAndHeadingMove(MobjCycle *cycle, int32_t live) {
    uint32_t active;
    Character *chara;
    MotionInformationWork *motion;
    uint16_t animId;
    uint32_t blocked;
    const MobjData *config;
    if (!cycle)
        return 0;
    if (!cycle->moveConfig)
        return 0;
    config = cycle->moveConfig;
    if ((int32_t)config->cycleClassCode >= 4)
        return TickVehicleTargetApproach(cycle, live);
    active = 1;
    cycle->resumePositionCapturePending = active;
    if (live) {
        chara = cycle->obj;
        motion = cycle->mot;
        if (motion) {
            cycle->activeAnimId = MOTI_GetCurrentAnimationId(motion);
            MOTM_SetActive(chara, 1);
            CHAR_GetPosition(chara, &cycle->pos);
            cycle->desiredPathYaw = ((int16_t)(charaGetWorldYaw(chara)));
        }
    } else {
        motion = nullptr;
        chara = nullptr;
    }
    animId = config->motionParamIds[0];
    if (chara && charaHasBlockingTPMRequest(chara))
        blocked = 1;
    else
        blocked = 0;
    switch (cycle->groundTransformMode) {
    case 1:
        if (chara && motion) {
            if (!blocked) {
                cycle->workFloat4C = 1.0f;
                SubmitXMPTMoveWithCycleParams(cycle, chara, &cycle->moveTargetPos, cycle->moveTargetYaw, cycle->requestedAnimation);
                cycle->steeringBlockedFrames = 0;
                cycle->groundTransformMode = 3;
            }
        } else {
            active = TickFixedStepMoveToTarget(cycle);
        }
        break;
    case 2:
    case 4:
        cycle->steeringBlockedFrames = ((int32_t)(cycle->steeringBlockedFrames)) > 0 ? ((int32_t)(cycle->steeringBlockedFrames)) - 1 : 0;
        if (chara && motion) {
            if (blocked) {
                TickFixedStepMoveToTarget(cycle);
            } else if (((int32_t)(cycle->steeringBlockedFrames)) <= 0) {
                int16_t yaw;
                Vector3 target;
                cycle->groundTransformMode = cycle->workFloat4C < 0.0f ? 4 : 2;
                if (cycle->groundTransformMode == 2) {
                    cycle->groundTransformMode = 3;
                    target = cycle->moveTargetPos;
                    yaw = cycle->moveTargetYaw;
                    animId = cycle->requestedAnimation;
                } else {
                    float deltaX;
                    float deltaZ;
                    cycle->groundTransformMode = 5;
                    deltaX = cycle->currentWaypointPos.x - cycle->pos.x;
                    deltaZ = cycle->currentWaypointPos.z - cycle->pos.z;
                    if (SHEN_FABS(deltaX) < 1.1920929e-07f)
                        deltaX = 0.0f;
                    if (SHEN_FABS(deltaZ) < 1.1920929e-07f)
                        deltaZ = 0.0f;
                    if (SHEN_FABS(deltaX) < 1.1920929e-07f && SHEN_FABS(deltaZ) < 1.1920929e-07f)
                        yaw = cycle->desiredPathYaw;
                    else
                        yaw = ArcTan2Fixed(deltaX, deltaZ);
                    target.x = cycle->currentWaypointPos.x;
                    target.y = cycle->currentWaypointPos.y;
                    target.z = cycle->currentWaypointPos.z;
                }
                SubmitXMPTMoveWithCycleParams(cycle, chara, &target, yaw, animId);
            }
        } else {
            cycle->groundTransformMode = 1;
            active = TickFixedStepMoveToTarget(cycle);
        }
        break;
    case 3:
    case 5:
        if (chara && motion) {
            Vector3 target;
            uint16_t targetAnimId;
            float distance;
            float x;
            float z;
            if (cycle->workFloat4C < 0.0f) {
                target.x = cycle->currentWaypointPos.x;
                target.y = cycle->currentWaypointPos.y;
                target.z = cycle->currentWaypointPos.z;
                targetAnimId = animId;
                cycle->groundTransformMode = 5;
            } else {
                target = cycle->moveTargetPos;
                targetAnimId = cycle->requestedAnimation;
                cycle->groundTransformMode = 3;
            }
            cycle->activeAnimId = MOTI_GetCurrentAnimationId(motion);
            x = cycle->steeringTarget.x - cycle->pos.x;
            z = cycle->steeringTarget.z - cycle->pos.z;
            if (SHEN_FABS(x) < 1.1920929e-07f)
                x = 0.0f;
            if (SHEN_FABS(z) < 1.1920929e-07f)
                z = 0.0f;
            distance = CalculatePlanarMagnitude(x, z);
            if (!charaIsActiveMode(chara, 4)) {
                x = cycle->pos.x - target.x;
                z = cycle->pos.z - target.z;
                if (SHEN_FABS(x) < 1.1920929e-07f)
                    x = 0.0f;
                if (SHEN_FABS(z) < 1.1920929e-07f)
                    z = 0.0f;
                if (CalculatePlanarMagnitude(x, z) < 0.099999994f) {
                    if (cycle->workFloat4C < 0.0f) {
                        cycle->groundTransformMode = 2;
                        cycle->steeringBlockedFrames = (RandomInt() % 3U + 1U) * 30U;
                        cycle->workFloat4C = 1.0f;
                    } else {
                        cycle->groundTransformMode = active = 0;
                        cycle->workFloat4C = 0.0f;
                    }
                    cycle->activeAnimId = targetAnimId;
                } else if (cycle->workFloat4C < 0.0f) {
                    cycle->groundTransformMode = 2;
                    cycle->steeringBlockedFrames = (RandomInt() % 3U + 1U) * 30U;
                    cycle->workFloat4C = 1.0f;
                } else {
                    cycle->groundTransformMode = 4;
                    cycle->steeringBlockedFrames = 0;
                    freeTalkConv_SetMoveAndFacingConstraint(
                        chara, &cycle->pos, cycle->desiredPathYaw, animId, 0.0f, cycle->moveConfig->motionRadiusTimingScalar, 0.0f, false);
                    cycle->activeAnimId = animId;
                    cycle->workFloat4C = -1.0f;
                }
            } else if (distance < 0.02f) {
                if (!blocked && ((int32_t)(++cycle->steeringBlockedFrames)) > 7) {
                    const int8_t resumeState = cycle->groundTransformMode;
                    UpdateEntityOverPositionWithFlags_MobjCycle_int32_t(cycle, true);
                    cycle->steeringHalfDepth = 0.0f;
                    cycle->groundTransformMode = resumeState;
                    if (cycle->groundTransformMode == 3) {
                        cycle->workFloat4C = -1.0f;
                        cycle->groundTransformMode = 4;
                        cycle->steeringBlockedFrames = 0;
                    } else {
                        cycle->workFloat4C = 1.0f;
                        cycle->groundTransformMode = 2;
                        cycle->steeringBlockedFrames = (RandomInt() % 3U + 1U) * 30U;
                    }
                }
            } else if (((int32_t)(--cycle->steeringBlockedFrames)) < 0) {
                cycle->steeringBlockedFrames = 0;
            }
        } else {
            UpdateEntityOverPositionWithFlags_MobjCycle_int32_t(cycle, false);
            cycle->steeringHalfDepth = 0.0f;
            active = TickFixedStepMoveToTarget(cycle);
            if (active)
                return active;
            cycle->groundTransformMode = 1;
        }
        break;
    case 0:
        cycle->groundTransformMode = 1;
        active = TickFixedStepMoveToTarget(cycle);
        break;
    default:
        active = blocked;
        break;
    }
    if (!active && !cycle->moveObjRuntime)
        cycle->steeringHalfDepth = cycle->savedSteeringHalfDepth;
    return active;
}

uint32_t IsShownCycleWithinRadius(const Vector3 *position, float radiusSquared) {
    MobjEntry *entry = g_SimSetHead;
    if (!entry)
        return 0;
    for (; entry; entry = entry->nextDormantProgram) {
        if (entry->ctx->modelState) {
            const Vector3 *const other = &entry->ctx->pos;
            float dx = position->x - other->x;
            float dy = position->y - other->y;
            float dz = position->z - other->z;
            dx *= dx;
            dy *= dy;
            dz *= dz;
            if (dx + dy + dz < radiusSquared)
                return 1;
        }
    }
    return 0;
}

void ResetDynamicTurnVolumes() {
    g_dynamicTurnCollisionVolumeCount = 0;
}

void LoadCycleCollisionFunction() {
    g_cycleCollisionFunction = ((const int32_t *)(FindFileSection(nullptr, SHEN_NAME4('C', 'B', 'D', 'M'))));
}

uint32_t BeginWaitMotionFullRestore_MobjCycle_int32_t(MobjCycle *cycle, int32_t active);

void TickWaitTurnAnimation_MobjCycle_int32_t(MobjCycle *cycle, int32_t active) {
    MotionInformationWork *motion;
    Character *chara;
    if (active && !MOTI_IsAnimationComplete(cycle->mot))
        return;
    cycle->currentOpcode = ((CycleOpcode)(cycle->u2.savedTransitionOpcode));
    cycle->desiredPathYaw = ((int16_t)(cycle->desiredPathYaw + ((int16_t)(cycle->u3.u4.transitionYawDelta))));
    cycle->activeAnimId = ((uint16_t)(cycle->u3.u4.transitionAnimation));
    motion = cycle->mot;
    if (motion) {
        chara = cycle->obj;
        motion->pendingTurnEulerDelta.y = 0;
        motion->motionFlags &= ~0x80U;
        if (active && chara) {
            CHAR_GetPosition(chara, &cycle->pos);
            CHAR_SetWorldYaw(chara, cycle->desiredPathYaw);
            if (MOTI_GetCurrentAnimationId(motion) != cycle->activeAnimId) {
                motion->blendMode = 11;
                MOTI_SetPendingAnimation(motion, cycle->activeAnimId);
                motion->blendFrameCount = 20;
                MOTI_SetPlaybackRate(motion, 1.0f);
                if (cycle->activeAnimId == cycle->moveConfig->motionParamIds[8])
                    motion->forcedFrameTime = 8.0f;
                else
                    BeginWaitMotionFullRestore_MobjCycle_int32_t(cycle, active);
            }
        }
    }
}

void TickTransitionDelta_MobjCycle_int32_t(MobjCycle *cycle, int32_t active) {
    MotionInformationWork *motion;
    Character *chara;
    float frame;
    cycle->pos.x += cycle->u3.u4.transitionPositionDelta.x;
    cycle->pos.y += cycle->u3.u4.transitionPositionDelta.y;
    cycle->pos.z += cycle->u3.u4.transitionPositionDelta.z;
    if (active && cycle->mot && ((cycle->mot->motionFlags & 0x10000U) || cycle->mot->frameTimer < 10.0f || cycle->activeAnimId == cycle->moveConfig->motionParamIds[8]))
        return;
    {
        cycle->currentOpcode = ((CycleOpcode)(cycle->u2.savedTransitionOpcode));
        cycle->desiredPathYaw = ((int16_t)(cycle->desiredPathYaw + ((int16_t)(cycle->u3.u4.transitionYawDelta))));
        cycle->activeAnimId = ((uint16_t)(cycle->u3.u4.transitionAnimation));
        cycle->baseMoveSpeed = 0.0f;
        motion = cycle->mot;
        if (motion) {
            motion->blendMode = 11;
            motion->blendFrameCount = 20;
            motion->pendingTurnEulerDelta.y = 0;
            frame = 1.0f;
            MOTI_SetPlaybackRate(motion, frame);
            if (cycle->u3.u4.transitionYawDelta >= 0) {
                motion->trackedNodeIndex = 7;
            } else {
                motion->trackedNodeIndex = 6;
                motion->motionFlags &= ~0x80U;
                frame += 0.5f * ((float)(MOTN_GetFrameCountFromAnimId(cycle->activeAnimId)));
            }
            motion->forcedFrameTime = frame;
            MOTI_SetPendingAnimation(motion, cycle->activeAnimId);
            chara = cycle->obj;
            if (active && chara) {
                MOTM_SetActive(chara, 0);
                CHAR_GetPosition(chara, &cycle->pos);
                CHAR_SetWorldYaw(chara, cycle->desiredPathYaw);
            }
        }
    }
}

uint32_t BeginWaitMotionFullRestore_MobjCycle_int32_t(MobjCycle *cycle, int32_t active) {
    cycle->u2.savedTransitionOpcode = (int16_t)cycle->currentOpcode;
    cycle->currentOpcode = CycleOpcode_WaitMotionFullRestore;
    return 1;
}

void TickWaitMotionFullRestore_MobjCycle(MobjCycle *cycle) {
    if (!cycle->mot)
        cycle->currentOpcode = ((CycleOpcode)(cycle->u2.savedTransitionOpcode));
    else if (!(cycle->mot->motionFlags & 0x10000U))
        cycle->currentOpcode = ((CycleOpcode)(cycle->u2.savedTransitionOpcode));
}

float npcUpdateBaseSpeed_MobjCycle_float(MobjCycle *cycle, uint16_t pathIndex, float unused) {
    float crawl;
    float difference;
    float result;
    float turn;
    int32_t mode;
    const float target = cycle->moveObjSpeedParam;
    const float old = cycle->baseMoveSpeed;
    const int8_t state = ((int8_t)(cycle->bikeSteeringState));
    if (((int32_t)(cycle->reversePathFrames)) > 0)
        mode = 1;
    else if (state == 4 || state == 7)
        mode = -2;
    else if (state == 1 || state == 2 || state == 3)
        mode = 2;
    else if (state == 8)
        mode = -3;
    else if (cycle->pathPointCount - pathIndex > 1)
        mode = 1;
    else
        mode = -1;
    crawl = 0.027777774f;
    difference = old + -0.027777774f;
    switch (mode) {
    case 1:
        if (target > old)
            result = old + (target - old) * 0.005f;
        else
            result = target;
        break;
    case 2:
        if (cycle->approachStartSpeed > target)
            result = target;
        else
            result = cycle->approachStartSpeed;
        break;
    case -1:
        if (old > crawl)
            crawl = SHEN_FMA(0.99499995f, difference, crawl);
        result = crawl;
        break;
    case -2:
        if (cycle->moveObjRuntime) {
            if (cycle->moveObjRuntime->moveObjectKind == 5)
                turn = 0.13888887f;
            else
                turn = target / 2.0f;
        } else if (cycle->moveConfig->cycleClassCode == 6) {
            turn = 0.231481448f;
        } else {
            turn = 0.32407403f;
        }
        if (turn > target)
            turn = target;
        if (old > turn)
            result = old * 0.9f;
        else
            result = old * 1.1f;
        break;
    case -3:
        if (old > crawl)
            crawl = SHEN_FMA(0.9f, difference, crawl);
        result = crawl;
        break;
    }
    if (result < 0.0f)
        result = 0.0f;
    cycle->baseMoveSpeed = result;
    return result;
}

static int32_t g_cycleAreaLimits[3][2] = {{SHEN_NAME4('D', 'C', 'B', 'N'), 2}, {SHEN_NAME4('D', 'M', 'A', 'J'), 0}, {0, -1}};
int32_t CountCyclesInCurrentArea();

uint32_t AreaAllowsCycle(uint32_t area) {
    int32_t (*entry)[2];
    uint32_t allowed = 1;
    if (SHEN_NAME_VALUE(g_areaIdCopy) == area)
        for (entry = g_cycleAreaLimits; (*entry)[0]; ++entry)
            if ((uint32_t)(*entry)[0] == area) {
                if ((*entry)[1] >= CountCyclesInCurrentArea())
                    break;
                allowed = 0;
            }
    return allowed;
}

int32_t CountCyclesInCurrentArea() {
    int32_t index;
    int32_t count = 0;
    MobjEntry *entry = g_MOBJ_pData;
    for (index = 0; index < g_MOBJ_num_entries; ++index, ++entry)
        if (SHEN_NAME_VALUE(entry->ctx->areaID) == SHEN_NAME_VALUE(g_areaIdCopy))
            ++count;
    return count;
}

uint32_t BeginShopShutterCommand(MobjCycle *cycle, const uint32_t *command) {
    int16_t rawAnimation;
    uint16_t animation;
    cycle->morsRequest = ((int32_t)(command[1]));
    cycle->morsCommandStatus = command[2];
    *((float *)(&cycle->scheduledTriggerTime)) = 0.0f;
    rawAnimation = cycle->moveConfig->motionParamIds[0];
    animation = rawAnimation;
    if (cycle->obj && cycle->mot) {
        if (animation != cycle->activeAnimId) {
            freeTalkConv_SetMoveAndFacingConstraint(
                cycle->obj, &cycle->pos, cycle->desiredPathYaw, animation, 0.0f, cycle->moveConfig->motionRadiusTimingScalar, 0.0f, 0);
        } else {
            MOTI_SetPlaybackRate(cycle->mot, cycle->moveConfig->motionRadiusTimingScalar);
            MOTI_SetPendingAnimation(cycle->mot, animation);
        }
        cycle->activeAnimId = animation;
    }
    cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
    return 1;
}

uint32_t TickCycleShutterCommand(MobjCycle *cycle) {
    const int32_t *mors;
    if (!g_shutterCount)
        return 0;
    mors = ((const int32_t *)(&cycle->u3));
    return ((uint32_t)(ControlShopShutter(((shen_name)(mors[7])), mors[10], 0)));
}

#if SHENMUE_IS_S1
void CYCLE_NoOp_1() {
}
#endif

static uint32_t IsDoorApproachBlocked(const Vector3 *position, const Vector3 *target, uint32_t objId, const Vector3 *player, float range) {
    MobjEntry *entry;
    float x;
    float y;
    float z;
    float dot;
    x = target->x - player->x;
    y = target->y - player->y;
    z = target->z - player->z;
    if (x * x + y * y + z * z < range) {
        dot = (player->z - position->z) * (target->z - position->z) + (player->x - position->x) * (target->x - position->x);
        if (dot > 0.0f)
            return 1;
    }
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
        if (SHEN_NAME_VALUE(entry->ctx->moveConfig->obj_id) != objId && ((int16_t)(entry->ctx->currentOpcode)) == CycleOpcode_DoorUse) {
            const Vector3 *const pos = &entry->ctx->pos;
            x = target->x - pos->x;
            y = target->y - pos->y;
            z = target->z - pos->z;
            if (x * x + y * y + z * z < range)
                return 1;
        }
    }
    return 0;
}

void AddDynamicTurnVolume(const Vector3 *position, uint32_t yaw, float halfWidth, float halfDepth, float yawOffset) {
    IntersectionEntry *volume;
    if (g_dynamicTurnCollisionVolumeCount >= 44)
        return;
    volume = &(g_cycleSteeringVolumes[g_dynamicTurnCollisionVolumeCount++]);
    volume->position = *position;
    volume->yaw = yaw;
    volume->halfWidth = halfWidth;
    volume->halfDepth = halfDepth;
    volume->yawOffset = yawOffset;
}

#if SHENMUE_IS_S1
uint32_t HLib_FreeTaskDataDefaultForCycleCollisionObjects() {
    return HLib_FreeTaskDataDefault(g_cycleCollisionObjects);
}
#endif

uint32_t TickWaitOutsideRadius_MobjCycle_Vector3(MobjCycle *cycle, const Vector3 *player) {
    uint32_t result;
    switch (npcClassifySegmentVsCircleXZ(&cycle->pos, &cycle->moveTargetPos, player, 1.0f)) {
    case 0:
    case 2:
    default:
        cycle->currentOpcode = ((CycleOpcode)(((uint16_t)(CYCLE_AS_BITS(cycle->u3.u4.transitionPositionDelta.z)))));
        if (cycle->activeAnimId != cycle->u3.u4.radiusWaitAnimation) {
            MotionInformationWork *motion;
            cycle->activeAnimId = ((uint16_t)(cycle->u3.u4.radiusWaitAnimation));
            motion = cycle->mot;
            if (motion) {
                MOTI_SetPendingAnimation(motion, cycle->activeAnimId);
                motion->blendMode = 11;
                motion->blendFrameCount = 20;
            }
        }
        result = 0;
        break;
    case 1:
    case 3:
        result = 1;
        break;
    }
    return result;
}

void ApplyOutsideRadiusFallbackNullsub() {
}

uint32_t BeginPositionAndHeadingMove(MobjCycle *cycle, const CyclePositionAndYaw *target, int32_t active, uint16_t animation, float maximumDistance) {
    MobjData *config;
    Vector3 *pos;
    Vector3 *goal;
    float dx;
    float dz;
    if (!cycle || !cycle->moveConfig)
        return 0;
    config = cycle->moveConfig;
    cycle->savedSteeringHalfDepth = cycle->steeringHalfDepth;
    if (((int32_t)(config->cycleClassCode)) >= 4) {
        Vector3 player;
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));

        CHAR_GetPosition(control->ryo, &player);
        return BeginVehicleTargetApproach(cycle, target, &player, active);
    }
    pos = &cycle->pos;
    cycle->currentWaypointPos.x = pos->x;
    cycle->currentWaypointPos.y = pos->y;
    cycle->currentWaypointPos.z = pos->z;
    if (target) {
        cycle->moveTargetPos.x = target->position.x;
        cycle->moveTargetPos.y = (0x00800000U > CYCLE_AS_BITS(target->position.y) || CYCLE_AS_BITS(target->position.y) > 0x7f7fffffU) && (0x80800000U > CYCLE_AS_BITS(target->position.y) || CYCLE_AS_BITS(target->position.y) > 0xff7fffffU) && CYCLE_AS_BITS(target->position.y) != 0 && CYCLE_AS_BITS(target->position.y) != 0x80000000U ? 0.0f : target->position.y;
        cycle->moveTargetPos.z = target->position.z;
        cycle->moveTargetYaw = ((int16_t)(target->yaw));
    }
    goal = &cycle->moveTargetPos;
    if ((0x00800000U > CYCLE_AS_BITS(pos->y) || CYCLE_AS_BITS(pos->y) > 0x7f7fffffU) && (0x80800000U > CYCLE_AS_BITS(pos->y) || CYCLE_AS_BITS(pos->y) > 0xff7fffffU) && CYCLE_AS_BITS(pos->y) != 0 && CYCLE_AS_BITS(pos->y) != 0x80000000U)
        pos->y = 0.0f;
    if ((0x00800000U > CYCLE_AS_BITS(goal->y) || CYCLE_AS_BITS(goal->y) > 0x7f7fffffU) && (0x80800000U > CYCLE_AS_BITS(goal->y) || CYCLE_AS_BITS(goal->y) > 0xff7fffffU) && CYCLE_AS_BITS(goal->y) != 0 && CYCLE_AS_BITS(goal->y) != 0x80000000U)
        goal->y = 0.0f;
    dx = pos->x - goal->x;
    dz = pos->z - goal->z;
    if (SHEN_FABS(dx) < 1.1920929e-07f)
        dx = 0.0f;
    if (SHEN_FABS(dz) < 1.1920929e-07f)
        dz = 0.0f;
    if (CalculatePlanarMagnitude(dx, dz) > maximumDistance || SHEN_NAME_VALUE(g_areaIdCopy) != SHEN_NAME_VALUE(cycle->areaID)) {
        cycle->pos = *goal;
        cycle->desiredPathYaw = cycle->moveTargetYaw;
        cycle->activeAnimId = animation;
        return 0;
    }
    cycle->groundTransformMode = 1;
    cycle->animStateMode = 0;
    if (!cycle->moveObjRuntime)
        cycle->steeringHalfDepth = 0.0f;
    cycle->requestedAnimation = animation;
    cycle->animMoveSpeedScale = 0.041666664f;
    cycle->workFloat4C = 1.0f;
    if (active && cycle->mot)
        MOTI_SetPlaybackRate(cycle->mot, config->motionRadiusTimingScalar);
    return TickPositionAndHeadingMove(cycle, active);
}
#endif
