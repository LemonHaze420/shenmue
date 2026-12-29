#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/staf_dc.h"
#include "s1/task/film_dc.h"
#include "s1/boot_dc.h"
#include "s1/initialization_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/texture_loader_dc.h"
#include "platform/dc/sdk_dc.h"

#include <string.h>

void ReleaseSpriteTexture(int32_t texture);
void SetAudioScene(uint32_t, uint32_t, const char *);
int32_t sondExecuteAICACommand(uint32_t command, uint32_t argument, int32_t parameter);

static void StaffInertCallback(TaskData * unused) {
}

static void DrawStaffSprite(void *parameter) {
    StaffSpriteTaskData *const work = ((StaffSpriteTaskData *)(parameter));
    work->strip.corner0 = (((uint32_t)(((int32_t)(work->alpha * 255.0f)))) << 24) + 0xffffffU;
    SetRenderFlags_UnmapAndDraw_0(&work->strip, work->texture, 1.0f);
}

static void StaffSpriteCallback(TaskData *parameter) {
    StaffSpriteTaskData *const work = ((StaffSpriteTaskData *)(parameter));
    if (--work->life > 0) {
        if (work->alpha < 1.0f)
            work->alpha += 0.05f;
        else
            work->alpha = 1.0f;
    } else if (work->alpha > 0.0f) {
        work->alpha -= 0.05f;
    } else {
        ReleaseSpriteTexture(work->texture);
        HLib_DestroyCurrentTask();
        return;
    }
    AdjustAspectRatioMatrix(&work->strip, 0, work->x, work->y, work->width, work->height, 0);
    SubmitRenderCallback(DrawStaffSprite, work);
}

static void StaffEndingSpriteCallback(TaskData *parameter) {
    StaffSpriteTaskData *const work = ((StaffSpriteTaskData *)(parameter));
    StaffTaskData *const parent = ((StaffTaskData *)(HLib_GetTaskDataForTask(CurrentTask->parent)));
    if (parent->endingQueued)
        work->y -= 2;
    else
        work->y = 0;
    if (work->y <= -512) {
        ReleaseSpriteTexture(work->texture);
        HLib_DestroyCurrentTask();
        return;
    }
    AdjustAspectRatioMatrix(&work->strip, 0, work->x, work->y, work->width, work->height, 0);
    SubmitRenderCallback(DrawStaffSprite, work);
}

static StaffSpriteTaskData *AllocateStaffSprite(TaskCallback callback, void *texture) {
    Task *const task = HLib_EnqueueTaskWithParameter(callback, 9, 0, sizeof(StaffSpriteTaskData));
    StaffSpriteTaskData *const work = ((StaffSpriteTaskData *)(HLib_GetTaskDataForTask(task)));
    memset(work, 0, sizeof(*work));
    work->texture = LoadTEXN(texture);
    work->strip.corner0 = 0xffffffff;
    work->strip.normalizedY2 = 1;
    work->strip.normalizedX3 = 1;
    work->strip.flags |= 0x400;
    work->x = 64;
    work->width = 512;
    work->height = 512;
    return work;
}

static void StaffQueueEndingSprite(TaskData *parameter) {
    StaffTaskData *const work = ((StaffTaskData *)(parameter));
    if (work->delay < 2 && work->cursor < work->end) {
        uint32_t bytes;
        StaffSpriteTaskData *const sprite = AllocateStaffSprite(StaffEndingSpriteCallback, work->cursor);
        sprite->y = 480 - work->delay;
        sprite->alpha = 1;

        memcpy(&bytes, work->cursor + 4, sizeof(bytes));
        work->cursor += bytes;
        if (work->cursor >= work->end)
            work->endingQueued = 1;
    }
    work->delay = (work->delay + 2) & 511;
}

static void StaffQueueSprite(TaskData *parameter) {
    uint32_t bytes;
    StaffTaskData *const work = ((StaffTaskData *)(parameter));
    if (--work->delay > 0)
        return;
    {
StaffSpriteTaskData *const sprite = AllocateStaffSprite(StaffSpriteCallback, work->cursor);
    sprite->life = 158;
    work->delay = 170;

    memcpy(&bytes, work->cursor + 4, sizeof(bytes));
    work->cursor += bytes;
    if (work->cursor >= work->end) {
        HLib_FreeTaskDataDefault(((TaskData *)(work->firstSprite)));
        work->cursor = work->secondSprite;
        work->end = work->cursor + HLib_GetAllocationSize(work->cursor);
        HLib_SetCurrentTaskMainCallback(StaffQueueEndingSprite);
        HLib_DelayCurrentTask(30);
    }

}
}

void Module_STAF(TaskData * unused) {
    const ColourBlendPair fade= {{255}, {0}, 30};
    Task *const film = FILM_Init(8);
    RegisterFadeForTask(film, &fade);
    njSetBackColor(0xff080820, 0xff080820, 0xff080820);
    g_bDebugLog = 0;
    HLib_SetCurrentTaskMainCallback(StaffInertCallback);
    {
Task *const task = HLib_EnqueueTaskWithParameter(StaffQueueSprite, 8, 0, sizeof(StaffTaskData));
    StaffTaskData *const work = ((StaffTaskData *)(HLib_GetTaskDataForTask(task)));
    memset(work, 0, sizeof(*work));
    work->cursor = ((SHEN_BYTE *)(ReadFile("sprite", "STAFF1.SPR", TASK_STAF)));
    work->secondSprite = ((SHEN_BYTE *)(ReadFile("sprite", "STAFF2.SPR", TASK_STAF)));
    work->firstSprite = work->cursor;
    work->end = work->cursor + HLib_GetAllocationSize(work->cursor);
    work->delay = 0;
    SetAudioScene(80, 2, "rim004.snd");
    sondExecuteAICACommand(0x9a8, 0, 0);
    sondExecuteAICACommand(0x4a0, 2, 86);
    HLib_DelayTask(task, 90);

}
}

#endif
