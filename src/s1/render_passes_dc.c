#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/screen_space_dc.h"
#include "platform/dc/ninja_dc.h"
#include "platform/dc/screen_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

int32_t g_dbg_draw_enabled = 0;
int32_t g_is_busy_transform = 0;

#if SHENMUE_IS_S1
void CVWK_NoOp_0() {
}
#endif

void InitializeMapRenderState() {
    g_dbg_draw_enabled = 0;
#if SHENMUE_IS_S1
    SetModelCullMode(0);
#else
    g_is_busy_transform = 0;
#endif
}

#endif
