#include "s1/motion_clock_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"

#if SHENMUE_IS_DEMO

void MOTI_ApplyRequestedFrame(MotionInformationPrefix *motion) {
    if (!(motion->primaryStartFrame > motion->startFrame) && !(motion->startFrame > motion->primaryEndFrame)) {
        motion->cameraPresetMetric = motion->startFrame;
        motion->startFrame = -1.0f;
        if ((motion->motionFlags & 0x800U) || (motion->motionFlags & 0x1000000U)) {
            motion->previousMotionRate = -1.0f;
        } else if (motion->cameraPresetMetric - motion->playbackRate < 0.0f) {
            motion->previousMotionRate = motion->cameraPresetMetric;
        } else {
            motion->previousMotionRate = motion->cameraPresetMetric - motion->playbackRate;
        }
    }
    if (motion->primaryStartFrame > motion->cameraPresetMetric)
        motion->cameraPresetMetric = motion->primaryStartFrame;
    if (motion->cameraPresetMetric > motion->primaryEndFrame)
        motion->cameraPresetMetric = motion->primaryEndFrame;
}

#endif

#if defined(SHENMUE_TARGET_S1_DC_EU) || (defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_PASSPORT))
float MOTN_CalculateFrameBlendRatio(float elapsed, float total) {
#else
float MOTN_CalculateBlendRatio(int32_t elapsed, int32_t total) {
#endif
    float frame;
    float end;
    const float duration = ((float)(total));
    const float middle = duration / 2.0f;
    if (1.1920929e-07f > duration)
        return 1.0f;
    frame = ((float)(elapsed));
    if (middle > frame)
        return (frame * 0.5f) / middle;
    end = middle * 2.0f;
    return -(((end - frame) * 1.0f) / end) + 1.0f;
}

#endif
