#include "shenmue_dc.h"
#include "s1/task/frontend_state_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

Task *g_cdttTask = nullptr;
SHEN_ARRAY(int32_t, 30, g_cdttLoadNumSurfaces) = SHEN_ZERO;
int32_t g_cdttHeaderSurface = 0;
int32_t g_cdttSpecialDateSurface = 0;

void ResetFrontendPublishedState() {
    int32_t index;
    g_MITK_Task = nullptr;
    g_pEDTK_Task = nullptr;
    g_TMLT_Task = nullptr;
    g_cdttTask = nullptr;
    for (index = 0; index < 30; ++index)
        g_cdttLoadNumSurfaces[index] = -1;
    g_cdttHeaderSurface = -1;
    g_cdttSpecialDateSurface = -1;
}

#endif
