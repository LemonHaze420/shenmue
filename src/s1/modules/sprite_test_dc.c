#include "shenmue_dc.h"
#include "s1/modules/sprite_test_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/input_dc.h"
#include "platform/dc/sdk_dc.h"
#include <stdio.h>
#include <string.h>

static int32_t g_spriteTestTexture = 0;
static int32_t g_spriteTestCount = 0;
static int32_t g_spriteTestDelay = 0;

void SpriteTestAnimate(TaskData *parameter) {
    int32_t x;
    int32_t y;
    int32_t size;
    SpriteTestData *const work = ((SpriteTestData *)(parameter));
    x = 320 + ((int32_t)((work->x * work->scale) * 0.01f));
    y = 240 + ((int32_t)((work->y * work->scale) * 0.01f));
    size = ((int32_t)(work->scale * 2.56f));
    AdjustAspectRatioMatrix(&work->strip, 5, x, y, size, size, 0);
    SetRenderFlags_UnmapAndDraw_0(&work->strip, g_spriteTestTexture, work->scale);
    work->scale += 1;
    if (work->scale < 80.0f)
        return;
    if (!work->fading) {
        work->alpha = 1;
        work->fading = 1;
    } else {
        work->alpha -= 0.05f;
        if (work->alpha <= 0.0f) {
            --g_spriteTestCount;
            HLib_DestroyCurrentTask();
            return;
        }
        work->strip.corner0 = (((uint32_t)(((int32_t)(work->alpha * 255)))) << 24) + 0xffffffU;
    }
}

void SpriteTestCallback(TaskData * unused) {
    char text[64];
    sprintf(text, "number : %d", ((int)(g_spriteTestCount)));
    PrintText(2, 2, text);
    if (--g_spriteTestDelay < 0 || (g_inputState.slots[0].held & 0x400) || (g_inputState.slots[0].pressedPriority & 0x200)) {
        Task *const task = HLib_EnqueueTaskWithParameter(SpriteTestAnimate, 8, 0, sizeof(SpriteTestData));
        if (task) {
            uint32_t tint;
    SpriteTestData * work;

            ++g_spriteTestCount;
            work = ((SpriteTestData *)(HLib_GetTaskDataForTask(task)));
            memset(work, 0, sizeof(*work));
            work->strip.corner0 = 0xffffffff;
            work->strip.normalizedY2 = 1;
            work->strip.normalizedX3 = 1;
            work->strip.flags |= 0x400;
            tint = RandomInt() & 255U;
            tint |= (RandomInt() & 255U) << 8;
            tint |= (RandomInt() & 255U) << 16;
            work->strip.vertexCount = tint;
            work->x = (RandomFloat() - 0.5f) * 640.0f;
            work->y = (RandomFloat() - 0.5f) * 640.0f;
            work->scale = 1;
            work->alpha = 0;
        }
        g_spriteTestDelay = 10;
    }
}

void SpriteTestModule(TaskData * unused) {
    void *const data = ReadFile("sprite", "DC.SPR", SHEN_NAME4('T', 'E', 'S', 'T'));
    g_spriteTestTexture = LoadTEXN(data);
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
    g_spriteTestCount = 0;
    g_spriteTestDelay = 0;
    HLib_SetCurrentTaskMainCallback(SpriteTestCallback);
}

#endif
