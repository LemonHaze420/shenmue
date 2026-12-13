#include "shenmue_dc.h"
#define ENUM_VALUE(type, name) name
#include "s1/task/staf_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/boot_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/initialization_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/texture_retail_dc.h"
#include <string.h>

extern int32_t g_sceneId;

static void StaffInertCallback(TaskData *unused0) {
}

static void DrawStaffSprite(void *parameter) {
    StaffSpriteTaskData *work;
    if (!g_framePresentationPermission)
        return;
    work = ((StaffSpriteTaskData *)(parameter));
    work->strip.corner0 = (((uint32_t)(((int32_t)(work->alpha * 255.0f)))) << 24) + 0xffffffU;
    SetRenderFlags_UnmapAndDraw_0(&work->strip, work->texture, -5.0f);
}

static void StaffReturnToTitle(TaskData *unused0) {
    HLib_UpdateTaskQueue(ENUM_VALUE(SystemModule, Display), 0);
}

static void StaffWaitForExitCompletion(TaskData *parameter) {
    const StaffTaskData *work;
    if (SAVE_GetDisplayModuleState())
        return;
    work = ((const StaffTaskData *)(parameter));
    SetFilmFade(work->film, 1, 30);
    HLib_SetCurrentTaskMainCallback(StaffReturnToTitle);
    HLib_DelayCurrentTask(0x20);
}

static void StaffRequestExit(TaskData *unused0);

static void StaffBeginTitleReveal(TaskData *parameter) {
    const StaffTaskData *const work = ((const StaffTaskData *)(parameter));
    SetFilmFade(work->film, 0, 30);
    HLib_SetCurrentTaskMainCallback(StaffRequestExit);
    HLib_DelayCurrentTask(30);
}

static void StaffBeginTitleFadeOut(TaskData *parameter) {
    const StaffTaskData *const work = ((const StaffTaskData *)(parameter));
    SetFilmFade(work->film, 1, 30);
    HLib_SetCurrentTaskMainCallback(StaffBeginTitleReveal);
    HLib_DelayCurrentTask(30);
}

static void StaffTitleSpriteCallback(TaskData *parameter) {
    StaffSpriteTaskData *const work = ((StaffSpriteTaskData *)(parameter));
    if (--work->life > 0)
        SubmitRenderCallback(DrawStaffSprite, work);
}

#if defined(SHENMUE_TARGET_S1_DC_JP)
int32_t HLib_UpdateTaskQueueDefault(void) {
    return HLib_UpdateTaskQueue(4, 0);
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_EU)
int32_t HLib_UpdateTaskQueueDefault(void) {
    return HLib_UpdateTaskQueue(4, 0);
}
#endif

void StaffEndingSpriteCallback(TaskData *parameter) {
    StaffSpriteTaskData *const work = ((StaffSpriteTaskData *)(parameter));
    const StaffTaskData *const parent = ((const StaffTaskData *)(HLib_GetTaskDataForTask(CurrentTask->parent)));
    if (parent->endingQueued && work->y <= 0 && work->y >= -2)
        work->y = 0;
    else
        work->y -= 2;
    if (work->y <= -512 || parent->exitRequested) {
        ReleaseSpriteTexture(work->texture);
        HLib_DestroyCurrentTask();
        return;
    }
    AdjustAspectRatioMatrix(&work->strip, 0, work->x, work->y, work->width, work->height, 0);
    SubmitRenderCallback(DrawStaffSprite, work);
}

void StaffBeginEndFade(TaskData *parameter) {
    const StaffTaskData *const work = ((const StaffTaskData *)(parameter));
    SetFilmFade(work->film, 1, 30);
    HLib_SetCurrentTaskMainCallback(StaffBeginTitleCard);
    HLib_DelayCurrentTask(0x20);
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void STAF_NoOp_0(void) {
}
#endif

void StaffQueueSprite(TaskData *parameter) {
    StaffTaskData *const work = ((StaffTaskData *)(parameter));
    if (work->delay < 2 && work->cursor < work->end) {
        uint32_t bytes;
        Task *const task = HLib_EnqueueTaskWithParameter(StaffEndingSpriteCallback, 9, 0, sizeof(StaffSpriteTaskData));
        StaffSpriteTaskData *const sprite = ((StaffSpriteTaskData *)(HLib_GetTaskDataForTask(task)));
        memset(sprite, 0, sizeof(*sprite));
        sprite->texture = LoadTEXN(work->cursor);
        sprite->strip.corner0 = 0xffffffff;
        sprite->strip.vertexCount = 0;
        sprite->strip.normalizedY1 = 0;
        sprite->strip.normalizedX2 = 0;
        sprite->strip.normalizedY2 = 1;
        sprite->strip.normalizedX3 = 1;
        sprite->strip.normalizedY3 = 0;
        sprite->strip.flags |= 0x400U;
        sprite->x = 64;
        sprite->y = 480 - work->delay;
        sprite->width = 512;
        sprite->height = 512;
        sprite->alpha = 1;

        memcpy(&bytes, work->cursor + 4, sizeof(bytes));
        work->cursor += bytes;
        if (work->cursor >= work->end) {
            work->endingQueued = 1;
            HLib_SetCurrentTaskMainCallback(StaffBeginEndFade);
            HLib_DelayCurrentTask(0x196);
        }
    }
    work->delay = (work->delay + 2) & 0x1ff;
}

static void StaffRequestExit(TaskData *unused0) {
    SAVE_OpenDisplayModule(6);
    HLib_SetCurrentTaskMainCallback(StaffWaitForExitCompletion);
}

void StaffBeginTitleCard(TaskData *parameter) {
    StaffTaskData *const work = ((StaffTaskData *)(parameter));
    Task *task;
    StaffSpriteTaskData *sprite;
    work->exitRequested = 1;
    njSetBackColor(0xff000000, 0xff000000, 0xff000000);
    SetFilmFade(work->film, 0, 30);
    task = HLib_EnqueueTaskWithParameter(StaffTitleSpriteCallback, 9, 0, sizeof(StaffSpriteTaskData));
    sprite = ((StaffSpriteTaskData *)(HLib_GetTaskDataForTask(task)));
    memset(sprite, 0, sizeof(*sprite));
    sprite->texture = work->titleTexture;
    sprite->life = 0x7a;
    sprite->strip.flags = 0;
    sprite->strip.corner0 = 0xffffffff;
    sprite->strip.vertexCount = 0;
    sprite->strip.normalizedX2 = 0;
    sprite->strip.normalizedY1 = 0;
    sprite->strip.normalizedX3 = 1;
    sprite->strip.normalizedY2 = 1;
    sprite->strip.normalizedY3 = 0;
    sprite->strip.flags |= 0x400U;
    sprite->alpha = 1;
    AdjustAspectRatioMatrix(&sprite->strip, 10, 0x2f0, 0x1c8, 0x200, 0x40, 0);
    HLib_SetCurrentTaskMainCallback(StaffBeginTitleFadeOut);
    HLib_DelayCurrentTask(0x5a);
}

void Module_STAF(TaskData *unused0) {
    Task *film;
    Task *task;
    StaffTaskData *work;
    FreeAllTextureResources();
    film = FILM_Init(8);
    SetFilmFade(film, 0, 30);
    njSetBackColor(0xff080820, 0xff080820, 0xff080820);
    g_bDebugLog = 0;
    HLib_SetCurrentTaskMainCallback(StaffInertCallback);
    task = HLib_EnqueueTaskWithParameter(StaffQueueSprite, 8, 0, sizeof(StaffTaskData));
    work = ((StaffTaskData *)(HLib_GetTaskDataForTask(task)));
    memset(work, 0, sizeof(*work));
    work->allocation = ((SHEN_BYTE *)(LoadGzippedSpriteIntoHeapMem("sprite", "STAFF_S.GZ", TASK_STAF)));
    work->titleTexture = LoadTEXN(work->allocation);

    work->spriteBegin = work->allocation + ((const uint32_t *)(work->allocation))[1];
    work->firstSprite = work->spriteBegin;
    work->cursor = work->spriteBegin;
    work->end = work->cursor + HLib_GetAllocationSize(work->allocation) - (work->spriteBegin - work->allocation) - 0x20;
    work->delay = 0;
    work->film = film;
    SetAudioScene(((uint32_t)(g_sceneId)), 2, "rim004.snd");
    shenExecuteAICACommand(0x9a8, 0, 0);
    shenExecuteAICACommand(0x4a0, 2, 0x62);
    SAVE_Init(1);
    HLib_DelayTask(task, 0x5a);
}

#endif
