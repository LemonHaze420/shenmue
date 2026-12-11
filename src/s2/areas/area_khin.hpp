#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_debug_dc.h"
#define KHIN_AREA SHEN_NAME4('K', 'H', 'I', 'N')
#define KHIN_TASK SHEN_NAME4('E', 'V', 'N', 'T')
#define KHIN_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define KHIN_HAND SHEN_NAME4('T', 'E', '_', 'R')
#define KHIN_WE00 SHEN_NAME4('W', 'E', '0', '0')
#define KHIN_QAW1 SHEN_NAME4('Q', 'A', 'W', '1')
#define KHIN_QJBT SHEN_NAME4('Q', 'J', 'B', 'T')
#define KHIN_OMAK SHEN_NAME4('O', 'M', 'A', 'K')
#define KHIN_TDY SHEN_NAME4('T', 'D', 'Y', '_')
#define KHIN_RRI SHEN_NAME4('R', 'R', 'I', '_')
#define KHIN_YHG SHEN_NAME4('Y', 'H', 'G', '_')
#define KHIN_SMU SHEN_NAME4('S', 'M', 'U', '_')
#define KHIN_SEG SHEN_NAME4('S', 'E', 'G', '_')
#define KHIN_KUK SHEN_NAME4('K', 'U', 'K', '_')
#define KHIN_OD5 SHEN_NAME4('O', 'D', '5', '_')
#define KHIN_OM2 SHEN_NAME4('O', 'M', '2', '_')
#define KHIN_MEY SHEN_NAME4('M', 'E', 'Y', '_')
#define KHIN_XHG SHEN_NAME4('X', 'H', 'G', '_')
#define KHIN_GST SHEN_NAME4('G', 'S', 'T', '_')
#define KHIN_AGN SHEN_NAME4('A', 'G', 'N', '_')
#define KHIN_PURCHASE_ITEM SHEN_NAME4('K', 'H', '0', '6')
#define KHIN_FIRST_PRIZE SHEN_NAME4('K', 'H', '0', '3')
#define KHIN_SECOND_PRIZE SHEN_NAME4('K', 'H', '0', '7')
#define KHIN_SCROLL_FIRST SHEN_NAME4('K', 'H', '1', '3')
#define KHIN_SCROLL_SECOND SHEN_NAME4('K', 'H', '1', '2')
#define KHIN_SCROLL_THIRD SHEN_NAME4('K', 'H', '0', '4')
#define KHIN_SCROLL_FOURTH SHEN_NAME4('K', 'H', '0', '5')
#define KHIN_SCROLL_FIRST_EXTRA SHEN_NAME4('K', 'H', '1', '6')
#define KHIN_SCROLL_SECOND_EXTRA SHEN_NAME4('K', 'H', '1', '4')
#define KHIN_SCROLL_THIRD_EXTRA SHEN_NAME4('K', 'H', '1', '7')
#define KHIN_SCROLL_FOURTH_EXTRA SHEN_NAME4('K', 'H', '1', '5')
#define KHIN_MEY_ITEM SHEN_NAME4('K', 'H', '1', '1')
#define KHIN_NONE 0
#define KHIN_INVALID 0xffffffffU
typedef struct KhinCharacterRow {
    shen_name character;
    unsigned int motion;
    const char **voices;
    shen_name firstItem, secondItem;
} KhinCharacterRow;
typedef struct KhinWork {
    HLibTask *task, *caller;
    KhinCharacterRow *row;
    unsigned char state;
    unsigned char reserved0d[3];
} KhinWork;
extern unsigned int khinSelector;
extern unsigned int khinItems[];
extern unsigned int khinMotions[8][3];
extern KhinCharacterRow khinCharacters[38];
void KhinPurchaseCallback(void *data);
void KhinGiveItemCallback(void *);
void KhinGiveSecondItemCallback(void *);
int KhinXhgWithdrawal(KhinWork *work);
int KhinGstWithdrawal(KhinWork *work);
int KhinAgnWithdrawal(KhinWork *work);
int KhinXhgDeposit(KhinWork *work);
int KhinGstDeposit(KhinWork *work);
int KhinAgnDeposit(KhinWork *work);
int KhinXhgCancel(KhinWork *work);
int KhinGstCancel(KhinWork *work);
int KhinAgnCancel(KhinWork *work);
int KhinXhgLeave(KhinWork *work);
int KhinGstLeave(KhinWork *work);
int KhinAgnLeave(KhinWork *);
int KhinTokensGreeting(KhinWork *work);
void KhinDisplayTokensCallback(void *);
void KhinTokenReward3000Callback(void *);
void KhinTokenReward10000Callback(void *);
void KhinTokenReward50000Callback(void *);
void KhinTokenReward200000Callback(void *);
void KhinTokenReward500000Callback(void *);
void KhinTokenReward1000000Callback(void *);
typedef struct KhinInput {
    int unused;
    unsigned int selector;
} KhinInput;
void RunKhinEvent(KhinInput *);
void SelectKhinCallback(void *);
void KhinPurchaseCallback(void *);
void KhinPraise(KhinWork *);
void KhinPurchaseExitCallback(void *);
void KhinReturnToMenuCallback(void *);
void KhinSlotCallback(void *);
int KhinXhgWithdrawal(KhinWork *);
int KhinGstWithdrawal(KhinWork *);
int KhinAgnWithdrawal(KhinWork *);
int KhinXhgDeposit(KhinWork *);
int KhinGstDeposit(KhinWork *);
int KhinAgnDeposit(KhinWork *);
int KhinXhgCancel(KhinWork *);
int KhinGstCancel(KhinWork *);
int KhinAgnCancel(KhinWork *);
int KhinXhgLeave(KhinWork *);
int KhinGstLeave(KhinWork *);
int KhinTokensGreeting(KhinWork *);
void KhinSlotExitCallback(void *);
extern Vector3i khinHandRotation;
extern int khinHandCommand[19][3];
void KhinQueueMessage(void *data);
void KhinEndMessageCallback(void *data);
#ifndef SHENMUE_KHIN_PART
#define SHENMUE_KHIN_PART 0
#endif
#else
#include "s2/area_event.hpp"
#include "s2/hlib.hpp"
#include "common/math.hpp"
#include <cstddef>
#include <cstdint>

namespace shenmue::s2 {
inline constexpr shen_name KHIN_AREA{SHEN_NAME(KHIN)}, KHIN_TASK{SHEN_NAME(EVNT)}, KHIN_RYO{SHEN_NAME(RYO_)}, KHIN_HAND{SHEN_NAME(TE_R)};
inline constexpr shen_name KHIN_INVALID{0xffffffffU}, KHIN_NONE{0};
inline constexpr shen_name KHIN_WE00{SHEN_NAME(WE00)}, KHIN_QAW1{SHEN_NAME(QAW1)}, KHIN_QJBT{SHEN_NAME(QJBT)}, KHIN_OMAK{SHEN_NAME(OMAK)};
struct KhinInput {
    std::int32_t unused;
    std::uint32_t selector;
};
struct KhinCharacterRow {
    shen_name character;
    std::uint32_t motion;
    const char *const *voices;
    shen_name firstItem, secondItem;
};
struct KhinWork {
    HLib::Task *task;
    HLib::Task *caller;
    const KhinCharacterRow *row;
    std::uint8_t state;
    std::byte reserved19[3];
    std::int32_t remaining;
    std::int8_t nextSelector;
    std::byte reserved21[7];
};
static_assert(sizeof(KhinInput) == 8 && offsetof(KhinInput, selector) == 4);
static_assert(sizeof(KhinCharacterRow) == 0x18 && offsetof(KhinCharacterRow, voices) == 8);
static_assert(sizeof(KhinWork) == 0x28 && offsetof(KhinWork, state) == 0x18 && offsetof(KhinWork, remaining) == 0x1c);
static_assert(offsetof(KhinWork, nextSelector) == 0x20);
extern std::uint32_t khinSelector;
void InitializeKhinEvent();
void RunKhinEvent(std::uintptr_t argument);
void KhinPurchaseCallback(void *data);
void KhinPurchaseExitCallback(void *data);
void KhinSlotCallback(void *data);
void KhinSlotExitCallback(void *data);
void KhinReturnToMenuCallback(void *data);
std::int32_t KhinXhgDeposit(KhinWork &work);
std::int32_t KhinGstDeposit(KhinWork &work);
std::int32_t KhinAgnDeposit(KhinWork &work);
std::int32_t KhinXhgWithdrawal(KhinWork &work);
std::int32_t KhinGstWithdrawal(KhinWork &work);
std::int32_t KhinAgnWithdrawal(KhinWork &work);
std::int32_t KhinXhgAward(KhinWork &work);
std::int32_t KhinGstAward(KhinWork &work);
std::int32_t KhinAgnAward(KhinWork &work);
std::int32_t KhinXhgLeave(KhinWork &work);
std::int32_t KhinGstLeave(KhinWork &work);
std::int32_t KhinAgnLeave(KhinWork &work);
std::int32_t KhinXhgCancel(KhinWork &work);
std::int32_t KhinGstCancel(KhinWork &work);
std::int32_t KhinAgnCancel(KhinWork &work);
std::int32_t KhinTokensGreeting(KhinWork &work);
void KhinDisplayTokensCallback(void *);
void KhinTokenReward3000Callback(void *);
void KhinTokenReward10000Callback(void *);
void KhinTokenReward50000Callback(void *);
void KhinTokenReward200000Callback(void *);
void KhinTokenReward500000Callback(void *);
void KhinTokenReward1000000Callback(void *);
inline constexpr ScriptAreaDefinition khinScriptDefinition{.areaId = KHIN_AREA, .field04 = 0, .init = InitializeKhinEvent, .main = RunKhinEvent};
} // namespace shenmue::s2
#endif
