#include "shenmue_dc.h"
#include "s1/lighting_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_S1
float LGHT_GetLightSelectionRadius() {
    return g_lightSelectionRadius;
}
#endif

void LGHT_SetLightIntensityRadius(float radius) noexcept {
    g_lightSelectionRadius = radius;
}

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO
#include "s1/task/effe_air_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DEMO
WeatherDirectionInterpolation *Weather_AllocateDirectionInterpolation() {
    WeatherDirectionInterpolation *const direction = ((WeatherDirectionInterpolation *)(HLib_AllocHeapMemBlock(sizeof(WeatherDirectionInterpolation), SHEN_NAME_VALUE(WEATHER_LINV))));
    EFFE_ClearWords(((int32_t *)(direction)), &direction->maxStepCount);
    return direction;
}

void Weather_FreeDirectionInterpolation(void *value) {
    HLib_FreeTaskDataDefault(((TaskData *)(value)));
}
#endif

uint32_t Weather_FreeTaskDataDefault(TaskData *taskData) {
    return HLib_FreeTaskDataDefault(taskData);
}

WeatherColourInterpolation *Weather_AllocateColourInterpolation() {
    WeatherColourInterpolation *const colour = ((WeatherColourInterpolation *)(HLib_AllocHeapMemBlock(sizeof(WeatherColourInterpolation), SHEN_NAME_VALUE(WEATHER_LRGB))));
    EFFE_ClearWords(((int32_t *)(colour)), &colour->maxStepCount);
    return colour;
}

void Weather_FreeColourInterpolation(void *value) {
    HLib_FreeTaskDataDefault(((TaskData *)(value)));
}

#if SHENMUE_IS_S1
uint32_t Weather_FreeTaskDataDefault2(TaskData *taskData) {
    return HLib_FreeTaskDataDefault(taskData);
}
#endif
#endif
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/sdk_dc.h"
#include "platform/dc/model_render_dc.h"
#include "s1/debug_print_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/lght_dc.h"
#include "s1/task/char_dc.h"
#include "s1/player_stats_dc.h"
#include "platform/dc/matrix_dc.h"

#include <mathf.h>
#include <string.h>

float NormalizeEffectLightDirection(Vector3 *direction) {
    float magnitude;
    const float squared = SHEN_FMA(direction->z, direction->z, SHEN_FMA(direction->x, direction->x, direction->y * direction->y));
    if (!(squared > 1e-06f))
        return 0.0f;
    magnitude = SHEN_SQRT(squared);
    direction->x /= magnitude;
    direction->y /= magnitude;
    direction->z /= magnitude;
    return magnitude;
}

void UpdateEffectLightFromCameraAndBones(int32_t lightIndex) {
    Vector3 eye;
    Vector3 target;
    Vector3 position;
    Vector3 direction;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = control->ryo;
    if (!ryo || GetPlayerSimpleStat(7) != 3U)
        return;

    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    MOTM_GetWorldNodePosition(ryo, 12, &position);
    if (CAME_GetAuthorGameState() == 17) {
        direction.x = eye.x - target.x;
        direction.y = eye.y - target.y;
        direction.z = eye.z - target.z;
    } else {
        int32_t yaw;
        int32_t pitch;
        if (g_animatedCameraFlags & CameraSequenceMoving) {
            yaw = ((int16_t)(ReturnCurrentFixed16Angle() - ((g_cam_input_base_yaw >> 8) * 0x2aaa) / 128));
            pitch = ((int32_t)(0U - ((uint32_t)(((g_cam_input_pitch >> 8) * 0x2aaa) / 128)) * ((uint32_t)(g_cameraVerticalInputSign))));
        } else {
            yaw = ReturnCurrentFixed16Angle();
            pitch = 0;
        }
        direction.x = 0.0f;
        direction.y = 0.0f;
        direction.z = -1.0f;
        PushUnitMatrix();
        Matrix4x4_RotateAroundY_Wrapper(yaw);
        Matrix4x4_RotateAroundX_Wrapper(pitch);
        Matrix4x4_TransformPoint(&direction, &direction);
        Matrix4x4_Pop(1);
        direction.x = -direction.x;
        direction.y = -direction.y;
        direction.z = -direction.z;
    }
    NormalizeEffectLightDirection(&direction);
    SetLightDirectionVectorByIndex(lightIndex, &position);
    SetEffectTransformByIndex(lightIndex, &direction);
}

Vector4 g_savedSceneLighting = SHEN_ZERO;
Vector4 g_savedLightColours[128] = SHEN_ZERO;

void LGHT_ApplyRenderLight(uint32_t index, const ShenmueLightSlot *record) {
    if (index >= 32)
        return;
    memcpy(g_renderLightSlots + index, record, sizeof(*record));
    SetLightType(index, record->modeFlags);
    SetLightColour(index, &record->colourScale);
    SetLightIntensity_sdk(index, record->intensity);
    SetLightRange(index, record->range);
    SetLightFalloff_sdk(index, record->range * record->falloff);
    SetLightPosition(index, record->position.x, record->position.y, record->position.z);
    SetLightDirection(index, -record->direction.x, -record->direction.y, -record->direction.z);
    SetLightAngle(index, record->coneAngle);
    SetLightEnabled(index, record->enabled);
}

void LGHT_TaskCallback(TaskData *taskData) {
    Vector3 eye;
    LightCandidate candidates[128];
    int32_t count;
    int32_t index;
    int32_t slot;
    if (!g_lightingDynamicSelectionEnabled || LGHT_GetMode() != 3)
        return;

    CAME_GetEyePosition(&eye);

    count = 0;
    for (index = 0; index < 128; ++index) {
        ShenmueLightSlot *light;
        float distance;
        int32_t insertion;
        if (index == 0 || (index >= 29 && index <= 31))
            continue;
        light = &(g_lightSlots[index]);
        if (light->enabled != 1)
            continue;
        distance = (light->modeFlags & ~8U) == 2U ? 0.0f : CalculateDistanceBetweenPoints(&eye, &light->position);
        if (distance > g_lightSelectionRadius)
            continue;
        insertion = 0;
        for (; insertion < count; ++insertion) {
            if (candidates[insertion].distance > distance) {
                int32_t next;
                for (next = count; next > insertion; --next)
                    candidates[next] = candidates[next - 1];
                break;
            }
        }
        {
    struct LightCandidate initialValue0 = {0};
    initialValue0.index = index;
    initialValue0.distance = distance;
    candidates[insertion] = initialValue0;
}
        ++count;
    }
    if (count > ((int32_t)(g_lightSelectionCapacity)))
        count = ((int32_t)(g_lightSelectionCapacity));
    ++count;
    set_debug_text_position(2, 5);
    for (slot = 1; slot <= 28; ++slot) {
        const ShenmueLightSlot *const light = slot < count ? g_lightSlots + candidates[slot - 1].index : &kDefaultLightSlot;
        LGHT_ApplyRenderLight(((uint32_t)(slot)), light);
    }
}

void DisableLightingForShadow() {
    Vector4 black;
    uint32_t index;
    const int32_t savedMode = g_lightStateMode;
    g_lightStateMode = 0;
    GetGlobalSceneLighting(&g_savedSceneLighting);
    black.x = 0.0f;
    black.y = 0.0f;
    black.z = 0.0f;
    black.w = 0.0f;
    lightSetGlobalSceneLighting(&black);
    for (index = 0; index < 128; index += 2) {
        GetLightColour(index, &g_savedLightColours[index]);
        SetRGBStruct(index, &black);
        GetLightColour(index + 1, &g_savedLightColours[index + 1]);
        SetRGBStruct(index + 1, &black);
    }
    CommitLightState();
    g_lightStateMode = savedMode;
}

void RestoreLightingAfterShadow() {
    uint32_t index;
    const int32_t savedMode = g_lightStateMode;
    g_lightStateMode = 0;
    lightSetGlobalSceneLighting(&g_savedSceneLighting);
    for (index = 0; index < 128; index += 2) {
        SetRGBStruct(index, &g_savedLightColours[index]);
        SetRGBStruct(index + 1, &g_savedLightColours[index + 1]);
    }
    CommitLightState();
    g_lightStateMode = savedMode;
}

void LGHT_PrepareModelVertexColours(BuiltInModel *model, uint32_t *colours) {
    if (g_lightStateMode == 3) {
        uint32_t lightSlot;
        uint32_t pass;
        uint32_t index;
        Matrix4x4 view;
        CAME_CopyViewMatrix(&view);
        lightSlot = 1;
        pass = 0;
        for (index = 0; index < 128; ++index) {
            if (!(g_lightSlots[index].modeFlags & 8U))
                continue;
            LGHT_ApplyRenderLight(lightSlot, &g_lightSlots[index]);
            ++lightSlot;
            if (lightSlot > kPrelightBatchLightCount) {
                Matrix4x4_Push(nullptr);
                LoadMatrix(&view);
                CommitLightState();
                Matrix4x4_Pop(1);
                if (pass == 0)
                    InitializeModelVertexColours(model, colours);
                else
                    AddModelVertexColours(model, colours);
                ++pass;
                lightSlot = 1;
            }
        }
        if (lightSlot < 2)
            return;
        for (; lightSlot < kPrelightBatchLightCount; ++lightSlot)
            SetLightEnabled(lightSlot, 0);
        Matrix4x4_Push(nullptr);
        LoadMatrix(&view);
        CommitLightState();
        Matrix4x4_Pop(1);
        if (pass != 0) {
            AddModelVertexColours(model, colours);
            return;
        }
    }
    InitializeModelVertexColours(model, colours);
}

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/lght_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/player_control_dc.h"
#include "s1/player_stats_dc.h"
#include "platform/dc/matrix_dc.h"
#include <mathf.h>

int16_t g_effectLightSmoothedPitch = 0;
int16_t g_effectLightSmoothedYaw = 0;

#if !defined(SHENMUE_S1_SHC)
static float NormalizeEffectLightDirection(Vector3 *direction) {
    float length;
    const float squared = SHEN_FMA(direction->z, direction->z, SHEN_FMA(direction->x, direction->x, direction->y * direction->y));
    if (!(squared > 1e-06f))
        return 0.0f;
    length = SHEN_SQRT(squared);
    direction->x /= length;
    direction->y /= length;
    direction->z /= length;
    return length;
}
#endif

void UpdateEffectLightFromCameraAndBones(int32_t lightIndex) {
#if defined(SHENMUE_S1_SHC)
    typedef int8_t CameraFlagByte;
#else
    typedef uint8_t CameraFlagByte;
#endif
    Vector3 direction;
    Vector3 head;
    Vector3 eye;
    Vector3 target;
    Vector3 foot;
    float stick;
    float poseBlend;
    float offset;
    float speed;
    int32_t pitch;
    int32_t yaw;
    int32_t facing;
    int32_t delta;
    int32_t step;
    Character *ryo;
    ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!ryo || GetPlayerSimpleStat(7) != 3U)
        return;
#if defined(SHENMUE_S1_SHC)
    if (!ShouldRun() || ((uint8_t)(ryoGetControlMode())) != 2)
        stick = 0.0f;
    else
        stick = CAME_UpdateAnalogPressure(0);
#else
    if (ShouldRun() && ((uint8_t)(ryoGetControlMode())) == 2)
        stick = CAME_UpdateAnalogPressure(0);
    else
        stick = 0.0f;
#endif
    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    MOTM_GetWorldNodePosition(ryo, 12, &foot);
    MOTM_GetWorldNodePosition(ryo, 5, &head);
    poseBlend = 1.0f - stick;
#if defined(SHENMUE_S1_SHC)
    foot.x = SHEN_FMA(foot.x, poseBlend, head.x * stick);
    foot.y = SHEN_FMA(foot.y, poseBlend, head.y * stick);
    foot.z = SHEN_FMA(foot.z, poseBlend, head.z * stick);
    (&direction)->x = (&eye)->x - (&target)->x;
    (&direction)->y = (&eye)->y - (&target)->y;
    (&direction)->z = (&eye)->z - (&target)->z;
#else
    foot.x = SHEN_FMA(poseBlend, foot.x, head.x * stick);
    foot.y = SHEN_FMA(poseBlend, foot.y, head.y * stick);
    foot.z = SHEN_FMA(poseBlend, foot.z, head.z * stick);
    direction.x = eye.x - target.x;
    direction.y = eye.y - target.y;
    direction.z = eye.z - target.z;
#endif
    pitch = 0;
#if defined(SHENMUE_S1_SHC)
    if (navIsFacingYawConstrained()) {
#else
    if (g_playerTurnState.resolveMode == 4 || g_playerTurnState.resolveMode == 5) {
#endif
        yaw = -ReturnCurrentFixed16Angle();
        facing = CAME_GetPlayerFacingYaw();
        delta = yaw - facing;
        if (((int16_t)(delta)) > 0x4000)
            yaw = facing + 0x4000;
        else if (((int16_t)(delta)) < -0x4000)
            yaw = facing - 0x4000;
        if ((((const CameraFlagByte *)(&g_animatedCameraFlags))[3] & 0x10))
            pitch += g_cam_target_orbit_state.pitch;
    } else if ((((const CameraFlagByte *)(&g_animatedCameraFlags))[3] & 0x10)) {
        pitch += g_cam_target_orbit_state.pitch;
        yaw = g_cam_target_orbit_state.yaw + CAME_GetPlayerFacingYaw();
    } else {
        yaw = CAME_GetPlayerFacingYaw();
    }
    step = pitch - g_effectLightSmoothedPitch;
    if (((int16_t)(step)) < -0x2000)
        g_effectLightSmoothedPitch += step + 0x2000;
    else if (((int16_t)(step)) > 0x2000)
        g_effectLightSmoothedPitch += step - 0x2000;
    step = yaw - g_effectLightSmoothedYaw;
    if (((int16_t)(step)) < -0x2000)
        g_effectLightSmoothedYaw += step + 0x2000;
    else if (((int16_t)(step)) > 0x2000)
        g_effectLightSmoothedYaw += step - 0x2000;
#if defined(SHENMUE_S1_SHC)
    delta = pitch - g_effectLightSmoothedPitch;
    delta = (int16_t)delta / 4;
    g_effectLightSmoothedPitch += delta;
    delta = yaw - g_effectLightSmoothedYaw;
    delta = (int16_t)delta / 4;
    g_effectLightSmoothedYaw += delta;
#else
    g_effectLightSmoothedPitch += ((int16_t)(pitch - g_effectLightSmoothedPitch)) / 4;
    g_effectLightSmoothedYaw += ((int16_t)(yaw - g_effectLightSmoothedYaw)) / 4;
#endif
    (&head)->x = 0.0f;
    (&head)->y = 0.0f;
    (&head)->z = -1.0f;
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(g_effectLightSmoothedYaw);
    Matrix4x4_RotateAroundX_Wrapper(g_effectLightSmoothedPitch);
    Matrix4x4_TransformPoint(&head, &head);
    Matrix4x4_Pop(1);
    (&head)->x = -(&head)->x;
    (&head)->y = -(&head)->y;
    (&head)->z = -(&head)->z;
    direction.x = SHEN_FMA(stick, direction.x, head.x * poseBlend);
    direction.y = SHEN_FMA(stick, direction.y, head.y * poseBlend);
    direction.z = SHEN_FMA(stick, direction.z, head.z * poseBlend);
    SetLightAngleByIndex(lightIndex, 0x1300);
#if defined(SHENMUE_S1_SHC)
    if (CAME_NormalizeOrbitVector(&direction) == 0.0f) {
#else
    if (NormalizeEffectLightDirection(&(direction)) == 0.0f) {
#endif
        direction.x = 1.0f;
        direction.y = 0.0f;
        direction.z = 0.0f;
    }
    speed = navGetInputSpeed();
    if (0.5f > speed) {
        offset = 0.5f - speed;
        foot.x = SHEN_FMA(offset, direction.x, foot.x);
        foot.y = SHEN_FMA(offset, direction.y, foot.y);
        foot.z = SHEN_FMA(offset, direction.z, foot.z);
    }
    SetLightDirectionVectorByIndex(lightIndex, &foot);
    SetEffectTransformByIndex(lightIndex, &direction);
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const ShenmueLightSlot kDefaultLightSlot = {
    0, 0, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 2.0f, 0.25f, 0x41000000U, {0.0f, 2.0f, 0.0f}, {0.0f, -1.0f, 0.0f}, 0x71c};
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1

#include <mathf.h>
#include "s1/task/effe_air_dc.h"
#include "s1/task/effe_owner_dc.h"

WeatherDirectionInterpolation *Weather_AllocateDirectionInterpolation() {
    WeatherDirectionInterpolation *const direction = (WeatherDirectionInterpolation *)
        HLib_AllocHeapMemBlock(sizeof(WeatherDirectionInterpolation), SHEN_NAME_VALUE(WEATHER_LINV));
    EFFE_ClearWords((int32_t *)direction, &direction->maxStepCount);
    return direction;
}

uint32_t Weather_FreeTaskDataDefault(TaskData *taskData) {
    return HLib_FreeTaskDataDefault(taskData);
}

#define WEATHER_ZERO_SMALL(value)                      \
    do {                                               \
        if (SHEN_FABS(value) < 1.1920929e-07f)         \
            (value) = 0.0f;                            \
    } while (0)

#define WEATHER_CALCULATE_STEP(current, target, step, count) \
    do {                                                      \
        float difference = (target) - (current);              \
        if (SHEN_FABS(difference) < 1.1920929e-07f) {         \
            (step) = 0.0f;                                    \
        } else {                                              \
            difference /= (count);                            \
            if (SHEN_FABS(difference) < 1.1920929e-07f)       \
                (step) = 0.0f;                                \
            else                                              \
                (step) = difference;                          \
        }                                                     \
    } while (0)

int32_t Weather_AdvanceDirectionInterpolation(WeatherDirectionInterpolation *entry) {
    Vector3 *current;
    Vector3 *target;
    Vector3 *step;

    if (entry->currentStep == entry->maxStepCount)
        return 0;
    entry->currentStep = (int32_t)((uint32_t)entry->currentStep + 1U);
    current = &entry->current;
    if (entry->currentStep == entry->maxStepCount) {
        target = &entry->target;
        current->x = target->x;
        current->y = target->y;
        current->z = target->z;
        return 2;
    }
    step = &entry->step;
    current->x += step->x;
    WEATHER_ZERO_SMALL(current->x);
    current->y += step->y;
    WEATHER_ZERO_SMALL(current->y);
    current->z += step->z;
    WEATHER_ZERO_SMALL(current->z);
    return 1;
}

void Weather_ResetDirectionInterpolation(WeatherDirectionInterpolation *entry, const Vector3 *value) {
    Vector3 *current = &entry->current;
    Vector3 *target = &entry->target;
    Vector3 *step = &entry->step;
    current->x = target->x = value->x;
    current->y = target->y = value->y;
    current->z = target->z = value->z;
    step->x = step->y = step->z = 0.0f;
    entry->currentStep = entry->maxStepCount = 0;
}

void Weather_SetDirectionInterpolation(WeatherDirectionInterpolation *entry, const Vector3 *value, int32_t stepCount) {
    Vector3 *current;
    Vector3 *target;
    Vector3 *step;
    float count;
    float component;

    if (stepCount < 1) {
        Weather_ResetDirectionInterpolation(entry, value);
        return;
    }
    current = &entry->current;
    target = &entry->target;
    step = &entry->step;
    component = value->x;
    WEATHER_ZERO_SMALL(component);
    target->x = component;
    component = value->y;
    WEATHER_ZERO_SMALL(component);
    target->y = component;
    component = value->z;
    WEATHER_ZERO_SMALL(component);
    target->z = component;

    count = (float)stepCount;
    WEATHER_CALCULATE_STEP(current->x, target->x, step->x, count);
    WEATHER_CALCULATE_STEP(current->y, target->y, step->y, count);
    WEATHER_CALCULATE_STEP(current->z, target->z, step->z, count);
    entry->currentStep = 0;
    entry->maxStepCount = stepCount;
}

Vector3 *Weather_GetInterpolationDirection(WeatherDirectionInterpolation *entry, Vector3 *value) {
    Vector3 *current = &entry->current;
    WEATHER_ZERO_SMALL(current->x);
    value->x = current->x;
    WEATHER_ZERO_SMALL(current->y);
    value->y = current->y;
    WEATHER_ZERO_SMALL(current->z);
    value->z = current->z;
    return value;
}

Vector3 *Weather_GetInterpolationTargetDirection(WeatherDirectionInterpolation *entry, Vector3 *value) {
    Vector3 *target = &entry->target;
    WEATHER_ZERO_SMALL(target->x);
    value->x = target->x;
    WEATHER_ZERO_SMALL(target->y);
    value->y = target->y;
    WEATHER_ZERO_SMALL(target->z);
    value->z = target->z;
    return value;
}

int32_t Weather_GetDirectionStepsRemaining(const WeatherDirectionInterpolation *entry) {
    return (int32_t)((uint32_t)entry->maxStepCount - (uint32_t)entry->currentStep);
}

int32_t IsWeatherDirectionInterpolating(const WeatherDirectionInterpolation *entry) {
    if (entry->currentStep == entry->maxStepCount)
        return 0;
    return 1;
}

WeatherColourInterpolation *Weather_AllocateColourInterpolation() {
    WeatherColourInterpolation *const colour = (WeatherColourInterpolation *)
        HLib_AllocHeapMemBlock(sizeof(WeatherColourInterpolation), SHEN_NAME_VALUE(WEATHER_LRGB));
    EFFE_ClearWords((int32_t *)colour, &colour->maxStepCount);
    return colour;
}

void Weather_FreeColourInterpolation(void *value) {
    HLib_FreeTaskDataDefault((TaskData *)value);
}

int32_t Weather_AdvanceColourInterpolation(WeatherColourInterpolation *entry) {
    Vector4 *current;
    Vector4 *target;
    Vector4 *step;

    if (entry->currentStep == entry->maxStepCount)
        return 0;
    entry->currentStep = (int32_t)((uint32_t)entry->currentStep + 1U);
    current = &entry->current;
    if (entry->currentStep == entry->maxStepCount) {
        target = &entry->target;
        current->x = target->x;
        current->y = target->y;
        current->z = target->z;
        current->w = target->w;
        return 2;
    }
    step = &entry->step;
    current->x += step->x;
    WEATHER_ZERO_SMALL(current->x);
    current->y += step->y;
    WEATHER_ZERO_SMALL(current->y);
    current->z += step->z;
    WEATHER_ZERO_SMALL(current->z);
    current->w += step->w;
    WEATHER_ZERO_SMALL(current->w);
    return 1;
}

void SetColour(WeatherColourInterpolation *entry, const Vector4 *value) {
    Vector4 *current = &entry->current;
    Vector4 *target = &entry->target;
    Vector4 *step = &entry->step;
    current->x = target->x = value->x;
    current->y = target->y = value->y;
    current->z = target->z = value->z;
    current->w = target->w = value->w;
    step->x = step->y = step->z = step->w = 0.0f;
    entry->currentStep = entry->maxStepCount = 0;
}

void Weather_SetColourInterpolation(WeatherColourInterpolation *entry, const Vector4 *value, int32_t stepCount) {
    Vector4 *current;
    Vector4 *target;
    Vector4 *step;
    float count;
    float component;

    if (stepCount < 1) {
        SetColour(entry, value);
        return;
    }
    current = &entry->current;
    target = &entry->target;
    step = &entry->step;
    component = value->x;
    WEATHER_ZERO_SMALL(component);
    target->x = component;
    component = value->y;
    WEATHER_ZERO_SMALL(component);
    target->y = component;
    component = value->z;
    WEATHER_ZERO_SMALL(component);
    target->z = component;
    component = value->w;
    WEATHER_ZERO_SMALL(component);
    target->w = component;

    count = (float)stepCount;
    WEATHER_CALCULATE_STEP(current->x, target->x, step->x, count);
    WEATHER_CALCULATE_STEP(current->y, target->y, step->y, count);
    WEATHER_CALCULATE_STEP(current->z, target->z, step->z, count);
    WEATHER_CALCULATE_STEP(current->w, target->w, step->w, count);
    entry->currentStep = 0;
    entry->maxStepCount = stepCount;
}

Vector4 *Weather_GetInterpolationColour(WeatherColourInterpolation *entry, Vector4 *value) {
    Vector4 *current = &entry->current;
    WEATHER_ZERO_SMALL(current->x);
    value->x = current->x;
    WEATHER_ZERO_SMALL(current->y);
    value->y = current->y;
    WEATHER_ZERO_SMALL(current->z);
    value->z = current->z;
    WEATHER_ZERO_SMALL(current->w);
    value->w = current->w;
    return value;
}

Vector4 *Weather_GetInterpolationTargetColour(WeatherColourInterpolation *entry, Vector4 *value) {
    Vector4 *target = &entry->target;
    WEATHER_ZERO_SMALL(target->x);
    value->x = target->x;
    WEATHER_ZERO_SMALL(target->y);
    value->y = target->y;
    WEATHER_ZERO_SMALL(target->z);
    value->z = target->z;
    WEATHER_ZERO_SMALL(target->w);
    value->w = target->w;
    return value;
}

int32_t Weather_GetColourStepsRemaining(const WeatherColourInterpolation *entry) {
    return (int32_t)((uint32_t)entry->maxStepCount - (uint32_t)entry->currentStep);
}

int32_t IsWeatherColourInterpolating(const WeatherColourInterpolation *entry) {
    if (entry->currentStep == entry->maxStepCount)
        return 0;
    return 1;
}

WeatherPackedColourInterpolation *Weather_AllocatePackedColourInterpolation() {
    WeatherPackedColourInterpolation *const entry = (WeatherPackedColourInterpolation *)
        HLib_AllocHeapMemBlock(sizeof(WeatherPackedColourInterpolation), SHEN_NAME_VALUE(SHEN_NAME4('L', 'C', 'H', '4')));
    EFFE_ClearWords((int32_t *)entry, &entry->maxStepCount);
    return entry;
}

uint32_t Weather_FreeTaskDataDefault2(TaskData *taskData) {
    return HLib_FreeTaskDataDefault(taskData);
}

int32_t Weather_AdvancePackedColourInterpolation(WeatherPackedColourInterpolation *entry) {
    if (entry->currentStep == entry->maxStepCount)
        return 0;
    entry->currentStep = (int32_t)((uint32_t)entry->currentStep + 1U);
    if (entry->currentStep == entry->maxStepCount) {
        entry->alpha.current = entry->alpha.target;
        entry->red.current = entry->red.target;
        entry->green.current = entry->green.target;
        entry->blue.current = entry->blue.target;
        return 2;
    }
    entry->alpha.current += entry->alpha.step;
    WEATHER_ZERO_SMALL(entry->alpha.current);
    entry->red.current += entry->red.step;
    WEATHER_ZERO_SMALL(entry->red.current);
    entry->green.current += entry->green.step;
    WEATHER_ZERO_SMALL(entry->green.current);
    entry->blue.current += entry->blue.step;
    WEATHER_ZERO_SMALL(entry->blue.current);
    return 1;
}

void Weather_ResetPackedColourInterpolation(WeatherPackedColourInterpolation *entry) {
    entry->alpha.step = entry->red.step = entry->green.step = entry->blue.step = 0.0f;
    entry->currentStep = entry->maxStepCount = 0;
}

void Weather_SetPackedColourInterpolation(WeatherPackedColourInterpolation *entry, int32_t colour, int32_t stepCount) {
    float count;

    if (stepCount < 1) {
        Weather_ResetPackedColourInterpolation(entry);
        return;
    }
    entry->alpha.target = (float)(uint8_t)(colour >> 24);
    entry->red.target = (float)(uint8_t)(colour >> 16);
    entry->green.target = (float)(uint8_t)(colour >> 8);
    entry->blue.target = (float)(uint8_t)colour;

    count = (float)stepCount;
    WEATHER_CALCULATE_STEP(entry->alpha.current, entry->alpha.target, entry->alpha.step, count);
    WEATHER_CALCULATE_STEP(entry->red.current, entry->red.target, entry->red.step, count);
    WEATHER_CALCULATE_STEP(entry->green.current, entry->green.target, entry->green.step, count);

    WEATHER_CALCULATE_STEP(entry->red.current, entry->red.target, entry->red.step, count);
    WEATHER_CALCULATE_STEP(entry->blue.current, entry->blue.target, entry->blue.step, count);
    entry->currentStep = 0;
    entry->maxStepCount = stepCount;
}

uint32_t Weather_GetInterpolationPackedColour(WeatherPackedColourInterpolation *entry) {
    int32_t alpha, red, green, blue;
    WEATHER_ZERO_SMALL(entry->alpha.current);
    alpha = (int32_t)entry->alpha.current;
    WEATHER_ZERO_SMALL(entry->red.current);
    red = (int32_t)entry->red.current;
    WEATHER_ZERO_SMALL(entry->green.current);
    green = (int32_t)entry->green.current;
    WEATHER_ZERO_SMALL(entry->blue.current);
    blue = (int32_t)entry->blue.current;
    return ((uint32_t)alpha << 24) | ((uint32_t)red << 16) | ((uint32_t)green << 8) | (uint32_t)blue;
}

uint32_t Weather_GetInterpolationTargetPackedColour(WeatherPackedColourInterpolation *entry) {
    int32_t alpha, red, green, blue;
    WEATHER_ZERO_SMALL(entry->alpha.target);
    alpha = (int32_t)entry->alpha.target;
    WEATHER_ZERO_SMALL(entry->red.target);
    red = (int32_t)entry->red.target;
    WEATHER_ZERO_SMALL(entry->green.target);
    green = (int32_t)entry->green.target;
    WEATHER_ZERO_SMALL(entry->blue.target);
    blue = (int32_t)entry->blue.target;
    return ((uint32_t)alpha << 24) | ((uint32_t)red << 16) | ((uint32_t)green << 8) | (uint32_t)blue;
}

int32_t Weather_GetPackedColourStepsRemaining(const WeatherPackedColourInterpolation *entry) {
    return (int32_t)((uint32_t)entry->maxStepCount - (uint32_t)entry->currentStep);
}

int32_t IsWeatherPackedColourInterpolating(const WeatherPackedColourInterpolation *entry) {
    if (entry->currentStep == entry->maxStepCount)
        return 0;
    return 1;
}

#undef WEATHER_ZERO_SMALL
#undef WEATHER_CALCULATE_STEP

#endif
