#include "common/types_dc.h"
#include "shenmue_dc.h"
#include "s1/task/fork_rider_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/collision_dc.h"
#include "s1/input_dc.h"
#include "s1/debug_print_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/motion_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/came_dc.h"
#include "s1/ui_inventory_dc.h"
#include "s1/task/fork_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#if SHENMUE_IS_DEMO
#include "s1/task/char_hand_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/task/sond_dc.h"
#endif
#if SHENMUE_IS_S1
#include "s1/task/fbgg_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/matrix_stack_dc.h"
#endif
#define VEHI_MATRIX(name) Matrix4x4_##name
#define VEHI_TRANSFORM_POINT(input, output) Matrix4x4_TransformPoint(&(input), &(output))
#define VEHI_NORMALIZE(value) Vector3_NormalizeInPlace(&(value))

#if SHENMUE_IS_S1
int32_t g_fbggRideHeading = 0;
int32_t g_motnCameraFollowAngle = 0;
#endif

void VEHI_DestroyNoOp(Character *character, void *payload) {
}

#if SHENMUE_IS_DEMO

void VEHI_AllocateBicycle(Character *character) {
    BicycleWork *const work = ((BicycleWork *)(AllocateHeapMemoryMODL(character, COMPONENT_VEHI, sizeof(BicycleWork), nullptr)));
    SetHeapMemoryDrawCallback(character, COMPONENT_VEHI, ((CharacterComponentCallback)(&VEHI_BicycleInteraction)));
    work->riderEngaged = 0;
    work->motionOffset = 0.0f;
    work->speedTier = 0;
    work->steeringOffset = 0.0f;
    work->steeringVelocity = 0.0f;
}

void ryoUpdateFollower(Character *character, InputSlot *input) {
    MotionInformationPrefix *const motion = MOTN_getMOTM(character);
    BicycleWork *const work = ((BicycleWork *)(GetHeapMemoryForMODL(g_vehicleRiderGlobals.vehicle, COMPONENT_VEHI)));
    switch (work->rideMode) {
    case 0:
        if (g_vehicleRiderGlobals.state == 60) {
            g_bCameraVehicleFlag = 1;
            VEHI_Drive(character, motion, work, input);
        } else {
            VEHI_Dismount(character, motion, work, input);
        }
        break;
    case 1:
        if (g_bicycleControlFlags[0] == 1) {
            VEHI_MountBicycle(character, motion, work, input);
        } else if (g_vehicleRiderGlobals.state == 60) {
            g_bCameraVehicleFlag = 1;
            VEHI_DriveBicycle(character, motion, work, input);
        } else {
            VEHI_Dismount(character, motion, work, input);
        }
        break;
    case 3:
        VEHI_Drive(character, motion, work, input);
        break;
    case 4:
        VEHI_Dismount(character, motion, work, input);
        break;
    }
}

#endif

int32_t VEHI_IsRyoWalking();

#if SHENMUE_IS_DEMO

int32_t VEHI_GetPedalPhase(Mt5Object *model) {
    Mt5Object *const node = shenGetNodeByChildIdx(model, 1);
    return node && node->child ? node->child->rotation.x : 0;
}

void VEHI_UpdateWheelPhase(Mt5Object *model, float diameter, float step) {
    const float circumference = diameter * 3.1400001f;
    const int32_t increment = ((int32_t)((step / circumference) * 65536.0f));
    g_vehicleRiderGlobals.wheelPhase = ((int32_t)(((uint32_t)(g_vehicleRiderGlobals.wheelPhase)) + ((uint32_t)(increment))));
    {
Mt5Object *const rear = shenGetNodeByChildIdx(model, 23);
    if (rear)
        rear->rotation.x = ((int32_t)(0U - ((uint32_t)(g_vehicleRiderGlobals.wheelPhase))));
    {
Mt5Object *const front = shenGetNodeByChildIdx(model, 18);
    if (front)
        front->rotation.x = ((int32_t)(0U - ((uint32_t)(g_vehicleRiderGlobals.wheelPhase))));

}

}
}

#endif

Vector3 *VEHI_GetAnkleTarget(int32_t side) {
#if SHENMUE_IS_S1
    return side == 0 ? &g_vehicleRightAnkleTarget : side == 1 ? &g_vehicleLeftAnkleTarget : nullptr;
#else
    return side >= 0 && side < 2 ? g_vehicleRiderGlobals.ankleTargets + side : nullptr;
#endif
}

#if SHENMUE_IS_DEMO

int32_t VEHI_BuildRig(Mt5Object *root, const Vector3 *translation, const Vector3i *rotation, Vector3 offset, float pitch) {
    return BuildMOTNNodeWorldTransforms(root, *translation, *rotation, offset, pitch);
}

void VEHI_ApplyRigTargets(int32_t rotationX, int32_t rotationY, int32_t rotationZ, int32_t pedalPhase, int32_t handlebarYaw, float offset) {
    Vector3 translation;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const player = control->ryo;
    CHAR_GetLocalPosition(player, &g_vehicleRiderGlobals.rigPosition);
    g_vehicleRiderGlobals.rigRotation.x = rotationX;
    g_vehicleRiderGlobals.rigRotation.y = rotationY;
    g_vehicleRiderGlobals.rigRotation.z = rotationZ;
    g_vehicleRiderGlobals.handlebarYaw = handlebarYaw;
    g_vehicleRiderGlobals.rigOffset = offset;
    g_vehicleRiderGlobals.pedalPhase = pedalPhase;
    translation.x = 0.0f;
    translation.y = 0.0f;
    translation.z = -g_vehicleRiderGlobals.rigOffset;
    if (VEHI_BuildRig(g_vehicleRiderGlobals.model, &g_vehicleRiderGlobals.rigPosition, &g_vehicleRiderGlobals.rigRotation, translation, 0.0f)) {
        MOTM_SetParentTarget(player, 17, VEHI_GetAnkleTarget(0));
        MOTM_SetParentTarget(player, 11, VEHI_GetAnkleTarget(1));
    }
}

uint32_t VEHI_ComputeGroundPitch(const Vector3 *position, int32_t yaw, float nearDistance, float farDistance) {
    Vector3 local;
    Vector3 nearPoint;
    Vector3 farPoint;
    PushUnitMatrix();
    TranslateVector(position);
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw)));
    local.x = 0.0f;
    local.y = 0.0f;
    local.z = nearDistance;

    Matrix4x4_TransformPoint(&(local), &(nearPoint));
    local.z = farDistance;

    Matrix4x4_TransformPoint(&(local), &(farPoint));
    Matrix4x4_Pop(1);
    nearPoint.y = MapProbe_UpdateIntersectionStateAtPoint(&nearPoint);
    farPoint.y = MapProbe_UpdateIntersectionStateAtPoint(&farPoint);
    return ArcTan2Fixed(farPoint.y - nearPoint.y, farDistance - nearDistance);
}

float VEHI_ApplyModelLift(Character *character, float *offset, float pitch) {
    float lift;
    Mt5Object *const model = ((Mt5Object *)(character->attachmentControl));
    if (!model)
        return 0.0f;
    if (!(pitch > 0.0f)) {
        model->position.y = 0.0f;
        *offset = 0.0f;
        return 0.0f;
    }
    lift = pitch < 30.0f ? (pitch * 0.35f) / 30.0f : 0.35f;
    model->position.y = lift;
    *offset = lift;
    return pitch < 30.0f ? pitch : 30.0f;
}

int32_t VEHI_ProbeMovementAhead(const Vector3 *position, int32_t yaw, float *fraction, int32_t *hitRecord, float distance) {
    CollisionQuery query;
    Vector3 step;
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(yaw);
    step.x = 0.0f;
    step.y = 0.0f;
    step.z = distance;
    Matrix4x4_TransformPoint(&(step), &(step));
    Matrix4x4_Pop(1);

    query.mode = 10;
    query.shape.extended10.type = 10;
    query.shape.extended10.result.fraction = 1.0e37f;
    query.shape.extended10.result.flags.result = 0;
    query.shape.extended10.result.flags.hitRecordRequested = 1;
    query.shape.extended10.direction.x = step.x;
    query.shape.extended10.direction.y = step.z;
    query.shape.extended10.position.x = position->x;
    query.shape.extended10.position.y = position->z;
    query.shape.extended10.width = 0.5f;
    query.shape.extended10.result.flags.alternate = 0;
    COLS_QuerySweptMap(&query, MAPCTRL_GetCollisionMask());
    switch (query.shape.extended10.result.flags.result) {
    case 0:
        break;
    case 1:
        *fraction = query.shape.extended10.result.fraction;
        *hitRecord = query.shape.extended10.result.hitRecord;
        return 1;
    case 2:
        break;
    }
    return 0;
}

int32_t VEHI_TestMapStep(const Vector3 *position, const Vector3 *step) {
    Vector2 start = {0};
    start.x = position->x;
    start.y = position->z;
    {
Vector2 end = {0};
    end.x = position->x + step->x;
    end.y = position->z + step->z;
    return COLS_TestMapSegment(&start, &end, MAPCTRL_GetCollisionMask()) != 0;

}
}

int32_t VEHI_ProbeCollision(float *fraction, float fromX, float fromZ, float toX, float toZ) {
    uint32_t result;
    CollisionQuery query;
    query.mode = 10;
    query.shape.extended10.type = 10;
    query.shape.extended10.result.fraction = 1e+37f;
    query.shape.extended10.result.flags.result = 0;
    query.shape.extended10.result.flags.hitRecordRequested = 0;
    query.shape.extended10.direction.x = toX - fromX;
    query.shape.extended10.direction.y = toZ - fromZ;
    query.shape.extended10.position.x = fromX;
    query.shape.extended10.position.y = fromZ;
    query.shape.extended10.width = 0.29999998f;
    query.shape.extended10.result.flags.alternate = 0;
    COLS_QuerySweptMap(&query, MAPCTRL_GetCollisionMask());
    if (fraction)
        *fraction = query.shape.extended10.result.fraction;
    result = query.shape.extended10.result.flags.result;
    if (result == 2) {
        query.shape.extended10.result.fraction = 0.9f;
        if (fraction)
            *fraction = query.shape.extended10.result.fraction;
        return 0;
    }
    if (result == 1) {
        if (1.0f > query.shape.extended10.result.fraction)
            return 0;
        if (fraction)
            *fraction = 0.0f;
    }
    return 1;
}

int32_t VEHI_ProbeRyoCollision(float x, float z, float radius) {
    CollisionQuery query;
    const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(map->ryo));

    query.mode = 3;
    query.shape.circle.radius = radius;
    query.shape.circle.center.x = x;
    query.shape.circle.center.y = z;
    return ((int8_t)(ExecuteMathFnWrapper(((const CollisionLineQuery *)(&query)), MAPCTRL_GetCollisionMask()))) != 0;
}

int32_t VEHI_ProbeForwardCollision(int32_t yaw, float x, float z, float distance) {
    Vector3 direction;
    CollisionQuery query;
    uint32_t result;
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw)));
    direction.x = 0.0f;
    direction.y = 0.0f;
    direction.z = distance;
    Matrix4x4_TransformPoint(&(direction), &(direction));
    Matrix4x4_Pop(1);

    query.mode = 10;
    query.shape.extended10.type = 10;
    query.shape.extended10.result.fraction = 1e+37f;
    query.shape.extended10.result.flags.result = 0;
    query.shape.extended10.result.flags.hitRecordRequested = 0;
    query.shape.extended10.direction.x = direction.x;
    query.shape.extended10.direction.y = direction.z;
    query.shape.extended10.position.x = x;
    query.shape.extended10.position.y = z;
    query.shape.extended10.width = 0.29999998f;
    query.shape.extended10.result.flags.alternate = 0;
    COLS_QuerySweptMap(&query, MAPCTRL_GetCollisionMask());
    result = query.shape.extended10.result.flags.result;
    if (result == 2) {
        query.shape.extended10.result.fraction = 0.9f;
        return 0;
    }
    return result != 1 || !(1.0f > query.shape.extended10.result.fraction) ? 1 : 0;
}

void VEHI_ApplyLegPose(Character *character, int32_t side, int32_t blend, int32_t yaw, int32_t frame) {
    int32_t node;
    int16_t offset;
    Vector3 deltaStore;
    Vector3 targetStore;
    Vector3 *const delta = &deltaStore;
    Vector3 *const target = &targetStore;
    if (frame <= 0)
        return;
    node = side == 2 ? 26 : 33;
    {
const float *const curve = side == 3 ? g_bicycleFootCurveRight : g_bicycleFootCurveLeft;
    offset = ((int16_t)(((uint32_t)(frame)) * 12U));
    {
const float *const point = ((const float *)(((uintptr_t)(curve)) + offset));

    delta->x = point[0] - point[3];
    delta->y = point[1] - point[4];
    delta->z = point[2] - point[5];
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(yaw);
    Matrix4x4_TransformPoint(delta, delta);
    Matrix4x4_Pop(1);
    if (blend) {
        MOTM_GetWorldNodePosition(character, node, target);
        target->x -= delta->x;
        target->y -= delta->y;
        target->z -= delta->z;
        MOTM_SetParentTarget(character, node, target);
    } else {
        MOTM_SetParentTarget(character, node, delta);
    }

}

}
}

int32_t VEHI_PlaceFootTarget(Character *character, int32_t side, int32_t blend, int32_t yaw, float lateral, float height, float forward) {
    Vector3 targetStore;
    Vector3 currentStore;
    Vector3 *const target = &targetStore;
    Vector3 *const current = &currentStore;
    const int32_t node = side == 2 ? 26 : 33;
    if (side == 2)
        lateral = -lateral;

    CHAR_GetLocalPosition(character, target);
    PushUnitMatrix();
    TranslateVector(target);
    Matrix4x4_RotateAroundY_Wrapper(yaw);
    target->x = lateral;
    target->y = height;
    target->z = forward;
    Matrix4x4_TransformPoint(target, target);
    Matrix4x4_Pop(1);
    if (!blend) {
        MOTM_SetParentTarget(character, node, target);
        return 1;
    }

    MOTM_GetWorldNodePosition(character, node, current);
    target->x -= current->x;
    target->y -= current->y;
    target->z -= current->z;
    {
    current->x = __builtin_fmaf(0.19999999f, target->x, current->x);
    current->y = __builtin_fmaf(0.099999994f, target->y, current->y);
    current->z = __builtin_fmaf(0.19999999f, target->z, current->z);
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(-((uint32_t)(yaw)))));
    Matrix4x4_TransformPoint(target, target);
    Matrix4x4_Pop(1);
    MOTM_SetParentTarget(character, node, current);
    return 0.0618f > target->y ? 1 : 0;

}
}

void VEHI_BicycleInteraction(Character *character, BicycleWork *work) {
    Vector3 position;
    Vector3 playerPosition;
    float dx;
    float dy;
    float dz;
    if (work->riderEngaged || ((uint8_t)(ryoGetControlMode())) == 3)
        return;

    CHAR_GetLocalPosition(character, &position);
    {
    Character *const player = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;

    CHAR_GetLocalPosition(player, &playerPosition);
    dx = position.x - playerPosition.x;
    dy = position.y - playerPosition.y;
    dz = position.z - playerPosition.z;
    if (!(1.43999982f > SHEN_FMA(dz, dz, SHEN_FMA(dy, dy, dx * dx))))
        return;
    set_debug_text_position(2, 4);
    DrawText_Debug("<PRESS A> RIDE A VEHICLE");
    if (!(g_inputState.slots[0].pressedPriority & 0x400U))
        return;
    {
Mt5Object *const model = ((Mt5Object *)(character->attachmentControl));
    g_vehicleRiderGlobals.vehicle = character;
    g_vehicleRiderGlobals.model = model;
    work->riderEngaged = 1;
    g_vehicleRiderGlobals.state = 10;
    g_bicycleControlFlags[0] = 0;
    CAME_SetFollowFacingMode(1);
    work->rideMode = ((int8_t)(FBGG_CaptureModelNodePositions(model, work)));
    if (work->rideMode == 0) {
        VEHI_BeginRiderControl();
    } else if (work->rideMode == 1) {
        VEHI_BeginRiderControl();
    } else {
        VEHI_ChangeRiderAttachment(player, work, 1);
        CHAR_SetLocalPosition(player, &position);
        CHAR_SetLocalYaw(player, CHAR_GetLocalYaw(character));
    }

}

}
}

void VEHI_BeginRiderControl() {
    g_vehicleRiderGlobals.savedControlMode = ((uint8_t)(ryoGetControlMode()));
    navSetControlMode(3);
    CAME_SetAnalogInputEnabled(0);
    UI_ICONSetSystemMenuInputEnabled(0);
}

void VEHI_ChangeRiderAttachment(Character *character, BicycleWork *work, int32_t enabled) {
    MotionInformationPrefix *motion;
    int32_t *state;
    float *targetRate;
    float *rate;
    if (!(&g_vehicleRiderGlobals)->model)
        return;
    motion = MOTN_getMOTM(character);
    state = &(&g_vehicleRiderGlobals)->state;
    targetRate = &(&g_vehicleRiderGlobals)->targetPlaybackRate;
    rate = &(&g_vehicleRiderGlobals)->playbackRate;
    if (work->rideMode == 1) {
        if (!enabled) {
            *state = 65;
            return;
        }
        *targetRate = 0.0f;
        *rate = 0.0f;
        CAME_SetAnalogInputEnabled(0);
        return;
    }
    if (work->rideMode == 0) {
        if (enabled) {
            *targetRate = 0.0f;
            *rate = 0.0f;
            CAME_SetAnalogInputEnabled(0);
            return;
        }
        *state = 65;
        return;
    }
    if (enabled) {
        MOTI_SetPendingAnimation(motion, work->rideMode == 1 ? 0xa004 : 0xa002);
        *targetRate = 0.0f;
        *rate = 0.0f;
        MOTI_SetPlaybackRate(motion, 0.0f);
        (&g_vehicleRiderGlobals)->savedControlMode = ((uint8_t)(ryoGetControlMode()));
        navSetControlMode(3);
        g_bCameraVehicleFlag = 1;
        CAME_SetAnalogInputEnabled(0);
        (&g_vehicleRiderGlobals)->yaw = CHAR_GetLocalYaw(character);
        ccowDisableCharaFlags(character, 7);
    } else {
        ccowEnableCharaFlags(character, 7);
        navSetControlMode(((int8_t)((&g_vehicleRiderGlobals)->savedControlMode)));
        g_bCameraVehicleFlag = 0;
        CAME_SetAnalogInputEnabled(1);
        CHAR_SetLocalYaw(character, (&g_vehicleRiderGlobals)->yaw);
    }
}

void VEHI_ReleaseRider(Character *character, Character *vehicle, BicycleWork *work) {
    constexpr float lateral = 0.29999999f;
    constexpr float height = 0.099999995f;
    constexpr float forward = -0.099999995f;
    if (work->rideMode == 1) {
        const int32_t side = g_vehicleRiderGlobals.mountSide ? 3 : 2;
        const int32_t yaw = CHAR_GetLocalYaw(character);
        VEHI_PlaceFootTarget(character, side, 1, yaw, lateral, height, forward);
    } else if (work->rideMode == 0) {
        VEHI_PlaceFootTarget(character, 2, 0, g_vehicleRiderGlobals.yaw, lateral, work->pitch + height, -work->modelNode15Position.z + forward);
        VEHI_PlaceFootTarget(character, 3, 0, g_vehicleRiderGlobals.yaw, lateral, work->pitch + height, -work->modelNode15Position.z + forward);
    } else {
        Vector3 position;
        int32_t yaw;
        g_vehicleMountAnimationActive = 0;
        g_vehicleStayMountedOnStop = 0;

        CHAR_GetLocalPosition(character, &position);
        yaw = CHAR_GetLocalYaw(character);
        CHAR_SetLocalPosition(vehicle, &position);
        CHAR_SetLocalYaw(vehicle, yaw);
        work->riderEngaged = 0;
        PushUnitMatrix();
        TranslateVector(&position);
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw)));
    position.x = -0.59999997f;
    position.y = 0.0f;
    position.z = 0.0f;
        Matrix4x4_TransformPoint(&(position), &(position));
        Matrix4x4_Pop(1);
        CHAR_SetLocalPosition(character, &position);
    }
    VEHI_ChangeRiderAttachment(character, work, 0);
}

void VEHI_ApplyModelPitch(Character *character, BicycleWork *work, float pitch) {
    Mt5Object *node;
    Mt5Object *const model = ((Mt5Object *)(character->attachmentControl));
    if (model)
        model->rotation.z = pitch > 0.0f ? ((int32_t)(pitch * 8192.0f / 45.0f)) & 0xffff : 0;
    node = shenGetNodeByChildIdx(model, 22);
    if (!node)
        return;
    Recursive_TranslateScaleRotate_LocalToWorld(node, &work->modelNode22Position);
    node = shenGetNodeByChildIdx(model, 17);
    if (!node)
        return;
    Recursive_TranslateScaleRotate_LocalToWorld(node, &work->modelNode17Position);
    node = shenGetNodeByChildIdx(model, 15);
    if (node)
        Recursive_TranslateScaleRotate_LocalToWorld(node, &work->modelNode15Position);
}

#endif

#if SHENMUE_IS_S1
int32_t CAME_IsPointInTerrainTriangle(const Vector3 *first, const Vector3 *second, const Vector3 *third, const Vector3 *position) {
    float side = (second->x - first->x) * (position->z - first->z) - (second->z - first->z) * (position->x - first->x);
    if (side > 0.0f) {
        side = (third->x - second->x) * (position->z - second->z) - (third->z - second->z) * (position->x - second->x);
        if (0.0f > side)
            return 0;
        side = (first->x - third->x) * (position->z - third->z) - (first->z - third->z) * (position->x - third->x);
        if (0.0f > side)
            return 0;
        return 1;
    }
    if (0.0f > side) {
        side = (third->x - second->x) * (position->z - second->z) - (third->z - second->z) * (position->x - second->x);
        if (side > 0.0f)
            return 0;
        side = (first->x - third->x) * (position->z - third->z) - (first->z - third->z) * (position->x - third->x);
        if (side > 0.0f)
            return 0;
        return 1;
    }
    side = (third->x - second->x) * (position->z - second->z) - (third->z - second->z) * (position->x - second->x);
    if (side > 0.0f) {
        side = (first->x - third->x) * (position->z - third->z) - (first->z - third->z) * (position->x - third->x);
        if (0.0f > side)
            return 0;
        return 1;
    }
    side = (first->x - third->x) * (position->z - third->z) - (first->z - third->z) * (position->x - third->x);
    if (side > 0.0f)
        return 0;
    return 1;
}

int32_t VEHI_TestMapStep(const Vector3 *position, const Vector3 *step) {
    Vector2 start;
    Vector2 end;
    start.x = position->x;
    start.y = position->z;
    end.x = position->x + step->x;
    end.y = position->z + step->z;
    return COLS_TestMapSegment(&start, &end, MAPCTRL_GetCollisionMask()) != 0;
}

#endif

int32_t VEHI_ConstrainStep(Vector3 *output, int32_t yaw, const Vector2 *target, float step);

void VEHI_Callback(Character *character, void *payload) {
    if (((VehicleWork *)(payload))->state) {
        switch (((VehicleWork *)(payload))->taskState) {
        case 0:
        case 1:
        case 2:
            VEHI_Control(character, ((VehicleWork *)(payload)));
            break;
        }
    }
}

void VEHI_SetPedalPhase(Mt5Object *model, int32_t phase) {
    Mt5Object *node = shenGetNodeByChildIdx(model, 1);
    if (node) {
        node->rotation.x = ((int32_t)(0U - ((uint32_t)(phase))));
        node = node->child;
        if (node) {
            node->rotation.x = phase;
            node = node->sibling;
            if (node)
                node->rotation.x = phase;
        }
    }
}

#if SHENMUE_IS_S1

int32_t GetVehicleCameraYaw() {
    return g_fbggRideHeading;
}

float vehiGetGauge() {
    return g_fbggGauge * 108.0f;
}

#endif

void VEHI_Allocate(Character *character) {
    VehicleWork *const work = ((VehicleWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI), sizeof(VehicleWork), VEHI_Callback)));
    work->state = 0;
    work->attachedCharacter = nullptr;
    work->pathPoints = nullptr;
    work->maxSpeed = 0.0f;
    work->speedScale = 0.0f;
    work->currentSpeed = 0.0f;
    work->controlProfile = 0;
    work->retained1c = 0;
    work->rollPhase = 0;
    work->smoothedYawDelta = 0;
    work->targetYawDelta = 0;
    work->stopAtPathEnd = 0;
    work->taskState = 0;
    work->riderPoseMode = 1;
    work->pathCount = 0;
    work->pathIndex = 0;
#if SHENMUE_IS_DEMO
    work->rideMotionIds[0] = 0xa002;
#else
    work->rideMotionIds[0] = 0;
#endif
    work->rideMotionIds[1] = 0xa003;
    work->rideMotionIds[2] = 0;
    work->rideMotionIds[3] = 0;
    work->centerConstraintEnabled = 1;
    SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_VEHI), VEHI_DestroyNoOp);
}

void VEHI_SetHandlebarYaw(Mt5Object *model, int32_t yaw) {
    Mt5Object *const node = shenGetNodeByChildIdx(model, 14);
    if (node)
        node->rotation.y = yaw;
}

void VEHI_UpdateRollPhase(Mt5Object *model, int32_t *phase, float diameter, float step) {
    Mt5Object *rear;
    Mt5Object *front;
#if SHENMUE_IS_S1
    if (SHEN_FABS(diameter * 3.1400001f) < 1.1920929e-07f)
        *phase = 0;
    else
        *phase += ((int32_t)((step / (diameter * 3.1400001f)) * 65536.0f));
#else
    const float circumference = diameter * 3.1400001f;
    const int32_t increment = ((int32_t)((step / circumference) * 65536.0f));
    *phase = ((int32_t)(((uint32_t)(*phase)) + ((uint32_t)(increment))));
#endif
    rear = shenGetNodeByChildIdx(model, 23);
    if (rear)
        rear->rotation.x = ((int32_t)(0U - ((uint32_t)(*phase))));
    front = shenGetNodeByChildIdx(model, 18);
    if (front)
        front->rotation.x = ((int32_t)(0U - ((uint32_t)(*phase))));
}

#if SHENMUE_IS_S1

#if SHENMUE_IS_S1
void VEHI_SetVehicleStayMountedOnStop(int32_t value) {
    g_vehicleStayMountedOnStop = value;
}
#endif

int32_t FBGG_GetCameraFollowAngle() {
    return g_motnCameraFollowAngle;
}

#endif

#if SHENMUE_IS_S1
void VEHI_Control(Character *character, VehicleWork *work) {
    float rate;
    uint16_t current;
    Vector3 position;
    int32_t oldYaw;
    float step;
    int32_t reached;
    float bank;
    int32_t angle;
    Vector3i rotation;
    Vector3 offset;
    Matrix4x4 matrix;
    Vector3i euler;
    Vector3 riderPosition;
    Mt5Object *root;
    int32_t smoothing;
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    if (SHEN_FABS(motion->frameEnd) < 1.1920929e-07f)
        return;
    rate = work->currentSpeed / 15.0f;
    root = ((Mt5Object *)(work->attachedCharacter->model));
    current = MOTI_GetCurrentAnimationId(motion);
    if (rate > 1.111111f) {
        if (current == work->rideMotionIds[0]) {
            const float frame = MOTI_GetCameraPresetMetric(motion);
            MOTI_SetPendingAnimation(motion, ((uint16_t)(work->rideMotionIds[1])));
            motion->forcedFrameTime = frame;
        }
    } else if (current != work->rideMotionIds[0]) {
        const float frame = MOTI_GetCameraPresetMetric(motion);
        MOTI_SetPendingAnimation(motion, ((uint16_t)(work->rideMotionIds[0])));
        motion->forcedFrameTime = frame;
    }
    MOTI_SetPlaybackRate(motion, rate);
    VEHI_SetPedalPhase(root, ((int32_t)((MOTI_GetCameraPresetMetric(motion) / motion->frameEnd) * 65536.0f)));
    if (!work->pathPoints || work->pathCount < 2)
        return;
    switch (work->state) {
    case 1:
        if (SHEN_FABS(work->currentSpeed) < 1.1920929e-07f) {
            work->currentSpeed = 1.0f;
        } else {
            work->currentSpeed *= work->speedScale;
            if (!(work->currentSpeed < work->maxSpeed)) {
                work->currentSpeed = work->maxSpeed;
                work->state = 2;
            }
        }
        break;
    case 2:
        break;
    case 3:
        work->currentSpeed *= work->speedScale;
        if (!(work->currentSpeed > 1.0f)) {
            work->currentSpeed = 0.0f;
            work->state = 4;
        }
        break;
    default:
        return;
    }
    CHAR_GetLocalPosition(character, &position);
    oldYaw = work->yaw;
    step = work->currentSpeed * 0.009259258f;
    reached = 0;
    if (!(SHEN_FABS(step) < 1.1920929e-07f)) {
        const Vector2 *const center = work->pathPoints + work->pathIndex;
        Vector3 direction;
        float remaining;
        int32_t desired;
        int32_t delta;
        int32_t yaw;
        direction.x = center->x - position.x;
        direction.z = center->y - position.z;
        direction.y = 0.0f;
        if (SHEN_FABS(direction.x) < 0.0009999999f && SHEN_FABS(direction.y) < 0.0009999999f && SHEN_FABS(direction.z) < 0.0009999999f) {
            remaining = -step;
            direction.x = 0.0f;
            direction.y = 0.0f;
            direction.z = 0.0f;
            desired = 0;
        } else {
            remaining = Vector3_NormalizeInPlace(&direction);
            remaining -= step;
            desired = Shenmue_Atan2Fixed(-direction.x, -direction.z);
        }
        delta = ((int16_t)(((uint32_t)(desired)) - ((uint32_t)(oldYaw))));
        if (delta > 364 || delta < -364) {
            work->targetYawDelta = delta >> 2;
            desired = ((int32_t)(((uint32_t)(oldYaw)) + ((uint32_t)(delta >> 3))));
        }
        yaw = ((int16_t)(desired));
        if (work->centerConstraintEnabled && !VEHI_IsRyoWalking()) {
            reached = VEHI_ConstrainStep(&position, yaw, center, step);
        } else {
            reached = 0;
            PushUnitMatrix();
            TranslateVector(&position);
            Matrix4x4_RotateAroundY_Wrapper(yaw);
            position.x = 0.0f;
            position.y = 0.0f;
            position.z = -step;
            Matrix4x4_TransformPoint(&position, &position);
            Matrix4x4_Pop(1);
        }
        position.y = MapProbe_UpdateIntersectionStateAtPoint(&position);
        CHAR_SetLocalPosition(character, &position);
        CHAR_SetLocalPosition(work->attachedCharacter, &position);
        work->yaw = yaw;
        if (remaining < 1.0f || remaining < step * 18.0f || reached) {
            if (++work->pathIndex >= work->pathCount) {
                if (work->stopAtPathEnd == 1) {
                    --work->pathIndex;
                    if (step > remaining)
                        work->state = 0;
                    return;
                }
                work->pathIndex = 0;
            }
        }
    }
    smoothing = ((int32_t)(((uint32_t)(work->targetYawDelta)) - ((uint32_t)(work->smoothedYawDelta)))) >> 3;
    if (smoothing) {
        work->smoothedYawDelta = ((int32_t)(((uint32_t)(work->smoothedYawDelta)) + ((uint32_t)(smoothing))));
    } else {
        work->smoothedYawDelta = work->targetYawDelta;
        work->targetYawDelta = 0;
    }
    bank = ((float)(((int32_t)(((uint32_t)(work->smoothedYawDelta)) * 4U))));
    rotation.x = 0;
    rotation.y = work->yaw;
    angle = ((int32_t)(((step * 16384.0f) / 0.50925916f) / 1.8f));
    rotation.z = ((int32_t)(bank * SinFixed(angle)));
    VEHI_SetHandlebarYaw(root, ((int32_t)(bank * CosFixed(angle))));
    VEHI_UpdateRollPhase(root, &work->rollPhase, 0.7f, step);
    if (work->riderPoseMode) {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        if (BuildMOTNNodeWorldTransforms(root, position, rotation, offset, 0.0f)) {
            if (work->riderPoseMode != 2)
                MOTM_SetParentTarget(character, 17, VEHI_GetAnkleTarget(0));
            if (work->riderPoseMode != 3)
                MOTM_SetParentTarget(character, 11, VEHI_GetAnkleTarget(1));
        }
    }
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(work->yaw);
    Matrix4x4_RotateAroundZ_Wrapper(rotation.z);
    GetMatrix(&matrix);
    Matrix4x4_Pop(1);
    Matrix4x4_ExtractEulerAngles(&matrix, &euler);
    CHAR_SetLocalRotation(character, &euler);
    CHAR_SetLocalRotation(work->attachedCharacter, &euler);
    CHAR_GetLocalPosition(character, &riderPosition);
    CHAR_SetLocalPosition(work->attachedCharacter, &riderPosition);
}
#else
void VEHI_Control(Character *character, VehicleWork *work) {
    float rate;
    uint16_t current;
    int32_t phase;
    Vector3 position;
    float step;
    float bank;
    int32_t angle;
    Vector3i rotation;
    Vector3 offset;
    Matrix4x4 matrix;
    Vector3i euler;
    Mt5Object *root;
    int32_t smoothing;
    constexpr float transitionRate = 1.0526315f;
    MotionInformationPrefix *const motion = MOTN_getMOTM(character);
    const float endFrame = motion->primaryEndFrame;
    if (endFrame == 0.0f)
        return;
    rate = work->currentSpeed / 15.0f;
    root = ((Mt5Object *)(work->attachedCharacter->attachmentControl));
    current = MOTI_GetCurrentAnimationId(motion);
    if (!(rate > transitionRate)) {
        if (current != work->rideMotionIds[0]) {
            const float frame = MOTI_GetCameraPresetMetric(motion);
            MOTI_SetPendingAnimation(motion, ((uint16_t)(work->rideMotionIds[0])));
            motion->startFrame = frame;
        }
    } else if (current == work->rideMotionIds[0]) {
        const float frame = MOTI_GetCameraPresetMetric(motion);
        MOTI_SetPendingAnimation(motion, ((uint16_t)(work->rideMotionIds[1])));
        motion->startFrame = frame;
    }
    MOTI_SetPlaybackRate(motion, rate);
    phase = ((int32_t)((MOTI_GetCameraPresetMetric(motion) / endFrame) * 65536.0f));
    VEHI_SetPedalPhase(root, phase);
    if (!work->pathPoints || work->pathCount < 2)
        return;
    switch (work->state) {
    case 1:
        if (work->currentSpeed == 0.0f) {
            work->currentSpeed = 1.0f;
        } else {
            work->currentSpeed *= work->speedScale;
            if (!(work->currentSpeed < work->maxSpeed)) {
                work->currentSpeed = work->maxSpeed;
                work->state = 2;
            }
        }
        break;
    case 2:
        break;
    case 3:
        work->currentSpeed = work->speedScale * work->currentSpeed;
        if (!(work->currentSpeed > 1.0f)) {
            work->currentSpeed = 0.0f;
            work->state = 4;
        }
        break;
    default:
        return;
    }

    CHAR_GetLocalPosition(character, &position);
    step = work->currentSpeed * 0.009259258f;
    if (step != 0.0f) {
        const Vector2 *const center = work->pathPoints + work->pathIndex;
        Vector3 direction;
        int32_t delta;
        int32_t yaw;
        int32_t reached;
        direction.x = center->x - position.x;
        direction.y = 0.0f;
        direction.z = center->y - position.z;
        {
const float remaining = VEHI_NORMALIZE(direction) - step;
        const int32_t desired = ((int16_t)(Shenmue_Atan2Fixed(-direction.x, -direction.z)));
        delta = ((int16_t)(((uint32_t)(desired)) - ((uint32_t)(work->yaw))));
        yaw = desired;
        if (delta > 364 || delta < -364) {
            work->targetYawDelta = delta >> 2;
            yaw = ((int16_t)(((uint32_t)(work->yaw)) + ((uint32_t)(delta >> 3))));
        }
        reached = 0;
        if (work->centerConstraintEnabled && !VEHI_IsRyoWalking()) {
            reached = VEHI_ConstrainStep(&position, yaw, center, step);
        } else {
            Vector3 local;
            PushUnitMatrix();
            TranslateVector(&position);
            VEHI_MATRIX(RotateAroundY_Wrapper)(((uint16_t)(yaw)));
            local.x = 0.0f;
            local.y = 0.0f;
            local.z = -step;
            VEHI_TRANSFORM_POINT(local, position);
            VEHI_MATRIX(Pop)(1);
        }
        position.y = MapProbe_UpdateIntersectionStateAtPoint(&position);
        CHAR_SetLocalPosition(character, &position);
        CHAR_SetLocalPosition(work->attachedCharacter, &position);
        work->yaw = yaw;
        if (remaining < 1.0f || remaining < step * 18.0f || reached) {
            ++work->pathIndex;
            if (work->pathIndex >= work->pathCount) {
                if (work->stopAtPathEnd == 1) {
                    --work->pathIndex;
                    if (step > remaining)
                        work->state = 0;
                    return;
                }
                work->pathIndex = 0;
            }
        }
    
}
}
    smoothing = ((int32_t)(((uint32_t)(work->targetYawDelta)) - ((uint32_t)(work->smoothedYawDelta)))) >> 3;
    if (smoothing) {
        work->smoothedYawDelta = ((int32_t)(((uint32_t)(work->smoothedYawDelta)) + ((uint32_t)(smoothing))));
    } else {
        work->smoothedYawDelta = work->targetYawDelta;
        work->targetYawDelta = 0;
    }
    bank = ((float)(((int32_t)(((uint32_t)(work->smoothedYawDelta)) * 4U))));
    {
const float leanPhase = ((step * 16384.0f) / 0.50925916f) / 1.9f;
    angle = ((int32_t)(leanPhase));
    rotation.x = 0;
    rotation.y = work->yaw;
    rotation.z = ((int32_t)(bank * SinFixed(angle)));
    VEHI_SetHandlebarYaw(root, ((int32_t)(bank * CosFixed(angle))));
    VEHI_UpdateRollPhase(root, &work->rollPhase, 0.69999999f, step);
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    if (work->riderPoseMode && BuildMOTNNodeWorldTransforms(root, position, rotation, offset, 0.0f)) {
        if (work->riderPoseMode != 2)
            MOTM_SetParentTarget(character, 17, VEHI_GetAnkleTarget(0));
        if (work->riderPoseMode != 3)
            MOTM_SetParentTarget(character, 11, VEHI_GetAnkleTarget(1));
    }
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    VEHI_MATRIX(RotateAroundY_Wrapper)(((uint16_t)(work->yaw)));
    VEHI_MATRIX(RotateAroundZ_Wrapper)(((uint16_t)(rotation.z)));

    GetMatrix(&matrix);
    VEHI_MATRIX(Pop)(1);

    Matrix4x4_ExtractEulerAngles(&matrix, &euler);
    CHAR_SetLocalRotation(character, &euler);
    CHAR_SetLocalRotation(work->attachedCharacter, &euler);
    CHAR_GetLocalPosition(character, &position);
    CHAR_SetLocalPosition(work->attachedCharacter, &position);

}
}
#endif

int32_t vehiAttachRiderToVehicle(Character *character, Character *rider, int32_t mode) {
    VehicleWork *work;
    VehicleWork *riderWork;
    if (mode || !character || !rider)
        return -1;
    work = ((VehicleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    work->attachedCharacter = rider;
    work->taskState = mode;
    work->yaw = CHAR_GetLocalYaw(character);
    riderWork = ((VehicleWork *)(GetHeapMemoryForMODL(work->attachedCharacter, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    if (riderWork)
        riderWork->state = 1;
    return 0;
}

int32_t vehiSetCenterConstraint(Character *character, int32_t enabled) {
    VehicleWork *work;
    if (!character)
        return -1;
    work = ((VehicleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    work->centerConstraintEnabled = enabled;
    return 0;
}

int32_t vehiDetachRiderFromVehicle(Character *character) {
    VehicleWork *work;
    VehicleWork *rider;
    if (!character)
        return -1;
    work = ((VehicleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    CHAR_SetLocalYaw(character, work->yaw);
    rider = ((VehicleWork *)(GetHeapMemoryForMODL(work->attachedCharacter, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    if (rider)
        rider->state = 0;
    work->attachedCharacter = nullptr;
    return 0;
}

int32_t vehiSetRiderPoseMode(Character *character, int32_t mode) {
    VehicleWork *work;
    if (!character)
        return -1;
    work = ((VehicleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    work->riderPoseMode = mode;
    return 0;
}

int32_t vehiStartFollowPathFromScript(Character *character, const Vector2 *path, int32_t count, int32_t stopAtEnd) {
    Vector3 position;
    VehicleWork *work;
    if (!character)
        return -1;
    work = ((VehicleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    if (!work->attachedCharacter)
        return -1;
    MOTI_SetPlaybackRate(MOTN_getMOTM(character), 0.0f);
    work->pathPoints = ((Vector2 *)(path));
    work->pathCount = count;
    work->pathIndex = 1;
    work->stopAtPathEnd = stopAtEnd;
#if SHENMUE_IS_S1
    position.x = path[0].x;
    position.z = path[0].y;
    position.y = 0.0f;
#else
    position.x = path[0].x;
    position.y = 0.0f;
    position.z = path[0].y;
#endif
    position.y = MapProbe_UpdateIntersectionStateAtPoint(&position);
    CHAR_SetLocalPosition(character, &position);
    CHAR_SetLocalPosition(work->attachedCharacter, &position);
    if (work->pathCount > 1) {
        const Vector2 *const next = path + work->pathIndex;
        work->yaw = ArcTan2Fixed(position.x - next->x, position.z - next->y);
    }
    work->state = 4;
    return 0;
}

int32_t vehiSetMaximumSpeed(Character *character, float speed) {
    VehicleWork *work;
    if (!character)
        return -1;
    work = ((VehicleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    work->maxSpeed = speed;
    return 0;
}

int32_t vehiSetRideMotion(Character *character, int32_t index, uint32_t animation) {
    VehicleWork *work;
    if (!character || index >= 4)
        return -1;
    work = ((VehicleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    work->rideMotionIds[index] = animation;
    return 0;
}

int32_t vehiSetDriveState(Character *character, int32_t state, float scale) {
    VehicleWork *work;
    if (!character || state >= 5)
        return -1;
    work = ((VehicleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    work->state = state;
    work->speedScale = 1.0f;
    switch (state) {
    case 1:
        if (scale <= 1.0f)
            work->speedScale = 1.05f;
        else
            work->speedScale = scale;
        break;
    case 3:
        if (1.0f > scale)
            work->speedScale = scale;
        else
            work->speedScale = 0.95f;
        break;
    case 2:
        work->currentSpeed = work->maxSpeed;
        break;
    }
    return 0;
}

int32_t vehiGetDriveState(Character *character) {
    const VehicleWork *work;
    if (!character)
        return 0;
    work = ((const VehicleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    return work->state;
}

int32_t VEHI_ConstrainStep(Vector3 *output, int32_t yaw, const Vector2 *target, float step) {
    Vector3 ryoPositionStore;
    Vector3 toRyoStore;
    Vector3 centerStore;
    Vector3 rightStore;
    Vector3 localStore;
    Vector3 *const ryoPosition = &ryoPositionStore;
    Vector3 *const toRyo = &toRyoStore;
    Vector3 *const center = &centerStore;
    Vector3 *const right = &rightStore;
    Vector3 *const local = &localStore;
    Character *ryo;
    int32_t result;
#if SHENMUE_IS_S1
    float length;
    int32_t leftHalf;
#else
    int32_t leftHalf;
    float length;
#endif
    result = 0;
    ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    CHAR_GetLocalPosition(ryo, ryoPosition);
    PushUnitMatrix();
    TranslateVector(output);
    Matrix4x4_RotateAroundY_Wrapper(yaw);
    local->x = 0.0f;
    local->y = 0.0f;
    local->z = -step;
    Matrix4x4_TransformPoint(local, output);
    local->z = -(step * 45.0f);
    Matrix4x4_TransformPoint(local, toRyo);
    local->z = step;
    Matrix4x4_TransformPoint(local, center);
    local->x = 1.5f;
    Matrix4x4_TransformPoint(local, right);
    local->x = -1.5f;
    Matrix4x4_TransformPoint(local, local);
    Matrix4x4_Pop(1);
    if (CAME_IsPointInTerrainTriangle(toRyo, right, local, ryoPosition)) {
#if SHENMUE_IS_S1
        leftHalf = CAME_IsPointInTerrainTriangle(toRyo, right, center, ryoPosition) ? 0 : 1;
#else
        if (CAME_IsPointInTerrainTriangle(toRyo, right, center, ryoPosition))
            leftHalf = 0;
        else
            leftHalf = 1;
#endif
        toRyo->x = ryoPosition->x - output->x;
        toRyo->y = ryoPosition->y - output->y;
        toRyo->z = ryoPosition->z - output->z;
#if SHENMUE_IS_S1
        if (0.0009999999f > SHEN_FABS(toRyo->x) && 0.0009999999f > SHEN_FABS(toRyo->y) && 0.0009999999f > SHEN_FABS(toRyo->z)) {
            length = 0.0f;
            toRyo->x = 0.0f;
            toRyo->y = 0.0f;
            toRyo->z = 0.0f;
        } else
#endif
            length = Vector3_NormalizeInPlace(toRyo);
        if (5.0f > length) {
            int32_t rightBlocked;
            int32_t leftBlocked;
            float scale;
#if !(SHENMUE_IS_S1)
            float positive;
            float negative;
#endif
            PushUnitMatrix();
            Matrix4x4_RotateAroundY_Wrapper(yaw);
            right->x = 3.0f;
            right->y = 0.0f;
            right->z = 0.0f;
            Matrix4x4_TransformPoint(right, center);
            right->x = -3.0f;
            Matrix4x4_TransformPoint(right, right);
            Matrix4x4_Pop(1);
            COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(ryo));
            rightBlocked = VEHI_TestMapStep(ryoPosition, center);
            leftBlocked = VEHI_TestMapStep(ryoPosition, right);
#if SHENMUE_IS_S1
            if (!rightBlocked && leftBlocked == 1)
                scale = 0.29999998f;
            else if (rightBlocked == 1 && !leftBlocked)
                scale = -0.29999998f;
            else
                scale = leftHalf ? 0.29999998f : -0.29999998f;
#else
            positive = 0.29999998f;
            if (!rightBlocked && leftBlocked == 1) {
                scale = positive;
            } else {
                negative = -0.29999998f;
                if (rightBlocked == 1 && !leftBlocked)
                    scale = negative;
                else if (leftHalf)
                    scale = positive;
                else
                    scale = negative;
            }
#endif
            center->x = step * scale;
            center->y = 0.0f;
            center->z = 0.0f;
            PushUnitMatrix();
            Matrix4x4_RotateAroundY_Wrapper(yaw);
            Matrix4x4_TransformPoint(center, center);
            Matrix4x4_Pop(1);
            output->x = output->x + center->x;
            output->y = output->y + center->y;
            output->z = output->z + center->z;
        }
    }
    toRyo->x = ryoPosition->x - output->x;
    toRyo->y = ryoPosition->y - output->y;
    toRyo->z = ryoPosition->z - output->z;
#if SHENMUE_IS_S1
    if (0.0009999999f > SHEN_FABS(toRyo->x) && 0.0009999999f > SHEN_FABS(toRyo->y) && 0.0009999999f > SHEN_FABS(toRyo->z)) {
        length = 0.0f;
        toRyo->x = 0.0f;
        toRyo->y = 0.0f;
        toRyo->z = 0.0f;
    } else
#endif
        length = Vector3_NormalizeInPlace(toRyo);
    if (1.0f > length) {
        const float x = ryoPosition->x - target->x;
        const float z = ryoPosition->z - target->y;
        if (2.25f > x * x + z * z)
            result = 1;
        length = 1.0f;
        output->x = ryoPosition->x - toRyo->x * length;
        output->z = ryoPosition->z - toRyo->z * length;
    }
    return result;
}

void Recursive_TranslateScaleRotate(const Mt5Object *node) {
    if (node->parent)
        Recursive_TranslateScaleRotate(node->parent);
    Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
    if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f)
        Matrix4x4_Scale(node->scale.x, node->scale.y, node->scale.z);
    if (node->rotation.z)
        Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(node->rotation.z)));
    if (node->rotation.y)
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(node->rotation.y)));
    if (node->rotation.x)
        Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(node->rotation.x)));
}

int32_t VEHI_IsRyoWalking() {
    const int32_t state = GetPlayerAnimationState();
    if (state == 2 || state == 6)
        return 1;
    return 0;
}

#if SHENMUE_IS_S1

int32_t vehiSetGaugeDecayTier(Character *character, uint32_t tier) {
    FBGGWork *work;
    if (!character)
        return -1;
    work = ((FBGGWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    if (!work)
        return 0;
    work->initializeRequested = 1;
    work->exitRequested = 0;
    if (tier >= 2 && tier <= 5)
        work->gaugeDecay = 0.049999998f - ((float)(tier - 1)) * 0.01f;
    else if (tier < 2)
        work->gaugeDecay = 0.049999998f;
    else if (tier > 5)
        work->gaugeDecay = 0.0029999998f;
    work->gaugeDecayTier = tier;
    return 0;
}

int32_t vehiGetLienTransform(Character *character, Vector3 *position, Vector3i *rotation) {
    const FBGGWork *work;
    if (!character)
        return -1;
    work = ((const FBGGWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    if (work) {
        position->x = work->lienProxyPosition.x;
        position->y = work->lienProxyPosition.y;
        position->z = work->lienProxyPosition.z;
        rotation->x = work->lienProxyRotation.x;
        rotation->y = work->lienProxyRotation.y;
        rotation->z = work->lienProxyRotation.z;
    }
    return 0;
}

int32_t vehiRequestRideExit(Character *character) {
    FBGGWork *work;
    if (!character)
        return -1;
    work = ((FBGGWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    if (work) {
        work->exitRequested = 1;
        if (g_entryPoint != 2 && (g_playerStats.pages.motorcycleRaceBestTimeFrames > VEHI_GetRideFrameCount() || !g_playerStats.pages.motorcycleRaceBestTimeFrames))
            g_playerStats.pages.motorcycleRaceBestTimeFrames = VEHI_GetRideFrameCount();
    }
    return 0;
}

int32_t vehiGetRoadEdgePosition(Character *character, Vector3 *position) {
    const FBGGWork *work;
    if (!character)
        return -1;
    work = ((const FBGGWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    if (work) {
        position->x = work->roadEdgeContactPosition.x;
        position->y = work->roadEdgeContactPosition.y;
        position->z = work->roadEdgeContactPosition.z;
    }
    return 0;
}

int32_t vehiGetRoadEdgeContact(Character *character) {
    const FBGGWork *work;
    if (!character)
        return -1;
    work = ((const FBGGWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    if (work)
        return ((int32_t)(work->roadEdgeContact));
    return -1;
}

int32_t vehiGetShadowTransform(Character *character, Vector3 *position, Vector3i *rotation) {
    const FBGGWork *work;
    if (!character)
        return -1;
    work = ((const FBGGWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VEHI))));
    if (work) {
        position->x = work->shadowProxyPosition.x;
        position->y = work->shadowProxyPosition.y;
        position->z = work->shadowProxyPosition.z;
        rotation->x = work->shadowProxyRotation.x;
        rotation->y = work->shadowProxyRotation.y;
        rotation->z = work->shadowProxyRotation.z;
    }
    return 0;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void VEHI_NoOp_0() {
}
#endif

#endif

#if SHENMUE_IS_DEMO

float VEHI_UpdateMountPitch(Character *character, int32_t engaging, float frame) {
    float offset;
    float elapsed;
    Mt5Object *const model = ((Mt5Object *)(character->attachmentControl));
    offset = 0.0f;
    if (!model)
        return offset;
    {
constexpr float lift = 0.01f;
    elapsed = frame + -69.000015f;
    if (engaging) {
        if (frame == 68.0f)
            shenExecuteAICACommand(0x307ab, 0, 0);
        if (!(68.0f > frame) && !(frame > 100.0f)) {
            if (!(97.0f > frame)) {
                model->rotation.x = 0;
                offset = 0.0f;
                model->position.y = offset;
            } else if (!(frame > 68.0f)) {
                model->rotation.x = -910;
                model->position.y = lift;
                offset = lift;
            } else {
                if (model->rotation.x < 0) {
                    const float sine = SinFixed((int32_t)(elapsed * 13653.334f / 6.0f));
                    model->rotation.x = (int32_t)(__builtin_fmaf(sine, 910.22217f, -910.22217f));
                }
                if (model->rotation.x >= 0)
                    model->rotation.x = 0;
                model->position.y = lift - (frame - 68.0f) * lift / 29.0f;
            }
        }
        if (65.0f > frame || frame > 74.0f)
            return offset;
        {
Mt5Object *const node = shenGetNodeByChildIdx(model, 10);
        if (!node)
            return offset;
        if (!(71.0f > frame))
            node->rotation.x = 0;
        else if (!(frame > 65.0f))
            node->rotation.x = 0x3fff;
        else
            node->rotation.x = (int32_t)((90.0f - (frame - 65.0f) * 90.0f / 6.0f) * 182.04443f);
    
}
} else {
        if (!(69.000015f > frame) && 70.000015f > frame)
            shenExecuteAICACommand(0x407ab, 0, 0);
        if (!(69.000015f > frame) && !(frame > 78.000015f)) {
            if (!(75.000015f > frame)) {
                model->rotation.x = -910;
                model->position.y = lift;
                offset = lift;
            } else if (!(frame > 69.000015f)) {
                model->rotation.x = 0;
                offset = 0.0f;
                model->position.y = offset;
            } else {
                model->rotation.x = (int32_t)(-(elapsed * 5.0f / 6.0f * 182.04443f));
                model->position.y = elapsed * lift / 6.0f;
                offset = model->position.y;
            }
        }
        {
        if (72.000015f > frame || frame > 81.000015f)
            return offset;
        {
Mt5Object *const node = shenGetNodeByChildIdx(model, 10);
        if (!node)
            return offset;
        if (!(78.000015f > frame))
            node->rotation.x = 0x3fff;
        else if (!(frame > 72.000015f))
            node->rotation.x = 0;
        else
            node->rotation.x = (int32_t)((frame + -72.000015f) * 90.0f / 6.0f * 182.04443f);
    
}

}
}
    return offset;

}
}

void VEHI_MountBicycle(Character *character, MotionInformationPrefix *motion, BicycleWork * unused, InputSlot * unused1) {
    Vector3 vehiclePosition;
    Vector3 position;
    Vector3 delta;
    Vector3i rotation;
    Vector3 offset;
    Character *const vehicle = g_vehicleRiderGlobals.vehicle;

    CHAR_GetLocalPosition(vehicle, &vehiclePosition);
    CHAR_GetLocalYaw(vehicle);

    CHAR_GetLocalRotation(character, &rotation);

    CHAR_GetLocalPosition(character, &position);
    delta.x = offset.x = 0.0f;
    delta.y = offset.y = 0.0f;
    delta.z = offset.z = 0.0f;
    {
Mt5Object *const model = ((Mt5Object *)(vehicle->attachmentControl));
    motion->blendFrameCount = 8;
    switch (g_vehicleRiderGlobals.state) {
    case 0:
        g_bCameraVehicleFlag = 0;
        motion->blendMode = 1;
        g_vehicleRiderGlobals.state = 1;
        MOTI_SetPendingAnimation(motion, 0xa018);
        MOTI_SetPlaybackRate(motion, 1.0f);
        CHAR_GetLocalPosition(vehicle, &g_vehicleRiderGlobals.savedPosition);
        CHAR_GetLocalRotation(vehicle, &g_vehicleRiderGlobals.savedRotation);
        if (g_vehicleRiderGlobals.mountSide)
            motion->motionFlags |= 0x80U;
        g_vehicleRiderGlobals.savedModelPosition = model->position;
        g_vehicleRiderGlobals.savedModelRotation.x = ((int16_t)(model->rotation.x));
        g_vehicleRiderGlobals.savedModelRotation.y = ((int16_t)(model->rotation.y));
        g_vehicleRiderGlobals.savedModelRotation.z = ((int16_t)(model->rotation.z));
        g_vehicleRiderGlobals.mountYaw = 0;
        g_vehicleRiderGlobals.mountRoll = 0;
        break;
    case 1: {
        int32_t index;
        int32_t yaw;
        const int32_t frame = (int32_t)(MOTI_GetCameraPresetMetric(motion));
        if (frame >= 56 && frame < 76) {
            if (frame == 75) {
                g_vehicleRiderGlobals.mountYaw = 0;
                g_vehicleRiderGlobals.mountRoll = 0;
            } else {
                g_vehicleRiderGlobals.mountYaw = ((int16_t)((int32_t)(((float)(g_vehicleRiderGlobals.mountYaw)) + 0.00034649996f)));
                g_vehicleRiderGlobals.mountRoll = ((int16_t)((int32_t)(((float)(g_vehicleRiderGlobals.mountRoll)) + 0.0025970498f)));
            }
        }
        index = frame - 1;
        if (g_vehicleRiderGlobals.mountSide) {
            model->position.x = (-g_bicycleMountX[index] / 10.0f + g_vehicleRiderGlobals.savedModelPosition.x) - ((float)(g_vehicleRiderGlobals.mountYaw));
            model->position.y = g_bicycleMountY[index] / 10.0f + g_vehicleRiderGlobals.savedModelPosition.y;
            model->position.z = ((g_bicycleMountZ[index] / 10.0f + g_vehicleRiderGlobals.savedModelPosition.z) - g_bicycleMountZ[0] / 10.0f) -
                ((float)(g_vehicleRiderGlobals.mountRoll));
            model->rotation.x = ((int32_t)(g_bicycleMountPitch[index] * 8192.0f / 45.0f) & 0xffff) + g_vehicleRiderGlobals.savedModelRotation.x;
            model->rotation.y = ((int32_t)(-(g_bicycleMountYaw[index] * 8192.0f) / 45.0f) & 0xffff) + g_vehicleRiderGlobals.savedModelRotation.y;
            model->rotation.z = ((int32_t)(-(g_bicycleMountRoll[index] * 8192.0f) / 45.0f) & 0xffff) + g_vehicleRiderGlobals.savedModelRotation.z;
        } else {
            model->position.x = (g_bicycleMountX[index] / 10.0f + g_vehicleRiderGlobals.savedModelPosition.x) - ((float)(g_vehicleRiderGlobals.mountYaw));
            model->position.y = g_bicycleMountY[index] / 10.0f + g_vehicleRiderGlobals.savedModelPosition.y;
            model->position.z = ((g_bicycleMountZ[index] / 10.0f + g_vehicleRiderGlobals.savedModelPosition.z) - g_bicycleMountZ[0] / 10.0f) -
                ((float)(g_vehicleRiderGlobals.mountRoll));
            model->rotation.x = ((int32_t)(g_bicycleMountPitch[index] * 8192.0f / 45.0f) & 0xffff) + g_vehicleRiderGlobals.savedModelRotation.x;
            model->rotation.y = ((int32_t)(g_bicycleMountYaw[index] * 8192.0f / 45.0f) & 0xffff) + g_vehicleRiderGlobals.savedModelRotation.y;
            model->rotation.z = ((int32_t)(g_bicycleMountRoll[index] * 8192.0f / 45.0f) & 0xffff) + g_vehicleRiderGlobals.savedModelRotation.z;
        }
        if (!MOTI_IsAnimationComplete(motion))
            break;
        motion->blendMode = 1;
        g_vehicleRiderGlobals.state = 2;
        motion->frameAccumulator = 0.0f;
        motion->endFrame = 20.0f;
        MOTI_SetPendingAnimation(motion, 0xa005);
        yaw = CHAR_GetLocalYaw(character);
        CHAR_SetLocalYaw(character, ((int16_t)(((uint32_t)(yaw)) + 0x8000U)));
    offset.x = -0.197415f;
    offset.y = 0.0f;
    offset.z = -1.344415f;
        if (g_vehicleRiderGlobals.mountSide) {
            motion->motionFlags |= 0x80U;
            offset.x = 0.197415f;
        }
        CHAR_GetLocalPosition(vehicle, &vehiclePosition);
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        TranslateVector(&vehiclePosition);
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(((uint32_t)(g_vehicleRiderGlobals.savedRotation.y)) + 0x8000U)));
        Matrix4x4_TransformPoint(&(offset), &(offset));
        Matrix4x4_Pop(1);
        CHAR_SetLocalPosition(vehicle, &offset);
        model->position = g_vehicleRiderGlobals.savedModelPosition;
        model->rotation.x = g_vehicleRiderGlobals.savedModelRotation.x;
        model->rotation.y = g_vehicleRiderGlobals.savedModelRotation.y;
        model->rotation.z = g_vehicleRiderGlobals.savedModelRotation.z;
        motion->blendMode = 1;
        CHAR_SetLocalYaw(vehicle, ((int32_t)(((uint32_t)(g_vehicleRiderGlobals.savedRotation.y)) + 0x8000U)));
        break;
    }
    case 2: {
        motion->blendMode = 1;
        motion->blendFrameCount = 20;
        if (!MOTI_IsAnimationComplete(motion))
            break;
        motion->blendMode = 3;
        motion->blendFrameCount = 8;
        g_vehicleRiderGlobals.state = 3;
        MOTI_SetPendingAnimation(motion, 0xa002);
        if (g_vehicleRiderGlobals.mountSide) {
            motion->motionFlags &= ~0x80U;
            CHAR_SetLocalYaw(character, ((int16_t)(CHAR_GetLocalYaw(character))));
            VEHI_PlaceFootTarget(character, 3, 1, CHAR_GetLocalYaw(character), 0.29999998f, 0.099999994f, -0.099999994f);
        } else {
            const int32_t yaw = CHAR_GetLocalYaw(character);
            CHAR_SetLocalYaw(character, ((int16_t)(((uint32_t)(yaw)) + 0x4000U)));
            VEHI_PlaceFootTarget(character, 2, 1, CHAR_GetLocalYaw(character), 0.29999998f, 0.099999994f, -0.099999994f);
        }
        MOTI_SetCameraPresetMetric(motion, 8.0f);
        g_vehicleRiderGlobals.playbackRate = 0.0f;
        MOTI_SetPlaybackRate(motion, 1.0f);
        CHAR_SetLocalYaw(character, CHAR_GetLocalYaw(vehicle));
        g_vehicleRiderGlobals.yaw = CHAR_GetLocalYaw(vehicle);
        break;
    }
    case 3: {
        int32_t side;
        int32_t phase;
        float frame;
        int32_t pedalPhase;
        CHAR_GetLocalPosition(vehicle, &vehiclePosition);
        g_bicycleControlFlags[0] = 0;
        g_vehicleRiderGlobals.state = 60;
        side = g_vehicleRiderGlobals.mountSide ? 3 : 2;
        VEHI_PlaceFootTarget(character, side, 1, CHAR_GetLocalYaw(character), 0.29999998f, 0.099999994f, -0.099999994f);
        motion->blendMode = 3;
        motion->blendFrameCount = 8;
        if (g_vehicleRiderGlobals.mountSide)
            motion->motionFlags &= ~0x80U;
        g_vehicleRiderGlobals.playbackRate = 0.0f;
        MOTI_SetPlaybackRate(motion, 0.0f);
        phase = VEHI_GetPedalPhase(g_vehicleRiderGlobals.model);
        MOTI_SetCameraPresetMetric(motion, phase >= 0 && phase < 0x8000 ? 8.0f : 25.0f);
        frame = MOTI_GetCameraPresetMetric(motion);
        pedalPhase = (int32_t)((frame / motion->primaryEndFrame) * 65536.0f);
        VEHI_SetPedalPhase(g_vehicleRiderGlobals.model, pedalPhase);
        break;
    }
    }

}
}

void VEHI_Dismount(Character *character, MotionInformationPrefix *motion, BicycleWork *work, InputSlot *input) {
    int32_t vehicleYaw;
    Vector3 vehiclePosition;
    Vector3 position;
    Vector3i rotation;
    Vector3 offset;
    float forward;
    float height;
    float lateral;
    CHAR_GetLocalPosition(g_vehicleRiderGlobals.vehicle, &vehiclePosition);
    vehicleYaw = CHAR_GetLocalYaw(g_vehicleRiderGlobals.vehicle);

    CHAR_GetLocalRotation(character, &rotation);

    CHAR_GetLocalPosition(character, &position);
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    motion->blendFrameCount = 8;
    forward = -0.099999994f;
    height = 0.099999994f;
    lateral = 0.29999998f;
    {
    switch (g_vehicleRiderGlobals.state) {
    case 10: {
        int32_t negativeYaw;
        int32_t positiveYaw;
        Vector3 difference;
        float degrees;
        motion->blendMode = 1;
        g_vehicleRiderGlobals.mountSideLocked = 1;
        g_vehicleMountAnimationActive = 1;
        if (!MOTI_IsAnimationComplete(motion))
            break;
        CAME_SetLookAtEnabled(0);
        CAME_ClearReverseFollowView();
        positiveYaw = ((int16_t)(((uint32_t)(vehicleYaw)) + 0x4000U));
        negativeYaw = ((int16_t)(((uint32_t)(vehicleYaw)) - 0x4000U));
        if (work->rideMode == 0) {
            difference.x = position.x - vehiclePosition.x;
            difference.y = position.y - vehiclePosition.y;
            difference.z = position.z - vehiclePosition.z;
            Matrix4x4_Push(nullptr);
            UnitCurrentMatrix();
            Matrix4x4_RotateAroundY_Wrapper(-CHAR_GetLocalYaw(g_vehicleRiderGlobals.vehicle));
            Matrix4x4_TransformPoint(&difference, &difference);
            Matrix4x4_Pop(1);
            degrees = ((float)((int32_t)(ArcTan2Fixed(-difference.z, difference.x)))) / 182.04443f;
            PushUnitMatrix();
            TranslateVector(&vehiclePosition);
            Matrix4x4_RotateAroundY_Wrapper(vehicleYaw);
            if (degrees > 90.0f && 270.0f > degrees) {
                g_vehicleRiderGlobals.mountSide = 0;
                vehiclePosition.x = -1.09665895f;
            } else {
                g_vehicleRiderGlobals.mountSide = 1;
                vehiclePosition.x = 1.09665895f;
            }
            vehiclePosition.y = 0.0f;
            vehiclePosition.z = 0.0f;
            Matrix4x4_TransformPoint(&vehiclePosition, &vehiclePosition);
            Matrix4x4_Pop(1);
            if (g_vehicleRiderGlobals.mountSide)
                charaSubmitMoveRequest(character, &vehiclePosition, positiveYaw, 0x8000a015U, nullptr);
            else
                charaSubmitMoveRequest(character, &vehiclePosition, negativeYaw, 0xa015U, nullptr);
            MOTI_SetPlaybackRate(motion, 1.0f);
            g_vehicleRiderGlobals.dismountFrame = 20.0f;
        } else {
            difference.x = position.x - vehiclePosition.x;
            difference.y = position.y - vehiclePosition.y;
            difference.z = position.z - vehiclePosition.z;
            Matrix4x4_Push(nullptr);
            UnitCurrentMatrix();
            Matrix4x4_RotateAroundY_Wrapper(-CHAR_GetLocalYaw(g_vehicleRiderGlobals.vehicle));
            Matrix4x4_TransformPoint(&difference, &difference);
            Matrix4x4_Pop(1);
            degrees = ((float)((int32_t)(ArcTan2Fixed(-difference.z, difference.x)))) / 182.04443f;
            PushUnitMatrix();
            TranslateVector(&vehiclePosition);
            Matrix4x4_RotateAroundY_Wrapper(vehicleYaw);
            if (degrees > 90.0f && 270.0f > degrees) {
                g_vehicleRiderGlobals.mountSide = 0;
                vehiclePosition.x = -0.943205953f;
            } else {
                g_vehicleRiderGlobals.mountSide = 1;
                vehiclePosition.x = 0.959999979f;
            }
            vehiclePosition.y = 0.0f;
            vehiclePosition.z = -0.14999999f;
            Matrix4x4_TransformPoint(&vehiclePosition, &vehiclePosition);
            Matrix4x4_Pop(1);
            if (g_vehicleRiderGlobals.mountSide)
                charaSubmitMoveRequest(character, &vehiclePosition, positiveYaw, 0x8000a00aU, nullptr);
            else
                charaSubmitMoveRequest(character, &vehiclePosition, negativeYaw, 0xa00aU, nullptr);
            g_vehicleRiderGlobals.dismountFrame = 0.0f;
            MOTI_SetPlaybackRate(motion, 1.0f);
            mhndApplyCharaHandPose(character, 0, 2, 16);
            mhndApplyCharaHandPose(character, 1, 2, 16);
        }
        ccowDisableCharaFlags(character, 7);
        g_vehicleRiderGlobals.state = 30;
        break;
    }
    case 30:
        if (charaHasMoveRequest(character))
            break;
        if (work->rideMode == 0) {
            g_vehicleRiderGlobals.state = 45;
            MOTI_SetPlaybackRate(motion, 1.5f);
            if (g_vehicleRiderGlobals.mountSide)
                motion->motionFlags |= 0x80U;
        } else {
            g_vehicleRiderGlobals.state = 45;
            MOTI_SetPlaybackRate(motion, 1.5f);
            if (g_vehicleRiderGlobals.mountSide)
                motion->motionFlags |= 0x80U;
        }
        break;
    case 45: {
        const float frame = MOTI_GetCameraPresetMetric(motion);
        motion->blendMode = 1;
        if (work->rideMode == 0) {
            if (frame > 90.0f && g_vehicleRiderGlobals.dismountFrame > 0.0f) {
                g_vehicleRiderGlobals.dismountFrame -= 0.5f;
                VEHI_ApplyModelPitch(g_vehicleRiderGlobals.vehicle, work, g_vehicleRiderGlobals.dismountFrame);
            }
            if (MOTI_IsAnimationComplete(motion)) {
                g_vehicleRiderGlobals.state = 40;
                MOTI_SetPendingAnimation(motion, 0xa017);
                if (g_vehicleRiderGlobals.mountSide)
                    motion->motionFlags |= 0x80U;
                motion->blendFrameCount = 1;
                MOTI_SetPlaybackRate(motion, 1.0f);
            }
        } else if (work->rideMode == 1) {
            g_vehicleRiderGlobals.dismountFrame += 1.0f;
            VEHI_UpdateMountPitch(g_vehicleRiderGlobals.vehicle, 1, g_vehicleRiderGlobals.dismountFrame);
            if (frame == 81.5f)
                mhndApplyCharaHandPose(character, 0, 10, 16);
            else if (frame == 111.5f)
                mhndApplyCharaHandPose(character, 0, 2, 16);
            if (!(195.0f > frame)) {
                bool mirrored;
                int32_t currentYaw;
                uint32_t turn;
                g_vehicleRiderGlobals.state = 40;
                motion->frameAccumulator = 0.0f;
                motion->endFrame = 20.0f;
                MOTI_SetPendingAnimation(motion, 0xa005);
                mirrored = g_vehicleRiderGlobals.mountSide != 0;
                if (mirrored)
                    motion->motionFlags |= 0x80U;
                currentYaw = CHAR_GetLocalYaw(character);
                turn = mirrored ? 0xffffc000U : 0x4000U;
                CHAR_SetLocalYaw(character, ((int16_t)(((uint32_t)(currentYaw)) + turn)));
                motion->blendMode = 3;
                motion->blendFrameCount = 1;
                MOTI_SetPlaybackRate(motion, 1.0f);
            }
        }
        break;
    }
    case 40:
        motion->blendMode = 3;
        motion->blendFrameCount = 8;
        if (!MOTI_IsAnimationComplete(motion))
            return;
        g_vehicleRiderGlobals.state = 50;
        motion->blendMode = 3;
        if (work->rideMode == 0) {
            int32_t side;
            MOTI_SetPendingAnimation(motion, 0xa004);
            if (g_vehicleRiderGlobals.mountSide)
                motion->motionFlags &= ~0x80U;
            for (side = 2; side <= 3; ++side) {
                const int32_t yaw = CHAR_GetLocalYaw(character);
                VEHI_PlaceFootTarget(character, side, 0, yaw, lateral, work->pitch + height, -work->modelNode15Position.z + forward);
            }
            MOTI_SetPlaybackRate(motion, 1.0f);
        } else if (work->rideMode == 1) {
            MOTI_SetPendingAnimation(motion, 0xa002);
            if (g_vehicleRiderGlobals.mountSide) {
                int32_t yaw;
                motion->motionFlags &= ~0x80U;
                CHAR_SetLocalYaw(character, ((int16_t)(CHAR_GetLocalYaw(character))));
                yaw = CHAR_GetLocalYaw(character);
                VEHI_PlaceFootTarget(character, 3, 1, yaw, lateral, height, forward);
            } else {
                int32_t nextYaw;
                const int32_t yaw = CHAR_GetLocalYaw(character);
                CHAR_SetLocalYaw(character, ((int16_t)(((uint32_t)(yaw)) + 0x4000U)));
                nextYaw = CHAR_GetLocalYaw(character);
                VEHI_PlaceFootTarget(character, 2, 1, nextYaw, lateral, height, forward);
            }
            MOTI_SetCameraPresetMetric(motion, 8.0f);
            g_vehicleRiderGlobals.playbackRate = 0.0f;
            MOTI_SetPlaybackRate(motion, 1.0f);
        }
        CHAR_SetLocalYaw(character, CHAR_GetLocalYaw(g_vehicleRiderGlobals.vehicle));
        g_vehicleRiderGlobals.yaw = CHAR_GetLocalYaw(g_vehicleRiderGlobals.vehicle);
        g_vehicleRiderGlobals.dismountFrame = 0.0f;
        break;
    case 50:
        if (work->rideMode == 0) {
            int32_t side;
            motion->blendMode = 3;
            for (side = 2; side <= 3; ++side) {
                const int32_t yaw = CHAR_GetLocalYaw(character);
                VEHI_PlaceFootTarget(character, side, 0, yaw, lateral, work->pitch + height, -work->modelNode15Position.z + forward);
            }
            if (MOTI_IsAnimationComplete(motion)) {
                g_vehicleRiderGlobals.state = 60;
                motion->blendFrameCount = 8;
                motion->blendMode = 0;
                if (g_vehicleRiderGlobals.mountSide)
                    motion->motionFlags &= ~0x80U;
            }
        } else {
            int32_t side;
            int32_t yaw;
            int32_t phase;
            float frame;
            g_vehicleRiderGlobals.state = 60;
            side = g_vehicleRiderGlobals.mountSide ? 3 : 2;
            yaw = CHAR_GetLocalYaw(character);
            VEHI_PlaceFootTarget(character, side, 1, yaw, lateral, height, forward);
            motion->blendMode = 3;
            motion->blendFrameCount = 8;
            if (g_vehicleRiderGlobals.mountSide)
                motion->motionFlags &= ~0x80U;
            g_vehicleRiderGlobals.playbackRate = 0.0f;
            MOTI_SetPlaybackRate(motion, 0.0f);
            phase = VEHI_GetPedalPhase(g_vehicleRiderGlobals.model);
            MOTI_SetCameraPresetMetric(motion, phase >= 0 && phase < 0x8000 ? 8.0f : 25.0f);
            frame = MOTI_GetCameraPresetMetric(motion);
            VEHI_SetPedalPhase(g_vehicleRiderGlobals.model, (int32_t)((frame / motion->primaryEndFrame) * 65536.0f));
        }
        break;
    case 60: {
        if (VEHI_BuildRig(g_vehicleRiderGlobals.model, &vehiclePosition, &rotation, offset, 0.0f)) {
            MOTM_SetParentTarget(character, 17, VEHI_GetAnkleTarget(0));
            MOTM_SetParentTarget(character, 11, VEHI_GetAnkleTarget(1));
        }
        if (input->pressedPriority & 0x200U) {
            VEHI_ReleaseRider(character, g_vehicleRiderGlobals.vehicle, work);
            g_vehicleRiderGlobals.state = 65;
        }
        break;
    }
    case 65: {
        uint16_t animation;
        g_vehicleRiderGlobals.state = 70;
        g_bCameraVehicleFlag = 0;
        g_vehicleStayMountedOnStop = 0;
        g_vehicleMountAnimationActive = 0;
        MOTI_SetPlaybackRate(motion, 1.5f);
        motion->blendMode = 1;

        if (work->rideMode == 0) {
            const uint32_t turn = g_vehicleRiderGlobals.mountSide ? 0x4000U : 0xffffc000U;
            const int32_t yaw = CHAR_GetLocalYaw(character);
            CHAR_SetLocalYaw(character, ((int16_t)(((uint32_t)(yaw)) + turn)));
            animation = 0xa016;
        } else {
            animation = 0xa00d;
        }
        MOTI_SetPendingAnimation(motion, animation);
        if (g_vehicleRiderGlobals.mountSide)
            motion->motionFlags |= 0x80U;
        g_vehicleRiderGlobals.dismountFrame = 0.0f;
        break;
    }
    case 70: {
        const float frame = MOTI_GetCameraPresetMetric(motion);
        if (work->rideMode == 0) {
            if (frame > 100.0f && 15.0f > g_vehicleRiderGlobals.dismountFrame) {
                g_vehicleRiderGlobals.dismountFrame += 0.375f;
                VEHI_ApplyModelPitch(g_vehicleRiderGlobals.vehicle, work, g_vehicleRiderGlobals.dismountFrame);
            }
            mhndApplyCharaHandPose(character, 0, 3, 16);
            mhndApplyCharaHandPose(character, 1, 3, 16);
        } else if (work->rideMode == 1) {
            g_vehicleRiderGlobals.dismountFrame += 1.0f;
            VEHI_UpdateMountPitch(g_vehicleRiderGlobals.vehicle, 0, g_vehicleRiderGlobals.dismountFrame);
            if (frame == 103.5f) {
                mhndApplyCharaHandPose(character, 0, 10, 10);
            } else if (frame == 132.0f) {
                mhndApplyCharaHandPose(character, 0, 3, 16);
                mhndApplyCharaHandPose(character, 1, 3, 16);
            }
        }
        if (!MOTI_IsAnimationComplete(motion))
            break;
        g_vehicleRiderGlobals.state = 80;
        SHEN_ATTR(fallthrough);
    }
    case 80:
        CAME_SetLookAtEnabled(1);
        work->riderEngaged = 0;
        g_vehicleRiderGlobals.savedCameraState = 0;
        MOTI_SetPendingAnimation(motion, 89);
        if (work->rideMode == 1) {
            uint32_t turn;
            int32_t yaw;
            const bool mirrored = g_vehicleRiderGlobals.mountSide != 0;
            if (mirrored)
                motion->motionFlags &= ~0x80U;
            turn = mirrored ? 0x4000U : 0xffffc000U;
            yaw = CHAR_GetLocalYaw(character);
            CHAR_SetLocalYaw(character, ((int16_t)(((uint32_t)(yaw)) + turn)));
        }
        ccowEnableCharaFlags(character, 7);
        navSetControlMode(((int8_t)(g_vehicleRiderGlobals.savedControlMode)));
        CAME_SetAnalogInputEnabled(1);
        UI_ICONSetSystemMenuInputEnabled(1);
        CAME_SetFollowFacingMode(0);
        break;
    }
    motion->blendFrameCount = 5;

}
}

void VEHI_DriveBicycle(Character *character, MotionInformationPrefix *motion, BicycleWork *work, InputSlot *input) {
    float frame;
    float speed;
    Vector3 position;
    float collisionFraction;
    int32_t collisionYaw;
    float lean;
    int32_t pedal;
    Matrix4x4 matrix;
    Vector3i rotation;
    uint16_t current;
    Vector3 vehiclePosition;
    bool restarting = false;
    const uint16_t animation = MOTI_GetCurrentAnimationId(motion);
    if (animation != 0xa002 && animation != 0xa003)
        MOTI_SetPendingAnimation(motion, 0xa002);
    {
    if (input->held & 0x4000U) {
        if (g_vehicleRiderGlobals.playbackRateStep > -0.003703703f)
            g_vehicleRiderGlobals.playbackRateStep -= 0.00012995448f;
    } else if (input->held & 0x8000U) {
        if (0.003703703f > g_vehicleRiderGlobals.playbackRateStep)
            g_vehicleRiderGlobals.playbackRateStep += 0.00012995448f;
    } else if (g_vehicleRiderGlobals.playbackRateStep != 0.0f) {
        g_vehicleRiderGlobals.playbackRateStep *= 0.95f;
        {
        if (6.497724e-05f > g_vehicleRiderGlobals.playbackRateStep && g_vehicleRiderGlobals.playbackRateStep > -6.497724e-05f)
            g_vehicleRiderGlobals.playbackRateStep = 0.0f;
    
}
}
    motion->blendFrameCount = 8;
    frame = MOTI_GetCameraPresetMetric(motion);
    if (!(motion->motionFlags & 0x10000U))
        motion->blendMode = 1;
    if (g_vehicleRiderGlobals.playbackRate > 1.0526315f) {
        if (animation == 0xa002 && !(motion->motionFlags & 0x10000U) && !(15.0f > frame) && 20.0f > frame) {
            MOTI_SetPendingAnimation(motion, 0xa003);
            motion->startFrame = frame;
            motion->blendMode = 3;
        }
    } else if (animation == 0xa003 && !(motion->motionFlags & 0x10000U) && !(25.0f > frame) && 30.0f > frame) {
        MOTI_SetPendingAnimation(motion, 0xa002);
        motion->startFrame = frame;
        motion->blendMode = 3;
    }
    if (0.037037034f > g_vehicleRiderGlobals.targetPlaybackRate && (input->held & 0x2000U) == 0x2000U) {
        g_bicycleControlFlags[0] = 1;
        g_vehicleRiderGlobals.state = 0;
    }
    if (!g_bicycleControlFlags[0]) {
        if (0.037037034f > g_vehicleRiderGlobals.targetPlaybackRate && (input->pressedPriority & 0x200U)) {
            VEHI_ReleaseRider(character, g_vehicleRiderGlobals.vehicle, work);
            return;
        }
        if (!g_bicycleControlFlags[0] && (input->held & 0x40U)) {
            if (g_bicycleControlFlags[8] && !(g_vehicleRiderGlobals.targetPlaybackRate > 0.05555555f)) {
                shenExecuteAICACommand(0x207ab, 0, 0);
                g_bicycleControlFlags[8] = 0;
            }
            if (animation == 0xa003) {
                if (!(motion->motionFlags & 0x10000U) && !(15.0f > frame) && 20.0f > frame) {
                    MOTI_SetPendingAnimation(motion, 0xa002);
                    motion->startFrame = frame;
                    motion->blendMode = 3;
                }
            } else if (!(motion->motionFlags & 0x10000U)) {
                g_vehicleRiderGlobals.targetPlaybackRate *= 0.95f;
                g_vehicleRiderGlobals.playbackRate *= 0.79999995f;
            }
        }
    }
    if (g_bicycleControlFlags[3] && ((int8_t)(g_bicycleControlFlags[2])) > 0) {
        MOTM_SetWorldTarget(character, 17, VEHI_GetAnkleTarget(0));
        MOTM_SetWorldTarget(character, 11, VEHI_GetAnkleTarget(1));
        --g_bicycleControlFlags[2];
        if (((int8_t)(g_bicycleControlFlags[2])) > 1) {
            const int32_t side = g_vehicleRiderGlobals.mountSide ? 3 : 2;
            const int32_t remaining = ((int8_t)(g_bicycleControlFlags[2]));
            const int32_t yaw = CHAR_GetLocalYaw(character);
            VEHI_ApplyLegPose(character, side, 1, yaw, remaining);
            return;
        }
        if (((int8_t)(g_bicycleControlFlags[2])) == 1) {
            const int32_t phase = VEHI_GetPedalPhase(g_vehicleRiderGlobals.model);
            motion->startFrame = phase >= 0 && phase < 0x8000 ? 8.0f : 25.0f;
            return;
        }
        g_vehicleRiderGlobals.playbackRate = 0.5894736f;
        restarting = true;
        g_bicycleControlFlags[1] = 5;
        g_bicycleControlFlags[4] = 0;
    }
    if (!g_bicycleControlFlags[0] && (input->held & 2U) && !(((int8_t)(g_bicycleControlFlags[7])) > 0)) {
        shenExecuteAICACommand(0x305a9, 0, 0);
        g_bicycleControlFlags[7] = 50;
    } else if (((int8_t)(g_bicycleControlFlags[7])) > 0) {
        --g_bicycleControlFlags[7];
    }
    if (!g_bicycleControlFlags[0] && (input->held & 0x80U) && ((int8_t)(g_bicycleControlFlags[1])) < 2 && !restarting && g_bicycleControlFlags[10]) {
        g_bicycleControlFlags[8] = 1;
        if (!g_bicycleControlFlags[3]) {
            int32_t side;
            int32_t remaining;
            int32_t yaw;
            g_bicycleControlFlags[3] = 1;
            MOTM_SetWorldTarget(character, 17, VEHI_GetAnkleTarget(0));
            MOTM_SetWorldTarget(character, 11, VEHI_GetAnkleTarget(1));
            side = g_vehicleRiderGlobals.mountSide ? 3 : 2;
            remaining = ((int8_t)(g_bicycleControlFlags[2]));
            yaw = CHAR_GetLocalYaw(character);
            VEHI_ApplyLegPose(character, side, 1, yaw, remaining);
            --g_bicycleControlFlags[2];
            return;
        }
        ++g_bicycleControlFlags[1];
        if (0.2105263f > g_vehicleRiderGlobals.playbackRate)
            g_vehicleRiderGlobals.playbackRate = 0.2947368f;
        else
            g_vehicleRiderGlobals.playbackRate *= 1.0999999f;
    }
    if (!(input->held & 0x80U) && !restarting) {
        g_bicycleControlFlags[1] = 0;
        if (g_vehicleRiderGlobals.playbackRate != 0.0f) {
            const float nextFrame = MOTI_GetCameraPresetMetric(motion);
            g_vehicleRiderGlobals.playbackRate *= 0.98999995f;
            if (0.39999998f > g_vehicleRiderGlobals.playbackRate) {
                if ((nextFrame > 8.0f && 9.0f > nextFrame) || (nextFrame > 25.0f && 26.0f > nextFrame && animation != 0xa003)) {
                    MOTI_SetCameraPresetMetric(motion, nextFrame > 8.0f && 9.0f > nextFrame ? 8.0f : 25.0f);
                    g_vehicleRiderGlobals.playbackRate = 0.0f;
                    g_bicycleControlFlags[6] = 0;
                } else {
                    g_vehicleRiderGlobals.playbackRate = 0.39999998f;
                }
            }
        }
    }
    if (g_vehicleRiderGlobals.playbackRate > 0.0f) {
        const int32_t sound = ((int8_t)(g_bicycleControlFlags[6]));
        if (!sound && frame > 8.0f && 14.0f > frame) {
            shenExecuteAICACommand(0x7ab, 0, 0);
            g_bicycleControlFlags[6] = 1;
        } else if (sound == 1 && frame > 15.0f && 22.0f > frame) {
            g_bicycleControlFlags[6] = 0;
        } else if (!sound && frame > 26.0f && 32.0f > frame) {
            shenExecuteAICACommand(0x107ab, 0, 0);
            g_bicycleControlFlags[6] = 1;
        } else if (sound == 1 && frame > 0.0f && 5.0f > frame) {
            g_bicycleControlFlags[6] = 0;
        }
    }
    if (animation == 0xa002 || animation == 0xa003) {
        float target;
        if (g_vehicleRiderGlobals.playbackRate > 1.5789473f)
            g_vehicleRiderGlobals.playbackRate = 1.5789473f;
        target = g_vehicleRiderGlobals.playbackRate * 0.17129627f;
        if (target > g_vehicleRiderGlobals.targetPlaybackRate)
            g_vehicleRiderGlobals.targetPlaybackRate =
                SHEN_FMA(0.099999994f, target - g_vehicleRiderGlobals.targetPlaybackRate, g_vehicleRiderGlobals.targetPlaybackRate);
        MOTI_SetPlaybackRate(motion, g_vehicleRiderGlobals.playbackRate);
    }
    speed = g_vehicleRiderGlobals.targetPlaybackRate > 0.037037034f ? g_vehicleRiderGlobals.targetPlaybackRate : 0.0f;
    if (speed > 0.0f && !g_bicycleControlFlags[9]) {
        shenExecuteAICACommand(0x507ab, 0, 0);
        g_bicycleControlFlags[9] = 1;
    } else if (speed == 0.0f && g_bicycleControlFlags[9]) {
        shenExecuteAICACommand(0x607ab, 0, 0);
        g_bicycleControlFlags[9] = 0;
    }

    CHAR_GetLocalPosition(character, &position);
    {
int32_t yaw = g_vehicleRiderGlobals.yaw;
    g_vehicleRiderGlobals.groundPitch = ((int32_t)(VEHI_ComputeGroundPitch(&position, yaw, -0.7f, 0.29999998f)));
    {
int32_t travelYaw =
        ((int16_t)(((uint32_t)(ArcTan2Fixed(g_vehicleRiderGlobals.playbackRateStep, g_vehicleRiderGlobals.targetPlaybackRate))) + ((uint32_t)(yaw))));
    collisionFraction = 0.0f;

    if (speed != 0.0f) {
        Vector3 *object;
        float radius;
        float nearRadius;
        float sweep;
        float farAngle;
        float nearAngle;
        float weight;
        Vector3 origin;
        CHAR_GetLocalPosition(character, &origin);
        object = ((const Vector3 *)(GetFirstCollisionTransform()));
        radius = speed * 1.4f + 5.0f;
        nearRadius = speed * 1.4f + 4.0f;
        sweep = speed * 15.0f;
        farAngle = sweep + 125.0f;
        nearAngle = 55.0f - sweep;
        weight = 14.0f - (0.29999998f - speed / 8.0f) * 5.0f;
        while (object) {
            const float dx = origin.x - object->x;
            const float dy = origin.y - object->y;
            const float dz = origin.z - object->z;
            const float squared = SHEN_FMA(dz, dz, SHEN_FMA(dx, dx, dy * dy));
            if (radius * radius > squared) {
                Vector3 relative;
                Vector3 side;
                const float distance = SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz));
                if (nearRadius > distance && !(motion->motionFlags & 0x10000U) && g_vehicleRiderGlobals.targetPlaybackRate > 0.39999998f) {
                    g_vehicleRiderGlobals.targetPlaybackRate *= 0.95f;
                    g_vehicleRiderGlobals.playbackRate *= 0.79999995f;
                }
    relative.x = object->x - origin.x;
    relative.y = 0.0f;
    relative.z = object->z - origin.z;
                Matrix4x4_Push(nullptr);
                UnitCurrentMatrix();
                Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(0U - ((uint32_t)(g_vehicleRiderGlobals.yaw)))));
                Matrix4x4_TransformPoint(&(relative), &(relative));
                Matrix4x4_Pop(1);
                {
const float degrees = ((float)(((int32_t)(ArcTan2Fixed(-relative.z, relative.x))))) / 182.04443f;
    side.x = 0.0f;
    side.y = 0.0f;
    side.z = 0.0f;
                Matrix4x4_Push(nullptr);
                UnitCurrentMatrix();
                TranslateVector(object);
                Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(g_vehicleRiderGlobals.yaw)));
                side.x += 1.0f;
                Matrix4x4_TransformPoint(&(side), &(side));
                Matrix4x4_Pop(1);
                if (!(90.0f > degrees) && farAngle > degrees && !VEHI_ProbeRyoCollision(side.x, side.z, 1.0f)) {
                    const float numerator = ((sweep - degrees) + 125.0f) * 8192.0f / 45.0f;
                    const float turn = ((float)(((uint32_t)(TruncateToInt32(numerator))) & 0xffffU)) / (weight * distance);
                    yaw = ((int32_t)(((uint32_t)(yaw)) - ((uint32_t)(TruncateToInt32(turn)))));
                } else if (90.0f > degrees && degrees > nearAngle) {
                    const float numerator = ((sweep + degrees) + -55.0f) * 8192.0f / 45.0f;
                    const float turn = ((float)(((uint32_t)(TruncateToInt32(numerator))) & 0xffffU)) / (weight * distance);
                    yaw = ((int32_t)(((uint32_t)(yaw)) + ((uint32_t)(TruncateToInt32(turn)))));
                }
            
}
}
            object = ((const Vector3 *)(GetNextCollisionTransform()));
        }
        VEHI_ProbeMovementAhead(&position, travelYaw, &collisionFraction, &collisionYaw, -40.0f);
        {
int32_t degrees = TruncateToInt32(((float)(collisionYaw)) / 182.04443f);
        if (degrees < 0)
            degrees = ((int32_t)(0U - ((uint32_t)(degrees))));
        {
const int32_t distance = degrees < 30 ? 20 : degrees < 50 ? 18 : degrees < 60 ? 16 : 12;
        if (VEHI_ProbeMovementAhead(&position, travelYaw, &collisionFraction, &collisionYaw, -(((float)(distance)) * speed))) {
            float fractionScale;
            Vector3 next;
            float limit;
            float step;
            degrees = TruncateToInt32(((float)(collisionYaw)) / 182.04443f);
            if (degrees < 0)
                degrees = ((int32_t)(0U - ((uint32_t)(degrees))));
            {
const float forwardScale = degrees < 20 ? 2.6f : degrees < 40 ? 1.6999999f : degrees < 60 ? 1.4f : 1.1999999f;
            const float steerScale = degrees < 20 ? 2.5f : degrees < 40 ? 1.4f : degrees < 60 ? 1.1999999f : 1.0f;
            fractionScale = degrees < 40 ? 3.0f : degrees < 60 ? 3.5f : 4.0f;
            PushUnitMatrix();
            TranslateVector(&position);
            Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw)));
    next.x = 0.0f;
    next.y = 0.0f;
    next.z = -((speed * collisionFraction) * forwardScale);
            Matrix4x4_TransformPoint(&(next), &(next));
            Matrix4x4_Pop(1);
            limit = steerScale * 0.003703703f;
            step = 0.003703703f / (collisionFraction * fractionScale);
            if (collisionYaw >= 0 && 45.0f > collisionFraction) {
                if (limit > g_vehicleRiderGlobals.playbackRateStep)
                    g_vehicleRiderGlobals.playbackRateStep += step;
                if (!(limit > g_vehicleRiderGlobals.playbackRateStep))
                    g_vehicleRiderGlobals.playbackRateStep = limit;
                g_vehicleRiderGlobals.groundPitch = ((int32_t)(VEHI_ComputeGroundPitch(&position, yaw, -0.7f, 0.29999998f)));
                ArcTan2Fixed(g_vehicleRiderGlobals.playbackRateStep, g_vehicleRiderGlobals.targetPlaybackRate);
                if (0.19999999f > collisionFraction) {
                    yaw = ((int32_t)(((uint32_t)(yaw)) - (0x38e3U - ((uint32_t)(collisionYaw)))));
                    g_vehicleRiderGlobals.playbackRateStep = limit;
                }
            } else if (collisionYaw < 0 && 45.0f > collisionFraction) {
                if (g_vehicleRiderGlobals.playbackRateStep > -limit)
                    g_vehicleRiderGlobals.playbackRateStep -= step;
                if (!(g_vehicleRiderGlobals.playbackRateStep > -limit))
                    g_vehicleRiderGlobals.playbackRateStep = -limit;
                g_vehicleRiderGlobals.groundPitch = ((int32_t)(VEHI_ComputeGroundPitch(&position, yaw, -0.7f, 0.29999998f)));
                ArcTan2Fixed(g_vehicleRiderGlobals.playbackRateStep, g_vehicleRiderGlobals.targetPlaybackRate);
                if (0.19999999f > collisionFraction) {
                    yaw = ((int32_t)(((uint32_t)(yaw)) + (((uint32_t)(collisionYaw)) + 0x38e3U)));
                    g_vehicleRiderGlobals.playbackRateStep = -0.003703703f;
                }
            }
        
}
}
    
}

}
}
    {
const int32_t phase = TruncateToInt32(((speed * 16384.0f) / 0.50925916f) / 1.9f);
    lean = g_vehicleRiderGlobals.playbackRateStep * 2211840.2f;
    g_vehicleRiderGlobals.leanAngle = ((int32_t)(0U - ((uint32_t)(TruncateToInt32((lean * SinFixed(phase)) * 0.79999995f)))));
    {
const int32_t pitch = ((int32_t)(0U - ((uint32_t)(TruncateToInt32((lean * CosFixed(phase)) * 0.667f)))));
    pedal = TruncateToInt32((MOTI_GetCameraPresetMetric(motion) / 34.0f) * 65536.0f);
    VEHI_ApplyRigTargets(((int32_t)(0U - ((uint32_t)(g_vehicleRiderGlobals.groundPitch)))), yaw, g_vehicleRiderGlobals.leanAngle, pitch, pedal, speed);
    if (g_vehicleRiderGlobals.targetPlaybackRate > 0.037037034f || 0.0f > g_vehicleRiderGlobals.targetPlaybackRate) {
        float magnitude;
        g_vehicleStayMountedOnStop = 1;

        if (0.0f > g_vehicleRiderGlobals.targetPlaybackRate) {
            magnitude = -g_vehicleRiderGlobals.targetPlaybackRate;
        } else {
            magnitude = g_vehicleRiderGlobals.targetPlaybackRate;
            g_vehicleRiderGlobals.mountSide = 0;
            g_vehicleRiderGlobals.mountSideLocked = 0;
            g_bicycleControlFlags[4] = 1;
        }
        PushUnitMatrix();
        TranslateVector(&position);
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw)));
        {
Vector3 next = {0};
    next.x = (g_vehicleRiderGlobals.playbackRateStep / 0.11111108f) * magnitude;
    next.y = 0.0f;
    next.z = -g_vehicleRiderGlobals.targetPlaybackRate;
        Matrix4x4_TransformPoint(&(next), &(next));
        Matrix4x4_Pop(1);
        if (VEHI_ProbeCollision(nullptr, position.x, position.z, next.x, next.z)) {
            next.y = MapProbe_UpdateIntersectionStateAtPoint(&next);
            CHAR_SetLocalPosition(character, &next);
            if (0.0f > g_vehicleRiderGlobals.targetPlaybackRate) {
                g_vehicleRiderGlobals.targetPlaybackRate = 0.0f;
                g_vehicleRiderGlobals.yaw = ((int32_t)(ArcTan2Fixed(next.x - position.x, next.z - position.z)));
            } else {
                g_vehicleRiderGlobals.yaw = ((int32_t)(ArcTan2Fixed(position.x - next.x, position.z - next.z)));
            }
        } else if (g_vehicleRiderGlobals.targetPlaybackRate > 0.0f && (collisionYaw > 0xaaa || collisionYaw < -0xaaa)) {
            g_vehicleRiderGlobals.yaw = ((int32_t)(ArcTan2Fixed(position.x - next.x, position.z - next.z)));
            Matrix4x4_Push(nullptr);
            UnitCurrentMatrix();
            TranslateVector(&position);
            Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw)));
    next.x = -g_vehicleRiderGlobals.playbackRateStep;
    next.y = 0.0f;
    next.z = -g_vehicleRiderGlobals.targetPlaybackRate;
            Matrix4x4_TransformPoint(&(next), &(next));
            Matrix4x4_Pop(1);
            if (VEHI_ProbeCollision(nullptr, position.x, position.z, next.x, next.z)) {
                next.y = MapProbe_UpdateIntersectionStateAtPoint(&next);
                CHAR_SetLocalPosition(character, &next);
            }
        }
    
}
} else {
        if (g_vehicleRiderGlobals.playbackRate == 0.0f) {
            g_bicycleControlFlags[2] = 18;
            g_bicycleControlFlags[3] = 0;
        }
        if (g_vehicleStayMountedOnStop == 1) {
            g_vehicleStayMountedOnStop = 0;
        } else {
            if (!g_vehicleRiderGlobals.mountSideLocked) {
                Vector3 side;
                CHAR_GetLocalPosition(character, &side);
                PushUnitMatrix();
                TranslateVector(&side);
                Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(g_vehicleRiderGlobals.yaw)));
    side.x = -0.79999995f;
    side.y = 0.0f;
    side.z = 0.0f;
                Matrix4x4_TransformPoint(&(side), &(side));
                Matrix4x4_Pop(1);
                g_vehicleRiderGlobals.mountSide = VEHI_ProbeRyoCollision(side.x, side.z, 0.79999995f) ? 1 : 0;
            }
            if (g_bicycleControlFlags[4]) {
                const int32_t side = g_vehicleRiderGlobals.mountSide ? 3 : 2;
                const int32_t currentYaw = CHAR_GetLocalYaw(character);
                g_bicycleControlFlags[10] = ((int8_t)(VEHI_PlaceFootTarget(character, side, 1, currentYaw, 0.29999998f, 0.099999994f, -0.099999994f))) ? 1 : 0;
            }
        }
    }
    if (g_vehicleRiderGlobals.targetPlaybackRate != 0.0f) {
        const float sine = SinFixed(g_vehicleRiderGlobals.groundPitch);
        g_vehicleRiderGlobals.targetPlaybackRate = SHEN_FMA(0.01f, sine, g_vehicleRiderGlobals.targetPlaybackRate);
    }
    g_vehicleRiderGlobals.targetPlaybackRate *= 0.99899995f;
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(g_vehicleRiderGlobals.yaw)));
    Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(g_vehicleRiderGlobals.leanAngle)));
    Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(g_vehicleRiderGlobals.groundPitch)));

    GetMatrix(&matrix);
    Matrix4x4_Pop(1);

    Matrix4x4_ExtractEulerAngles(&matrix, &rotation);
    CHAR_SetLocalRotation(character, &rotation);
    CHAR_SetLocalRotation(g_vehicleRiderGlobals.vehicle, &rotation);
    CHAR_GetLocalPosition(character, &position);
    PushUnitMatrix();
    TranslateVector(&position);
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(g_vehicleRiderGlobals.yaw)));
    position.x = 0.0f;
    position.y = 0.0f;
    current = MOTI_GetCurrentAnimationId(motion);
    position.z = SHEN_FMA(current == 0xa002 ? 1.18f : 1.5f, g_vehicleRiderGlobals.targetPlaybackRate, -0.062343998f);

    Matrix4x4_TransformPoint(&(position), &(vehiclePosition));
    Matrix4x4_Pop(1);
    CHAR_SetLocalPosition(g_vehicleRiderGlobals.vehicle, &vehiclePosition);
    VEHI_SetHandlebarYaw(g_vehicleRiderGlobals.model, g_vehicleRiderGlobals.pedalPhase);
    VEHI_SetPedalPhase(g_vehicleRiderGlobals.model, g_vehicleRiderGlobals.handlebarYaw);
    VEHI_UpdateWheelPhase(g_vehicleRiderGlobals.model, 0.7f, g_vehicleRiderGlobals.rigOffset);

}

}

}

}

}
}

void VEHI_Drive(Character *character, MotionInformationPrefix *motion, BicycleWork *work, InputSlot *input) {
    float motionOffset;
    float steeringOffset;
    int32_t tier;
    float targetSteering;
    float delta;
    int32_t curveTier;
    float velocity;
    Vector3 position;
    int32_t yaw;
    float modelHeight;
    float lift;
    float liftRatio;
    Vector3 modelPosition;
    Vector3i rigRotation;
    float lean;
    int32_t phase;
    Vector3 offset;
    float collisionFraction;
    int32_t collisionYaw;
    Matrix4x4 matrix;
    Vector3i rotation;
    if (MOTI_GetCurrentAnimationId(motion) != 0xa004)
        MOTI_SetPendingAnimation(motion, 0xa004);
    work->pitch = 0.0f;
    motionOffset = work->motionOffset;
    steeringOffset = work->steeringOffset;
    tier = work->speedTier;
    {
uint8_t *const triggers = ((uint8_t *)(&input->triggers));
    uint8_t *coast = (uint8_t *)&g_vehicleCoastState;
    if ((input->pressedPriority & 0x400U) && !tier) {
        ++tier;
        (*coast) = steeringOffset / 4.0f > 4000.0f ? 1 : 0;
    } else if ((input->pressedPriority & 0x200U) && work->steeringVelocity == 0.0f) {
        VEHI_ReleaseRider(character, g_vehicleRiderGlobals.vehicle, work);
        return;
    }
    if (steeringOffset > 32767.0f)
        steeringOffset = 32767.0f;
    {
constexpr float epsilon = 6.497724e-05f;
    constexpr float steerLimit = 0.003703703f;
    if (input->held & 0x4000U) {
        if (motionOffset > -steerLimit)
            motionOffset -= epsilon;
        (*coast) = 0;
    } else if (input->held & 0x8000U) {
        if (steerLimit > motionOffset)
            motionOffset += epsilon;
        (*coast) = 0;
    } else if (motionOffset != 0.0f) {
        motionOffset *= 0.95f;
        if (epsilon > motionOffset && motionOffset > -epsilon)
            motionOffset = 0.0f;
    }

    if (!triggers[0]) {
        (*coast) = 0;
    } else if (tier || !(steeringOffset / 4.0f > 4500.0f)) {
        targetSteering = ((float)(triggers[0])) * 128.0f;
    }
    if (2666.6665f > targetSteering)
        targetSteering = 2399.9998f;
    delta = targetSteering - steeringOffset;
    curveTier = tier;
    if (0.0f > delta) {
        steeringOffset = SHEN_FMA(delta, g_vehicleSteeringCurve[curveTier + 12], steeringOffset);
    } else {
        const float sine = SinFixed((int32_t)(steeringOffset));
        steeringOffset = SHEN_FMA(0.01f, delta * sine, steeringOffset);
    }
    if (2666.6665f > steeringOffset)
        steeringOffset = 3999.9998f;
    velocity = tier > 0 ? (g_vehicleSteeringCurve[curveTier] * steeringOffset) / 32767.0f : work->steeringVelocity;
    if (triggers[1] < 10) {
        triggers[1] = 0;
    } else {
        if (steeringOffset / 4.0f > 800.0f) {
            steeringOffset *= 0.97999996f;
        } else {
            work->steeringVelocity = 0.5f;
            velocity = 0.0f;
        }
        (*coast) = 0;
    }
    if (velocity > work->steeringVelocity) {
        if (velocity > g_vehicleSteeringCurve[curveTier + 6] && tier < 5 && tier)
            ++tier;
    } else if (tier > 0) {
        if (!(velocity > g_vehicleSteeringCurve[tier + 5]))
            --tier;
    } else {
        velocity *= 0.99899995f;
    }
    if (!(velocity > 0.0f)) {
        velocity = 0.0f;
        g_vehicleCoastSpeed = 0.0f;
        (*coast) = 0;
    }
    work->steeringVelocity = velocity;
    if (tier > 0 && tier != work->speedTier)
        steeringOffset = (work->steeringVelocity * 32767.0f) / g_vehicleSteeringCurve[tier];

    CHAR_GetLocalPosition(character, &position);
    yaw = g_vehicleRiderGlobals.yaw;
    if (!(*coast) && g_vehicleCoastSpeed > 0.0f) {
        g_vehicleCoastSpeed -= 2.0f;
        if (0.0f > g_vehicleCoastSpeed)
            g_vehicleCoastSpeed = 0.0f;
    }
    if (((int8_t)((*coast))) == 1) {
        float throttle;
        float sine;
        g_vehicleCoastSpeed += 3.0f;
        throttle = ((float)(triggers[0])) * 128.0f;
        sine = SinFixed((int32_t)(steeringOffset));
        steeringOffset = SHEN_FMA(0.049999997f, throttle * sine, steeringOffset);
        if (g_vehicleCoastSpeed > 80.0f) {
            g_vehicleCoastSpeed = 30.0f;
            (*coast) = 0;
        }
    }

    lift = VEHI_ApplyModelLift(g_vehicleRiderGlobals.vehicle, &modelHeight, g_vehicleCoastSpeed);
    liftRatio = lift / 30.0f;
    PushUnitMatrix();
    TranslateVector(&position);
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw)));
    modelPosition.x = 0.0f;
    modelPosition.y = 0.0f;
    modelPosition.z = -work->modelNode15Position.z - liftRatio * 0.39999998f;
    Matrix4x4_TransformPoint(&(modelPosition), &(modelPosition));
    Matrix4x4_Pop(1);
    CHAR_SetLocalPosition(g_vehicleRiderGlobals.vehicle, &modelPosition);
    CHAR_SetLocalHeight(g_vehicleRiderGlobals.vehicle, 0.0f);

    rigRotation.x = ((int32_t)(VEHI_ComputeGroundPitch(&position, yaw, -0.7f, 0.29999998f)));
    rigRotation.y = yaw;
    lean = motionOffset * 2211840.2f;
    phase = (int32_t)((velocity * 16384.0f) / 1.6666664f);
    rigRotation.z = ((int32_t)(0U - ((uint32_t)((int32_t)((lean * SinFixed(phase)) * 0.79999995f)))));
    {
const int32_t handlebar = ((int32_t)(0U - ((uint32_t)((int32_t)((lean * CosFixed(phase)) * 0.667f)))));
    VEHI_SetHandlebarYaw(g_vehicleRiderGlobals.model, handlebar);
    VEHI_UpdateWheelPhase(g_vehicleRiderGlobals.model, 0.5f, (velocity * 3.0f) / 1.5f);

    offset.x = 0.0f;
    offset.z = SHEN_FMA(0.29999998f, liftRatio, -velocity / 1.5f) + -0.08f;
    {
constexpr float offsetScale = 0.22999999f;
    if (3.0f > g_vehicleCoastSpeed || g_vehicleCoastSpeed > 27.0f) {
        offset.y = -(liftRatio * offsetScale);
    } else if (((int8_t)((*coast))) == 1) {
        const float correction = g_vehicleCoastSpeed > 24.0f ? -3.0f : -6.0f;
        offset.y = -(((lift + correction) / 30.0f) * offsetScale);
    } else {
        offset.y = -(((lift + 3.0f) / 30.0f) * offsetScale);
    }
    if (VEHI_BuildRig(g_vehicleRiderGlobals.model, &position, &rigRotation, offset, 0.0f)) {
        Vector3 *target = VEHI_GetAnkleTarget(0);
        target->y += work->pitch + -0.06f;
        MOTM_SetParentTarget(character, 17, target);
        target = VEHI_GetAnkleTarget(1);
        target->y += work->pitch + -0.06f;
        MOTM_SetParentTarget(character, 11, target);
    }
    {
const int32_t travelYaw = ((int16_t)(((uint32_t)(ArcTan2Fixed(motionOffset, velocity))) + ((uint32_t)(yaw))));

    if (velocity != 0.0f && VEHI_ProbeMovementAhead(&position, travelYaw, &collisionFraction, &collisionYaw, -velocity)) {
        Vector3 next;
        PushUnitMatrix();
        TranslateVector(&position);
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw)));
    next.x = 0.0f;
    next.y = 0.0f;
    next.z = -((velocity * collisionFraction) * 0.7f);
        Matrix4x4_TransformPoint(&(next), &(next));
        Matrix4x4_Pop(1);
        if ((collisionYaw > 0xaaa || (input->held & 0xa000U) == 0x8000U) &&
            VEHI_ProbeForwardCollision(((int16_t)(((uint32_t)(yaw)) + 0x4000U)), next.x, next.z, 1.0f)) {
            if (45.0f > collisionFraction) {
                const int32_t turn = ((int32_t)(0x4000U - ((uint32_t)(collisionYaw))));
                if (collisionFraction > 1.0f) {
                    yaw = ((int32_t)(((uint32_t)(yaw)) - ((uint32_t)((int32_t)(((float)(turn)) / collisionFraction)))));
                    if (steerLimit > motionOffset)
                        motionOffset += steerLimit / collisionFraction;
                } else {
                    yaw = ((int32_t)(((uint32_t)(yaw)) - ((uint32_t)(turn))));
                    motionOffset = steerLimit;
                }
            }
        } else if ((collisionYaw < -0xaaa || (input->held & 0x6000U) == 0x4000U) &&
            VEHI_ProbeForwardCollision(((int16_t)(((uint32_t)(yaw)) - 0x4000U)), next.x, next.z, 1.0f)) {
            if (45.0f > collisionFraction) {
                const int32_t turn = ((int32_t)(((uint32_t)(collisionYaw)) + 0x4000U));
                if (collisionFraction > 1.0f) {
                    yaw = ((int32_t)(((uint32_t)(yaw)) + ((uint32_t)((int32_t)(((float)(turn)) / collisionFraction)))));
                    if (motionOffset > -steerLimit)
                        motionOffset -= steerLimit / collisionFraction;
                } else {
                    yaw = ((int32_t)(((uint32_t)(yaw)) + ((uint32_t)(turn))));
                    motionOffset = -steerLimit;
                }
            }
        } else if (3.0f > velocity * collisionFraction) {
            const int32_t rightYaw = ((int16_t)(((uint32_t)(yaw)) + 0x4000U));
            const int32_t right = VEHI_ProbeForwardCollision(rightYaw, next.x, next.z, 5.0f);
            const int32_t leftYaw = ((int16_t)(((uint32_t)(yaw)) - 0x4000U));
            const int32_t left = VEHI_ProbeForwardCollision(leftYaw, next.x, next.z, 5.0f);
            if ((right && left) || (!right && !left)) {
                const float scale = SHEN_SQRT((velocity * collisionFraction) / 3.0f);
                velocity *= scale;
                steeringOffset *= scale;
            } else if (right) {
                if (VEHI_ProbeForwardCollision(rightYaw, position.x, position.z, 1.0f)) {
                    yaw = ((int32_t)(((uint32_t)(yaw)) - ((uint32_t)((int32_t)(16384.0f / collisionFraction)))));
                    if (steerLimit > motionOffset)
                        motionOffset += steerLimit / collisionFraction;
                }
            } else if (VEHI_ProbeForwardCollision(leftYaw, position.x, position.z, 1.0f)) {
                yaw = ((int32_t)(((uint32_t)(yaw)) + ((uint32_t)((int32_t)(16384.0f / collisionFraction)))));
                if (motionOffset > -steerLimit)
                    motionOffset -= steerLimit / collisionFraction;
            }
        }
    }
    if (velocity != 0.0f) {
        Vector3 next;
        float forward;
        float height;
        g_vehicleStayMountedOnStop = 1;
        if (0.0f > velocity)
            velocity = -velocity;
        PushUnitMatrix();
        TranslateVector(&position);
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw)));
    next.x = (motionOffset / 0.11111108f) * velocity;
    next.y = 0.0f;
    next.z = -work->steeringVelocity / 1.5f;
        Matrix4x4_TransformPoint(&(next), &(next));
        Matrix4x4_Pop(1);
        if (VEHI_ProbeCollision(nullptr, position.x, position.z, next.x, next.z)) {
            CHAR_SetLocalPosition(character, &next);
            if (0.0f > work->steeringVelocity) {
                work->steeringVelocity = 0.0f;
                g_vehicleRiderGlobals.yaw = ((int32_t)(ArcTan2Fixed(next.x - position.x, next.z - position.z)));
            } else {
                g_vehicleRiderGlobals.yaw = ((int32_t)(ArcTan2Fixed(position.x - next.x, position.z - next.z)));
            }
        } else if (work->steeringVelocity > 0.0f && (collisionYaw > 0xaaa || collisionYaw < -0xaaa)) {
            g_vehicleRiderGlobals.yaw = ((int32_t)(ArcTan2Fixed(position.x - next.x, position.z - next.z)));
            PushUnitMatrix();
            TranslateVector(&position);
            Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw)));
    next.x = -motionOffset;
    next.y = 0.0f;
    next.z = -work->steeringVelocity / 1.5f;
            Matrix4x4_preTranslate(0.0f, 1.0f, 0.0f);
            Matrix4x4_TransformPoint(&(next), &(next));
            Matrix4x4_Pop(1);
            if (VEHI_ProbeCollision(nullptr, position.x, position.z, next.x, next.z)) {
                next.y = MapProbe_UpdateIntersectionStateAtPoint(&next) + modelHeight;
                CHAR_SetLocalPosition(character, &next);
            }
        }
        forward = liftRatio * 0.14999999f;
        height = liftRatio * 0.35f;
        VEHI_PlaceFootTarget(character, 2, 0, g_vehicleRiderGlobals.yaw, -work->modelNode22Position.x,
            ((work->modelNode22Position.y + work->pitch) + height) + 0.099999994f, (work->modelNode22Position.z - work->modelNode15Position.z) + forward);
        VEHI_PlaceFootTarget(character, 3, 0, g_vehicleRiderGlobals.yaw, work->modelNode17Position.x,
            ((work->modelNode17Position.y + work->pitch) + height) + 0.099999994f, (work->modelNode17Position.z - work->modelNode15Position.z) + forward);
    } else {
        int32_t side;
        g_vehicleStayMountedOnStop = 0;
        for (side = 2; side <= 3; ++side)
            VEHI_PlaceFootTarget(
                character, side, 1, g_vehicleRiderGlobals.yaw, 0.29999998f, work->pitch + 0.099999994f, -work->modelNode15Position.z + -0.099999994f);
    }
    work->motionOffset = motionOffset;
    work->steeringOffset = steeringOffset;
    work->speedTier = tier;
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(g_vehicleRiderGlobals.yaw)));
    Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(rigRotation.z)));
    Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(((uint32_t)(rigRotation.x)) + (((uint32_t)((int32_t)((lift * 3276.7998f) / 45.0f))) & 0xffffU))));

    GetMatrix(&matrix);
    Matrix4x4_Pop(1);

    Matrix4x4_ExtractEulerAngles(&matrix, &rotation);
    CHAR_SetLocalRotation(character, &rotation);
    CHAR_SetLocalHeight(character, liftRatio * 0.14999999f);
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(g_vehicleRiderGlobals.yaw)));
    Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(rigRotation.z)));
    Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(((uint32_t)(rigRotation.x)) + (((uint32_t)((int32_t)((lift * 8192.0f) / 45.0f))) & 0xffffU))));
    GetMatrix(&matrix);
    Matrix4x4_Pop(1);
    Matrix4x4_ExtractEulerAngles(&matrix, &rotation);
    CHAR_SetLocalRotation(g_vehicleRiderGlobals.vehicle, &rotation);

}

}

}

}

}
}

#endif

#endif
