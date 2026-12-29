#include "shenmue_dc.h"
#include "s1/motion_primary_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/startup_assets_dc.h"
#include <string.h>

void MOTN_CaptureIKNodePositions(MotionNodeRuntime *nodes) {
    if (nodes->nodeId == -1)
        return;
    if ((nodes->templateParentOrMode & 5U) == 4U) {
        float *dst = &nodes->effectorPosition.x;
        const float *src = &nodes->transform->rows[3].x;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst = *src;
    }
    MOTN_CaptureIKNodePositions(nodes + 1);
}

#if !defined(SHENMUE_S1_SHC)
#include "s1/motion_primary_retail_dc.inc"
#endif

#endif
