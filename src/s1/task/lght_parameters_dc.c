#include "shenmue_dc.h"
#include "s1/lighting_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"

#if SHENMUE_IS_DEMO
int32_t g_lightStateMode = 0;
ShenmueLightSlot g_lightSlots[128] = {0};
ShenmueLightSlot g_renderLightSlots[32] = {0};
ShenmueLightSlot *g_lightRenderSlots = g_renderLightSlots;
#else
int32_t g_prevCachedGlobalLightingAdjustFlag = 0;
#endif
Vector4 g_sceneLightingBaseColour = SHEN_ZERO;

void SetLightProcessingMode(int32_t mode) {
    g_lightStateMode = mode;
    if (mode == 1)
        SetLightProcessingEnabled(0);
    else
        SetLightProcessingEnabled(1);
}

void UpdateEffectLightsForCamera() {
    CommitLightState();
}

void LGHT_TrialColourModeNullsub(uint32_t unused, uint32_t unused1) {
}

void LGHT_TrialIntensityModeNullsub(uint32_t unused, uint32_t unused1) {
}

void LGHT_TrialDirectionModeNullsub(uint32_t unused, uint32_t unused1) {
}

void SetLightSpecialFlag(uint32_t index, uint32_t enabled) {
#if SHENMUE_IS_DEMO
    if (index < 128)
        SetLightTypeOrFlagsByIndex(index, enabled ? g_lightSlots[index].modeFlags | 8U : g_lightSlots[index].modeFlags & ~8U);
#else
    if (index < 128) {
        if (enabled)
            g_lightSlots[index].modeFlags |= 8U;
        else
            g_lightSlots[index].modeFlags &= ~8U;
        if (index < 32) {
            g_renderLightSlots[index].modeFlags = g_lightSlots[index].modeFlags;
            SetLightType(index, g_renderLightSlots[index].modeFlags);
        }
    }
#endif
}

int32_t FindFreeLightSlot() {
    int32_t index;
    switch (g_lightStateMode) {
    case 1:
        if (GetLightEnabled(0) == 0)
            return 0;
        break;
    case 2:
    case 3:
        for (index = 0; index < 32; ++index) {
            if (GetLightEnabled(index) == 0)
                return index;
        }
        break;
    }
    return 33;
}

void ResetGlobalSceneLighting() {
    const float value = 0.29999998f;
    Vector4 colour;
    colour.x = value;
    colour.y = value;
    colour.z = value;
    colour.w = value;
    lightSetGlobalSceneLighting(&colour);
}

float GetLightRange(uint32_t index) {
#if SHENMUE_IS_S1
    if (index < 128)
        return g_lightSlots[index].range;
    return 0.0f;
#else
    return index < 128 ? g_lightSlots[index].range : 0.0f;
#endif
}

float GetLightFalloff(uint32_t index) {
    if (index < 128)
        return g_lightSlots[index].falloff;
    return 0.0f;
}

int32_t GetLightSpecialFlag(uint32_t index) {
    return index < 128 ? ((int32_t)(g_lightSlots[index].modeFlags & 8U)) : 0;
}

#if SHENMUE_IS_DEMO
void lightSetSlotEnabled(uint32_t index, uint32_t enabled) {
    if (index < 128 && (enabled == 0 || enabled == 1)) {
        g_lightSlots[index].enabled = ((int32_t)(enabled));
        if (index < 32) {
            g_renderLightSlots[index].enabled = ((int32_t)(enabled));
            SetLightEnabled(index, g_renderLightSlots[index].enabled);
        }
    }
}
#else
void lightSetSlotEnabled(uint32_t index, uint32_t enabled) {
    if (index < 128) {
        switch (enabled) {
        case 0:
        case 1:
            g_lightSlots[index].enabled = (int32_t)enabled;
            if (index < 32)
                g_renderLightSlots[index].enabled = (int32_t)enabled;
            if (index < 32)
                SetLightEnabled(index, g_renderLightSlots[index].enabled);
            break;
        }
    }
}
#endif

void SetLightTypeOrFlagsByIndex(uint32_t index, uint32_t mode) {
    if (index < 128) {
        g_lightSlots[index].modeFlags = mode;
        if (index < 32) {
            g_renderLightSlots[index].modeFlags = mode;
            SetLightType(index, mode);
        }
    }
}

void SetLightBaseType(uint32_t index, uint32_t mode) {
    int32_t special;
    if (index >= 128 || ((int32_t)(mode)) >= 5)
        return;
    special = GetLightSpecialFlag(index);
    g_lightSlots[index].modeFlags = mode;
#if SHENMUE_IS_DEMO
    g_lightSlots[index].modeFlags = special ? g_lightSlots[index].modeFlags | 8U : g_lightSlots[index].modeFlags & ~8U;
    if (index < 32) {
        g_renderLightSlots[index].modeFlags = g_lightSlots[index].modeFlags;
        SetLightType(index, g_renderLightSlots[index].modeFlags);
    }
#else
    SetLightSpecialFlag(index, special);
#endif
}

void SetLightFalloff(uint32_t index, float falloff) {
#if !SHENMUE_IS_DEMO
    if (falloff < 0.01f)
        falloff = 0.01f;
#endif
    if (index < 128) {
        float *const slotFalloff = &g_lightSlots[index].falloff;
        *slotFalloff = falloff;
        if (index < 32) {
            float range;
            float *const renderFalloff = &g_renderLightSlots[index].falloff;
            *renderFalloff = falloff;
            range = GetLightRange(index);
            SetLightFalloff_sdk(index, falloff * range);
        }
    }
}

void SetLightFalloffByRef(uint32_t index, const float *falloff) {
    SetLightFalloff(index, *falloff);
}

void SetLightFalloffRangeByIndex(uint32_t index, float range) {
    if (index < 128) {
#if !SHENMUE_IS_DEMO
        if (range < 0.01f)
            range = 0.01f;
#endif
        g_lightSlots[index].range = range;
        if (index < 32) {
            g_renderLightSlots[index].range = range;
            SetLightRange(index, range);
        }
        SetLightFalloff(index, GetLightFalloff(index));
    }
}

void SetLightDirectionVectorByIndex(uint32_t index, const Vector3 *position) {
    if (index < 128) {
#if SHENMUE_IS_DEMO
        g_lightSlots[index].position = *position;
#else
        Vector3 *const slotPosition = &g_lightSlots[index].position;
        slotPosition->x = position->x;
        slotPosition->y = position->y;
        slotPosition->z = position->z;
#endif
        if (index < 32) {
#if SHENMUE_IS_DEMO
            g_renderLightSlots[index].position = g_lightSlots[index].position;
            SetLightPosition(index, g_lightSlots[index].position.x, g_lightSlots[index].position.y, g_lightSlots[index].position.z);
#else
            g_renderLightSlots[index].position = g_lightSlots[index].position;
            SetLightPosition(index, slotPosition->x, slotPosition->y, slotPosition->z);
#endif
        }
    }
}

void SetEffectTransformByIndex(uint32_t index, const Vector3 *direction) {
#if SHENMUE_IS_DEMO
    if (index < 128) {
        g_lightSlots[index].direction = *direction;
        if (index < 32) {
            g_renderLightSlots[index].direction = g_lightSlots[index].direction;
            SetLightDirection(index, -g_lightSlots[index].direction.x, -g_lightSlots[index].direction.y, -g_lightSlots[index].direction.z);
        }
    }
#else
    if (index < 128) {
        Vector3 *const target = &g_lightSlots[index].direction;
        target->x = direction->x;
        target->y = direction->y;
        target->z = direction->z;
        if (index < 32) {
            g_renderLightSlots[index].direction = g_lightSlots[index].direction;
            SetLightDirection(index, -target->x, -target->y, -target->z);
        }
    }
#endif
}

void SetLightAngleByIndex(uint32_t index, int32_t angle) {
    if (index < 128) {
        g_lightSlots[index].coneAngle = angle;
        if (index < 32) {
            g_renderLightSlots[index].coneAngle = angle;
            SetLightAngle(index, angle);
        }
    }
}

void lightResetSlotToDefaults(uint32_t index) {
    if (index == 0 && g_lightStateMode == 1) {
        lightSetSlotEnabled(index, 1);
        SetLightTypeOrFlagsByIndex(index, 2);
    } else {
        lightSetSlotEnabled(index, 0);
        SetLightTypeOrFlagsByIndex(index, 0);
    }
    SetRGBStruct(index, (const Vector4 *)&kDefaultLightSlot.colourScale);
    SetLightIntensity(index, 1.0f);
    SetLightFalloffRangeByIndex(index, 2.0f);
    SetLightFalloff(index, 0.25f);
    SetLightDirectionVectorByIndex(index, &kDefaultLightSlot.position);
    SetEffectTransformByIndex(index, &kDefaultLightSlot.direction);
    SetLightAngleByIndex(index, 0x71c);
}

void shenSetLightingMode(int32_t mode) {
    uint32_t index;
    g_lightStateMode = 0;
    ResetGlobalSceneLighting();
    for (index = 0; index < 128; index++)
        lightResetSlotToDefaults(index);
    g_lightStateMode = mode;
    if (mode == 1) {
        lightResetSlotToDefaults(0);
        SetLightProcessingEnabled(0);
    } else {
        SetLightProcessingEnabled(1);
    }
}

int32_t LGHT_GetMode() {
    return g_lightStateMode;
}

void lightEnableDefaultSlot(uint32_t index) {
    lightResetSlotToDefaults(index);
    SetLightBaseType(index, 1);
    lightSetSlotEnabled(index, 1);
}

void lightEnableDirLight(uint32_t index, const Vector3 *direction) {
    lightResetSlotToDefaults(index);
    SetLightBaseType(index, 2);
    SetEffectTransformByIndex(index, direction);
    lightSetSlotEnabled(index, 1);
}

void lightEnablePointLightAt(uint32_t index, const Vector3 *position) {
    lightResetSlotToDefaults(index);
    SetLightBaseType(index, 3);
    SetLightDirectionVectorByIndex(index, position);
    lightSetSlotEnabled(index, 1);
}

void lightEnableSpotLight(uint32_t index, const Vector3 *position, const Vector3 *direction) {
    lightResetSlotToDefaults(index);
    SetLightBaseType(index, 4);
    SetLightDirectionVectorByIndex(index, position);
    SetEffectTransformByIndex(index, direction);
    lightSetSlotEnabled(index, 1);
}

void LGHT_ApplyLightRecord(uint32_t index, ShenmueLightSlot *record) {
#if SHENMUE_IS_DEMO
    Vector4 colour;
#endif
    SetLightTypeOrFlagsByIndex(index, record->modeFlags);
#if SHENMUE_IS_DEMO
    {
    struct Vector4 initialValue0 = {0};
    initialValue0.x = record->colourScale;
    initialValue0.y = record->colourR;
    initialValue0.z = record->colourG;
    initialValue0.w = record->colourB;
    colour = initialValue0;
}
    SetRGBStruct(index, &colour);
#else
    SetRGBStruct(index, ((const Vector4 *)(&record->colourScale)));
#endif
    if (record->intensity == 0.0f)
        record->intensity = 1.0f;
    SetLightIntensity(index, record->intensity);
    SetLightFalloffRangeByIndex(index, record->range);
    {
        const float *const falloff = &record->falloff;
        SetLightFalloff(index, *falloff);
    }
    SetLightDirectionVectorByIndex(index, &record->position);
    SetEffectTransformByIndex(index, &record->direction);
    SetLightAngleByIndex(index, record->coneAngle);
    lightSetSlotEnabled(index, ((uint32_t)(record->enabled)));
}

void lightSetGlobalSceneLighting(const Vector4 *colour) {
    g_sceneLightingBaseColour.x = colour->x;
    g_sceneLightingBaseColour.y = colour->y;
    g_sceneLightingBaseColour.z = colour->z;
    g_sceneLightingBaseColour.w = colour->w;
    SetAmbientLight(&g_sceneLightingBaseColour);
}

void GetGlobalSceneLighting(Vector4 *colour) {
    colour->x = g_sceneLightingBaseColour.x;
    colour->y = g_sceneLightingBaseColour.y;
    colour->z = g_sceneLightingBaseColour.z;
    colour->w = g_sceneLightingBaseColour.w;
}

int32_t GetLightEnabled(uint32_t lightIndex) {
    return lightIndex < 128 ? g_lightSlots[lightIndex].enabled : 3;
}

uint32_t GetLightBaseType(uint32_t lightIndex) {
    return lightIndex < 128 ? g_lightSlots[lightIndex].modeFlags & ~8U : 6U;
}

void GetLightDirection(uint32_t lightIndex, Vector3 *direction) {
#if SHENMUE_IS_DEMO
    if (lightIndex < 128)
        *direction = g_lightSlots[lightIndex].direction;
#else
    if (lightIndex < 128) {
        const Vector3 *const source = &g_lightSlots[lightIndex].direction;
        direction->x = source->x;
        direction->y = source->y;
        direction->z = source->z;
    }
#endif
}

void GetLightPosition(uint32_t lightIndex, Vector3 *position) {
#if SHENMUE_IS_DEMO
    if (lightIndex < 128)
        *position = g_lightSlots[lightIndex].position;
#else
    if (lightIndex < 128) {
        const Vector3 *const source = &g_lightSlots[lightIndex].position;
        position->x = source->x;
        position->y = source->y;
        position->z = source->z;
    }
#endif
}

#if SHENMUE_IS_DEMO
void SetRGBStruct(uint32_t lightIndex, const Vector4 *colour) {
    ShenmueLightSlot *slot;
    if (lightIndex >= 128)
        return;
    slot = &(g_lightSlots[lightIndex]);
    slot->colourScale = colour->x;
    slot->colourR = colour->y;
    slot->colourG = colour->z;
    slot->colourB = colour->w;
    if (lightIndex < 32) {
        ShenmueLightSlot *render = &(g_renderLightSlots[lightIndex]);
        render->colourScale = slot->colourScale;
        render->colourR = slot->colourR;
        render->colourG = slot->colourG;
        render->colourB = slot->colourB;
        SetLightColour(lightIndex, &render->colourScale);
    }
}
#else
void SetRGBStruct(uint32_t lightIndex, const Vector4 *colour) {
    if (lightIndex < 128) {
        g_lightSlots[lightIndex].colourScale = colour->x;
        if (colour->y < 1e-05f)
            g_lightSlots[lightIndex].colourR = 0.0f;
        else
            g_lightSlots[lightIndex].colourR = colour->y;
        if (colour->z < 1e-05f)
            g_lightSlots[lightIndex].colourG = 0.0f;
        else
            g_lightSlots[lightIndex].colourG = colour->z;
        if (colour->w < 1e-05f)
            g_lightSlots[lightIndex].colourB = 0.0f;
        else
            g_lightSlots[lightIndex].colourB = colour->w;
        if (lightIndex < 32) {
            *(Vector4 *)&g_renderLightSlots[lightIndex].colourScale = *(Vector4 *)&g_lightSlots[lightIndex].colourScale;
            SetLightColour(lightIndex, &g_renderLightSlots[lightIndex].colourScale);
        }
    }
}
#endif

void GetLightColour(uint32_t lightIndex, Vector4 *colour) {
    if (lightIndex < 128) {
#if SHENMUE_IS_DEMO
        const ShenmueLightSlot *slot = &(g_lightSlots[lightIndex]);
        {
    struct Vector4 initialValue1 = {0};
    initialValue1.x = slot->colourScale;
    initialValue1.y = slot->colourR;
    initialValue1.z = slot->colourG;
    initialValue1.w = slot->colourB;
    *colour = initialValue1;
}
#else
        colour->x = g_lightSlots[lightIndex].colourScale;
        colour->y = g_lightSlots[lightIndex].colourR;
        colour->z = g_lightSlots[lightIndex].colourG;
        colour->w = g_lightSlots[lightIndex].colourB;
#endif
    }
}

void SetLightIntensity(uint32_t lightIndex, float intensity) {
    if (lightIndex < 128) {
        g_lightSlots[lightIndex].intensity = intensity;
        if (lightIndex < 32) {
            g_renderLightSlots[lightIndex].intensity = intensity;
#if SHENMUE_IS_DEMO
            SetLightIntensity_sdk(lightIndex, g_renderLightSlots[lightIndex].intensity);
#else
            if ((g_renderLightSlots[lightIndex].intensity < 0.0f ? -g_renderLightSlots[lightIndex].intensity : g_renderLightSlots[lightIndex].intensity) < 0.0001f)
                SetLightIntensity_sdk(lightIndex, 0.0f);
            else
                SetLightIntensity_sdk(lightIndex, g_renderLightSlots[lightIndex].intensity);
#endif
        }
    }
}

float GetLightIntensity(uint32_t lightIndex) {
    if (lightIndex < 128)
        return g_lightSlots[lightIndex].intensity;
    return 0.0f;
}

#if !SHENMUE_IS_DEMO
void SetRenderLightColour(uint32_t lightIndex, const Vector4 *colour) {
    if (lightIndex < 32) {
        g_renderLightSlots[lightIndex].colourScale = colour->x;
        g_renderLightSlots[lightIndex].colourR = colour->y;
        g_renderLightSlots[lightIndex].colourG = colour->z;
        g_renderLightSlots[lightIndex].colourB = colour->w;
        SetLightColour(lightIndex, &g_renderLightSlots[lightIndex].colourScale);
    }
}

void LGHT_SetRenderIntensity(uint32_t lightIndex, float intensity) {
    if (lightIndex < 32) {
        g_renderLightSlots[lightIndex].intensity = intensity;
        SetLightIntensity_sdk(lightIndex, g_renderLightSlots[lightIndex].intensity);
    }
}

float GetRenderLightIntensity(uint32_t lightIndex) {
    if (lightIndex < 32)
        return g_renderLightSlots[lightIndex].intensity;
    return 0.0f;
}

float GetRenderLightRange(uint32_t index) {
    if (index < 32)
        return g_renderLightSlots[index].range;
    return 0.0f;
}

float GetRenderLightFalloff(uint32_t index) {
    if (index < 32)
        return g_renderLightSlots[index].falloff;
    return 0.0f;
}

void SetRenderLightDirection(uint32_t index, const Vector3 *direction) {
    if (index < 32) {
        Vector3 *const target = &g_renderLightSlots[index].direction;
        target->x = direction->x;
        target->y = direction->y;
        target->z = direction->z;
        SetLightDirection(index, -target->x, -target->y, -target->z);
    }
}
#endif

void lightEnableSlot(uint32_t index) {
    lightSetSlotEnabled(index, 1);
}

void lightDisableSlot(uint32_t index) {
    lightSetSlotEnabled(index, 0);
}

#endif
