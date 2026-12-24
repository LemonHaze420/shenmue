#include "shenmue_dc.h"
#include "s1/task/modu_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/subtitles_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/ctrl_dc.h"

uint32_t g_moduleInputActivityFlags = 0;
int32_t g_moduleInputSuppressFrames = 0;

void MODU_Callback(TaskData * unused) {
    if (MAPCTRL_HasPendingModuleTransition()) {
        const SystemModule module = MAPCTRL_GetPendingModuleTransition(&g_sceneId, &g_areaId, &g_entryPoint);
        shenForceClearCurrentSubtitles(nullptr);
        HLib_UnpauseTaskEnqueue();
        njSetBackColor(0xff000000, 0xff000000, 0xff000000);
        HLib_UpdateTaskQueue(module, 0);
    }
}

#endif

void MODU_Script_shenRequestGameModule(ScenarioContext *context, void *rawParams) {
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    LoadGameModule(((SystemModule)(params[0])), ((int32_t)(params[1])), params[2], params[3]);
}

