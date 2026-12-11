#pragma once

#ifndef SHEN_AUTO_TEST_ENABLED
#define SHEN_AUTO_TEST_ENABLED 0
#endif

#if SHEN_AUTO_TEST_ENABLED
#include <stdint.h>

struct ShenAutoTestCaptureState {
    char signature[4];
    uint32_t phase;
    uint32_t submittedFrames;
};

#ifdef __cplusplus
static_assert(sizeof(ShenAutoTestCaptureState) == 12);

extern "C" {
inline volatile ShenAutoTestCaptureState g_shenAutoTestCapture{{'A', 'T', 'S', 'T'}, 0, 0};
}

inline bool TitleLatched() {
    return g_shenAutoTestCapture.phase != 0;
}

inline void LatchTitleFrame(bool ready) {
    if (ready && !TitleLatched())
        g_shenAutoTestCapture.phase = 1;
}

// Hold the selected draw while the queued console frames drain. Phase 2 is safe for an external capture.
inline bool FinishFrame() {
    if (g_shenAutoTestCapture.phase != 1)
        return false;
    g_shenAutoTestCapture.submittedFrames = g_shenAutoTestCapture.submittedFrames + 1;
    if (g_shenAutoTestCapture.submittedFrames < 8)
        return false;
    g_shenAutoTestCapture.phase = 2;
    return true;
}

#else
extern volatile struct ShenAutoTestCaptureState g_shenAutoTestCapture;

#if SHENMUE_DC_HOST
int dc_host_auto_test_new_game(void);
void dc_host_auto_test_controlled(int controllable);
void dc_host_auto_test_prompt(int prompt, int yes);
#define NewGameScene() (dc_host_auto_test_new_game() != 0)
#define ControlledFrame(controllable) dc_host_auto_test_controlled(controllable)
#define PromptFrame(prompt, yes) dc_host_auto_test_prompt(prompt, yes)
#else
#define NewGameScene() 0
#define ControlledFrame(controllable) ((void)(controllable))
#define PromptFrame(prompt, yes) ((void)0)
#endif

static int TitleLatched(void) {
    return g_shenAutoTestCapture.phase != 0;
}

static void LatchTitleFrame(int ready) {
    if (ready && !TitleLatched() && !NewGameScene())
        g_shenAutoTestCapture.phase = 1;
}

static int FinishFrame(void) {
    if (g_shenAutoTestCapture.phase != 1)
        return 0;
    g_shenAutoTestCapture.submittedFrames = g_shenAutoTestCapture.submittedFrames + 1;
    if (g_shenAutoTestCapture.submittedFrames < 8)
        return 0;
    g_shenAutoTestCapture.phase = 2;
    return 1;
}
#endif

#endif
