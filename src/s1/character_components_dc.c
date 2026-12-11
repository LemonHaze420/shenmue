#include "s1/character_components_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/initialization_dc.h"
#include "s1/lighting_dc.h"
#include "s1/motion_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/obje_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

#if SHENMUE_IS_DEMO

float SPLN_GetLength(const void * unused) {
    return 0.0f;
}

void SPLN_EvaluatePosition(SplineWalkSample * unused, Vector3 * unused1) {
}

void SPLW_Callback(Character *character, void *payload) {
    float speed;
    Vector3 previous;
    Vector3 position;
    uint16_t yaw;
    SplineWalkWork *const work = ((SplineWalkWork *)(payload));
    speed = work->sample.speed;
    if (work->sample.remaining != 0.0f) {
        const float magnitude = speed < 0.0f ? -speed : speed;
        const float remaining = work->sample.remaining - magnitude;
        if (remaining < 0.0f) {
            work->sample.remaining = 0.0f;
            CHAR_SetComponentActive(character, COMPONENT_SPLW, 0);
        } else {
            work->sample.remaining = remaining;
        }
    }

    CHAR_GetLocalPosition(character, &previous);

    SPLN_EvaluatePosition(&work->sample, &position);
    yaw = Shenmue_Atan2Fixed(position.x - previous.x, position.z - previous.z);
    CHAR_SetWorldYaw(character, yaw);
    CHAR_SetWorldPosition(character, &position);
}

void SPLW_Allocate(Character *character) {
    SplineWalkWork *const work = ((SplineWalkWork *)(AllocateHeapMemoryMODL(character, COMPONENT_SPLW, sizeof(SplineWalkWork), SPLW_Callback)));
    CHAR_SetComponentActive(character, COMPONENT_SPLW, 0);
    work->owner = character;
    work->sample.path = nullptr;
    work->sample.frame = 0.0f;
    work->sample.speed = 0.0f;
    work->sample.remaining = 0.0f;
}

void FLMW_Allocate(Character * unused) {
}

#endif

void KNIF_SetLightEnabled(uint32_t enabled) {
    g_objectLightParameters.enabled = enabled;
}

#if SHENMUE_IS_DEMO
void CHAR_ApplyTransformAndScale(Character *character) {
    if (character) {
        TransformCharacterHierarchyZYX(CHAR_GetTransformNode(character));
        if (character->scale.x != 1.0f || character->scale.y != 1.0f || character->scale.z != 1.0f)
            njScale(nullptr, character->scale.x, character->scale.y, character->scale.z);
    }
}

#endif

void KNIF_DrawModel(Mt5Object *model) {
    int32_t light;
    const int32_t savedMode = LGHT_GetMode();
    if (savedMode != 2)
        SetLightProcessingMode(2);
    light = FindFreeLightSlot();
    Matrix4x4_Push(nullptr);
    PushGraphicsWorkspace();
    Matrix4x4_preTranslate(model->position.x, model->position.y, model->position.z);
    if (model->rotation.z)
        Matrix4x4_RotateAroundZ_Wrapper(model->rotation.z);
    if (model->rotation.y)
        Matrix4x4_RotateAroundY_Wrapper(model->rotation.y);
    if (model->rotation.x)
        Matrix4x4_RotateAroundX_Wrapper(model->rotation.x);
    if (model->mesh)
        DrawLitModel(model->mesh);
    {
    Mt5Object *const child = model->child;
    if (child) {
        Matrix4x4 view;
        if (light != 33) {
            lightResetSlotToDefaults(light);
            SetLightBaseType(light, g_objectLightParameters.type);
            SetRGBStruct(light, &g_objectLightParameters.colour);
            SetLightIntensity(light, g_objectLightParameters.intensity);
            SetLightDirectionVectorByIndex(light, &g_objectLightParameters.position);
            SetEffectTransformByIndex(light, &g_objectLightParameters.direction);
            SetLightFalloffRangeByIndex(light, g_objectLightParameters.range);
            SetLightFalloff(light, g_objectLightParameters.falloff);
            lightSetSlotEnabled(light, g_objectLightParameters.enabled);
            CAME_CopyViewMatrix(&view);
            Matrix4x4_Push(nullptr);
            LoadMatrix(&view);
            UpdateEffectLightsForCamera();
            MATRIX_CALL(Pop)(1);
        }
        Matrix4x4_preTranslate(child->position.x, child->position.y, child->position.z);
        if (child->rotation.z)
            Matrix4x4_RotateAroundZ_Wrapper(child->rotation.z);
        if (child->rotation.y)
            Matrix4x4_RotateAroundY_Wrapper(child->rotation.y);
        if (child->rotation.x)
            Matrix4x4_RotateAroundX_Wrapper(child->rotation.x);
        if (child->mesh)
            DrawLitModel(child->mesh);
        if (light != 33) {
            lightResetSlotToDefaults(light);
            LoadMatrix(&view);
            UpdateEffectLightsForCamera();
        }
    }
    if (savedMode != 2)
        SetLightProcessingMode(savedMode);
    MATRIX_CALL(Pop)(1);
    PopGraphicsWorkspace();
}
}

void KNIF_FigurePose(Character *character) {
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission)
        return;
    {
    Mt5Object *const model = *((Mt5Object **)(((uintptr_t)(character)) + offsetof(Character, model)));
#else
    {
    Mt5Object *const model = *((Mt5Object **)(((uintptr_t)(character)) + offsetof(Character, attachmentControl)));
#endif
    if (model) {
        Matrix4x4_Push(nullptr);
        CHAR_ApplyTransformAndScale(character);
        KNIF_DrawModel(model);
        MATRIX_CALL(Pop)(1);
    }
}
}

void KNIF_Initialize(Character *character) {
    CHAR_SetFigurePoseCallback(character, KNIF_FigurePose);
}

void KNIF_SetLightType(uint32_t type) {
    g_objectLightParameters.type = type;
}

void KNIF_SetLightColour(const Vector4 *colour) {
    g_objectLightParameters.colour = *colour;
}

void KNIF_SetLightIntensity(float intensity) {
    g_objectLightParameters.intensity = intensity;
}

void KNIF_SetLightPosition(const Vector4 *position) {
    g_objectLightParameters.position.x = position->x;
    g_objectLightParameters.position.y = position->y;
    g_objectLightParameters.position.z = position->z;
    g_objectLightParameters.range = position->w;
}

void KNIF_SetLightDirection(const Vector4 *direction) {
    g_objectLightParameters.direction.x = direction->x;
    g_objectLightParameters.direction.y = direction->y;
    g_objectLightParameters.direction.z = direction->z;
    g_objectLightParameters.position.x = direction->w;
}

void KNIF_SetLightRange(float range) {
    g_objectLightParameters.range = range;
}

void KNIF_SetLightFalloff(float falloff) {
    g_objectLightParameters.falloff = falloff;
}

#endif
