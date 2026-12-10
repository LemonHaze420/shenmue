#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#include "s2/areas/common/et_abort.h"
#else
#include "s2/event_debug_dc.h"
#endif
#include "s2/sk_event_dc.h"
#include "s2/areas/area_gambling.hpp"
#define BGSM_AREA SHEN_NAME4('B', 'G', 'S', 'M')
#define BGSM_TASK SHEN_NAME4('E', 'V', 'N', 'T')
#define BGSM_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define BGSM_BASE SHEN_NAME4('B', 'A', 'S', 'E')
#define BGSM_HAND SHEN_NAME4('H', 'A', 'N', 'D')
#define BGSM_HAND_BASE SHEN_NAME4('H', 'D', 'U', 'M')
#define BGSM_CAMERA_BASE SHEN_NAME4('H', 'D', 'M', 'C')
#define BGSM_CASH SHEN_NAME4('K', 'A', 'N', 'E')
#define BGSM_POT SHEN_NAME4('T', 'U', 'B', 'O')
#define BGSM_REGION SHEN_NAME4('a', 'r', 'e', 'a')
typedef struct BgsmWork {
    HLibTask *self, *selection;
    EventReadCharactersWork *characters;
    shen_name opponent;
    unsigned int reserved10;
    int elapsed;
    unsigned short state, reserved1a;
    int maximumBet, minimumBet, board, wager;
    unsigned int combinations, result;
    short choice;
    unsigned short table;
    unsigned char dice[3];
    signed char chosenFace, pairFace;
    unsigned char reserved3d[3];
    unsigned int reserved40, standalone;
    char music[20], soundBank[20];
    int soundProgram;
} BgsmWork;
typedef struct BgsmVoiceWork {
    HLibTask *parent;
    int delay, index, reserved0c, conversationFrames;
    unsigned int flags;
} BgsmVoiceWork;
typedef char BgsmWorkSize[(sizeof(BgsmWork) == 116) ? 1 : -1];
extern shen_name bgsmCharacters[3];
extern const shen_name bgsmOpponents[7], bgsmSpots[10];

extern unsigned int bgsmCombinations[7];
char *strcpy(char *destination, const char *source);
char *strcat(char *destination, const char *source);
void AreaBGSMMain(unsigned int argument);
void BgsmBegin(void *data);
void BgsmInitialize(void *data);
void BgsmCreateBoard(void *data);
void BgsmFinishPlacement(BgsmWork *work);
void BgsmPlaceCharacters(void *data);
void BgsmDebugCleanup(void *data);
void BgsmEnd(void *data);
void BgsmCleanupUnused(void);
int BgsmCheckStop(void);
void BgsmStop(void *data);
void BgsmCleanupCameraRecords(void);
void BgsmTalk(void *data);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void BgsmCheckMoney(BgsmWork *work);
#else
int BgsmCheckMoney(BgsmWork *work);
#endif
int BgsmCheckTime(void);
void BgsmNoMoney(void *data);
void BgsmSleep(void *data);
void BgsmInfoSelect(void *data);
void BgsmPlay(void *data);
void BgsmNoGame(void *data);
void BgsmInfo(void *data);
void BgsmBet(void *data);
void BgsmSelectSet(void *data);
void BgsmSelectBet(void *data);
void BgsmFallMoney(void *data);
int BgsmEaseShort(int from, int to, float amount);
void BgsmSelectMove(void *data);
void BgsmShakePot(void *data);
void BgsmSayDice(void *data);
void BgsmJudgeCombination(void *data);
void BgsmSayCombination(void *data);
void BgsmJudge(void *data);
void BgsmTriple(void *data);
void BgsmSpecificTriple(void *data);
void BgsmSequence(void *data);
void BgsmMiddle(void *data);
void BgsmSpecificPair(void *data);
void BgsmNormalWin(void *data);
void BgsmWin(void *data);
void BgsmLose(void *data);
void BgsmWaitVoice(void *data);
void BgsmQueueVoices(HLibTask *parent, int delay, unsigned int flags, int startDelay);
void BgsmSetVoicePrefix(int speaker, const char *prefix);
void BgsmAppendVoice(int speaker, const char *suffix);
void BgsmPlayVoice(int speaker, const char *suffix, int delay);

extern const unsigned int bgsmIdleMotions[3], bgsmTalkMotions[3], bgsmHappyMotions[3], bgsmLoseMotions[3];

extern const int bgsmPlayedFlags[7];

typedef struct BgsmVector4 {
    float x, y, z, w;
} BgsmVector4;
extern const GamblingTablePlacement aberdeenBS[];
extern const int areaLoopHandPoses[52][57];
#define bgsmOpenHand areaLoopHandPoses[11]

#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
typedef struct BgsmSelectionWork {
    int reserved00, requested, board;
    unsigned short index, state;
} BgsmSelectionWork;
#else
typedef struct BgsmSelectionWork {
    int reserved00, requested;
    unsigned short index, state;
} BgsmSelectionWork;
#endif
typedef struct BgsmChoice {
    signed char up, down, left, right, combination, face;
} BgsmChoice;
extern BgsmChoice bgsmChoices0[4], bgsmChoices1[9], bgsmChoices2[9], bgsmChoices3[9], bgsmChoices4[9], bgsmChoices5[4], bgsmChoices6[4];
extern const int bgsmBetHand[57], bgsmReleaseHand[57], bgsmPotHand[57];
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
extern char *bgsmChoiceDescriptions[8];
#endif
#if defined(SHENMUE_TARGET_S2_DC_EU)
unsigned int strlen(const char *text);
#endif

#else
#include "s2/area_event.hpp"
#include "s2/event_characters.hpp"
#include "s2/hlib.hpp"
#include "common/math.hpp"
#include <cstddef>
#include <cstdint>
namespace shenmue::s2::areas {
inline constexpr shen_name BGSM_AREA{SHEN_NAME(BGSM)}, BGSM_TASK{SHEN_NAME(EVNT)}, BGSM_MONEY_TASK{SHEN_NAME(mony)};
inline constexpr shen_name BGSM_RYO{SHEN_NAME(RYO_)}, BGSM_BASE{SHEN_NAME(BASE)}, BGSM_HAND{SHEN_NAME(HAND)}, BGSM_POT{SHEN_NAME(TUBO)};
inline constexpr shen_name BGSM_CASH{SHEN_NAME(KANE)}, BGSM_HAND_BASE{SHEN_NAME(HDUM)}, BGSM_CAMERA_BASE{SHEN_NAME(HDMC)};
inline constexpr shen_name BGSM_REGION{SHEN_NAME(area)}, BGSM_INVALID{0xffffffffU}, BGSM_BATTLE_INPUT{SHEN_NAME(BTBA)};
inline constexpr shen_name BGSM_DICE[]{SHEN_NAME(DIC1), SHEN_NAME(DIC2), SHEN_NAME(DIC3)};
inline constexpr shen_name BGSM_SPOTS[]{
    SHEN_NAME(DUM0), SHEN_NAME(DUM1), SHEN_NAME(DUM2), SHEN_NAME(DUM3), SHEN_NAME(DUM4), SHEN_NAME(DUM5), SHEN_NAME(DUM6), SHEN_NAME(DUM7), SHEN_NAME(DUM8)};
inline constexpr shen_name BGSM_OPPONENTS[]{
    SHEN_NAME(MIK_), SHEN_NAME(TLB_), SHEN_NAME(UGN_), SHEN_NAME(DS1_), SHEN_NAME(CAK_), SHEN_NAME(KYO_), SHEN_NAME(DYU_)};
struct BgsmWork {
    HLib::Task *self;
    HLib::Task *selection;
    EventReadCharactersWork *characters;
    shen_name opponent;
    std::uint32_t reserved1c;
    std::int32_t elapsed;
    std::uint16_t state, reserved26;
    std::int32_t maximumBet, minimumBet, board, wager;
    std::uint32_t combinations, result;
    std::int16_t choice;
    std::uint16_t table;
    std::uint8_t dice[3];
    std::int8_t chosenFace, pairFace;
    std::byte reserved49[3];
    std::uint32_t reserved4c, standalone;
    char music[20], soundBank[20];
    std::byte reserved7c[4];
    std::uint64_t soundProgram;
};
static_assert(sizeof(BgsmWork) == 0x88 && offsetof(BgsmWork, elapsed) == 0x20 && offsetof(BgsmWork, state) == 0x24);
static_assert(offsetof(BgsmWork, maximumBet) == 0x28 && offsetof(BgsmWork, wager) == 0x34 && offsetof(BgsmWork, dice) == 0x44);
static_assert(offsetof(BgsmWork, music) == 0x54 && offsetof(BgsmWork, soundProgram) == 0x80);
struct BgsmSelectionWork {
    std::uint64_t reserved00;
    std::int32_t requested, board;
    std::int16_t index, state;
    std::uint32_t reserved14;
};
static_assert(sizeof(BgsmSelectionWork) == 0x18 && offsetof(BgsmSelectionWork, index) == 0x10);
struct BgsmVoiceWork {
    HLib::Task *parent;
    std::int32_t delay, index, reserved10, conversationFrames;
    std::uint32_t flags, reserved1c;
};
static_assert(sizeof(BgsmVoiceWork) == 0x20 && offsetof(BgsmVoiceWork, flags) == 0x18);
struct BgsmChoice {
    std::int8_t up, down, left, right, combination, face;
};
static_assert(sizeof(BgsmChoice) == 6);
inline constexpr BgsmChoice BGSM_CHOICES[7][9]{{{2, -1, 1, 3, 2, -1}, {-1, -1, -1, 2, 4, -1}, {-1, 0, 1, 3, 0, -1}, {-1, -1, 2, -1, 3, -1}},
    {{2, -1, 5, 6, 1, 3}, {-1, 4, -1, 2, 4, -1}, {-1, 0, 1, 3, 2, -1}, {-1, 7, 2, -1, 3, -1}, {1, -1, -1, 5, 1, 1}, {1, -1, 4, 0, 1, 2}, {2, -1, 0, 7, 1, 4},
        {3, -1, 6, 8, 1, 5}, {3, -1, 7, -1, 1, 6}},
    {{2, -1, 5, 6, 1, 3}, {-1, 4, -1, 2, 4, -1}, {-1, 0, 1, 3, 0, -1}, {-1, 7, 2, -1, 3, -1}, {1, -1, -1, 5, 1, 1}, {1, -1, 4, 0, 1, 2}, {2, -1, 0, 7, 1, 4},
        {3, -1, 6, 8, 1, 5}, {3, -1, 7, -1, 1, 6}},
    {{2, -1, 5, 6, 0, 3}, {-1, 4, -1, 2, 4, -1}, {-1, 0, 1, 3, 0, -1}, {-1, 7, 2, -1, 3, -1}, {1, -1, -1, 5, 0, 1}, {1, -1, 4, 0, 0, 2}, {2, -1, 0, 7, 0, 4},
        {3, -1, 6, 8, 0, 5}, {3, -1, 7, -1, 0, 6}},
    {{2, -1, 5, 6, 0, 3}, {-1, 4, -1, 2, 4, -1}, {-1, 0, 1, 3, 2, -1}, {-1, 7, 2, -1, 3, -1}, {1, -1, -1, 5, 0, 1}, {1, -1, 4, 0, 0, 2}, {2, -1, 0, 7, 0, 4},
        {3, -1, 6, 8, 0, 5}, {3, -1, 7, -1, 0, 6}},
    {{2, -1, 1, 3, 5, -1}, {-1, -1, -1, 2, 4, -1}, {-1, 0, 1, 3, 2, -1}, {-1, -1, 2, -1, 3, -1}},
    {{2, -1, 1, 3, 5, -1}, {-1, -1, -1, 2, 4, -1}, {-1, 0, 1, 3, 0, -1}, {-1, -1, 2, -1, 3, -1}}};
inline constexpr std::int32_t BGSM_SPOT_COUNTS[]{4, 9, 9, 9, 9, 4, 4};
inline constexpr std::uint32_t BGSM_COMBINATIONS[]{5, 6, 3, 1, 5, 36, 33};
inline constexpr std::int32_t BGSM_PLAYED_FLAGS[]{1365, 1366, 1367, 1379, 1380, 1377, 1378};
inline constexpr std::uint32_t BGSM_IDLE_MOTIONS[]{4495, 4491, 4488}, BGSM_HAPPY_MOTIONS[]{4496, 4492, 4489};
inline constexpr std::uint32_t BGSM_LOSE_MOTIONS[]{4494, 4499, 4498}, BGSM_TALK_MOTIONS[]{4497, 4493, 4490};
inline constexpr const char *BGSM_LABELS[]{"UIBOSWAISI", " ", "UIBOSCHOW0", "UIBOSSMALL", "UIBOSBIG00",
    "UIBOSZHENZ"}; // @text UIBOSWAISI EN: "Wai Sik" | JA: "刻子" ; UIBOSCHOW0 EN: "Chow" | JA: "順子" ; UIBOSSMALL EN: "Small" | JA: "小" ; UIBOSBIG00 EN: "Big" | JA: "大" ; UIBOSZHENZ EN: "Zhen Zhong" | JA: "真中"
inline constexpr const char *BGSM_NUMBER_LABELS[]{nullptr, "UIBOSNUM01", "UIBOSNUM02", "UIBOSNUM03", "UIBOSNUM04", "UIBOSNUM05",
    "UIBOSNUM06"}; // @text UIBOSNUM01 EN: "1" | JA: " " ; UIBOSNUM02 EN: "2" | JA: " " ; UIBOSNUM03 EN: "3" | JA: " " ; UIBOSNUM04 EN: "4" | JA: " " ; UIBOSNUM05 EN: "5" | JA: " " ; UIBOSNUM06 EN: "6" | JA: " "
inline constexpr Vector4 BGSM_FOUR_SPOTS[]{{-.03f, .8f, -.25f, 0}, {.29f, .8f, -.08f, 22.5f}, {-.03f, .8f, 0, 0}, {-.35f, .8f, -.08f, 337.5f}};
inline constexpr Vector4 BGSM_NINE_SPOTS[]{{.04f, .8f, -.26f, 0}, {.3f, .8f, .05f, 45}, {-.03f, .8f, .05f, 0}, {-.36f, .8f, .05f, 337.5f},
    {.3f, .8f, -.26f, 45}, {.16f, .8f, -.26f, 22.5f}, {-.11f, .8f, -.26f, 0}, {-.25f, .8f, -.26f, 337.5f}, {-.4f, .8f, -.26f, 315}};
extern std::int32_t bgsmOpponentIndex, bgsmStartingCash, bgsmOpponentPose, bgsmVoiceCount;
extern char bgsmVoices[16][12], bgsmVoicePrefixes[4][16], bgsmMessage[52];
void AreaBGSMInit();
void AreaBGSMMain(std::uintptr_t argument);
extern const ScriptAreaDefinition bgsmScriptDefinition;
void BgsmBegin(void *);
void BgsmInitialize(void *);
void BgsmWaitLoading(void *);
void BgsmCreateBoard(BgsmWork &);
void BgsmPlaceCharacters(BgsmWork &);
void BgsmEnd(void *);
void BgsmStop(void *);
void BgsmTalk(void *);
bool BgsmCheckMoney(BgsmWork &);
void BgsmNoMoney(void *);
void BgsmSleep(void *);
void BgsmInfoSelect(void *);
void BgsmPlay(void *);
void BgsmNoGame(void *);
void BgsmInfo(void *);
void BgsmBet(void *);
void BgsmSelectSet(void *);
void BgsmSelectBet(void *);
void BgsmFallMoney(void *);
void BgsmSelectMove(void *);
void BgsmShakePot(void *);
void BgsmSayDice(void *);
void BgsmJudgeCombination(void *);
void BgsmSayCombination(void *);
void BgsmJudge(void *);
void BgsmTriple(void *);
void BgsmSpecificTriple(void *);
void BgsmSequence(void *);
void BgsmMiddle(void *);
void BgsmSpecificPair(void *);
void BgsmNormalWin(void *);
void BgsmWin(void *);
void BgsmLose(void *);
void BgsmWaitVoice(void *);
void BgsmQueueVoices(HLib::Task *parent, std::uint32_t flags = 0);
void BgsmAppendVoice(std::int32_t speaker, const char *suffix);
void BgsmPlayVoice(std::int32_t speaker, const char *suffix);
void BgsmCamera(std::int32_t camera, shen_name base = BGSM_BASE);
void BgsmMotion(shen_name character, std::uint32_t motion, std::uint32_t flags = 0x50000000U, float speed = 1);
void BgsmPosition(shen_name character, shen_name base, const Vector3 &position);
void BgsmAngle(shen_name character, shen_name base, float degrees);
void BgsmRawAngle(shen_name character, shen_name base, const Vector3i &rotation);
void BgsmHand(shen_name character, std::int32_t *pose, std::uint32_t frames);
extern std::int32_t bgsmOpenHand[57], bgsmBetHand[57], bgsmReleaseHand[57], bgsmPotHand[57];
} // namespace shenmue::s2::areas

#endif
