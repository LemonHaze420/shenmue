#include "shenmue_dc.h"
#include "s1/render_callbacks_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/paus_dc.h"

int32_t g_renderCallbackCount = 0;
RenderCallbackEntry g_renderCallbacks[256] = SHEN_ZERO;

int32_t SubmitRenderCallback(RenderCallback callback, void *parameter) {
    callback(parameter);
    if (!(g_pauseActiveState & 0x102)) {
        const int16_t taskIndex = HLib_GetCurrentTaskIndex();
        if (taskIndex < 3 || taskIndex > 12)
            return 1;
        if (g_renderCallbackCount >= 256)
            return 0;
        g_renderCallbacks[g_renderCallbackCount].task = HLib_GetCurrentTask();
        g_renderCallbacks[g_renderCallbackCount].callback = callback;
        g_renderCallbacks[g_renderCallbackCount].parameter = parameter;
        ++g_renderCallbackCount;
    }
    return 1;
}

#if SHENMUE_IS_S1

void RemoveRenderCallbacksForParameter(const void *parameter) {
    int32_t index;
    for (index = 0; index < g_renderCallbackCount; ++index) {
        const int16_t offset = ((int16_t)(((uint32_t)(index)) * sizeof(RenderCallbackEntry)));
        RenderCallbackEntry *entry = ((RenderCallbackEntry *)(((SHEN_BYTE *)(g_renderCallbacks)) + offset));
        if (entry->parameter == parameter)
            entry->callback = nullptr;
    }
}

#endif

#endif
