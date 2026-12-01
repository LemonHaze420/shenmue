#include "s2/areas/area_exqt.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_dgct.hpp"
#include "s2/event_runtime.hpp"
#include "s2/model_component.hpp"
#include "s2/qte_game_entry.hpp"

namespace shenmue::s2::areas {
namespace {
constexpr Vector3 digitStep{-.015f, 0, 0}, digitScale{1.414f, 1.414f, 1.414f}, bonusScale{.75f, .75f, .75f};
void DrawNumber(std::int32_t score, const Vector3 &position, std::int32_t maximum = 99999999) {
    SetPosRotForGame(EXQT_MACHINE, 256, &digitStep, maximum, 0);
    UpdateGameNodeFlags(EXQT_MACHINE, score, &position, 1, &digitScale);
}
} // namespace
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_EXQT_PRESENTATION == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void ResetExciteMachineDisplay(void)
#else
void ResetExciteMachineDisplay()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HideExciteMachineParts();
    SetExciteMachinePart(162, 1);
    SetExciteMachinePart(163, 1);
    SetExciteMachinePart(164, 1);
    SetExciteMachinePart(165, 1);
#else
    HideExciteMachineParts();
    for (std::uint16_t i = 162; i < 166; ++i)
        SetExciteMachinePart(i, 1);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void HideExciteMachineParts(void)
#else
void HideExciteMachineParts()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    unsigned short i;
    Vector3 position;
    for (i = 0; i < 15; i++) {
        FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, i + 162, &position, 0, 2);
        position.z = 0.0f;
        FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, i + 162, &position, 0, 0);
    }
    for (i = 0; i < 6; i++) {
        FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, i + 182, &position, 0, 2);
        position.z = 0.0f;
        FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, i + 182, &position, 0, 0);
    }
#else
    for (std::uint16_t i = 162; i < 177; ++i)
        SetExciteMachinePart(i, 0);
    for (std::uint16_t i = 182; i < 188; ++i)
        SetExciteMachinePart(i, 0);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void SetExciteMachinePart(int part, int enabled)
#else
void SetExciteMachinePart(std::uint16_t part, std::int32_t enabled)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position;
    FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, part, &position, 0, 2);
    if (enabled == 1)
        position.z = 0.015f;
    else
        position.z = 0.0f;
    FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, part, &position, 0, 0);
#else
    Vector3 position;
    EV_scenApplyPosOrRotToPartOf(EXQT_MACHINE, part, &position, nullptr, EventCharacterPartTransformMode::Get);
    position.z = enabled == 1 ? .015f : 0;
    EV_scenApplyPosOrRotToPartOf(EXQT_MACHINE, part, &position, nullptr, EventCharacterPartTransformMode::Absolute);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateExciteLives(ExciteTaskWork *state)
#else
void UpdateExciteLives(const ExciteState &state)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    SetExciteMachinePart(175, 0);
    SetExciteMachinePart(174, 0);
    SetExciteMachinePart(167, 0);
    if (state->state.lives == 3)
        SetExciteMachinePart(175, 1);
    if (state->state.lives >= 2)
        SetExciteMachinePart(174, 1);
    if (state->state.lives)
        SetExciteMachinePart(167, 1);
#else
    SetExciteMachinePart(175, 0);
    SetExciteMachinePart(174, 0);
    SetExciteMachinePart(167, 0);
    if (state.lives == 3)
        SetExciteMachinePart(175, 1);
    if (state.lives >= 2)
        SetExciteMachinePart(174, 1);
    if (state.lives)
        SetExciteMachinePart(167, 1);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateExciteDisplay(ExciteTaskWork *state)
#else
void UpdateExciteDisplay(const ExciteState &state)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.scenCopyCharaToGame(EXQT_MACHINE);
    switch (state->state.state) {
    case 0:
        break;
    case 6:
        QueueExciteScoreFlash(state, 0, 0, 14);
        QueueExciteScoreFlash(state, 0, 28, 14);
        QueueExciteScoreFlash(state, 0, 56, 14);
        QueueExciteScoreFlash(state, 0, 84, 14);
        break;
    case 9:
        DrawExciteScore(state, 0);
        DrawExciteScore(state, 1);
        DrawExciteScore(state, 2);
        if (state->state.waitTarget != 60 || (short)state->state.timingBonus == 0) {
            DrawExciteWindow(state);
            DrawExciteBonus(state);
        }
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        DrawExciteScore(state, 0);
        DrawExciteScore(state, 1);
        DrawExciteScore(state, 2);
        DrawExciteWindow(state);
        break;
    case 8:
    case 16:
        DrawExciteScore(state, 0);
        DrawExciteScore(state, 1);
        DrawExciteScore(state, 2);
        break;
    case EXQT_RESULT_STATE:
        if (state->state.score >= state->state.best) {
            QueueExciteScoreFlash(state, 0, 1, 14);
            QueueExciteScoreFlash(state, 0, 28, 14);
            QueueExciteScoreFlash(state, 0, 56, 14);
            QueueExciteScoreFlash(state, 0, 84, 14);
        } else {
            QueueExciteScoreFlash(state, 1, 1, 14);
            QueueExciteScoreFlash(state, 1, 28, 14);
            QueueExciteScoreFlash(state, 1, 56, 14);
            QueueExciteScoreFlash(state, 1, 84, 14);
        }
        break;
    case 24:
    case 25:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 26:
#endif
        break;
    }
#else
    scenCopyCharaToGame(EXQT_MACHINE);
    switch (state.game.state) {
    case 6:
        QueueExciteScoreFlash(state, true);
        break;
    case 8:
        DrawExciteScore(state, 0);
        DrawExciteScore(state, 1);
        DrawExciteScore(state, 2);
        break;
    case 9:
        DrawExciteScore(state, 0);
        DrawExciteScore(state, 1);
        DrawExciteScore(state, 2);
        if (state.game.waitTarget != 60 || state.game.timingBonus == 0) {
            DrawExciteWindow(state);
            DrawExciteBonus(state);
        }
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        DrawExciteScore(state, 0);
        DrawExciteScore(state, 1);
        DrawExciteScore(state, 2);
        DrawExciteWindow(state);
        break;
    case 16:
        DrawExciteScore(state, 0);
        DrawExciteScore(state, 1);
        DrawExciteScore(state, 2);
        break;
    case 23:
        QueueExciteScoreFlash(state, false);
        break;
    default:
        break;
    }
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void DrawExciteWindow(ExciteTaskWork *state)
#else
void DrawExciteWindow(const ExciteState &state)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    unsigned short part = 177;
    Vector3 position;
    int count;
    short i;
    switch (state->state.patternStage) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 6:
    case 7:
        part = 177;
        break;
    case 2:
    case 5:
    case 8:
        part = 180;
        break;
    case 9:
        part = 179;
        break;
    case 10:
    case 11:
        part = 178;
        break;
    }
    EXQT_SET_VECTOR(position, -0.13f, 1.38f, 0.015f);
    count = 30 * (state->state.input.window - state->state.input.elapsed) / state->state.input.window;
    for (i = (short)count > 0 ? (short)count : 0; i > 0 && i <= 30; i--) {
        FTBL.scenGetCharaGameNode(EXQT_MACHINE, part, &position, 1.0f, 0);
        position.x += 0.007f;
    }
#else
    std::uint16_t part = 177;
    switch (state.patternStage) {
    case 2:
    case 5:
    case 8:
        part = 180;
        break;
    case 9:
        part = 179;
        break;
    case 10:
    case 11:
        part = 178;
        break;
    default:
        break;
    }
    const ExciteInput &input = state.controls.excite.input;
    Vector3 position{-.13f, 1.38f, .015f};
    if (input.window) {
        std::int16_t count = static_cast<std::int16_t>(30 * (input.window - input.elapsed) / input.window);
        while (count > 0) {
            if (count > 30)
                break;
            scenGetCharaGameNode(EXQT_MACHINE, part, &position, 1, nullptr);
            --count;
            position.x += .0070000002f;
        }
    }
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void DrawExciteBonus(ExciteTaskWork *state)
#else
void DrawExciteBonus(const ExciteState &state)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 step;
    Vector3 scale;
    Vector3 bonusScale;
    float x;
    Vector3 position;
    EXQT_SET_VECTOR(step, -0.015f, 0.0f, 0.0f);
    EXQT_SET_VECTOR(scale, 1.414f, 1.414f, 1.414f);
    EXQT_SET_VECTOR(bonusScale, 0.75f, 0.75f, 0.75f);
    x = (float)(state->state.input.window - state->state.input.elapsed) * 30.0f / (float)state->state.input.window * 0.007f + 0.02f + -0.13f;
    EXQT_SET_VECTOR(position, x, 1.38f, 0.015f);
    if ((short)state->state.timingBonus)
        FTBL.scenGetCharaGameNode(EXQT_MACHINE, 181, &position, 1.0f, &bonusScale);
    if (state->state.timingBonus == 100.0f)
        EXQT_SET_VECTOR(position, x + 0.055f, 1.38f, 0.015f);
    else if (state->state.timingBonus >= 10.0f)
        EXQT_SET_VECTOR(position, x + 0.04f, 1.38f, 0.015f);
    else
        EXQT_SET_VECTOR(position, x + 0.025f, 1.38f, 0.015f);
    FTBL.SetPosRotForGame(EXQT_MACHINE, 256, &step, 100, 0);
    FTBL.UpdateGameNodeFlags(EXQT_MACHINE, (short)state->state.timingBonus, &position, 1.0f, &scale);
#else
    const ExciteInput &input = state.controls.excite.input;
    const float divisor = input.window ? static_cast<float>(static_cast<std::int32_t>(input.window)) : 1.0f;
    const float x = (((static_cast<std::int32_t>(input.window - input.elapsed) * 30.0f) / divisor) * .0070000002f + .02f) - .13f;
    Vector3 position{x, 1.38f, .015f};
    if (static_cast<std::int32_t>(state.game.timingBonus))
        scenGetCharaGameNode(EXQT_MACHINE, 181, &position, 1, &bonusScale);
    position.x += state.game.timingBonus == 100 ? .055f : state.game.timingBonus < 10 ? .025f : .039999999f;
    DrawNumber(static_cast<std::int32_t>(state.game.timingBonus), position, 100);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void InitializeExciteMachineParts(void)
#else
void InitializeExciteMachineParts()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    short i;
    Vector3 positions[13] = {{0.0f, 1.44f, 0.0f}, {-0.083418f, 1.55f, 0.0f}, {0.004f, 1.602f, 0.0f}, {0.083029f, 1.55f, 0.0f}, {0.0f, 1.335f, 0.0f},
        {0.0f, 1.335f, 0.0f}, {0.0f, 1.335f, 0.0f}, {0.0f, 1.335f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f}};
    int parts[14] = {166, 169, 170, 176, 171, 172, 173, 182, 183, 184, 185, 186, 187, 0};
    float scales[13] = {1.0f, 1.3f, 1.3f, 1.3f, 1.0f, 1.0f, 1.0f, 1.0f, 0.53f, 0.53f, 0.53f, 0.53f, 0.53f};
    Vector3 scale;
    for (i = 0; parts[i] != 0; i++) {
        scale.x = scale.y = scales[i];
        scale.z = 1.0f;
        FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, parts[i], &positions[i], 0, 0);
        FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, parts[i], &scale, 0, 3);
    }
#else
    for (std::uint16_t i = 0; i < 13; ++i) {
        Vector3 position = QTE_MACHINE_POSITIONS[i];
        Vector3 scale{QTE_MACHINE_SCALES[i], QTE_MACHINE_SCALES[i], 1};
        EV_scenApplyPosOrRotToPartOf(EXQT_MACHINE, QTE_MACHINE_PARTS[i], &position, nullptr, EventCharacterPartTransformMode::Absolute);
        EV_scenApplyPosOrRotToPartOf(EXQT_MACHINE, QTE_MACHINE_PARTS[i], &scale, nullptr, EventCharacterPartTransformMode::Set);
    }
#endif
}

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_EXQT_PRESENTATION == 2
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueExciteStageDisplay(ExciteTaskWork *state)
#else
void QueueExciteStageDisplay(const ExciteState &state)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int part;
    switch (state->state.patternStage) {
    case 1:
        part = 172;
        break;
    case 2:
        part = 173;
        break;
    case 9:
        part = 182;
        break;
    case 0:
        part = 171;
        break;
    default:
        part = 171;
        break;
    }
    QueueExcitePart(part, 1, 0);
    QueueExcitePart(part, 0, 14);
    QueueExcitePart(part, 1, 28);
    QueueExcitePart(part, 0, 42);
    QueueExcitePart(part, 1, 56);
    QueueExcitePart(part, 0, 70);
    QueueExcitePart(part, 1, 84);
    QueueExcitePart(part, 0, 98);
#else
    const std::uint32_t part = state.patternStage == 1 ? 172 : state.patternStage == 2 ? 173 : state.patternStage == 9 ? 182 : 171;
    for (std::int32_t i = 0; i < 8; ++i)
        QueueExcitePart(part, (i & 1) == 0, 14 * i);
#endif
}

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_EXQT_PRESENTATION == 3
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueExciteResultDisplay(ExciteTaskWork *state)
#else
void QueueExciteResultDisplay(const ExciteState &state)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (state->state.score >= state->state.best) {
        QueueExcitePart(170, 1, 0);
        QueueExcitePart(170, 0, 14);
        QueueExcitePart(170, 1, 28);
        QueueExcitePart(170, 0, 42);
        QueueExcitePart(170, 1, 56);
        QueueExcitePart(170, 0, 70);
        QueueExcitePart(170, 1, 84);
    } else {
        QueueExcitePart(169, 1, 0);
        QueueExcitePart(169, 0, 14);
        QueueExcitePart(169, 1, 28);
        QueueExcitePart(169, 0, 42);
        QueueExcitePart(169, 1, 56);
        QueueExcitePart(169, 0, 70);
        QueueExcitePart(169, 1, 84);
    }
#else
    const std::uint32_t part = state.game.score < state.game.best ? 169 : 170;
    for (std::int32_t i = 0; i < 7; ++i) {
        HLib::Task *task = HLib::EnqueueTaskWithParameter(ExcitePartCallback, 6, 11, sizeof(ExcitePartWork), EXQT_TASK);
        if (i)
            HLib::SetupTimedTask(task, 14 * i);
        ExcitePartWork &work = *static_cast<ExcitePartWork *>(HLib::GetTaskParameter(task));
        work.part = part;
        // The three off callbacks deliberately retain the allocator's second DWORD.

        work.enabled = (i & 1) == 0;
    }
#endif
}

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_EXQT_PRESENTATION == 4
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueExcitePart(int part, int enabled, int delay)
#else
void QueueExcitePart(std::uint32_t part, std::int32_t enabled, std::int32_t delay)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(ExcitePartCallback, 6, 11, sizeof(ExcitePartWork), TASK_EVNT);
    ExcitePartWork *work;
    if (delay > 0)
        FTBL.HLib_SetupTimedTask(task, delay);
    work = (ExcitePartWork *)FTBL.HLib_GetTaskParameter(task);
    work->part = part;
    work->enabled = enabled;
#else
    HLib::Task *task = HLib::EnqueueTaskWithParameter(ExcitePartCallback, 6, 11, sizeof(ExcitePartWork), EXQT_TASK);
    if (delay > 0)
        HLib::SetupTimedTask(task, delay);
    ExcitePartWork &work = *static_cast<ExcitePartWork *>(HLib::GetTaskParameter(task));
    work.part = part;
    work.enabled = enabled;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void ExcitePartCallback(void *data)
#else
void ExcitePartCallback(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    ExcitePartWork *work = (ExcitePartWork *)data;
    Vector3 position;
    FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, work->part, &position, 0, 2);
    if (work->enabled == 1)
        position.z = 0.015f;
    else
        position.z = 0.0f;
    FTBL.scenApplyPosOrRotToChildId(EXQT_MACHINE, work->part, &position, 0, 0);
    FTBL.HLib_DestroyCurrentTask();
#else
    const ExcitePartWork &work = *static_cast<ExcitePartWork *>(data);
    SetExciteMachinePart(static_cast<std::uint16_t>(work.part), work.enabled);
    HLib::DestroyCurrentTask();
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void ExciteScoreCallback(void *data)
#else
void ExciteScoreCallback(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    ExciteScoreWork *work = (ExciteScoreWork *)data;
    Vector3 step;
    Vector3 scale;
    EXQT_SET_VECTOR(step, -0.015f, 0.0f, 0.0f);
    scale.x = 1.414f;
    scale.y = 1.414f;
    scale.z = 1.414f;
    if (work->ticks-- > 0) {
        FTBL.SetPosRotForGame(EXQT_MACHINE, 256, &step, 99999999, 0);
        FTBL.UpdateGameNodeFlags(EXQT_MACHINE, work->score, &work->position, 1.0f, &scale);
    } else
        FTBL.HLib_DestroyCurrentTask();
#else
    ExciteScoreWork &work = *static_cast<ExciteScoreWork *>(data);
    const std::int32_t ticks = work.ticks--;
    if (ticks <= 0)
        HLib::DestroyCurrentTask();
    else
        DrawNumber(work.score, work.position);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void QueueExciteScoreFlash(ExciteTaskWork *state, signed char which, int delay, int ticks)
#else
void QueueExciteScoreFlash(const ExciteState &state, bool initial)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(ExciteScoreCallback, 6, 11, sizeof(ExciteScoreWork), TASK_EVNT);
    ExciteScoreWork *work;
    if (delay > 0)
        FTBL.HLib_SetupTimedTask(task, delay);
    work = (ExciteScoreWork *)FTBL.HLib_GetTaskParameter(task);
    work->ticks = ticks;
    if (which == 0) {
        EXQT_SET_VECTOR(work->position, 0.055f, 1.58f, 0.015f);
        work->score = state->state.best;
    } else if (which == 1) {
        EXQT_SET_VECTOR(work->position, -0.032f, 1.528f, 0.015f);
        work->score = state->state.score;
    } else if (which == 2) {
        EXQT_SET_VECTOR(work->position, 0.13f, 1.528f, 0.015f);
        work->score = state->state.continued;
    }
#else
    const bool best = initial || state.game.score >= state.game.best;
    const Vector3 position = best ? Vector3{.055f, 1.58f, .015f} : Vector3{-.032000002f, 1.528f, .015f};
    for (std::int32_t i = 0; i < 4; ++i) {
        HLib::Task *task = HLib::EnqueueTaskWithParameter(ExciteScoreCallback, 6, 11, sizeof(ExciteScoreWork), EXQT_TASK);
        if (i || !initial)
            HLib::SetupTimedTask(task, i ? 28 * i : 1);
        ExciteScoreWork &work = *static_cast<ExciteScoreWork *>(HLib::GetTaskParameter(task));
        work.ticks = 14;
        work.position = position;
        work.score = best ? state.game.best : state.game.score;
    }
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void DrawExciteScore(ExciteTaskWork *state, signed char which)
#else
void DrawExciteScore(const ExciteState &state, std::uint8_t selector)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position;
    Vector3 step;
    Vector3 scale;
    int score;
    EXQT_SET_VECTOR(step, -0.015f, 0.0f, 0.0f);
    EXQT_SET_VECTOR(scale, 1.414f, 1.414f, 1.414f);
    score = 0;
    if (which == 0) {
        EXQT_SET_VECTOR(position, 0.055f, 1.58f, 0.015f);
        if (state->state.score >= state->state.best)
            score = state->state.score;
        else
            score = state->state.best;
    } else if (which == 1) {
        EXQT_SET_VECTOR(position, -0.032f, 1.528f, 0.015f);
        score = state->state.score;
    } else if (which == 2) {
        EXQT_SET_VECTOR(position, 0.13f, 1.528f, 0.015f);
        score = state->state.continued;
    }
    FTBL.SetPosRotForGame(EXQT_MACHINE, 256, &step, 99999999, 0);
    FTBL.UpdateGameNodeFlags(EXQT_MACHINE, score, &position, 1.0f, &scale);
#else
    std::int32_t score = 0;
    Vector3 position;
    switch (selector) {
    case 0:
        score = state.game.score >= state.game.best ? state.game.score : state.game.best;
        position = {.055f, 1.58f, .015f};
        break;
    case 1:
        score = state.game.score;
        position = {-.032000002f, 1.528f, .015f};
        break;
    case 2:
        score = state.game.continued;
        position = {.13f, 1.528f, .015f};
        break;
    default:
        break;
    }
    DrawNumber(score, position);
#endif
}

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void DrawGameCenterWindow(const ExciteState &state) {
    std::uint16_t part = 177;
    switch (state.patternStage) {
    case 1:
    case 4:
    case 7:
        part = 180;
        break;
    case 2:
    case 8:
        part = 179;
        break;
    case 5:
    case 9:
        part = 178;
        break;
    default:
        break;
    }
    const ExciteInput &input = state.controls.arcade.input;
    std::int16_t count = static_cast<std::int16_t>(30 * (input.window - input.elapsed) / input.window);
    Vector3 position{-.13f, 1.38f, .015f};
    while (count > 0) {
        if (count > 30)
            break;
        scenGetCharaGameNode(EXQT_MACHINE, part, &position, 1, nullptr);
        --count;
        position.x += .0070000002f;
    }
}
void DrawGameCenterBonus(const ExciteState &state) {
    const ExciteInput &input = state.controls.arcade.input;
    const float x =
        (((static_cast<std::int32_t>(input.window - input.elapsed) * 30.0f) / static_cast<std::int32_t>(input.window)) * .0070000002f + .02f) - .13f;
    Vector3 position{x, 1.38f, .015f};
    if (static_cast<std::int32_t>(state.game.timingBonus))
        scenGetCharaGameNode(EXQT_MACHINE, 181, &position, 1, &bonusScale);
    position.x += state.game.timingBonus == 100 ? .055f : state.game.timingBonus < 10 ? .025f : .039999999f;
    DrawNumber(static_cast<std::int32_t>(state.game.timingBonus), position, 100);
}
void UpdateGameCenterDisplay(const ExciteState &state) {
    scenCopyCharaToGame(EXQT_MACHINE);
    switch (state.game.state) {
    case 6:
        QueueExciteScoreFlash(state, true);
        break;
    case 8:
        DrawExciteScore(state, 0);
        DrawExciteScore(state, 1);
        DrawExciteScore(state, 2);
        if (state.game.waitTarget != 60 || state.game.timingBonus == 0) {
            DrawGameCenterWindow(state);
            DrawGameCenterBonus(state);
        }
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        DrawExciteScore(state, 0);
        DrawExciteScore(state, 1);
        DrawExciteScore(state, 2);
        DrawGameCenterWindow(state);
        break;
    case 15:
        DrawExciteScore(state, 0);
        DrawExciteScore(state, 1);
        DrawExciteScore(state, 2);
        break;
    case 21:
        QueueExciteScoreFlash(state, false);
        break;
    default:
        break;
    }
}
} // namespace shenmue::s2::areas

#endif
