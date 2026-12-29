#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#if defined(SHENMUE_S1_SHC)
#include "s1/task/conv_dc.h"
#endif
#include "s1/player_control_dc.h"
#include "s1/collision_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/task/fork_dc.h"
#include "s1/task/fbgg_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/motion_manager_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

#if defined(SHENMUE_S1_SHC)
void Vector3_Sum(Vector3 *output, const Vector3 *first, const Vector3 *second);
#else
static inline void Vector3_Sum(Vector3 *output, const Vector3 *first, const Vector3 *second) {
    output->x = first->x + second->x;
    output->y = first->y + second->y;
    output->z = first->z + second->z;
}
#endif

void Vector3_AddInPlace(Vector3 *value, const Vector3 *addend);
void Vector3_Difference(Vector3 *out, const Vector3 *first, const Vector3 *second);
float Vector3_Magnitude(const Vector3 *value);
float Vector3_ScaleToLength(Vector3 *out, const Vector3 *value, float length);

int32_t g_VF_camera_active = 0;
int32_t g_combatCameraAvailability = 0;
float CameraDistanceFromPlayer = kPlayerFollowInitialDistance;
float CameraHeightAbovePlayer = kPlayerFollowInitialHeight;
float g_followCameraCollisionDistance = 1000.0f;
float CameraHeightAbovePlayer_MAX = kPlayerFollowInitialHeight;
float CameraYAngle = kPlayerFollowInitialAngle;
int8_t g_playerFollowYawRecoveryFrames = 0;
int8_t g_playerFollowSkipYawReset;
int8_t g_cameraHeightClampEnabled;
int8_t g_cam1_intersect_status;
int8_t g_cameraHeightClampFrames;
int32_t g_numFramesActive;
float g_cameraDeltaTimeRampStep;
float g_CameraRetractionLimit;
float g_cameraHeightClampBlend;
float g_followCameraTargetBlendRate;
float g_CameraBlendProgress = 0.0f;
float g_CameraBlendSpeed;
int32_t playerFacingAngle;
int16_t g_playerFollowVehicleYaw;
int32_t g_cam_frm_counter;
uint8_t g_conversationCameraFollowOverride = 0;
int8_t g_conversationCameraControlState = 0;
int8_t g_followCameraInsideCam1 = 0;
int8_t g_followCameraCam1ExitAllowed;
int8_t g_followCameraOwnsPlayerInput;
Vector3 g_followCameraDesiredEye;
Vector3 g_CameraLookDirection;
Vector3 g_tmp_velocity_vec_0;
Vector3 g_tmp_velocity_vec;
Vector3 g_twoCharacterReplayEye;
Vector3 g_twoCharacterReplayTarget = SHEN_ZERO;

#if defined(SHENMUE_S1_SHC)
#define CAME_PlayerControlsCamera() ((uint8_t)ryoGetControlMode() == 2)
#else
#define CAME_PlayerControlsCamera() ((uint8_t)navGetCameraControlMode() == 2)
#endif

int32_t CAME_GetHeightClampEnabled() {
    return g_cameraHeightClampEnabled;
}

int32_t CAME_TraceFollowAuxiliary(CollisionQuery *query, int32_t *hitKind) {
    int32_t changed = 0;
    float nearest = query->shape.extended9.u1.result.fraction;
    const CollisionQuery *shape;
    for (shape = COLS_BeginAuxiliaryCollisionShape(); shape; shape = COLS_NextAuxiliaryCollisionShape()) {
        if (shape->mode == CQ_Parallelogram) {
            CollisionQuery local;
            if (CAME_GetHeightClampEnabled()) {
                COLS_TransformCharacterParallelogram(((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo, shape, &local);
                COLS_DispatchSweptQuery(&local, &query->shape.extended9);
            } else {
                COLS_DispatchSweptQuery(shape, &query->shape.extended9);
            }
            switch (query->shape.extended9.u1.result.flags.result) {
            case 2:
                query->shape.extended9.u1.result.fraction = 0.0f;
                *hitKind = 2;
                return 1;
            case 1:
                if (nearest > query->shape.extended9.u1.result.fraction) {
                    *hitKind = changed = 1;
                    nearest = query->shape.extended9.u1.result.fraction;
                }
                break;
            }
        }
    }
    return changed;
}

void CAME_CalculateFollowOffset(Vector3 *offset) {
    Vector2 angles;
    const float height = CameraHeightAbovePlayer - CameraYAngle;
    uint32_t angle;
    float radius = CameraDistanceFromPlayer * CameraDistanceFromPlayer;
    if (SHEN_FABS(height) < 1.1920929e-07f) {
        angle = 0;
    } else {
        angle = ArcTan2Fixed(height, CameraDistanceFromPlayer);
        radius = __builtin_fmaf(height, height, radius);
    }
    radius = __builtin_sqrtf(radius);
    if (SHEN_FABS(radius) < 1.1920929e-07f) {
        radius = 0.0f;
    } else {
        float scale = CalculateFixedTangent(0x1555U);
        scale /= CalculateFixedTangent(((uint32_t)(CAME_GetFieldOfView() / 2)));
        radius *= scale;
    }

    CalculateFixedSinCos(angle, &angles);
    offset->x = 0.0f;
    if (SHEN_FABS(radius) < 1.1920929e-07f) {
        offset->y = CameraYAngle;
        offset->z = 0.0f;
    } else {
        float y = CameraYAngle;
        y += radius * angles.x;
        offset->y = y;
        offset->z = radius * angles.y;
    }
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void CAME_NoOp_7(Character *first, Character *second) {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void CAME_NoOp_8() {
}
#endif

void CAME_SmoothFollowPoint(const Vector3 *desired, Vector3 *current, Vector3 *velocity, const Vector3 *acceleration) {
    float length;
    float projection;
    float previousSpeed;
    float speed;
    float absoluteLength;
    float absoluteSpeed;
    Vector3 step;
    const Vector3 *delta;
    step.x = (desired->x - current->x) * acceleration->x;
    step.y = (desired->y - current->y) * acceleration->y;
    step.z = (desired->z - current->z) * acceleration->z;
    length = __builtin_sqrtf(__builtin_fmaf(step.z, step.z, __builtin_fmaf(step.x, step.x, step.y * step.y)));
    if (__builtin_fabsf(length) < 1.1920929e-07f) {
        velocity->x = 0.0f;
        velocity->y = 0.0f;
        velocity->z = 0.0f;
        return;
    }
    projection = velocity->y * step.y;
    projection += step.x * velocity->x;
    projection = __builtin_fmaf(step.z, velocity->z, projection);
    previousSpeed = projection / length;
    if ((previousSpeed > 0.0f && !(length > 0.0f)) || (!(previousSpeed > 0.0f) && length > 0.0f))
        previousSpeed = 0.0f;
    speed = previousSpeed + kPlayerFollowStepIncrease;
    absoluteLength = length < 0.0f ? -length : length;
    absoluteSpeed = speed < 0.0f ? -kPlayerFollowStepIncrease - previousSpeed : speed;
    if (absoluteLength > absoluteSpeed) {
        const float scale = speed / length;
        step.x *= scale;
        step.y *= scale;
        step.z *= scale;
    }
    delta = &step;
    current->x += delta->x;
    current->y += delta->y;
    current->z += delta->z;
    *velocity = *delta;
}

void CAME_InitializePlayerFollow() {
    g_CameraOverrideActiveFlag = 0;
    CAME_FollowDistanceNullsub(-1.0f);
    CAME_FollowTargetNullsub(0);
    CAME_SetCombatCameraActive(0);
    CameraDistanceFromPlayer = kPlayerFollowInitialDistance;
    CameraHeightAbovePlayer = kPlayerFollowInitialHeight;
    CameraHeightAbovePlayer_MAX = kPlayerFollowInitialHeight;
    CameraYAngle = kPlayerFollowInitialAngle;
    g_bIsConversationCamInactive = 1;
    g_CameraCollisionEnabled = 1;
    g_numFramesActive = 0;
    g_cameraDeltaTimeRampStep = 0.0f;
    g_cam_frm_counter = 0;
    g_conversationCameraFollowOverride = 0;
    g_cam1_intersect_status = 0;
    g_cameraHeightClampEnabled = 0;
    g_cameraHeightClampBlend = 1.0f;
    g_cameraHeightClampFrames = 30;
    g_playerFollowVehicleYaw = 0;
}

void CAME_RestorePlayerFollow() {
    g_playerFollowYawRecoveryFrames = 30;
    g_playerFollowSkipYawReset = 1;
    playerFacingAngle = ((int32_t)(0U - ((uint32_t)(ReturnCurrentFixed16Angle()))));
}

void UpdateThirdPersonCamera() {
    Vector3 followEye;
    Vector3 position;
    Vector3 followTarget;
    Vector3 eye;
    Vector3 target;
    int32_t remaining;
    Character *ryo;
    g_CameraRetractionLimit = 0.0f;
    g_followCameraTargetBlendRate = 1.0f;
    g_CameraBlendProgress = 1.0f;
    g_CameraBlendSpeed = 1.0f;
    ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;

    if (!ryo)
        return;
    g_followCameraCollisionDistance = 1000.0f;
    if (!g_playerFollowSkipYawReset)
        CAME_UpdateFollowFacingYaw(ryo, 0);
    else
        g_playerFollowSkipYawReset = 0;

    CHAR_GetPosition(ryo, &position);
    CAME_UpdateCam1Region(&position);
    distanceFromRyoForCamera = 0.79999995f;
    CAME_SetRollAngle(0);
#if defined(SHENMUE_S1_SHC)
    convUpdateCharaSeqVisibility();
#else
    CONV_RestoreCharacterSimulation();
#endif
    if (!g_bIsConversationCamInactive) {
        if (g_conversationCameraControlState) {
            g_conversationCameraFollowOverride = 0;
            g_conversationCameraControlState = 0;

            CAME_ComputeThirdPersonPose(ryo, &eye, &target);
            CAME_SetEyePosition(&eye);
            CAME_SetTargetPosition(&target);
            for (remaining = 40; remaining; remaining -= 2) {
                ryoApplyCameraSmoothingAndCollisionTrans();
                ryoApplyCameraSmoothingAndCollisionTrans();
            }
            CAME_GetEyePosition(&eye);
            CAME_GetTargetPosition(&target);
            InterpolateVector3InPlace(&eye, &position, 0.2f);
            CAME_SetEyePosition(&eye);
            CAME_GetTargetPosition(&position);
            InterpolateVector3InPlace(&target, &position, 0.2f);
            CAME_SetTargetPosition(&target);
            CAME_SetFieldOfView(CAME_GetBaseFieldOfView());
        }
        g_bIsConversationCamInactive = 1;
    } else {
        ryoUpdateTurnMode(ryo);

        CAME_ComputeThirdPersonPose(ryo, &followEye, &followTarget);
        CAME_SetEyePosition(&followEye);
        CAME_SetTargetPosition(&followTarget);
        for (remaining = 40; remaining; remaining -= 2) {
            ryoApplyCameraSmoothingAndCollisionTrans();
            ryoApplyCameraSmoothingAndCollisionTrans();
        }
        CAME_SetFieldOfView(CAME_GetBaseFieldOfView());
    }
}

void ryoApplyCameraSmoothingAndCollisionTrans() {
    Vector3 desiredEye;
    Vector3 desiredTarget;
    Vector3 eye;
    Vector3 target;
    Vector3 direction;
    Vector3 position;
    float opacity;
    float blend;
    float distance;
    int32_t axis;
    Character *const ryo = ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo;
    if (!ryo)
        return;

    CHAR_GetPosition(ryo, &position);
    CAME_UpdateFollowFacingYaw(ryo, 1);
    MaxCameraDistanceOffset = __builtin_fmaf(0.1f, distanceFromRyoForCamera - MaxCameraDistanceOffset, MaxCameraDistanceOffset);
    MaxCameraDistanceOffset = MaxCameraDistanceOffset > 0.001f ? MaxCameraDistanceOffset : 0.001f;
    opacity = ryo->renderOpacity;
    if (1.0f > opacity) {
        opacity = __builtin_fmaf(0.09f, 1.0f - opacity, opacity);
        if (opacity > 0.98f)
            opacity = 1.0f;
        ryo->renderOpacity = opacity;
    }

    if ((ShouldRun() && CAME_PlayerControlsCamera()) || g_cam_frm_counter > 0)
        blend = CAME_UpdateFollowBlendRate();
    else
        blend = 0.07f;
    if (g_cam_frm_counter > 0)
        --g_cam_frm_counter;
    if (ShouldRun() && CAME_PlayerControlsCamera())
        CAME_SetFieldOfView(((int16_t)(((int32_t)(((float)(CAME_GetFieldOfView())) + ((float)(((int16_t)(CAME_GetBaseFieldOfView() - CAME_GetFieldOfView())))) * 0.075f)))));
    CameraHeightAbovePlayer = CameraHeightAbovePlayer_MAX;

    CAME_ComputeThirdPersonPose(ryo, &desiredEye, &desiredTarget);
    direction.x = desiredEye.x - desiredTarget.x;
    direction.y = desiredEye.y - desiredTarget.y;
    direction.z = desiredEye.z - desiredTarget.z;
    distance = Vector3_NormalizeInPlace(&direction);
    if (distance > CameraDistanceFromPlayer + MaxCameraDistanceOffset)
        distance = CameraDistanceFromPlayer + MaxCameraDistanceOffset;
    desiredEye.x = __builtin_fmaf(distance, direction.x, desiredTarget.x);
    desiredEye.y = __builtin_fmaf(distance, direction.y, desiredTarget.y);
    desiredEye.z = __builtin_fmaf(distance, direction.z, desiredTarget.z);
    if (g_CameraRetractionLimit != 0.0f)
        MaintainHorizontalDistance(&desiredEye, &position, g_CameraRetractionLimit);
    if (!CAME_IsAnalogPressureActive())
        MaintainHorizontalDistance(&desiredEye, &position, 0.37999997f);

    CAME_GetEyePosition(&eye);
    if (!GetVehicleCameraMode() && !CAME_IsCameraMoveActive() && g_CameraCollisionEnabled) {
        Vector3 movement;
        Vector3 side;
        Vector3 candidate;
        Vector3 alternate;
        Vector3 candidateTarget;
        uint8_t temporary[32];
        uint8_t mask[32];
        float scale;
        CopyAndClearCollisionMaskBit(temporary, MAPCTRL_GetCollisionMask(), 8);
        CopyAndClearCollisionMaskBit(mask, temporary, 9);
        if (ctrlCheckColi(&desiredEye, &eye, 0.15f, mask)) {
            Vector3_Difference(&movement, &desiredEye, &eye);
            scale = Vector3_NormalizeInPlace(&movement);
            movement.x *= scale * 0.5f;
            movement.y = 0.0f;
            movement.z *= scale * 0.5f;
            side.x = -movement.z;
            side.y = movement.y;
            side.z = movement.x;
            candidateTarget.y = desiredEye.y;
            Vector3_Sum(&candidate, &eye, &side);
            Vector3_AddInPlace(&candidate, &movement);
            if (!ctrlCheckColi(&desiredEye, &candidate, 0.15f, mask) && !ctrlCheckColi(&candidate, &eye, 0.15f, mask)) {
                candidateTarget.x = candidate.x;
                candidateTarget.z = candidate.z;
                InterpolateVector3InPlace(&desiredEye, &candidateTarget, 0.34999998f);
            } else {
                Vector3_Difference(&candidate, &eye, &side);
                Vector3_AddInPlace(&candidate, &movement);
                if (!ctrlCheckColi(&desiredEye, &candidate, 0.15f, mask) && !ctrlCheckColi(&candidate, &eye, 0.15f, mask)) {
                    candidateTarget.x = candidate.x;
                    candidateTarget.z = candidate.z;
                    InterpolateVector3InPlace(&desiredEye, &candidateTarget, 0.34999998f);
                } else {
                    Vector3_Sum(&candidate, &eye, &side);
                    Vector3_Sum(&alternate, &candidate, &movement);
                    Vector3_AddInPlace(&alternate, &movement);
                    if (!ctrlCheckColi(&desiredEye, &candidate, 0.15f, mask) && !ctrlCheckColi(&candidate, &alternate, 0.15f, mask) &&
                        !ctrlCheckColi(&alternate, &eye, 0.15f, mask)) {
                        candidateTarget.x = candidate.x;
                        candidateTarget.z = candidate.z;
                        InterpolateVector3InPlace(&desiredEye, &candidateTarget, 0.34999998f);
                    } else {
                        Vector3_Difference(&candidate, &eye, &side);
                        Vector3_Sum(&alternate, &candidate, &movement);
                        Vector3_AddInPlace(&alternate, &movement);
                        if (!ctrlCheckColi(&desiredEye, &candidate, 0.15f, mask) && !ctrlCheckColi(&candidate, &alternate, 0.15f, mask) &&
                            !ctrlCheckColi(&alternate, &eye, 0.15f, mask)) {
                            candidateTarget.x = candidate.x;
                            candidateTarget.z = candidate.z;
                            InterpolateVector3InPlace(&desiredEye, &candidateTarget, 0.34999998f);
                        }
                    }
                }
            }
        }
    }
    CAME_GetTargetPosition(&target);
    CAME_UpdateCam1Region(&position);
    blend *= g_CameraBlendProgress;
    if (g_playerFollowYawRecoveryFrames) {
        --g_playerFollowYawRecoveryFrames;
        if (g_playerFollowYawRecoveryFrames > 10)
            blend = (((float)(30 - g_playerFollowYawRecoveryFrames)) * blend) * 0.05f;
    } else {
        g_playerFollowSkipYawReset = 0;
    }
    blend *= 1.8f;
    if (g_cameraHeightClampEnabled) {
        register float planar;
        Vector3 acceleration;
        const int32_t frame = flmwGetVehicleAlphaSteps();
        if (g_cameraHeightClampFrames)
            --g_cameraHeightClampFrames;
        planar = ((((float)(30 - g_cameraHeightClampFrames)) / 30.0f) * g_cameraHeightClampBlend) * 0.5f;
        acceleration.x = planar;
        acceleration.y = blend;
        acceleration.z = planar;
        CAME_SmoothFollowPoint(&desiredEye, &eye, &g_tmp_velocity_vec_0, &acceleration);
        CAME_SmoothFollowPoint(&desiredTarget, &target, &g_tmp_velocity_vec, &acceleration);
        if (frame > 12)
            ryo->renderOpacity = ((float)(20 - frame)) * 0.125f;
    } else {
        Vector3 acceleration;
        Vector3 offset;
        float squaredDistance;
        if (GetVehicleCameraMode()) {
            const float vertical = blend * 3.0f;
            acceleration.x = 0.8f;
            acceleration.y = vertical > 1.0f ? vertical : 1.0f;
            eye.x = __builtin_fmaf(acceleration.x, desiredEye.x - eye.x, eye.x);
            eye.y = __builtin_fmaf(acceleration.y, desiredEye.y - eye.y, eye.y);
            eye.z = __builtin_fmaf(acceleration.x, desiredEye.z - eye.z, eye.z);
            target.x = __builtin_fmaf(acceleration.x, desiredTarget.x - target.x, target.x);
            target.y = __builtin_fmaf(acceleration.y, desiredTarget.y - target.y, target.y);
            target.z = __builtin_fmaf(acceleration.x, desiredTarget.z - target.z, target.z);
        } else {
            acceleration.z = blend;
            acceleration.y = blend;
            acceleration.x = blend;
            CAME_SmoothFollowPoint(&desiredEye, &eye, &g_tmp_velocity_vec_0, &acceleration);
            CAME_SmoothFollowPoint(&desiredTarget, &target, &g_tmp_velocity_vec, &acceleration);
        }
        offset.x = position.x - eye.x;
        offset.z = position.z - eye.z;
        squaredDistance = __builtin_fmaf(offset.x, offset.x, offset.z * offset.z);
        if (squaredDistance < 0.0324f) {
            if (squaredDistance < 0.016899998f) {
                opacity = 0.0f;
            } else {
                squaredDistance = __builtin_sqrtf(squaredDistance);
                opacity = (squaredDistance + -0.13f) * 20.0f;
            }
            ryo->renderOpacity = opacity;
        }
    }
    g_followCameraDesiredEye = desiredEye;
    g_CameraLookDirection = desiredTarget;
    CAME_SetEyePosition(&eye);
    CAME_SetTargetPosition(&target);
    g_CameraBlendProgress += g_CameraBlendSpeed;
    if (g_CameraBlendProgress > 1.0f)
        g_CameraBlendProgress = 1.0f;
    else if (0.0f > g_CameraBlendProgress)
        g_CameraBlendProgress = 0.0f;
    g_followCameraOwnsPlayerInput = ShouldRun() && CAME_PlayerControlsCamera();
    g_CameraOverrideActiveFlag = 0;
}

void CAME_ComputeThirdPersonPose(Character *character, Vector3 *eye, Vector3 *target) {
    Vector3 offset;
    Vector3 heading;
    Vector3 desired;
    CHAR_GetPosition(character, target);

    CAME_CalculateFollowOffset(&offset);
    if (GetVehicleCameraMode()) {
        Vector3 bone;
        MOTM_GetLocalNodePosition(character, 0, &bone);
        target->x = bone.x;
        target->z = bone.z;
    }
    RotateAroundYAndTransformWorldCoords(&offset, eye, target, playerFacingAngle);
    if (g_CameraCollisionEnabled && !GetVehicleCameraMode()) {
        uint32_t probeFlags[1];
        CameraCollisionProbe probe;
        Vector3 localEye;
        Vector3 localTarget;
        Vector3 direction;
        register float distance;
        COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));

        CHAR_WorldToLocalPoint(character, eye, &localEye);
        CHAR_WorldToLocalPoint(character, target, &localTarget);
        direction.x = localEye.x - localTarget.x;
        direction.y = 0.0f;
        direction.z = localEye.z - localTarget.z;

        if (direction.x * direction.x + direction.z * direction.z != 0.0f) {
            Vector3_NormalizeInPlace(&direction);

            probe.start = &localTarget;
            probe.direction = &direction;
            probe.radius = 0.16f;
            distance = CAME_TraceFollowCollision(&probe);
        } else {
            distance = CameraDistanceFromPlayer;
        }
        distance += 0.07f;
        if (distance > CameraDistanceFromPlayer)
            distance = CameraDistanceFromPlayer;
        if (distance > g_followCameraCollisionDistance) {
            float step = (distance - g_followCameraCollisionDistance) * 0.02f;
            if (step > 0.3f)
                step = 0.3f;
            distance = g_followCameraCollisionDistance + step;
        }
        g_followCameraCollisionDistance = distance;
        if (CameraDistanceFromPlayer > distance) {
            float retreat;
            localEye.x = __builtin_fmaf(distance, direction.x, localTarget.x);
            localEye.z = __builtin_fmaf(distance, direction.z, localTarget.z);
            retreat = CameraDistanceFromPlayer - distance;
            localTarget.x -= direction.x * retreat;
            localTarget.z -= direction.z * retreat;
            CHAR_LocalToWorldPoint(character, &localEye, eye);
            CHAR_LocalToWorldPoint(character, &localTarget, target);
        }
    }
    if (!GetVehicleCameraMode()) {
        CAME_CalculateFollowOffset(&offset);

        RotateAroundYAndTransformWorldCoords(&offset, &desired, target, ((int16_t)((int16_t)playerFacingAngle - 0x8000)));
        Vector3_Difference(&heading, &desired, target);
        heading.y = 0.0f;
        if (0.01f > heading.z * heading.z + heading.x * heading.x) {
            Vector3 *const zero = &desired;
            float *component = &zero->z;
            *component = 0.0f;
            *--component = 0.0f;
            *--component = 0.0f;
        } else {
            Vector3_ScaleToLength(&desired, &heading, MaxCameraDistanceOffset);
        }
        Vector3_AddInPlace(target, &desired);
    }
    target->y += CameraYAngle;
    if (g_cameraHeightClampEnabled) {
        g_followCameraTargetBlendRate = 0.0f;
    } else {
        Vector3 position;
        float gap;
        float lift;
        float maximum;
        float distance;
        CHAR_GetPosition(character, &position);
        distance = CalculatePlanarDistanceBetweenPoints(eye, &position);
        if (1.5f > distance) {
            g_followCameraTargetBlendRate += 0.1f;
            if (g_followCameraTargetBlendRate > 1.0f)
                g_followCameraTargetBlendRate = 1.0f;
        } else {
            g_followCameraTargetBlendRate -= 0.1f;
            if (0.0f > g_followCameraTargetBlendRate)
                g_followCameraTargetBlendRate = 0.0f;
        }
        gap = 1.5f - distance;
        lift = 0.6f > gap ? gap : 0.6f;
        maximum = (position.y - eye->y) + 1.95f;
        if (!(maximum > lift))
            lift = maximum;
        if (!(lift > 0.0f))
            lift = 0.0f;
        eye->y = __builtin_fmaf(1.01f, g_followCameraTargetBlendRate * lift, eye->y);
        target->y = __builtin_fmaf(0.4f, g_followCameraTargetBlendRate * lift, target->y);
        if (!(eye->y > position.y))
            eye->y = position.y;
        if (!(target->y > position.y))
            target->y = position.y;
        if (CheckIsPointIntersectWith(eye, nullptr, SHEN_NAME_VALUE(CAMERA_HEIGHT_BIAS_REGION))) {
            const float floor = MapProbe_UpdateIntersectionStateAtPoint(eye) + 0.4f;
            if (floor > eye->y)
                eye->y = floor;
        }
    }
}

void CAME_UpdateFollowFacingYaw(Character *character, int32_t smooth) {
    int16_t step;
    int32_t yaw;
    if (g_followCameraOwnsPlayerInput && ShouldRun() && CAME_PlayerControlsCamera()) {
        yaw = navGetCameraFacingYaw();
    } else {
        switch (GetPlayerAnimationState()) {
        case 4:
        case 10:
            yaw = MOTM_GetWorldYaw(character);
            break;
        default:
            if (GetVehicleCameraMode() == 1) {
                int16_t turn = ((int16_t)(((uint32_t)(FBGG_GetCameraFollowAngle())) * 16U));
                if (turn > 0x1000)
                    turn = 0x1000;
                else if (turn < -0x1000)
                    turn = -0x1000;
                g_playerFollowVehicleYaw += (turn - g_playerFollowVehicleYaw) / 6;
                yaw = GetVehicleCameraYaw() - g_playerFollowVehicleYaw;
            } else {
                yaw = charaGetWorldYaw(character);
            }
            break;
        }
    }
    if (smooth) {
        if (GetVehicleCameraMode()) {
            step = ((int16_t)(((int16_t)(((uint32_t)(yaw)) - playerFacingAngle)) / 6));
        } else {
            int16_t limit;
            if (g_playerFollowYawRecoveryFrames > 20)
                limit = 0;
            else if (g_playerFollowYawRecoveryFrames)
                limit = ((int16_t)(((int32_t)((((float)(20 - g_playerFollowYawRecoveryFrames)) / 20.0f) * 2048.0f))));
            else
                limit = 0x800;
            step = ((int16_t)(((uint32_t)(yaw)) - playerFacingAngle));
            if (step > limit)
                step = limit;
            else if (step < -limit)
                step = -limit;
        }
        playerFacingAngle = ((int32_t)(((uint32_t)(playerFacingAngle)) + ((uint32_t)(step))));
    } else {
        playerFacingAngle = ((int16_t)(yaw));
    }
}

int32_t CAME_GetFollowFacingYaw() {
    return playerFacingAngle;
}

void CAME_StartFollowBlendRamp(float rate, int32_t frames) {
    g_numFramesActive = frames;
    g_cameraDeltaTimeRampStep = (rate + -0.06999999284744263) / (float)frames;
}

float CAME_UpdateFollowBlendRate() {
    if (g_numFramesActive <= 0) {
        return 0.06999999284744263;
    }
    --g_numFramesActive;
    return g_cameraDeltaTimeRampStep * (float)g_numFramesActive + 0.06999999284744263;
}

#if SHENMUE_IS_S1
void CAME_NoOp_2(float value) {
}
#endif

float CAME_TraceFollowCollision(const CameraCollisionProbe *probe) {
    float radius;
    int32_t hitKind;
    CollisionQuery query;
    float fraction;
    float distance;
    const Vector3 *start;
    const Vector3 *const direction = probe->direction;
    radius = probe->radius;
    hitKind = 0;
    start = probe->start;

    if (radius > 0.0f) {
        query.shape.extended10.u.type = CQ_Unknown10;
        query.mode = CQ_Unknown10;
        query.shape.extended10.u.type = CQ_Unknown10;
        query.shape.extended10.u1.result.fraction = 1e+37f;
        query.shape.extended10.u1.result.flags.result = 0;
        query.shape.extended10.u1.result.flags.hitRecordRequested = 0;
        query.shape.extended10.direction.x = direction->x * 5.0f;
        query.shape.extended10.direction.y = direction->z * 5.0f;
        query.shape.extended10.position.x = start->x;
        query.shape.extended10.position.y = start->z;
        query.shape.extended10.width = radius;
        query.shape.extended10.u1.result.flags.alternate = 0;
    }
    CAME_TraceFollowMap(&query, &hitKind);
    fraction = query.shape.extended10.u1.result.fraction;
    if (hitKind == 1 && !(fraction < 0.0f)) {
        distance = fraction * 5.0f;
        if (5.0f > distance)
            fraction = distance;
        else
            fraction = 5.0f;
    } else if (hitKind == 2) {
        fraction = 0.0f;
    } else {
        fraction = 5.0f;
    }
    return fraction;
}

#if SHENMUE_IS_S1
void CAME_NoOp_3(int32_t enabled) {
}
#endif

void CAME_UpdateCam1Region(const Vector3 *position) {
    if (CheckIsPointIntersectWith(position, nullptr, SHEN_NAME_VALUE(CAMERA_REVERSE_BLEND_REGION))) {
        g_followCameraInsideCam1 = 1;
    } else {
        g_followCameraInsideCam1 = 0;
        g_followCameraCam1ExitAllowed = 0;
    }
    if (g_followCameraInsideCam1 == 1 && !g_followCameraCam1ExitAllowed) {
        int32_t difference = ((int16_t)(playerFacingAngle + ReturnCurrentFixed16Angle()));
        int32_t magnitude;
        if (difference < 0)
            magnitude = -difference;
        else
            magnitude = difference;
        if (magnitude > 0x3000)
            g_followCameraCam1ExitAllowed = 1;
        else if (g_cam_frm_counter > 0)
            g_followCameraCam1ExitAllowed = 1;
    }
    if (!g_followCameraInsideCam1 || (g_followCameraInsideCam1 == 1 && g_followCameraCam1ExitAllowed == 1)) {
        if (g_cam1_intersect_status)
            g_CameraBlendSpeed = 0.125f;
        g_cam1_intersect_status = 0;
    } else {
        if (!g_cam1_intersect_status)
            g_CameraBlendSpeed = -0.125f;
        g_cam1_intersect_status = 1;
    }
}

int8_t CAME_GetNegativeCamBlend() {
    return ((int8_t)(g_bNegativeCamBlend));
}

void CAME_SetHeightClampBlend(float scale, uint8_t enabled) {
    g_cameraHeightClampEnabled = ((int8_t)(enabled));
    g_cameraHeightClampBlend = scale;
    g_cameraHeightClampFrames = 30;
}

int32_t CAME_IsPlayerViewBlocked() {
    Vector3 position;
    Vector3 eye;
    Character *ryo = ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo;

    CHAR_GetPosition(ryo, &position);
    CAME_GetEyePosition(&eye);
    return CAME_TestCameraPath(0.0f, &eye, &position);
}

#endif
