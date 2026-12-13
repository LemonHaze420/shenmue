#include "shenmue_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"
#include "s1/date_time_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/came_dc.h"
#if !MATCHING
void AllocFLMW(Character *character);
#endif
#if SHENMUE_IS_DEMO
#include "s1/debug_print_dc.h"
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_DEMO
typedef CharacterNodePrefix CharacterTransformNode;
typedef MotionInformationPrefix CharacterMotionInformation;
#else
typedef CharacterNode CharacterTransformNode;
typedef MotionInformationWork CharacterMotionInformation;
#endif

#if SHENMUE_IS_DEMO
void CHAR_DrawComponentCallbacks(Character *character) {
    if (character) {
        CharacterComponentNode *component;
        for (component = character->componentList; component; component = component->next) {
            if (component->drawCallback)
                component->drawCallback(character, component + 1);
        }
    }
}

void CHAR_DrawShadow(Character *character) {
    if (character && (character->flags.value & 0x10U))
        SubmitRenderCallback(((RenderCallback)(character->processShadowCallback)), character);
}

#endif

void CASD_Allocate(Character *character) 
#if SHENMUE_IS_S1
{
    AllocFLMW(character);
}
#else
{
}
#endif

#if SHENMUE_IS_DEMO
void CHAR_SetMirrored(Character *character, int32_t mirrored) {
    if (character) {
        if (mirrored)
            character->flags.value |= 0x80U;
        else
            character->flags.value &= ~0x80U;
    }
}

#endif

void KEYR_Allocate(Character *character) {
}

void CAST_Allocate(Character *character) {
}

#if SHENMUE_IS_S1
void CAST_NoOp_0(void) {
}
#endif

#if SHENMUE_IS_DEMO
void CHAR_DrawFigure(Character *character) {
    uint32_t before;
    const volatile uint32_t *const timer = ((volatile uint32_t *)(kTimerCounterRegister));
    before = *timer;
    if (CHAR_HasMotionFlags(character, 0))
        SubmitRenderCallback(((RenderCallback)(character->figurePoseCallback)), character);
    if (character->flags.value & kCharacterComponentTiming) {
        const uint32_t elapsed = before - *timer;
        set_debug_text_position(2, CHAR_IsAlternateDebugLayout() ? 19 : 4);
        DrawText_Debug("draw %9.2f", ((float)(elapsed)) / 12.5f);
    }
}

#endif

void CLOK_Allocate(Character *character, int16_t minuteOffset) {
    int16_t *const offset = ((int16_t *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_CLOK), sizeof(int16_t), CLOK_Callback)));
    *offset = ((int16_t)(minuteOffset));
}

void CLOK_NormalizeTime(int16_t *hours, int16_t *minutes) {
    int16_t hour = *hours;
    int16_t minute = *minutes;
    while (minute < 0) {
        minute = ((int16_t)(minute + 60));
        hour = ((int16_t)(hour - 1));
    }
    while (hour < 0)
        hour = ((int16_t)(hour + 24));
    while (minute >= 60) {
        minute = ((int16_t)(minute - 60));
        hour = ((int16_t)(hour + 1));
    }
    while (hour >= 24)
        hour = ((int16_t)(hour - 24));
    *hours = hour;
    *minutes = minute;
}

void CLOK_Callback(Character *character, void *payload) {
    int16_t offset;
    int32_t sign;
    int16_t minute;
    int16_t hour;
    int32_t second;
#if SHENMUE_IS_DEMO
    Mt5Object *const model = ((Mt5Object *)(character->attachmentControl));
#else
    Mt5Object *const model = ((Mt5Object *)(character->model));
#endif
    Mt5Object *const minuteHand = shenGetNodeByChildIdx(model, 151);
    Mt5Object *const hourHand = shenGetNodeByChildIdx(model, 150);
    offset = *((const int16_t *)(payload));
    sign = offset < 0 ? -1 : 1;
    minute = ((int16_t)(offset < 0 ? -offset : offset));
    hour = 0;
    while (minute >= 60) {
        minute = ((int16_t)(minute - 60));
        hour = ((int16_t)(hour + 1));
    }
    minute = ((int16_t)(minute * sign));
    while (hour >= 24)
        hour = ((int16_t)(hour - 24));
    hour = ((int16_t)(hour * sign));
    second = ((int8_t)(g_currentDateTime.seconds));
    minute = ((int16_t)(minute + ((int8_t)(g_currentDateTime.minutes))));
    hour = ((int16_t)(hour + ((int8_t)(g_currentDateTime.hours))));
    CLOK_NormalizeTime(&hour, &minute);
    hourHand->rotation.z = ((uint16_t)(-5461 * hour - 91 * minute - second));
    minuteHand->rotation.z = ((uint16_t)(-1092 * minute - 18 * second));
}

int32_t MOTM_HasComponent(Character *character) {
    return GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM)) ? 1 : 0;
}

int32_t MOTM_IsActive(Character *character) {
    const MotionManagerWork *const manager = ((const MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    return (manager->flags & 1U) ? 1 : 0;
}

void MOTM_SetActive(Character *character, int32_t active) {
    MotionManagerWork *const manager = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    if (active)
        manager->flags |= 1U;
    else
        manager->flags &= ~1U;
}

CharacterMotionInformation *MOTN_getMOTM(Character *character) {
    MotionManagerWork *const manager = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    return manager ? &manager->motion : nullptr;
}

void CPAM_Callback(Character *character, void *param) {
    float opacity;
    Vector3 position;
    Vector3 view;
#if SHENMUE_IS_S1
    if (MOTM_HasComponent(character)) {
        if (character->viewDistance > CAME_GetTertiaryLodDistance()) {
            float opacity = character->renderOpacity - 0.049999997f;
            if (opacity < 0.0f)
                opacity = 0.0f;
            character->renderOpacity = opacity;
            return;
        }
        view = character->viewPosition;
    } else
#endif
    {
        CHAR_GetPosition(character, &position);
        Matrix4x4_TransformPoint(&position, &view);
    }
    if (view.z < 0.5f && view.z > -0.5f && view.x > -0.5f && view.x < 0.5f) {
        opacity = -(view.z * 2.0f);
        if (opacity < 0.0f)
            opacity = 0.0f;
    } else {
        opacity = character->renderOpacity + 0.049999998f;
        if (opacity > 1.0f)
            opacity = 1.0f;
    }
    character->renderOpacity = opacity;
}

void CPAM_Allocate(Character *character) {
    (&character->renderOpacity)[0] = 0.0f;
    AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_CPAM), sizeof(uint32_t), CPAM_Callback);
}

int32_t CPAM_SetEnabled(Character *character, int32_t enabled) {
    int32_t previous;
#if SHENMUE_IS_S1
    if (!character)
        return 0;
#endif
    previous = CHAR_IsComponentActive(character, SHEN_NAME_VALUE(COMPONENT_CPAM));
#if SHENMUE_IS_S1
    CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_CPAM), enabled);
#else
    CHAR_SetComponentActive(character, COMPONENT_CPAM, enabled);
#endif
    if (!enabled)
        *((float *)(((uintptr_t)(character)) + offsetof(Character, renderOpacity))) = 1.0f;
    return previous;
}

#if SHENMUE_IS_DEMO
CharacterTransformNode *CHAR_GetTransformNode(Character *character) {
    return character ? ((CharacterNodePrefix *)(&character->transformLink)) : nullptr;
}

void CHAR_GetAccumulatedDisplacement(Character *character, Vector3 *displacement) {
    if (character)
        *displacement = character->accumulatedDisplacement;
}

void CHAR_SetAccumulatedDisplacement(Character *character, const Vector3 *displacement) {
    if (character)
        character->accumulatedDisplacement = *displacement;
}

void CHAR_GetPosition(Character *character, Vector3 *position) {
    if (character)
        GetPositionForEntity_Vector3((const CharacterNodePrefix *)&character->transformLink, position);
    else {
        position->x = 0.0f;
        position->y = 0.0f;
        position->z = 0.0f;
    }
}

void CHAR_SetWorldPosition(Character *character, const Vector3 *position) {
    if (character)
        SetPositionForEntity((CharacterNodePrefix *)&character->transformLink, position);
}

void CHAR_GetWorldRotation(Character *character, Vector3i *rotation) {
    if (character)
        GetEulerAnglesForEntity((const CharacterNodePrefix *)&character->transformLink, rotation);
    else {
        rotation->x = 0;
        rotation->y = 0;
        rotation->z = 0;
    }
}

void CHAR_SetWorldRotation(Character *character, const Vector3i *rotation) {
    if (character)
        ApplyEulerAnglesToNode((CharacterNodePrefix *)&character->transformLink, rotation);
}

void CHAR_GetLocalPosition(Character *character, Vector3 *position) {
    if (character) {
        *position = character->localPosition;
    } else {
        position->x = 0.0f;
        position->y = 0.0f;
        position->z = 0.0f;
    }
}

int32_t charaGetWorldYaw(Character *character) {
    const CharacterNodePrefix *node;
    uint32_t yaw;
    if (!character)
        return 0;
    yaw = 0;
    for (node = ((const CharacterNodePrefix *)(&character->transformLink)); node; node = node->transformLink)
        yaw += ((uint32_t)(node->localRotation.y));
    return ((int16_t)(yaw));
}

void CHAR_SetWorldYaw(Character *character, int32_t yaw) {
    const CharacterNodePrefix *node;
    uint32_t localYaw;
    if (!character)
        return;
    localYaw = ((uint32_t)(yaw));
    for (node = character->transformLink; node; node = node->transformLink)
        localYaw -= ((uint32_t)(node->localRotation.y));
    character->localRotation.y = ((int16_t)(localYaw));
}

void CHAR_GetLocalRotation(Character *character, Vector3i *rotation) {
    if (character)
        *rotation = character->localRotation;
}

void CHAR_SetLocalRotation(Character *character, const Vector3i *rotation) {
    if (character)
        character->localRotation = *rotation;
}

#endif

#endif
