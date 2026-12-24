#include "shenmue_dc.h"
#include "s1/task/drwp_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/lighting_dc.h"
#include "s1/task/came_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/drwh_dc.h"
#include "s1/task/drwo_dc.h"
#include "s1/game_display_dc.h"

#include <string.h>
#include <mathf.h>

int32_t g_characterDrawMode = 0;
int32_t g_drawMode = 0;
Task *g_DRWP_MainTask = nullptr;
int32_t g_MaxEntitiesPerType = 5;
Character *g_CEWP_Ptr_0 = nullptr;
int32_t g_bDisableGlobalLightingAdjustment = 0;
int32_t g_restoreCharacterLightMask = 0;
float g_fLightingIntensity = 0.0f;

static Vector4 g_tmpLightColour = SHEN_ZERO;
static Vector4 g_globalLightColour = SHEN_ZERO;
static Vector3 g_globalLightDirection = SHEN_ZERO;
int32_t g_characterDrawSelector = 0;


void UpdateGlobalLighting() {
    uint32_t yaw;
    g_bDisableGlobalLightingAdjustment = LGHT_GetMode();
    GetGlobalSceneLighting(&g_tmpLightColour);
    GetLightColour(0, &g_globalLightColour);
    g_fLightingIntensity = GetLightIntensity(0) * 1.5f;
    yaw = ((uint32_t)(ReturnCurrentFixed16Angle()));
    g_globalLightDirection.y = -0.70710695f;
    g_globalLightDirection.x = -(CalculateFixedSine(yaw) * 0.70710695f);
    g_globalLightDirection.z = CalculateFixedCosine(yaw) * 0.70710695f;
}

void charaEvaluateLightOverride() {
    Vector4 colour;
    if (g_bDisableGlobalLightingAdjustment != 1) {
        colour = g_tmpLightColour;
        colour.y *= 1.25f;
        colour.z *= 1.25f;
        colour.w *= 1.25f;
        lightSetGlobalSceneLighting(&colour);
        SetLightProcessingMode(1);
        lightEnableSlot(0);
        UpdateEffectLightsForCamera();
    }
}

void charaSetupLightOverride(Character *character) {
    Vector3 nearestPosition;
    Vector3 position;
    Vector3 lightPosition;
    Vector3 direction;
    Vector4 colour;
    float nearestDistance;
    int32_t nearest;
    int32_t index;
    if (g_bDisableGlobalLightingAdjustment == 1)
        return;
    g_restoreCharacterLightMask = lightDisableMaskBit(character, 2);
    CHAR_GetPosition(character, &position);
    nearestDistance = 1000000.0f;
    nearest = 0;
    for (index = 1; index < 28; ++index) {
        if (GetRenderLightEnabled(index)) {
            float distance;
            GetRenderLightPosition(index, &lightPosition);
            distance = CalculateDistanceSquaredBetweenPoints(&position, &lightPosition);
            if (distance < nearestDistance) {
                nearest = index;
                nearestDistance = distance;
                nearestPosition = lightPosition;
            }
        }
    }
    if (nearest > 0) {
        float range;
        float distance;
        float innerRange;
        float falloff;
        GetRenderLightColour(nearest, &colour);
        range = GetRenderLightRange(nearest);
        distance = SHEN_SQRT(nearestDistance);
        falloff = GetRenderLightFalloff(nearest);
        innerRange = range * falloff;
        if (!(distance > range)) {
            float intensity;
            float weight;
            float remaining;
            if (!(distance > innerRange)) {
                weight = 1.0f;
                remaining = 0.0f;
            } else {
                float amount = 1.0f - (distance - innerRange) / (range - innerRange);
                amount = amount * amount;
                weight = amount * amount;
                if (0.0f > weight)
                    weight = 0.0f;
                else if (weight > 1.0f)
                    weight = 1.0f;
                remaining = 1.0f - weight;
            }
            colour.y = SHEN_FMA(weight, colour.y, g_globalLightColour.y * remaining);
            colour.z = SHEN_FMA(weight, colour.z, g_globalLightColour.z * remaining);
            colour.w = SHEN_FMA(weight, colour.w, g_globalLightColour.w * remaining);
            intensity = SHEN_FMA(weight, GetRenderLightIntensity(nearest), g_fLightingIntensity * remaining);
            direction.x = position.x - nearestPosition.x;
            direction.y = position.y - nearestPosition.y;
            direction.z = position.z - nearestPosition.z;
            njUnitVector(&direction);
            direction.x = SHEN_FMA(weight, direction.x, g_globalLightDirection.x * remaining);
            direction.y = SHEN_FMA(weight, direction.y, g_globalLightDirection.y * remaining);
            direction.z = SHEN_FMA(weight, direction.z, g_globalLightDirection.z * remaining);
            SetRenderLightColour(0, &colour);
            LGHT_SetRenderIntensity(0, intensity);
            SetRenderLightDirection(0, &direction);
            UpdateEffectLightsForCamera();
            return;
        }
    }
    SetRenderLightColour(0, &g_globalLightColour);
    LGHT_SetRenderIntensity(0, g_fLightingIntensity);
    SetRenderLightDirection(0, &g_globalLightDirection);
    UpdateEffectLightsForCamera();
}


void charaRestoreLightOverride() {
    if (g_bDisableGlobalLightingAdjustment != 1) {
        lightDisableSlot(0);
        SetLightProcessingMode(g_bDisableGlobalLightingAdjustment);
        lightSetGlobalSceneLighting(&g_tmpLightColour);
        UpdateEffectLightsForCamera();
    }
}


int32_t SetCharacterDrawMode(uint32_t mode, int32_t value) {
    int32_t previous;
    int32_t *selected;
    switch (mode) {
    case 0:
        selected = &g_characterDrawMode;
        previous = *selected;
        *selected = value;
        break;
    case 1:
        selected = &g_drawMode;
        previous = *selected;
        *selected = value;
        break;
    default:
        previous = 0;
        break;
    }
    return previous;
}


static void RestoreCharacterLightMask(Character *character) {
    if (g_restoreCharacterLightMask)
        lightEnableMaskBit(character, 2);
}

static void DispatchHumans(DRWP_t *renderTask) {
    int32_t index;
    const DRWPEntitySlot *slot = renderTask->entitySlots;
    for (index = 0; index < renderTask->entityCount && index < g_MaxEntitiesPerType; ++index, ++slot) {
        Character *character = slot->character;
        CHAR_DrawComponentCallbacks(character);
        CHAR_DrawFigure(character);
        CHAR_DrawShadow(character);
    }
}

static void DispatchLitHumans(DRWP_t *renderTask) {
    int32_t index;
    const DRWPEntitySlot *slot = renderTask->entitySlots;
    for (index = 0; index < renderTask->entityCount && index < g_MaxEntitiesPerType; ++index, ++slot) {
        Character *character;
        charaSetupLightOverride(slot->character);
        character = slot->character;
        CHAR_DrawComponentCallbacks(character);
        CHAR_DrawFigure(character);
        CHAR_DrawShadow(character);
        RestoreCharacterLightMask(slot->character);
    }
}

static int32_t InsertHuman(Character *character, int32_t parameter) {
    DRWP_t *const work = ((DRWP_t *)(parameter));
    DRWPEntitySlot *slots;
    float renderDistance;
    int32_t insertion;
    int32_t index;
    if (!character || !work || character == g_CEWP_Ptr_0 || !MOTN_getMOTM(character) || !CHAR_HasMotionFlags(character, 0) ||
        character->renderOpacity == 0.0f)
        return 1;
    slots = work->entitySlots;
    renderDistance = character->viewPosition.z < 0.0f ? character->viewDistance : 1000.0f;
    for (insertion = 0; insertion < work->entityCount; ++insertion) {
        if (slots[insertion].renderDistance > renderDistance) {
            for (index = work->entityCount; index > insertion; --index) {
                slots[index].character = slots[index - 1].character;
                slots[index].renderDistance = slots[index - 1].renderDistance;
            }
            break;
        }
    }
    slots[insertion].character = character;
    slots[insertion].renderDistance = renderDistance;
    if (++work->entityCount > g_MaxEntitiesPerType)
        work->entityCount = g_MaxEntitiesPerType;
    ++work->acceptedCandidateCount;
    return 1;
}

static int32_t DispatchObject(Character *character, int32_t parameter) {
    if (!character || !parameter || character->entity.name != SHEN_NAME_VALUE(CHARACTER_ENTITY) || MOTN_getMOTM(character))
        return 1;
    CHAR_DrawComponentCallbacks(character);
    CHAR_DrawFigure(character);
    CHAR_DrawShadow(character);
    ++((DRWP_t *)(parameter))->frameCount;
    return 1;
}

void CharDraw_DRWP(TaskData *taskData) {
    DRWP_t *const renderTask = ((DRWP_t *)(taskData));
    g_CEWP_Ptr_0 = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!g_bShouldDraw)
        return;
    renderTask->entityCount = 0;
    renderTask->frameCount = 0;
    renderTask->acceptedCandidateCount = 0;
    UpdateGlobalLighting();
    if (g_characterDrawMode) {
        Character *character;
        charaEvaluateLightOverride();
        charaSetupLightOverride(g_CEWP_Ptr_0);
        character = g_CEWP_Ptr_0;
        CHAR_DrawComponentCallbacks(character);
        CHAR_DrawFigure(character);
        CHAR_DrawShadow(character);
        RestoreCharacterLightMask(g_CEWP_Ptr_0);
        charaRestoreLightOverride();
    } else {
        Character *character = g_CEWP_Ptr_0;
        CHAR_DrawComponentCallbacks(character);
        CHAR_DrawFigure(character);
        CHAR_DrawShadow(character);
    }
    ++renderTask->acceptedCandidateCount;
}

void CharDrawHuman_DRWH_Task_Callback(TaskData *taskData) {
    DRWP_t *renderTask;
    if (g_bShouldDraw) {
        if (g_drawMode) {
            renderTask = ((DRWP_t *)(HLib_GetTaskDataForTask(g_DRWP_MainTask)));
            ForEachCewpEntityApplyCallback(((int32_t)(renderTask)), InsertHuman, 0);
            charaEvaluateLightOverride();
            DispatchLitHumans(renderTask);
            charaRestoreLightOverride();
        } else {
            renderTask = ((DRWP_t *)(HLib_GetTaskDataForTask(g_DRWP_MainTask)));
            ForEachCewpEntityApplyCallback(((int32_t)(renderTask)), InsertHuman, 0);
            DispatchHumans(renderTask);
        }
    }
    (void)taskData;
}

void CharDrawObject_DRWO_Task_Callback(TaskData *taskData) {
    if (g_bShouldDraw) {
        const int32_t parameter = (int32_t)HLib_GetTaskDataForTask(g_DRWP_MainTask);
        ForEachCewpEntityApplyCallback(parameter, DispatchObject, 0);
    }
}

Task *DRWP_Init(int16_t queue) {
    g_DRWP_MainTask = HLib_EnqueueTaskWithParameter(CharDraw_DRWP, queue, 2, sizeof(DRWP_t));
    HLib_EnqueueTaskWithoutParameter(CharDrawHuman_DRWH_Task_Callback, queue, 2);
    HLib_EnqueueTaskWithoutParameter(CharDrawObject_DRWO_Task_Callback, queue, 2);
    if (g_DRWP_MainTask) {
        TaskData *const data = HLib_GetTaskDataForTask(g_DRWP_MainTask);
        if (data)
            memset(data, 0, sizeof(DRWP_t));
    }
    g_MaxEntitiesPerType = 5;
    g_characterDrawSelector = 0;
    g_characterDrawMode = 0;
    g_drawMode = 0;
    return g_DRWP_MainTask;
}

int32_t DRWP_SetMaximumCharacters(int32_t count) {
    const int32_t previous = g_MaxEntitiesPerType;
    g_MaxEntitiesPerType = count;
    return previous;
}

void CHAR_SetDrawSelector(int32_t selector) {
    if (selector < 4)
        g_characterDrawSelector = selector;
}

#endif
