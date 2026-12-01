#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#define LOCK_PLAYER SHEN_NAME4('R', 'Y', 'O', '_')
#define LOCK_BASE SHEN_NAME4('B', 'A', 'S', 'E')
#define LOCK_HGN SHEN_NAME4('H', 'G', 'N', '_')
#define LOCK_WTB SHEN_NAME4('W', 'T', 'B', '_')
#define LOCK_SF8 SHEN_NAME4('S', 'F', '8', '_')
#define LOCK_TASK SHEN_NAME4('l', 'o', 'c', 'k')
#define LOCK_INVALID 0xffffffffU
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define LOCK_SF8_DELAY 150
#define LOCK_LINE_B001 "明剛「おい、待て！」"
#define LOCK_LINE_B002 "明剛「おい、止まれ！」"
#define LOCK_LINE_B003 "明剛「待て、おまえ！」"
#define LOCK_LINE_B004 "明剛「勝手に入るな。」"
#define LOCK_LINE_B005 "明剛「ここは立ち入り禁止だ。」"
#define LOCK_LINE_B006 "明剛「その先に行くんじゃない。」"
#define LOCK_LINE_B007 "明剛「待ちな、兄ちゃん！」"
#define LOCK_LINE_B008 "明剛「ちょっと待ちな！」"
#define LOCK_LINE_B009 "明剛「そこで止まれ！」"
#define LOCK_LINE_B010 "明剛「勝手に入られると困るんだよ。」"
#define LOCK_LINE_B011 "明剛「入るんなら金を払ってくれ。」"
#define LOCK_LINE_B012 "明剛「金を払わねえうちは＆通せねえぜ。」"
#define LOCK_LINE_C001 "ガストン「おい、待て！」"
#define LOCK_LINE_C002 "ガストン「おい、止まれ！」"
#define LOCK_LINE_C003 "ガストン「待ちな、兄ちゃん！」"
#define LOCK_LINE_C004 "ガストン「勝手に入るなよ。」"
#define LOCK_LINE_C005 "ガストン「そこから先に行くな。」"
#define LOCK_LINE_C006 "ガストン「ここは立ち入り禁止だ。」"
#define LOCK_LINE_C007 "ガストン「待ちな、兄ちゃん！」"
#define LOCK_LINE_C008 "ガストン「ちょっと待った！」"
#define LOCK_LINE_C009 "ガストン「おいおい、どこ行くんだ。」"
#define LOCK_LINE_C010 "ガストン「勝手に入られると困るんだよ。」"
#define LOCK_LINE_C011 "ガストン「入るんなら金を払いな。」"
#define LOCK_LINE_C012 "ガストン「金を払わねえうちは＆通せねえぜ。」"
#define LOCK_LINE_D001 "崋山「おい、待て！」"
#define LOCK_LINE_D002 "崋山「おい、止まれ！」"
#define LOCK_LINE_D003 "華山「待てよ、おまえ！」"
#define LOCK_LINE_D004 "華山「勝手に入るな。」"
#define LOCK_LINE_D005 "華山「その先に行くんじゃない。」"
#define LOCK_LINE_D006 "華山「ここは立ち入り禁止だ」"
#define LOCK_LINE_D007 "崋山「待ちな、兄ちゃん！」"
#define LOCK_LINE_D008 "崋山「ちょっと待った！」"
#define LOCK_LINE_D009 "華山「おいおい、ダメだぜ。」"
#define LOCK_LINE_D010 "華山「勝手に入られると困るんだよ。」"
#define LOCK_LINE_D011 "華山「入るんなら金を払ってくれ。」"
#define LOCK_LINE_D012 "華山「金を払わねえうちは＆通せねえな。」"
#else
#define LOCK_SF8_DELAY 155
#define LOCK_LINE_B001 "0363B001"
#define LOCK_LINE_B002 "0363B002"
#define LOCK_LINE_B003 "0363B003"
#define LOCK_LINE_B004 "0363B004"
#define LOCK_LINE_B005 "0363B005"
#define LOCK_LINE_B006 "0363B006"
#define LOCK_LINE_B007 "0363B007"
#define LOCK_LINE_B008 "0363B008"
#define LOCK_LINE_B009 "0363B009"
#define LOCK_LINE_B010 "0363B010"
#define LOCK_LINE_B011 "0363B011"
#define LOCK_LINE_B012 "0363B012"
#define LOCK_LINE_C001 "0363C001"
#define LOCK_LINE_C002 "0363C002"
#define LOCK_LINE_C003 "0363C003"
#define LOCK_LINE_C004 "0363C004"
#define LOCK_LINE_C005 "0363C005"
#define LOCK_LINE_C006 "0363C006"
#define LOCK_LINE_C007 "0363C007"
#define LOCK_LINE_C008 "0363C008"
#define LOCK_LINE_C009 "0363C009"
#define LOCK_LINE_C010 "0363C010"
#define LOCK_LINE_C011 "0363C011"
#define LOCK_LINE_C012 "0363C012"
#define LOCK_LINE_D001 "0363D001"
#define LOCK_LINE_D002 "0363D002"
#define LOCK_LINE_D003 "0363D003"
#define LOCK_LINE_D004 "0363D004"
#define LOCK_LINE_D005 "0363D005"
#define LOCK_LINE_D006 "0363D006"
#define LOCK_LINE_D007 "0363D007"
#define LOCK_LINE_D008 "0363D008"
#define LOCK_LINE_D009 "0363D009"
#define LOCK_LINE_D010 "0363D010"
#define LOCK_LINE_D011 "0363D011"
#define LOCK_LINE_D012 "0363D012"
#endif
typedef struct LockEventWork {
    HLibTask *task;
    short state, reserved06;
    int entry;
    EventReadCharactersWork *admission;
    shen_name opponent;
} LockEventWork;
void AreaLOCKMain(int entry);
void LOCKPrepareEvent(LockEventWork *work);
void LOCKPlaceCharacters(LockEventWork *work);
void LOCKPlacePlayer(LockEventWork *work);
void LOCKAbortCallback(void *work);
void LOCKReleaseEvent(LockEventWork *work);
void LOCKMainCallback(void *data);
float LOCKRandomNumber(float range);
void LOCKStepVector(Vector3 *out, const Vector3 *start, const Vector3 *end, float distance);
int LOCKSf8Conversation(LockEventWork *work);
int LOCKHgnConversation(LockEventWork *work);
int LOCKWtbConversation(LockEventWork *work);
#else
#include "s2/area_event.hpp"
#include "s2/event_characters.hpp"
#include "s2/area_names.hpp"
namespace shenmue::s2::areas {
inline constexpr shen_name LOCK_TASK{SHEN_NAME(lock)};
inline constexpr shen_name LOCK_PLAYER{SHEN_NAME(RYO_)};
inline constexpr shen_name LOCK_BASE{SHEN_NAME(BASE)};
inline constexpr shen_name LOCK_HGN{SHEN_NAME(HGN_)};
inline constexpr shen_name LOCK_WTB{SHEN_NAME(WTB_)};
inline constexpr shen_name LOCK_SF8{SHEN_NAME(SF8_)};
inline constexpr shen_name LOCK_INVALID{0xffffffffU};
struct LockEventWork {
    HLib::Task *task;
    std::int32_t state;
    std::int32_t entry;
    EventReadCharactersWork *admission;
    shen_name opponent;
    std::uint32_t reserved1c;
};
static_assert(sizeof(LockEventWork) == 0x20);
static_assert(offsetof(LockEventWork, admission) == 0x10);
void AreaLOCKInit();
void AreaLOCKMain(std::uintptr_t parameter);
void LOCKPrepareEvent();
void LOCKPlaceCharacters(LockEventWork *work);
void LOCKPlacePlayer(LockEventWork *work);
void LOCKReleaseEvent(LockEventWork *work);
void LOCKMainCallback(void *data);
std::int32_t LOCKHgnConversation(LockEventWork *work);
std::int32_t LOCKWtbConversation(LockEventWork *work);
std::int32_t LOCKSf8Conversation(LockEventWork *work);
extern const ScriptAreaDefinition areaLOCKScriptDefinition;
} // namespace shenmue::s2::areas
#endif
