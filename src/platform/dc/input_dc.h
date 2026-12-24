#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_INPUT_HPP)
#define SHENMUE_PLATFORM_DC_INPUT_HPP

#include "shenmue_dc.h"
#include "common/legacy_types_dc.h"

struct InputSlot {
    uint16_t enabled;
    uint16_t unknownMask;
    uint16_t held;
    uint16_t previousHeld;
    uint16_t pressedPriority;
    uint16_t repeatedPresses;
    uint8_t triggers[2];
    uint8_t leftStickX;
    uint8_t leftStickY;
    uint8_t rightStickX;
    uint8_t rightStickY;
    union {
        uint16_t rawPressed;
        uint16_t reserved12;
    } u;
};

typedef char InputSlotLayoutCheck0[(sizeof(InputSlot) == 0x14) ? 1 : -1];

void PublishPeripheralInput(InputSlot *slots);


#endif
