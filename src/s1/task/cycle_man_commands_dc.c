#include "common/types_dc.h"
#include "shenmue_dc.h"
#include "s1/vector_copy_dc.h"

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

#include "s1/task/came_dc.h"
#include "s1/task/drwp_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/legacy_renderer_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/map_frustum_dc.h"
#include "s1/task/cycle_human_packages_dc.h"
#include "s1/face_dc.h"
#include "s1/initialization_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/osage_dc.h"
#include "s1/task/wexe_dc.h"
#include "platform/dc/ninja_dc.h"
#include "s1/task/cycle_chair_retail_dc.h"
#include "s1/task/time_dc.h"

extern Vector3 g_cycleEyePosition;
extern int32_t g_cycleDormantCount;
extern int32_t g_cycleScriptCount;
extern int32_t g_cyclePlayerMoved;
MobjEntry *SortQueueDistancePass(MobjEntry *head);
MobjEntry *SortQueueByDistance(MobjEntry *head);
bool IsCycleInSimSet(const MobjCycle *cycle);
#if !defined(SHENMUE_S1_SHC)
MobjEntry *SortCycleQueue(MobjEntry *entry, int32_t simulated);
#define SortQueueDistancePass(entry) SortCycleQueue(entry, 0)
#define SortQueueByDistance(entry) SortCycleQueue(entry, 1)
#endif

int32_t Weather_ProcessRain();
void AttachEntityAndInitCycle(Character *character, int32_t hidden);
void MaterializeCycle(MobjCycle *cycle, int32_t raining);
bool IsVehicleCycleBlocked(MobjCycle *cycle);
void UpdateShopShutters();
uint32_t GetHumanResourceBytes(int32_t index);
void HideVehicleNode(Character *character, int32_t node);
void PublishVisibleMoveObject(MobjCycle *cycle);
void PublishVisibleParkedMoveObjects();
void AppendParkedVehicleSteeringVolumes();
void UpdateDobuitaContainment();
void UpdateClass6DoorNodes();
void UpdateVehicleWheelNodes(MobjEntry *entry);
int32_t GetBikeSoundsForArea(MobjCycle *cycle);
void ApplyUmbrellaWalk(MobjCycle *cycle);
void WrapLinkedCycleEndTimes(void);
void MOTM_ResetCycleRequests(Character *character);

void ResetCycleForScheduleRestart(MobjCycle *cycle) {
    ResetCycleModelState(cycle);
    cycle->currentAnimToken = 0;
    cycle->animHandleActive = 0;
    cycle->proximityGroup = 0;
    cycle->create_chara_name[0] = 0;
    if (cycle->taggedPayloadList)
        ReleaseTaggedPayloads(cycle);
    if (cycle->moveObjRuntime) {
        ReleaseDynamicObject(cycle->moveObjRuntime);
        cycle->moveObjRuntime = nullptr;
    }
}

#include "s1/task/pack_base_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <stdio.h>
#include <string.h>

void Init() {
    MobjEntry *next;
    int32_t index;
    MobjCycle *cycle;
    MobjEntry *entry;
    int32_t output;
    int32_t programCount;
    TimeContext date;
    char directory[32];
    timeContextType_t type;
    g_cycle_distance_check = g_areaIdCopy == AREA_JOMO ? 2.25f : 9.0f;
    if (!g_MOBJ_needs_new_update) {
        const int32_t seconds = GetCurrentTime();
        if (((int32_t)(g_prevCycleSeconds)) < seconds - 600 || ((int32_t)(g_prevCycleSeconds)) > seconds + 600)
            g_MOBJ_needs_new_update = 1;
    }
    g_cyclTalkCycleActive = 0;
    g_cm_unk_flag = 1;
    g_bHasLoadedHuman = 0;

    sprintf(directory, "scene/%02d/stream", ((int)(g_sceneId)));

    type = ConstructTimeContext(&date);
    if (g_MOBJ_needs_new_update) {
        g_DormantPrograms = nullptr;
        g_NearQueue = nullptr;
        g_SimSetHead = nullptr;
        g_PromoteList = nullptr;
        g_MidQueue = nullptr;
        g_LoadQueue = nullptr;
        g_FarQueue = nullptr;
        g_RunningPrograms = nullptr;
        for (index = 0; index < g_MOBJ_num_entries; ++index) {
            MobjEntry *previous;
            cycle = &g_MOBJ_Cycles[index];
            entry = &g_MOBJ_pData[index];
            if (!index) {
                g_DormantPrograms = entry;
                previous = nullptr;
            } else {
                previous = &g_MOBJ_pData[index - 1];
                previous->nextDormantProgram = entry;
            }
            entry->currentScheduleEntry = nullptr;
            entry->ctx = cycle;
            entry->prev_or_backlink = previous;
            entry->nextDormantProgram = nullptr;
            memset(cycle, 0, sizeof(MobjCycle));
            cycle->currentOpcode = 0;
            cycle->humansIdx = index;
            cycle->areaID = 0;
            cycle->modeValue = 2;
            cycle->obj = nullptr;
            cycle->mot = nullptr;
            cycle->xmResumeState = 0;
            cycle->moveConfig = nullptr;
            cycle->u.trackedMobj = nullptr;
            cycle->scriptContextValue = 0;
            cycle->taggedPayloadList = nullptr;
            cycle->moveObjRuntime = nullptr;
            cycle->loadQueueDisposition = 0;
            cycle->loadedBinHandle = nullptr;
            cycle->activeCommandRecord = nullptr;
            cycle->linkedCycleState = 0;
            cycle->secondaryCommand = nullptr;
            cycle->currentAnimToken = 0;
            cycle->animHandleActive = 0;
            cycle->u7.selectedMotionToken = 0;
            cycle->animStateMode = 0;
            cycle->moveObjBaseYaw = 0;
            cycle->moveObjPhase = 0;
            cycle->linkedCycleEndTime = 0;
            cycle->moveObjCommand = nullptr;
            cycle->moveObjSubcommandCount = 0;
            cycle->moveObjSubcommandIndex = 0;
            cycle->motionBlendFrames = 5;
            cycle->steeringHalfWidth = 0.0f;
            cycle->steeringHalfDepth = 0.0f;
            cycle->animMoveSpeedScale = kCycleBaseMoveScale;
            cycle->steeringWaitFrames = 0;
            cycle->dist = 3.0f;
            cycle->range = 1.5f;
            cycle->retained14a = 0;
            cycle->steeringBlockedFrames = 0;
            cycle->previousFlags = 0;
            cycle->steeringCollisionResult = 0;
            cycle->lastMoveObjAnimId = 0;
            cycle->snapToPathStart = 0;
            cycle->modelState = 0;
            cycle->facingConstraintFlag = 0;
            cycle->environmentSoundBanks[0] = -1;
            cycle->environmentSoundBanks[1] = -1;
            cycle->reversePathFrames = 0;
            cycle->u2.entryStateCommand = nullptr;
            cycle->retained1b9 = 0;
            cycle->proximityGroup = 0;
            cycle->forcedMotionToken = 0;
            cycle->u10.unknownSteeringState = 0;
            cycle->steeringProfile = 0;
            cycle->baseMoveSpeed = 1.0f;
            cycle->pathMoveSpeed = 1.0f;
            strcpy(cycle->create_chara_name, "");
            FreeIfDoorOpeningAnim_MobjCycle(cycle);
        }
        MOBJ_InitializeTaggedPayloadPool();
        MOBJ_InitializeDynamicPool();
        InitializeMNRB();
        ClearAllMoveObjChairOccupancy();
        g_cycleCalendarDay = ((int8_t)(date.day));
        entry = g_MOBJ_pData;
        output = 0;
        programCount = ((int32_t)(g_cyclePrograms->count));
        for (index = 0; index < programCount && output < g_MOBJ_num_entries; ++index) {
            MobjData *const program = ((MobjData *)(((SHEN_BYTE *)(g_cyclePrograms)) + g_cyclePrograms->programOffsets[index]));
            SelectBranchByFlagsAndDate(program, type, &date);
            entry->currentScheduleEntry = ((CycleTimetableRow *)(((SHEN_BYTE *)(program)) + program->currentBranchOfs));
            cycle = entry->ctx;
            if (program->programIdSuffix == SHEN_NAME_VALUE(CYCLE_PROGRAM)) {
                cycle->moveConfig = program;
                cycle->activeAnimId = program->motionParamIds[0];
                cycle->u7.selectedMotionToken = program->motionParamIds[RandomInt() % 4U + 1];
                cycle->humansIdx = GetHumanIndex(SHEN_NAME_VALUE(program->obj_id == CYCLE_FUKU && SCEN_GetCurrentScenarioStep() < 60 ? CYCLE_FUK2 : program->obj_id));
                InitializeCycleMotionParameters(cycle);
                cycle->pos.x = 1000.0f;
                cycle->pos.y = 1000.0f;
                cycle->pos.z = 1000.0f;
                cycle->steeringTarget.x = cycle->pos.x;
                cycle->steeringTarget.y = cycle->pos.y;
                cycle->steeringTarget.z = cycle->pos.z;
                cycle->xmptResumePos.x = cycle->pos.x;
                cycle->xmptResumePos.y = cycle->pos.y;
                cycle->xmptResumePos.z = cycle->pos.z;
                switch (program->cycleClassCode) {
                case 6:
                    cycle->dist = 20.0f;
                    cycle->range = 10.0f;
                    break;
                case 4:
                case 5:
                case 7:
                    cycle->dist = 12.0f;
                    cycle->range = 6.0f;
                    break;
                default:
                    cycle->dist = 3.0f;
                    cycle->range = 1.5f;
                    break;
                }
                RecomputeSteeringExtents(cycle);
                ++entry;
                ++output;
            }
        }
    }
    InitializeCycleClass6List();
    HUMANS_AFS_Ptr = PACK_ReadAFS(directory, "HUMANS.afs");
    g_pszTempLoadedHumanSched = nullptr;
    PACK_SetCallbackBudget(1024);
    MaxNearNPCs = 5;
    if (g_areaIdCopy == AREA_DBYO)
        IsDBYO = 5;
    else
        IsDBYO = 4;
    if (g_MOBJ_needs_new_update) {
        ZeroFields();
        ProcessCycleInternal();
    } else {
        ResetAllCycleModelStates();
        ClearTaggedPayloadModels();
        ClearDynamicObjectModels();
        for (entry = g_NearQueue; entry; entry = next) {
            next = entry->nextDormantProgram;
            if (!SelectBranchByFlagsAndDate(entry->ctx->moveConfig, type, &date) && SHEN_NAME_VALUE(entry->ctx->areaID))
                continue;
            MoveQueueEntry(entry, &next, &g_NearQueue, &g_DormantPrograms);
            ResetCycleForScheduleRestart(entry->ctx);
            Update(entry);
        }
        for (entry = g_DormantPrograms; entry; entry = next) {
            next = entry->nextDormantProgram;
            if (!SelectBranchByFlagsAndDate(entry->ctx->moveConfig, type, &date) && SHEN_NAME_VALUE(entry->ctx->areaID))
                continue;
            ResetCycleForScheduleRestart(entry->ctx);
            Update(entry);
        }
    }
    g_MOBJ_needs_new_update = 0;
}

void MoveQueueEntry(MobjEntry *entry, MobjEntry **next, MobjEntry **source, MobjEntry **destination) {
    MobjEntry *const previous = entry->prev_or_backlink;
    if (!previous) {
        (*source) = (*next);
    } else {
        previous->nextDormantProgram = (*next);
        entry->prev_or_backlink = nullptr;
    }
    if ((*next))
        (*next)->prev_or_backlink = previous;
    entry->nextDormantProgram = (*destination);
    if ((*destination))
        (*destination)->prev_or_backlink = entry;
    (*destination) = entry;
}

void ProcessCycle(int32_t resetActive) {
    int32_t output;
    int32_t count;
    int32_t index;
    MobjEntry *programEntry;
    MobjEntry *next;
    MobjEntry *entry = g_NearQueue;
    if (entry)
        while (entry) {
            next = entry->nextDormantProgram;
            entry->ctx->currentOpcode = CycleOpcode_RemoveCharacter;
            MoveQueueEntry(entry, &(next), &(g_NearQueue), &(g_DormantPrograms));
            entry = next;
        }
    if (resetActive) {
        entry = g_SimSetHead;
        if (entry)
            while (entry) {
                ReleaseCycleModel(entry->ctx);
                next = entry->nextDormantProgram;
                entry->ctx->currentOpcode = CycleOpcode_RemoveCharacter;
                MoveQueueEntry(entry, &(next), &(g_SimSetHead), &(g_DormantPrograms));
                entry = next;
            }
    }
    entry = g_MidQueue;
    if (entry)
        while (entry) {
            ReleaseCycleModel(entry->ctx);
            next = entry->nextDormantProgram;
            entry->ctx->currentOpcode = CycleOpcode_RemoveCharacter;
            MoveQueueEntry(entry, &(next), &(g_MidQueue), &(g_DormantPrograms));
            entry = next;
        }
    entry = g_FarQueue;
    if (entry)
        while (entry) {
            next = entry->nextDormantProgram;
            if (resetActive || entry->ctx->currentOpcode != CycleOpcode_StartLinkedCycle) {
                ReleaseCycleModel(entry->ctx);
                entry->ctx->currentOpcode = CycleOpcode_RemoveCharacter;
                MoveQueueEntry(entry, &(next), &(g_FarQueue), &(g_DormantPrograms));
            }
            entry = next;
        }
    CopyCycleValues();
    output = 0;
    count = ((int32_t)(g_cyclePrograms->count));
    programEntry = g_MOBJ_pData;
    for (index = 0; index < count && output < g_MOBJ_num_entries; ++index) {
        MobjCycle *cycle;
        MobjData *const program = ((MobjData *)(((SHEN_BYTE *)(g_cyclePrograms)) + g_cyclePrograms->programOffsets[index]));
        programEntry->currentScheduleEntry = ((CycleTimetableRow *)(((SHEN_BYTE *)(program)) + program->currentBranchOfs));
        cycle = programEntry->ctx;
        if (program->programIdSuffix == CYCLE_PROGRAM) {
            cycle->moveConfig = program;
            ++programEntry;
            cycle->steeringWaitFrames = 0;
            ++output;
        }
    }
    ZeroFields();
    WrapLinkedCycleEndTimes();
    ProcessCycleInternal();
}

void ResetCycleModelState(MobjCycle *cycle) {
    cycle->environmentSoundBanks[0] = -1;
    cycle->environmentSoundBanks[1] = -1;
    cycle->filename = nullptr;
    cycle->loadedBinHandle = nullptr;
    cycle->modelState = 0;
    cycle->groundTransformMode = 0;
    cycle->obj = nullptr;
    cycle->mot = nullptr;
    cycle->motnSteeringActive = 0;
    cycle->u10.unknownSteeringState = 0;
}

void ResetMapCycleQueues() {
    MobjEntry *entry = g_RunningPrograms;
    while (entry) {
        MobjEntry *next = entry->nextDormantProgram;
        ResetCycleModelState(entry->ctx);
        MoveQueueEntry(entry, &(next), &(g_RunningPrograms), &(g_DormantPrograms));
        entry->ctx->moveConfig->currentBranchOfs = 0;
        entry = next;
    }
    g_RunningPrograms = nullptr;
    entry = g_SimSetHead;
    while (entry) {
        MobjEntry *next = entry->nextDormantProgram;
        ResetCycleModelState(entry->ctx);
        MoveQueueEntry(entry, &(next), &(g_SimSetHead), &(g_NearQueue));
        entry = next;
    }
    g_SimSetHead = nullptr;
    entry = g_MidQueue;
    while (entry) {
        MobjEntry *next = entry->nextDormantProgram;
        ResetCycleModelState(entry->ctx);
        MoveQueueEntry(entry, &(next), &(g_MidQueue), &(g_NearQueue));
        entry = next;
    }
    g_MidQueue = nullptr;
    entry = g_FarQueue;
    while (entry) {
        MobjEntry *next = entry->nextDormantProgram;
        ResetCycleModelState(entry->ctx);
        MoveQueueEntry(entry, &(next), &(g_FarQueue), &(g_NearQueue));
        entry = next;
    }
    g_FarQueue = nullptr;
    entry = g_PromoteList;
    while (entry) {
        MobjEntry *next = entry->nextDormantProgram;
        ResetCycleModelState(entry->ctx);
        MoveQueueEntry(entry, &(next), &(g_PromoteList), &(g_NearQueue));
        entry = next;
    }
    g_PromoteList = nullptr;
    entry = g_LoadQueue;
    while (entry) {
        MobjEntry *next = entry->nextDormantProgram;
        ResetCycleModelState(entry->ctx);
        MoveQueueEntry(entry, &(next), &(g_LoadQueue), &(g_NearQueue));
        entry = next;
    }
    g_LoadQueue = nullptr;
}

void MaterializeCycle(MobjCycle *cycle, int32_t raining) {
    MotionInformationWork *motion;
    AttachEntityAndInitCycle(cycle->obj, 0);
    cycle->modelState = 1;
    CHAR_SetWorldPosition(cycle->obj, &cycle->pos);
    CHAR_SetWorldYaw(cycle->obj, cycle->desiredPathYaw);
    motion = cycle->mot;
    if (motion) {
        MOTM_ResetCycleRequests(cycle->obj);
        motion->headLookAngleCommand = 0x8068;
        motion->activeBasePoseAnimIndex = 5;
        motion->motionFlags &= ~0x100U;
        motion->poseEvaluationStage = 0;
        MOTI_SetPendingAnimation(motion, cycle->activeAnimId);
        motion->motionFlags |= 0x10000000U;
        OSAG_Refresh(cycle->obj);
    }
    if (cycle->currentAnimToken && cycle->secondaryCommand) {
        if (*cycle->secondaryCommand == CycleOpcode_PlayRootedAnim)
            ApplySecondaryMotionCommand(cycle, cycle->secondaryCommand);
        else
            ApplyAuxiliaryMotionCommand(cycle, cycle->secondaryCommand);
    }
    if (!cycle->mot)
        return;
    if (raining && cycle->modeValue == 1) {
        ApplyUmbrellaWalk(cycle);
        return;
    }
    FreeIfDoorOpeningAnim_MobjCycle(cycle);
    if (!raining && cycle->currentAnimToken && cycle->secondaryCommand && *cycle->secondaryCommand == CycleOpcode_SetAuxiliaryAnim)
        ApplyAuxiliaryMotionCommand(cycle, cycle->secondaryCommand);
}

void UpdateCharaCycles() {
    Character *ryo;
    Vector3 *player;
    Vector3 playerBone;
    int32_t time;
    int32_t rowTime;
    int32_t visibleCount;
    int32_t activeCount;
    MobjEntry *entry;
    MobjEntry *next;
    MobjEntry *previous;
    CycleTimetableRow *row;
    MobjCycle *cycle;
    uint32_t busy;
    int32_t maximum;
    int32_t index;
    int32_t raining;
    float radiusSquared;
    player = &g_cyclePlayerPosition;
    radiusSquared = CAME_GetTertiaryLodDistance();
    radiusSquared = radiusSquared * radiusSquared;
    g_lastProximityGroup = -1;
    maximum = DRWP_SetMaximumCharacters(g_cycleScriptPopulationLimit);
    DRWP_SetMaximumCharacters(maximum);
    if (g_cycleScriptPopulationLimit < maximum)
        maximum = g_cycleScriptPopulationLimit;
    if (((int32_t)(g_prevCycleSeconds)) > 68400 || ((int32_t)(g_prevCycleSeconds)) < 21600)
        maximum = IsDBYO;
    CAME_GetEyePosition(&g_cycleEyePosition);
    busy = SCNF_GetConversationBusyFlags();
    ryo = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    BeginTaggedPayloadFrame();
    ResetPublishedSceneState();
    ResetDynamicTurnVolumes();
    AppendParkedVehicleSteeringVolumes();
    ClearShopExitTransform();
    UpdateShopShutters();
    CollectCollisionObjects();
    UpdateDobuitaContainment();
    LoadCycleCollisionFunction();
    activeCount = numCharactersSimulated + g_promoteListCycleCount + g_midQueueCycleCount + g_farQueueCycleCount + g_perFrameNpcWorkCnt;
    g_cycleDormantCount = 0;
    g_nearQueueCycleCount = 0;
    numCharactersSimulated = 0;
    g_promoteListCycleCount = 0;
    g_midQueueCycleCount = 0;
    g_farQueueCycleCount = 0;
    g_cycleScriptCount = 0;
    raining = Weather_ProcessRain();
    if (g_cyclTalkCycleActive) {
        g_cyclTalkCycleActive = TALK(ryo);
        if (!busy || !g_cyclTalkCycleActive || ShouldRun()) {
            convSetComputeBetweenTwoEntities(0);
            g_cyclTalkCycleActive = 0;
        }
    } else if (busy && !g_bGlobalFlag && g_areaIdCopy == SHEN_NAME4('M', 'F', 'S', 'Y')) {
        g_cyclTalkCycleActive = BeginRyoTalkWalk(ryo);
        if (g_cyclTalkCycleActive)
            convSetComputeBetweenTwoEntities(1);
    }
    {
        float dx;
        float dz;
        dx = player->x;
        dz = player->z;
        CHAR_GetPosition(ryo, player);
        CHAR_GetPosition(ryo, &g_cyclePlayerCollision.position);
        g_cyclePlayerCollision.yaw = charaGetWorldYaw(ryo);
        mtwkGetCharaBonePosition(ryo, 6, &playerBone);
        dx = dx - player->x;
        dz = dz - player->z;
        if (dx * dx + dz * dz < 0.00043402773f)
            g_cyclePlayerMoved = 0;
        else
            g_cyclePlayerMoved = 1;
    }
    time = GetCurrentTimeAndRefresh();
    g_prevCycleSeconds = time;
    entry = g_DormantPrograms;
    while (entry) {
        row = entry->currentScheduleEntry;
        next = entry->nextDormantProgram;
        if (row) {
            rowTime = row->timeOrEndMarker;
            if (rowTime < time && rowTime != -1) {
                entry->currentScheduleEntry = row + 1;
                cycle = entry->ctx;
                cycle->cycleCommandPtr = ((char *)(row->commandStreamOffset));
                cycle->branchResumeCommandPtr = nullptr;
                cycle->pos.x = 10000.0f;
                cycle->pos.y = 0.0f;
                cycle->pos.z = 10000.0f;
                if (ParseCycleCommands(entry, time, 0, 0))
                    MoveQueueEntry(entry, &next, &g_DormantPrograms, &g_NearQueue);
            }
        }
        ++g_cycleDormantCount;
        entry = next;
    }
    {
        float separation;
        float taskDistance;
        switch (GetPlayerAnimationState()) {
        case 2:
            separation = 2.25f;
            break;
        case 6:
            separation = 9.0f;
            break;
        default:
            separation = 0.57759995f;
            break;
        }
        switch (g_perFrameNpcWorkCnt) {
        case 0:
        case 1:
            taskDistance = 225.0f;
            break;
        case 2:
        case 3:
            taskDistance = 100.0f;
            break;
        default:
            taskDistance = 25.0f;
            break;
        }
        g_PromoteList = nullptr;
        entry = g_FarQueue;
        while (entry) {
            cycle = entry->ctx;
            next = entry->nextDormantProgram;
            if (ParseCycleCommands(entry, time, 0, 0)) {
                Vector3 *pos;
                int32_t blocked;
                pos = &cycle->pos;
                CHAR_SetLocalPosition(cycle->obj, pos);
                if (cycle->modeValue != 1)
                    ((CycleFlagBits *)(&cycle->flags))->steerMapFacing = 0;
                blocked = UpdateNpcSteeringFromMOTN(cycle, 0);
                if (MT5_TestPrimaryClipSphere(pos, cycle->range) && COLS_TestWorldOcclusionSphere(pos, cycle->range) && !IsShownCycleWithinRadius(pos, separation) &&
                    !ArePointsWithinSquareRange(pos, player, separation) && !blocked) {
                    if ((int16_t)cycle->currentOpcode != CycleOpcode_BeginTalkMoveToTaggedPosition || IsCycleInSimSet(cycle->u.trackedMobj)) {
                        switch (cycle->moveConfig->cycleClassCode) {
                        case 4:
                        case 5:
                        case 7:
                            if (IsShownCycleWithinRadius(pos, 9.0f))
                                break;
                        default:
                            MoveQueueEntry(entry, &next, &g_FarQueue, &g_PromoteList);
                            break;
                        }
                    }
                } else if (ArePointsWithinSquareRange(pos, &g_cycleEyePosition, taskDistance) == 0) {
                    if (!MT5_TestPrimaryClipSphere(pos, cycle->dist) || !COLS_TestWorldOcclusionSphere(pos, cycle->range)) {
                        MoveQueueEntry(entry, &next, &g_FarQueue, &g_NearQueue);
                        ReleaseCycleModel(cycle);
                    }
                } else if (blocked) {
                    switch (cycle->moveConfig->cycleClassCode) {
                    case 4:
                    case 5:
                    case 7:
                        MoveQueueEntry(entry, &next, &g_FarQueue, &g_MidQueue);
                        break;
                    }
                }
            } else {
                MoveQueueEntry(entry, &next, &g_FarQueue, &g_DormantPrograms);
                ReleaseCycleModel(cycle);
            }
            entry = next;
            ++g_farQueueCycleCount;
        }
    }
    entry = g_LoadQueue;
    g_perFrameNpcWorkCnt = 0;
    if (entry) {
        cycle = entry->ctx;
        next = entry->nextDormantProgram;
        if (ParseCycleCommands(entry, time, 0, 0)) {
            Vector3 *pos;
            pos = &cycle->pos;
            if (MT5_TestPrimaryClipSphere(pos, cycle->dist) && COLS_TestWorldOcclusionSphere(pos, cycle->range)) {
                if (g_bHasLoadedHuman && g_pszTempLoadedHumanSched) {
                    if (PACK_IsValidSlot(g_pszTempLoadedHumanSched)) {
                        if (cycle->loadQueueDisposition) {
                            switch (cycle->loadQueueDisposition) {
                            case 1:
                                cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                                MoveQueueEntry(entry, &next, &g_LoadQueue, &g_RunningPrograms);
                                break;
                            case 2:
                            default:
                                MoveQueueEntry(entry, &next, &g_LoadQueue, &g_NearQueue);
                                break;
                            }
                            cycle->loadQueueDisposition = 0;
                            PACK_LoadFile(g_pszTempLoadedHumanSched);
                            g_pszTempLoadedHumanSched = nullptr;
                        } else {
                            cycle->filename = g_pszTempLoadedHumanSched;
                            g_pszTempLoadedHumanSched = nullptr;
                            cycle->obj = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
                            if (!cycle->obj)
                                RecordDebugIdentifier(SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
                            switch (cycle->moveConfig->cycleClassCode) {
                            case 4:
                            case 5:
                            case 7:
                                MoveQueueEntry(entry, &next, &g_LoadQueue, &g_FarQueue);
                                if ((int16_t)cycle->currentOpcode != CycleOpcode_DriveVehiclePath2D || (time > 25200 && time < 63000))
                                    HideVehicleNode(cycle->obj, 196);
                                HideVehicleNode(cycle->obj, 195);
                                break;
                            case 6:
                                if ((int16_t)cycle->currentOpcode != CycleOpcode_DriveVehiclePath2D || (time > 25200 && time < 63000))
                                    HideVehicleNode(cycle->obj, 196);
                            default:
                                MoveQueueEntry(entry, &next, &g_LoadQueue, &g_FarQueue);
                                break;
                            }
                            if (cycle->environmentSoundBanks[0] == -1)
                                cycle->environmentSoundBanks[0] = GetBikeSoundsForArea(cycle);
                            cycle->mot = MOTN_getMOTM(cycle->obj);
                            if (cycle->mot)
                                ApplyCycleCharacterModel(cycle);
                            cycle->loadedBinHandle = LoadFileIntoHeapMem(cycle->filename, MakePackName(SHEN_NAME_VALUE(cycle->moveConfig->obj_id)), SHEN_NAME4('B', 'I', 'N', ' '));
                            InitializeCycleFace(cycle);
                            if (cycle->face) {
                                SuspendCycleFace(cycle);
                                cycle->faceNearActive = 0;
                            }
                            CHAR_SetAttachedControlFlags(cycle->obj, 8, 1);
                            ccowDisableCharaFlags(cycle->obj, 7);
                            CHAR_SetWorldPosition(cycle->obj, pos);
                            CHAR_SetWorldYaw(cycle->obj, cycle->desiredPathYaw);
                            AttachEntityAndInitCycle(cycle->obj, 1);
                        }
                        g_bHasLoadedHuman = 0;
                    }
                } else if (cycle->loadQueueDisposition) {
                    switch (cycle->loadQueueDisposition) {
                    case 1:
                        cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                        MoveQueueEntry(entry, &next, &g_LoadQueue, &g_RunningPrograms);
                        break;
                    case 2:
                    default:
                        MoveQueueEntry(entry, &next, &g_LoadQueue, &g_NearQueue);
                        break;
                    }
                    cycle->loadQueueDisposition = 0;
                } else if (!PACK_HasValidPack()) {
                    uint32_t total;
                    uint32_t largest;
                    uint32_t fragments;
                    KMUINT32 textureTotal;
                    KMUINT32 textureLargest;
                    uint32_t bytes;
                    bytes = GetHumanResourceBytes(cycle->humansIdx);
                    HLib_GetHeapStats(&total, &largest, &fragments);
                    kmGetFreeTextureMem(&textureTotal, &textureLargest);
#if defined(SHENMUE_S1_SHC)
                    if (largest > bytes && textureLargest > bytes &&
                        (g_pszTempLoadedHumanSched = PACK_LoadHumanByIndex(HUMANS_AFS_Ptr, cycle->humansIdx << 1, ((uint32_t)cycle->humansIdx << 1) + 1)) != nullptr)
#else
                    if (bytes < largest && bytes < textureLargest &&
                        (g_pszTempLoadedHumanSched = PACK_LoadHumanByIndex(HUMANS_AFS_Ptr, cycle->humansIdx << 1, ((int16_t)(cycle->humansIdx)) * 2 + 1)) != nullptr)
#endif
                        g_bHasLoadedHuman = 1;
                }
            } else if (g_bHasLoadedHuman && g_pszTempLoadedHumanSched) {
                if (PACK_IsValidSlot(g_pszTempLoadedHumanSched)) {
                    PACK_LoadFile(g_pszTempLoadedHumanSched);
                    g_pszTempLoadedHumanSched = nullptr;
                    if (cycle->loadQueueDisposition == 1) {
                        cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                        MoveQueueEntry(entry, &next, &g_LoadQueue, &g_RunningPrograms);
                    } else {
                        MoveQueueEntry(entry, &next, &g_LoadQueue, &g_NearQueue);
                    }
                    cycle->loadQueueDisposition = 0;
                    g_bHasLoadedHuman = 0;
                }
            } else {
                if (cycle->loadQueueDisposition == 1) {
                    cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                    MoveQueueEntry(entry, &next, &g_LoadQueue, &g_RunningPrograms);
                } else {
                    MoveQueueEntry(entry, &next, &g_LoadQueue, &g_NearQueue);
                }
                cycle->loadQueueDisposition = 0;
            }
        } else if (g_bHasLoadedHuman && g_pszTempLoadedHumanSched) {
            if (PACK_IsValidSlot(g_pszTempLoadedHumanSched)) {
                PACK_LoadFile(g_pszTempLoadedHumanSched);
                g_pszTempLoadedHumanSched = nullptr;
                if (cycle->loadQueueDisposition == 1) {
                    cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                    MoveQueueEntry(entry, &next, &g_LoadQueue, &g_RunningPrograms);
                } else {
                    MoveQueueEntry(entry, &next, &g_LoadQueue, &g_DormantPrograms);
                }
                cycle->loadQueueDisposition = 0;
                g_bHasLoadedHuman = 0;
            }
        } else {
            if (cycle->loadQueueDisposition == 1) {
                cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                MoveQueueEntry(entry, &next, &g_LoadQueue, &g_RunningPrograms);
            } else {
                MoveQueueEntry(entry, &next, &g_LoadQueue, &g_DormantPrograms);
            }
            cycle->loadQueueDisposition = 0;
        }
        ++g_perFrameNpcWorkCnt;
        entry = next;
        if (entry) {
            if (g_LoadQueue == entry) {
                entry = SortQueueDistancePass(entry);
                g_LoadQueue = entry;
            } else {
                entry = SortQueueDistancePass(entry);
                g_LoadQueue->nextDormantProgram = entry;
            }
            while (entry) {
                cycle = entry->ctx;
                next = entry->nextDormantProgram;
                if (ParseCycleCommands(entry, time, 0, 0)) {
                    Vector3 *pos;
                    pos = &cycle->pos;
                    if (!MT5_TestPrimaryClipSphere(pos, cycle->dist) || !COLS_TestWorldOcclusionSphere(pos, cycle->range))
                        MoveQueueEntry(entry, &next, &g_LoadQueue, &g_NearQueue);
                } else {
                    MoveQueueEntry(entry, &next, &g_LoadQueue, &g_DormantPrograms);
                }
                ++g_perFrameNpcWorkCnt;
                entry = next;
            }
        }
    }
    if (!g_scntReferencedCycleHeld) {
        entry = g_NearQueue;
        if (g_cm_unk_flag) {
            while (entry) {
                cycle = entry->ctx;
                next = entry->nextDormantProgram;
                if (ParseCycleCommands(entry, time, 0, 0)) {
                    float radius;
                    Vector3 *pos;
                    MobjEntry *tail;
                    radius = ((int32_t)(cycle->moveConfig->cycleClassCode)) > 3 ? 6400.0f : radiusSquared;
                    pos = &cycle->pos;
                    if (cycle->areaID == g_areaIdCopy && ArePointsWithinSquareRange(pos, &g_cycleEyePosition, radius) && MT5_TestPrimaryClipSphere(pos, cycle->dist) &&
                        COLS_TestWorldOcclusionSphere(pos, cycle->range) && activeCount < 12) {
                        cycle->obj = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
                        if (cycle->obj) {
                            cycle->mot = MOTN_getMOTM(cycle->obj);
                            MoveQueueEntry(entry, &next, &g_NearQueue, &g_FarQueue);
                            cycle->filename = nullptr;
                        } else {
                            previous = entry->prev_or_backlink;
                            if (!previous) {
                                g_NearQueue = next;
                            } else {
                                previous->nextDormantProgram = next;
                                entry->prev_or_backlink = nullptr;
                            }
                            if (next)
                                next->prev_or_backlink = previous;
                            if (!g_LoadQueue) {
                                g_LoadQueue = entry;
                            } else {
                                for (tail = g_LoadQueue; tail->nextDormantProgram; tail = tail->nextDormantProgram)
                                    ;
                                tail->nextDormantProgram = entry;
                                entry->prev_or_backlink = tail;
                            }
                            entry->nextDormantProgram = nullptr;
                            ++activeCount;
                        }
                    }
                } else {
                    MoveQueueEntry(entry, &next, &g_NearQueue, &g_DormantPrograms);
                }
                entry = next;
                ++g_nearQueueCycleCount;
            }
        } else {
            while (entry) {
                cycle = entry->ctx;
                next = entry->nextDormantProgram;
                if (!ParseCycleCommands(entry, time, 0, 0))
                    MoveQueueEntry(entry, &next, &g_NearQueue, &g_DormantPrograms);
                entry = next;
                ++g_nearQueueCycleCount;
            }
        }
    }
    g_scntReferencedCycleHeld = 0;
    entry = g_SimSetHead;
    visibleCount = 0;
    while (entry) {
        int32_t held;
        next = entry->nextDormantProgram;
        cycle = entry->ctx;
        held = 0;
        if (busy) {
            if (SCEN_GetCharacterReferenceList(SHEN_NAME_VALUE(cycle->moveConfig->obj_id))) {
                held = 1;
                if (!cycle->xmResumeState)
                    cycle->xmResumeState = 1;
                g_scntReferencedCycleHeld = 1;
            }
        } else {
            g_bGlobalFlag = 0;
            g_cycleConversationHoldActive = 0;
        }
        if (!held && cycle->xmResumeState) {
            if (!busy)
                cycle->xmResumeState = 0;
            held = 1;
        }
        if (ParseCycleCommands(entry, time, ((int8_t)(cycle->modelState)), held)) {
            Vector3 *pos;
            float radius;
            float dy;
            radius = ((int32_t)(cycle->moveConfig->cycleClassCode)) > 3 ? 3600.0f : radiusSquared;
            pos = &cycle->pos;
            if ((cycle->areaID == g_areaIdCopy && MT5_TestPrimaryClipSphere(pos, cycle->range) && COLS_TestWorldOcclusionSphere(pos, cycle->range) &&
                    (ArePointsWithinSquareRange(pos, &g_cycleEyePosition, radius) || cycle->obj->renderOpacity > 0.0f)) ||
                held || ArePointsWithinSquareRange(pos, player, 16.0f)) {
                if (cycle->previousModelState) {
                    dy = cycle->pos.y - cycle->steeringTarget.y;
                    if (dy > 2.0f || dy < -2.0f) {
                        cycle->modelState = 0;
                        MoveQueueEntry(entry, &next, &g_SimSetHead, &g_NearQueue);
                        ReleaseCycleModel(cycle);
                    } else {
                        ++visibleCount;
                    }
                } else {
                    ++visibleCount;
                }
            } else if ((int16_t)cycle->currentOpcode != CycleOpcode_RequestNearestDoorTransition && (int16_t)cycle->currentOpcode != CycleOpcode_DoorUse) {
                if (cycle->loadQueueDisposition) {
                    switch (cycle->loadQueueDisposition) {
                    case 1:
                        cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                        MoveQueueEntry(entry, &next, &g_SimSetHead, &g_RunningPrograms);
                        break;
                    case 2:
                    default:
                        MoveQueueEntry(entry, &next, &g_SimSetHead, &g_NearQueue);
                        break;
                    }
                    cycle->loadQueueDisposition = 0;
                    ReleaseCycleModel(cycle);
                } else if (cycle->areaID != g_areaIdCopy) {
                    MoveQueueEntry(entry, &next, &g_SimSetHead, &g_NearQueue);
                    ReleaseCycleModel(cycle);
                } else {
                    MoveQueueEntry(entry, &next, &g_SimSetHead, &g_FarQueue);
                    AttachEntityAndInitCycle(cycle->obj, 1);
                }
            }
            ++numCharactersSimulated;
        } else if ((int16_t)cycle->currentOpcode != CycleOpcode_DoorUse) {
            if (cycle->loadQueueDisposition == 1) {
                cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                MoveQueueEntry(entry, &next, &g_SimSetHead, &g_RunningPrograms);
            } else {
                MoveQueueEntry(entry, &next, &g_SimSetHead, &g_DormantPrograms);
            }
            cycle->loadQueueDisposition = 0;
            ReleaseCycleModel(cycle);
        }
        entry = next;
    }
    entry = g_SimSetHead = SortQueueByDistance(g_SimSetHead);
    numCharactersSimulated = 0;
    while (entry) {
        next = entry->nextDormantProgram;
        cycle = entry->ctx;
        if (cycle->modelState || cycle->xmResumeState)
            ++numCharactersSimulated;
        entry = next;
    }
    entry = g_SimSetHead;
    index = 0;
    while (entry) {
        next = entry->nextDormantProgram;
        cycle = entry->ctx;
        if (cycle->modelState || cycle->xmResumeState) {
            if ((index >= maximum || cycle->u10.unknownSteeringState || IsVehicleCycleBlocked(cycle)) && !cycle->xmResumeState) {
                float opacity;
                opacity = cycle->obj->renderOpacity;
                if ((opacity -= 0.099999995f) < 0.0f && !cycle->xmResumeState) {
                    cycle->modelState = 0;
                    AttachEntityAndInitCycle(cycle->obj, 1);
                    cycle->obj->renderOpacity = 0.0f;
                }
                cycle->obj->renderOpacity = opacity;
            } else if (cycle->xmResumeState && !cycle->modelState) {
                int32_t blocked;
                uint32_t steerMapFacing;
                steerMapFacing = ((CycleFlagBits *)(&cycle->flags))->steerMapFacing;
                ((CycleFlagBits *)(&cycle->flags))->steerMapFacing = 0;
                blocked = UpdateNpcSteeringFromMOTN(cycle, 0);
                ((CycleFlagBits *)(&cycle->flags))->steerMapFacing = steerMapFacing;
                if (!blocked && !IsShownCycleWithinRadius(&cycle->pos, 0.57759995f)) {
                    cycle->obj->renderOpacity = 1.0f;
                    MaterializeCycle(cycle, raining);
                }
            }
            if (!cycle->modelState)
                goto store;
            if (cycle->moveObjRuntime)
                PublishVisibleMoveObject(cycle);
        } else if (numCharactersSimulated < maximum && !cycle->u10.unknownSteeringState) {
            int32_t blocked;
            uint32_t steerMapFacing;
            if (cycle->modeValue != 1) {
                steerMapFacing = ((CycleFlagBits *)(&cycle->flags))->steerMapFacing;
                ((CycleFlagBits *)(&cycle->flags))->steerMapFacing = 0;
                blocked = UpdateNpcSteeringFromMOTN(cycle, 0);
                ((CycleFlagBits *)(&cycle->flags))->steerMapFacing = steerMapFacing;
            } else {
                blocked = UpdateNpcSteeringFromMOTN(cycle, 0);
            }
            if (!blocked && !IsShownCycleWithinRadius(&cycle->pos, 0.57759995f)) {
                ++numCharactersSimulated;
                MaterializeCycle(cycle, raining);
            }
        }
        if (cycle->modelState && cycle->face) {
            if (ArePointsWithinSquareRange(&cycle->pos, &g_cycleEyePosition, 25.0f)) {
                if (!cycle->faceNearActive) {
                    ResumeCycleFace(cycle);
                    cycle->faceNearActive = 1;
                }
            } else if (cycle->faceNearActive) {
                SuspendCycleFace(cycle);
                cycle->faceNearActive = 0;
            }
        }
    store:
        cycle->previousModelState = cycle->modelState;
        entry = next;
        ++index;
    }
    entry = g_PromoteList;
    while (entry) {
        next = entry->nextDormantProgram;
        cycle = entry->ctx;
        MoveQueueEntry(entry, &next, &g_PromoteList, &g_SimSetHead);
        CHAR_SetWorldPosition(cycle->obj, &cycle->pos);
        CHAR_SetWorldYaw(cycle->obj, cycle->desiredPathYaw);
        cycle->obj->renderOpacity = 0.0f;
        cycle->modelState = 0;
        cycle->previousModelState = cycle->modelState;
        RecomputeSteeringExtents(cycle);
        ++g_promoteListCycleCount;
        entry = next;
    }
    entry = g_MidQueue;
    while (entry) {
        next = entry->nextDormantProgram;
        cycle = entry->ctx;
        if (ParseCycleCommands(entry, time, 0, 0)) {
            Vector3 *pos;
            pos = &cycle->pos;
            if (!MT5_TestPrimaryClipSphere(pos, cycle->range) || !COLS_TestWorldOcclusionSphere(pos, cycle->range)) {
                MoveQueueEntry(entry, &next, &g_MidQueue, &g_FarQueue);
                AttachEntityAndInitCycle(cycle->obj, 1);
            }
        } else {
            MoveQueueEntry(entry, &next, &g_MidQueue, &g_DormantPrograms);
            ReleaseCycleModel(cycle);
        }
        entry = next;
        ++g_midQueueCycleCount;
    }
    entry = g_PromoteList;
    if (entry) {
        next = g_MidQueue;
        if (!next) {
            g_MidQueue = entry;
        } else {
            for (; next->nextDormantProgram; next = next->nextDormantProgram)
                ;
            next->nextDormantProgram = entry;
            entry->prev_or_backlink = next;
        }
    }
    entry = g_RunningPrograms;
    while (entry) {
        cycle = entry->ctx;
        if (cycle->obj)
            CHAR_GetPosition(cycle->obj, &cycle->pos);
        if (busy) {
            if (SCEN_GetCharacterReferenceList(SHEN_NAME_VALUE(cycle->moveConfig->obj_id)))
                g_cycleConversationHoldActive = 1;
        } else {
            g_bGlobalFlag = 0;
            g_cycleConversationHoldActive = 0;
        }
        entry = entry->nextDormantProgram;
        ++g_cycleScriptCount;
    }
    PublishVisibleParkedMoveObjects();
    UpdateClass6DoorNodes();
    UpdateVehicleWheelNodes(g_SimSetHead);
    SHEN_DEBUG_NOP();
}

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

uint32_t MOTI_IsSteeringBlocked(MotionInformationWork *motion);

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
            break;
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
                    break;
                case 2:
                    if (charaIsActiveMode(obj, 6))
                        return 1;
                    ctx->xmResumeState = 3;
                    g_cycleConversationHoldActive = 1;
                    ctx->xformDirty = 1;
                    break;
                default:
                    CHAR_GetPosition(obj, &ctx->pos);
                    ctx->desiredPathYaw = charaGetWorldYaw(obj);
                    ctx->xformDirty = 1;
                    break;
                }
            } else
                ctx->xformDirty = 1;
            break;
        case CycleOpcode_BeginTalkMoveToTaggedPosition:
            if (UpdateTalkMoveObjectState(ctx, motnSteeringActive, 0) && motnSteeringActive) {
                CHAR_GetPosition(obj, &position);
                position.y = MapProbe_UpdateIntersectionStateAtPoint(&position);
                CHAR_SetWorldPosition(obj, &position);
            }
            ctx->xformDirty = 1;
            break;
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
            break;
        }
        return 1;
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
            if (motnSteeringActive ? MOTI_IsAnimationComplete(ctx->mot) : 1) {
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
                if (motnSteeringActive && ctx->mot && ctx->requestedAnimation != ctx->moveConfig->motionParamIds[0])
                    ctx->currentOpcode = CycleOpcode_SetActiveAnimAndMotionVariant;
                else
                    currentOpcode = CycleOpcode_RemoveCharacter;
            }
            break;
        case CycleOpcode_ApplyTransitionDelta:
            TickTransitionDelta_MobjCycle_int32_t(ctx, motnSteeringActive);
            break;
        case CycleOpcode_WaitMotionFullRestore:
            TickWaitMotionFullRestore_MobjCycle(ctx, motnSteeringActive);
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
            if (obj && motnSteeringActive) {
                ApplyActiveAnimation(ctx);
                CHAR_SetWorldPosition(obj, &ctx->pos);
                CHAR_SetWorldRotation(obj, &ctx->moveObjRuntime->renderEuler);
            }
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
            if (obj && motnSteeringActive) {
                ApplyCycleMotion(ctx, 0, 0);
                CHAR_SetWorldPosition(obj, &ctx->pos);
                CHAR_SetWorldRotation(obj, &ctx->moveObjRuntime->renderEuler);
            }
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
                    position.x = ctx->currentWaypointPos.x;
                    position.y = ctx->currentWaypointPos.y;
                    position.z = ctx->currentWaypointPos.z;
                    AddDynamicTurnVolume(&position, 0, 1.5f, 0.0f, 0.0f);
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
            if (!ctx->activeCommandRecord[5] || !motnSteeringActive || !ctx->currentAnimToken || MOTI_IsSteeringBlocked(ctx->mot))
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
            if (obj && motnSteeringActive) {
                CHAR_SetWorldPosition(obj, &ctx->pos);
                CHAR_SetWorldYaw(obj, ctx->desiredPathYaw);
            }
            break;
        case CycleOpcode_AuxiliaryAnimationTransition:
            UpdateAuxiliaryMotionTransition(ctx, motnSteeringActive);
            break;
        case CycleOpcode_DriveVehiclePath2D:
            if (!TickCycleVehiclePath(ctx, &g_cyclePlayerPosition, motnSteeringActive))
                currentOpcode = CycleOpcode_RemoveCharacter;
            if (obj && motnSteeringActive) {
                CHAR_SetWorldPosition(obj, &ctx->pos);
                CHAR_SetWorldYaw(obj, ctx->desiredPathYaw);
            }
            break;
        case CycleOpcode_WaitTurnAnimation:
            TickWaitTurnAnimation_MobjCycle_int32_t(ctx, motnSteeringActive);
            break;
        case CycleOpcode_WaitOutsideRadius:
            TickWaitOutsideRadius_MobjCycle_Vector3(ctx, &g_cyclePlayerPosition);
            break;
        case CycleOpcode_WalkPath3D:
            if (!TickPathFollowMotion(ctx, &g_cyclePlayerPosition, motnSteeringActive))
                currentOpcode = CycleOpcode_RemoveCharacter;
            break;
        case CycleOpcode_SetVehicleActiveState:
            if (!TickVehicleActiveState(ctx, &g_cyclePlayerPosition, motnSteeringActive))
                currentOpcode = CycleOpcode_RemoveCharacter;
            if (ctx->obj) {
                CHAR_SetWorldPosition(ctx->obj, &ctx->pos);
                CHAR_SetWorldYaw(ctx->obj, ctx->desiredPathYaw);
            }
            break;
        case CycleOpcode_SetShopShutterState:
            if (!TickCycleShutterCommand(ctx))
                currentOpcode = CycleOpcode_RemoveCharacter;
            break;
        case CycleOpcode_ScriptTransformOverride:
            if (!motnSteeringActive)
                goto skip;
            ApplyCycleMotion(ctx, 1, 0);
            if (ctx->obj) {
                CHAR_SetWorldPosition(ctx->obj, &ctx->pos);
                CHAR_SetWorldYaw(ctx->obj, ctx->desiredPathYaw);
            }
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
                if (*command == CycleOpcode_SetActiveAnimAndMotionVariant) {
                    ApplyActiveAnimAndMotionVariant(ctx, command[1], 0);
                    command += 2;
                    animId = ctx->activeAnimId;
                } else if (*command == CycleOpcode_SetAnimationState) {
                    ApplyAnimationStateCommand(ctx, ((const uint32_t *)(command)));
                    command += 4;
                    animId = ctx->activeAnimId;
                } else {
                    animId = ctx->moveConfig->motionParamIds[0];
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
            } else if (ctx->branchResumeCommandPtr) {
                command = (int32_t *)ctx->branchResumeCommandPtr;
                continue;
            }
            break;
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
#if defined(SHENMUE_S1_SHC)
            InitStairPath2D_MobjCycle(ctx, (const uint32_t *)command, motnSteeringActive);
#else
            InitStairPath2D_MobjCycle(ctx, ((const uint32_t *)(command)));
#endif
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
            goto parsed;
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
parsed:
    ctx->cycleCommandPtr = ((char *)(command));
    return 1;
}

#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/cycle_chair_retail_dc.h"

#include <string.h>

void RelinkCycleProgram(MobjData *program, int32_t timeOffset) {

    uint32_t *cursor;
    CycleTimetableRow *row = (CycleTimetableRow *)((uintptr_t)program + (uint32_t)program->currentBranchOfs);
    for (; row->timeOrEndMarker != -1; ++row) {
        cursor = ((uint32_t *)(row->commandStreamOffset));
        if ((uintptr_t)program > (uintptr_t)cursor) {
            cursor = (uint32_t *)((uintptr_t)cursor + (uintptr_t)program);
            row->commandStreamOffset = ((int32_t)(cursor));
        }
        row->timeOrEndMarker += timeOffset;
        while (*cursor != CycleOpcode_RemoveCharacter && *cursor != CycleOpcode_ScheduleBoundary && *cursor != CycleOpcode_WaitHold &&
            ((int32_t)(*cursor)) < 0x3e) {
            if (GetType(program, &cursor))
                continue;
            switch (*cursor) {
            case CycleOpcode_InitTimedPath:
            case CycleOpcode_InitTimedPathIfAreaMatches: {
                struct PathCommand *const command = (struct PathCommand *)cursor;
                const uint32_t address = command->args[2];
                if (address < (uintptr_t)program)
                    command->args[2] = address + (uintptr_t)program;
                cursor += 4;
                break;
            }
            case CycleOpcode_WalkPath3D:
            case CycleOpcode_WalkPath3DIfAreaMatches: {
                struct PathCommand *const command = (struct PathCommand *)cursor;
                const uint32_t address = command->args[1];
                if (address < (uintptr_t)program)
                    command->args[1] = address + (uintptr_t)program;
                cursor += 3;
                break;
            }
            case CycleOpcode_SetActiveAnimAndMotionVariant:
                cursor += 2;
                break;
            case CycleOpcode_SetPositionAndHeading:
                cursor += 5;
                break;
            case CycleOpcode_ScheduleBoundary:
            case CycleOpcode_WaitSeconds:
            case CycleOpcode_WaitSecondsIfAreaMatches:
                cursor += 2;
                break;
            case CycleOpcode_RideVehiclePath2D: {
                struct PathCommand *const command = (struct PathCommand *)cursor;
                const uint32_t address = command->args[3];
                if (address < (uintptr_t)program)
                    command->args[3] = address + (uintptr_t)program;
                cursor += 6;
                break;
            }
            case CycleOpcode_DriveForkliftPath2D: {
                struct PathCommand *const command = (struct PathCommand *)cursor;
                const uint32_t address = command->args[3];
                if (address < (uintptr_t)program)
                    command->args[3] = address + (uintptr_t)program;
                cursor += 7;
                break;
            }
            case CycleOpcode_SetAreaTag:
                cursor += 2;
                break;
            case CycleOpcode_SetActionMode:
                cursor += 2;
                break;
            case CycleOpcode_SetCollisionSection:
                cursor += 2;
                break;
            case CycleOpcode_BeginTalkMoveToTaggedPosition:
                cursor += 6;
                break;
            case CycleOpcode_WaitForTaggedCycleInRadius:
            case CycleOpcode_WaitForTaggedTalkMoveInRadius:
                cursor += 3;
                break;
            case CycleOpcode_SetTalkStatus:
                cursor += 2;
                break;
            case CycleOpcode_BeginObjectInteraction:
            case CycleOpcode_BeginLinkedObjectInteraction:
                cursor += 12;
                break;
            case CycleOpcode_EndObjectInteraction:
            case CycleOpcode_EndLinkedObjectInteraction:
                cursor += 2;
                break;
            case CycleOpcode_Transform:
                cursor += 3;
                break;
            case CycleOpcode_PayloadYield:
                cursor += 5;
                break;
            case CycleOpcode_StartLinkedCycle:
                cursor += 5;
                break;
            case CycleOpcode_PlayRootedAnim:
                cursor += 6;
                break;
            case CycleOpcode_SetAuxiliaryAnim:
                cursor += 4;
                break;
            case CycleOpcode_SetAnimationState:
                cursor += 4;
                break;
            case CycleOpcode_FollowStairPath2D: {
                struct PathCommand *const command = (struct PathCommand *)cursor;
                const uint32_t address = command->args[2];
                if (address < (uintptr_t)program)
                    command->args[2] = address + (uintptr_t)program;
                cursor += 5;
                break;
            }
            case CycleOpcode_DriveVehiclePath2D: {
                struct PathCommand *const command = (struct PathCommand *)cursor;
                const uint32_t address = command->args[2];
                if (address < (uintptr_t)program)
                    command->args[2] = address + (uintptr_t)program;
                cursor += 5;
                break;
            }
            case CycleOpcode_ArmOutsideRadiusFallback:
                cursor += 9;
                break;
            case CycleOpcode_SetVehicleActiveState:
                cursor += 7;
                break;
            case CycleOpcode_SetShopShutterState:
                cursor += 9;
                break;
            case CycleOpcode_GetOtherChara:
                cursor += 2;
                break;
            case CycleOpcode_CreateCharacter:
                cursor += 5;
                break;
            case CycleOpcode_SetPositionAndHeadingImmediate:
                cursor += 5;
                break;
            case CycleOpcode_SetForcedMotionToken:
                cursor += 2;
                break;
            case CycleOpcode_SetSteeringProfile:
                cursor += 2;
                break;
            default: {
                const MobjData *const info = program;
                RecordDebugIdentifier(SHEN_NAME_VALUE(info->obj_id));
            }
                SHEN_ATTR(fallthrough);
            case CycleOpcode_RequestNearestDoorTransition:
            case CycleOpcode_SavePointerMarker:
            case CycleOpcode_EndLinkedCycle:
            case CycleOpcode_FalseReturnMarker:
                ++cursor;
                continue;
            case CycleOpcode_Reserved3A:
            case CycleOpcode_Reserved3B:
                ++cursor;
                break;
            }
        }
    }
}

int32_t MoveObj_FindEntry_MSCR(const char *directory, const char *filename) {
    ProgramTable *table;
#if defined(SHENMUE_S1_SHC)
    int32_t count;
#endif
    MoveObjectFile *const file = ReadCycleFile(directory, filename);
    g_cycleFileBuffer = file;
    HLib_KeepMemBlockOnReset(file);
    g_cycleFileBufferBytes = HLib_GetAllocationSize(file);
    strcpy(g_tmp_cm_path, directory);
    table = ((ProgramTable *)(FindFileSection(nullptr, CYCLE_PROGRAMS)));
    g_cyclePrograms = table;
#if defined(SHENMUE_S1_SHC)
    count = (int32_t)table->count;
    g_MOBJ_needs_new_update = 1;
    return count;
#else
    g_MOBJ_needs_new_update = 1;
    return ((int32_t)(table->count));
#endif
}

int32_t ReadCyclemanForScene(const char *directory, const char *unused0) {
    int32_t count;
    ProgramTable *table;
    MoveObjectFile *const buffer = g_cycleFileBuffer;
    if (strcmp(g_tmp_cm_path, directory)) {
        strcpy(g_tmp_cm_path, directory);
        if (strstr(directory, "D000"))
            ReloadCycleFileIntoBuffer(buffer, "misc", "CM_D000.BIN", g_cycleFileBufferBytes);
        else if (strstr(directory, "MFSY"))
            ReloadCycleFileIntoBuffer(buffer, "misc", "CM_MFSY.BIN", g_cycleFileBufferBytes);
        else
            ReloadCycleFileIntoBuffer(buffer, "misc", "CM_JOMO.BIN", g_cycleFileBufferBytes);
        LoadMCIR();
        g_MOBJ_needs_new_update = 1;
    }
    table = ((ProgramTable *)(FindFileSection(nullptr, CYCLE_PROGRAMS)));
    g_cyclePrograms = table;
    count = (int32_t)g_cyclePrograms->count;
    if (g_MOBJ_needs_new_update) {
        int32_t index;
        for (index = 0; index < count; ++index) {
            MobjData *program = (MobjData *)((uintptr_t)table + table->programOffsets[index]);
            RelinkCycleProgram(program, 0);
        }
    }
    return count;
}

uint32_t ArePointsWithinSquareRange(const Vector3 *first, const Vector3 *second, float squaredRange) {
    const float x = first->x - second->x;
    const float y = first->y - second->y;
    const float z = first->z - second->z;
    return x * x + y * y + z * z < squaredRange ? 1U : 0U;
}

#if defined(SHENMUE_S1_SHC)
uint32_t TickVehicleTargetApproach(MobjCycle *cycle, const Vector3 *player, int32_t live);
#else
uint32_t TickVehicleTargetApproach(MobjCycle *cycle, int32_t live);
#endif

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

#if defined(SHENMUE_S1_SHC)
#define HAS_TURN_DISPLACEMENT(vector) \
    ((vector)->x > 1.1920929e-07f || (vector)->x < -1.1920929e-07f || \
     (vector)->z > 1.1920929e-07f || (vector)->z < -1.1920929e-07f)

uint32_t BeginCycleTransitionDelta(MobjCycle *cycle, int16_t yaw) {
    MotionInformationWork *motion = cycle->mot;
    int16_t delta;
    int32_t residual;
    uint16_t animation;
    Vector3 direction;
    float distance;
    float scale;
    float threshold;
    if (!cycle->obj && !motion)
        return 0;
    delta = (int16_t)(yaw - cycle->desiredPathYaw);
    if (delta < 0x1555 && delta > -0x1555)
        return 0;
    else if (delta < 0x31c7 && delta > -0x31c7) {
        residual = (int16_t)(delta + (delta >= 0 ? -0x2000 : 0x2000));
        animation = cycle->moveConfig->motionParamIds[17];
    } else if (delta < 0x4e38 && delta > -0x4e38) {
        residual = (int16_t)(delta + (delta >= 0 ? -0x4000 : 0x4000));
        animation = cycle->moveConfig->motionParamIds[18];
    } else if (delta < 0x71c7 && delta > -0x71c7) {
        residual = (int16_t)(delta + (delta >= 0 ? -0x6000 : 0x6000));
        animation = cycle->moveConfig->motionParamIds[19];
    } else {
        residual = (int16_t)(delta - 0x8000);
        animation = cycle->moveConfig->motionParamIds[20];
    }
    if (motion) {
        if (delta < 0) {
            motion->motionFlags |= 0x80U;
            motion->trackedNodeIndex = 6;
        } else {
            motion->trackedNodeIndex = 7;
        }
    }
    if ((0x00800000U > CYCLE_AS_BITS(cycle->pos.y) || CYCLE_AS_BITS(cycle->pos.y) > 0x7f7fffffU) &&
        (0x80800000U > CYCLE_AS_BITS(cycle->pos.y) || CYCLE_AS_BITS(cycle->pos.y) > 0xff7fffffU) &&
        CYCLE_AS_BITS(cycle->pos.y) != 0 && 0x80000000U != CYCLE_AS_BITS(cycle->pos.y))
        cycle->pos.y = 0.0f;
    if ((0x00800000U > CYCLE_AS_BITS(cycle->moveTargetPos.y) || CYCLE_AS_BITS(cycle->moveTargetPos.y) > 0x7f7fffffU) &&
        (0x80800000U > CYCLE_AS_BITS(cycle->moveTargetPos.y) || CYCLE_AS_BITS(cycle->moveTargetPos.y) > 0xff7fffffU) &&
        CYCLE_AS_BITS(cycle->moveTargetPos.y) != 0 && 0x80000000U != CYCLE_AS_BITS(cycle->moveTargetPos.y))
        cycle->moveTargetPos.y = 0.0f;
    direction.x = cycle->moveTargetPos.x - cycle->pos.x;
    direction.y = cycle->moveTargetPos.y - cycle->pos.y;
    direction.z = cycle->moveTargetPos.z - cycle->pos.z;
    if (HAS_TURN_DISPLACEMENT(&direction)) {
        scale = (float)MOTN_GetFrameCountFromAnimId(cycle->moveConfig->motionParamIds[8]);
        if (SHEN_FABS(scale) < 1.1920929e-07f)
            scale = 1.0f;
        threshold = cycle->animMoveSpeedScale * scale * 0.25f;
        distance = Vector3_NormalizeInPlace(&direction);
        if (distance < threshold || distance < 0.049999998f) {
            if (cycle->obj)
                MOTM_SetActive(cycle->obj, 0);
            scale = distance / 20.0f;
            direction.x *= scale;
            direction.y *= scale;
            direction.z *= scale;
            cycle->u3.u4.transitionPositionDelta.x = direction.x;
            cycle->u3.u4.transitionPositionDelta.y = direction.y;
            cycle->u3.u4.transitionPositionDelta.z = direction.z;
        } else {
            if (cycle->obj)
                MOTM_SetActive(cycle->obj, 1);
            cycle->u3.u4.transitionPositionDelta.x = 0.0f;
            cycle->u3.u4.transitionPositionDelta.y = 0.0f;
            cycle->u3.u4.transitionPositionDelta.z = 0.0f;
        }
    } else {
        direction.x = direction.y = direction.z = 0.0f;
        if (cycle->obj)
            MOTM_SetActive(cycle->obj, 0);
        cycle->u3.u4.transitionPositionDelta.x = 0.0f;
        cycle->u3.u4.transitionPositionDelta.y = 0.0f;
        cycle->u3.u4.transitionPositionDelta.z = 0.0f;
    }
    cycle->u2.savedTransitionOpcode = (int16_t)cycle->currentOpcode;
    cycle->u3.u4.transitionYawDelta = delta;
    cycle->u3.u4.transitionAnimation = cycle->activeAnimId;
    cycle->currentOpcode = CycleOpcode_ApplyTransitionDelta;
    cycle->activeAnimId = animation;
    if (motion) {
        MOTI_SetPendingAnimation(motion, animation);
        motion->blendMode = 11;
        motion->blendFrameCount = 20;
        MOTI_SetPlaybackRate(motion, cycle->baseMoveSpeed);
        motion->pendingTurnEulerDelta.y = residual;
    }
    return 1;
}

#undef HAS_TURN_DISPLACEMENT

uint32_t BeginWaitTurnAnimation(register MobjCycle *cycle, int16_t yaw) {
    MotionInformationWork *motion = cycle->mot;
    int16_t delta;
    int32_t residual;
    uint16_t animation;
    float rate;
    if (!cycle->obj && !motion)
        return 0;
    delta = (int16_t)(yaw - cycle->desiredPathYaw);
    if (delta < 0x1555 && delta > -0x1555) {
        residual = delta;
        animation = cycle->moveConfig->motionParamIds[0];
    } else if (delta < 0x31c7 && delta > -0x31c7) {
        residual = (int16_t)(delta + (delta >= 0 ? -0x2000 : 0x2000));
        animation = cycle->moveConfig->motionParamIds[13];
    } else if (delta < 0x4e38 && delta > -0x4e38) {
        residual = (int16_t)(delta + (delta >= 0 ? -0x4000 : 0x4000));
        animation = cycle->moveConfig->motionParamIds[14];
    } else if (delta < 0x71c7 && delta > -0x71c7) {
        residual = (int16_t)(delta + (delta >= 0 ? -0x6000 : 0x6000));
        animation = cycle->moveConfig->motionParamIds[15];
    } else {
        residual = (int16_t)(delta - 0x8000);
        animation = cycle->moveConfig->motionParamIds[16];
    }
    rate = 0.5f;
    if (motion) {
        if (delta <= 0) {
            motion->motionFlags |= 0x80U;
            motion->trackedNodeIndex = 7;
        } else {
            motion->trackedNodeIndex = 6;
        }
        MOTM_SetActive(cycle->obj, 1);
        MOTI_SetPendingAnimation(motion, animation);
        motion->forcedFrameTime = cycle->moveConfig->motionParamIds[0] == animation ? 54.0f : 1.0f;
    }
    cycle->u2.savedTransitionOpcode = (int16_t)cycle->currentOpcode;
    cycle->u3.u4.transitionYawDelta = delta;
    cycle->u3.u4.transitionAnimation = cycle->activeAnimId;
    cycle->currentOpcode = CycleOpcode_WaitTurnAnimation;
    cycle->activeAnimId = animation;
    if (motion) {
        motion->blendMode = 11;
        motion->blendFrameCount = 20;
        MOTI_SetPlaybackRate(motion, rate);
        motion->pendingTurnEulerDelta.y = residual;
    }
    return 1;
}
#endif

void SubmitXMPTMoveWithCycleParams(MobjCycle *cycle, Character *character, const Vector3 *target, int16_t yaw, uint16_t animation) {
#if defined(SHENMUE_S1_SHC)
    float rate;
    const MobjData *config = cycle->moveConfig;
    uint32_t locomotion[24];
    uint32_t *entry;
    Vector3 probe;
    if (!config || !character)
        return;
    probe = cycle->pos;
    probe.y += 100.0f;
    cycle->pos.y = MapProbe_UpdateIntersectionStateAtPoint(&probe);
    CHAR_SetWorldPosition(character, &cycle->pos);
    entry = locomotion;
    *entry++ = config->motionParamIds[8];
    *entry++ = config->motionParamIds[17];
    *entry++ = config->motionParamIds[18];
    *entry++ = config->motionParamIds[19];
    *entry++ = config->motionParamIds[20];
    *entry++ = 0;
    *entry++ = config->motionParamIds[13];
    *entry++ = config->motionParamIds[14];
    *entry++ = config->motionParamIds[15];
    *entry++ = config->motionParamIds[16];
    *entry++ = 8;
    *entry++ = 17;
    *entry++ = 26;
    *entry++ = 35;
    *entry++ = 14;
    *entry++ = 19;
    *entry++ = 16;
    *entry++ = config->motionParamIds[0];
    *entry++ = config->motionParamIds[0];
    *entry++ = config->motionParamIds[0];
    *entry++ = config->motionParamIds[0];
    *entry++ = config->motionParamIds[0];
    *entry++ = config->motionParamIds[0];
    *entry++ = 0;
    rate = config->motionRadiusTimingScalar;
#else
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
#endif
    if (SHEN_FABS(rate) < 1.1920929e-07f)
        rate = 0.041666664f;
    charaSubmitMoveRequest(character, target, yaw, animation, locomotion, rate, 4);
}

void RestoreCycleGroundTransform(MobjCycle *cycle, int32_t keepPosition) {
    if (!cycle)
        return;
    if (cycle->moveConfig && ((int32_t)(cycle->moveConfig->cycleClassCode)) < 4 && !cycle->moveObjRuntime)
        cycle->steeringHalfDepth = cycle->savedSteeringHalfDepth;
    if (cycle->groundTransformMode) {
        if ((((int8_t)(cycle->groundTransformMode)) == 3 || ((int8_t)(cycle->groundTransformMode)) == 5) && cycle->obj) {
            cycle->desiredPathYaw = ((int16_t)(charaGetWorldYaw(cycle->obj)));
            CHAR_GetPosition(cycle->obj, &cycle->pos);
            charaCancelMoveRequest(cycle->obj, keepPosition);
        }
        cycle->groundTransformMode = 0;
        cycle->workFloat4C = 0.0f;
    }
    if (keepPosition)
        cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
}

uint32_t TickFixedStepMoveToTarget(MobjCycle *cycle) {
#if defined(SHENMUE_S1_SHC)
    uint32_t result;
#endif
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
#if defined(SHENMUE_S1_SHC)
        result = 0;
    } else {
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
        result = 1;
    }
    return result;
#else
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
#endif
}

#if !defined(SHENMUE_S1_SHC)
static uint32_t RandomPositionMoveRetryFrames() {
    return (RandomInt() % 3U + 1U) * 30U;
}
#endif

uint32_t TickPositionAndHeadingMove(MobjCycle *cycle, int32_t live) {
    uint32_t active;
    Character *chara;
    MotionInformationWork *motion;
    uint16_t animId;
    uint32_t blocked;
    const MobjData *config;
#if defined(SHENMUE_S1_SHC)
    if (!cycle)
        goto failed;
    if (!cycle->moveConfig)
        goto failed;
#else
    if (!cycle)
        return 0;
    if (!cycle->moveConfig)
        return 0;
#endif
    config = cycle->moveConfig;
    if ((int32_t)config->cycleClassCode >= 4) {
#if defined(SHENMUE_S1_SHC)
        Vector3 player;
        chara = ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo;
        CHAR_GetPosition(chara, &player);
        active = TickVehicleTargetApproach(cycle, &player, live);
        goto finish;
#else
        return TickVehicleTargetApproach(cycle, live);
#endif
    }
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
#if defined(SHENMUE_S1_SHC)
    blocked = chara && charaHasBlockingTPMRequest(chara);
#else
    if (chara && charaHasBlockingTPMRequest(chara))
        blocked = 1;
    else
        blocked = 0;
#endif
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
#if defined(SHENMUE_S1_SHC)
            if (!blocked) {
                int16_t yaw;
                Vector3 target;
                if (((int32_t)(cycle->steeringBlockedFrames)) > 0)
                    break;
                if (cycle->workFloat4C < 0.0f)
                    cycle->groundTransformMode = 4;
                else
                    cycle->groundTransformMode = 2;
                if (cycle->groundTransformMode == 2) {
                    cycle->groundTransformMode = 3;
                    target = cycle->moveTargetPos;
#else
            if (blocked) {
                TickFixedStepMoveToTarget(cycle);
            } else if (((int32_t)(cycle->steeringBlockedFrames)) <= 0) {
                int16_t yaw;
                Vector3 target;
                cycle->groundTransformMode = cycle->workFloat4C < 0.0f ? 4 : 2;
                if (cycle->groundTransformMode == 2) {
                    cycle->groundTransformMode = 3;
                    S1_COPY_VECTOR3(target, cycle->moveTargetPos);
#endif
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
#if defined(SHENMUE_S1_SHC)
            } else {
                TickFixedStepMoveToTarget(cycle);
#endif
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
#if defined(SHENMUE_S1_SHC)
                target = cycle->moveTargetPos;
#else
                S1_COPY_VECTOR3(target, cycle->moveTargetPos);
#endif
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
#if defined(SHENMUE_S1_SHC)
                        cycle->steeringBlockedFrames = (RandomInt() % 3U + 1U) * 30U;
#else
                        cycle->steeringBlockedFrames = RandomPositionMoveRetryFrames();
#endif
                        cycle->workFloat4C = 1.0f;
                    } else {
                        cycle->groundTransformMode = active = 0;
                        cycle->workFloat4C = 0.0f;
                    }
                    cycle->activeAnimId = targetAnimId;
                } else if (cycle->workFloat4C < 0.0f) {
                    cycle->groundTransformMode = 2;
#if defined(SHENMUE_S1_SHC)
                    cycle->steeringBlockedFrames = (RandomInt() % 3U + 1U) * 30U;
#else
                    cycle->steeringBlockedFrames = RandomPositionMoveRetryFrames();
#endif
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
#if defined(SHENMUE_S1_SHC)
                if (!blocked) {
                    ++cycle->steeringBlockedFrames;
                    if (((int32_t)(cycle->steeringBlockedFrames)) > 7) {
                        const int8_t resumeState = cycle->groundTransformMode;
                        RestoreCycleGroundTransform(cycle, true);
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
                }
            } else {
                --cycle->steeringBlockedFrames;
                if (((int32_t)(cycle->steeringBlockedFrames)) < 0)
                    cycle->steeringBlockedFrames = 0;
#else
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
                        cycle->steeringBlockedFrames = RandomPositionMoveRetryFrames();
                    }
                }
            } else if (((int32_t)(--cycle->steeringBlockedFrames)) < 0) {
                cycle->steeringBlockedFrames = 0;
#endif
            }
        } else {
#if defined(SHENMUE_S1_SHC)
            RestoreCycleGroundTransform(cycle, false);
#else
            UpdateEntityOverPositionWithFlags_MobjCycle_int32_t(cycle, false);
#endif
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
#if defined(SHENMUE_S1_SHC)
    goto finish;
failed:
    active = 0;
finish:
#endif
    return active;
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

#if defined(SHENMUE_S1_SHC)
void LoadCycleRainPackage(void);
int32_t ResolveCycleRainModels(void);

int32_t Weather_ProcessRain() {
    int32_t ready = 0;
    if (Weather_GetCurrentWeatherEffectMode() != 2 || WEXE_GetRainIntensity() < 0.15f)
        goto finish;
    if (g_rainModelsReady)
        ready = 1;
    else if (g_rainPackage) {
        if (PACK_IsValidSlot(g_rainPackage)) {
            if (CHID_Find(((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->scenarioTask, SHEN_NAME4('R', 'A', 'I', 'N')))
                g_rainModelsReady = ResolveCycleRainModels();
        }
    } else if (!PACK_HasValidPack() && !g_rainPackage) {
        LoadCycleRainPackage();
    }
finish:
    return ready;
}

#endif

void LoadCycleRainPackage(void) {

const uint32_t bytes = GetHumanResourceBytes(SHEN_NAME4('R', 'A', 'I', 'N'));
    const int32_t index = GetHumanIndex(SHEN_NAME4('R', 'A', 'I', 'N'));
    uint32_t total, largest, fragments;
    KMUINT32 textureTotal, textureLargest;
    HLib_GetHeapStats(&total, &largest, &fragments);
    kmGetFreeTextureMem(&textureTotal, &textureLargest);
    if (bytes < largest && bytes < textureLargest) {
        const uint32_t member = ((uint32_t)(index)) * 2;
#if defined(SHENMUE_S1_SHC)
        g_rainPackage = PACK_LoadHumanByIndex(HUMANS_AFS_Ptr, member, member + 1);
#else
        g_rainPackage = PACK_LoadHumanByIndex(HUMANS_AFS_Ptr, member, ((int16_t)(member)) + 1);
#endif
    }

}

#if defined(SHENMUE_S1_SHC)

uint32_t CycleContactIKSuppressed(shen_name name, int32_t value);

void UpdateCycleContactIK(MobjCycle *cycle, int32_t value) {
    if (!cycle->mot) {
        cycle->retained1b9 = 0;
        return;
    }
    if (cycle->retained1b9) {
        cycle->retained1b9 = 0;
        cycle->mot->contactIKEnabled = cycle->savedContactIKEnabled;
    }
    if (CycleContactIKSuppressed(cycle->moveConfig->obj_id, value)) {
        cycle->retained1b9 = 1;
        cycle->savedContactIKEnabled = cycle->mot->contactIKEnabled;
        cycle->mot->contactIKEnabled = 0;
    }
}
#endif

void LoadCycleCollisionFunction() {
    g_cycleCollisionFunction = ((const int32_t *)(FindFileSection(nullptr, SHEN_NAME4('C', 'B', 'D', 'M'))));
}

#if defined(SHENMUE_S1_SHC)
uint32_t CycleContactIKSuppressed(shen_name name, int32_t value) {
    const int32_t *record = g_cycleCollisionFunction;
    uint32_t found = 0;
    if (record) {
        do {
            int32_t owner;
            int32_t count;
            if (!*record)
                break;
            owner = *record++;
            count = *record++;
            if ((uint32_t)owner == SHEN_NAME_VALUE(name)) {
                int32_t index;
                for (index = 0; index < count; ++index) {
                    if (record[index] == value) {
                        found = 1;
                        break;
                    }
                }
            }
            record += count;
        } while (!found);
    }
    return found;
}
#endif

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

void TickWaitMotionFullRestore_MobjCycle(MobjCycle *cycle, int32_t active) {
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

#if defined(SHENMUE_S1_SHC)
static uint8_t g_cycleGroundProbeResult;

float ProbeCycleGroundHeight(const Vector3 *point) {
    float height;
    g_cycleGroundProbeResult = FindHighestPointBelow100ForIKMotion(point, 0.01f, 0.01f, &height);
    return height;
}

uint32_t GetCycleGroundProbeResult(void) {
    return g_cycleGroundProbeResult;
}
#endif

uint32_t BeginShopShutterCommand(MobjCycle *cycle, const uint32_t *command) {
    int16_t rawAnimation;
    uint16_t animation;
    cycle->morsRequest = ((int32_t)(command[1]));
    cycle->morsCommandStatus = command[2];
    cycle->scheduledTriggerTime = 0;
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
    return HLib_FreeTaskDataDefault((TaskData *)g_cycleCollisionObjects);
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
        register const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));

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
