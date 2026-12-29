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

#if !MATCHING
int32_t LoadSpriteTextureList(void *data, uint32_t size, int32_t *surfaces);
#endif
#endif
#define MITKCOMMAND_VALUE(name) name

void EnqueueMITK(int8_t timeOfDay, int16_t fadeFrames) {
    void *file;
    uint32_t size;
    if (g_MITK_Task)
        return;
    size = ((uint32_t)(shenOpenFile("sprite", "MEMORIES.SPR")));
    file = HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(MEMORY_LOADING_SPRITE_TOKEN));
    shenLoadFile("sprite", "MEMORIES.SPR", file, ((int32_t)(size)));
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    LoadSpriteTextureListSized(file, size, (&g_memoryLoadingIconTexHandles[0]));
#else
    LoadSpriteTextureList(file, size, (&g_memoryLoadingIconTexHandles[0]));
#endif
    HLib_FreeTaskDataDefault(((TaskData *)(file)));
    g_MITK_Task = HLib_EnqueueTaskWithoutParameter(MITK_Callback, 6, 0);
    g_memoryLoadingIconTimeOfDay = timeOfDay;
    g_memoryLoadingIconAlphaStep = fadeFrames;
    if (g_memoryLoadingIconAlphaStep <= 0)
        g_memoryLoadingIconAlphaStep = 1;
    g_memoryLoadingIconAlphaStep = ((int16_t)(256 / g_memoryLoadingIconAlphaStep));
    g_memoryLoadingIconAlpha = 0;
    g_memoryLoadingIconFadeIn = 1;
}

void MITK_StartFadeOut(int16_t fadeFrames) {
    g_memoryLoadingIconAlphaStep = fadeFrames;
    if (g_memoryLoadingIconAlphaStep <= 0)
        g_memoryLoadingIconAlphaStep = 1;
    g_memoryLoadingIconAlphaStep = ((int16_t)(256 / g_memoryLoadingIconAlphaStep));
    g_memoryLoadingIconAlpha = 255;
    g_memoryLoadingIconFadeIn = 0;
}

#endif
