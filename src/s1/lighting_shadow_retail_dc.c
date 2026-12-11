#include "shenmue_dc.h"
#include "s1/lighting_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"

Vector4 g_savedSceneLighting = SHEN_ZERO;
Vector4 g_savedLightColours[32] = SHEN_ZERO;

static int32_t g_savedShadowLightMode = 0;

int32_t GetRenderLightEnabled(uint32_t index) {
    return index < 32 ? g_renderLightSlots[index].enabled : 3;
}

uint32_t GetRenderLightBaseType(uint32_t index) {
    return index < 32 ? g_renderLightSlots[index].modeFlags & ~8U : 6U;
}

void GetRenderLightPosition(uint32_t index, Vector3 *position) {
    if (index < 32) {
        const Vector3 *const source = &g_renderLightSlots[index].position;
        position->x = source->x;
        position->y = source->y;
        position->z = source->z;
    }
}

void GetRenderLightDirection(uint32_t index, Vector3 *direction) {
    if (index < 32) {
        const Vector3 *const source = &g_renderLightSlots[index].direction;
        direction->x = source->x;
        direction->y = source->y;
        direction->z = source->z;
    }
}

void GetRenderLightColour(uint32_t index, Vector4 *colour) {
    if (index < 32) {
        colour->x = g_renderLightSlots[index].colourScale;
        colour->y = g_renderLightSlots[index].colourR;
        colour->z = g_renderLightSlots[index].colourG;
        colour->w = g_renderLightSlots[index].colourB;
    }
}

uint32_t LGHT_GetShadowSourceIndex(uint32_t rank) noexcept {
    return rank < 32 ? g_renderLightSourceIndices[rank] : 33U;
}

void DisableLightingForShadow() {
    Vector4 black = SHEN_ZERO;
    uint32_t index;
    g_savedShadowLightMode = g_lightStateMode;
    SetLightProcessingMode(1);
    GetGlobalSceneLighting(&g_savedSceneLighting);
    lightSetGlobalSceneLighting(&black);
    for (index = 0; index < 32; index += 2) {
        GetRenderLightColour(index, &g_savedLightColours[index]);
        SetRGBStruct(index, &black);
        GetRenderLightColour(index + 1, &g_savedLightColours[index + 1]);
        SetRGBStruct(index + 1, &black);
    }
    CommitLightState();
}

void RestoreLightingAfterShadow() {
    uint32_t index;
    SetLightProcessingMode(g_savedShadowLightMode);
    lightSetGlobalSceneLighting(&g_savedSceneLighting);
    for (index = 0; index < 32; index += 2) {
        SetRGBStruct(index, &g_savedLightColours[index]);
        SetRGBStruct(index + 1, &g_savedLightColours[index + 1]);
    }
    CommitLightState();
}

#endif
