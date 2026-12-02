#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#define AHQB_TASK SHEN_NAME4('E', 'V', 'N', 'T')
#define AHQB_PLAYER SHEN_NAME4('R', 'Y', 'O', '_')
#define AHQB_HTK SHEN_NAME4('H', 'T', 'K', '_')
#define AHQB_GOI SHEN_NAME4('G', 'O', 'I', '_')
#define AHQB_BASE SHEN_NAME4('A', 'B', 'A', 'S')
#define AHQB_DUMMY SHEN_NAME4('D', 'U', 'M', '0')
#define AHQB_WN00 SHEN_NAME4('W', 'N', '0', '0')
#define AHQB_WS00 SHEN_NAME4('W', 'S', '0', '0')
#define AHQB_AR03 SHEN_NAME4('A', 'R', '0', '3')
#define AHQB_DIS1 SHEN_NAME4('d', 'i', 's', '1')
#define AHQB_DIS2 SHEN_NAME4('d', 'i', 's', '2')
#define AHQB_FIRST_AUTHOR SHEN_NAME4('F', 'I', 'S', 'T')
#define AHQB_WIN_AUTHOR SHEN_NAME4('W', 'I', 'N', '_')
#define AHQB_LOSE_AUTHOR SHEN_NAME4('L', 'O', 'S', 'E')
#define AREA_AHQB SHEN_NAME4('A', 'H', 'Q', 'B')
#define AHQB_INVALID 0xffffffffU
extern const shen_name AHQB_CHARACTERS[];
typedef struct AhqbEventWork {
    HLibTask *task;
    short phase;
    unsigned short reserved06;
    unsigned int reserved08;
    int state;
    unsigned int reserved10;
    int qteResult[4];
    EventReadCharactersWork *characters;
} AhqbEventWork;
typedef struct AhqbComboQteWork {
    HLibTask *task, *parent;
    unsigned int frames;
    int totalFrames;
    short *result;
    short count;
    unsigned short reserved16;
    unsigned int sequence[10];
} AhqbComboQteWork;
extern const int areaLoopHandPoses[52][57];

void AreaAHQBMain(unsigned int);
void AHQBQueueMain(void *);
int AHQBInitialize(AhqbEventWork *);
void AHQBPlaceCombatants(void);
void AHQBAbort(void *);
void AHQBEndCallback(void *);
int AHQBFinishScene(AhqbEventWork *);
void AHQBMainCallback(void *);
int AHQBStartScene(AhqbEventWork *);
int AHQBCombatPhase(AhqbEventWork *);
int AHQBBeginCombat(AhqbEventWork *);
int AHQBCompleteCombat(void);
int AHQBFirstMiss(void);
int AHQBFirstFailure(void);
int AHQBFirstCounter(void);
int AHQBFirstFailureCamera(void);
void AHQBQueueSecondQte(AhqbEventWork *);
int AHQBSecondSuccess(void);
int AHQBSecondFailure(void);
int AHQBFinalSuccess(void);
int AHQBFinalFailure(void);
int AHQBWinScene(AhqbEventWork *);
int AHQBLoseScene(AhqbEventWork *);
void AHQBQueueComboQte(int *, int, unsigned short, ...);
void AHQBComboQteCallback(void *);
void AHQBEndComboQte(AhqbComboQteWork *);
#else
#include "s2/area_event.hpp"
#include "s2/event_characters.hpp"
#include <array>
#include <span>
#include "s2/area_names.hpp"
namespace shenmue::s2::areas {
inline constexpr shen_name AHQB_TASK{SHEN_NAME(EVNT)};
inline constexpr shen_name AHQB_PLAYER{SHEN_NAME(RYO_)};
inline constexpr shen_name AHQB_HTK{SHEN_NAME(HTK_)};
inline constexpr shen_name AHQB_GOI{SHEN_NAME(GOI_)};
inline constexpr shen_name AHQB_BASE{SHEN_NAME(ABAS)};
inline constexpr shen_name AHQB_DUMMY{SHEN_NAME(DUM0)};
inline constexpr shen_name AHQB_WN00{SHEN_NAME(WN00)};
inline constexpr shen_name AHQB_WS00{SHEN_NAME(WS00)};
inline constexpr shen_name AHQB_AR03{SHEN_NAME(AR03)};
inline constexpr shen_name AHQB_DIS1{SHEN_NAME(dis1)};
inline constexpr shen_name AHQB_DIS2{SHEN_NAME(dis2)};
inline constexpr shen_name AHQB_FIRST_AUTHOR{SHEN_NAME(FIST)};
inline constexpr shen_name AHQB_WIN_AUTHOR{SHEN_NAME(WIN_)};
inline constexpr shen_name AHQB_LOSE_AUTHOR{SHEN_NAME(LOSE)};
inline constexpr shen_name AHQB_INVALID{0xffffffffU};
inline constexpr shen_name AHQB_CHARACTERS[]{AHQB_PLAYER, AHQB_GOI, AHQB_HTK, AHQB_INVALID};
struct AhqbEventWork {
    HLib::Task *task;
    std::uint16_t phase, reserved0a;
    std::uint32_t reserved0c;
    std::int32_t state;
    std::uint32_t reserved14;
    std::int32_t qteResult[4];
    EventReadCharactersWork *characters;
};
struct AhqbComboQteWork {
    HLib::Task *task;
    HLib::Task *parent;
    std::uint32_t frames;
    std::int32_t totalFrames;
    std::int16_t *result;
    std::int16_t count;
    std::uint16_t reserved22;
    std::array<std::uint32_t, 11> sequence;
};
static_assert(sizeof(AhqbEventWork) == 0x30);
static_assert(offsetof(AhqbEventWork, phase) == 8 && offsetof(AhqbEventWork, state) == 0x10);
static_assert(offsetof(AhqbEventWork, qteResult) == 0x18 && offsetof(AhqbEventWork, characters) == 0x28);
static_assert(sizeof(AhqbComboQteWork) == 0x50 && offsetof(AhqbComboQteWork, sequence) == 0x24);
void AHQBQueueComboQte(std::int16_t *result, std::int32_t totalFrames, std::span<const std::uint16_t> sequence);
void AHQBComboQteCallback(void *data);
void AreaAHQBInit();
void AreaAHQBMain(std::uintptr_t);
void AHQBQueueMain(void *);
void AHQBMainCallback(void *);
void AHQBEndCallback(void *);
std::int32_t AHQBInitialize(AhqbEventWork *);
std::int32_t AHQBCombatPhase(AhqbEventWork *);
void AHQBPlaceCombatants();
std::int32_t AHQBBeginCombat(AhqbEventWork *);
std::int32_t AHQBCompleteCombat();
std::int32_t AHQBFirstMiss();
std::int32_t AHQBFirstFailure();
std::int32_t AHQBFirstCounter();
std::int32_t AHQBFirstFailureCamera();
std::int32_t AHQBSecondSuccess();
std::int32_t AHQBSecondFailure();
std::int32_t AHQBFinalSuccess();
std::int32_t AHQBFinalFailure();
extern const ScriptAreaDefinition areaAHQBScriptDefinition;
} // namespace shenmue::s2::areas

#endif
