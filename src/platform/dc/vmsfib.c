#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

typedef struct RfServer RfServer;

extern void rfInit(void);
extern RfServer *rfCreateServer(int fibers);
extern int rfCreateFiber(RfServer *server, void (*fiber)(void), void *stack, unsigned size);
extern void rfExecServer(RfServer *server);
extern void rfEndServer(RfServer *server);
extern void rfExitFiber(void);
RfServer *vmsfbServer;

// @verified - d
RfServer *vmsfb_init(void) {
    rfInit();
    vmsfbServer = rfCreateServer(8);
    return vmsfbServer;
}

// @verified - d
int vmsfb_create(void (*fiber)(void), void *stack, unsigned size) {
    return rfCreateFiber(vmsfbServer, fiber, stack, size);
}

// @verified - d
void vmsfb_exec(void) {
    rfExecServer(vmsfbServer);
}

// @verified - d
void vmsfb_exit(void) {
    rfEndServer(vmsfbServer);
}

// @verified - d
void vmsfb_end(void) {
    rfExitFiber();
}

#endif
