#include "shenmue_dc.h"
#include "s1/task/colb_dc.h"
#include "s1/boot_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/texture_loader_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#endif

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

void HLib_InertTaskCallback(TaskData *taskData);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void DrawColourBars(TaskData *taskData) {
    OriginalStrip *const strip = ((OriginalStrip *)(((SHEN_BYTE *)(taskData)) + 4));
    SetRenderFlags_UnmapAndDraw_0(strip, *((int32_t *)(taskData)), -5.0f);
}
#endif

struct ColourBarTaskData {
    uint32_t texture;
    OriginalStrip strip;
};

static void SetClearColourForAspectRatioBars(TaskData *unused0) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    njSetBackColor(0xff00af00, 0xffaf0000, 0xff0000af);
#endif
}

void InitColBar(TaskData *unused0) {
    void *file;
    ColourBarTaskData *data;
    Task *task;
    if (CurrentTask) {
        CurrentTask->initCallbackFnPtr = nullptr;
        CurrentTask->mainTaskCallbackFnPtr = SetClearColourForAspectRatioBars;
        CurrentTask->autoInitTaskCallbackFnPtr = nullptr;
    }

    task = HLib_EnqueueTaskWithoutParameter(
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
        DrawColourBars,
#else
        HLib_InertTaskCallback,
#endif
        15, 0);
    data = nullptr;
    if (task && !task->task_data_ptr) {
        data = ((ColourBarTaskData *)(HLib_AllocHeapMemBlock(sizeof(ColourBarTaskData), SHEN_NAME4('T', 'A', 'S', 'K'))));
        if (data) {
            HLib_EnableTokenCheck(data);
            task->task_data_ptr = ((TaskData *)(data));
        }
    }
    if (!data && task) {
        task->initCallbackFnPtr = nullptr;
        task->mainTaskCallbackFnPtr = ((TaskCallback)(&HLib_DestroyCurrentTask));
        task->autoInitTaskCallbackFnPtr = nullptr;
    }

    data->strip.flags = 0;
    data->strip.corner0 = 0xffffffff;
    data->strip.vertexCount = 0;
    data->strip.normalizedY1 = 0.0f;
    data->strip.normalizedX2 = 0.0f;
    data->strip.normalizedY3 = 0.0f;
    data->strip.normalizedX3 = 1.0f;
    data->strip.normalizedY2 = 1.0f;
    AdjustAspectRatioMatrix(&data->strip, 0, 0, 0, 1024, 512, 4);

    file = ReadFile("sprite", "COLBAR.SPR", SHEN_NAME4('C', 'O', 'L', 'B'));
    data->texture = ((uint32_t)(LoadTEXN(file)));
    HLib_FreeTaskDataDefault(((TaskData *)(file)));
}

