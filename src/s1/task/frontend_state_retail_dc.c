#include "shenmue_dc.h"
#include "s1/task/frontend_state_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

Task *g_cdttTask = nullptr;
SHEN_ARRAY(int32_t, 30, g_cdttLoadNumSurfaces) = SHEN_ZERO;
int32_t g_cdttHeaderSurface = 0;
int32_t g_cdttSpecialDateSurface = 0;

#endif
