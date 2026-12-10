#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#include "s2/areas/common/et_movesp.h"
#define MAKI_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define MAKI_SHENHUA SHEN_NAME4('S', 'I', 'N', '_')
#define MAKI_LIGHTER SHEN_NAME4('L', 'I', 'G', 'H')
#define MAKI_TASK SHEN_NAME4('m', 'a', 'k', 'M')
#define MAKI_LIGHT_TASK SHEN_NAME4('m', 'a', 'k', 'L')
typedef struct MakiRuntime {
    HLibTask *mainTask, *lightTask;
    int state;
    short heldCount, depositedCount;
    int *result;
    short phase;
    shen_name heldCharacters[16];
    EventReadCharactersWork *characters;
} MakiRuntime;
typedef struct MakiSearchTarget {
    shen_name name;
    int type;
    unsigned int flags;
    Vector3 position;
    float radius;
    short direction, angle;
} MakiSearchTarget;
typedef struct MakiFirewoodPlacement {
    int type;
    Vector3 position;
    Vector3i rotation;
    int facing;
} MakiFirewoodPlacement;
typedef struct MakiLocalBaseWork {
    int cleanup;
    shen_name character, base;
} MakiLocalBaseWork;
typedef char MakiRuntimeSize[(sizeof(MakiRuntime) == 92) ? 1 : -1];
void MakiEntry(int *result);
void RunMakiEvent(int *result);
void MakiMainCallback(void *data);
void MakiBeginWalk(void);
void MakiFindFirewood(void);
int MakiCollectFirewood(void);
int MakiPickSingleLog(shen_name name);
int MakiPickOneLog(shen_name name);
int MakiPickTwoLogs(shen_name name);
int MakiPickThreeLogs(shen_name name);
void MakiAttachLighter(int delay);
void MakiRefreshHeldLogs(void);
int MakiSelectFirewood(void);
int MakiReturnToCampfire(void);
int MakiDepositLogs(void);
int MakiDiscussEmptyHands(void);
int MakiFinishCollecting(void);
int MakiNightfall(void);
void MakiExit(void);
void MakiSetLocalBaseCallback(void *data);
void MakiQueueLocalBase(shen_name name, shen_name base, int delay);
void MakiLockPlayerForSequence(void);
void MakiRestorePlayerAfterSequence(void);
HLibTask *QueueMakiLighterLight(void);
void MakiLighterLightCallback(void *data);
void MakiCleanupLighter(void);

typedef struct MakiDateTime {
    signed char year, month, day;
    unsigned char week;
    signed char hour, minute, second;
    unsigned char retained;
    unsigned short flags;
} MakiDateTime;

#include "s2/areas/area_loop_dc.h"
#define MAKI_SMALL_LOG SHEN_NAME4('C', 'M', 'K', '0')
#define MAKI_MIDDLE_LOG SHEN_NAME4('C', 'M', 'K', '1')
#define MAKI_LARGE_LOG SHEN_NAME4('C', 'M', 'K', '2')
#define MAKI_CLING SHEN_NAME4('C', 'L', 'I', 'N')

extern MakiRuntime makiRuntime;

typedef struct MakiDialogue {
    const char *voice;
    int frames;
} MakiDialogue;
#else
#include "s2/area_event.hpp"
#include "s2/hlib.hpp"
#include "s2/event_characters.hpp"
#include "s2/search.hpp"
#include "common/math.hpp"

namespace shenmue::s2::areas {
inline constexpr shen_name MAKI_AREA{SHEN_NAME(MAKI)}, MAKI_TASK{SHEN_NAME(makM)}, MAKI_LIGHT_TASK{SHEN_NAME(makL)};
inline constexpr shen_name MAKI_RYO{SHEN_NAME(RYO_)}, MAKI_SHENHUA{SHEN_NAME(SIN_)}, MAKI_LIGHTER{SHEN_NAME(LIGH)};
inline constexpr Vector4 MAKI_LIGHT_COLOUR{.x = 1.0f, .y = 1.0f, .z = 0.5f, .w = 0.2f};
extern Vector4 makiLighterColour;
extern Vector3 makiLighterParameters, makiLighterOffset;
extern std::int32_t makiLighterPhase;
HLib::Task *QueueMakiLighterLight();
void MakiLighterLightCallback(void *);
struct MakiLocalBaseWork {
    std::int32_t cleanup;
    shen_name character, base;
};
static_assert(sizeof(MakiLocalBaseWork) == 0x0c);
struct MakiRuntime {
    HLib::Task *mainTask;
    HLib::Task *lightTask;
    std::int32_t state;
    std::int16_t heldCount, depositedCount;
    std::int32_t *result;
    std::uint16_t phase;
    std::byte reserved22[2];
    shen_name heldCharacters[16];
    std::uint32_t reserved64;
    EventReadCharactersWork *characters;
};
static_assert(sizeof(MakiRuntime) == 0x70);
static_assert(offsetof(MakiRuntime, heldCharacters) == 0x24 && offsetof(MakiRuntime, characters) == 0x68);
extern MakiRuntime makiRuntime;
extern SearchTarget makiFirewoodTargets[30];
extern std::int32_t makiSelectedFirewood, makiSavedCameraContext, makiPreviousDeposit, makiSavedRootMode, makiSavedBlendFrames;
extern Vector3 makiSavedPosition;
extern Vector3i makiSavedRotation;
void MakiMainCallback(void *);
void MakiLockPlayerForSequence();
void MakiRestorePlayerAfterSequence();
void MakiAttachLighter(std::int32_t delay);
void MakiRefreshHeldLogs();
std::int32_t MakiPickSingleLog(shen_name character);
std::int32_t MakiPickOneLog(shen_name character);
std::int32_t MakiPickTwoLogs(shen_name character);
std::int32_t MakiPickThreeLogs(shen_name character);
std::int32_t MakiDepositLogs();
std::int32_t MakiDiscussEmptyHands();
std::int32_t MakiCollectFirewood();
std::int32_t MakiReturnToCampfire();
std::int32_t MakiFinishCollecting();
std::int32_t MakiNightfall();
void MakiSetLocalBaseCallback(void *);
extern const ScriptAreaDefinition makiScriptDefinition;
} // namespace shenmue::s2::areas
#endif
