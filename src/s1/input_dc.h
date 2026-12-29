#if !defined(__cplusplus) && !defined(SHENMUE_S1_INPUT_HPP)
#define SHENMUE_S1_INPUT_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/input_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

enum { kPeripheralReceiveBegin = SHENMUE_IS_DEMO ? 0x0c2d4740 : 0x0c01af40 };
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC_JP) || SHENMUE_S1_DC_WESTERN)

enum { kBackupWorkBegin = kPeripheralReceiveBegin - (15 * 512 + 32) };
enum { kDiscWorkBegin = kBackupWorkBegin - 0x1500 };
#endif
enum { kPeripheralReceiveStride = 0x820 };
enum { kPeripheralSendBegin = SHENMUE_IS_DEMO ? 0x0c2d6fe0 : 0x0c01d7e0 };
#define kPeripheralProfileCounterRegister ((uintptr_t)(0xff100008))

struct PackedPeripheralState {
    uint16_t status;
    uint16_t held;
    uint16_t previousHeld;
    uint16_t pressed;
    uint16_t released;
    uint8_t rightTrigger;
    uint8_t leftTrigger;
    uint8_t leftStickX;
    uint8_t leftStickY;
    uint8_t rightStickX;
    uint8_t rightStickY;
};

struct InputStateStorage {
    InputSlot slots[4];
};

extern InputStateStorage g_inputState;
extern SHEN_ARRAY(int32_t, 5, g_peripheralPortMap);
extern uint32_t g_peripheralControllerPorts[4];
extern void *g_peripheralReceiveBuffers[5];
extern PackedPeripheralState g_packedPeripheralState[4];
extern uint16_t g_previousPeripheralButtons[4];
extern uint32_t g_peripheralServerCount;
extern uint32_t g_peripheralPublishBegin;
extern uint32_t g_peripheralPublishEnd;
void InitializePeripheralInput();
void ExecutePeripheralServer();
void UpdateInputsFromInputDevices();
void InitializeInputSlots();

#endif

void Input_QueueStartPress();

#endif
