#include "s1/task/cdtt_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/time_dc.h"

#define CDTT_MODE(name) name

CDTTMode g_cdttMode = CDTT_MODE(None);
int8_t g_cdttPresentation = 0;

void CDTT_SetMode(CDTTMode mode) {
    if (g_cdttMode != CDTT_MODE(TitleOrIntroDateSetup))
        g_cdttMode = mode;
    if (g_cdttMode == CDTT_MODE(TitleOrIntroDateSetup) || g_cdttMode == CDTT_MODE(GameplayDateSetup))
        g_cdttPresentation = 0;
}

#endif
