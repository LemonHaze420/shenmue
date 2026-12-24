#include "shenmue_dc.h"
#include "s1/modules/intro_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/boot_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/sond_dc.h"
#include "platform/dc/sdk_dc.h"

void FreeAllTextureResources();
void SetFilmFade(Task *task, int32_t mode, uint32_t frames);
int32_t g_introScript = 0;
int32_t g_introActivity = 0;

static void IntroStartImage(TaskData *parameter);

static void IntroFinish(TaskData * unused) {
    njSetBackColor(0xff000000, 0xff000000, 0xff000000);
    g_introScript = 1;
    SOND_StopCdAudio();
    g_introActivity = 2;
    HLib_UpdateTaskQueue(Display, 0);
}

#if SHENMUE_IS_DEMO
void INTRO_NoOp_0(void) {
}
#endif

static void IntroAdvanceImage(TaskData *parameter) {
    IntroModuleState *const work = ((IntroModuleState *)(((ModuleTaskData *)(parameter))->data));
    work->image = *work->script++;
    if (work->image < 0)
        IntroFinish(parameter);
    else
        HLib_SetCurrentTaskMainCallback(IntroStartImage);
}

static void IntroWaitImage(TaskData *parameter) {
    IntroModuleState *const work = ((IntroModuleState *)(((ModuleTaskData *)(parameter))->data));
    if (--work->delay < 0) {
        SetFilmFade(work->film, 1, 31);
        HLib_SetCurrentTaskMainCallback(IntroAdvanceImage);
        HLib_DelayCurrentTask(31);
    }
}

static void IntroStartImage(TaskData *parameter) {
    IntroModuleState *const work = ((IntroModuleState *)(((ModuleTaskData *)(parameter))->data));
    work->tintMode = -1;
    switch (work->image) {
    case 0:
        work->delay = 300;
        njSetBackColor(0xff000000, 0xff000000, 0xff000000);
        break;
    case 2:
        work->delay = 120;
        njSetBackColor(0xffb2b2b2, 0xffb2b2b2, 0xffb2b2b2);
        break;
    case 3:
        work->delay = 180;
        njSetBackColor(0xffffffff, 0xffffffff, 0xffffffff);
        SOND_PlayCdAudio(0xf0004, 0);
        break;
    case 1:
    case 4:
        work->delay = 120;
        njSetBackColor(0xffffffff, 0xffffffff, 0xffffffff);
        break;
    default:
        work->delay = 180;
        njSetBackColor(0xffffffff, 0xffffffff, 0xffffffff);
        break;
    }
    SetFilmFade(work->film, 0, 31);
    HLib_SetCurrentTaskMainCallback(IntroWaitImage);
    HLib_DelayCurrentTask(31);
}

static void IntroDrawSprites(TaskData *parameter) {
    int32_t width;
    int32_t height;
    int32_t y;
    IntroSpriteState *const sprites = ((IntroSpriteState *)(parameter));
    ModuleTaskData *const parent = ((ModuleTaskData *)(HLib_GetTaskDataForTask(CurrentTask->parent)));
    const IntroModuleState *const work = ((const IntroModuleState *)(parent->data));
    if (work->tintMode == 2) {
        uint32_t tint = (sprites->tint & 255U) - work->tintStep;
        if (tint > 0x80000000U)
            tint = 0;
        sprites->tint = 0xff000000U | tint << 16 | tint << 8 | tint;
    } else if (work->tintMode == 3) {
        uint32_t tint = (sprites->tint & 255U) + work->tintStep;
        if (tint > 255)
            tint = 255;
        sprites->tint = 0xff000000U | tint << 16 | tint << 8 | tint;
    }
    width = 256;
    height = 256;
    y = 240;
    switch (work->image) {
    case 0:
        width = 512;
        height = 512;
        break;
    case 1:
        width = 256;
        height = 128;
        break;
    case 3:
        width = 128;
        height = 128;
        break;
    case 5:
        width = 512;
        height = 32;
        y = 424;
        break;
    }
    AdjustAspectRatioMatrix(&sprites->strip, 5, 320, y, width, height, 0);
    sprites->strip.corner0 = sprites->colour;
    sprites->strip.vertexCount = sprites->tint;
    SetRenderFlags_UnmapAndDraw_0(&sprites->strip, sprites->textures[work->image], -5.0f);
    if (work->image == 5) {
        AdjustAspectRatioMatrix(&sprites->strip, 5, 320, 240, 256, 128, 0);
        SetRenderFlags_UnmapAndDraw_0(&sprites->strip, sprites->textures[1], -5.0f);
    }
}

void SetToDisplayModule(TaskData *parameter) {
    int32_t index;
    ModuleTaskData *const module = ((ModuleTaskData *)(parameter));
    IntroModuleState *const work = ((IntroModuleState *)(module->data));
    g_introActivity = 1;
    njSetBackColor(0xff000000, 0xff000000, 0xff000000);
    FreeAllTextureResources();
    if (module->previousModule == Map)
        g_introScript = 2;
    work->script = kIntroScripts[g_introScript];
    work->image = *work->script++;
    work->tintStep = 8;
    work->film = FILM_Init(8);
    work->sprites = HLib_EnqueueTaskWithParameter(IntroDrawSprites, 8, 0, sizeof(IntroSpriteState));
    HLib_DelayTask(work->sprites, 1);
    {
IntroSpriteState *const sprites = ((IntroSpriteState *)(HLib_GetTaskDataForTask(work->sprites)));
    SHEN_BYTE * data;
    SHEN_BYTE *cursor;

    sprites->colour = 0xffffff;
    sprites->tint = 0xff000000;
    data = ((SHEN_BYTE *)(ReadFile("sprite", "LOGO.SPR", TASK_LOGO)));
    cursor = data;
    for (index = 0; index < 6; ++index) {
        sprites->textures[index] = LoadTEXN(cursor);
        cursor += ((const uint32_t *)(cursor))[1];
    }
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
    sprites->strip.flags = 0;
    sprites->strip.corner0 = 0xffffffff;
    sprites->strip.vertexCount = 0;
    sprites->strip.normalizedY1 = 0;
    sprites->strip.normalizedX2 = 0;
    sprites->strip.normalizedY2 = 1;
    sprites->strip.normalizedX3 = 1;
    sprites->strip.normalizedY3 = 0;
    HLib_SetCurrentTaskMainCallback(IntroStartImage);

}
}

#endif
