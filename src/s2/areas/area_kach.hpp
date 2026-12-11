#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
typedef struct KachMotionState {
    Vector3 position, velocity;
    float remainingTime;
} KachMotionState;
typedef struct KachCone {
    float slope, height;
} KachCone;
typedef struct KachDisk {
    float radius, x, z;
} KachDisk;
void KachEvaluateMotion(const KachMotionState *state, float time, Vector3 *position);
void KachConeNormal(const KachCone *cone, const Vector3 *position, Vector3 *normal);
void KachDiskNormal(const KachDisk *disk, const Vector3 *position, Vector3 *normal);
void KachReflectVelocity(const Vector3 *normal, const Vector3 *velocity, float rebound, Vector3 *reflected);
void KachProjectCone(Vector3 *position, const KachCone *cone);
float KachImpactRoot(float a, float b, float c);
int KachIsOutsideDisk(const KachDisk *disk, const Vector3 *position);
void KachPushOutDisk(KachMotionState *state, const KachCone *cone, const KachDisk *disk);
void KachProjectSurface(KachMotionState *state, const KachCone *cones, const KachDisk *disks);
float KachConeImpact(const KachMotionState *state, const KachCone *cone);
float KachDiskImpact(const KachMotionState *state, const KachDisk *disk);
void KachApplyGravity(KachMotionState *state, float time);
int KachAdvanceCollision(KachMotionState *state, int *strength, const KachCone *cones, const KachDisk *disks);
float KachHeightAboveCone(const Vector3 *position, const KachCone *cone);

unsigned int UpdateKachBall(Vector3 *position, Vector3 *velocity, const Vector3 *origin, int angle);
#include "s2/events/event_dc.h"
#include "s2/event_debug_dc.h"
#include "s2/event_queued_dc.h"
#include "s2/sk_event_dc.h"
#include "s2/areas/area_gambling.hpp"

typedef struct KachNativeRuntime {
    shen_name dealer;
    int timer, retained08;
    int state;
    int retained10;
    int boardIndex;
    int bet;
    unsigned int result;
    int selection;
    unsigned int soundFlags;
    int maximumBet, minimumBet;
    Vector3 ballPosition, ballVelocity, bowlOrigin, handPosition, handTarget;
} KachNativeRuntime;
typedef struct KachNativeDealerEntry {
    shen_name character;
    int playedFlag;
} KachNativeDealerEntry;
extern KachNativeRuntime kachMachine;
extern HLibTask *kachMainTask;
extern EventReadCharactersWork *kachReadCharacters;
extern int kachStartingCash;
extern KachNativeDealerEntry kachDealerEntries[5];
extern shen_name kachAuthorCharacters[3];
extern const GamblingBoardPlacement kowloonBS[];
void KachInitializeCallback(void *data);
void KachExitCallback(void *data);
void KachCleanupCallback(void *data);
void KachSelectRuleCallback(void *data);
void KachNoMoneyCallback(void *data);
void KachSleepCallback(void *data);
typedef struct KachNativeVoiceWork {
    HLibTask *parent;
    int delay, index, retained0c, voiceFrames;
    unsigned int flags;
} KachNativeVoiceWork;
typedef char KachNativeVoiceWorkSize[sizeof(KachNativeVoiceWork) == 24 ? 1 : -1];
extern int kachQueuedVoiceCount;
extern char kachVoicePrefixes[4][16], kachVoiceQueue[16][12];
char *strcpy(char *target, const char *source);
char *strcat(char *target, const char *source);
void KachAssignCallback(HLibTaskCallback callback, int delay);
void KachNextCallback(HLibTaskCallback callback);
void KachVoiceWaitCallback(void *data);
void KachWaitVoices(HLibTask *parent, int delay, unsigned int flags, int taskDelay);
void KachSetVoicePrefix(int speaker, const char *prefix);
void KachAppendVoice(int speaker, const char *suffix);
void KachPlayVoiceNow(int speaker, const char *suffix, int delay);
void KachResetBall(void);
void KachGreetingCallback(void *data);
extern int kachMotionStyle;
#define KACH_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define KACH_BASE SHEN_NAME4('b', 'a', 's', 'e')
#define KACH_HAND SHEN_NAME4('r', 'h', 'n', 'd')
#define KACH_BALL SHEN_NAME4('B', 'A', 'L', 'L')
#define KACH_MONEY SHEN_NAME4('K', 'A', 'N', 'E')
#define KACH_DUMMY SHEN_NAME4('d', 'u', 'm', 'y')
#define KACH_AREA SHEN_NAME4('a', 'r', 'e', 'a')
void KachBetCallback(void *data);
extern const unsigned int kachSleepMotions[3];
extern const unsigned int kachIdleMotions[3];
extern const unsigned int kachWinMotions[3], kachLoseMotions[3];
extern const unsigned int kachThrowMotions[3];
extern const int areaLoopHandPoses[52][57];
void KachRollCallback(void *data);
void KachWinCallback(void *data);
void KachLoseCallback(void *data);
void KachSelectPointCallback(void *data);
void KachQuitCallback(void *data);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void KachChooseCashContinuation(void);
#else
int KachChooseCashContinuation(void);
#endif
int KachCheckSleep(void);
void KachAcceptRulesCallback(void *data);
void KachExplainRulesCallback(void *data);
#if defined(SHENMUE_TARGET_S2_DC_EU)
#define KACH_CANCEL_ICON 34
#else
#define KACH_CANCEL_ICON 154
#endif
extern int kachSelectionTimer;
extern unsigned int kachLastSelectionInput;
extern Vector3 kachChoicePositions[4];
void KachThrowCallback(void *data);
void KachFallMoneyCallback(void *data);

extern const int kachSelectHandPose[57], kachReleaseCoinPose[57];
typedef char KachNativeRuntimeSize[sizeof(KachNativeRuntime) == 108 ? 1 : -1];
void QueueKach(int index) __attribute__((section(".text.entry")));

#else
#include "s2/area_event.hpp"
#include "s2/hlib.hpp"
#include "common/math.hpp"
#include <cstddef>
#include <cstdint>
namespace shenmue::s2 {
struct KachDealerEntry {
    shen_name character;
    std::uint32_t playedFlag;
};
struct KachVoiceWaitWork {
    HLib::Task *parent;
    std::int32_t delay, index, reserved10, voiceFrames;
    std::uint32_t flags, reserved1c;
};
struct KachMotionState {
    Vector3 position, velocity;
    float remainingTime;
};
struct KachCone {
    float slope, height;
};
struct KachDisk {
    float radius, x, z;
};
struct KachRuntime {
    shen_name dealer;
    std::int32_t timer, reserved08, state, maximumBet, minimumBet, bet;
    std::uint32_t result;
    std::int32_t selection;
    std::uint32_t soundFlags, reserved28, reserved2c;
    Vector3 ballPosition, ballVelocity, bowlOrigin, handPosition, handTarget;
};
static_assert(sizeof(KachDealerEntry) == 8);
static_assert(sizeof(KachVoiceWaitWork) == 0x20 && offsetof(KachVoiceWaitWork, voiceFrames) == 0x14 && offsetof(KachVoiceWaitWork, flags) == 0x18);
static_assert(sizeof(KachMotionState) == 0x1c && offsetof(KachMotionState, remainingTime) == 0x18);
static_assert(sizeof(KachCone) == 8 && sizeof(KachDisk) == 12);
static_assert(sizeof(KachRuntime) == 0x6c && offsetof(KachRuntime, state) == 0x0c && offsetof(KachRuntime, result) == 0x1c);
static_assert(offsetof(KachRuntime, ballPosition) == 0x30 && offsetof(KachRuntime, handPosition) == 0x54 && offsetof(KachRuntime, handTarget) == 0x60);
void InitKach();

void QueueKach(std::uintptr_t boardIndex);
void KachInitializeCallback(void *);
void KachPostLoadCallback(void *);
void KachGreetingCallback(void *);
void KachSelectRuleCallback(void *);
void KachAcceptRulesCallback(void *);
void KachQuitCallback(void *);
void KachNoMoneyCallback(void *);
void KachExplainRulesCallback(void *);
void KachSleepCallback(void *);
void KachBetCallback(void *);
void KachSelectPointCallback(void *);
void KachFallMoneyCallback(void *);
void KachThrowCallback(void *);
void KachWinCallback(void *);
void KachLoseCallback(void *);
void KachExitCallback(void *);
void KachCleanupCallback(void *);
void KachRollCallback(void *);
void KachVoiceWaitCallback(void *);
void KachLocalDebugNullsub();
std::uint32_t UpdateKachBall(Vector3 *position, Vector3 *velocity, const Vector3 *origin, std::uint16_t angle);
extern const ScriptAreaDefinition kachScriptDefinition;
} // namespace shenmue::s2
#endif
