#include "s1/task/scnt_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scnt_dialogue_dc.h"
#include "s1/task/wind_dc.h"
#include <string.h>

uint32_t S1SettingsFlags_Get() noexcept;
uint32_t g_freeTalkCurrentCharaId = 0;

uint32_t SCNT_GetFreeTalkCurrentCharacter() {
    return ((int8_t)(g_scenInteractionInput.vehicleConversationPending)) ? g_freeTalkCurrentCharaId : 0;
}

#endif
