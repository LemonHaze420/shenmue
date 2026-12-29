#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_dc.h"
#if defined(SHENMUE_S1_SHC)
extern const uint8_t kMarkerRecordSizes[];
#else
#include "s1/motion_marker_sizes_dc.h"
#endif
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

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
uint16_t MOTN_GetChainedAnimationId(uint16_t animationId) {
    const SHEN_BYTE *record;
    if ((record = MOTN_FindAnimationExtraRecord(animationId, 1)) == nullptr)
        return 0;
    return ((const uint16_t *)record)[1];
}

int32_t MOTN_HasMirrorRecord(uint16_t animationId) {
    if (!MOTN_FindAnimationExtraRecord(animationId, 19))
        return 0;
    return 1;
}
#endif

#if SHENMUE_IS_DEMO

const char *MOTN_GetAnimationName(uint16_t animationId) {
    const SHEN_BYTE *const record = MOTN_FindAnimationExtraRecord(animationId, 25);
    if (!record)
        return nullptr;
    return (const char *)kMotionAnimationNames[(int8_t)record[1]];
}

#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/motion_events_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_primary_dc.h"
#define MOTN_UNSIZED_RIG_TABLE
#include "s1/motion_rigs_dc.h"
#undef MOTN_UNSIZED_RIG_TABLE
#include "s1/motion_update_dc.h"
#include "s1/motion_frame_events_dc.inc"
#endif
#if SHENMUE_IS_S1
#include "s1/motion_events_dc.h"

const SHEN_BYTE *MOTN_FindHandCommand(MotionInformationWork *motion, int32_t occurrence) {
    return MOTN_FindFrameEvent(18, motion->currentAnimId, motion->frameTimer - motion->playbackRate, motion->frameTimer, occurrence);
}

#endif
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/motion_frame_count_dc.inc"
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

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/motion_animation_flag_dc.inc"
#include "s1/motion_animation_available_dc.inc"
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#include "s1/motion_primary_retail_dc.inc"
#else

#define MOTN_UPDATE_EVALUATORS
#include "s1/motion_update_retail_dc.inc"
#if defined(SHENMUE_TARGET_S1_DC_JP)

#include "s1/motion_cubic_blend_dc.inc"
#endif
#endif
#endif

#endif
