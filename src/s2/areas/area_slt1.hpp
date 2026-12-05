#pragma once
#if defined(SHENMUE_EVENT_NATIVE_SLT1)
#include "s2/events/event_dc.h"
#include "s2/event_queued_dc.h"
#include "s2/event_debug_dc.h"
typedef HLibTask Slt1Task;
#else
#include "s2/area_event.hpp"
#include "s2/hlib.hpp"
#include <cstddef>
#include <cstdint>
namespace shenmue::s2 {
using Slt1Task = HLib::Task;
inline constexpr shen_name TASK_SLT1{SHEN_NAME(SLT1)};
inline constexpr shen_name CHAR_SLOT_EYE{SHEN_NAME(SEYE)};
#endif

typedef struct Slt1EnqueueParams {
    shen_name machine;
    int entry;
} Slt1EnqueueParams;
typedef struct Slt1Work {
    Slt1Task *task, *score;
    shen_name machine, dealer, prize;
    int entry, denomination, availableCoins, credits, coins, insertCoins, wager, previousWager, payout;
    int angles[3], speeds[3];
#if !(defined(SHENMUE_EVENT_NATIVE_SLT1) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))
    int handActive, forceJackpot, celebration;
    unsigned char statusTimer;
    signed char handDelay;
#endif
    signed char state, authorState, prizeState, drumState;
    signed char reelTimers[3], stops[3];
#if defined(SHENMUE_EVENT_NATIVE_SLT1) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    signed char stoppedReels;
#else
    unsigned char stoppedReels;
#endif
#if defined(SHENMUE_EVENT_NATIVE_SLT1)
    signed char bounce[3];
#else
    unsigned char bounce[3];
#endif
    unsigned char winningLines;
#if defined(SHENMUE_EVENT_NATIVE_SLT1) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    unsigned char celebration;
#endif
    unsigned char selection, slideLeft, slideRight;
} Slt1Work;
typedef struct Slt1ScoreWork {
    Slt1Task *task, *root;
    int credits;
#if !defined(SHENMUE_EVENT_NATIVE_SLT1)
    std::byte reserved14[4];
#endif
} Slt1ScoreWork;
#if defined(SHENMUE_EVENT_NATIVE_SLT1)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char Slt1WorkSize[sizeof(Slt1Work) == 0x64 ? 1 : -1];
#else
typedef char Slt1WorkSize[sizeof(Slt1Work) == 0x70 ? 1 : -1];
#endif
typedef char Slt1ScoreSize[sizeof(Slt1ScoreWork) == 12 ? 1 : -1];
void Slt1QueueMessage(void *data);
void Slt1MessageCallback(void *data);
#define SLT1_SLOT SHEN_NAME4('S', 'L', 'O', 'T')
extern unsigned char slt1PayOutLampFrame, slt1BetLampFrame, slt1StartLampFrame;
extern int slt1PrizeDenomination;
void Slt1Lamp(signed char part, int enabled);
void Slt1Main(void *data);
void Slt1Score(void *data);
void Slt1AuthorStart(void *data);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Slt1SetupHand(void *data);
#else
void Slt1SetupHand(Slt1Work *work);
#endif
void Slt1Betting(void *data);
void Slt1Spin(void *data);
void Slt1Exit(void *data);
void Slt1AuthorExit(void *data);
extern signed char slt1Strip[3][22];
extern short slt1Bet[];
extern signed char slt1Patterns[17][3];
extern short slt1Pay[17];
extern int slt1HandButton[];
int Slt1Choose(Slt1Work *work);
int Slt1Explain(Slt1Work *work);

#define SLT1_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define SLT1_HAND SHEN_NAME4('T', 'E', '_', 'R')
#define HAND SLT1_HAND
#define RYO SLT1_RYO
#define PRIZE_HAND SHEN_NAME4('T', 'E', '_', 'r')
#define DRUM SHEN_NAME4('D', 'R', 'U', 'M')
#define EYE SHEN_NAME4('S', 'E', 'Y', 'E')
#define SLT1_EYE EYE
#define SLOT SLT1_SLOT
#define WEG0 SHEN_NAME4('W', 'E', 'G', '0')
#define WES1 SHEN_NAME4('W', 'E', 'S', '1')
#define QA22 SHEN_NAME4('Q', 'A', '2', '2')
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
extern short slt1Odds[];
#else
extern short slt1Odds[][22];
#endif
extern short slt1Weights[][6];
extern signed char slt1Stops[6][3][66];
extern int slt1HandRelax[], slt1HandInsert[], slt1HandButton[], slt1HandPress[], slt1HandPrize[], slt1HandLever[], slt1CashParts[];
extern Vector3i slt1PrizeHandRotation, slt1LeverHandRotation;
extern signed char slt1LeverFrame;
extern unsigned int slt1ScoreFrame;
struct DateTime {
    unsigned char year, month, day, week, hour, minute, second, retained07;
    unsigned short flags;
};
void Slt1Queue(const Slt1EnqueueParams *parameters);
void Slt1Main(void *data);
void Slt1Score(void *data);
void Slt1SetupLights(void);
void Slt1Spin(void *data);
void Slt1AdvanceReels(Slt1Work *work);
int Slt1Evaluate(Slt1Work *work);
int Slt1Symbol(short row, int reel, int stop);
int Slt1Payline(int line, int first, int second, int third, Slt1Work *work);
void Slt1Exit(void *data);
void Slt1AuthorStart(void *data);
int Slt1Choose(Slt1Work *work);
int Slt1Explain(Slt1Work *work);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Slt1SetupHand(void *data);
#else
void Slt1SetupHand(Slt1Work *work);
#endif
void Slt1Betting(void *data);
void Slt1PayOut(void *data);
void Slt1Bet(void *data);
void Slt1StartButton(void *data);
void Slt1SelectCoin(void *data);
void Slt1SelectMoney(void *data);
void Slt1PullLever(void *data);
void Slt1InsertCoin(void *data);
void Slt1InsertMoney(void *data);
void Slt1CoinDisplay(Slt1Work *work);
void Slt1Lamp(signed char part, int enabled);
void Slt1Prize(void *data);
void Slt1GrantPrize(void *data);
void Slt1ButtonLampPayOut(void *data);
void Slt1ButtonLampBet(void *data);
void Slt1ButtonLampStart(void *data);
void Slt1AuthorExit(void *data);

#if defined(SHENMUE_TARGET_S2_DC_EU)
enum { SLT1_DECLINE_ICON = 23, SLT1_AUTHORED_LINE_OFFSET = 1 };
#else
enum { SLT1_DECLINE_ICON = 34, SLT1_AUTHORED_LINE_OFFSET = 0 };
#endif

#else
static_assert(sizeof(Slt1EnqueueParams) == 8 && offsetof(Slt1EnqueueParams, entry) == 4);
static_assert(sizeof(Slt1Work) == 0x78 && offsetof(Slt1Work, machine) == 0x10 && offsetof(Slt1Work, denomination) == 0x20);
static_assert(offsetof(Slt1Work, angles) == 0x40 && offsetof(Slt1Work, speeds) == 0x4c && offsetof(Slt1Work, handActive) == 0x58);
static_assert(offsetof(Slt1Work, state) == 0x66 && offsetof(Slt1Work, reelTimers) == 0x6a && offsetof(Slt1Work, stops) == 0x6d);
static_assert(offsetof(Slt1Work, stoppedReels) == 0x70 && offsetof(Slt1Work, selection) == 0x75 && offsetof(Slt1Work, slideRight) == 0x77);
static_assert(sizeof(Slt1ScoreWork) == 0x18 && offsetof(Slt1ScoreWork, credits) == 0x10);
void QueueSlt1(std::uintptr_t argument);
extern const ScriptAreaDefinition slt1ScriptDefinition;
} // namespace shenmue::s2

#endif
