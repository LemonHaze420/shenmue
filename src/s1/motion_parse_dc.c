#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_dc.h"
#include "s1/motion_registry_dc.h"
#if SHENMUE_IS_DEMO
#include "s1/motion_names_dc.h"
#endif

const SHEN_BYTE *MOTN_FindAnimationExtraRecord(uint16_t animationId, int32_t tag) {
    const SHEN_BYTE *record;
    if (!(record = MOTN_GetMarkerData(animationId)))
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
    if (!record)
        return nullptr;
    return (const char *)kMotionAnimationNames[(int8_t)record[1]];
}

#endif

int32_t motnGetRootMotionEndMarker(uint16_t animationId) {
#if SHENMUE_IS_S1
    const uint32_t *basePose = kBasePoseMotionIds;
    int32_t basePoseIndex = 0;
    do {
        if (*basePose == animationId)
            return g_basePoseRootEndMarker;
        ++basePoseIndex;
        ++basePose;
    } while (basePoseIndex < (int32_t)(sizeof(kBasePoseMotionIds) / sizeof(kBasePoseMotionIds[0])));
#endif
    if (!MOTN_FindAnimationExtraRecord(animationId, 24))
        return 0;
    return 1;
}

#endif
