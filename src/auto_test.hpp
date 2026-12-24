#pragma once
#include "shenmue.h"

#ifndef SHEN_AUTO_TEST_ENABLED
#define SHEN_AUTO_TEST_ENABLED 0
#endif

#if SHEN_AUTO_TEST_ENABLED
#include <cstdint>
#include <cstdlib>
#include <cstring>

struct ShenAutoTestCaptureState {
    char signature[4];
    std::uint32_t phase;
    std::uint32_t submittedFrames;
};
static_assert(sizeof(ShenAutoTestCaptureState) == 12);

extern "C" {
inline volatile ShenAutoTestCaptureState g_shenAutoTestCapture{{'A', 'T', 'S', 'T'}, 0, 0};
#if SHENMUE_DC_HOST
void dc_host_auto_test_controlled(int controllable);
#endif
}

namespace shenmue::auto_test {

inline bool SceneIs(const char *name) {
    const char *const scene = std::getenv("SHEN_AUTO_TEST_SCENE");
    return scene && std::strcmp(scene, name) == 0;
}

inline const char *CapturePath() {
    const char *const path = std::getenv("SHEN_AUTO_TEST_CAPTURE");
    return path && *path ? path : "auto-test.png";
}

inline bool NewGameScene() {
    static const bool scene = SceneIs("new-game");
    return scene;
}

inline bool TitleLatched() {
    return g_shenAutoTestCapture.phase != 0;
}

inline void LatchTitleFrame(bool ready) {
    if (ready && !TitleLatched() && !NewGameScene())
        g_shenAutoTestCapture.phase = 1;
}

inline bool ControlledFrame(bool controllable) {
#if SHENMUE_DC_HOST
    dc_host_auto_test_controlled(controllable);
#endif
    static std::uint32_t frames = 0;
    frames = controllable ? frames + 1 : 0;
    return frames == 90;
}

inline bool FinishFrame() {
    if (g_shenAutoTestCapture.phase != 1)
        return false;
    g_shenAutoTestCapture.submittedFrames = g_shenAutoTestCapture.submittedFrames + 1;
    if (g_shenAutoTestCapture.submittedFrames < 8)
        return false;
    g_shenAutoTestCapture.phase = 2;
    return true;
}

} // namespace shenmue::auto_test
#endif
