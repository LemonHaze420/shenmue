#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void kmiExecuteCallback(int index) {
    kmiDeviceExtension.callback[index].function(kmiDeviceExtension.callback[index].arguments);
}

#endif
