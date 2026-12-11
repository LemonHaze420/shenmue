#pragma once
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#include "s2/events/event_dc.h"
#include "s2/event_debug_dc.h"
#include "s2/event_library_tail_dc.h"
#include "s2/event_queued_dc.h"
#include "s2/sk_event_dc.h"
#include "s2/areas/common/et_movesp.h"
#define YCPA_TASK SHEN_NAME4('E', 'V', 'N', 'T')
#define YCPA_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define YCPA_REN SHEN_NAME4('R', 'E', 'N', '_')
#define YCPA_YUA SHEN_NAME4('Y', 'U', 'A', '_')
#define YCPA_BASE SHEN_NAME4('B', 'A', 'S', 'E')
#include "s2/areas/ycpa_queued.hpp"
#define YCPA_INVALID 0xffffffffU
typedef HLibTask *YcpaTaskPointer;
typedef EventReadCharactersWork *YcpaCharacterWorkPointer;
typedef int YcpaWord;
typedef unsigned int YcpaUnsignedWord;
typedef unsigned short YcpaState;
typedef struct YcpaWork YcpaWork;
#else
#include "s2/area_event.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_gameplay_queued.hpp"
#include "s2/step_event.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace shenmue::s2::areas {
inline constexpr shen_name YCPA_AREA{SHEN_NAME(YCPA)}, YCPA_TASK{SHEN_NAME(EVNT)};
inline constexpr shen_name YCPA_RYO{SHEN_NAME(RYO_)}, YCPA_REN{SHEN_NAME(REN_)}, YCPA_YUA{SHEN_NAME(YUA_)};
inline constexpr shen_name YCPA_BASE{SHEN_NAME(BASE)}, YCPA_RYOB{SHEN_NAME(RYOB)}, YCPA_RENB{SHEN_NAME(RENB)};
inline constexpr shen_name YCPA_YUAB{SHEN_NAME(YUAB)}, YCPA_RYOD{SHEN_NAME(RYOD)}, YCPA_INVALID{0xffffffffU};
inline constexpr shen_name YCPA_AM1{SHEN_NAME(AM1_)};
inline constexpr shen_name YCPA_BA6{SHEN_NAME(BA6_)};
inline constexpr shen_name YCPA_CUP{SHEN_NAME(CUP_)};
inline constexpr shen_name YCPA_OB4{SHEN_NAME(OB4_)};
inline constexpr shen_name YCPA_R594{SHEN_NAME(R594)};
inline constexpr shen_name YCPA_RYW{SHEN_NAME(RYW_)};
inline constexpr shen_name YCPA_TB3{SHEN_NAME(TB3_)};
inline constexpr shen_name YCPA_TRSV{SHEN_NAME(TRSV)};
inline constexpr std::uint32_t YCPA_MOTION_NO_BLEND = 0x40000000U, YCPA_MOTION_MIRRORED = 0x20000000U;
inline constexpr std::uint32_t YCPA_POINT_SINGLE_UPDATE = 0x20000000U, YCPA_POINT_STOP = 0x10000000U;
inline constexpr std::uint32_t YCPA_ATTACH_OBJECT = 0, YCPA_DETACH_OBJECT = 1;
inline constexpr std::int32_t YCPA_VOICE_FORCE_PLAYBACK = 1;

using YcpaTaskPointer = HLib::Task *;
using YcpaCharacterWorkPointer = EventReadCharactersWork *;
using YcpaWord = std::int32_t;
using YcpaUnsignedWord = std::uint32_t;
using YcpaState = std::uint16_t;
#endif
struct YcpaWork {
    YcpaTaskPointer task;
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    YcpaState state, retained06;
#else
    YcpaState state, reserved0a;
#endif
    YcpaWord qteElapsed;
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    YcpaWord countdown;
#else
    YcpaUnsignedWord reserved10;
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    YcpaState finished, retained12;
#else
    YcpaState finished, reserved16;
#endif
    YcpaWord qteSucceeded;
#if !(defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))
    YcpaUnsignedWord reserved1c;
#endif
    YcpaCharacterWorkPointer characters;
#if !(defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))
    YcpaWord countdown;
    YcpaUnsignedWord reserved2c;
#endif
};
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char YcpaWorkSize[sizeof(YcpaWork)==0x1c?1:-1];
#if !defined(YCPA_MAIN_OWNER)
extern int ycpaEvent,ycpaSavedEvent;
#endif
extern int ycpaPhase;
extern const shen_name *ycpaCharacters;
void RunYcpa(int entry);
void YcpaWaitStartupCallback(void *unused);
void YcpaQueueMain(void *unused);
void YcpaRootCallback(void *data);
void YcpaEndChaseCallback(void *data);
void YcpaPrepareAdvice(void);
void *memset(void *memory,int value,unsigned int bytes);

int YcpaSetup(YcpaWork *work);
int YcpaFinish(YcpaWork *work);
int YcpaDispatch(YcpaWork *work);
int YcpaElevatorDeparture(void);
int YcpaStreetCorner(YcpaWork *work);
int YcpaMarketConversation(void);
int YcpaLaneConversation(void);
int YcpaDoorInterruption(void);
int YcpaQueueReturn(void);
void YcpaAuthPursuitCallback(void *unused);
int YcpaQueuePursuit(YcpaWork *work);
int YcpaElevatorArrival(void);
int YcpaDiscovery(void);
int YcpaDiscoveryAgain(void);
int YcpaBriefConversation(int event);
int YcpaRestartReturn(void);
#if defined(YCPA_GAMEJAM_SUB)
void YcpaDepartureFailed(void *data);
int YcpaDepartureSuccess(YcpaWork *work);
int YcpaDepartureRetry(YcpaWork *work);
#endif

void YcpaAdviceCallback(void *unused);
void YcpaEndAdviceCallback(void *unused);
int YcpaPlaceDiscoveryLeft(void);
int YcpaPlaceDiscoveryRight(void);
int YcpaDiscoverySightLinesClear(void);
void YcpaSetCharacterMidpoint(shen_name first,shen_name second);
#define YCPA_BA6 SHEN_NAME4('B','A','6','_')
#define YCPA_RYOB SHEN_NAME4('R','Y','O','B')
#define YCPA_YUAB SHEN_NAME4('Y','U','A','B')
#define YCPA_RENB SHEN_NAME4('R','E','N','B')
#define YCPA_R598 SHEN_NAME4('R','5','9','8')

#define YCPA_AM1 SHEN_NAME4('A','M','1','_')
#define YCPA_CUP SHEN_NAME4('C','U','P','_')

#define YCPA_OB4 SHEN_NAME4('O','B','4','_')

#define YCPA_TB3 SHEN_NAME4('T','B','3','_')

#define YCPA_RYW SHEN_NAME4('R','Y','W','_')

#define YCPA_R594 SHEN_NAME4('R','5','9','4')
struct DateTime {
 signed char year,month,day;
 unsigned char week;
 signed char hour,minute,second;
 unsigned char retained;
 unsigned short flags;
};
typedef char YcpaDateTimeSize[sizeof(DateTime)==10?1:-1];
#define YCPA_TRSV SHEN_NAME4('T','R','S','V')
#else

static_assert(offsetof(YcpaWork, qteElapsed) == 0x0c && offsetof(YcpaWork, qteSucceeded) == 0x18);
static_assert(sizeof(YcpaWork) == 0x30 && offsetof(YcpaWork, finished) == 0x14);
extern std::int32_t ycpaEvent, ycpaSavedEvent, ycpaPhase, ycpaPursuitSucceeded;
extern const shen_name *ycpaCharacters;
extern const ScriptAreaDefinition ycpaScriptDefinition;
void *YcpaQueueRecord(HLib::TaskCallback callback, std::uint32_t size);
void YcpaCamera(std::int32_t camera, shen_name eye, shen_name target, std::uint8_t context, float angle, std::int32_t delay);
void YcpaFilm(std::int32_t frames, std::int32_t startAlpha, std::int32_t startRed, std::int32_t startGreen, std::int32_t startBlue, std::int32_t targetAlpha,
    std::int32_t targetRed, std::int32_t targetGreen, std::int32_t targetBlue, std::int32_t delay);
std::int32_t YcpaElevatorDeparture();
std::int32_t YcpaStreetCorner(YcpaWork &work);
std::int32_t YcpaMarketConversation();
std::int32_t YcpaLaneConversation();
std::int32_t YcpaDoorInterruption();
std::int32_t YcpaElevatorArrival();
std::int32_t YcpaDiscovery();
std::int32_t YcpaDiscoveryAgain();
std::int32_t YcpaBriefConversation();
std::int32_t YcpaStreetQteSuccess();
void YcpaPrepareAdvice();
void YcpaAdviceCallback(void *data);
void YcpaEndAdviceCallback(void *data);
void YcpaChangeAreaAfterAdvice(void *data);
void YcpaStopChaseCallback(void *data);
void YcpaEndChaseCallback(void *data);
void YcpaAuthPursuitCallback(void *data);
void YcpaQueuePursuit(YcpaWork &work);
void YcpaQueueReturn();
void YcpaSetCharacterMidpoint(shen_name first, shen_name second);
bool YcpaSelectDiscoveryPlacement(bool followUp);
void YcpaPlaceDiscoveryActors(bool reverse);
bool YcpaDiscoverySightLinesClear();
} // namespace shenmue::s2::areas
#endif
