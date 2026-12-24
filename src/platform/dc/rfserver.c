#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include <string.h>
#include "sh4_interrupt.h"

enum { FIBER_SERVERS = 2, FIBER_COUNT = 10, FIBER_CONTEXT_SIZE = 256 };
enum { FIBER_FREE = 0, FIBER_READY, FIBER_KILLED, FIBER_ENDED };

typedef struct {
    Uint32 *stack;
    Uint32 stackWords;
    Uint32 argument;
    Uint32 state;
    Sint32 level;
    Uint32 wakeTime;
    Uint32 context[FIBER_CONTEXT_SIZE / 4];
    void (*exitCallback)(void);
    Uint32 reserved[2];
} RfFiber;

typedef struct {
    Sint32 used;
    Uint32 scheduler[FIBER_CONTEXT_SIZE / 4];
    Uint32 context[FIBER_CONTEXT_SIZE / 4];
    Uint32 time;
    Sint32 maxFibers;
    Sint32 fibers;
    RfFiber fiber[FIBER_COUNT];
    RfFiber *current;
} RfServer;

RfServer rfServers[FIBER_SERVERS];
RfServer *rfCurrentServer;
RfServer *rfPreviousServer;
Sint32 rfServerCount;

Sint32 rfSaveContext(void *context);
void rfRestoreContext(void *context, Sint32 result);
void rfSleep(Sint32 time);
void rfWakeup(RfServer *server, Sint32 index);

// @verified - d
RfServer *rfCreateServer(Sint32 maxFibers) {
    RfServer *server;
    Uint32 mask = interruptMask();
    Sint32 i;
    writeStatusRegister(readStatusRegister() | 0xf0);
    server = rfServers;
    for (i = 0; i < FIBER_SERVERS; i++, server++) {
        if (!server->used)
            break;
    }
    if (i == FIBER_SERVERS) {
        server = 0;
    } else {
        server->maxFibers = maxFibers;
        server->fibers = 0;
        server->time = 0;
        memset(server->fiber, 0, sizeof(server->fiber));
        memset(server->context, 0, sizeof(server->context));
        rfSaveContext(server->context);
        server->used = 1;
        rfServerCount++;
    }
    writeStatusRegister((readStatusRegister() & ~0xf0) | (mask << 4));
    return server;
}

// @verified - d
Sint32 rfCreateFiber(RfServer *server, void (*entry)(void), void *stack, Uint32 stackSize) {
    Uint32 context[38];
    RfFiber *fiber;
    Uint32 top;
    Sint32 i;
    memset(context, 0, sizeof(context));
    if (server->fibers == server->maxFibers)
        return -1;
    i = 0;
    fiber = server->fiber;
    while (fiber->state != FIBER_FREE) {
        fiber++;
        i++;
    }
    fiber->argument = 0;
    stackSize >>= 2;
    fiber->state = FIBER_READY;
    fiber->wakeTime = server->time;
    fiber->stack = stack;
    fiber->stackWords = stackSize;
    fiber->exitCallback = 0;
    fiber->level = 0;
    fiber->reserved[0] = 0;
    memcpy(fiber->context, server->context, sizeof(fiber->context));
    rfSaveContext(context);
    memcpy(fiber->context, context, sizeof(fiber->context));
    top = stackSize * 4;
    top -= 4;
    fiber->context[0] = top + (Uint32)stack;
    fiber->context[2] = (Uint32)entry;
    return i;
}

// @verified - d
void rfEndFiber(RfServer *server, RfFiber *fiber) {
    server->fibers--;
    fiber->state = FIBER_FREE;
    if (fiber->exitCallback)
        fiber->exitCallback();
}

void rfEndServer(RfServer *server);

// @verified - d
void rfExit(void) {
    RfServer *server = rfServers;
    Sint32 i;
    for (i = 0; i < FIBER_SERVERS; i++, server++) {
        if (server->used)
            rfEndServer(server);
    }
}

// @verified - d
void rfEndServer(RfServer *server) {
    RfFiber *fiber;
    Sint32 i;
    for (i = 0, fiber = server->fiber; i < server->maxFibers; i++, fiber++) {
        if (fiber->state != FIBER_FREE)
            rfEndFiber(server, fiber);
    }
    memset(server, 0, sizeof(*server));
}

// @verified - d
void rfExitFiber(void) {
    rfCurrentServer->current->state = FIBER_ENDED;
    rfSleep(0);
}

// @verified - d
Sint32 rfKillFiber(RfServer *server, Sint32 index) {
    RfFiber *fiber = &server->fiber[index];
    Sint32 result;
    if (fiber->state != FIBER_READY) {
        result = -1;
    } else {
        rfWakeup(server, index);
        fiber->state = FIBER_KILLED;
        result = 0;
    }
    return result;
}

// @verified - d
void rfKillLevel(RfServer *server, Sint32 level) {
    RfFiber *fiber;
    Sint32 i;
    for (i = 0, fiber = server->fiber; i < server->maxFibers; i++, fiber++) {
        if (fiber->state != FIBER_FREE && fiber->level <= level)
            rfKillFiber(server, i);
    }
}

// @verified - d
void rfWakeup(RfServer *server, Sint32 index) {
    RfFiber *fiber = &server->fiber[index];
    if (fiber->state != FIBER_FREE)
        fiber->wakeTime = server->time;
}

// @verified - d
void rfSleep(Sint32 time) {
    RfFiber *fiber = rfCurrentServer->current;
    fiber->wakeTime = time < 0 ? 0x7fffffff : rfCurrentServer->time + time;
    if (rfSaveContext(rfCurrentServer->current->context) == 0)
        rfRestoreContext(rfCurrentServer->scheduler, 1);
}

#endif
