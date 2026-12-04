#pragma once
#if defined(SHENMUE_EVENT_NATIVE_SLOT)
#include "s2/event_queued_dc.h"
#include "s2/event_library_tail_dc.h"
#define SLOT_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define SLOT_NAME SHEN_NAME4('S', 'L', 'O', 'T')
#define SLOT_DRUM SHEN_NAME4('D', 'R', 'U', 'M')
#define SLOT_PLAYER SHEN_NAME4('S', 'L', 'T', 'T')
#define SLOT_EVENT SHEN_NAME4('E', 'V', 'N', 'T')
typedef struct SlotRootWork SlotRootWork;
typedef struct SlotPlayerWork {
    struct SlotPlayerWork *self;
    HLibTask *task, *root;
    short timer;
    signed char state, phase, authorState;
    unsigned char reserved11[3];
    SlotRootWork *rootWork;
    int coins;
} SlotPlayerWork;
typedef struct SlotMachineWork {
    struct SlotMachineWork *self;
    HLibTask *task, *root;
    short timer;
    signed char state, phase;
    Vector3 lamps[5];
} SlotMachineWork;
typedef struct SlotReelWork {
    struct SlotReelWork *self;
    HLibTask *task, *root;
    int angle, speed;
    short timer, stop;
    signed char state, phase;
    unsigned char reserved1a[2];
} SlotReelWork;
typedef struct SlotDrumWork {
    struct SlotDrumWork *self;
    SlotReelWork *reels[3];
    HLibTask *task, *root;
    short timer;
    signed char state, phase;
    int repeatOutcome, outcome, payout, credits, wager, reserved30, machineIndex;
} SlotDrumWork;
typedef struct SlotLampWork {
    struct SlotLampWork *self;
    HLibTask *task, *root;
    int angle, speed;
    short timer;
    signed char state, phase;
} SlotLampWork;
typedef struct SlotCylinderWork {
    struct SlotCylinderWork *self;
    SlotLampWork *lamps[3];
    HLibTask *task, *root;
    short timer;
    signed char state, phase;
} SlotCylinderWork;
struct SlotRootWork {
    SlotRootWork *self;
    HLibTask *task, *player, *machine, *drum, *cylinder;
    short timer;
    signed char state, choice, debug;
    unsigned char reserved1d[3];
    Vector3 playerPosition;
    Vector3i playerRotation;
    int machineIndex;
};
typedef char SlotRootSize[sizeof(SlotRootWork) == 0x3c ? 1 : -1];
typedef char SlotPlayerSize[sizeof(SlotPlayerWork) == 0x1c ? 1 : -1];
typedef char SlotMachineSize[sizeof(SlotMachineWork) == 0x4c ? 1 : -1];
typedef char SlotReelSize[sizeof(SlotReelWork) == 0x1c ? 1 : -1];
typedef char SlotDrumSize[sizeof(SlotDrumWork) == 0x38 ? 1 : -1];
typedef char SlotLampSize[sizeof(SlotLampWork) == 0x18 ? 1 : -1];
typedef char SlotCylinderSize[sizeof(SlotCylinderWork) == 0x1c ? 1 : -1];
extern shen_name slotAuthors[];
extern short slotBet[];
void QueueSlot(int *argument);
void SlotMain(void *data);
void SlotStart(SlotRootWork *work);
void SlotWait(SlotRootWork *work);
void SlotPlay(SlotRootWork *work);
void SlotReset(SlotRootWork *work);
void SlotExitCallback(void *data);
void SlotPlayer(void *data);
void SlotInitializePlayer(SlotPlayerWork *work);
void SlotIdlePlayer(SlotPlayerWork *work);
void SlotMachine(void *data);
void SlotInitializeMachine(SlotMachineWork *work);
void SlotIdleMachine(SlotMachineWork *work);
void SlotReadWager(SlotMachineWork *work);
void SlotLowerLamps(SlotMachineWork *work);
void SlotAssignWagerLamp(SlotMachineWork *work);
void SlotBeginDrums(SlotMachineWork *work);
void SlotFinishDrums(SlotMachineWork *work);
void SlotDrum(void *data);
void SlotReelLeft(void *data);
void SlotReelMiddle(void *data);
void SlotReelRight(void *data);
void SlotCylinder(void *data);
void SlotLampTop(void *data);
void SlotLampMiddle(void *data);
void SlotLampBottom(void *data);
void SlotCleanup(SlotRootWork *work);
void SlotAuthor(void *data);

void SlotInitializeDrums(SlotDrumWork *work);
void SlotIdleDrums(SlotDrumWork *work);
void SlotSpin(SlotDrumWork *work);
void SlotEvaluate(SlotDrumWork *work);
void SlotInitializeReel(SlotReelWork *work);
void SlotIdleReel(SlotReelWork *work);
void SlotAdvanceReel(SlotReelWork *work);
void SlotStopReel(SlotReelWork *work);
void SlotInitializeCylinder(SlotCylinderWork *work);
void SlotIdleCylinder(SlotCylinderWork *work);
void SlotCelebrate(SlotCylinderWork *work);
void SlotFinishCylinder(SlotCylinderWork *work);
void SlotInitializeLamp(SlotLampWork *work);
void SlotIdleLamp(SlotLampWork *work);
void SlotAdvanceLamp(SlotLampWork *work);
void SlotStopLamp(SlotLampWork *work);
void SlotSerifEnd(void *data);
void SlotSerif(const char *text);

extern signed char slotStrip[3][22];
typedef struct SlotPattern {
    signed char first, second, third;
} SlotPattern;
extern SlotPattern slotPatterns[17];
extern short slotPay[];
int SlotPayline(short line, signed char first, signed char second, signed char third, SlotDrumWork *work);
signed char SlotSymbol(short line, int reel, int stop);

int SlotExplain(SlotPlayerWork *work);
int SlotChoose(SlotPlayerWork *work);
int SlotCheckCredit(SlotPlayerWork *work);
void SlotSetChildrenRunning(SlotPlayerWork *work, int running);
void SlotRetry(void *data);
int SlotAskBuy(SlotPlayerWork *work);

extern signed char slotStops[6][3][66];
extern short slotOdds[8][6], slotMachines[];

#else
#include "s2/area_event.hpp"
#include "s2/hlib.hpp"
#include "common/math.hpp"
#include <cstddef>
#include <cstdint>
namespace shenmue::s2 {
struct SlotRootWork {
    SlotRootWork *self;
    HLib::Task *task;
    HLib::Task *player;
    HLib::Task *machine;
    HLib::Task *drum;
    HLib::Task *cylinder;
    std::int16_t timer;
    std::int8_t state, choice, debug;
    std::byte reserved35[3];
    Vector3 playerPosition;
    Vector3i playerRotation;
    std::int32_t machineIndex, reserved54;
};
struct SlotPlayerWork {
    SlotPlayerWork *self;
    HLib::Task *task;
    HLib::Task *root;
    std::int16_t timer;
    std::int8_t state, phase, authorState;
    std::byte reserved1d[3];
    SlotRootWork *rootWork;
    std::int32_t coins, reserved2c;
};
struct SlotMachineWork {
    SlotMachineWork *self;
    HLib::Task *task;
    HLib::Task *root;
    std::int16_t timer;
    std::int8_t state, phase;
    Vector3 lamps[5];
};
struct SlotReelWork {
    SlotReelWork *self;
    std::byte reserved08[16];
    std::int32_t angle, speed;
    std::int16_t timer, stop;
    std::int8_t state, phase;
    std::byte reserved26[2];
};
struct SlotDrumWork {
    SlotDrumWork *self;
    SlotReelWork *reels[3];
    HLib::Task *task;
    HLib::Task *root;
    std::int16_t timer;
    std::int8_t state, phase;
    std::int32_t repeatOutcome, outcome, payout, credits, wager, reserved48, machineIndex;
};
struct SlotLampWork {
    SlotLampWork *self;
    std::byte reserved08[16];
    std::int32_t angle, speed;
    std::int16_t timer;
    std::int8_t state, phase;
    std::byte reserved24[4];
};
struct SlotCylinderWork {
    SlotCylinderWork *self;
    SlotLampWork *lamps[3];
    HLib::Task *task;
    HLib::Task *root;
    std::int16_t timer;
    std::int8_t state, phase;
    std::byte reserved34[4];
};
static_assert(sizeof(SlotRootWork) == 0x58 && offsetof(SlotRootWork, playerPosition) == 0x38 && offsetof(SlotRootWork, machineIndex) == 0x50);
static_assert(sizeof(SlotPlayerWork) == 0x30 && offsetof(SlotPlayerWork, rootWork) == 0x20 && offsetof(SlotPlayerWork, authorState) == 0x1c);
static_assert(sizeof(SlotMachineWork) == 0x58 && offsetof(SlotMachineWork, lamps) == 0x1c);
static_assert(sizeof(SlotReelWork) == 0x28 && offsetof(SlotReelWork, stop) == 0x22 && offsetof(SlotReelWork, state) == 0x24);
static_assert(sizeof(SlotDrumWork) == 0x50 && offsetof(SlotDrumWork, repeatOutcome) == 0x34 && offsetof(SlotDrumWork, credits) == 0x40);
static_assert(sizeof(SlotLampWork) == 0x28 && offsetof(SlotLampWork, state) == 0x22);
static_assert(sizeof(SlotCylinderWork) == 0x38 && offsetof(SlotCylinderWork, state) == 0x32);
void SlotInitializationNullsub();
void DebugFileLogNullsub(const char *source, int line, const char *format, ...);
void DebugScreenLogNullsub(int x, int y, const char *format, ...);
void QueueSlot(std::uintptr_t argument);
extern const ScriptAreaDefinition slotScriptDefinition;
} // namespace shenmue::s2

#endif
