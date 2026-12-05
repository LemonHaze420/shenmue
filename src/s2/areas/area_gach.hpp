#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_debug_dc.h"
#define GACH_PART_MAIN 1
#define GACH_PART_ANIMATION 2
#define GACH_PART_VIEW 3
#define GACH_PART_RETURN 4
#define GACH_PART_PRIZES 5
#define GACH_PART_RESPONSES 6
#define GACH_PART_SUPPORT 7
#define GACH_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define GACH_SHELL SHEN_NAME4('C', 'U', 'C', 'L')
typedef struct GachHandRecord {
    float scale;
    Vector3 position;
    Vector3i rotation;
    int pose[33];
} GachHandRecord;

extern int coinTurnFrames, secondTurnFrames, capsuleFallFrames, shellFallFrames, colourFallFrames, rightHandFrames, leftHandFrames;
extern float shellFallStep, colourFallStep, fadeInFrames, fadeOutFrames;
extern unsigned int gachTurnHandPose[57];

void *memset(void *destination, int value, unsigned int count);
void GachFirstTurnCallback(void *data);
void GachSecondTurnCallback(void *data);
void GachCapsuleFallCallback(void *data);
void GachShellFallCallback(void *data);
void GachColourFallCallback(void *data);
void GachRightHandCallback(void *data);
void GachBothHandsCallback(void *data);
void GachFadeInCallback(void *data);
void GachFadeOutCallback(void *data);
void InitGach(void);
extern shen_name gachCapsules[4], gachColours[4];

typedef struct GachTaskWork {
    HLibTask *task;
    shen_name character, machine;
    unsigned char set, capsule;
    unsigned short state, rarity, selection;
    unsigned int previousItem, status;
    void *voice;
    int sway[3], reserved2c, handTurn;
    short savedFov, targetFov, currentFov, reserved3a;
    Vector3 viewOffset;
    unsigned int viewFrames, returnFrames;
    unsigned char secret, debugView;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    unsigned char displayCategory;
    unsigned char retainedTail[5];
#else
    unsigned char retainedTail[6];
#endif
} GachTaskWork;
void BeginExit(GachTaskWork *work);
void Speak(GachTaskWork *work, unsigned char mode);
const char *MachineArchive(GachTaskWork *work);
void GachExitCallback(void *data);

void UpdateGachHandSway(GachTaskWork *work);

typedef struct GachEnqueueParams {
    shen_name machine;
    unsigned char set;
} GachEnqueueParams;
void QueueGach(const GachEnqueueParams *request);
void GachMainCallback(void *data);
void GachAbort(void *data);

typedef struct GachCatalogEntry {
    shen_name object;
    unsigned int item;
    const char *archive;
} GachCatalogEntry;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef unsigned char GachPrizeIndexType;
extern const GachPrizeIndexType **gachSets[9];
extern GachCatalogEntry gachCatalog[205];
#else
typedef unsigned short GachPrizeIndexType;
extern const GachPrizeIndexType **gachSets[13];
extern GachCatalogEntry gachCatalog[279];
#endif
extern float prizeRandom, prizeRarityCounts[6];
void SelectGachPrize(GachTaskWork *work);

extern int gachPrizeHandPose[57];
void LoadGachPrizeHand(GachTaskWork *work);
void *memcpy(void *destination, const void *source, unsigned int count);
char *strcat(char *destination, const char *source);

void SpeakPrize(GachTaskWork *work);

static inline GachPrizeIndexType GachPrizeIndex(const GachTaskWork *work) {
    return gachSets[work->set][work->rarity][work->selection];
}

void GachHandReturnCallback(void *data);

void GachItemViewCallback(void *data);

#define GACH_BASE SHEN_NAME4('G', 'D', 'U', 'M')
#define GACH_HAND SHEN_NAME4('T', 'E', '_', 'R')
#define GACH_TARGET SHEN_NAME4('G', 'D', 'M', '1')
#define GACH_HAND_BASE SHEN_NAME4('G', 'D', 'M', '2')
#define GACH_CAMERA SHEN_NAME4('G', 'D', 'M', '3')
#define GACH_COIN SHEN_NAME4('G', 'C', 'I', 'N')
extern int gachInitialHandPose[57], gachCoinHandPose[57], gachOpenShellPose[57];

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
extern char gachMachineArchives[5][9];
void GachQueueMessage(const char *text);
void GachMessageWaitCallback(void *data);
#else
extern char gachMachineArchives[10][9];
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
enum { GACH_BUY_CHOICE = 40, GACH_EXIT_CHOICE = 41 };
#else
enum { GACH_BUY_CHOICE = 74, GACH_EXIT_CHOICE = 34 };
#endif
#else
#include "s2/area_event.hpp"
#include "s2/hlib.hpp"
#include "s2/conversation.hpp"
#include "common/math.hpp"
#include <cstddef>
#include <cstdint>
namespace shenmue::s2 {
inline constexpr shen_name GACH_TASK{SHEN_NAME(EVNT)}, GACH_RYO{SHEN_NAME(RYO_)}, GACH_HAND{SHEN_NAME(TE_R)};
inline constexpr shen_name GACH_MACHINE{SHEN_NAME(GACH)}, GACH_BASE{SHEN_NAME(GDUM)}, GACH_TARGET{SHEN_NAME(GDM1)};
inline constexpr shen_name GACH_HAND_BASE{SHEN_NAME(GDM2)}, GACH_CAMERA{SHEN_NAME(GDM3)}, GACH_COIN{SHEN_NAME(GCIN)};
inline constexpr shen_name GACH_SHELL{SHEN_NAME(CUCL)}, GACH_EXIT_ROUTE{SHEN_NAME(AKTM) | 0x12000002U};
inline constexpr shen_name GACH_VIEW_BUTTON{SHEN_NAME(BTEV)};
#pragma pack(push, 1)
struct GachEnqueueParams {
    shen_name machine;
    std::uint8_t set;
};
#pragma pack(pop)
struct GachTaskWork {
    HLib::Task *task;
    shen_name character, machine;
    std::uint8_t set, capsule;
    std::uint16_t state, rarity, selection;
    std::uint32_t previousItem, status;
    ConversationBuffer *voice;
    std::int32_t sway[3], reserved34, handTurn;
    std::uint16_t savedFov, targetFov, currentFov, reserved42;
    Vector3 viewOffset;
    std::uint32_t viewFrames, returnFrames;
    std::uint8_t secret, debugView;
    std::byte reserved5a[6];
};
struct GachHandRecord {
    float scale;
    Vector3 position;
    Vector3i rotation;
    std::int32_t pose[33];
};
struct GachCatalogEntry {
    shen_name object;
    std::uint32_t item;
    const char *archive;
};
struct GachSetInfo {
    const std::uint16_t *tiers[5];
};
static_assert(sizeof(GachEnqueueParams) == 5 && offsetof(GachEnqueueParams, set) == 4);
static_assert(sizeof(GachTaskWork) == 0x60 && offsetof(GachTaskWork, state) == 0x12);
static_assert(offsetof(GachTaskWork, voice) == 0x20 && offsetof(GachTaskWork, viewOffset) == 0x44);
static_assert(offsetof(GachTaskWork, viewFrames) == 0x50 && offsetof(GachTaskWork, secret) == 0x58);
static_assert(sizeof(GachHandRecord) == 0xa0 && offsetof(GachHandRecord, pose) == 0x1c);
static_assert(sizeof(GachCatalogEntry) == 0x10 && offsetof(GachCatalogEntry, archive) == 8);
static_assert(sizeof(GachSetInfo) == 0x28);
void InitGach();
void QueueGach(std::uintptr_t parameters);
void GachMainCallback(void *);
void GachItemViewCallback(void *);
void GachHandReturnCallback(void *);
void GachExitCallback(void *);
void SelectGachPrize(GachTaskWork *);
void LoadGachPrizeHand(GachTaskWork *);
void GachLocalDebugNullsub();
extern const ScriptAreaDefinition gachScriptDefinition;
} // namespace shenmue::s2
#endif
