#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define RESET_POINTER() \
    do { \
        KMDWORD bank = kmiDeviceExtension.x360 & 1; \
        RESET_TA(bank); \
        kmiDeviceExtension.x370 = 0; \
        kmiDeviceExtension.x36c = kmiDeviceExtension.x46c; \
    } while (0)

// @verified - d
void kmResetPointer(void) {
    if (kmiDeviceExtension.x348 == 1) RESET_POINTER();
    kmiFlipVertexBuffer(kmiCurrentFrameBuffer);
}

#endif
