#include "shenmue_dc.h"
#include "s1/task/mitk_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/texture_loader_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#endif
#define MITKCOMMAND_VALUE(name) name

void MITK_Callback(TaskData *taskData) {
    if (g_memoryLoadingIconFadeIn) {
        g_memoryLoadingIconAlpha += g_memoryLoadingIconAlphaStep;
        if (g_memoryLoadingIconAlpha > 255)
            g_memoryLoadingIconAlpha = 255;
    } else {
        g_memoryLoadingIconAlpha -= g_memoryLoadingIconAlphaStep;
        if (g_memoryLoadingIconAlpha < 0)
            g_memoryLoadingIconAlpha = 0;
    }
    SubmitRenderCallback(MITK_Draw, nullptr);
    if (!g_memoryLoadingIconAlpha) {
        int32_t index;
        for (index = 0; index < 18; ++index)
            ReleaseSpriteTexture(g_memoryLoadingIconTexHandles[index]);
        HLib_DestroyTask(g_MITK_Task);
        g_MITK_Task = nullptr;
    }
}


void MITK_Draw(void *unused) {
#if SHENMUE_IS_S1
    OriginalStrip strip;
    const int32_t *surface;
    const MemoryQuadLayout *layout;
    int32_t layoutIndex;
    int32_t imageIndex;
    int32_t count;
    int8_t videoMode;
    if (!g_framePresentationPermission)
        return;
    njTextureFilterMode(1);
#else
    const int32_t *surface;
    int16_t layoutIndex;
    int16_t imageIndex;
    int16_t index;
    njTextureFilterMode(2);
#endif

    switch (g_memoryLoadingIconTimeOfDay) {
    case 0:
    case 1:
        layoutIndex = 0;
        imageIndex = g_memoryLoadingIconTimeOfDay;
        break;
    case 2:
    case 3:
        layoutIndex = 4;
        imageIndex = g_memoryLoadingIconTimeOfDay;
        break;
    case 4:
    case 5:
        layoutIndex = 8;
        imageIndex = g_memoryLoadingIconTimeOfDay;
        break;
    case 6:
    case 7:
    case 8:
        layoutIndex = 12;
        imageIndex = g_memoryLoadingIconTimeOfDay - 2;
        break;
    case 9:
    case 10:
        layoutIndex = 16;
        imageIndex = g_memoryLoadingIconTimeOfDay - 2;
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        layoutIndex = 0;
        imageIndex = g_memoryLoadingIconTimeOfDay - 2;
        break;
    }
#if SHENMUE_IS_S1
    videoMode = ((int8_t)(GetVideoMode()));
    if (videoMode == 'P' || videoMode == 'V')
        layout = &kMemoryLayoutsPV[layoutIndex];
    else
        layout = &kMemoryLayouts[layoutIndex];
    surface = &g_memoryLoadingIconTexHandles[imageIndex];
    for (count = 4; count; --count, ++layout) {
        strip.flags = 0;
        strip.corner0 = 0xffffffffU;
        strip.vertexCount = 0;
        strip.normalizedX2 = 0.0f;
        strip.normalizedY1 = 0.0f;
        strip.normalizedX3 = 1.0f;
        strip.normalizedY2 = 1.0f;
        *((uint32_t *)(&strip.normalizedY3)) = 0;
        strip.corner0 = (((uint32_t)(g_memoryLoadingIconAlpha)) << 24U) | 0xffffffU;
        UILayout_BuildQuad(&strip, 5, layout->centerX, layout->centerY, 16, 16, layout->scaleX, layout->scaleY, 0);
        strip.normalizedY1 = 0.099999994f;
        strip.normalizedX2 = 0.099999994f;
        strip.normalizedY2 = 0.9f;
        strip.normalizedX3 = 0.9f;
        strip.flags |= layout->flags | 0x400U;
        SetRenderFlags_UnmapAndDraw_0(&strip, *surface, 1.0f);
    }
    njTextureFilterMode(0);
#else
    surface = &g_memoryLoadingIconTexHandles[imageIndex];
    for (index = 0; index < 4; ++index) {
        const MemoryQuadLayout *layout = &kMemoryLayouts[layoutIndex++];
        OriginalStrip strip;
        (&strip)->flags = 0;
        (&strip)->corner0 = 0xffffffffU;
        (&strip)->vertexCount = 0;
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY1 = 0.0f;
        (&strip)->normalizedX3 = 1.0f;
        (&strip)->normalizedY2 = 1.0f;
        *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
        (&strip)->corner0 = (((uint32_t)(g_memoryLoadingIconAlpha)) << 24U) | 0xffffffU;
        UILayout_BuildQuad(&strip, 5, ((int32_t)(layout->centerX)), ((int32_t)(layout->centerY)), 16, 16, layout->scaleX, layout->scaleY, 0);
        (&strip)->normalizedY1 = 0.099999994f;
        (&strip)->normalizedX2 = 0.099999994f;
        (&strip)->normalizedY2 = 0.9f;
        (&strip)->normalizedX3 = 0.9f;
        (&strip)->flags |= layout->flags | 0x400U;
        SetRenderFlags_UnmapAndDraw_0(&strip, *surface, 1.0f);
        continue;
    }
    njTextureFilterMode(0);
#endif
}
#endif
