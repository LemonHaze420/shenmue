#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/areas/common/et_abort.h"
#define JUKB_TASK SHEN_NAME4('E', 'V', 'N', 'T')
#define JUKB_PLAYER SHEN_NAME4('R', 'Y', 'O', '_')
#define JUKB_BOX SHEN_NAME4('J', 'B', 'O', 'X')
#define JUKB_FINGER SHEN_NAME4('Y', 'U', 'B', 'I')
#define JUKB_COIN SHEN_NAME4('J', 'U', 'C', 'O')
#define JUKB_INPUT SHEN_NAME4('B', 'T', 'E', 'V')
#define JUKB_AKS1 SHEN_NAME4('A', 'K', 'S', '1')
#define JUKB_QTB3 SHEN_NAME4('Q', 'T', 'B', '3')
#define JUKB_ARA0 SHEN_NAME4('A', 'R', 'A', '0')
#define JUKB_AKT0 SHEN_NAME4('A', 'K', 'T', '0')
#define JUKB_QCFE SHEN_NAME4('Q', 'C', 'F', 'E')
#define JUKB_WECF SHEN_NAME4('W', 'E', 'C', 'F')
#define JUKB_QB00 SHEN_NAME4('Q', 'B', '0', '0')
#define JUKB_QCAE SHEN_NAME4('Q', 'C', 'A', 'E')
#define JUKB_ARC0 SHEN_NAME4('A', 'R', 'C', '0')
#define JUKB_WES1 SHEN_NAME4('W', 'E', 'S', '1')
#define JUKB_WEG0 SHEN_NAME4('W', 'E', 'G', '0')
#define JUKB_QA22 SHEN_NAME4('Q', 'A', '2', '2')
#define JUKB_INVALID 0xffffffffU
#define JUKB_TARGET1 SHEN_NAME4('T', 'J', 'T', '1')
#define JUKB_TARGET2 SHEN_NAME4('T', 'J', 'T', '2')
#define JUKB_TARGET3 SHEN_NAME4('T', 'J', 'T', '3')
#define JUKB_TARGET4 SHEN_NAME4('T', 'J', 'T', '4')
#define JUKB_TARGET5 SHEN_NAME4('T', 'J', 'T', '5')
#define JUKB_TARGET6 SHEN_NAME4('T', 'J', 'T', '6')
#define JUKB_TARGET7 SHEN_NAME4('T', 'J', 'T', '7')
#define JUKB_TARGET8 SHEN_NAME4('T', 'J', 'T', '8')
#define JUKB_TARGET9 SHEN_NAME4('T', 'J', 'T', '9')
#if defined(SHENMUE_TARGET_S2_DC_EU)
enum { JUKB_ACCEPT_CHOICE = 36, JUKB_CANCEL_CHOICE = 23 };
#else
enum { JUKB_ACCEPT_CHOICE = 234, JUKB_CANCEL_CHOICE = 154 };
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define JUKB_NO_MONEY_CHOICES 3.0f
enum { JUKB_DECLINE_DELAY = 100 };
#else
#define JUKB_NO_MONEY_CHOICES 4.0f
enum { JUKB_DECLINE_DELAY = 50 };
#endif
#else
#include "s2/area_event.hpp"
#include "s2/math.hpp"
#include <cstddef>
#include <cstdint>
#include "s2/area_names.hpp"

namespace shenmue::s2::areas {
inline constexpr shen_name JUKB_TASK{SHEN_NAME(EVNT)};
inline constexpr shen_name JUKB_PLAYER{SHEN_NAME(RYO_)};
inline constexpr shen_name JUKB_BOX{SHEN_NAME(JBOX)};
inline constexpr shen_name JUKB_FINGER{SHEN_NAME(YUBI)};
inline constexpr shen_name JUKB_COIN{SHEN_NAME(JUCO)};
inline constexpr shen_name JUKB_INPUT{SHEN_NAME(BTEV)};
inline constexpr shen_name JUKB_AKS1{SHEN_NAME(AKS1)};
inline constexpr shen_name JUKB_QTB3{SHEN_NAME(QTB3)};
inline constexpr shen_name JUKB_ARA0{SHEN_NAME(ARA0)};
inline constexpr shen_name JUKB_AKT0{SHEN_NAME(AKT0)};
inline constexpr shen_name JUKB_QCFE{SHEN_NAME(QCFE)};
inline constexpr shen_name JUKB_WECF{SHEN_NAME(WECF)};
inline constexpr shen_name JUKB_QB00{SHEN_NAME(QB00)};
inline constexpr shen_name JUKB_QCAE{SHEN_NAME(QCAE)};
inline constexpr shen_name JUKB_ARC0{SHEN_NAME(ARC0)};
inline constexpr shen_name JUKB_WES1{SHEN_NAME(WES1)};
inline constexpr shen_name JUKB_WEG0{SHEN_NAME(WEG0)};
inline constexpr shen_name JUKB_QA22{SHEN_NAME(QA22)};
inline constexpr shen_name JUKB_TARGETS[9]{SHEN_NAME(TJT1), SHEN_NAME(TJT2), SHEN_NAME(TJT3), SHEN_NAME(TJT4), SHEN_NAME(TJT5),
                                           SHEN_NAME(TJT6), SHEN_NAME(TJT7), SHEN_NAME(TJT8), SHEN_NAME(TJT9)};
using HLibTask = HLib::Task;
#pragma pack(push, 4)
#endif
typedef struct JukbTaskData {
    HLibTask *self;
#if defined(SHENMUE_EVENT_OVERLAY)
    unsigned int reserved04;
#else
    std::uint64_t reserved08;
#endif
    unsigned int jukeboxIndex, mainState, frame;
    unsigned int leftPhase, rightPhase, buttonPhase, selection, selected, selectFrame, animationFrame;
    unsigned int reserved38, timedOut, reserved40;
#if !defined(SHENMUE_EVENT_OVERLAY)
    unsigned int reserved44;
#endif
    void *dialogue;
#if defined(SHENMUE_EVENT_OVERLAY)
    unsigned char reserved50[12];
#else
    std::byte reserved50[16];
#endif
} JukbTaskData;
#if defined(SHENMUE_EVENT_OVERLAY)
typedef char JukbTaskSize[sizeof(JukbTaskData) == 76 ? 1 : -1];
void AreaJUKBMain(unsigned int *parameter) __attribute__((section(".text.entry")));
#else
#pragma pack(pop)
static_assert(sizeof(JukbTaskData) == 96);
static_assert(offsetof(JukbTaskData, leftPhase) == 28);
static_assert(offsetof(JukbTaskData, dialogue) == 72);
void AreaJUKBInit();
void AreaJUKBMain(std::uintptr_t parameter);
#endif
void JUKBCheckCallback(void *data);
void JUKBMainCallback(void *data);
void JUKBWaitAnswerCallback(void *data);
void JUKBWaitAnswerLoopCallback(void *data);
void JUKBUseMoneyCallback(void *data);
void JUKBSelectInitCallback(void *data);
void JUKBSelectLoopCallback(void *data);
void JUKBOpenMechanismCallback(void *data);
void JUKBChangeRecordCallback(void *data);
void JUKBCloseMechanismCallback(void *data);
void JUKBStartRecordCallback(void *data);
void JUKBStopRecordCallback(void *data);
void JUKBExitCallback(void *data);
#if !defined(SHENMUE_EVENT_OVERLAY)
extern const ScriptAreaDefinition areaJUKBScriptDefinition;
} // namespace shenmue::s2::areas

#endif
