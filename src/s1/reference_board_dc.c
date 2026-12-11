#include "shenmue_dc.h"

#include "s1/reference_board_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/lighting_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/ctrl_dc.h"
#include "platform/dc/sdk_dc.h"

uint32_t g_refBoardActive = 0;
Vector4 g_refBoardDefaultColour = SHEN_ZERO;
Vector3 g_refBoardSavedDirection = SHEN_ZERO;
Vector4 g_refBoardSavedColour = SHEN_ZERO;

void REFB_Initialize() {
    g_refBoardActive = 1;
    {
    struct Vector4 initialValue0 = {0};
    initialValue0.x = 1.0f;
    initialValue0.y = 0.099999994f;
    initialValue0.z = 0.099999994f;
    initialValue0.w = 0.099999994f;
    g_refBoardDefaultColour = initialValue0;
}
}

void REFB_SetEnabled(uint32_t enabled) {
    g_refBoardActive = enabled;
}

void REFB_SetMode(Character *character, int32_t mode) {
    if (character) {
        ReferenceBoardWork *const work = ((ReferenceBoardWork *)(GetHeapMemoryForMODL(character, COMPONENT_REFB)));
        if (work) {
            work->mode = mode;
            if (mode == 2)
                work->colour.x = 1.0f;
        }
    }
}

void REFB_SetDefaultColour(const Vector4 *colour) {
    g_refBoardDefaultColour.x = colour->x;
    g_refBoardDefaultColour.y = colour->y;
    g_refBoardDefaultColour.z = colour->z;
    g_refBoardDefaultColour.w = colour->w;
}

void REFB_SetColour(Character *character, const Vector4 *colour) {
    ReferenceBoardWork *const work = ((ReferenceBoardWork *)(GetHeapMemoryForMODL(character, COMPONENT_REFB)));
    if (work) {
        work->colour.x = 1.0f;
        work->colour.y = colour->y;
        work->colour.z = colour->z;
        work->colour.w = colour->w;
    }
}

int32_t REFB_GetDefaultColour(Vector4 *colour) {
    colour->x = g_refBoardDefaultColour.x;
    colour->y = g_refBoardDefaultColour.y;
    colour->z = g_refBoardDefaultColour.x;
    colour->w = g_refBoardDefaultColour.w;
    return 1;
}

int32_t REFB_GetColour(Character *character, Vector4 *colour) {
    const ReferenceBoardWork *const work = ((const ReferenceBoardWork *)(GetHeapMemoryForMODL(character, COMPONENT_REFB)));
    const Vector4 * source;

    if (!work)
        return 0;
    source = work->colour.x != 0.0f ? &work->colour : &g_refBoardDefaultColour;
    colour->x = source->x;
    colour->y = source->y;
    colour->z = source->z;
    colour->w = source->w;
    return 1;
}

void REFB_AimLight(Character *character, ReferenceBoardWork *work, uint32_t light) {
    Vector3 camera;
    Vector3 head;
    Vector3 direction;
    MotionInformationPrefix * motion;

    GetLightDirection(light, &g_refBoardSavedDirection);
    GetLightColour(light, &g_refBoardSavedColour);
    motion = MOTN_getMOTM(character);

    CAME_GetEyePosition(&camera);

    if (motion)
        MOTN_GetNodePosition(47, motion->previousNodes, &head);
    else
        CHAR_GetLocalPosition(character, &head);
    {
    struct Vector3 initialValue1 = {0};
    initialValue1.x = head.x - camera.x;
    initialValue1.y = head.y - camera.y;
    initialValue1.z = head.z - camera.z;
    direction.x = initialValue1.x;
    direction.y = initialValue1.y;
    direction.z = initialValue1.z;
}
    Vector3_NormalizeInPlace(&(direction));
    SetEffectTransformByIndex(light, &direction);
    SetRGBStruct(light, work->colour.x != 0.0f ? &work->colour : &g_refBoardDefaultColour);
    UpdateEffectLightsForCamera();
}

void REFB_FigurePose(Character *character) {
    int32_t mode;
    ReferenceBoardWork *const work = ((ReferenceBoardWork *)(GetHeapMemoryForMODL(character, COMPONENT_REFB)));
    if (!work)
        return;
    if (!g_refBoardActive) {
        work->figurePose(character);
        return;
    }
    mode = g_lightStateMode;
    if (work->mode == 1) {
        int32_t enabled;
        if (mode != 2)
            SetLightProcessingMode(2);
        enabled = GetLightEnabled(31);
        if (!enabled) {
            lightResetSlotToDefaults(31);
            SetLightBaseType(31, 2);
            lightSetSlotEnabled(31, 1);
            REFB_AimLight(character, work, 31);
            work->figurePose(character);
            lightSetSlotEnabled(31, 0);
        } else {
            work->figurePose(character);
        }
        if (mode != 2)
            SetLightProcessingMode(mode);
        if (!enabled)
            REFB_RestoreLight(31);
        return;
    }
    if (!work->active) {
        work->figurePose(character);
        return;
    }
    if (mode != 2) {
        Vector3 head;
        Vector3 direction;
        Vector3 camera;
    MotionInformationPrefix * motion;

        CAME_GetEyePosition(&camera);
        motion = MOTN_getMOTM(character);

        if (motion)
            MOTN_GetNodePosition(47, motion->previousNodes, &head);
        else
            CHAR_GetLocalPosition(character, &head);
        {
    struct Vector3 initialValue2 = {0};
    initialValue2.x = camera.x - head.x;
    initialValue2.y = camera.y - head.y;
    initialValue2.z = camera.z - head.z;
    direction = initialValue2;
}
        Vector3_NormalizeInPlace(&(direction));
        EnableReflectedLighting(&direction, work->colour.y);
        work->figurePose(character);
        DisableReflectedLighting();
        return;
    }
    if (!GetLightEnabled(31)) {
        SetLightBaseType(31, 2);
        lightSetSlotEnabled(31, 1);
        REFB_AimLight(character, work, 31);
        work->figurePose(character);
        lightSetSlotEnabled(31, 0);
        REFB_RestoreLight(31);
    }
}

int32_t CONV_HasParticipant(Character *character) {
    int32_t index;
    for (index = 0; index < g_Conv.participantCount; ++index) {
        if (g_Conv.participantEntities[index] == character)
            return 1;
    }
    return 0;
}

void REFB_Callback(Character *character, void *payload) {
    float step;
    ReferenceBoardWork *const work = ((ReferenceBoardWork *)(payload));
    ((void)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (work->mode != 2)
        return;
    step = 0.032142855f;
    if (CONV_HasParticipant(character)) {
        float maximum;
        work->colour.y += step;
        maximum = 0.45f;
        if (work->colour.y > maximum)
            work->colour.y = maximum;
        work->colour.z = work->colour.y;
        work->colour.w = work->colour.y;
        work->active = 1;
    } else if (work->colour.y > 0.0f) {
        work->colour.y -= step;
        if (!(work->colour.y > 0.0f)) {
            work->colour.y = 0.0f;
            work->active = 0;
        }
        work->colour.z = work->colour.y;
        work->colour.w = work->colour.y;
    }
}

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/scen_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/came_dc.h"
#include "s1/motion_dc.h"
#include "s1/lighting_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

uint32_t g_refBoardActive;
Vector4 g_refBoardDefaultColour;
int32_t g_refBoardDefaultType;
int32_t g_refBoardDefaultAngle;
Vector3 g_refBoardSavedDirection = SHEN_ZERO;
Vector4 g_refBoardSavedColour = SHEN_ZERO;

float Vector3_InnerProduct(const Vector3 *first, const Vector3 *second);

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1)

void REFB_Initialize() {
    float brightness;
    g_refBoardActive = 1;
    brightness = 0.29999999f;
    g_refBoardDefaultColour.x = 1.0f;
    g_refBoardDefaultColour.y = brightness;
    g_refBoardDefaultColour.z = brightness;
    g_refBoardDefaultColour.w = brightness;
}

void REFB_SetEnabled(uint32_t enabled) {
    g_refBoardActive = enabled;
}

void REFB_SetStatus(Character *character, uint32_t status) {
    if (character) {
        ReferenceBoardWork *const work = ((ReferenceBoardWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_REFB))));
        if (work)
            work->status = status;
    }
}

void REFB_SetMode(Character *character, int32_t mode) {
    if (character) {
        ReferenceBoardWork *const work = ((ReferenceBoardWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_REFB))));
        if (work) {
            work->sector = mode;
            work->status = 1;
            if (!work->sector)
                work->mode = 0;
        }
    }
}

void REFB_SetDefaultColour(const Vector4 *colour) {
    g_refBoardDefaultColour.x = colour->x;
    g_refBoardDefaultColour.y = colour->y;
    g_refBoardDefaultColour.z = colour->z;
    g_refBoardDefaultColour.w = colour->w;
}

void REFB_SetColour(Character *character, const Vector4 *colour) {
    ReferenceBoardWork *const work = ((ReferenceBoardWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_REFB))));
    if (work) {
        work->status = 1;
        work->colour.x = colour->y;
        work->colour.y = colour->z;
        work->colour.z = colour->w;
    }
}

int32_t REFB_GetDefaultColour(Vector4 *colour) {
    colour->x = g_refBoardDefaultColour.x;
    colour->y = g_refBoardDefaultColour.y;
    colour->z = g_refBoardDefaultColour.z;
    colour->w = g_refBoardDefaultColour.w;
    return 1;
}

int32_t REFB_GetColour(Character *character, Vector4 *colour) {
    const Vector4 *source;
    ReferenceBoardWork *const work = ((ReferenceBoardWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_REFB))));
    if (work) {
        source = work->status ? ((const Vector4 *)(&work->retained04)) : &g_refBoardDefaultColour;
        colour->x = source->x;
        colour->y = source->y;
        colour->z = source->z;
        colour->w = source->w;
        return 1;
    }
    return 0;
}

void SetRefBoardValues(Character *character, int32_t type, int32_t angle) {
    if (!character) {
        g_refBoardDefaultType = type;
        g_refBoardDefaultAngle = angle;
        return;
    }
    {
    ReferenceBoardWork *const work = ((ReferenceBoardWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_REFB))));
    if (work) {
        work->type = type;
        work->angle = angle;
        if (!work->status) {
            REFB_SetColour(character, &g_refBoardDefaultColour);
            work->status = 1;
        }
    }
}
}

void REFB_AimOrbitLight(Vector3 *position, const Vector3 *eye, int32_t angle, uint32_t light) {
    float radius;
    int32_t yaw;
    Vector3 target;
    Vector3 direction;
    Vector3 source;
    CAME_GetTargetPosition(&target);
    radius = CalculatePlanarDistanceBetweenPoints(&target, eye);
    yaw = ReturnCurrentFixed16Angle() + angle;
    source.x = target.x - CalculateFixedSine(((uint32_t)(yaw))) * radius;
    source.z = SHEN_FMA(radius, CalculateFixedCosine(((uint32_t)(yaw))), target.z);
    source.y = target.y;
    if ((position->x < 0.0f ? -position->x : position->x) < 1e-05f)
        position->x = 0.0f;
    if ((position->y < 0.0f ? -position->y : position->y) < 1e-05f)
        position->y = 0.0f;
    if ((position->z < 0.0f ? -position->z : position->z) < 1e-05f)
        position->z = 0.0f;
    direction.x = position->x - source.x;
    direction.y = position->y - source.y;
    direction.z = position->z - source.z;
    njUnitVector(&direction);
    SetEffectTransformByIndex(light, &direction);
}

static void REFB_AimDirectLight(Vector3 *position, const Vector3 *source, uint32_t light) {
    Vector3 direction;
    if ((position->x < 0.0f ? -position->x : position->x) < 1e-05f)
        position->x = 0.0f;
    if ((position->y < 0.0f ? -position->y : position->y) < 1e-05f)
        position->y = 0.0f;
    if ((position->z < 0.0f ? -position->z : position->z) < 1e-05f)
        position->z = 0.0f;
    direction.x = position->x - source->x;
    direction.y = position->y - source->y;
    direction.z = position->z - source->z;
    njUnitVector(&direction);
    SetEffectTransformByIndex(light, &direction);
}

static void REFB_PlaceOrbitPointLight(Vector3 *position, const Vector3 *eye, int32_t angle) {
    float radius;
    int32_t yaw;
    Vector3 point;
    Vector3 target;
    Vector3 direction;
    Vector3 source;
    if ((position->x < 0.0f ? -position->x : position->x) < 1e-05f)
        position->x = 0.0f;
    if ((position->y < 0.0f ? -position->y : position->y) < 1e-05f)
        position->y = 0.0f;
    if ((position->z < 0.0f ? -position->z : position->z) < 1e-05f)
        position->z = 0.0f;
    CAME_GetTargetPosition(&target);
    radius = CalculatePlanarDistanceBetweenPoints(&target, eye);
    yaw = ReturnCurrentFixed16Angle() + angle;
    source.x = target.x - CalculateFixedSine(((uint32_t)(yaw))) * radius;
    source.z = SHEN_FMA(radius, CalculateFixedCosine(((uint32_t)(yaw))), target.z);
    source.y = target.y;
    direction.x = position->x - source.x;
    direction.y = position->y - source.y;
    direction.z = position->z - source.z;
    njUnitVector(&direction);
    point.x = position->x - direction.x * 0.39999998f;
    point.y = position->y - direction.y * 0.39999998f;
    point.z = position->z - direction.z * 0.39999998f;
    SetLightDirectionVectorByIndex(31, &point);
    SetLightFalloff(31, 0.25f);
    SetLightFalloffRangeByIndex(31, 1.5f);
    SetLightBaseType(31, 3);
}

static void REFB_PlacePointLight(Vector3 *position, const Vector3 *source) {
    Vector3 point;
    Vector3 direction;
    if ((position->x < 0.0f ? -position->x : position->x) < 1e-05f)
        position->x = 0.0f;
    if ((position->y < 0.0f ? -position->y : position->y) < 1e-05f)
        position->y = 0.0f;
    if ((position->z < 0.0f ? -position->z : position->z) < 1e-05f)
        position->z = 0.0f;
    direction.x = position->x - source->x;
    direction.y = position->y - source->y;
    direction.z = position->z - source->z;
    njUnitVector(&direction);
    point.x = position->x - direction.x * 0.39999998f;
    point.y = position->y - direction.y * 0.39999998f;
    point.z = position->z - direction.z * 0.39999998f;
    SetLightDirectionVectorByIndex(31, &point);
    SetLightFalloff(31, 0.25f);
    SetLightFalloffRangeByIndex(31, 1.5f);
    SetLightBaseType(31, 3);
}

static int32_t CameraCharacterAngle(Character *character) {
    int32_t yaw;
    Vector3 facing;
    float angle;
    float half;
    const int32_t cameraYaw = ReturnCurrentFixed16Angle();
    Vector3 camera;
    camera.x = -CalculateFixedSine(((uint32_t)(cameraYaw)));
    camera.z = CalculateFixedCosine(((uint32_t)(cameraYaw)));
    camera.y = 0.0f;
    njUnitVector(&camera);
    yaw = MOTI_GetNodeYaw(6, MOTN_getMOTM(character));
    facing.x = CalculateFixedSine(((uint32_t)(yaw)));
    facing.z = CalculateFixedCosine(((uint32_t)(yaw)));
    facing.y = 0.0f;
    njUnitVector(&facing);
    angle = (180.0f - Vector3_InnerProduct(&camera, &facing) * 180.0f) / 2.0f;
    if (((int16_t)(yaw + cameraYaw)) < 0)
        angle = -angle;
    half = angle / 2.0f;
    if (angle > 90.0f)
        angle = half - 90.0f;
    else if (angle < -90.0f)
        angle = half + 90.0f;
    else
        angle = -angle / 2.0f;
    return ((uint16_t)(((int32_t)(angle * 8192.0f / 45.0f))));
}

void REFB_AimLight(Character *character, ReferenceBoardWork *work, uint32_t light) {
    Vector3 position;
    Vector3 eye;
    MotionInformationWork *motion;
    GetLightDirection(light, &g_refBoardSavedDirection);
    GetLightColour(light, &g_refBoardSavedColour);
    motion = MOTN_getMOTM(character);
    if (motion)
        MOTN_GetNodePosition(47, ((MotionNodeRuntime *)(motion->previousNodes)), &position);
    else
        CHAR_GetPosition(character, &position);
    CAME_GetEyePosition(&eye);
    SetLightBaseType(31, 2);
    if (work->status == 1) {
        switch (work->type) {
        case 0:
            REFB_AimDirectLight(&position, &eye, light);
            break;
        case 1:
            REFB_AimOrbitLight(&position, &eye, work->angle, light);
            break;
        case 2:
            REFB_AimOrbitLight(&position, &eye, CameraCharacterAngle(character), light);
            break;
        case 3:
            REFB_PlacePointLight(&position, &eye);
            break;
        case 4:
            REFB_PlaceOrbitPointLight(&position, &eye, work->angle);
            break;
        case 5:
            REFB_PlaceOrbitPointLight(&position, &eye, CameraCharacterAngle(character));
            break;
        }
        SetRGBStruct(light, ((const Vector4 *)(&work->retained04)));
    } else {
        const int32_t angle = g_refBoardDefaultAngle;
        switch (g_refBoardDefaultType) {
        case 0:
            REFB_AimDirectLight(&position, &eye, light);
            break;
        case 1:
            REFB_AimOrbitLight(&position, &eye, angle, light);
            break;
        case 2:
            REFB_AimOrbitLight(&position, &eye, CameraCharacterAngle(character), light);
            break;
        case 3:
            REFB_PlacePointLight(&position, &eye);
            break;
        case 4:
            REFB_PlaceOrbitPointLight(&position, &eye, angle);
            break;
        case 5:
            REFB_PlaceOrbitPointLight(&position, &eye, CameraCharacterAngle(character));
            break;
        }
        SetRGBStruct(light, &g_refBoardDefaultColour);
    }
    UpdateEffectLightsForCamera();
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void REFB_RestoreLight(uint32_t light) {
    SetRGBStruct(light, &g_refBoardSavedColour);
    SetEffectTransformByIndex(light, &g_refBoardSavedDirection);
    UpdateEffectLightsForCamera();
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1)

void REFB_FigurePose(Character *character) {
    int32_t mode;
    ReferenceBoardWork *const work = ((ReferenceBoardWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_REFB))));
    if (!work)
        return;
    if (g_refBoardActive) {
    mode = LGHT_GetMode();
    if (work->sector == 1) {
        int32_t enabled;
        if (mode == 1)
            SetLightProcessingMode(2);
        enabled = GetLightEnabled(31);
        if (!enabled) {
            lightResetSlotToDefaults(31);
            lightEnableSlot(31);
            REFB_AimLight(character, work, 31);
            work->figurePose(character);
            lightDisableSlot(31);
        } else {
            work->figurePose(character);
        }
        if (mode == 1)
            SetLightProcessingMode(mode);
        if (!enabled)
            REFB_RestoreLight(31);
        return;
    }
    if (work->mode) {
    if (mode == 1) {
        Vector3 eye;
        Vector3 head;
        Vector3 direction;
        Vector3 sun;
        float facing;
        MotionInformationWork *motion;
        CAME_GetEyePosition(&eye);
        GetLightDirection(0, &sun);
        motion = MOTN_getMOTM(character);
        if (motion)
            MOTN_GetNodePosition(47, ((MotionNodeRuntime *)(motion->previousNodes)), &head);
        else
            CHAR_GetPosition(character, &head);
        direction.x = eye.x - head.x;
        direction.y = eye.y - head.y;
        direction.z = eye.z - head.z;
        njUnitVector(&direction);
        njUnitVector(&sun);
        facing = (Vector3_InnerProduct(&direction, &sun) + 1.0f) / 2.0f;
        if (facing < 0.0f)
            facing = 0.0f;
        if (facing > 1.0f)
            facing = 1.0f;
        work->radius = SHEN_FMA(0.59999996f, work->colour.x * facing, work->colour.x);
        EnableReflectedLighting(&direction, work->radius);
        work->figurePose(character);
        DisableReflectedLighting();
    } else if (!GetLightEnabled(31)) {
        lightEnableSlot(31);
        REFB_AimLight(character, work, 31);
        work->figurePose(character);
        lightDisableSlot(31);
        REFB_RestoreLight(31);
    }
    return;
    }
    }
    work->figurePose(character);
}

void REFB_Callback(Character *character, void *payload) {
    ReferenceBoardWork *const work = ((ReferenceBoardWork *)(payload));
    const float step = 0.02142857f;
    const float maximum = 0.29999998f;
    if (work->sector == 2) {
        if (CONV_HasParticipant(character)) {
            work->colour.x += step;
            if (work->colour.x > maximum)
                work->colour.x = maximum;
            work->colour.y = work->colour.x;
            work->colour.z = work->colour.x;
            work->mode = 1;
        } else if (work->colour.x > 0.0f) {
            work->colour.x -= step;
            if (!(work->colour.x > 0.0f)) {
                work->colour.x = 0.0f;
                work->mode = 0;
            }
            work->colour.y = work->colour.x;
            work->colour.z = work->colour.x;
        }
    } else if (work->sector == 3) {
        work->colour.x += step;
        if (work->colour.x > maximum)
            work->colour.x = maximum;
        work->colour.y = work->colour.x;
        work->colour.z = work->colour.x;
        work->mode = 1;
    }
}

int32_t CONV_HasParticipant(Character *character) {
    int32_t index;
    for (index = 0; index < ((int8_t)(g_Conv.participantCount)); ++index)
        if (g_Conv.participantEntities[index] == character)
            return 1;
    return 0;
}

#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void REFB_Allocate(Character *character, int32_t mode) {
    ReferenceBoardWork *work = ((ReferenceBoardWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_REFB))));
    if (!work) {
        if (mode < 5) {
            work = ((ReferenceBoardWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_REFB), sizeof(ReferenceBoardWork), REFB_Callback)));
        } else {
            mode -= 5;
            work = ((ReferenceBoardWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_REFB), sizeof(ReferenceBoardWork), nullptr)));
#if SHENMUE_IS_S1
            CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_REFB), 0);
#else
            CHAR_SetComponentActive(character, COMPONENT_REFB, 0);
#endif
        }
        work->figurePose = CHAR_SetFigurePoseCallback(character, REFB_FigurePose);
#if SHENMUE_IS_S1
        work->status = 0;
        work->colour.x = 0.0f;
        work->colour.y = 0.0f;
        work->colour.z = 0.0f;
        work->sector = mode;
        work->mode = 0;
        work->type = 0;
#else
        {
    struct Vector4 initialValue3 = {0};
    initialValue3.x = 0.0f;
    initialValue3.y = 0.0f;
    initialValue3.z = 0.0f;
    initialValue3.w = 0.0f;
    work->colour = initialValue3;
}
        work->mode = mode;
        work->active = 0;
#endif
    } else {
#if SHENMUE_IS_S1
        work->sector = mode;
#else
        work->mode = mode;
#endif
    }
    if (mode == 2)
#if SHENMUE_IS_S1
        work->status = 1;
#else
        work->colour.x = 1.0f;
#endif
}

#endif
