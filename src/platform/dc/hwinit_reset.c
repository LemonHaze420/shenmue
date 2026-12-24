#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void kmiResetBoard(void) {
    kmiWriteRegister(8, 3);
    kmiWriteRegister(0, 0);
    kmiWriteRegister(8, 0);
}

#endif
