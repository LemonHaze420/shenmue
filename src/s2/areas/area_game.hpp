#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
#else
#include "s2/area_event.hpp"
#include "s2/hlib.hpp"
#include "common/math.hpp"
#include <cstddef>
#include <cstdint>
namespace shenmue::s2 {
using HLibTask = HLib::Task;
#endif

typedef struct GameRequest {
    int kind;
    Vector3 position;
    float yaw;
} GameRequest;
typedef struct GameWork {
    HLibTask *task;
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    HLibTask *parent;
#endif
    unsigned int kind;
    int cost, state, purchase, hasPlayed;
} GameWork;

#if defined(SHENMUE_EVENT_OVERLAY)
void QueueGame(void *request) __attribute__((section(".text.entry")));
int GameMoneyControl(int mode);
int GameMoneyPoll(void);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void GameMessage(void *data);
void GameStopMessage(void *data);
#endif
#else
static_assert(sizeof(GameRequest) == 0x14 && offsetof(GameRequest, position) == 4 && offsetof(GameRequest, yaw) == 0x10);
static_assert(sizeof(GameWork) == 0x20 && offsetof(GameWork, kind) == 8 && offsetof(GameWork, state) == 0x10);
static_assert(offsetof(GameWork, purchase) == 0x14 && offsetof(GameWork, hasPlayed) == 0x18);
void InitGame();
void QueueGame(std::uintptr_t request);
void GameLocalDebugNullsub();
#endif
void GameEnqueueCallback(void *request);
void GameWaitStreetFightCallback(void *request);
void GameMainCallback(void *);
void GameAuthorCallback(void *);
void GameExitCallback(void *);
#if !defined(SHENMUE_EVENT_OVERLAY)
extern const ScriptAreaDefinition gameScriptDefinition;
} // namespace shenmue::s2
#endif
