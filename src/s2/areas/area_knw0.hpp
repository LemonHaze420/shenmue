#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_debug_dc.h"
#include "s2/areas/common/et_abort.h"
#include "s2/areas/common/et_thr.h"
#include "s2/training_seqp.hpp"
#define KNW0_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define KNW0_KNK SHEN_NAME4('K', 'N', 'K', '_')
#define KNW0_TASK SHEN_NAME4('E', 'V', 'N', 'T')
typedef TrainingWork Knw0Work;
typedef struct Knw0AuthorWork {
    HLibTask *task;
    unsigned int reserved04;
    shen_name author;
    short state;
    unsigned short reserved0e;
} Knw0AuthorWork;
typedef char Knw0AuthorSize[(sizeof(Knw0AuthorWork) == 16) ? 1 : -1];
extern const int areaLoopHandPoses[52][57];
#define Knw0ChestHand areaLoopHandPoses[18]
void Knw0OverlayEntry(unsigned int entry);
void RunKnw0(unsigned int entry);
void Knw0QueueAuthor(shen_name author);
void Knw0AuthorMainCallback(void *data);
void Knw0StartAuthorLoop(Knw0AuthorWork *work);
void Knw0AuthorLoopCallback(void *data);
void Knw0DisableAuthorControls(void);
void Knw0EndAuthor(Knw0AuthorWork *work);
void Knw0PrepareAuthorCharacters(void);
void Knw0RestoreAuthorCharacters(void);
void Knw0PrepareAuthorCharacter(shen_name character);
void Knw0RestoreAuthorCharacter(shen_name character);
void Knw0PrepareAuthorProp(shen_name character);
void Knw0RestoreAuthorProp(shen_name character);
typedef struct Knw0Prefix {
    Thr *sequence;
    HLibTask *task;
    int active, state;
    unsigned int frames;
    unsigned short camera, reserved16;
    void *motions[16];
    int entry;
    EventReadCharactersWork *characters;
} Knw0Prefix;
typedef char Knw0PrefixSize[(sizeof(Knw0Prefix) == 0x60) ? 1 : -1];
extern const shen_name knw0Characters[3];
void Knw0LoadResources(Knw0Work *work);
void Knw0DebugExit(void *data);
void Knw0Cleanup(Knw0Work *work);
void Knw0PrepareHands(shen_name character);
void Knw0RootCallback(void *data);
void Knw0RootSequence(void *data);
extern Vector3 knw0PlayerResetPosition, knw0TeacherResetPosition;
extern int knw0PlayerResetYaw, knw0TeacherResetYaw;
void Knw0RepositionSequence(void *data);
void Knw0ResetAuthorCharacters(Knw0Work *unused);
void Knw0RestoreActors(void);
int Knw0NeedsFacingReset(int practice);
extern Vector3 knw0PracticeDummyPosition;
extern char knw0Package[];
void Knw0CapturePractice(void *data);
void Knw0ExitPractice(void *data);
void Knw0AlignTeacher(void);
void Knw0FeedbackOpening(void *data);
void Knw0FeedbackClosing(void *unused);
void Knw0TensePalmsAndLegs(void *data);
void Knw0CombinedSlow(void *data);
void Knw0Unclassified(void *data);
void Knw0NeedlessMotion(void *data);
void Knw0StepForward(void *data);
void Knw0HandsForce(void *data);
void Knw0LegsForce(void *data);
void Knw0IdleAdvice(void *data);
void Knw0UnclassifiedThunk(void *data);
void Knw0CameraSequence(void *data);
int Knw0ChooseCamera(Knw0Work *work, int practice);
void Knw0ClearCamera(TrainingStats *control);
void Knw0SetCameraSequence(Thr *thr, unsigned int camera);
void Knw0ResetActors(int practice);
void Knw0InitializeActors(void *data);
void Knw0StartPractice(void *data);
void Knw0Introduction(void *data);
void Knw0FirstLesson(void *data);
void Knw0SecondLesson(void *data);
void Knw0FinishPractice(void *data);
void Knw0AwardMove(void *data);
extern int knw0AdviceShown;
void Knw0CheckPlayerPosition(int phase);
int Knw0CaptureNoop(Thr *unused, int practice);
void Knw0Decision(void *data);
KnmnFeedbackSelection *Knw0SelectFeedback(Thr *thr, KnmnFeedbackSelection *selection);
void Knw0Feedback(void *data);
void Knw0Success(void *data);
void Knw0UnnecessaryMove(void *data);
void Knw0AdviceB024(void *data);
void Knw0ExcessLegForce(void *data);
void Knw0MovingNeedlessly(void *data);
void Knw0ExcessForce(void *data);
void Knw0AdviceB050(void *data);
void Knw0HandsSlow(void *data);
void Knw0HandsVerySlow(void *data);
void Knw0AdviceB041(void *data);
void Knw0AdviceB042(void *data);
void Knw0LegsSlow(void *data);
void Knw0LegsVerySlow(void *data);
void Knw0AdviceB046(void *data);
void Knw0AdviceB047(void *data);
void Knw0CombinedSlowTiming(void *data);
void Knw0CombinedVerySlow(void *data);
extern unsigned char knw0MoveLcd[194];
#else
#include "s2/area_event.hpp"
#include "s2/event_characters.hpp"
#include "s2/seqp_event.hpp"
#include "common/math.hpp"
#include <cstring>
namespace shenmue::s2::areas {
inline constexpr shen_name KNW0_AREA{SHEN_NAME(KNW0)}, KNW0_TASK{SHEN_NAME(EVNT)};
inline constexpr shen_name KNW0_RYO{SHEN_NAME(RYO_)}, KNW0_KNK{SHEN_NAME(KNK_)}, KNW0_DEKU{SHEN_NAME(DEKU)};
inline constexpr shen_name KNW0_CHARACTERS[]{KNW0_RYO, KNW0_KNK, shen_name{0xffffffffU}};
inline constexpr Vector3 KNW0_INITIAL_PLAYER{.x = 335.100006103515625f, .y = 127, .z = 268.399993896484375f};
inline constexpr Vector3 KNW0_INITIAL_TEACHER{.x = 338.399993896484375f, .y = 127, .z = 268.5f};
inline constexpr Vector3 KNW0_TEACHER_POSITION{.x = 337.399993896484375f, .y = 127, .z = 270.100006103515625f};
inline constexpr Vector3 KNW0_PLAYER_POSITION{.x = 335.20001220703125f, .y = 127, .z = 268.100006103515625f};
struct Knw0MoveResult {
    std::int8_t status, phase, error, steps, force, timing, unused06, flags;
    std::int32_t detail;
};
struct Knw0Work {
    CompiledSequenceWork *sequence;
    HLib::Task *task;
    std::int32_t active, state;
    std::uint32_t frames;
    std::uint16_t camera, reserved1e;
    std::uint32_t motions[16];
    std::int32_t entryPoint;
    std::uint32_t reserved64;
    EventReadCharactersWork *characters;
    std::uint32_t reserved70;
    std::int8_t learnedMove;
    std::uint8_t reserved75;
    std::int16_t resultFrames;
    Knw0MoveResult results[100];
    std::byte reserved528[0x10];
    std::int32_t advicePending, timedAdvice, practiceWarning, practiceExpired;
    std::uint32_t repetitions, consecutiveRepetitions, previousRepetitions, attemptedMoves;
    std::int32_t firstFailures[10], repeatedFailures[10];
    std::uint32_t restCount, conversationActive;
    std::int32_t changeCamera, combinedPracticeEntries, restartMotion;
    std::uint16_t demonstrationCamera, reserved5be;
    CompiledSequenceWork *cameraSequence, *dialogueSequence, *timerSequence, *adviceSequence, *lcdSequence;
    std::int32_t practice, result, resultIndex, practiceCamera;
    std::uint32_t elapsed, adviceElapsed, attempts;
    std::int32_t repositionFrames[2];
    std::byte reserved60c[0x24];
    std::int32_t lcdFrames;
    std::uint32_t reserved634;
    const void *lcdBitmap;
    std::int32_t fightSuspended;
    std::byte reserved644[0xc];
    std::uint8_t practiceReady, turning;
    std::byte reserved652[0xa];
    std::uint8_t gesture;
    std::byte reserved65d[0x2b];
};
static_assert(sizeof(Knw0Work) == 0x688 && offsetof(Knw0Work, entryPoint) == 0x60 && offsetof(Knw0Work, results) == 0x78);
static_assert(offsetof(Knw0Work, advicePending) == 0x538 && offsetof(Knw0Work, gesture) == 0x65c);
template <class T> T Knw0Value(const void *data, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const std::byte *>(data) + offset, sizeof(value));
    return value;
}
template <class T> void Knw0Value(void *data, std::size_t offset, T value) {
    std::memcpy(static_cast<std::byte *>(data) + offset, &value, sizeof(value));
}
inline void Knw0Advance(CompiledSequenceWork &work, std::uint16_t mode) {
    work.previousMode = work.mode;
    work.mode = mode;
    work.continueAfterWait = 1;
    work.continueLoop = 1;
}
inline void Knw0Wait(CompiledSequenceWork &work, std::uint16_t mode, std::uint16_t next) {
    work.mode = mode;
    work.nextMode = next;
    work.continueAfterWait = 1;
}
inline void Knw0Wait(CompiledSequenceWork &work, std::uint16_t mode, std::uint16_t next, std::int32_t delay, std::int32_t immediate = 1) {
    work.mode = mode;
    work.nextMode = next;
    work.delay = delay;
    work.continueAfterWait = immediate;
}
CompiledSequenceWork *Knw0Child(CompiledSequenceWork &, HLib::TaskCallback, shen_name, std::int32_t);
void Knw0Complete(CompiledSequenceWork &, bool result = false);
void Knw0KillSequence(CompiledSequenceWork *);
void Knw0QueueAuthor(shen_name);
void Knw0RestoreActors();
void Knw0ResetActors(std::int32_t);
void Knw0InitializeActors(void *);
void Knw0RootSequence(void *);
void Knw0StartPractice(void *);
void Knw0Introduction(void *);
void Knw0FirstLesson(void *);
void Knw0SecondLesson(void *);
void Knw0FinishPractice(void *);
void Knw0AwardMove(void *);
void Knw0Decision(void *);
void Knw0CapturePractice(void *);
void Knw0Feedback(void *);
void Knw0ExitPractice(void *);
void Knw0Success(void *);
void Knw0ShowLcd(Knw0Work &);
extern const ScriptAreaDefinition knw0ScriptDefinition;
} // namespace shenmue::s2::areas
#endif
