#include "shenmue_dc.h"
#include "s1/input_dc.h"
#include "platform/hybrid/api_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <sg_pad.h>

InputStateStorage g_inputState = SHEN_ZERO;
int32_t g_peripheralPortMap[5] = {0, 6, 12, 18, 1};
uint32_t g_peripheralControllerPorts[4] = {0, 6, 12, 18};
#if SHENMUE_IS_S1 && (!defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
#pragma section ALIGN32
static SHEN_BYTE g_peripheralReceiveStorage[5 * kPeripheralReceiveStride] = SHEN_ZERO;
static SHEN_BYTE g_peripheralSendStorage[0x0c020000 - kPeripheralSendBegin] = SHEN_ZERO;
#pragma section
void *g_peripheralReceiveBuffers[5] = {g_peripheralReceiveStorage, g_peripheralReceiveStorage + kPeripheralReceiveStride,
    g_peripheralReceiveStorage + kPeripheralReceiveStride * 2, g_peripheralReceiveStorage + kPeripheralReceiveStride * 3,
    g_peripheralReceiveStorage + kPeripheralReceiveStride * 4};
#else
void *g_peripheralReceiveBuffers[5] = {
    (void *)kPeripheralReceiveBegin,
    (void *)(kPeripheralReceiveBegin + kPeripheralReceiveStride),
    (void *)(kPeripheralReceiveBegin + 2 * kPeripheralReceiveStride),
    (void *)(kPeripheralReceiveBegin + 3 * kPeripheralReceiveStride),
    (void *)(kPeripheralReceiveBegin + 4 * kPeripheralReceiveStride)
};
#endif
PackedPeripheralState g_packedPeripheralState[4] = SHEN_ZERO;
uint16_t g_previousPeripheralButtons[4] = SHEN_ZERO;
uint32_t g_peripheralServerCount = 0;
uint32_t g_peripheralPublishBegin = 0;
uint32_t g_peripheralPublishEnd = 0;

void ExecutePeripheralServer() {
    const uint32_t *port;
    int32_t index;
    PackedPeripheralState *packed;
    uint16_t *previous;
    ++g_peripheralServerCount;
    pdExecPeripheralServer();
    g_peripheralPublishBegin = *((volatile uint32_t *)(kPeripheralProfileCounterRegister));
    packed = g_packedPeripheralState;
    previous = g_previousPeripheralButtons;
    port = g_peripheralControllerPorts;
    index = 0;
    do {
        const PDS_PERIPHERAL *peripheral = pdGetPeripheral(*port++);
        uint16_t value;
        packed->previousHeld = *previous;
        value = (uint16_t)(peripheral->on);
        packed->held = (uint16_t)(((value << 8) & 0xff00) | ((value >> 8) & 0xff));
        value = (uint16_t)(peripheral->press);
        packed->pressed = (uint16_t)(((value << 8) & 0xff00) | ((value >> 8) & 0xff));
        value = (uint16_t)(peripheral->release);
        packed->released = (uint16_t)(((value << 8) & 0xff00) | ((value >> 8) & 0xff));
        packed->rightTrigger = ((uint8_t)(peripheral->r));
        packed->leftTrigger = ((uint8_t)(peripheral->l));
        packed->leftStickX = ((uint8_t)(peripheral->x1));
        packed->leftStickY = ((uint8_t)(peripheral->y1));
        packed->rightStickX = ((uint8_t)(peripheral->x2));
        packed->rightStickY = ((uint8_t)(peripheral->y2));
        *previous = packed->held;
        ++packed;
        ++previous;
    } while (++index < 4);
    g_peripheralPublishEnd = *((volatile uint32_t *)(kPeripheralProfileCounterRegister));
}

#if SHENMUE_IS_DEMO
void INPUT_NoOp_16() {
}
#endif

#if SHENMUE_IS_S1
void INPUT_NoOp_0() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void INPUT_NoOp_1() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void INPUT_NoOp_2() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void INPUT_NoOp_3() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void INPUT_NoOp_4() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void INPUT_NoOp_5() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void INPUT_NoOp_6() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void INPUT_NoOp_7() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void INPUT_NoOp_8() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void INPUT_NoOp_9() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void INPUT_NoOp_10() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void INPUT_NoOp_11() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void INPUT_NoOp_12() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void INPUT_NoOp_13() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void INPUT_NoOp_14() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void INPUT_NoOp_15() {
}
#endif

void UpdateInputsFromInputDevices() {
#if SHENMUE_IS_DEMO
    { size_t index = 0;
for (; index < 4; ++index) {
        InputSlot *slot = &(g_inputState.slots[index]);
        const PackedPeripheralState *packed = &(g_packedPeripheralState[index]);
        slot->enabled = 1;
        slot->previousHeld = slot->held;
        slot->unknownMask = packed->status;
        slot->held = packed->held;
        if (slot->enabled == 1) {
            slot->triggers[0] = packed->rightTrigger;
            if (slot->triggers[0])
                slot->held |= 0x80;
            slot->triggers[1] = packed->leftTrigger;
            if (slot->triggers[1])
                slot->held |= 0x40;
            slot->leftStickX = ((uint8_t)(packed->leftStickX - 0x80U));
            slot->leftStickY = ((uint8_t)(packed->leftStickY - 0x80U));
            slot->rightStickX = ((uint8_t)(packed->rightStickX - 0x80U));
            slot->rightStickY = ((uint8_t)(packed->rightStickY - 0x80U));
        }
        slot->pressedPriority = (slot->previousHeld ^ slot->held) & slot->held;
    }
}
#else
    PublishPeripheralInput(g_inputState.slots);
#endif
}

void InitializePeripheralInput() {
#if SHENMUE_IS_S1 && (!defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
    pdInitPeripheralEx(0, (Sint32 *)(&g_peripheralPortMap[0]), g_peripheralReceiveBuffers, g_peripheralSendStorage, 5);
#else
    pdInitPeripheralEx(0, (Sint32 *)(&g_peripheralPortMap[0]), g_peripheralReceiveBuffers, (void *)kPeripheralSendBegin, 5);
#endif
}

void InitializeInputSlots() {
    int32_t index;
    InputSlot *slot;
    for (index = 0; index < (int32_t)(sizeof(g_inputState.slots) / sizeof(g_inputState.slots[0])); ++index) {
        slot = &g_inputState.slots[index];
        slot->enabled = 0;
        slot->unknownMask = 0;
        slot->held = 0;
        slot->previousHeld = 0;
        slot->pressedPriority = 0;
        slot->repeatedPresses = 0;
#if !SHENMUE_IS_DEMO
        slot->u.rawPressed = 0;
#endif
    }
}

#endif

void Input_QueueStartPress() {
    g_inputState.slots[0].pressedPriority |= 0x800U;
}
