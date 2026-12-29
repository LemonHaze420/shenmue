#include "shenmue_dc.h"
#include "s1/task/sond_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
char g_selectedSoundBankName[16] = SHEN_ZERO;

int32_t SOND_GetBankPlaybackState(int32_t bank) {
    return SOND_QueryBankPlaybackState(bank);
}
#endif
