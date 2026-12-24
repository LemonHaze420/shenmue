#include "shenmue_dc.h"
#include "s1/lighting_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/lght_dc.h"
#include <string.h>

SHEN_ARRAY(uint8_t, 32, g_renderLightSourceIndices) = SHEN_ZERO;

static ShenmueLightSlot g_defaultRenderLight = {
    0, 0, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 2.0f, 0.25f, 0x41000000U, {0.0f, 2.0f, 0.0f}, {0.0f, -1.0f, 0.0f}, 0x71c};

void LGHT_ApplyRenderLight(uint32_t index, ShenmueLightSlot *record) {
    float intensity;
    float magnitude;
    if (index >= 32)
        return;
    memcpy(g_renderLightSlots + index, record, sizeof(*record));
    SetLightType(index, record->modeFlags);
    if (record->colourR < 1e-05f)
        record->colourR = 0.0f;
    if (record->colourG < 1e-05f)
        record->colourG = 0.0f;
    if (record->colourB < 1e-05f)
        record->colourB = 0.0f;
    SetLightColour(index, &record->colourScale);
    SetLightRange(index, record->range);
    SetLightFalloff_sdk(index, record->range * record->falloff);
    SetLightPosition(index, record->position.x, record->position.y, record->position.z);
    SetLightDirection(index, -record->direction.x, -record->direction.y, -record->direction.z);
    SetLightAngle(index, record->coneAngle);
    intensity = record->intensity;
    if (intensity < 0.0f)
        magnitude = -intensity;
    else
        magnitude = intensity;
    if (magnitude < 0.0001f)
        SetLightIntensity_sdk(index, 0.0f);
    else
        SetLightIntensity_sdk(index, record->intensity);
    SetLightEnabled(index, record->enabled);
}

void LGHT_TaskCallback(TaskData *unused0) {
    float rangeSquared;
    Vector3 eye;
    LightCandidate candidates[128];
    int32_t count;
    int32_t slot;
    int32_t index;
    g_prevCachedGlobalLightingAdjustFlag = g_lightStateMode;
    if (!g_lightingDynamicSelectionEnabled || LGHT_GetMode() != 3) {
        int32_t index;
        for (index = 0; index < 32; ++index)
            g_renderLightSourceIndices[index] = ((uint8_t)(index));
        return;
    }
    rangeSquared = g_lightSelectionRadius * g_lightSelectionRadius;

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
        distance = (light->modeFlags & ~8U) == 2U ? 0.0f : CalculateDistanceSquaredBetweenPoints(&eye, &light->position);
        if (distance > rangeSquared)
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
        candidates[insertion].index = index;
        candidates[insertion].distance = distance;
        ++count;
    }
    if (count > ((int32_t)(g_lightSelectionCapacity)))
        count = ((int32_t)(g_lightSelectionCapacity));
    ++count;
    for (slot = 1; slot <= 28; ++slot) {
        int32_t source;
        ShenmueLightSlot *light;

        source = *((volatile int32_t *)(&candidates[slot - 1].index));
        g_renderLightSourceIndices[slot] = ((uint8_t)(source));
        light = slot < count ? g_lightSlots + candidates[slot - 1].index : &g_defaultRenderLight;
        LGHT_ApplyRenderLight(((uint32_t)(slot)), light);
    }
}

#endif
