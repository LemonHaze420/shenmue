#if !defined(__cplusplus) && !defined(SHENMUE_S1_CHARACTER_CONTROL_DC_HPP)
#define SHENMUE_S1_CHARACTER_CONTROL_DC_HPP

#include "shenmue_dc.h"

#include <stdbool.h>
#include <stdint.h>

extern uint8_t g_characterControlState;

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
extern uint32_t g_characterControlFlags;
void ResetCharacterInitializationState();
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
extern uint8_t g_characterControlFlags;
void ResetCharacterInitializationState();
void RestoreCharacterInitializationState();
int32_t GetCharacterInitializationFlags();
#endif

#endif
