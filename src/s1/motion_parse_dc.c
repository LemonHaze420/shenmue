#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_dc.h"
#include "s1/motion_registry_dc.h"
#if SHENMUE_IS_DEMO
#include "s1/motion_names_dc.h"
#endif

const SHEN_BYTE *MOTN_FindAnimationExtraRecord(uint16_t animationId, int32_t tag) {
    const SHEN_BYTE *record = MOTN_GetMarkerData(animationId);
    if (!record)
        return nullptr;
    record += 12;
    while (((int8_t)(*record)) != tag) {
        if (!((int8_t)(*record)) || ((int8_t)(*record)) == 8)
            return nullptr;
        record += kMarkerRecordSizes[((int8_t)(*record))];
    }
    return record;
}

int32_t MOTN_GetAnimationProperties(uint16_t animationId, uint8_t *properties) {
    const SHEN_BYTE *record;
    if ((record = MOTN_FindAnimationExtraRecord(animationId, 20)) == nullptr)
        return -1;
    ++record;
    properties[0] = ((uint8_t)(*record++));
    properties[1] = ((uint8_t)(*record++));
    properties[2] = ((uint8_t)(*record));
    return 0;
}

#if SHENMUE_IS_DEMO

const char *MOTN_GetAnimationName(uint16_t animationId) {
    const SHEN_BYTE *const record = MOTN_FindAnimationExtraRecord(animationId, 25);
    return record ? ((const char *)(kMotionAnimationNames[((int8_t)(record[1]))])) : nullptr;
}

#endif

#endif
