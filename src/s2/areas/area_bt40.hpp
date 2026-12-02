#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_debug_dc.h"
#include "s2/areas/common/et_thr.h"
#define BT40_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define BT40_JOY SHEN_NAME4('J', 'O', 'P', '_')
#define BT40_BASE SHEN_NAME4('B', 'A', 'S', 'E')
#define BT40_AU0 SHEN_NAME4('A', 'U', '_', '0')
#define BT40_AU1 SHEN_NAME4('A', 'U', '_', '1')
typedef struct Bt40AuthorWork {
    HLibTask *task;
    int reserved04;
    shen_name command;
    short phase;
    short reserved0e;
} Bt40AuthorWork;
typedef struct Bt40BoutWork {
    Thr *sequence;
    HLibTask *task;
    int active, phase, reserved10, reserved14;
    int motions[16];
    int mode;
    EventReadCharactersWork *characters;
    int reserved60, reserved64;
    int result, difficulty, rank, retries, lastAdjustment;
} Bt40BoutWork;
extern const shen_name bt40Characters[], bt40ChallengeCharacters[];
extern shen_name bt40AuthorCharacters[], bt40AuthorChallengeCharacters[];
void Bt40EventEntry(int parameter);
void QueueAuthor(shen_name command);
void AuthorCallback(void *data);
void Bt40AuthorStart(Bt40AuthorWork *work);
void AuthorFrame(void *data);
void Bt40AuthorSetup(Bt40AuthorWork *work);
void Bt40AuthorExit(Bt40AuthorWork *work);
void Bt40HideAuthorCharacters(Bt40AuthorWork **work);
void Bt40RestoreAuthorCharacters(Bt40AuthorWork **work);
void Bt40PrepareAuthorCharacter(shen_name character);
void Bt40RestoreAuthorCharacter(shen_name character);
void Bt40PrepareAuthorProp(shen_name character);
void Bt40RestoreAuthorProp(shen_name character);
void BT40_event_function(int parameter);
void Bt40Initialize(Bt40BoutWork *work);
void Bt40DebugExit(Bt40BoutWork *work);
void Exit(Bt40BoutWork *work);
void Bt40SetCharacterHidden(shen_name character, int hidden);
void Bt40BoutCallback(void *data);
void NormalSequence(void *data);
void FightSequence(void *data);
void ChallengeSequence(void *data);
typedef char Bt40BoutSize[(sizeof(Bt40BoutWork) == 124) ? 1 : -1];
typedef char Bt40AuthorSize[(sizeof(Bt40AuthorWork) == 16) ? 1 : -1];
extern Vector3 bt40RyoPosition, bt40JoyPosition, bt40FourthPosition, bt40SixthPosition, bt40ThirdPosition, bt40FifthPosition, bt40KrePosition;
extern Vector3i bt40RyoAngle, bt40JoyAngle, bt40FourthAngle, bt40SixthAngle, bt40ThirdAngle, bt40FifthAngle, bt40KreAngle;
extern Vector3 bt40ChallengeRyoPosition, bt40ChallengeJoyPosition, bt40LeavePosition;
extern float bt40DifficultyScale[16];
extern int bt40DifficultyFlags[16];

#else
#include "s2/area_event.hpp"
#include "s2/hlib.hpp"
#include "s2/event_characters.hpp"
#include "s2/seqp_event.hpp"
#include <cstddef>
#include <cstdint>
namespace shenmue::s2 {
struct Bt40BoutWork {
    CompiledSequenceWork *sequence;
    HLib::Task *task;
    std::int32_t active, phase;
    std::byte reserved18[8];
    std::int32_t motions[16];
    std::int64_t mode;
    EventReadCharactersWork *characters;
    std::byte reserved70[8];
    std::int32_t result, difficulty, rank, retries, lastAdjustment;
    std::byte reserved8c[4];
};
static_assert(sizeof(Bt40BoutWork) == 0x90);
static_assert(offsetof(Bt40BoutWork, mode) == 0x60);
static_assert(offsetof(Bt40BoutWork, characters) == 0x68);
static_assert(offsetof(Bt40BoutWork, result) == 0x78);
void BT40_init_func();
void BT40_event_function(std::uintptr_t parameter);
void Bt40BoutCallback(void *parameter);
extern const ScriptAreaDefinition areaBT40ScriptDefinition;
} // namespace shenmue::s2
#endif
