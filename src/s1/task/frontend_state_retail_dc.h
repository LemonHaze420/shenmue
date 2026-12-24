#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_FRONTEND_STATE_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_FRONTEND_STATE_RETAIL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"

extern Task *g_MITK_Task;
extern Task *g_pEDTK_Task;
extern Task *g_TMLT_Task;
extern Task *g_cdttTask;
extern SHEN_ARRAY(int32_t, 30, g_cdttLoadNumSurfaces);
extern int32_t g_cdttHeaderSurface;
extern int32_t g_cdttSpecialDateSurface;
void ResetFrontendPublishedState();

#endif

#endif
