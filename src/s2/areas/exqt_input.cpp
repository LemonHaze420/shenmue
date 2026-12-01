#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_EVENT_EXQT_INPUT)
#include "s2/areas/area_exqt.hpp"

void ClearExciteInput(ExciteInput *input)
{
    input->required = 0;
    input->pressed = 0;
    input->window = 0;
    input->elapsed = 0;
    input->attempts = 0;
}
void SetExciteRequiredInput(ExciteInput *input, unsigned int mask)
{
    float position[3] = {0.0f, 1.46f, 0.0f};
    int rotation[4][3] = {{0, 0, 0}, {0, 0, 0x8000}, {0, 0, 0x4000}, {0, 0, 0xc000}};
    input->required = mask;
    input->pressed = 0;
    input->elapsed = 0;
    switch (mask) {
    case 1:
    case 4:
    case 16:
    case 64:
        input->part = 187;
        break;
    case 256:
        input->part = 183;
        break;
    case 512:
        input->part = 184;
        break;
    case 1024:
        input->part = 185;
        break;
    case 2048:
        input->part = 186;
        break;
    }
    if (mask == 4)
        FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, 187, (Vector3 *)position, (Vector3i *)rotation[3], 0);
    else if (mask == 64)
        FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, 187, (Vector3 *)position, (Vector3i *)rotation[2], 0);
    else if (mask == 1)
        FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, 187, (Vector3 *)position, (Vector3i *)rotation[0], 0);
    else if (mask == 16)
        FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, 187, (Vector3 *)position, (Vector3i *)rotation[1], 0);
}
int PollGameCenterInput(ExciteInput *input)
{
    float lit[3] = {0.0f, 1.46f, 0.015f};
    float unlit[3] = {0.0f, 1.46f, 0.0f};
    if (FTBL.GetCurrentControlInput(7)) {
        if (FTBL.GetCurrentControlInput(7) == 1024)
            input->pressed |= 0x100;
        if (FTBL.GetCurrentControlInput(7) == 512)
            input->pressed |= 0x200;
        if (FTBL.GetCurrentControlInput(7) == 4)
            input->pressed |= 0x400;
        if (FTBL.GetCurrentControlInput(7) == 2)
            input->pressed |= 0x800;
        if (FTBL.GetCurrentControlInput(7) == 32768)
            input->pressed |= 4;
        if (FTBL.GetCurrentControlInput(7) == 16384)
            input->pressed |= 64;
        if (FTBL.GetCurrentControlInput(7) == 4096)
            input->pressed |= 1;
        if (FTBL.GetCurrentControlInput(7) == 8192)
            input->pressed |= 16;
        return 1;
    }
    if (input->elapsed >= input->window) {
        input->pressed = 0xa000;
        return 1;
    }
    switch (input->elapsed % 5) {
    case 0:
    case 1:
        FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, input->part, (Vector3 *)unlit, 0, 0);
        break;
    case 2:
        FTBL.Loop3DSoundEffect(0xab);
        FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, input->part, (Vector3 *)lit, 0, 0);
        break;
    case 3:
    case 4:
        FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, input->part, (Vector3 *)lit, 0, 0);
        break;
    }
    input->elapsed++;
    return 0;
}
int ConsumeGameCenterInput(ExciteInput *input)
{
    float unlit[3] = {0.0f, 1.46f, 0.0f};
    FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, input->part, (Vector3 *)unlit, 0, 0);
    if (input->required & input->pressed) {
        FTBL.Loop3DSoundEffect(0x900ab);
        return 1;
    }
    FTBL.Loop3DSoundEffect(0xa00ab);
    return 0;
}
#endif
#else
#include "s2/areas/area_exqt.hpp"
#include "s2/areas/area_dgct.hpp"
#include "s2/event_runtime.hpp"
#include "s2/fight.hpp"
#include "s2/input.hpp"
#include "s2/motion_work.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"

namespace shenmue::s2::areas {
namespace {
bool ReadExciteButtons(ExciteInput &input) {
    bool pressed = false;
    if (GetIsFreeInputType(-1)) {
        if (GetCurrentControlInput(INPUT_NEW_PRESSES) == PAD_BUTTON_X) {
            input.pressed |= 0x200;
            pressed = true;
        }
        if (GetCurrentControlInput(INPUT_NEW_PRESSES) == 512) {
            input.pressed |= 0x100;
            pressed = true;
        }
    } else {
        if (GetCurrentControlInput(INPUT_NEW_PRESSES) == PAD_BUTTON_X) {
            input.pressed |= 0x100;
            pressed = true;
        }
        if (GetCurrentControlInput(INPUT_NEW_PRESSES) == 512) {
            input.pressed |= 0x200;
            pressed = true;
        }
    }
    if (GetCurrentControlInput(INPUT_NEW_PRESSES) == 4) {
        input.pressed |= 0x400;
        pressed = true;
    }
    if (GetCurrentControlInput(INPUT_NEW_PRESSES) == 2) {
        input.pressed |= 0x800;
        pressed = true;
    }
    if (GetCurrentControlInput(INPUT_NEW_PRESSES) == 32768) {
        input.pressed |= 4;
        pressed = true;
    }
    if (GetCurrentControlInput(INPUT_NEW_PRESSES) == 16384) {
        input.pressed |= 64;
        pressed = true;
    }
    if (GetCurrentControlInput(INPUT_NEW_PRESSES) == 4096) {
        input.pressed |= 1;
        pressed = true;
    }
    if (GetCurrentControlInput(INPUT_NEW_PRESSES) == 8192) {
        input.pressed |= 16;
        pressed = true;
    }
    return pressed;
}
bool AdvanceExcitePrompt(ExciteInput &input) {
    if (input.elapsed >= input.window) {
        input.pressed = 0xa000;
        return true;
    }
    const std::uint32_t phase = input.elapsed % 5;
    Vector3 position{0, -100.46f, phase < 2 ? 0 : .015f};
    if (phase == 2)
        Loop3DSoundEffect(0xab);
    EV_scenApplyPosOrRotToPartOf(EXQT_MACHINE, static_cast<std::uint16_t>(input.part), &position, nullptr, EventCharacterPartTransformMode::Absolute);
    ++input.elapsed;
    return false;
}
void HideExcitePrompt(const ExciteInput &input) {
    Vector3 position{0, -100.46f, 0};
    EV_scenApplyPosOrRotToPartOf(EXQT_MACHINE, static_cast<std::uint16_t>(input.part), &position, nullptr, EventCharacterPartTransformMode::Absolute);
}
} // namespace
void SetExciteRequiredInput(ExciteInput &input, std::uint32_t mask) {
    input.required = mask;
    input.pressed = 0;
    input.elapsed = 0;
    switch (mask) {
    case 256:
        input.part = 183;
        return;
    case 512:
        input.part = 184;
        return;
    case 1024:
        input.part = 185;
        return;
    case 2048:
        input.part = 186;
        return;
    case 1:
    case 4:
    case 16:
    case 64:
        input.part = 187;
        break;
    default:
        return;
    }
    Vector3 position{0, -100.46f, 0};
    Vector3i rotation{0, 0, mask == 4 ? 49152 : mask == 64 ? 16384 : mask == 16 ? 32768 : 0};
    EV_scenApplyPosOrRotToPartOf(EXQT_MACHINE, 187, &position, &rotation, EventCharacterPartTransformMode::Absolute);
}
bool PollExciteInput(ExciteInput &input) {
    if (ReadExciteButtons(input))
        return true;
    if (g_forcePlayerGodmode && input.elapsed >= input.window)
        input.elapsed = input.window >> 1;
    return AdvanceExcitePrompt(input);
}
bool ConsumeExciteInput(ExciteInput &input) {
    HideExcitePrompt(input);
    const bool success = (input.pressed & input.required) != 0;
    Loop3DSoundEffect(success ? 0x900ab : 0xa00ab);
    return success;
}
bool PollGameCenterInput(ExciteInput &input) {
    const bool pressed = ReadExciteButtons(input);
    if (g_forcePlayerGodmode || pressed)
        return true;
    return AdvanceExcitePrompt(input);
}
bool ConsumeGameCenterInput(ExciteInput &input) {
    HideExcitePrompt(input);
    const bool success = (input.pressed & input.required) != 0 || g_forcePlayerGodmode;
    Loop3DSoundEffect(success ? 0x900ab : 0xa00ab);
    return success;
}

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_EXQT_INPUT == 2
#if defined(SHENMUE_EVENT_OVERLAY)
void SetExciteTiming(float patternScale, float timeScale, ExciteTaskWork *work)
#else
void SetExciteTiming(ExciteState &state, ExciteInput &input)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int window, threshold;
    work->state.timeScale = timeScale;
    work->state.patternScale = patternScale;
    switch (work->state.tier) {
    case 0:
        window = 40 - work->state.input.attempts / 4;
        threshold = 30;
        break;
    case 1:
        window = 35 - work->state.input.attempts / 4;
        threshold = 30;
        break;
    case 2:
        window = 30 - work->state.input.attempts / 4;
        threshold = 30;
        break;
    case 3:
        window = 25 - work->state.input.attempts / 9;
        threshold = 50;
        break;
    case 4:
        window = 23 - work->state.input.attempts / 10;
        threshold = 50;
        break;
    case 5:
        window = 21 - work->state.input.attempts / 10;
        threshold = 50;
        break;
    case 6:
        window = 19 - work->state.input.attempts / 10;
        threshold = 50;
        break;
    case 7:
        window = 17 - work->state.input.attempts / 10;
        threshold = 50;
        break;
    default:
        window = 17 - work->state.input.attempts / 10;
        threshold = 50;
        break;
    }
    work->state.input.window = window < 1 ? 1 : window;
    work->state.waitTarget = window < 1 ? 1 : window;
    if (work->state.input.attempts >= threshold) {
        work->state.input.attempts = -1;
        ++work->state.tier;
    }
#else
    switch (state.tier) {
    case 0:
        state.patternScale = 3;
        state.timeScale = 8;
        break;
    case 1:
        state.patternScale = 4;
        state.timeScale = 8;
        break;
    case 2:
        state.patternScale = 6;
        state.timeScale = 8;
        break;
    case 3:
        state.patternScale = 8;
        state.timeScale = 6;
        break;
    case 4:
        state.patternScale = 8;
        state.timeScale = 5;
        break;
    case 5:
        state.patternScale = 8;
        state.timeScale = 4;
        break;
    case 6:
        state.patternScale = 8;
        state.timeScale = 3;
        break;
    case 7:
        state.patternScale = 8;
        state.timeScale = 2;
        break;
    default:
        state.patternScale = 8;
        state.timeScale = 1;
        break;
    }
    std::int32_t window, threshold;
    switch (state.tier) {
    case 0:
        window = 40 - input.attempts / 4;
        threshold = 30;
        break;
    case 1:
        window = 35 - input.attempts / 4;
        threshold = 30;
        break;
    case 2:
        window = 30 - input.attempts / 4;
        threshold = 30;
        break;
    case 3:
        window = 25 - input.attempts / 9;
        threshold = 50;
        break;
    case 4:
        window = 23 - input.attempts / 10;
        threshold = 50;
        break;
    case 5:
        window = 21 - input.attempts / 10;
        threshold = 50;
        break;
    case 6:
        window = 19 - input.attempts / 10;
        threshold = 50;
        break;
    default:
        window = 17 - input.attempts / 10;
        threshold = 50;
        break;
    }
    if (window <= 0)
        window = 1;
    input.window = window;
    state.game.waitTarget = window;
    if (input.attempts >= threshold) {
        input.attempts = -1;
        ++state.tier;
    }
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_EXQT_INPUT == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void BuildExciteInput(ExciteTaskWork *work)
#else
void BuildExciteInput(ExciteState &state)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    unsigned int buttons[8] = {256, 512, 1024, 2048, 4, 64, 16, 1};
    float selected, random;
    register int index __asm__("r0");
    SelectExciteTiming(work);
    selected = FTBL.IncrementMinigameRandFloat() * work->state.patternScale;
    if (work->state.tier == 1)
        selected += 4.0f;
    index = (int)selected;
    SetExciteRequiredInput(&work->state.input, buttons[(signed char)index]);
    random = FTBL.IncrementMinigameRandFloat() * work->state.timeScale;
    work->state.immediateAdvance = (unsigned int)(work->state.timeScale - 1.0f) == (unsigned int)random;
    ++work->state.input.attempts;
#else
    if (state.tier == 6 && state.patternStage == 9) {
        Loop3DSoundEffect(0x186);
        QueueExciteStageDisplay(state);
        state.patternStage = 10;
        state.patternScale = 1;
    } else if (state.tier == 3 && state.patternStage == 2) {
        Loop3DSoundEffect(0x186);
        QueueExciteStageDisplay(state);
        state.patternStage = 9;
        state.patternScale = 2;
    } else if (state.tier == 2 && state.patternStage == 1) {
        Loop3DSoundEffect(0x186);
        QueueExciteStageDisplay(state);
        state.patternStage = 2;
        state.patternScale = 5;
    }
    ExciteInput &input = state.controls.excite.input;
    SetExciteTiming(state, input);
    const std::uint32_t buttons[]{256, 512, 1024, 2048, 4, 64, 16, 1};
    float index = IncrementSharedPrngFloat() * state.patternScale;
    if (state.tier == 1)
        index += 4;
    SetExciteRequiredInput(input, buttons[static_cast<std::int32_t>(index)]);
    const float scale = state.timeScale, random = IncrementSharedPrngFloat();
    ++input.attempts;
    state.immediateAdvance = (scale - 1.0f) == random * scale;
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void BuildGameCenterInput(ExciteState &state) {
    ExciteInput &input = state.controls.arcade.input;
    SetExciteTiming(state, input);
    const std::uint32_t buttons[]{256, 512, 1024, 2048, 4, 64, 16, 1};
    float index = IncrementSharedPrngFloat() * state.patternScale;
    if (state.tier == 1)
        index += 4;
    SetExciteRequiredInput(input, buttons[static_cast<std::int32_t>(index)]);
    const float scale = state.timeScale, random = IncrementSharedPrngFloat();
    ++input.attempts;
    state.immediateAdvance = (scale - 1.0f) == random * scale;
}
} // namespace shenmue::s2::areas
#endif
