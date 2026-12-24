#include "s1/task/map_preview_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "common/matrix_stack_dc.h"
#include "s1/task/ctrl_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

MapPreviewCallback g_mapPreviewCallback = nullptr;

void MapPreview_Draw(const Matrix4x4 *matrix) {
    g_mapPreviewCallback(matrix);
}

void MapPreview_Update(TaskData *data) {
    MapPreviewWork *const work = ((MapPreviewWork *)(data));
    if (!work->enabled) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        HLib_DelayTask(control->unknownTask, 0);
    }
    if (work->draw) {
        const Matrix4x4 *const matrix = GetMatrix(nullptr);
        Matrix4x4_Push(nullptr);
        njUnitMatrix(nullptr);
        njTranslate(nullptr, work->position.x, work->position.y, work->position.z);
        njRotateY(nullptr, work->yaw);
        MapPreview_Draw(matrix);
        Matrix4x4_Pop(1);
    }
}

Task *MapPreview_Init(int16_t queue) {
    Task *const task = HLib_EnqueueTaskWithParameter(MapPreview_Update, queue, 0, sizeof(MapPreviewWork));
    MapPreviewWork *const work = ((MapPreviewWork *)(HLib_GetTaskDataForTask(task)));
    work->enabled = 0;
    work->draw = 0;
    return task;
}

#endif
