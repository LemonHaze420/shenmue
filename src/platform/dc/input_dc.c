#include "platform/dc/input_dc.h"


#include <sg_pad.h>

void PublishPeripheralInput(InputSlot *slots) {
    uint32_t index;
    for (index = 0; index < 4; ++index) {
        const PDS_PERIPHERAL *peripheral = pdGetPeripheral(index * 6U);
        InputSlot *slot = &slots[index];
        slot->enabled = 1;
        slot->previousHeld = slot->held;
        slot->unknownMask = (uint16_t)(peripheral->support);
        slot->held = (uint16_t)(((peripheral->on & 0xffffU) << 8) | ((peripheral->on & 0xffffU) >> 8));
        if (slot->enabled == 1) {
            slot->triggers[0] = (uint8_t)(peripheral->r);
            if (slot->triggers[0])
                slot->held |= 0x80;
            slot->triggers[1] = (uint8_t)(peripheral->l);
            if (slot->triggers[1])
                slot->held |= 0x40;
            slot->leftStickX = (uint8_t)(peripheral->x1 - 0x80);
            slot->leftStickY = (uint8_t)(peripheral->y1 - 0x80);
            slot->rightStickX = (uint8_t)(peripheral->x2 - 0x80);
            slot->rightStickY = (uint8_t)(peripheral->y2 - 0x80);
        }
        slot->u.rawPressed = (slot->previousHeld ^ slot->held) & slot->held;
        if ((slot->u.rawPressed & 0x606) == 0) {
            slot->pressedPriority = slot->u.rawPressed;
        } else {
            slot->pressedPriority = slot->u.rawPressed & 0xf9f9;
            if (slot->u.rawPressed & 4)
                slot->pressedPriority |= 4;
            else if (slot->u.rawPressed & 2)
                slot->pressedPriority |= 2;
            else if (slot->u.rawPressed & 0x400)
                slot->pressedPriority |= 0x400;
            else
                slot->pressedPriority |= 0x200;
        }
    }
}

