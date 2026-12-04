#include "s2/areas/area_titl.hpp"
#if !defined(SHENMUE_EVENT_NATIVE_TITL)
#include "s2/conversation.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/fight.hpp"
#include "s2/game_runtime.hpp"
#include "s2/input.hpp"
#include "s2/minigame_random.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/sound_program.hpp"
#include "s2/step_event.hpp"
#include "s2/ui.hpp"

namespace shenmue::s2::areas {
namespace {
TitleMittWork *MittForLane(TitleWork *work, std::uint16_t lane) {
    switch (lane) {
    case 0:
    case 1:
        return work->mitts[2];
    case 3:
    case 4:
        return work->mitts[0];
    case 6:
    case 7:
        return work->mitts[1];
    }
    return nullptr;
}
} // namespace
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PATTERN)
void InitializeTitleSeed(TitleWork *work) {
    FTBL.SetMinigameSeed(8);
    work->advancedPatternDivisor = 3.0f;
    work->simplePatterns = 3.0f;
    work->doublePatterns = 2.0f;
    work->triplePatterns = 2.0f;
    work->timingFrames = 31;
    work->frame = 0;
    work->extraTiming = 0;
    work->replayAudio = 0;
    work->patternMode = 0;
    work->step = 0;
    work->successes = 0;
    work->lives = 3;
    work->stepScore = 1000;
    work->indicators[0] = 0;
    work->indicators[1] = 0;
    work->indicators[2] = 0;
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void InitializeTitleSeed(TitleWork *work) {
    SetMinigameSeed(8);
    work->advancedPatternDivisor = 3;
    work->simplePatterns = 3;
    work->doublePatterns = 2;
    work->triplePatterns = 2;
    work->successes = 0;
    work->frame = 0;
    work->extraTiming = 0;
    work->replayAudio = 0;
    work->pattern[0] = 0;
    work->step = 0;
    work->lives = 3;
    work->timingFrames = 31;
    work->stepScore = 1000;
    work->indicators[0] = 0;
    work->indicators[1] = 0;
    work->indicators[2] = 0;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PATTERN)
void ConfigureTitleMitts(TitleWork *work) {
    unsigned int delay = 1;
    if (work->patternMode == 3) {
        switch (work->lanes[2]) {
        case 3:
        case 4:
            ApplyTitleMittBehavior(work->mitts[0], 2, work->timingFrames, 0);
            break;
        case 6:
        case 7:
            ApplyTitleMittBehavior(work->mitts[1], 2, work->timingFrames, 0);
            break;
        case 0:
        case 1:
            ApplyTitleMittBehavior(work->mitts[2], 2, work->timingFrames, 0);
            break;
        }
        delay = (unsigned int)work->timingFrames >> 1;
    }
    switch (work->lanes[0]) {
    case 3:
    case 4:
        ApplyTitleMittBehavior(work->mitts[0], 0, work->timingFrames, delay);
        break;
    case 6:
    case 7:
        ApplyTitleMittBehavior(work->mitts[1], 0, work->timingFrames, delay);
        break;
    case 0:
    case 1:
        ApplyTitleMittBehavior(work->mitts[2], 0, work->timingFrames, delay);
        break;
    }
    if ((unsigned short)(work->patternMode - 1) <= 1 || work->patternMode == 4) {
        if (work->patternMode != 1)
            delay = (unsigned int)work->timingFrames >> 1;
        switch (work->lanes[1]) {
        case 3:
        case 4:
            ApplyTitleMittBehavior(work->mitts[0], 0, work->timingFrames, delay);
            break;
        case 6:
        case 7:
            ApplyTitleMittBehavior(work->mitts[1], 0, work->timingFrames, delay);
            break;
        case 0:
        case 1:
            ApplyTitleMittBehavior(work->mitts[2], 0, work->timingFrames, delay);
            break;
        }
    }
    if (work->patternMode == 4) {
        delay = work->timingFrames;
        switch (work->lanes[2]) {
        case 3:
        case 4:
            ApplyTitleMittBehavior(work->mitts[0], 0, work->timingFrames, delay);
            break;
        case 6:
        case 7:
            ApplyTitleMittBehavior(work->mitts[1], 0, work->timingFrames, delay);
            break;
        case 0:
        case 1:
            ApplyTitleMittBehavior(work->mitts[2], 0, work->timingFrames, delay);
            break;
        }
    }
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void ConfigureTitleMitts(TitleWork *work) {
    std::int32_t delay = 1;
    TitleMittWork *mitt;
    if (work->pattern[0] == 3) {
        mitt = MittForLane(work, work->pattern[3]);
        if (mitt)
            ApplyTitleMittBehavior(mitt, TitleMittMode::Fake, static_cast<std::uint16_t>(work->timingFrames), 0);
        delay = static_cast<std::uint32_t>(work->timingFrames) >> 1;
    }
    mitt = MittForLane(work, work->pattern[1]);
    if (mitt)
        ApplyTitleMittBehavior(mitt, TitleMittMode::Up, static_cast<std::uint16_t>(work->timingFrames), delay);
    const std::uint16_t mode = work->pattern[0];
    if (((mode - 1) & 0xfffc) == 0 && mode != 3) {
        if (mode != 1)
            delay = static_cast<std::uint32_t>(work->timingFrames) >> 1;
        mitt = MittForLane(work, work->pattern[2]);
        if (mitt)
            ApplyTitleMittBehavior(mitt, TitleMittMode::Up, static_cast<std::uint16_t>(work->timingFrames), delay);
    }
    if (mode == 4) {
        mitt = MittForLane(work, work->pattern[3]);
        if (mitt)
            ApplyTitleMittBehavior(mitt, TitleMittMode::Up, static_cast<std::uint16_t>(work->timingFrames), work->timingFrames);
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PATTERN)
int AdvanceTitlePatternStep(TitleWork *work) {
    int result = 0;
    if (work->step == 0 && work->patternMode == 0)
        goto Accepted;
    if (work->step == 0 && work->patternMode == 3)
        goto Accepted;
    if (work->step == 0 && work->patternMode == 1) {
        result = 1;
        work->step = result;
        goto Next;
    }
    {
        register int step __asm__("r3") = work->step;
        if (step == 1 && work->patternMode == 2)
            goto Accepted;
    }
    if (work->step != 2 || work->patternMode != 4)
        goto Next;
Accepted:
    result = 1;
Next:
    ++work->step;
    return result;
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
bool AdvanceTitlePatternStep(TitleWork *work) {
    bool result = false;
    if (work->step == 0) {
        if (work->pattern[0] == 0 || work->pattern[0] == 3)
            result = true;
        else if (work->pattern[0] == 1) {
            work->step = 2;
            return true;
        }
    }
    if (work->step == 1 && work->pattern[0] == 2)
        result = true;
    if (work->step == 2)
        result = work->pattern[0] == 4;
    ++work->step;
    return result;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PATTERN)
void BuildTitlePattern(TitleWork *work) {
    unsigned short selection;
    if (work->patternMode == 0 || work->patternMode == 3) {
        selection = (unsigned short)(int)(FTBL.IncrementMinigameRandFloat() * work->simplePatterns);
        switch (selection) {
        case 0:
            work->lanes[0] = 0;
            work->lanes[1] = 3;
            work->lanes[2] = 6;
            break;
        case 1:
            work->lanes[0] = 6;
            work->lanes[1] = 3;
            work->lanes[2] = 0;
            break;
        case 2:
            work->lanes[0] = 3;
            work->lanes[1] = 7;
            work->lanes[2] = 0;
            break;
        }
    } else if (work->patternMode == 1 || work->patternMode == 2) {
        selection = (unsigned short)(int)(FTBL.IncrementMinigameRandFloat() * work->doublePatterns);
        switch (selection) {
        case 0:
            work->lanes[0] = 6;
            work->lanes[1] = 0;
            work->lanes[2] = 3;
            break;
        case 1:
            work->lanes[0] = 3;
            work->lanes[1] = 7;
            work->lanes[2] = 0;
            break;
        case 2:
            work->lanes[0] = 3;
            work->lanes[1] = 0;
            work->lanes[2] = 7;
            break;
        case 3:
            work->lanes[0] = 0;
            work->lanes[1] = 6;
            work->lanes[2] = 3;
            break;
        case 4:
            work->lanes[0] = 7;
            work->lanes[1] = 3;
            work->lanes[2] = 0;
            break;
        case 5:
            work->lanes[0] = 0;
            work->lanes[1] = 3;
            work->lanes[2] = 6;
            break;
        }
    } else if (work->patternMode == 4) {
        selection = (unsigned short)(int)(FTBL.IncrementMinigameRandFloat() * work->triplePatterns);
        switch (selection) {
        case 0:
            work->lanes[0] = 3;
            work->lanes[1] = 6;
            work->lanes[2] = 0;
            break;
        case 1:
            work->lanes[0] = 0;
            work->lanes[1] = 6;
            work->lanes[2] = 3;
            break;
        case 2:
            work->lanes[0] = 3;
            work->lanes[1] = 0;
            work->lanes[2] = 6;
            break;
        case 3:
            work->lanes[0] = 0;
            work->lanes[1] = 3;
            work->lanes[2] = 7;
            break;
        case 4:
            work->lanes[0] = 7;
            work->lanes[1] = 0;
            work->lanes[2] = 0;
            break;
        case 5:
            work->lanes[0] = 6;
            work->lanes[1] = 3;
            work->lanes[2] = 3;
            break;
        }
    } else
        FTBL.DebugLogToFileRemoved("NOTHING PANCH TYPE!!\n");
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void BuildTitlePattern(TitleWork *work) {
    const std::uint16_t mode = work->pattern[0];
    std::int64_t selection;
    if (mode == 0 || mode == 3) {
        selection = static_cast<std::int64_t>(IncrementMinigameRandFloat() * work->simplePatterns);
        switch (selection) {
        case 0:
            work->pattern[1] = 0;
            work->pattern[2] = 3;
            work->pattern[3] = 6;
            break;
        case 1:
            work->pattern[1] = 6;
            work->pattern[2] = 3;
            work->pattern[3] = 0;
            break;
        case 2:
            work->pattern[1] = 3;
            work->pattern[2] = 7;
            work->pattern[3] = 0;
            break;
        default:
            break;
        }
    } else if (mode == 1 || mode == 2) {
        selection = static_cast<std::int64_t>(IncrementMinigameRandFloat() * work->doublePatterns);
        switch (selection) {
        case 0:
            work->pattern[1] = 6;
            work->pattern[2] = 0;
            work->pattern[3] = 3;
            break;
        case 1:
            work->pattern[1] = 3;
            work->pattern[2] = 7;
            work->pattern[3] = 0;
            break;
        case 2:
            work->pattern[1] = 3;
            work->pattern[2] = 0;
            work->pattern[3] = 7;
            break;
        case 3:
            work->pattern[1] = 0;
            work->pattern[2] = 6;
            work->pattern[3] = 3;
            break;
        case 4:
            work->pattern[1] = 7;
            work->pattern[2] = 3;
            work->pattern[3] = 0;
            break;
        case 5:
            work->pattern[1] = 0;
            work->pattern[2] = 3;
            work->pattern[3] = 6;
            break;
        default:
            break;
        }
    } else if (mode == 4) {
        selection = static_cast<std::int64_t>(IncrementMinigameRandFloat() * work->triplePatterns);
        switch (selection) {
        case 0:
            work->pattern[1] = 3;
            work->pattern[2] = 6;
            work->pattern[3] = 0;
            break;
        case 1:
            work->pattern[1] = 0;
            work->pattern[2] = 6;
            work->pattern[3] = 3;
            break;
        case 2:
            work->pattern[1] = 3;
            work->pattern[2] = 0;
            work->pattern[3] = 6;
            break;
        case 3:
            work->pattern[1] = 0;
            work->pattern[2] = 3;
            work->pattern[3] = 7;
            break;
        case 4:
            work->pattern[1] = 7;
            work->pattern[2] = 0;
            work->pattern[3] = 0;
            break;
        case 5:
            work->pattern[1] = 6;
            work->pattern[2] = 3;
            work->pattern[3] = 3;
            break;
        default:
            break;
        }
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void PlayTitleStepMotion(TitleWork *work, int success) {
    switch (work->lanes[work->step]) {
    case 3:
    case 4:
        EVT_AT_SetPosAng(TITL_RYO, TITL_GAME, -0.3f, 1.32f, 0.0f, -1);
        break;
    case 6:
        EVT_AT_SetPosAng(TITL_RYO, TITL_GAME, -0.034f, 1.32f, 0.0f, -1);
        break;
    case 7:
        EVT_AT_SetPosAng(TITL_RYO, TITL_GAME, -0.1f, 1.36f, 0.0f, -1);
        break;
    case 0:
    case 1:
        EVT_AT_SetPosAng(TITL_RYO, TITL_GAME, 0.14f, 1.36f, 0.0f, -1);
        break;
    }
    switch (work->lanes[work->step]) {
    case 3:
    case 4:
    case 6:
        if (work->step)
            EVT_AT_SetMot(TITL_RYO, 5316, 0.8f, 1.25f, 0x40000000, -1);
        else
            EVT_AT_SetMot(TITL_RYO, 5316, 0.0f, 1.25f, 0x40000000, -1);
        break;
    case 0:
    case 1:
    case 7:
        if (work->step)
            EVT_AT_SetMot(TITL_RYO, 5317, 0.8f, 1.5f, 0x40000000, -1);
        else
            EVT_AT_SetMot(TITL_RYO, 5317, 0.0f, 1.5f, 0x40000000, -1);
        break;
    }
    FTBL.Loop3DSoundEffect(0x188);
    if (success) {
        switch (work->lanes[work->step]) {
        case 3:
        case 4:
            ApplyTitleMittBehavior(work->mitts[0], 3, 0, 5);
            break;
        case 6:
        case 7:
            ApplyTitleMittBehavior(work->mitts[1], 3, 0, 5);
            break;
        case 0:
        case 1:
            ApplyTitleMittBehavior(work->mitts[2], 3, 0, 5);
            break;
        }
        SetTitleLaneCamera(work->lanes[work->step]);
    }
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void PlayTitleStepMotion(TitleWork *work, bool success) {
    const std::uint16_t lane = work->pattern[work->step + 1];
    switch (lane) {
    case 0:
    case 1:
        EVT_AT_SetPosAng(TITL_RYO, QTE_GAME_TITLE, 0.14f, 1.36f, 0, -1);
        break;
    case 3:
    case 4:
        EVT_AT_SetPosAng(TITL_RYO, QTE_GAME_TITLE, -0.30000001f, 1.3200001f, 0, -1);
        break;
    case 6:
        EVT_AT_SetPosAng(TITL_RYO, QTE_GAME_TITLE, -0.034000002f, 1.3200001f, 0, -1);
        break;
    case 7:
        EVT_AT_SetPosAng(TITL_RYO, QTE_GAME_TITLE, -0.1f, 1.36f, 0, -1);
        break;
    default:
        break;
    }
    switch (lane) {
    case 0:
    case 1:
    case 7:
        EVT_AT_SetMot(TITL_RYO, 5317, work->step ? 0.80000001f : 0, 1.5f, 0x40000000U, -1);
        break;
    case 3:
    case 4:
    case 6:
        EVT_AT_SetMot(TITL_RYO, 5316, work->step ? 0.80000001f : 0, 1.25f, 0x40000000U, -1);
        break;
    default:
        break;
    }
    Loop3DSoundEffect(0x188);
    if (success) {
        TitleMittWork *mitt = MittForLane(work, lane);
        if (mitt)
            ApplyTitleMittBehavior(mitt, TitleMittMode::Knockout, 0, 5);
        SetTitleLaneCamera(lane);
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void SetTitleLaneCamera(unsigned short lane) {
    unsigned short choice = FTBL.shenGetRandomInt32(6);
    switch (lane) {
    case 0:
    case 1:
        switch (choice) {
        case 0:
            EVT_AT_SetCam(7350, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 1:
            EVT_AT_SetCam(7351, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 2:
            EVT_AT_SetCam(7352, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 3:
            EVT_AT_SetCam(7353, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 4:
            EVT_AT_SetCam(7354, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 5:
            EVT_AT_SetCam(7355, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        }
        return;
    case 6:
        switch (choice) {
        case 0:
            EVT_AT_SetCam(7360, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 1:
            EVT_AT_SetCam(7361, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 2:
            EVT_AT_SetCam(7362, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 3:
            EVT_AT_SetCam(7363, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 4:
            EVT_AT_SetCam(7364, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 5:
            EVT_AT_SetCam(7365, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        }
        return;
    case 7:
        switch (choice) {
        case 0:
            EVT_AT_SetCam(7370, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 1:
            EVT_AT_SetCam(7371, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 2:
            EVT_AT_SetCam(7372, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 3:
            EVT_AT_SetCam(7373, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 4:
            EVT_AT_SetCam(7374, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 5:
            EVT_AT_SetCam(7375, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        }
        return;
    case 3:
    case 4:
        switch (choice) {
        case 0:
            EVT_AT_SetCam(7380, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 1:
            EVT_AT_SetCam(7381, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 2:
            EVT_AT_SetCam(7382, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 3:
            EVT_AT_SetCam(7384, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 4:
            EVT_AT_SetCam(7383, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        case 5:
            EVT_AT_SetCam(7383, TITL_GAME, TITL_GAME, 0, 0, -1);
            return;
        }
        return;
    case 9:
        switch (choice) {
        case 0:
        case 3:
            EVT_AT_SetCam(7390, TITL_RYO, TITL_RYO, 0, 0, -1);
            return;
        case 1:
        case 4:
            EVT_AT_SetCam(7391, TITL_RYO, TITL_RYO, 0, 0, -1);
            return;
        case 2:
        case 5:
            EVT_AT_SetCam(7392, TITL_RYO, TITL_RYO, 0, 0, -1);
            return;
        }
        return;
    }
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void SetTitleLaneCamera(std::uint16_t lane) {
    const std::int32_t random = shenGetRandomInt32(6);
    std::int32_t camera;
    shen_name target = QTE_GAME_TITLE;
    switch (lane) {
    case 0:
    case 1:
        camera = 7350 + random;
        break;
    case 3:
    case 4:
        camera = 7380 + (random == 3 ? 4 : random >= 4 ? 3 : random);
        break;
    case 6:
        camera = 7360 + random;
        break;
    case 7:
        camera = 7370 + random;
        break;
    case 9:
        camera = 7390 + random % 3;
        target = TITL_RYO;
        break;
    default:
        return;
    }
    EVT_AT_SetCam(camera, target, target, 0, 0, -1);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void CalculateTitleTimingBonus(TitleWork *work) {
    float bonus;
    if (work->inputFrames == work->timingFrames)
        bonus = 0.0f;
    else if (!work->inputFrames)
        bonus = (float)work->stepScore * 0.1f;
    else
        bonus = ((float)(work->timingFrames - work->inputFrames + 1) / (float)(unsigned int)work->timingFrames) * ((float)work->stepScore * 0.1f);
    work->timingBonus[work->step] = bonus;
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void CalculateTitleTimingBonus(TitleWork *work) {
    float bonus = 0;
    if (work->inputFrames != static_cast<std::uint32_t>(work->timingFrames)) {
        bonus = static_cast<float>(work->stepScore) * 0.1f;
        if (work->inputFrames != 0) {
            bonus = (static_cast<float>(static_cast<std::uint32_t>(work->timingFrames) - work->inputFrames + 1) /
                        static_cast<float>(static_cast<std::uint32_t>(work->timingFrames))) *
                bonus;
        }
    }
    work->timingBonus[work->step] = bonus;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void ShowTitleLives(TitleWork *work) {
    shen_name lives[3] = {SHEN_NAME4('Q', 'T', 'L', '1'), SHEN_NAME4('Q', 'T', 'L', '2'), SHEN_NAME4('Q', 'T', 'L', '3')};
    unsigned int index;
    if (work->lives >= 3)
        index = 2;
    else if (work->lives >= 2)
        index = 1;
    else
        index = 0;
    EVT_AT_CharaDisp(lives[index], -1, 1);
    if (index) {
        int previous = index - 1;
        EVT_AT_CharaDisp(lives[previous], -1, 1);
        EVT_AT_CharaDisp(lives[previous], 20, 0);
        EVT_AT_CharaDisp(lives[previous], 40, 1);
        EVT_AT_CharaDisp(lives[previous], 60, 0);
        EVT_AT_CharaDisp(lives[previous], 80, 1);
        EVT_AT_CharaDisp(lives[previous], 100, 0);
    }
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void ShowTitleLives(TitleWork *work) {
    const std::uint32_t index = work->lives >= 3 ? 2 : work->lives >= 2 ? 1 : 0;
    HLib::Task *task = HLib::EnqueueTaskWithParameter(EVT_AT_ObjectDisp_Callback, 6, 0x0b, sizeof(StepObjectDisplayWork), AREA_EVENT_TASK);
    RegisterEventTask(task);
    StepObjectDisplayWork *display = static_cast<StepObjectDisplayWork *>(HLib::GetTaskParameter(task));
    *display = {.cleanup = 1, .character = TITL_LIVES[index], .mode = 0, .delay = -1};
    if (index) {
        for (std::uint32_t i = 0; i < 5; ++i) {
            task = HLib::EnqueueTaskWithParameter(EVT_AT_ObjectDisp_Callback, 6, 0x0b, sizeof(StepObjectDisplayWork), AREA_EVENT_TASK);
            RegisterEventTask(task);
            display = static_cast<StepObjectDisplayWork *>(HLib::GetTaskParameter(task));
            *display = {
                .cleanup = 1, .character = TITL_LIVES[index - 1], .mode = static_cast<std::int32_t>(i & 1), .delay = i ? static_cast<float>(20 * i) : -1.0f};
        }
        task = HLib::EnqueueTaskWithParameter(EVT_AT_ObjectDisp_Callback, 6, 0x0b, sizeof(StepObjectDisplayWork), AREA_EVENT_TASK);
        RegisterEventTask(task);
        display = static_cast<StepObjectDisplayWork *>(HLib::GetTaskParameter(task));
        *display = {.cleanup = 1, .character = TITL_LIVES[index - 1], .mode = 1, .delay = 100};
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void UpdateTitleScoreDisplay(unsigned int *values) {
    Vector3 indicators[3] = {{0.0f, 1.39f, 0.7155f}, {0.275f, 1.39f, 0.7155f}, {-0.275f, 1.39f, 0.7155f}};
    Vector3 scale = {0.4f, 0.4f, 0.4f};
    Vector3 scores[3] = {{-0.1736f, 1.8164f, 0.245f}, {0.1076f, 1.8164f, 0.245f}, {0.3888f, 1.8164f, 0.245f}};
    Vector3 step = {-0.0302f, 0.0f, 0.0f};
    FTBL.scenCopyCharaToGame(TITL_GAME);
    if (values[0])
        FTBL.scenGetCharaGameNode(TITL_GAME, 292, &indicators[0], 1.0f, &scale);
    if (values[1])
        FTBL.scenGetCharaGameNode(TITL_GAME, 293, &indicators[1], 1.0f, &scale);
    if (values[2])
        FTBL.scenGetCharaGameNode(TITL_GAME, 294, &indicators[2], 1.0f, &scale);
    FTBL.SetPosRotForGame(TITL_GAME, 256, &step, 99999999, 0);
    FTBL.UpdateGameNodeFlags(TITL_GAME, *(unsigned int *)values[3], &scores[0], 1.0f, 0);
    FTBL.UpdateGameNodeFlags(TITL_GAME, *(unsigned int *)values[4], &scores[1], 1.0f, 0);
    FTBL.UpdateGameNodeFlags(TITL_GAME, *(unsigned int *)values[5], &scores[2], 1.0f, 0);
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void UpdateTitleScoreDisplay(TitleWork *work) {
    scenCopyCharaToGame(QTE_GAME_TITLE);
    for (std::uint32_t i = 0; i < 3; ++i)
        if (work->indicators[i])
            scenGetCharaGameNode(QTE_GAME_TITLE, static_cast<std::uint16_t>(292 + i), &TITL_INDICATOR_POSITIONS[i], 1, &TITL_INDICATOR_SCALE);
    SetPosRotForGame(QTE_GAME_TITLE, 256, &QTE_TITLE_DIGIT_STEP, 99999999, 0);
    UpdateGameNodeFlags(QTE_GAME_TITLE, *work->scoreSources[0], &QTE_TITLE_SCORE_POSITIONS[0], 1, nullptr);
    UpdateGameNodeFlags(QTE_GAME_TITLE, *work->scoreSources[1], &QTE_TITLE_SCORE_POSITIONS[1], 1, nullptr);
    UpdateGameNodeFlags(QTE_GAME_TITLE, work->scoreSources[2] ? *work->scoreSources[2] : 0, &QTE_TITLE_SCORE_POSITIONS[2], 1, nullptr);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void QueueTitleScoreFlashes(TitleWork *work, unsigned int lanes) {
    QueueTitleScoreFlash(work, lanes, 1, -1);
    QueueTitleScoreFlash(work, 7, 1, 20);
    QueueTitleScoreFlash(work, lanes, 1, 40);
    QueueTitleScoreFlash(work, 7, 1, 60);
    QueueTitleScoreFlash(work, lanes, 1, 80);
    QueueTitleScoreFlash(work, 7, 1, 100);
    QueueTitleScoreFlash(work, lanes, 1, 120);
    QueueTitleScoreFlash(work, 7, 1, 140);
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void QueueTitleScoreFlashes(TitleWork *work, std::uint8_t lanes) {
    for (std::int32_t i = 0; i < 8; ++i) {
        HLib::Task *task = HLib::EnqueueTaskWithParameter(TitleScoreFlashCallback, 6, 0x0b, sizeof(TitleScoreFlashWork), AREA_EVENT_TASK);
        if (i)
            HLib::SetupTimedTask(task, 20 * i);
        TitleScoreFlashWork *flash = static_cast<TitleScoreFlashWork *>(HLib::GetTaskParameter(task));
        flash->title = work;
        flash->draw = 1;
        if (i & 1) {
            flash->lanes[0] = 1;
            flash->lanes[1] = 1;
            flash->lanes[2] = 1;
        } else {
            flash->lanes[1] = 0;
            flash->lanes[2] = 0;
            flash->lanes[0] = (lanes & 1) != 0;
            flash->lanes[1] = (lanes & 2) != 0;
            if (lanes & 4)
                flash->lanes[2] = 1;
        }
    }
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void QueueTitleScoreFlash(TitleWork *title, unsigned int lanes, unsigned int draw, int delay) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(TitleScoreFlashCallback, 6, 11, sizeof(TitleScoreFlashWork), TITL_TASK);
    TitleScoreFlashWork *work;
    if (delay > 0)
        FTBL.HLib_SetupTimedTask(task, delay);
    work = FTBL.HLib_GetTaskParameter(task);
    work->title = title;
    work->draw = draw;
    work->lanes[2] = 0;
    work->lanes[1] = 0;
    work->lanes[0] = 0;
    if (lanes & 1)
        work->lanes[0] = 1;
    if (lanes & 2)
        work->lanes[1] = 1;
    if (lanes & 4)
        work->lanes[2] = 1;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void TitleScoreFlashCallback(TitleScoreFlashWork *work) {
    Vector3 scores[3] = {{-0.1736f, 1.8164f, 0.245f}, {0.1076f, 1.8164f, 0.245f}, {0.3888f, 1.8164f, 0.245f}};
    Vector3 step = {-0.0302f, 0.0f, 0.0f};
    FTBL.scenCopyCharaToGame(TITL_GAME);
    FTBL.SetPosRotForGame(TITL_GAME, 256, &step, 99999999, 0);
    if (work->draw) {
        if (work->lanes[0])
            FTBL.UpdateGameNodeFlags(TITL_GAME, work->title->score, &scores[0], 1.0f, 0);
        if (work->lanes[1])
            FTBL.UpdateGameNodeFlags(TITL_GAME, work->title->bestScore, &scores[1], 1.0f, 0);
        if (work->lanes[2])
            FTBL.UpdateGameNodeFlags(TITL_GAME, work->title->previousScore, &scores[2], 1.0f, 0);
    }
    FTBL.HLib_DestroyCurrentEventTask();
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void TitleScoreFlashCallback(void *data) {
    TitleScoreFlashWork *work = static_cast<TitleScoreFlashWork *>(data);
    scenCopyCharaToGame(QTE_GAME_TITLE);
    SetPosRotForGame(QTE_GAME_TITLE, 256, &QTE_TITLE_DIGIT_STEP, 99999999, 0);
    if (work->draw) {
        if (work->lanes[0])
            UpdateGameNodeFlags(QTE_GAME_TITLE, work->title->score, &QTE_TITLE_SCORE_POSITIONS[0], 1, nullptr);
        if (work->lanes[1])
            UpdateGameNodeFlags(QTE_GAME_TITLE, work->title->bestScore, &QTE_TITLE_SCORE_POSITIONS[1], 1, nullptr);
        if (work->lanes[2])
            UpdateGameNodeFlags(QTE_GAME_TITLE, work->title->previousScore, &QTE_TITLE_SCORE_POSITIONS[2], 1, nullptr);
    }
    HLib::DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void ApplyTitleMittBehavior(TitleMittWork *mitt, unsigned short mode, unsigned short duration, int delay) {
    mitt->duration = duration;
    mitt->phase = 0;
    switch (mode) {
    case 0:
        FTBL.HLib_AssignCallbackForTask(mitt->task, TitleMittUp);
        break;
    case 1:
        FTBL.HLib_AssignCallbackForTask(mitt->task, TitleMittDown);
        break;
    case 2:
        FTBL.HLib_AssignCallbackForTask(mitt->task, TitleMittFake);
        break;
    case 3:
        FTBL.HLib_AssignCallbackForTask(mitt->task, TitleMittKnockout);
        break;
    case 4:
        FTBL.HLib_AssignCallbackForTask(mitt->task, TitleMittSleep);
        break;
    }
    if (delay)
        FTBL.HLib_SetupTimedTask(mitt->task, delay);
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void ApplyTitleMittBehavior(TitleMittWork *mitt, TitleMittMode mode, std::uint16_t duration, std::int32_t delay) {
    mitt->duration = duration;
    mitt->phase = 0;
    switch (mode) {
    case TitleMittMode::Up:
        HLib::AssignCallbackForTask(mitt->task, TitleMittUp);
        break;
    case TitleMittMode::Down:
        HLib::AssignCallbackForTask(mitt->task, TitleMittDown);
        break;
    case TitleMittMode::Fake:
        HLib::AssignCallbackForTask(mitt->task, TitleMittFake);
        break;
    case TitleMittMode::Knockout:
        HLib::AssignCallbackForTask(mitt->task, TitleMittKnockout);
        break;
    case TitleMittMode::Sleep:
        HLib::AssignCallbackForTask(mitt->task, TitleMittSleep);
        break;
    default:
        break;
    }
    if (delay)
        HLib::SetupTimedTask(mitt->task, delay);
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void TitleMittIdle(TitleMittWork *work) {
    work->phase = 0;
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void TitleMittIdle(void *data) {
    static_cast<TitleMittWork *>(data)->phase = 0;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void TitleMittUp(TitleMittWork *work) {
    Vector3i rotation;
    if (!work->phase) {
        work->frame = 0;
        work->phase = 1;
        work->raised = 1;
        FTBL.Loop3DSoundEffect(0x18b);
    }
    if (work->frame < work->duration) {
        int delta = work->frame - 1;
        rotation.x = (unsigned short)(int)((((float)((work->duration - delta) * -45) / (float)(work->duration + 1)) * 8192.0f) / 45.0f);
    } else if (work->frame < work->duration + 8) {
        switch (work->frame - work->duration) {
        case 0:
        case 1:
        case 4:
        case 5:
            rotation.x = 0xff4a;
            break;
        case 2:
        case 3:
        case 6:
        case 7:
            rotation.x = 0;
            break;
        }
    } else {
        rotation.x = 0;
        FTBL.HLib_AssignCallbackForTask(work->task, TitleMittIdle);
    }
    rotation.z = 0;
    rotation.y = 0;
    FTBL.EV_AT_SetAngY_0(work->character, 0x38000000, &rotation, 0);
    ++work->frame;
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void TitleMittUp(void *data) {
    TitleMittWork *work = static_cast<TitleMittWork *>(data);
    if (!work->phase) {
        work->frame = 0;
        work->phase = 1;
        work->raised = 1;
        Loop3DSoundEffect(0x18b);
    }
    std::uint32_t angle;
    if (work->frame >= work->duration) {
        if (work->frame >= work->duration + 8) {
            angle = 0;
            HLib::AssignCallbackForTask(work->task, TitleMittIdle);
        } else
            angle = ((work->frame - work->duration) & 2) ? 0 : 65354;
    } else {
        const float degrees = static_cast<float>(45 * (static_cast<std::int32_t>(work->frame) - work->duration - 1)) / static_cast<float>(work->duration + 1);
        angle = static_cast<std::uint16_t>(static_cast<std::int32_t>((degrees * 8192.0f) / 45.0f));
    }
    EV_AT_SetAngY(work->character, EventTransformFlags::AllAxes, Vector3i{static_cast<std::int32_t>(angle), 0, 0});
    ++work->frame;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void TitleMittDown(TitleMittWork *work) {
    Vector3i rotation;
    work->duration = 60;
    if (!work->phase) {
        work->frame = 0;
        work->phase = 1;
        work->raised = 0;
    }
    if (work->frame <= work->duration + 1)
        rotation.x = (unsigned short)(int)((((float)(-45 * work->frame) / (float)(work->duration + 1)) * 8192.0f) / 45.0f);
    else {
        rotation.x = 0xe000;
        FTBL.HLib_AssignCallbackForTask(work->task, TitleMittIdle);
    }
    rotation.z = 0;
    rotation.y = 0;
    FTBL.EV_AT_SetAngY_0(work->character, 0x38000000, &rotation, 0);
    ++work->frame;
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void TitleMittDown(void *data) {
    TitleMittWork *work = static_cast<TitleMittWork *>(data);
    work->duration = 60;
    if (!work->phase) {
        work->frame = 0;
        work->phase = 1;
        work->raised = 0;
    }
    std::uint32_t angle;
    if (work->frame > 61) {
        angle = 57344;
        HLib::AssignCallbackForTask(work->task, TitleMittIdle);
    } else
        angle = static_cast<std::uint16_t>(static_cast<std::int32_t>((((static_cast<float>(-45 * work->frame) / 61.0f) * 8192.0f) / 45.0f)));
    EV_AT_SetAngY(work->character, EventTransformFlags::AllAxes, Vector3i{static_cast<std::int32_t>(angle), 0, 0});
    ++work->frame;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void TitleMittFake(TitleMittWork *work) {
    Vector3i rotation;
    if (!work->phase) {
        work->frame = 0;
        work->phase = 1;
        work->raised = 0;
        FTBL.Loop3DSoundEffect(0x18b);
    }
    if (work->frame <= (int)((unsigned int)(work->duration + 1) >> 1)) {
        int elapsed = work->frame - 1;
        rotation.x = (unsigned short)(int)((((float)((work->duration - elapsed) * -45) / (float)(work->duration + 1)) * 8192.0f) / 45.0f);
    } else if (work->frame <= work->duration + 1)
        rotation.x = (unsigned short)(int)((((float)(-45 * work->frame) / (float)(work->duration + 1)) * 8192.0f) / 45.0f);
    else {
        rotation.x = 0xe000;
        FTBL.HLib_AssignCallbackForTask(work->task, TitleMittIdle);
    }
    rotation.z = 0;
    rotation.y = 0;
    FTBL.EV_AT_SetAngY_0(work->character, 0x38000000, &rotation, 0);
    ++work->frame;
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void TitleMittFake(void *data) {
    TitleMittWork *work = static_cast<TitleMittWork *>(data);
    if (!work->phase) {
        work->frame = 0;
        work->phase = 1;
        work->raised = 0;
        Loop3DSoundEffect(0x18b);
    }
    const std::uint32_t length = work->duration + 1;
    std::uint32_t angle;
    if (work->frame > length) {
        angle = 57344;
        HLib::AssignCallbackForTask(work->task, TitleMittIdle);
    } else {
        const std::int32_t numerator = work->frame > (length >> 1) ? -45 * work->frame : 45 * (static_cast<std::int32_t>(work->frame) - work->duration - 1);
        angle = static_cast<std::uint16_t>(static_cast<std::int32_t>(((static_cast<float>(numerator) / static_cast<float>(length)) * 8192.0f) / 45.0f));
    }
    EV_AT_SetAngY(work->character, EventTransformFlags::AllAxes, Vector3i{static_cast<std::int32_t>(angle), 0, 0});
    ++work->frame;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void TitleMittKnockout(TitleMittWork *work) {
    Vector3i rotation;
    if (!work->phase) {
        work->frame = 0;
        work->phase = 1;
        work->raised = 0;
        FTBL.Loop3DSoundEffect(0x18c);
        FTBL.Loop3DSoundEffect(0x189);
    }
    if (work->frame < 2)
        rotation.x = (unsigned short)(int)((((float)(-45 * work->frame) * 0.5f) * 8192.0f) / 45.0f);
    else if (work->frame < 10) {
        switch (work->frame - 2) {
        case 0:
        case 1:
        case 4:
        case 5:
            rotation.x = 0xe0b7;
            break;
        case 2:
        case 3:
        case 6:
        case 7:
            rotation.x = 0xe000;
            break;
        }
    } else {
        rotation.x = 0xe000;
        FTBL.HLib_AssignCallbackForTask(work->task, TitleMittIdle);
    }
    rotation.z = 0;
    rotation.y = 0;
    FTBL.EV_AT_SetAngY_0(work->character, 0x38000000, &rotation, 0);
    ++work->frame;
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void TitleMittKnockout(void *data) {
    TitleMittWork *work = static_cast<TitleMittWork *>(data);
    if (!work->phase) {
        work->frame = 0;
        work->phase = 1;
        work->raised = 0;
        Loop3DSoundEffect(0x18c);
        Loop3DSoundEffect(0x189);
    }
    std::uint32_t angle;
    if (work->frame < 2)
        angle = static_cast<std::uint16_t>(static_cast<std::int32_t>(((static_cast<float>(-45 * work->frame) * 0.5f) * 8192.0f) / 45.0f));
    else if (work->frame < 10)
        angle = ((work->frame & 2) != 0) ? 57527 : 57344;
    else {
        angle = 57344;
        HLib::AssignCallbackForTask(work->task, TitleMittIdle);
    }
    EV_AT_SetAngY(work->character, EventTransformFlags::AllAxes, Vector3i{static_cast<std::int32_t>(angle), 0, 0});
    ++work->frame;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void TitleMittSleep(void *data) {
    register TitleMittWork *work __asm__("r8") = data;
    Vector3i rotation;
    if (!work->phase) {
        work->frame = 0;
        work->phase = 0;
        work->raised = 0;
    }
    rotation.x = 0xe000;
    rotation.z = 0;
    rotation.y = 0;
    FTBL.EV_AT_SetAngY_0(work->character, 0x38000000, &rotation, 0);
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
void TitleMittSleep(void *data) {
    TitleMittWork *work = static_cast<TitleMittWork *>(data);
    if (!work->phase) {
        work->frame = 0;
        work->raised = 0;
        work->phase = 0;
    }
    EV_AT_SetAngY(work->character, EventTransformFlags::AllAxes, Vector3i{57344, 0, 0});
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
void PrepareTitleInput(TitleWork *work) {
    work->requireB = 0;
    work->requireA = 0;
    work->requireX = 0;
    work->inputWindow = work->timingFrames;
    work->inputFrames = 0;
    work->firstComboFrame = 0;
    work->buttons = 0;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
int PollTitleButtons(TitleWork *work) {
    unsigned int buttons = FTBL.GetCurrentControlInput(7);
    short count = 0;
    if (buttons) {
        if (buttons & 0x400) {
            work->buttons |= 0x100;
            ++count;
        }
        if (buttons & 0x200) {
            work->buttons |= 0x200;
            ++count;
        }
        if (buttons & 4) {
            work->buttons |= 0x400;
            ++count;
        }
        if (work->patternMode == 1 && work->buttons) {
            if (work->firstComboFrame || count > 1)
                return 1;
            work->firstComboFrame = work->inputFrames;
        } else if (work->buttons)
            return 1;
    }
    if ((work->firstComboFrame && work->inputFrames - work->firstComboFrame >= 5) || work->inputFrames >= work->inputWindow) {
        work->buttons = 0xa000;
        return 1;
    }
    {
        switch (work->inputFrames % 5) {
        case 2:
            FTBL.Loop3DSoundEffect(0xab);
        case 0:
        case 1:
            if (work->requireB)
                work->indicators[0] = 1;
            if (work->requireA)
                work->indicators[1] = 1;
            if (work->requireX)
                work->indicators[2] = 1;
            break;
        case 3:
        case 4:
            work->indicators[0] = 0;
            work->indicators[1] = 0;
            work->indicators[2] = 0;
            break;
        }
        ++work->inputFrames;
        return 0;
    }
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
bool PollTitleButtons(TitleWork *work) {
    const std::uint16_t buttons = static_cast<std::uint16_t>(GetCurrentControlInput(INPUT_NEW_PRESSES));
    std::int16_t count = 0;
    if (buttons) {
        const bool freeInput = GetIsFreeInputType(-1);
        const std::uint16_t b = freeInput ? 0x200 : 0x400;
        const std::uint16_t a = freeInput ? 0x400 : 0x200;
        if (buttons & b) {
            work->buttons |= 0x100;
            ++count;
        }
        if (buttons & a) {
            work->buttons |= 0x200;
            ++count;
        }
        if (buttons & 4) {
            work->buttons |= 0x400;
            ++count;
        }
        if (work->pattern[0] == 1) {
            if (work->buttons) {
                if (work->firstComboFrame || count > 1)
                    return true;
                work->firstComboFrame = static_cast<std::int32_t>(work->inputFrames);
            }
        } else if (work->buttons)
            return true;
    }
    if ((work->firstComboFrame && work->inputFrames - static_cast<std::uint32_t>(work->firstComboFrame) >= 5) || work->inputFrames >= work->inputWindow) {
        work->buttons = 40960;
        return true;
    }
    const std::uint32_t phase = work->inputFrames % 5;
    if (phase <= 2) {
        if (phase == 2)
            Loop3DSoundEffect(0xab);
        if (work->requireB)
            work->indicators[0] = 1;
        if (work->requireA)
            work->indicators[1] = 1;
        if (work->requireX)
            work->indicators[2] = 1;
    } else {
        work->indicators[0] = 0;
        work->indicators[1] = 0;
        work->indicators[2] = 0;
    }
    ++work->inputFrames;
    return false;
}
#endif

#if defined(SHENMUE_EVENT_NATIVE_TITL) && defined(SHENMUE_TITL_PLAY)
int ConsumeTitleButtons(TitleWork *work) {
    int success = 0;
    short count;
    do {
        if (!work)
            break;
        work->indicators[0] = 0;
        work->indicators[1] = 0;
        work->indicators[2] = 0;
        count = 0;
        work->skipEffect = 0;
        if (work->buttons == 0xa000 || !work->buttons) {
            work->skipEffect = 1;
            success = 0;
            break;
        }
        if (work->requireB && (work->buttons & 0x100))
            ++count;
        if (work->requireA && (work->buttons & 0x200))
            ++count;
        if (work->requireX && (work->buttons & 0x400))
            ++count;
        if (!work->requireB && (work->buttons & 0x100)) {
            success = 0;
            break;
        }
        if (!work->requireA && (work->buttons & 0x200)) {
            success = 0;
            break;
        }
        if (!work->requireX && (work->buttons & 0x400)) {
            success = 0;
            break;
        }
        success = 0;
        if ((work->patternMode == 1 && count == 2) || (work->patternMode != 1 && count == 1))
            success = 1;
    } while (0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (success)
#else
    if (success) {
        switch (FTBL.shenGetRandomInt32(5)) {
        case 0:
            FTBL.EV_PlayDialogue("0115A012");
            break;
        case 1:
            FTBL.EV_PlayDialogue("0115A013");
            break;
        case 2:
            FTBL.EV_PlayDialogue("0115A014");
            break;
        case 3:
            FTBL.EV_PlayDialogue("0115A015");
            break;
        default:
            FTBL.EV_PlayDialogue("0115A016");
            break;
        }
#endif
        FTBL.Loop3DSoundEffect(0x900ab);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    else
#else
    } else
#endif
        FTBL.Loop3DSoundEffect(0xa00ab);
    return success;
}
#elif !defined(SHENMUE_EVENT_NATIVE_TITL)
bool ConsumeTitleButtons(TitleWork *work) {
    bool result = false;
    if (work) {
        work->indicators[0] = 0;
        work->indicators[1] = 0;
        work->indicators[2] = 0;
        work->skipEffect = 0;
        const std::uint32_t buttons = work->buttons;
        if (buttons == 40960 || !buttons)
            work->skipEffect = 1;
        else {
            std::int16_t count = 0;
            if (work->requireB && (buttons & 0x100))
                ++count;
            if (work->requireA && (buttons & 0x200))
                ++count;
            if (work->requireX && (buttons & 0x400))
                ++count;
            if ((work->requireB || !(buttons & 0x100)) && (work->requireA || !(buttons & 0x200)) && (work->requireX || !(buttons & 0x400))) {
                result = work->pattern[0] == 1 ? count == 2 : count == 1;
            }
        }
    }
    if (g_forcePlayerGodmode) {
        result = true;
        work->skipEffect = 0;
    } else if (!result) {
        Loop3DSoundEffect(0xa00ab);
        return false;
    }
    const char *voices[]{"0115A012", "0115A013", "0115A014", "0115A015", "0115A016"};
    EV_PlayDialogue(voices[shenGetRandomInt32(5)]);
    Loop3DSoundEffect(0x900ab);
    return result;
}
#endif

#if !defined(SHENMUE_EVENT_NATIVE_TITL)
} // namespace shenmue::s2::areas
#endif
