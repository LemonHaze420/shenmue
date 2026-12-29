#include "s1/motion_marker_sizes_dc.h"

#if SHENMUE_IS_S1
static const uint8_t kMotionFrameEventSizes[51] = {0, 4, 4, 16, 8, 8, 8, 8, 4, 4, 16, 8, 8, 4, 8, 4, 4, 4, 8, 8, 8, 4, 8, 8, 8, 16, 12, 28, 4, 8, 8, 4,
    8, 8, 8, 8, 8, 12, 8, 12, 8, 8, 4, 8, 8, 4, 4, 4, 4, 16, 0};
#else
static const uint8_t kMotionFrameEventSizes[50] = {0, 4, 4, 16, 8, 8, 8, 8, 4, 4, 16, 8, 8, 4, 8, 4, 4, 4, 8, 8, 8, 4, 8, 8, 8, 16, 12, 28, 4, 8, 8, 4,
    8, 8, 8, 8, 8, 12, 8, 12, 8, 8, 4, 8, 8, 4, 4, 4, 4, 0};
#endif

const SHEN_BYTE *MOTN_FindFrameEvent(int8_t eventType, uint16_t animationId, float firstFrame, float lastFrame, int32_t occurrence) {
    int32_t matched = 0;
    const SHEN_BYTE *record;
    if (!(record = MOTN_GetMarkerData(animationId)))
        return nullptr;
    record += 12;
    while (((uint8_t)(*record)) != 8) {
        if (!*record)
            return nullptr;
        record += kMarkerRecordSizes[((uint8_t)(*record))];
    }
    record += 4;
    while (record[2]) {
        if (((uint8_t)(record[2])) == eventType) {
            const float frame = ((float)(((uint8_t)(record[1])))) * 256.0f + ((float)(((uint8_t)(record[0]))));
            if (!(firstFrame > frame) && lastFrame > frame) {
                ++matched;
                if (matched == occurrence)
                    return record;
            }
        }
        record += kMotionFrameEventSizes[((uint8_t)(record[2]))];
    }
    return nullptr;
}

int32_t MOTN_FindSoundCommand(uint16_t animationId, float firstFrame, float lastFrame) {
    const SHEN_BYTE *record;
    record = MOTN_FindFrameEvent(4, animationId, firstFrame, lastFrame, 1);
    if (record) {
        g_motionSoundMode = ((int8_t)(record[3]));
        return ((const int32_t *)(record))[1];
    }
    return 0;
}

#if SHENMUE_IS_DEMO

const SHEN_BYTE *MOTN_FindHandCommand(MotionInformationPrefix *motion, int32_t occurrence) {
    return MOTN_FindFrameEvent(18, motion->currentAnimationId, motion->cameraPresetMetric - motion->playbackRate, motion->cameraPresetMetric, occurrence);
}

#else

uint32_t GetRandomSoundEffectForAnim(uint16_t animationId, float firstFrame, float lastFrame) {
    float value;
    const SHEN_BYTE *const record = MOTN_FindFrameEvent(49, animationId, firstFrame, lastFrame, 1);
    if (record) {
        g_motionSoundMode = ((int8_t)(record[3]));
        value = RandomFloat();
        return ((const uint32_t *)(record + ((int32_t)(value * 3.0f)) * 4))[1];
    }
    return 0;
}
#endif

const SHEN_BYTE *MOTN_FindFrameMarker(uint16_t animation, float first, float last, int32_t occurrence) {
    const SHEN_BYTE *const event = MOTN_FindFrameEvent(18, animation, first, last, occurrence);
    if (event)
        return event;
    return nullptr;
}
