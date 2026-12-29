#include "shenmue_dc.h"
#include "s1/motion_events_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <string.h>
#if SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#else
#include "s1/motion_registry_dc.h"
#endif

int8_t g_motionSoundMode = 0;

#if SHENMUE_IS_DEMO
static const SHEN_BYTE kEmptyMotionMarkerData[14] = {0};

const SHEN_BYTE *MOTN_GetMarkerData(uint16_t animationId) {
    const MotnFileNode *file;
    const SHEN_BYTE *data;
    uint32_t index;
    const uint32_t *table;
    uint32_t offset;
    uintptr_t result;
    if (!(file = MOTN_FindFileForAnimId(animationId)))
        return nullptr;
    data = (const SHEN_BYTE *)file->data;
    animationId--;
    index = (uint32_t)animationId - file->firstAnimation;
    table = (const uint32_t *)(data + *(const uint32_t *)data);
    offset = table[index * 2U + 1];
    result = (uintptr_t)data + offset;
    return result ? (const SHEN_BYTE *)result : kEmptyMotionMarkerData;
}
#endif

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/motion_frame_events_dc.inc"
#endif

#endif
