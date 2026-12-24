#include "shenmue_dc.h"
#include "s1/task/scen/scen_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void *SCNC_FindTrackChunk(void *track, shen_name tag) {
    SHEN_BYTE *const bytes = ((SHEN_BYTE *)(track));
    SHEN_BYTE *cursor = bytes + 8;
    while (cursor < bytes + ((const uint32_t *)(track))[1]) {
        const uint32_t *const chunk = ((const uint32_t *)(cursor));
        if (chunk[0] == SHEN_NAME_VALUE(tag))
            return cursor;
        cursor += chunk[1];
    }
    return nullptr;
}

#endif
