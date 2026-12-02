#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_library_tail_dc.h"
#include "s2/event_debug_dc.h"
#include "s2/sk_event_dc.h"
#define UEDE_BASE SHEN_NAME4('B', 'A', 'S', 'E')
#define UEDE_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define UEDE_AREA SHEN_NAME4('U', 'E', 'D', 'E')
#define UEDE_TASK SHEN_NAME4('E', 'V', 'N', 'T')
typedef struct UedeWork {
    HLibTask *self;
    EventReadCharactersWork *characters;
    shen_name opponent, previousBase;
    const char *audio;
    unsigned char reserved14[8];
    int elapsed, reserved20, wager, minimumBet, maximumBet;
    short opponentDice[2], playerDice[2];
    unsigned short reserved38, state;
    unsigned int reserved3c, played, repeat, reserved48;
} UedeWork;
typedef struct UedeVoiceWork {
    HLibTask *parent;
    int delay, index, reserved0c, conversationFrames;
    unsigned int flags;
} UedeVoiceWork;
typedef struct UedeOpponentDefinition {
    shen_name opponent, previousBase;
    const char *audio;
} UedeOpponentDefinition;
extern UedeOpponentDefinition uedeOpponentDefinitions[9];
extern shen_name uedeCharacterList[4];
extern int uedeVoiceCount;
#if defined(SHENMUE_UEDE_MAIN_DATA)
static int uedeOpponentPose, uedeOpponentIndex, uedeDiceSpeaker, uedeStartingCash, uedeInfoPlayed, uedeWinStreak;
#else
extern int uedeOpponentPose, uedeOpponentIndex, uedeDiceSpeaker, uedeStartingCash, uedeInfoPlayed, uedeWinStreak;

#endif
#if defined(SHENMUE_UEDE_VOICE_LIBRARY)
static char uedeVoicePrefixes[4][16], uedeVoices[16][12];
#else
extern char uedeVoicePrefixes[4][16], uedeVoices[16][12];
#endif
void RunUede(unsigned int argument);
void UedePrepareResources(UedeWork *work);
void UedeSelectOpponent(UedeWork *work);
void UedeInitializeCharacters(void *data);
void UedeAbort(void *data);
void UedeEnd(void *data);
void UedeIntroductionCamera(void *data);
void UedeTalk(void *data);
void UedeNoMoney(void *data);
void UedeSleep(void *data);
void UedeSelectInfo(void *data);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void UedeCheckMoney(UedeWork *work);
#else
int UedeCheckMoney(UedeWork *work);
#endif
int UedeCheckTime(void);
void UedeSetVoicePrefix(int speaker, const char *prefix);
void UedeAppendVoice(int speaker, const char *suffix);
void UedePlayVoice(int speaker, const char *suffix, int delay);
void UedeQueueVoices(HLibTask *parent, int voiceDelay, unsigned int flags, int startDelay);
void UedeWaitVoices(void *data);
char *strcpy(char *destination, const char *source);
char *strcat(char *destination, const char *source);

extern const unsigned int uedeInfoMotions[2], uedeIdleMotions[2], uedeTalkMotions[2], uedeMiddleMotions[2];
void UedeStop(void *data);
void UedePlay(void *data);
void UedeInfo(void *data);
void UedeNoGame(void *data);
void UedeBet(void *data);

#include "s2/areas/area_gambling.hpp"
#define UEDE_CAMERA SHEN_NAME4('C', 'A', 'M', '_')
#define UEDE_POT SHEN_NAME4('N', 'A', 'B', 'E')
#define UEDE_TABLE SHEN_NAME4('T', 'A', 'B', 'L')
#define UEDE_REGION SHEN_NAME4('a', 'r', 'e', 'a')
#define UEDE_DICE1 SHEN_NAME4('D', 'I', 'C', '1')
#define UEDE_DICE2 SHEN_NAME4('D', 'I', 'C', '2')
extern const GamblingBoardPlacement wanChaiBS[];
extern const int areaLoopHandPoses[52][57];
#define openHandPoseCommand areaLoopHandPoses[11]
#define uedeCupHandPose areaLoopHandPoses[16]
int UedeCheckMob(void);
void UedeDiceNullsub(void);
void UedePlacementNullsub(void);
void UedeQueueMob(unsigned int id, int delay);
void UedeSetMob(void *data);

typedef struct UedeDiceWork {
    int frame, trajectory, faces[2];
} UedeDiceWork;
void UedeOpponentThrow(void *data);
void UedePlayerThrow(void *data);
void UedeQueueDice(short first, short second);
void UedeRollDice(void *data);
void UedeJudge(void *data);
void UedeWin(void *data);
void UedeDraw(void *data);
void UedeLose(void *data);
void UedeSayTotal(short total);
void UedeAwardMedal(void *data);
extern const int uedePlayedFlags[8];

extern const unsigned int uedeThrowMotions[2], uedeSmallMotions[2], uedeBigMotions[2];
#define uedeClosedHandPose areaLoopHandPoses[19]

#if defined(SHENMUE_TARGET_S2_DC_EU)
#define UEDE_CANCEL_CHOICE 34
#else
#define UEDE_CANCEL_CHOICE 154
#endif

extern const Vector3 uedeDiceOrigins[8], uedeDiceFaceAngles[12];
void *memcpy(void *destination, const void *source, unsigned int size);
#define UEDE_PART_ENTRY 1
#define UEDE_PART_RESOURCES 2
#define UEDE_PART_CLEANUP 3
#define UEDE_PART_STOP 4
#define UEDE_PART_TALK 5
#define UEDE_PART_MONEY 6
#define UEDE_PART_NO_MONEY 7
#define UEDE_PART_SLEEP 8
#define UEDE_PART_CHOICE 9
#define UEDE_PART_OPPONENT 10
#define UEDE_PART_PLAYER 11
#define UEDE_PART_DICE 12
#define UEDE_PART_RESULTS 13
#define UEDE_PART_SAY 14
#define UEDE_PART_HELPERS 15
#define UEDE_PART_MEDAL 16
#define UEDE_PART_VOICE_WAIT 17
#define UEDE_PART_VOICE_QUEUE 18
#define UEDE_PART_VOICE_PREFIX 19
#define UEDE_PART_VOICE_APPEND 20
#define UEDE_PART_VOICE_PLAY 21
#else
#include "s2/area_event.hpp"
#include "s2/event_characters.hpp"
#include "common/math.hpp"
#include <cstddef>
#include <cstdint>
namespace shenmue::s2::areas {
inline constexpr shen_name UEDE_AREA{SHEN_NAME(UEDE)}, UEDE_TASK{SHEN_NAME(EVNT)}, UEDE_RYO{SHEN_NAME(RYO_)};
inline constexpr shen_name UEDE_BASE{SHEN_NAME(BASE)}, UEDE_CAMERA{SHEN_NAME(CAM_)}, UEDE_POT{SHEN_NAME(NABE)}, UEDE_TABLE{SHEN_NAME(TABL)};
inline constexpr shen_name UEDE_MEDAL{SHEN_NAME(MEDL)}, UEDE_REGION{SHEN_NAME(area)}, UEDE_BUTTON{SHEN_NAME(BTBA)}, UEDE_INVALID{0xffffffffU};
inline constexpr shen_name UEDE_DICE[]{SHEN_NAME(DIC1), SHEN_NAME(DIC2)};
struct UedeWork {
    HLib::Task *self;
    EventReadCharactersWork *characters;
    shen_name opponent, previousBase;
    const char *audio;
    std::byte reserved20[8];
    std::int32_t elapsed, reserved2c, wager, minimumBet, maximumBet;
    std::int16_t opponentDice[2], playerDice[2];
    std::uint16_t reserved44, state;
    std::uint32_t reserved48, played, repeat, reserved54;
};
struct UedeVoiceWork {
    HLib::Task *parent;
    std::int32_t delay, index, reserved10, conversationFrames;
    std::uint32_t flags, reserved1c;
};
struct UedeDiceWork {
    std::uint32_t frame;
    std::int32_t trajectory, faces[2];
};
struct UedeVenue {
    shen_name area;
    Vector3 position;
    float angle;
    std::int32_t minimumBet, maximumBet;
};
static_assert(sizeof(UedeWork) == 0x58 && offsetof(UedeWork, opponent) == 0x10 && offsetof(UedeWork, maximumBet) == 0x38);
static_assert(offsetof(UedeWork, state) == 0x46 && offsetof(UedeWork, played) == 0x4c && offsetof(UedeWork, repeat) == 0x50);
static_assert(sizeof(UedeVoiceWork) == 0x20 && sizeof(UedeDiceWork) == 0x10 && sizeof(UedeVenue) == 0x1c);
inline constexpr UedeVenue uedeVenues[]{{.area = UEDE_INVALID, .position = {280.74f, 100.03f, 224.22f}, .angle = 90, .minimumBet = 5, .maximumBet = 20},
    {.area = SHEN_NAME(WN00), .position = {240.6f, 104.5f, 160.7f}, .angle = 180, .minimumBet = 10, .maximumBet = 100},
    {.area = SHEN_NAME(WR00), .position = {178.6f, 101.3f, 149.6f}, .angle = 0, .minimumBet = 10, .maximumBet = 50},
    {.area = SHEN_NAME(WR00), .position = {151, 100, 172.8f}, .angle = 270, .minimumBet = 20, .maximumBet = 100},
    {.area = SHEN_NAME(WS00), .position = {47, 98.2f, 145.8f}, .angle = 180, .minimumBet = 50, .maximumBet = 300},
    {.area = SHEN_NAME(WS00), .position = {52.5f, 98.2f, 140.8f}, .angle = 270, .minimumBet = 100, .maximumBet = 500},
    {.area = SHEN_NAME(Q300), .position = {229.6f, 100, 166.2f}, .angle = 10, .minimumBet = 100, .maximumBet = 500},
    {.area = SHEN_NAME(QR00), .position = {154.6f, 100, 193.8f}, .angle = 0, .minimumBet = 10, .maximumBet = 100},
    {.area = UEDE_AREA, .position = {}, .angle = 0, .minimumBet = 10, .maximumBet = 50}};
inline constexpr shen_name uedeOpponents[]{
    SHEN_NAME(AHE_), SHEN_NAME(SSA_), SHEN_NAME(SNN_), SHEN_NAME(SYY_), SHEN_NAME(EMI_), SHEN_NAME(KCH_), SHEN_NAME(KKK_), SHEN_NAME(DS2_), SHEN_NAME(KYO_)};
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_UEDE_MAIN_DATA)
#if defined(SHENMUE_EVENT_OVERLAY)
#define UEDE_CONSTANT_DATA const
#else
#define UEDE_CONSTANT_DATA inline constexpr
#endif
UEDE_CONSTANT_DATA unsigned int uedeThrowMotions[] = {4431, 4418}, uedeSmallMotions[] = {4430, 4417}, uedeInfoMotions[] = {4432, 4419};
UEDE_CONSTANT_DATA unsigned int uedeIdleMotions[] = {4433, 4420}, uedeTalkMotions[] = {4434, 4429}, uedeMiddleMotions[] = {4435, 4421}, uedeBigMotions[] = {4436, 4422};
#if defined(SHENMUE_EVENT_OVERLAY)
const char uedeAudio[] = "01020000";
#endif
UEDE_CONSTANT_DATA int uedePlayedFlags[] = {1368, 1373, 1371, 1372, 1369, 1370, 1374, 1375};
#undef UEDE_CONSTANT_DATA
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
inline std::int32_t uedeCupHandPose[19][3]{{0, 364, 56071}, {0, 2730, 910}, {0, 62442, 1818}, {0, 64990, 58801}, {0, 0, 61532}, {0, 0, 58984}, {0, 0, 1273},
    {909, 364, 52249}, {0, 64990, 60258}, {0, 0, 57527}, {0, 0, 1456}, {0, 182, 56798}, {0, 64990, 59529}, {0, 65172, 56798}, {0, 182, 1638}, {0, 64810, 60258},
    {1456, 64628, 58801}, {0, 64628, 56798}, {0, 546, 1638}};
inline std::int32_t uedeClosedHandPose[19][3]{{1999, 65354, 60806}, {1638, 180, 63171}, {546, 64719, 3365}, {0, 64810, 53705}, {0, 64810, 49335}, {0, 0, 60075},
    {0, 0, 64811}, {0, 0, 56800}, {0, 0, 47516}, {0, 65172, 56618}, {0, 0, 65354}, {0, 729, 55706}, {0, 65173, 49338}, {0, 64990, 56256}, {0, 0, 0},
    {0, 0, 56434}, {0, 1639, 49882}, {0, 182, 59349}, {64080, 65354, 64444}};
extern std::int32_t uedeOpponentIndex, uedeOpponentPose, uedeStartingCash, uedeInfoPlayed, uedeWinStreak, uedeDiceSpeaker, uedeVoiceCount;
extern char uedeVoicePrefixes[4][16], uedeVoices[16][12];
extern shen_name uedeCharacterList[4];
void InitializeUede();
void RunUede(std::uintptr_t argument);
extern const ScriptAreaDefinition uedeScriptDefinition;
void UedeInitializeCharacters(void *);
void UedePrepareResources(UedeWork &);
void UedeWaitLoading(void *);
void UedeIntroductionCamera(void *);
void UedeTalk(void *);
void UedeNoMoney(void *);
void UedeSelectInfo(void *);
void UedePlay(void *);
void UedeInfo(void *);
void UedeNoGame(void *);
void UedeBet(void *);
void UedeSleep(void *);
void UedeStop(void *);
void UedeEnd(void *);
bool UedeCheckMoney(UedeWork &);
void UedeOpponentThrow(void *);
void UedePlayerThrow(void *);
void UedeJudge(void *);
void UedeWin(void *);
void UedeDraw(void *);
void UedeLose(void *);
void UedeAwardMedal(void *);
void UedeRollDice(void *);
void UedeQueueDice(std::int16_t first, std::int16_t second);
void UedeDiceNullsub();
void UedeSetMob(void *);
void UedeSayTotal(std::int16_t total);
void UedeAppendVoice(std::int32_t speaker, const char *suffix);
void UedePlayVoice(std::int32_t speaker, const char *suffix, std::int32_t delay);
void UedeQueueVoices(HLib::Task *parent, std::uint32_t flags = 0, std::int32_t delay = 0);
void UedeWaitVoices(void *);
} // namespace shenmue::s2::areas
#endif
