#if !defined(__cplusplus) && !defined(SHENMUE_S1_RENDER_CALLBACKS_DC_HPP)
#define SHENMUE_S1_RENDER_CALLBACKS_DC_HPP
#include "s1/hlib_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

typedef void (*RenderCallback)(void *);
struct RenderCallbackEntry {
    Task *task;
    RenderCallback callback;
    void *parameter;
};

extern int32_t g_renderCallbackCount;
extern RenderCallbackEntry g_renderCallbacks[256];
int32_t SubmitRenderCallback(RenderCallback callback, void *parameter);
#if SHENMUE_IS_S1
void RemoveRenderCallbacksForParameter(const void *parameter);
#endif

#endif

#endif
