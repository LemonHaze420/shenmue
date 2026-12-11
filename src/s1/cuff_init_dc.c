#include "shenmue_dc.h"
#include "s1/cuff_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <mathf.h>
#include <string.h>

void TEJO_Initialize() {
    TejoTaskData *work;
    PakChunkHeader *const file = ((PakChunkHeader *)(ReadFile("model/object", "TEJHI03G.MT3", SHEN_NAME_VALUE(TASK_TEJO))));
    Mt5Object *const model = PAKF_CreateModelFromChunk(file, nullptr);
    g_tejoTask = HLib_EnqueueTaskWithParameter(TEJO_Callback, 12, 0, sizeof(TejoTaskData));
    work = ((TejoTaskData *)(HLib_GetTaskDataForTask(g_tejoTask)));
    memset(work, 0, sizeof(*work));
    work->model = model;
    if (model) {
        work->segment = MT5_DetachLastLeaf(model);
        work->segmentOffset.x = work->segment->position.x;
        work->segmentOffset.y = work->segment->position.y + 0.035f;
        work->segmentOffset.z = work->segment->position.z + 0.005f;
        work->segment->position.x = 0.0f;
        work->segment->position.y = 0.0f;
        work->segment->position.z = 0.0f;
    }
}

#if SHENMUE_IS_S1
void TEJO_FreeRetainedData() {
    TejoTaskData *const work = ((TejoTaskData *)(HLib_GetTaskDataForTask(g_tejoTask)));
    HLib_FreeTaskDataDefault(*((TaskData **)(work->retainedac)));
}
#endif

#endif
