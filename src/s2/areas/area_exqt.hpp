#pragma once

#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"

#define EXQT_MACHINE SHEN_NAME4('Q', 'T', 'E', 'M')
#define EXQT_RYO SHEN_NAME4('R', 'Y', 'O', '_')
typedef struct ExciteInput {
    unsigned int reserved00[2];
    unsigned int required, pressed, reserved10, window, reserved18, elapsed;
    int attempts;
    unsigned int part;
} ExciteInput;
typedef struct ExciteState {
    unsigned int flags;
    void *motion;
    int score, best, continued, successes;
    float cumulativeBonus, timingBonus;
    unsigned int state, waitElapsed;
    int waitTarget;
    unsigned int reserved2c, cycle;
    unsigned char lives, reserved35[7];
    float timeScale, patternScale;
    int tier, retryFrames;
    unsigned short patternStage;
    unsigned char patternByte, reserved4f;
    int immediateAdvance;
    ExciteInput input;
} ExciteState;
typedef struct ExcitePartWork {
    int part, enabled;
} ExcitePartWork;
typedef struct ExciteScoreWork {
    int ticks, score;
    Vector3 position;
} ExciteScoreWork;
typedef struct ExciteTaskWork {
    unsigned int reserved00;
    ExciteState state;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    char bgm[13];
    char audio[15];
    int soundScene;
#else
    unsigned char reserved80[32];
#endif
} ExciteTaskWork;
typedef char ExciteTaskWorkSize[(sizeof(ExciteTaskWork) == 0xa0) ? 1 : -1];
#if defined(SHENMUE_EVENT_EXQT)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
enum { EXQT_LOSS_VOICE_COUNT = 2, EXQT_MONEY_DELAY = 10, EXQT_RESULT_STATE = 22 };
#else
enum { EXQT_LOSS_VOICE_COUNT = 3, EXQT_MONEY_DELAY = 120, EXQT_RESULT_STATE = 23 };
#endif
#define EXQT_TASK TASK_EVNT
#define EXQT_COIN SHEN_NAME4('G', 'C', 'I', 'N')
#define EXQT_OMAKE SHEN_NAME4('O', 'M', 'A', 'K')
#define EXQT_INVALID 0xffffffffU
void InitializeExcitePosition(ExciteTaskWork *state);
void ResetExciteGame(ExciteTaskWork *state);
void ExciteMain(ExciteTaskWork *data);
void ExitExcite(ExciteTaskWork *state);
void ExciteAward(void *data);
void ExciteExitToOmake(void *data);
void BuildExciteInput(ExciteTaskWork *state);
void SetExciteTiming(float patternScale, float timeScale, ExciteTaskWork *work);
void InitializeExciteMachineParts(void);
void HideExciteMachineParts(void);
void ResetExciteMachineDisplay(void);
void SetExciteMachinePart(int part, int enabled);
void UpdateExciteLives(ExciteTaskWork *state);
void QueueExcitePart(int part, int enabled, int delay);
void QueueExciteStageDisplay(ExciteTaskWork *state);
void QueueExciteResultDisplay(ExciteTaskWork *state);
void ExcitePartCallback(void *data);
void ExciteScoreCallback(void *data);
void DrawExciteScore(ExciteTaskWork *state, signed char mode);
void DrawExciteWindow(ExciteTaskWork *state);
void DrawExciteBonus(ExciteTaskWork *state);
void UpdateExciteDisplay(ExciteTaskWork *state);
void QueueExciteScoreFlash(ExciteTaskWork *state, signed char which, int delay, int ticks);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void StartExciteIntro(void);
void StartExcitePaidIntro(void);
#else
void StartExciteIntro(int continued);
void StartExcitePaidIntro(int continued);
#endif
void StartExciteFreeIntro(void);
void ExciteLostLife(int finalLife);
void ExciteHighScoreReaction(void);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void ExciteFinishedReaction(void);
#else
void ExciteFinishedReaction(int score, int best);
#endif

void SelectExciteTiming(ExciteTaskWork *work);

int ConsumeExciteLife(ExciteTaskWork *work);

void ComputeExciteBonus(ExciteTaskWork *work);

void AccumulateExciteBonus(ExciteTaskWork *work);

void UpdateExciteScore(ExciteTaskWork *work);

int WaitExcite(ExciteTaskWork *work);

int ExciteNoMoneyReaction(void);

void ExciteRemovedLogger(void *data);
void ExciteAbort(void *data);

#endif
void ClearExciteInput(ExciteInput *input);
void SetExciteRequiredInput(ExciteInput *input, unsigned int mask);
int PollGameCenterInput(ExciteInput *input);
int ConsumeGameCenterInput(ExciteInput *input);
#else
#pragma once
#include "s2/area_event.hpp"
#include "s2/hlib.hpp"
#include "common/math.hpp"
#include <cstddef>
#include <cstdint>

namespace shenmue::s2::areas {
inline constexpr shen_name EXQT_AREA{SHEN_NAME(EXQT)}, EXQT_TASK{SHEN_NAME(EVNT)}, EXQT_MACHINE{SHEN_NAME(QTEM)};
inline constexpr shen_name EXQT_RYO{SHEN_NAME(RYO_)}, EXQT_COIN{SHEN_NAME(GCIN)}, EXQT_OMAKE{SHEN_NAME(OMAK)};
inline constexpr shen_name EXQT_INVALID{0xffffffffU};
struct ExciteGameState {
    std::uint32_t reserved00, flags, motion;
    std::int32_t score, best, continued, successes;
    float cumulativeBonus, timingBonus;
    std::uint32_t state, waitElapsed, waitTarget;
};
struct ExciteInput {
    std::uint32_t reserved00[3], required, pressed, reserved14, window, reserved1c, elapsed;
    std::int32_t attempts;
    std::uint32_t part;
};
struct ExciteState {
    ExciteGameState game;
    std::uint32_t reserved30, cycle;
    std::uint8_t lives;
    std::byte reserved39[7];
    float timeScale, patternScale;
    std::int32_t tier, retryFrames;
    std::int16_t patternStage;
    std::uint8_t patternByte, reserved53;
    std::int32_t immediateAdvance;
    union {
        struct {
            std::uint32_t reserved58;
            ExciteInput input;
        } excite;
        struct {
            ExciteInput input;
            std::uint32_t reserved84;
        } arcade;
    } controls;
};
struct ExciteTaskWork {
    std::uint32_t reserved00;
    ExciteState state;
    std::byte reserved8c[36];
};
struct ExcitePartWork {
    std::uint32_t part;
    std::int32_t enabled;
};
struct ExciteScoreWork {
    std::int32_t ticks, score;
    Vector3 position;
};
static_assert(sizeof(ExciteGameState) == 0x30 && sizeof(ExciteInput) == 0x2c && sizeof(ExciteState) == 0x88);
static_assert(offsetof(ExciteState, lives) == 0x38 && offsetof(ExciteState, controls) == 0x58);
static_assert(offsetof(ExciteState, controls.excite.input) == 0x5c && offsetof(ExciteState, controls.arcade.input) == 0x58);
static_assert(sizeof(ExciteTaskWork) == 0xb0 && sizeof(ExcitePartWork) == 8 && sizeof(ExciteScoreWork) == 0x14);
static_assert(offsetof(ExciteInput, required) == 0x0c && offsetof(ExciteInput, pressed) == 0x10);
static_assert(offsetof(ExciteInput, window) == 0x18 && offsetof(ExciteInput, elapsed) == 0x20 && offsetof(ExciteInput, part) == 0x28);
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || (defined(SHENMUE_EVENT_EXQT_DATA) && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))
#if !defined(SHENMUE_EVENT_OVERLAY)
inline
#endif
    int exciteCoinHandPose[57] = {0, 4185, 63534, 0, 0, 62988, 0, 62624, 3822, 0, 182, 60258, 0, 0, 61168, 0, 0, 57710, 0, 546, 3822, 0, 0, 56618, 0, 0, 52614,
        0, 0, 56072, 0, 546, 1820, 0, 0, 54798, 0, 0, 52614, 0, 0, 58256, 0, 546, 909, 0, 0, 51704, 0, 0, 55708, 0, 0, 55890, 0, 546, 1092};
#if defined(SHENMUE_EVENT_OVERLAY)
Vector3 exciteCoinPosition = {.137f, .043f, -.015f};
Vector3i exciteCoinRotation = {5461, 9284, 63351};
#else
inline Vector3 exciteCoinPosition{.137f, .043f, -.015f};
inline Vector3i exciteCoinRotation{5461, 9284, 63351};
#endif
#else
extern int exciteCoinHandPose[57];
extern Vector3 exciteCoinPosition;
extern Vector3i exciteCoinRotation;
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void InitializeExqt();
void RunExqt(std::uintptr_t);
void ExciteMain(void *);
void InitializeExcitePosition(ExciteState &);
void ResetExciteGame(ExciteState &);
void SetExciteRequiredInput(ExciteInput &, std::uint32_t);
bool PollExciteInput(ExciteInput &);
bool ConsumeExciteInput(ExciteInput &);
void BuildExciteInput(ExciteState &);
void SetExciteTiming(ExciteState &, ExciteInput &);
void InitializeExciteMachineParts();
void HideExciteMachineParts();
void ResetExciteMachineDisplay();
void SetExciteMachinePart(std::uint16_t, std::int32_t);
void UpdateExciteLives(const ExciteState &);
void ExcitePartCallback(void *);
void ExciteScoreCallback(void *);
void QueueExcitePart(std::uint32_t, std::int32_t, std::int32_t);
void QueueExciteStageDisplay(const ExciteState &);
void QueueExciteResultDisplay(const ExciteState &);
void DrawExciteScore(const ExciteState &, std::uint8_t);
void DrawExciteWindow(const ExciteState &);
void DrawExciteBonus(const ExciteState &);
void UpdateExciteDisplay(const ExciteState &);
void QueueExciteScoreFlash(const ExciteState &, bool);
void StartExciteIntro(bool);
void StartExcitePaidIntro(bool);
void StartExciteFreeIntro();
void ExciteLostLife(bool);
void ExciteHighScoreReaction();
void ExciteFinishedReaction(std::int32_t, std::int32_t);
extern const ScriptAreaDefinition exqtScriptDefinition;
} // namespace shenmue::s2::areas
#endif
